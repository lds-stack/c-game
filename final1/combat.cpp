#include "game.h"
#include <math.h>

static void SpawnBullet(int owner, int isMelee, int vyOff) {
    Fighter* f = &g_f[owner];
    for (int i=0;i<MAX_BULLETS;i++) {
        if (!g_bullets[i].active) {
            g_bullets[i].x = f->x + f->facing * 30;
            g_bullets[i].y = f->y + vyOff;
            g_bullets[i].vx = f->facing * (isMelee ? 8 : 12);
            g_bullets[i].vy = vyOff * 0.5;
            g_bullets[i].owner = owner;
            g_bullets[i].active = 1;
            g_bullets[i].bounce = 1;
            g_bullets[i].bounced = 0;
            g_bullets[i].hitCount = 0;
            if (isMelee) f->meleeCD = 25;
            else f->attackCD = 40;
            break;
        }
    }
}

static int TryParry(Fighter* defender, Fighter* attacker) {
    if (defender->defending && defender->defendTimer > 114) {
        defender->x = attacker->x + attacker->facing * 80;
        defender->facing = -attacker->facing;
        attacker->hp -= 25;
        attacker->knockback = defender->facing * (25.0 / attacker->mass);
        attacker->iframes = 20;
        defender->defending = 0;
        PlayHit();
        return 1;
    }
    return 0;
}

void UpdateBullets() {
    for (int i=0;i<MAX_BULLETS;i++) {
        if (!g_bullets[i].active) continue;
        Fighter* s = &g_f[g_bullets[i].owner];
        Fighter* t = &g_f[1 - g_bullets[i].owner];
        g_bullets[i].x += g_bullets[i].vx;
        if (g_bullets[i].x<0||g_bullets[i].x>g_width) {
            if (g_f[g_bullets[i].owner].charId==1&&g_bullets[i].bounce>0) {
                g_bullets[i].vx = -g_bullets[i].vx;
                g_bullets[i].x = g_bullets[i].x<0 ? 0 : g_width;
                g_bullets[i].bounce--;
                g_bullets[i].bounced = 1;
            } else { g_bullets[i].active=0; continue; }
        }
        int dmg = CHAR_LIST[s->charId].rangedDmg * (s->atkDebuff>0 ? 80 : 100) / 100;
        int radius = 40;
        if (s->charId==1||s->charId==4) radius=65;
        double dx=g_bullets[i].x-t->x, dy=g_bullets[i].y-t->y;
        if (sqrt(dx*dx+dy*dy)<radius && t->iframes<=0) {
            if (TryParry(t,s)) { g_bullets[i].active=0; continue; }
            int d = t->defending ? dmg/2 : dmg;
            t->hp -= d; PlayHit();
            if (s->lifesteal && s->hp<s->maxHp) { s->hp+=2; if(s->hp>s->maxHp)s->hp=s->maxHp; }
            t->knockback = (g_bullets[i].vx>0 ? 5.0 : -5.0) / t->mass;
            t->iframes = 20;
            g_bullets[i].hitCount++;
            if (g_bullets[i].hitCount>=3) { g_bullets[i].active=0; continue; }
        }
        for (int j=0;j<MAX_BULLETS;j++) {
            if (i!=j && g_bullets[j].active && g_bullets[i].owner!=g_bullets[j].owner) {
                double bdx=g_bullets[i].x-g_bullets[j].x, bdy=g_bullets[i].y-g_bullets[j].y;
                if (sqrt(bdx*bdx+bdy*bdy)<15) { g_bullets[i].active=0; g_bullets[j].active=0; }
            }
        }
    }
}

void UpdatePowerBall() {
    if (g_powerBall.respawn>0) {
        g_powerBall.respawn--;
        if (g_powerBall.respawn<=0) {
            g_powerBall.active=1;
            g_powerBall.x=200+rand()%(g_width-400);
            g_powerBall.y=200+rand()%300;
        }
    }
    if (g_powerBall.active) {
        g_powerBall.animFrame++;
        for (int p=0;p<2;p++) {
            double dx=g_powerBall.x-g_f[p].x, dy=g_powerBall.y-g_f[p].y;
            if (sqrt(dx*dx+dy*dy)<40) {
                g_powerBall.active=0;
                g_powerBall.respawn=1800;
                g_f[p].jumpPower=14;
                g_f[p].moveSpeed=12;
                g_f[p].tripleShot=1;
                g_f[p].showSkill=600;
            }
        }
    }
    for (int p=0;p<2;p++) {
        if (g_f[p].showSkill>0&&g_f[p].showSkill<600) {
            g_f[p].showSkill--;
            if (g_f[p].showSkill<=0) {
                g_f[p].showSkill=0;
                g_f[p].jumpPower = CHAR_LIST[g_f[p].charId].jump;
                g_f[p].moveSpeed = CHAR_LIST[g_f[p].charId].speed;
                g_f[p].tripleShot=0;
            }
        }
    }
}

void DoMelee(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    Fighter* e = &g_f[enemyIdx];
    const CharDef* cd = &CHAR_LIST[f->charId];
    f->meleeCD = 40;
    for (int i=0;i<MAX_BULLETS;i++) {
        if (g_bullets[i].active && g_bullets[i].owner==enemyIdx) {
            double dx=g_bullets[i].x-f->x, dy=g_bullets[i].y-f->y;
            if (sqrt(dx*dx+dy*dy)<70) { g_bullets[i].vx=-g_bullets[i].vx; g_bullets[i].owner=idx; }
        }
    }
    double dx=f->x-e->x, dy=f->y-e->y;
    int range=cd->meleeDmg>8 ? 70 : 60;
    int dmg=cd->meleeDmg * (f->atkDebuff>0 ? 80 : 100) / 100;
    int facingOK=(f->facing>0&&e->x>f->x)||(f->facing<0&&e->x<f->x);
    if (sqrt(dx*dx+dy*dy)<range && facingOK && e->iframes<=0) {
        if (TryParry(e,f)) { f->showSkill = 15; return; }
        int d = e->defending ? dmg/2 : dmg;
        e->hp -= d; PlayHit();
        if (f->lifesteal&&f->hp<f->maxHp) { f->hp+=2; if(f->hp>f->maxHp)f->hp=f->maxHp; }
        e->knockback = f->facing * (15.0 / e->mass);
        e->iframes = 20;
    }
    f->showSkill = 15;
}

void DoDash(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    Fighter* e = &g_f[enemyIdx];
    f->x += f->facing*100;
    if (f->x<20) f->x=20;
    if (f->x>g_width-20) f->x=g_width-20;
    f->dashCD = 40;
    f->iframes = 10;
    if (f->showSkill>0) {
        double dx=f->x-e->x, dy=f->y-e->y;
        if (sqrt(dx*dx+dy*dy)<60&&e->iframes<=0) {
            if (TryParry(e,f)) return;
            int dmg = 15 * (f->atkDebuff>0 ? 80 : 100) / 100;
            e->hp-=dmg;
            e->knockback = f->facing * (20.0 / e->mass);
            e->iframes=20;
        }
    }
}

void DoSkill(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    Fighter* e = &g_f[enemyIdx];
    const CharDef* cd = &CHAR_LIST[f->charId];
    f->skillCD = 300;
    f->showSkill = 30;
    int dmg = cd->skillDmg * (f->atkDebuff>0 ? 80 : 100) / 100;
    int rng = cd->skillRange;
    f->x += f->facing*120;
    if (f->x<20) f->x=20;
    if (f->x>g_width-20) f->x=g_width-20;
    double dx=f->x-e->x, dy=f->y-e->y;
    if (sqrt(dx*dx+dy*dy)<rng && e->iframes<=0) {
        if (TryParry(e,f)) return;
        int d = e->defending ? dmg/2 : dmg;
        e->hp -= d; PlayHit();
        e->knockback = f->facing * (25.0 / e->mass);
        e->iframes = 30;
        if (f->charId==5) {
            int heal = (f->maxHp-f->hp)/3;
            if (heal>0) { f->hp+=heal; if(f->hp>f->maxHp) f->hp=f->maxHp; }
        }
        if (f->charId==3) e->vy = -8;
        if (f->charId==4) e->iframes = 0;
    }
}

void HandleInput(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    int kLeft, kRight, kUp, kDown, kJ, kK, kL, kU;
    if (idx==0) {
        kLeft='A'; kRight='D'; kUp='W'; kDown='S'; kJ='J'; kK='K'; kL='L'; kU='U';
    } else {
        kLeft=VK_LEFT; kRight=VK_RIGHT; kUp=VK_UP; kDown=VK_DOWN;
        kJ=VK_NUMPAD1; kK=VK_NUMPAD2; kL=VK_NUMPAD3; kU=VK_NUMPAD4;
    }
    double targetVx = 0;
    if (GetAsyncKeyState(kLeft)<0)  { targetVx = -f->moveSpeed*(f->spdDebuff>0?80:100)/100; f->facing=-1; }
    if (GetAsyncKeyState(kRight)<0) { targetVx = f->moveSpeed*(f->spdDebuff>0?80:100)/100; f->facing=1; }
    f->vx += (targetVx - f->vx) * PHYS_INPUT_ACCEL;
    if (GetAsyncKeyState(kUp)<0 && f->jumpCount<2) { f->vy=-f->jumpPower; f->jumpCount++; f->jumpHeld=8; }
    if (GetAsyncKeyState(kDown)<0) {
        if (GetAsyncKeyState(kL)<0 && f->onPlatform) { f->y+=30; f->onPlatform=0; }
        else if (f->defendCD<=0&&!f->defending) { f->defending=1; f->defendTimer=120; }
    }
    if (f->defending) {
        f->showSkill=5;
        f->defendTimer--;
        if (f->defendTimer<=0) { f->defending=0; f->defendCD=120; }
    }
    if (f->defendCD>0) f->defendCD--;
    if (GetAsyncKeyState(kJ)<0 && f->meleeCD==0) DoMelee(idx, enemyIdx);
    if (f->showSkill>0&&f->showSkill<600) f->showSkill--;
    if (GetAsyncKeyState(kL)<0 && f->dashCD==0) DoDash(idx, enemyIdx);
    if (f->dashCD>0) f->dashCD--;
    if (GetAsyncKeyState(kK)<0 && f->attackCD==0) {
        if (f->tripleShot) { SpawnBullet(idx,0,0); SpawnBullet(idx,0,-8); SpawnBullet(idx,0,8); }
        else SpawnBullet(idx,0,0);
    }
    if (GetAsyncKeyState(kU)<0 && f->skillCD==0) DoSkill(idx, enemyIdx);
}

void UpdateTraps() {
    for (int p=0;p<2;p++) {
        if (g_f[p].atkDebuff>0) g_f[p].atkDebuff--;
        if (g_f[p].spdDebuff>0) g_f[p].spdDebuff--;
        int fx=(int)g_f[p].x, fy=(int)g_f[p].y;
        for (int t=0;t<MAX_TRAPS;t++) {
            if (!g_traps[t].active) continue;
            int tx=g_traps[t].x, ty=g_traps[t].y;
            if (fx>tx-40 && fx<tx+40 && fy>ty-40 && fy<ty+40) {
                if (g_traps[t].type==0) { g_f[p].atkDebuff=600; g_traps[t].active=0; }
                else if (g_traps[t].type==1) { g_f[p].spdDebuff=900; g_traps[t].active=0; }
                else if (g_traps[t].type==2) { g_f[p].hp-=10; g_traps[t].active=0; g_traps[t].respawnTimer=300; }
                PlayHit();
            }
        }
    }
    for (int t=0;t<MAX_TRAPS;t++) {
        if (g_traps[t].respawnTimer>0) { g_traps[t].respawnTimer--; if(g_traps[t].respawnTimer==0) g_traps[t].active=1; }
    }
}

void CheckPassiveRegen() {
    if (g_roundTimer%600==0&&g_roundTimer>0) {
        for (int p=0;p<2;p++) {
            if ((g_f[p].charId==0||g_f[p].charId==3)&&g_f[p].hp<g_f[p].maxHp) {
                g_f[p].hp+=5; if(g_f[p].hp>g_f[p].maxHp) g_f[p].hp=g_f[p].maxHp;
            }
            if (g_f[p].charId==5&&g_f[p].hp<g_f[p].maxHp) {
                g_f[p].hp+=3; if(g_f[p].hp>g_f[p].maxHp) g_f[p].hp=g_f[p].maxHp;
            }
        }
    }
}

void UpdateEnemies() {
    static int spawnTimer = 0;
    spawnTimer--;
    if (spawnTimer <= 0) {
        int activeCount = 0;
        for (int a = 0; a < MAX_ENEMIES; a++) if (g_enemies[a].active) activeCount++;
        int maxActive = 3 + g_currentFloor / 20;
        if (maxActive > 8) maxActive = 8;
        spawnTimer = 200 - g_currentFloor * 2;
        if (spawnTimer < 60) spawnTimer = 60;
        if (activeCount < maxActive) {
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (!g_enemies[i].active) {
                g_enemies[i].active = 1;
                int targetFloor = g_currentFloor + 1 + rand()%2;
                if (targetFloor >= FLOORS_TOTAL) targetFloor = FLOORS_TOTAL-1;
                if (targetFloor < 0) targetFloor = 0;
                int fy = g_platforms[targetFloor].y;
                g_enemies[i].x = g_platforms[targetFloor].x + 20 + rand()%(g_platforms[targetFloor].w-40);
                g_enemies[i].y = fy - 40;
                g_enemies[i].charId = rand()%CHAR_COUNT;
                g_enemies[i].hp = 15 + g_currentFloor * 2;
                if (g_enemies[i].hp > 200) g_enemies[i].hp = 200;
                g_enemies[i].maxHp = g_enemies[i].hp;
                g_enemies[i].facing = -1;
                g_enemies[i].vx = 0; g_enemies[i].vy = 0;
                g_enemies[i].attackCD = 60 + rand()%60;
                g_enemies[i].iframes = 0;
                g_enemies[i].jumpCount = 0; g_enemies[i].onPlatform = 0;
                g_enemies[i].mass = 1.0;
                g_enemies[i].jumpPower = 10;
                g_enemies[i].moveSpeed = 2;
                g_enemies[i].knockback = 0;
                g_enemies[i].animFrame = 0;
                g_enemies[i].animTimer = 0;
                break;
            }
        }
        }
    }
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!g_enemies[i].active) continue;
        Enemy* e = &g_enemies[i];
        Fighter* p = &g_f[0];
        double dx = p->x - e->x;
        double dy = p->y - e->y;
        double dist = sqrt(dx*dx + dy*dy);
        e->facing = (dx > 0) ? 1 : -1;
        double speed = 1.0 + g_currentFloor * 0.05;
        if (speed > 3.5) speed = 3.5;
        if (dist > 50) {
            if (dx > 0) e->x += speed;
            else e->x -= speed;
        }
        e->attackCD--;
        if (e->attackCD <= 0 && dist < 500) {
            e->attackCD = 60 + rand()%120;
            for (int b = 0; b < MAX_BULLETS; b++) {
                if (!g_bullets[b].active) {
                    g_bullets[b].x = e->x;
                    g_bullets[b].y = e->y;
                    g_bullets[b].vx = (dx/dist) * 5;
                    g_bullets[b].vy = (dy/dist) * 5;
                    g_bullets[b].owner = 1;
                    g_bullets[b].active = 1;
                    g_bullets[b].bounce = 0;
                    g_bullets[b].bounced = 0;
                    g_bullets[b].hitCount = 0;
                    break;
                }
            }
        }
        if (dist < 35 && p->iframes <= 0) {
            p->hp -= 8;
            p->iframes = 20;
            PlayHit();
        }
        if (e->y > MAP_HEIGHT + 200 || e->y < -500) {
            e->active = 0;
        }
        if (e->active && (e->x < -200 || e->x > WIN_W + 200)) {
            e->active = 0;
        }
        if (e->hp <= 0) { e->active = 0; g_killScore += 10 + g_currentFloor; }
    }
}

void UpdatePotions() {
    for (int i = 0; i < MAX_POTIONS; i++) {
        if (!g_potions[i].active) continue;
        double dx = g_f[0].x - g_potions[i].x;
        double dy = g_f[0].y - g_potions[i].y;
        if (sqrt(dx*dx + dy*dy) < 35) {
            g_potions[i].active = 0;
            g_f[0].hp += 20;
            if (g_f[0].hp > g_f[0].maxHp) g_f[0].hp = g_f[0].maxHp;
        }
    }
}

void HandleInputSurvival() {
    Fighter* f = &g_f[0];
    double targetVx = 0;
    if (GetAsyncKeyState('A')<0)  { targetVx = -f->moveSpeed; f->facing=-1; }
    if (GetAsyncKeyState('D')<0) { targetVx = f->moveSpeed; f->facing=1; }
    f->vx += (targetVx - f->vx) * PHYS_INPUT_ACCEL;
    if (GetAsyncKeyState('W')<0 && f->jumpCount<1) { f->vy=-f->jumpPower; f->jumpCount++; f->jumpHeld=8; }
    if (GetAsyncKeyState('S')<0) {
        if (f->defendCD<=0&&!f->defending) { f->defending=1; f->defendTimer=120; }
    }
    if (f->defending) {
        f->showSkill=5;
        f->defendTimer--;
        if (f->defendTimer<=0) { f->defending=0; f->defendCD=120; }
    }
    if (f->defendCD>0) f->defendCD--;
    if (GetAsyncKeyState('J')<0 && f->meleeCD==0) {
        f->meleeCD = 40;
        // Melee hits nearest enemy
        for (int i=0;i<MAX_ENEMIES;i++) {
            if (!g_enemies[i].active) continue;
            double dx = f->x - g_enemies[i].x, dy = f->y - g_enemies[i].y;
            int range = 70;
            int facingOK = (f->facing>0 && g_enemies[i].x > f->x) || (f->facing<0 && g_enemies[i].x < f->x);
            if (sqrt(dx*dx+dy*dy) < range && facingOK && g_enemies[i].iframes<=0) {
                int dmg = CHAR_LIST[f->charId].meleeDmg;
                g_enemies[i].hp -= dmg;
                g_enemies[i].knockback = f->facing * 15;
                g_enemies[i].iframes = 20;
                PlayHit();
                if (g_enemies[i].hp <= 0) { g_enemies[i].active=0; g_killScore++; }
            }
        }
    }
    if (f->showSkill>0&&f->showSkill<600) f->showSkill--;
    if (GetAsyncKeyState('L')<0 && f->dashCD==0) {
        f->x += f->facing*100;
        if (f->x<20) f->x=20;
        f->dashCD = 40;
        f->iframes = 10;
    }
    if (f->dashCD>0) f->dashCD--;
    if (GetAsyncKeyState('K')<0 && f->attackCD==0) {
        for (int i=0;i<MAX_BULLETS;i++) {
            if (!g_bullets[i].active) {
                g_bullets[i].x = f->x + f->facing * 30;
                g_bullets[i].y = f->y - 30;
                g_bullets[i].vx = f->facing * 12;
                g_bullets[i].vy = 0;
                g_bullets[i].owner = 0;
                g_bullets[i].active = 1;
                g_bullets[i].bounce = 0;
                g_bullets[i].bounced = 0;
                g_bullets[i].hitCount = 0;
                break;
            }
        }
        f->attackCD = 40;
    }
    if (GetAsyncKeyState('U')<0 && f->skillCD==0) {
        f->skillCD = 300;
        f->showSkill = 30;
        int dmg = CHAR_LIST[f->charId].skillDmg;
        int rng = CHAR_LIST[f->charId].skillRange;
        f->x += f->facing*120;
        if (f->x<20) f->x=20;
        for (int i=0;i<MAX_ENEMIES;i++) {
            if (!g_enemies[i].active) continue;
            double dx = f->x - g_enemies[i].x, dy = f->y - g_enemies[i].y;
            if (sqrt(dx*dx+dy*dy) < rng && g_enemies[i].iframes<=0) {
                g_enemies[i].hp -= dmg;
                g_enemies[i].knockback = f->facing * 25;
                g_enemies[i].iframes = 30;
                PlayHit();
                if (g_enemies[i].hp <= 0) { g_enemies[i].active=0; g_killScore++; }
            }
        }
    }
    if (g_f[0].attackCD>0) g_f[0].attackCD--;
    if (g_f[0].meleeCD>0) g_f[0].meleeCD--;
    if (g_f[0].dashCD>0) g_f[0].dashCD--;
    if (g_f[0].skillCD>0) g_f[0].skillCD--;
    if (g_f[0].iframes>0) g_f[0].iframes--;
    if (g_f[0].jumpHeld>0) g_f[0].jumpHeld--;
}

void UpdateSurvivalBullets() {
    Fighter* f = &g_f[0];
    for (int i=0;i<MAX_BULLETS;i++) {
        if (!g_bullets[i].active) continue;
        g_bullets[i].x += g_bullets[i].vx;
        g_bullets[i].vy += 0.2;
        g_bullets[i].y += g_bullets[i].vy;
        if (g_bullets[i].x < -100 || g_bullets[i].x > WIN_W+100 || g_bullets[i].y < -500 || g_bullets[i].y > MAP_HEIGHT+500) {
            g_bullets[i].active = 0; continue;
        }
        for (int j=0;j<MAX_ENEMIES;j++) {
            if (!g_enemies[j].active) continue;
            double dx = g_bullets[i].x - g_enemies[j].x;
            double dy = g_bullets[i].y - g_enemies[j].y;
            if (sqrt(dx*dx+dy*dy) < 40 && g_enemies[j].iframes <= 0) {
                int dmg = CHAR_LIST[f->charId].rangedDmg;
                g_enemies[j].hp -= dmg;
                g_enemies[j].knockback = (g_bullets[i].vx > 0 ? 5 : -5);
                g_enemies[j].iframes = 20;
                g_bullets[i].active = 0;
                PlayHit();
                if (g_enemies[j].hp <= 0) { g_enemies[j].active=0; g_killScore++; }
                break;
            }
        }
    }
}

void AIHandleInput(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    Fighter* e = &g_f[enemyIdx];
    const CharDef* cd = &CHAR_LIST[f->charId];
    double dx = e->x - f->x;
    double dy = e->y - f->y;
    double dist = sqrt(dx*dx + dy*dy);
    if (f->defending) {
        f->showSkill = 5;
        f->defendTimer--;
        if (f->defendTimer <= 0) { f->defending = 0; f->defendCD = 120; }
        return;
    }
    if (f->defendCD > 0) f->defendCD--;
    if (f->showSkill > 0 && f->showSkill < 600) f->showSkill--;
    f->facing = (dx > 0) ? 1 : -1;
    double targetVx = 0;
    if (g_powerBall.active) {
        double pdx = g_powerBall.x - f->x;
        double pdy = g_powerBall.y - f->y;
        double pdist = sqrt(pdx*pdx + pdy*pdy);
        if (pdist < dist) {
            f->facing = (pdx > 0) ? 1 : -1;
            targetVx = f->moveSpeed * (pdx > 0 ? 1 : -1);
            f->vx += (targetVx - f->vx) * PHYS_INPUT_ACCEL;
            if (pdy < -30 && f->jumpCount < 2) {
                f->vy = -f->jumpPower; f->jumpCount++; f->jumpHeld = 8;
            }
            return;
        }
    }
    if (dist > 100) targetVx = f->moveSpeed * (dx > 0 ? 1 : -1);
    else if (dist < 50) targetVx = f->moveSpeed * (dx > 0 ? -1 : 1);
    f->vx += (targetVx - f->vx) * PHYS_INPUT_ACCEL;
    if (dy < -40 && f->jumpCount < 2) {
        f->vy = -f->jumpPower; f->jumpCount++; f->jumpHeld = 8;
    }
    if (dist < 80) {
        if (f->defendCD <= 0 && !f->defending && e->iframes <= 0) {
            f->defending = 1; f->defendTimer = 120;
        }
        if (f->meleeCD == 0) DoMelee(idx, enemyIdx);
        if (f->skillCD == 0 && dist < cd->skillRange) DoSkill(idx, enemyIdx);
    } else if (dist < 300) {
        if (f->attackCD == 0) {
            if (f->tripleShot) {
                SpawnBullet(idx, 0, 0); SpawnBullet(idx, 0, -8); SpawnBullet(idx, 0, 8);
            } else {
                SpawnBullet(idx, 0, 0);
            }
        }
        if (dist > 120 && f->dashCD == 0) DoDash(idx, enemyIdx);
    }
}

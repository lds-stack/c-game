#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <mmsystem.h>

static int g_width = 1200;
static int g_height = 700;

#define MAX_PLATFORMS 20
typedef struct { int x, y, w, h; int dir, minX, maxX, speed; } Platform;

#define MAX_BULLETS 30
typedef struct { double x, y; double vx, vy; int owner; int active; int bounce; int bounced; int hitCount; } Bullet;

typedef struct {
    double x, y;
    double vx, vy;
    int hp;
    int maxHp;
    int jumpCount;
    int facing;
    int attackCooldown;
    int meleeCooldown;
    int iframes;
    int color;
    int showSkill;
    int dashCooldown;
    int onPlatform;
    double knockback;
    int powerMode;
    int powerTimer;
    int jumpPower;
    int moveSpeed;
    int tripleShot;
    int talent;
    int lifesteal;
    int skillCooldown;
    int showAoeRange;
} Fighter;

typedef struct {
    double x, y;
    int active;
    int animFrame;
} PowerBall;

static Fighter g_p1, g_p2;
static Platform g_platforms[MAX_PLATFORMS];
static Bullet g_bullets[MAX_BULLETS];
static PowerBall g_powerBall;
static IMAGE g_bg;
static int g_score1, g_score2;
static int g_gameOver;
static int g_roundTimer;
static int g_currentRound;
static int g_p1Wins, g_p2Wins;
static int g_matchOver;
static int g_selectTalent;
static int g_talentP1, g_talentP2;
static char g_msg[100];
static int g_zoomStarted;
static int g_winner;
static int g_zoomFrame;

void InitGame() {
    g_selectTalent = 1;
    g_talentP1 = 0;
    g_talentP2 = 0;
    g_p1.x = 150;
    g_p1.y = 550;
    g_p1.vx = 0;
    g_p1.vy = 0;
    g_p1.hp = 150;
    g_p1.maxHp = 150;
    g_p1.jumpCount = 0;
    g_p1.facing = 1;
    g_p1.attackCooldown = 0;
    g_p1.meleeCooldown = 0;
    g_p1.iframes = 0;
    g_p1.color = RGB(0, 180, 255);
    g_p1.showSkill = 0;
    g_p1.dashCooldown = 0;
    g_p1.onPlatform = 0;
    g_p1.knockback = 0;
    g_p1.powerMode = 0;
    g_p1.powerTimer = 0;
    g_p1.jumpPower = 10;
    g_p1.moveSpeed = 8;
    g_p1.tripleShot = 0;
    g_p1.talent = 0;
    g_p1.lifesteal = 0;
    g_p1.skillCooldown = 0;
    g_p1.showAoeRange = 0;

    g_p2.x = 1050;
    g_p2.y = 550;
    g_p2.vx = 0;
    g_p2.vy = 0;
    g_p2.hp = 150;
    g_p2.maxHp = 150;
    g_p2.jumpCount = 0;
    g_p2.facing = -1;
    g_p2.attackCooldown = 0;
    g_p2.meleeCooldown = 0;
    g_p2.iframes = 0;
    g_p2.color = RGB(255, 80, 80);
    g_p2.showSkill = 0;
    g_p2.dashCooldown = 0;
    g_p2.onPlatform = 0;
    g_p2.knockback = 0;
    g_p2.powerMode = 0;
    g_p2.powerTimer = 0;
    g_p2.jumpPower = 10;
    g_p2.moveSpeed = 8;
    g_p2.tripleShot = 0;
    g_p2.talent = 0;
    g_p2.lifesteal = 0;
    g_p2.skillCooldown = 0;
    g_p2.showAoeRange = 0;
    
    g_score1 = 0;
    g_score2 = 0;
    g_gameOver = 0;
    g_roundTimer = 3600;
    g_p1Wins = 0;
    g_p2Wins = 0;
    g_currentRound = 1;
    g_matchOver = 0;
    sprintf(g_msg, "P1: WASD+J/K/L  P2: Arrows+Num1/2/3");
    g_zoomStarted = 0;
    g_winner = 0;
    
    g_platforms[0].x = 0; g_platforms[0].y = 650; g_platforms[0].w = 1200; g_platforms[0].h = 60;
    g_platforms[0].dir = 0; g_platforms[0].minX = 0; g_platforms[0].maxX = 0; g_platforms[0].speed = 0;
    
    g_platforms[1].x = 50; g_platforms[1].y = 500; g_platforms[1].w = 180; g_platforms[1].h = 20;
    g_platforms[1].dir = 1; g_platforms[1].minX = 50; g_platforms[1].maxX = 300; g_platforms[1].speed = 2;
    
    g_platforms[2].x = 350; g_platforms[2].y = 400; g_platforms[2].w = 150; g_platforms[2].h = 20;
    g_platforms[2].dir = -1; g_platforms[2].minX = 250; g_platforms[2].maxX = 550; g_platforms[2].speed = 3;
    
    g_platforms[3].x = 600; g_platforms[3].y = 300; g_platforms[3].w = 180; g_platforms[3].h = 20;
    g_platforms[3].dir = 1; g_platforms[3].minX = 500; g_platforms[3].maxX = 850; g_platforms[3].speed = 2;
    
    g_platforms[4].x = 900; g_platforms[4].y = 400; g_platforms[4].w = 150; g_platforms[4].h = 20;
    g_platforms[4].dir = -1; g_platforms[4].minX = 800; g_platforms[4].maxX = 1050; g_platforms[4].speed = 2;
    
    g_platforms[5].x = 1000; g_platforms[5].y = 520; g_platforms[5].w = 150; g_platforms[5].h = 20;
    g_platforms[5].dir = 1; g_platforms[5].minX = 900; g_platforms[5].maxX = 1150; g_platforms[5].speed = 3;
    
    g_platforms[6].x = 200; g_platforms[6].y = 250; g_platforms[6].w = 120; g_platforms[6].h = 15;
    g_platforms[6].dir = -1; g_platforms[6].minX = 150; g_platforms[6].maxX = 400; g_platforms[6].speed = 2;
    
    g_platforms[7].x = 500; g_platforms[7].y = 180; g_platforms[7].w = 100; g_platforms[7].h = 15;
    g_platforms[7].dir = 1; g_platforms[7].minX = 450; g_platforms[7].maxX = 700; g_platforms[7].speed = 3;
    
    g_platforms[8].x = 750; g_platforms[8].y = 150; g_platforms[8].w = 140; g_platforms[8].h = 15;
    g_platforms[8].dir = -1; g_platforms[8].minX = 650; g_platforms[8].maxX = 950; g_platforms[8].speed = 2;
    
    g_platforms[9].x = 150; g_platforms[9].y = 380; g_platforms[9].w = 80; g_platforms[9].h = 15;
    g_platforms[9].dir = 0; g_platforms[9].minX = 0; g_platforms[9].maxX = 0; g_platforms[9].speed = 0;
    
    g_platforms[10].x = 950; g_platforms[10].y = 280; g_platforms[10].w = 80; g_platforms[10].h = 15;
    g_platforms[10].dir = 0; g_platforms[10].minX = 0; g_platforms[10].maxX = 0; g_platforms[10].speed = 0;
    
    g_platforms[11].x = 300; g_platforms[11].y = 550; g_platforms[11].w = 100; g_platforms[11].h = 15;
    g_platforms[11].dir = 0; g_platforms[11].minX = 0; g_platforms[11].maxX = 0; g_platforms[11].speed = 0;
    
    for (int i = 12; i < MAX_PLATFORMS; i++) { g_platforms[i].x = 0; g_platforms[i].y = 0; g_platforms[i].w = 0; g_platforms[i].h = 0; g_platforms[i].speed = 0; }
    
    for (int i = 0; i < MAX_BULLETS; i++) g_bullets[i].active = 0;
    
    g_powerBall.x = 600;
    g_powerBall.y = 250;
    g_powerBall.active = 1;
    g_powerBall.animFrame = 0;
}

int OnPlatform(double x, double y, double w, double h) {
    for (int i = 0; i < MAX_PLATFORMS; i++) {
        if (g_platforms[i].w > 0 && x + w > g_platforms[i].x && x < g_platforms[i].x + g_platforms[i].w &&
            y + h > g_platforms[i].y && y < g_platforms[i].y + g_platforms[i].h) return 1;
    }
    return 0;
}

void SpawnBullet(Fighter* f, int isMelee, int vyOffset) {
    if (isMelee) {
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (!g_bullets[i].active) {
                g_bullets[i].x = f->x + f->facing * 30;
                g_bullets[i].y = f->y + vyOffset;
                g_bullets[i].vx = f->facing * 8;
                g_bullets[i].vy = 0;
                g_bullets[i].owner = (f == &g_p1) ? 0 : 1;
                g_bullets[i].active = 1;
                g_bullets[i].bounce = 1;
                g_bullets[i].bounced = 0;
                g_bullets[i].hitCount = 0;
                f->meleeCooldown = 25;
                break;
            }
        }
    } else {
        for (int i = 0; i < MAX_BULLETS && i < 3; i++) {
            if (!g_bullets[i].active) {
                g_bullets[i].x = f->x + f->facing * 30;
                g_bullets[i].y = f->y + vyOffset;
                g_bullets[i].vx = f->facing * 12;
                g_bullets[i].vy = (vyOffset == 0) ? 0 : (vyOffset * 0.5);
                g_bullets[i].owner = (f == &g_p1) ? 0 : 1;
                g_bullets[i].active = 1;
                g_bullets[i].bounce = 1;
                g_bullets[i].bounced = 0;
                g_bullets[i].hitCount = 0;
                f->attackCooldown = 40;
                break;
            }
        }
    }
}

void UpdateFighter(Fighter* f, Fighter* enemy) {
    f->onPlatform = 0;
    if (f->iframes > 0) f->iframes--;
    if (f->attackCooldown > 0) f->attackCooldown--;
    if (f->meleeCooldown > 0) f->meleeCooldown--;
    if (f->skillCooldown > 0) f->skillCooldown--;
    if (f->showAoeRange > 0) f->showAoeRange--;
    
    f->vy += 0.6;
    f->x += f->vx + f->knockback;
    f->y += f->vy;
    
    if (f->knockback > 0) f->knockback -= 2;
    else if (f->knockback < 0) f->knockback += 2;
    if (fabs(f->knockback) < 2) f->knockback = 0;
    
    if (f->x < 20) f->x = 20;
    if (f->x > g_width - 20) f->x = g_width - 20;
    
    for (int i = 0; i < MAX_PLATFORMS; i++) {
        if (g_platforms[i].w > 0 && f->vy >= 0 &&
            f->x + 15 > g_platforms[i].x && f->x - 15 < g_platforms[i].x + g_platforms[i].w &&
            f->y + 25 >= g_platforms[i].y && f->y + 25 <= g_platforms[i].y + 25) {
            f->y = g_platforms[i].y - 25;
            f->vy = 0;
            f->jumpCount = 0;
            f->onPlatform = 1;
            if (g_platforms[i].speed > 0) {
                f->x += g_platforms[i].dir * g_platforms[i].speed;
            }
        }
    }
    
    if (f->y > 680) { f->y = 680; f->vy = 0; f->jumpCount = 0; f->onPlatform = 1; }
}

void UpdateBullets() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (g_bullets[i].active) {
            Fighter* shooter = (g_bullets[i].owner == 0) ? &g_p1 : &g_p2;
            g_bullets[i].x += g_bullets[i].vx;
            
            if (g_bullets[i].x < 0 || g_bullets[i].x > g_width) {
                if (shooter->talent == 2 && g_bullets[i].bounce > 0) {
                    g_bullets[i].vx = -g_bullets[i].vx;
                    g_bullets[i].x = (g_bullets[i].x < 0) ? 0 : g_width;
                    g_bullets[i].bounce--;
                    g_bullets[i].bounced = 1;
                } else {
                    g_bullets[i].active = 0;
                }
            }
            
            Fighter* targets[2] = { &g_p1, &g_p2 };
            int bulletDmg = 8;
            if (shooter->talent == 2) bulletDmg = 10;
            if (shooter->talent == 1) bulletDmg = 6;
            if (shooter->talent == 3) bulletDmg = 8;
            int hitRadius = 40;
            if (shooter->talent == 2) hitRadius = 65;
            
            for (int t = 0; t < 2; t++) {
                Fighter* target = targets[t];
                if (g_bullets[i].bounced && target->iframes <= 0) {
                    double dx = g_bullets[i].x - target->x;
                    double dy = g_bullets[i].y - target->y;
                    if (sqrt(dx*dx + dy*dy) < hitRadius) {
                        target->hp -= bulletDmg;
                        if (shooter->lifesteal && shooter->hp < shooter->maxHp) {
                            int heal = 2;
                            shooter->hp += heal;
                            if (shooter->hp > shooter->maxHp) shooter->hp = shooter->maxHp;
                        }
                        target->knockback = (g_bullets[i].vx > 0) ? 5 : -5;
                        target->iframes = 20;
                        g_bullets[i].hitCount++;
                        if (g_bullets[i].hitCount >= 3) { g_bullets[i].active = 0; break; }
                    }
                } else if (!g_bullets[i].bounced && ((g_bullets[i].owner == 0 && target == &g_p2) || (g_bullets[i].owner == 1 && target == &g_p1))) {
                    double dx = g_bullets[i].x - target->x;
                    double dy = g_bullets[i].y - target->y;
                    if (sqrt(dx*dx + dy*dy) < hitRadius && target->iframes <= 0) {
                        target->hp -= bulletDmg;
                        if (shooter->lifesteal && shooter->hp < shooter->maxHp) {
                            int heal = 2;
                            shooter->hp += heal;
                            if (shooter->hp > shooter->maxHp) shooter->hp = shooter->maxHp;
                        }
                        target->knockback = (g_bullets[i].vx > 0) ? 5 : -5;
                        target->iframes = 20;
                        g_bullets[i].hitCount++;
                        if (g_bullets[i].hitCount >= 3) { g_bullets[i].active = 0; break; }
                    }
                }
            }
            
            for (int j = 0; j < MAX_BULLETS; j++) {
                if (i != j && g_bullets[j].active && g_bullets[i].owner != g_bullets[j].owner) {
                    double bdx = g_bullets[i].x - g_bullets[j].x;
                    double bdy = g_bullets[i].y - g_bullets[j].y;
                    if (sqrt(bdx*bdx + bdy*bdy) < 15) {
                        g_bullets[i].active = 0;
                        g_bullets[j].active = 0;
                    }
                }
            }
        }
    }
}

void UpdatePlatforms() {
    for (int i = 1; i < MAX_PLATFORMS; i++) {
        if (g_platforms[i].speed > 0) {
            g_platforms[i].x += g_platforms[i].dir * g_platforms[i].speed;
            if (g_platforms[i].x <= g_platforms[i].minX || g_platforms[i].x + g_platforms[i].w >= g_platforms[i].maxX) {
                g_platforms[i].dir *= -1;
            }
        }
    }
}

static int g_powerBallRespawn = 0;

void UpdatePowerBall() {
    if (g_powerBallRespawn > 0) {
        g_powerBallRespawn--;
        if (g_powerBallRespawn <= 0) {
            g_powerBall.active = 1;
            g_powerBall.x = 200 + rand() % (g_width - 400);
            g_powerBall.y = 200 + rand() % 300;
        }
    }
    
    if (g_p1.powerMode) {
        g_p1.powerTimer--;
        if (g_p1.powerTimer <= 0) {
            g_p1.powerMode = 0;
            g_p1.jumpPower = 10;
            g_p1.moveSpeed = 8;
            g_p1.tripleShot = 0;
        }
    }
    if (g_p2.powerMode) {
        g_p2.powerTimer--;
        if (g_p2.powerTimer <= 0) {
            g_p2.powerMode = 0;
            g_p2.jumpPower = 10;
            g_p2.moveSpeed = 8;
            g_p2.tripleShot = 0;
        }
    }
    
    if (g_powerBall.active) {
        g_powerBall.animFrame++;
        
        double dx1 = g_powerBall.x - g_p1.x;
        double dy1 = g_powerBall.y - g_p1.y;
        if (sqrt(dx1*dx1 + dy1*dy1) < 40) {
            g_powerBall.active = 0;
            g_powerBallRespawn = 1800;
            g_p1.powerMode = 1;
            g_p1.powerTimer = 600;
            g_p1.jumpPower = 14;
            g_p1.moveSpeed = 12;
            g_p1.tripleShot = 1;
        }
        
        double dx2 = g_powerBall.x - g_p2.x;
        double dy2 = g_powerBall.y - g_p2.y;
        if (sqrt(dx2*dx2 + dy2*dy2) < 40) {
            g_powerBall.active = 0;
            g_powerBallRespawn = 1800;
            g_p2.powerMode = 1;
            g_p2.powerTimer = 600;
            g_p2.jumpPower = 14;
            g_p2.moveSpeed = 12;
            g_p2.tripleShot = 1;
        }
    }
}

void HandleP1Input() {
    g_p1.vx = 0;
    if (GetAsyncKeyState('A') < 0) { g_p1.vx = -g_p1.moveSpeed; g_p1.facing = -1; }
    else if (GetAsyncKeyState('D') < 0) { g_p1.vx = g_p1.moveSpeed; g_p1.facing = 1; }
    
    if (GetAsyncKeyState('W') < 0 && g_p1.jumpCount < 2) { g_p1.vy = -g_p1.jumpPower; g_p1.jumpCount++; }
    if (GetAsyncKeyState('S') < 0 && g_p1.onPlatform) { g_p1.y += 30; g_p1.onPlatform = 0; }
    if (GetAsyncKeyState('J') < 0 && g_p1.meleeCooldown == 0) {
        g_p1.meleeCooldown = 40;
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (g_bullets[i].active && g_bullets[i].owner == 1) {
                double dx = g_bullets[i].x - g_p1.x;
                double dy = g_bullets[i].y - g_p1.y;
                if (sqrt(dx*dx + dy*dy) < 70) {
                    g_bullets[i].vx = -g_bullets[i].vx;
                    g_bullets[i].owner = 0;
                }
            }
        }
        double dx2 = g_p1.x - g_p2.x;
        double dy2 = g_p1.y - g_p2.y;
        int meleeRange = 60;
        int meleeDmg = 8;
        if (g_p1.talent == 1) { meleeDmg = 10; meleeRange = 70; }
        if (g_p1.talent == 2) { meleeDmg = 12; meleeRange = 130; }
        int thrustOK = 1;
        if (g_p1.talent == 2) {
            thrustOK = (g_p1.facing > 0 && g_p2.x > g_p1.x) || (g_p1.facing < 0 && g_p2.x < g_p1.x);
        }
        if (sqrt(dx2*dx2 + dy2*dy2) < meleeRange && thrustOK && g_p2.iframes <= 0) {
            g_p2.hp -= meleeDmg;
            if (g_p1.talent == 3 && g_p1.hp < g_p1.maxHp) {
                g_p1.hp += 2;
                if (g_p1.hp > g_p1.maxHp) g_p1.hp = g_p1.maxHp;
            }
            g_p2.knockback = g_p1.facing * 15;
            g_p2.iframes = 20;
        }
        g_p1.showSkill = 15;
    }
    if (g_p1.showSkill > 0) g_p1.showSkill--;
    
    if (GetAsyncKeyState('L') < 0 && g_p1.dashCooldown == 0) {
        g_p1.x += g_p1.facing * 100;
        if (g_p1.x < 20) g_p1.x = 20;
        if (g_p1.x > g_width - 20) g_p1.x = g_width - 20;
        g_p1.dashCooldown = 40;
        g_p1.iframes = 10;
        if (g_p1.showSkill > 0) {
            double dx = g_p1.x - g_p2.x;
            double dy = g_p1.y - g_p2.y;
            if (sqrt(dx*dx + dy*dy) < 60 && g_p2.iframes <= 0) {
                g_p2.hp -= 15;
                g_p2.knockback = g_p1.facing * 20;
                g_p2.iframes = 20;
            }
        }
    }
    if (g_p1.dashCooldown > 0) g_p1.dashCooldown--;
    
    if (GetAsyncKeyState('K') < 0 && g_p1.attackCooldown == 0) {
        if (g_p1.tripleShot) {
            SpawnBullet(&g_p1, 0, 0);
            SpawnBullet(&g_p1, 0, -8);
            SpawnBullet(&g_p1, 0, 8);
        } else {
            SpawnBullet(&g_p1, 0, 0);
        }
    }

    if (GetAsyncKeyState('U') < 0 && g_p1.skillCooldown == 0 && g_p1.talent > 0) {
        g_p1.skillCooldown = 300;
        g_p1.showSkill = 30;
        if (g_p1.talent == 1) {
            g_p1.x += g_p1.facing * 120;
            if (g_p1.x < 20) g_p1.x = 20;
            if (g_p1.x > g_width - 20) g_p1.x = g_width - 20;
            double dx = g_p1.x - g_p2.x;
            double dy = g_p1.y - g_p2.y;
            if (sqrt(dx*dx + dy*dy) < 80 && g_p2.iframes <= 0) {
                g_p2.hp -= 30;
                g_p2.knockback = g_p1.facing * 25;
                g_p2.iframes = 30;
            }
        } else if (g_p1.talent == 2) {
            double rad = 3.14159 / 6;
            int ddx = (int)(g_p1.facing * 120 * cos(rad));
            int ddy = (int)(-120 * sin(rad));
            g_p1.x += ddx;
            g_p1.y += ddy;
            if (g_p1.x < 20) g_p1.x = 20;
            if (g_p1.x > g_width - 20) g_p1.x = g_width - 20;
            double dx = g_p1.x - g_p2.x;
            double dy = g_p1.y - g_p2.y;
            if (sqrt(dx*dx + dy*dy) < 80 && g_p2.iframes <= 0) {
                g_p2.hp -= 25;
                g_p2.knockback = g_p1.facing * 20;
                g_p2.iframes = 25;
            }
        } else if (g_p1.talent == 3) {
            g_p1.showAoeRange = 15;
            double dx = g_p2.x - g_p1.x;
            double dy = g_p2.y - g_p1.y;
            if (sqrt(dx*dx + dy*dy) < 90 && g_p2.iframes <= 0) {
                g_p2.hp -= 15;
                g_p2.knockback = (g_p2.x > g_p1.x) ? 15 : -15;
                g_p2.iframes = 20;
                g_p2.vy = -5;
                int heal = (g_p1.maxHp - g_p1.hp) / 5;
                if (heal > 0) {
                    g_p1.hp += heal;
                    if (g_p1.hp > g_p1.maxHp) g_p1.hp = g_p1.maxHp;
                }
            }
        }
    }
}

void HandleP2Input() {
    g_p2.vx = 0;
    if (GetAsyncKeyState(VK_LEFT) < 0) { g_p2.vx = -g_p2.moveSpeed; g_p2.facing = -1; }
    else if (GetAsyncKeyState(VK_RIGHT) < 0) { g_p2.vx = g_p2.moveSpeed; g_p2.facing = 1; }
    
    if (GetAsyncKeyState(VK_UP) < 0 && g_p2.jumpCount < 2) { g_p2.vy = -g_p2.jumpPower; g_p2.jumpCount++; }
    if (GetAsyncKeyState(VK_DOWN) < 0 && g_p2.onPlatform) { g_p2.y += 30; g_p2.onPlatform = 0; }
    if (GetAsyncKeyState(VK_NUMPAD1) < 0 && g_p2.meleeCooldown == 0) {
        g_p2.meleeCooldown = 40;
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (g_bullets[i].active && g_bullets[i].owner == 0) {
                double dx = g_bullets[i].x - g_p2.x;
                double dy = g_bullets[i].y - g_p2.y;
                if (sqrt(dx*dx + dy*dy) < 70) {
                    g_bullets[i].vx = -g_bullets[i].vx;
                    g_bullets[i].owner = 1;
                }
            }
        }
        double dx2 = g_p2.x - g_p1.x;
        double dy2 = g_p2.y - g_p1.y;
        int meleeRange2 = 60;
        int meleeDmg2 = 8;
        if (g_p2.talent == 1) { meleeDmg2 = 10; meleeRange2 = 70; }
        if (g_p2.talent == 2) { meleeDmg2 = 12; meleeRange2 = 130; }
        int thrustOK = 1;
        if (g_p2.talent == 2) {
            thrustOK = (g_p2.facing > 0 && g_p1.x > g_p2.x) || (g_p2.facing < 0 && g_p1.x < g_p2.x);
        }
        if (sqrt(dx2*dx2 + dy2*dy2) < meleeRange2 && thrustOK && g_p1.iframes <= 0) {
            g_p1.hp -= meleeDmg2;
            if (g_p2.talent == 3 && g_p2.hp < g_p2.maxHp) {
                g_p2.hp += 2;
                if (g_p2.hp > g_p2.maxHp) g_p2.hp = g_p2.maxHp;
            }
            g_p1.knockback = g_p2.facing * 15;
            g_p1.iframes = 20;
        }
        g_p2.showSkill = 15;
    }
    if (g_p2.showSkill > 0) g_p2.showSkill--;
    
    if (GetAsyncKeyState(VK_NUMPAD3) < 0 && g_p2.dashCooldown == 0) {
        g_p2.x += g_p2.facing * 100;
        if (g_p2.x < 20) g_p2.x = 20;
        if (g_p2.x > g_width - 20) g_p2.x = g_width - 20;
        g_p2.dashCooldown = 40;
        g_p2.iframes = 10;
        if (g_p2.showSkill > 0) {
            double dx = g_p2.x - g_p1.x;
            double dy = g_p2.y - g_p1.y;
            if (sqrt(dx*dx + dy*dy) < 60 && g_p1.iframes <= 0) {
                g_p1.hp -= 15;
                g_p1.knockback = g_p2.facing * 20;
                g_p1.iframes = 20;
            }
        }
    }
    if (g_p2.dashCooldown > 0) g_p2.dashCooldown--;
    
    if (GetAsyncKeyState(VK_NUMPAD2) < 0 && g_p2.attackCooldown == 0) {
        if (g_p2.tripleShot) {
            SpawnBullet(&g_p2, 0, 0);
            SpawnBullet(&g_p2, 0, -8);
            SpawnBullet(&g_p2, 0, 8);
        } else {
            SpawnBullet(&g_p2, 0, 0);
        }
    }

    if (GetAsyncKeyState(VK_NUMPAD4) < 0 && g_p2.skillCooldown == 0 && g_p2.talent > 0) {
        g_p2.skillCooldown = 300;
        g_p2.showSkill = 30;
        if (g_p2.talent == 1) {
            g_p2.x += g_p2.facing * 120;
            if (g_p2.x < 20) g_p2.x = 20;
            if (g_p2.x > g_width - 20) g_p2.x = g_width - 20;
            double dx = g_p2.x - g_p1.x;
            double dy = g_p2.y - g_p1.y;
            if (sqrt(dx*dx + dy*dy) < 80 && g_p1.iframes <= 0) {
                g_p1.hp -= 30;
                g_p1.knockback = g_p2.facing * 25;
                g_p1.iframes = 30;
            }
        } else if (g_p2.talent == 2) {
            double rad = 3.14159 / 6;
            int ddx = (int)(g_p2.facing * 120 * cos(rad));
            int ddy = (int)(-120 * sin(rad));
            g_p2.x += ddx;
            g_p2.y += ddy;
            if (g_p2.x < 20) g_p2.x = 20;
            if (g_p2.x > g_width - 20) g_p2.x = g_width - 20;
            double dx = g_p2.x - g_p1.x;
            double dy = g_p2.y - g_p1.y;
            if (sqrt(dx*dx + dy*dy) < 80 && g_p1.iframes <= 0) {
                g_p1.hp -= 25;
                g_p1.knockback = g_p2.facing * 20;
                g_p1.iframes = 25;
            }
        } else if (g_p2.talent == 3) {
            g_p2.showAoeRange = 15;
            double dx = g_p1.x - g_p2.x;
            double dy = g_p1.y - g_p2.y;
            if (sqrt(dx*dx + dy*dy) < 90 && g_p1.iframes <= 0) {
                g_p1.hp -= 15;
                g_p1.knockback = (g_p1.x > g_p2.x) ? 15 : -15;
                g_p1.iframes = 20;
                g_p1.vy = -5;
                int heal = (g_p2.maxHp - g_p2.hp) / 5;
                if (heal > 0) {
                    g_p2.hp += heal;
                    if (g_p2.hp > g_p2.maxHp) g_p2.hp = g_p2.maxHp;
                }
            }
        }
    }
}

void Draw() {
    if (g_selectTalent) {
        setfillcolor(RGB(20, 20, 35));
        solidrectangle(0, 0, g_width, g_height);
        
        settextstyle(36, 0, "Arial");
        setbkmode(TRANSPARENT);
        settextcolor(RGB(255,255,255));
        outtextxy(420, 80, "SELECT TALENT");
        
        settextcolor(RGB(0,180,255));
        outtextxy(150, 180, "1. Naruto");
        settextcolor(RGB(200,200,200));
        outtextxy(150, 220, "HP: 150");
        outtextxy(150, 250, "Melee: 10");
        outtextxy(150, 280, "Ranged: 6");
        outtextxy(150, 310, "Range+10");
        outtextxy(150, 340, "Melee+10");
        
        settextcolor(RGB(255,200,0));
        outtextxy(450, 180, "2. Sasuke");
        settextcolor(RGB(200,200,200));
        outtextxy(450, 220, "HP: 150");
        outtextxy(450, 250, "Melee: 6");
        outtextxy(450, 280, "Ranged: 10");
        outtextxy(450, 310, "Speed+2");
        outtextxy(450, 340, "Bounce");
        
        settextcolor(RGB(200,50,200));
        outtextxy(800, 180, "3. Sakura");
        settextcolor(RGB(200,200,200));
        outtextxy(800, 220, "HP: 140");
        outtextxy(800, 250, "Melee: 8");
        outtextxy(800, 280, "Ranged: 8");
        outtextxy(800, 310, "Heal 2");
        
        settextcolor(RGB(0,180,255));
        outtextxy(150, 450, "P1");
        outtextxy(150, 480, "1");
        outtextxy(150, 510, "2");
        outtextxy(150, 540, "3");
        settextcolor(RGB(255,200,0));
        outtextxy(450, 450, "P2");
        outtextxy(450, 480, "7");
        outtextxy(450, 510, "8");
        outtextxy(450, 540, "9");
        return;
    }
    
    setfillcolor(RGB(25, 25, 45));
    solidrectangle(0, 0, g_width, g_height);
    putimage(0, 0, &g_bg);
    
    for (int i = 0; i < MAX_PLATFORMS; i++) {
        if (g_platforms[i].w > 0) {
            setfillcolor(RGB(90, 70, 50));
            setlinecolor(RGB(90, 70, 50));
            solidrectangle(g_platforms[i].x, g_platforms[i].y,
                           g_platforms[i].x + g_platforms[i].w, g_platforms[i].y + g_platforms[i].h);
        }
    }
    
    if (g_powerBall.active) {
        int pulse = (g_powerBall.animFrame / 10) % 2;
        int r = 20 + pulse * 5;
        setfillcolor(RGB(255, 215, 0));
        setlinecolor(RGB(255, 215, 0));
        solidcircle((int)g_powerBall.x, (int)g_powerBall.y, r);
        
        setfillcolor(RGB(255, 255, 100));
        setlinecolor(RGB(255, 255, 100));
        solidcircle((int)g_powerBall.x, (int)g_powerBall.y, 10);
    }
    
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (g_bullets[i].active) {
            Fighter* bulletShooter = (g_bullets[i].owner == 0) ? &g_p1 : &g_p2;
            int bx = (int)g_bullets[i].x, by = (int)g_bullets[i].y;
            double kvx = g_bullets[i].vx, kvy = g_bullets[i].vy;
            double klen = sqrt(kvx*kvx + kvy*kvy);
            if (klen < 1) klen = 1;
            double knx = kvx / klen, kny = kvy / klen;
            if (bulletShooter->talent == 2) {
                setfillcolor(RGB(200, 220, 255)); setlinecolor(RGB(200, 220, 255));
                POINT blade[3];
                blade[0].x = bx + (int)(knx * 28); blade[0].y = by + (int)(kny * 28);
                blade[1].x = bx + (int)(-knx * 2 - kny * 2); blade[1].y = by + (int)(-kny * 2 + knx * 2);
                blade[2].x = bx + (int)(-knx * 2 + kny * 2); blade[2].y = by + (int)(-kny * 2 - knx * 2);
                solidpolygon(blade, 3);
                setfillcolor(RGB(180, 150, 80)); setlinecolor(RGB(180, 150, 80));
                POINT guard[4];
                guard[0].x = bx + (int)(-knx * 1 - kny * 5); guard[0].y = by + (int)(-kny * 1 + knx * 5);
                guard[1].x = bx + (int)(-knx * 1 + kny * 5); guard[1].y = by + (int)(-kny * 1 - knx * 5);
                guard[2].x = bx + (int)(-knx * 3 + kny * 5); guard[2].y = by + (int)(-kny * 3 - knx * 5);
                guard[3].x = bx + (int)(-knx * 3 - kny * 5); guard[3].y = by + (int)(-kny * 3 + knx * 5);
                solidpolygon(guard, 4);
                setfillcolor(RGB(60, 40, 20)); setlinecolor(RGB(60, 40, 20));
                POINT handle[4];
                handle[0].x = bx + (int)(-knx * 3 - kny * 1); handle[0].y = by + (int)(-kny * 3 + knx * 1);
                handle[1].x = bx + (int)(-knx * 3 + kny * 1); handle[1].y = by + (int)(-kny * 3 - knx * 1);
                handle[2].x = bx + (int)(-knx * 8 + kny * 1); handle[2].y = by + (int)(-kny * 8 - knx * 1);
                handle[3].x = bx + (int)(-knx * 8 - kny * 1); handle[3].y = by + (int)(-kny * 8 + knx * 1);
                solidpolygon(handle, 4);
            } else {
                COLORREF c = (fabs(g_bullets[i].vx) > 10) ? RGB(255,255,0) : RGB(200,200,200);
                setfillcolor(c); setlinecolor(c);
                int blen = (fabs(g_bullets[i].vx) > 10) ? 12 : 8;
                POINT blade[3];
                blade[0].x = bx + (int)(knx * blen); blade[0].y = by + (int)(kny * blen);
                blade[1].x = bx + (int)(-knx * 4 - kny * 4); blade[1].y = by + (int)(-kny * 4 + knx * 4);
                blade[2].x = bx + (int)(-knx * 4 + kny * 4); blade[2].y = by + (int)(-kny * 4 - knx * 4);
                solidpolygon(blade, 3);
                setfillcolor(RGB(120, 80, 40)); setlinecolor(RGB(120, 80, 40));
                POINT handle[4];
                handle[0].x = bx + (int)(-knx * 4 - kny * 2); handle[0].y = by + (int)(-kny * 4 + knx * 2);
                handle[1].x = bx + (int)(-knx * 8 - kny * 2); handle[1].y = by + (int)(-kny * 8 + knx * 2);
                handle[2].x = bx + (int)(-knx * 8 + kny * 2); handle[2].y = by + (int)(-kny * 8 - knx * 2);
                handle[3].x = bx + (int)(-knx * 4 + kny * 2); handle[3].y = by + (int)(-kny * 4 - knx * 2);
                solidpolygon(handle, 4);
                setfillcolor(RGB(180, 180, 180)); setlinecolor(RGB(180, 180, 180));
                solidcircle(bx + (int)(-knx * 9), by + (int)(-kny * 9), 2);
                if (fabs(g_bullets[i].vx) > 10) {
                    setfillcolor(RGB(255, 200, 50)); setlinecolor(RGB(255, 200, 50));
                    solidcircle(bx - (int)(knx * 4), by - (int)(kny * 4), 3);
                }
            }
        }
    }
    
    if (g_p1.iframes % 6 < 3) {
        int cx = (int)g_p1.x, cy = (int)g_p1.y;
        int dir = g_p1.facing;
        
        if (g_p1.talent == 1) {
            // Naruto - Yellow spiky hair
            setfillcolor(RGB(255, 200, 0)); setlinecolor(RGB(255, 200, 0));
            solidcircle(cx, cy - 38, 10);
            solidcircle(cx - 14, cy - 34, 8); solidcircle(cx + 14, cy - 34, 8);
            solidcircle(cx - 22, cy - 28, 7); solidcircle(cx + 22, cy - 28, 7);
            solidcircle(cx - 8, cy - 42, 6); solidcircle(cx + 8, cy - 42, 6);
            solidcircle(cx - 26, cy - 22, 5); solidcircle(cx + 26, cy - 22, 5);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(220, 50, 50)); solidcircle(cx, cy - 19, 3);
            setfillcolor(RGB(255, 215, 175)); setlinecolor(RGB(255, 215, 175));
            solidrectangle(cx - 18, cy - 14, cx + 18, cy);
            solidcircle(cx - 16, cy - 8, 5); solidcircle(cx + 16, cy - 8, 5);
            setfillcolor(RGB(80, 150, 255)); setlinecolor(RGB(80, 150, 255));
            int eOff = (dir > 0) ? 5 : -5;
            solidcircle(cx + eOff - 6, cy - 10, 4); solidcircle(cx + eOff + 6, cy - 10, 4);
            setfillcolor(RGB(255, 255, 255));
            solidcircle(cx + eOff - 5, cy - 11, 2); solidcircle(cx + eOff + 7, cy - 11, 2);
            setfillcolor(RGB(255, 140, 50)); setlinecolor(RGB(255, 140, 50));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 20); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 20);
            setfillcolor(RGB(60, 60, 160)); setlinecolor(RGB(60, 60, 160));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 6);
            setfillcolor(RGB(255, 100, 0)); setlinecolor(RGB(255, 100, 0));
            solidrectangle(cx - 3, cy + 10, cx + 3, cy + 22);
            setfillcolor(RGB(40, 40, 40)); setlinecolor(RGB(40, 40, 40));
            solidrectangle(cx - 18, cy + 14, cx + 18, cy + 15);
            setfillcolor(RGB(255, 215, 175));
            solidcircle(cx - 20, cy - 3, 2); solidcircle(cx + 20, cy - 3, 2);
            solidcircle(cx - 21, cy - 1, 2); solidcircle(cx + 21, cy - 1, 2);
            solidcircle(cx - 22, cy + 1, 2); solidcircle(cx + 22, cy + 1, 2);
        } else if (g_p1.talent == 2) {
            // Sasuke - Dark blue spiky hair swept back
            setfillcolor(RGB(25, 25, 50)); setlinecolor(RGB(25, 25, 50));
            solidcircle(cx - 14, cy - 34, 9); solidcircle(cx + 14, cy - 34, 9);
            solidcircle(cx, cy - 38, 8);
            solidcircle(cx - 22, cy - 28, 7); solidcircle(cx + 22, cy - 28, 7);
            solidcircle(cx - 8, cy - 44, 5); solidcircle(cx + 8, cy - 44, 5);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(245, 235, 220)); setlinecolor(RGB(245, 235, 220));
            solidrectangle(cx - 16, cy - 14, cx + 16, cy);
            solidcircle(cx - 15, cy - 8, 4); solidcircle(cx + 15, cy - 8, 4);
            int eOff2 = (dir > 0) ? 5 : -5;
            setfillcolor(RGB(40, 40, 40)); setlinecolor(RGB(40, 40, 40));
            solidcircle(cx + eOff2 - 6, cy - 10, 3); solidcircle(cx + eOff2 + 6, cy - 10, 3);
            setfillcolor(RGB(200, 50, 50)); solidcircle(cx + eOff2 - 6, cy - 10, 1); solidcircle(cx + eOff2 + 6, cy - 10, 1);
            setfillcolor(RGB(240, 240, 245)); setlinecolor(RGB(240, 240, 245));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 20); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 20);
            setfillcolor(RGB(40, 40, 140)); setlinecolor(RGB(40, 40, 140));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 8);
            setfillcolor(RGB(60, 60, 60)); setlinecolor(RGB(60, 60, 60));
            solidrectangle(cx - 18, cy + 14, cx + 18, cy + 15);
        } else {
            // Sakura - Pink hair with side ribbons
            setfillcolor(RGB(255, 160, 200)); setlinecolor(RGB(255, 160, 200));
            solidcircle(cx, cy - 36, 9);
            solidcircle(cx - 14, cy - 32, 8); solidcircle(cx + 14, cy - 32, 8);
            solidcircle(cx - 22, cy - 26, 7); solidcircle(cx + 22, cy - 26, 7);
            solidcircle(cx - 8, cy - 42, 6); solidcircle(cx + 8, cy - 42, 6);
            solidrectangle(cx - 28, cy - 20, cx - 24, cy + 6);
            solidrectangle(cx + 24, cy - 20, cx + 28, cy + 6);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(255, 225, 210)); setlinecolor(RGB(255, 225, 210));
            solidrectangle(cx - 16, cy - 14, cx + 16, cy);
            solidcircle(cx - 15, cy - 8, 4); solidcircle(cx + 15, cy - 8, 4);
            int eOff3 = (dir > 0) ? 5 : -5;
            setfillcolor(RGB(80, 200, 120)); setlinecolor(RGB(80, 200, 120));
            solidcircle(cx + eOff3 - 6, cy - 10, 3); solidcircle(cx + eOff3 + 6, cy - 10, 3);
            setfillcolor(RGB(255, 255, 255));
            solidcircle(cx + eOff3 - 5, cy - 11, 1); solidcircle(cx + eOff3 + 7, cy - 11, 1);
            setfillcolor(RGB(200, 120, 100)); solidrectangle(cx - 3, cy - 3, cx + 3, cy - 2);
            setfillcolor(RGB(220, 50, 50)); setlinecolor(RGB(220, 50, 50));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 18); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 18);
            setfillcolor(RGB(255, 255, 255)); setlinecolor(RGB(255, 255, 255));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 7);
        }
    }
    
    if (g_p1.showSkill > 0) {
        int cx = (int)g_p1.x, cy = (int)g_p1.y, dir = g_p1.facing;
        if (g_p1.talent == 1) {
            setfillcolor(RGB(255, 215, 0)); setlinecolor(RGB(255, 215, 0));
            solidcircle(cx + dir * 35, cy, 14);
            setfillcolor(RGB(255, 180, 50)); setlinecolor(RGB(255, 180, 50));
            for (int k = 0; k < 6; k++) {
                float angle = k * 3.14159f / 3;
                int sx = cx + dir * (int)(45 * cos(angle));
                int sy = cy + (int)(35 * sin(angle)) - 8;
                solidcircle(sx, sy, 4);
            }
            setfillcolor(RGB(255, 100, 0)); setlinecolor(RGB(255, 100, 0));
            solidcircle(cx + dir * 50, cy - 5, 6);
        } else if (g_p1.talent == 2) {
            setfillcolor(RGB(200, 220, 255)); setlinecolor(RGB(200, 220, 255));
            solidrectangle(cx + dir * 20, cy - 3, cx + dir * 85, cy + 3);
            POINT tip[3];
            tip[0].x = cx + dir * 90; tip[0].y = cy;
            tip[1].x = cx + dir * 82; tip[1].y = cy - 7;
            tip[2].x = cx + dir * 82; tip[2].y = cy + 7;
            solidpolygon(tip, 3);
            setfillcolor(RGB(180, 150, 80)); setlinecolor(RGB(180, 150, 80));
            solidrectangle(cx + dir * 14, cy - 7, cx + dir * 20, cy + 7);
            setfillcolor(RGB(60, 40, 20)); setlinecolor(RGB(60, 40, 20));
            solidrectangle(cx + dir * 8, cy - 2, cx + dir * 14, cy + 2);
            setfillcolor(RGB(180, 200, 255));
            for (int k = 0; k < 3; k++) { solidcircle(cx + dir * (30 + k * 20), cy, 2); }
        } else {
            setfillcolor(RGB(255, 150, 200)); setlinecolor(RGB(255, 150, 200));
            solidcircle(cx + dir * 35, cy, 18);
            setfillcolor(RGB(255, 200, 220)); solidcircle(cx + dir * 35, cy, 10);
            setfillcolor(RGB(255, 100, 200));
            for (int k = 0; k < 8; k++) {
                float angle = k * 3.14159f / 4;
                int sx = cx + dir * (int)(25 * cos(angle));
                int sy = cy + (int)(22 * sin(angle));
                solidcircle(sx, sy, 3);
            }
            setlinecolor(RGB(255, 80, 180));
            if (g_p1.showAoeRange > 0) circle(cx, cy, 90);
        }
    }
    
    if (g_p2.iframes % 6 < 3) {
        int cx = (int)g_p2.x, cy = (int)g_p2.y;
        int dir = g_p2.facing;
        
        if (g_p2.talent == 1) {
            setfillcolor(RGB(255, 200, 0)); setlinecolor(RGB(255, 200, 0));
            solidcircle(cx, cy - 38, 10);
            solidcircle(cx - 14, cy - 34, 8); solidcircle(cx + 14, cy - 34, 8);
            solidcircle(cx - 22, cy - 28, 7); solidcircle(cx + 22, cy - 28, 7);
            solidcircle(cx - 8, cy - 42, 6); solidcircle(cx + 8, cy - 42, 6);
            solidcircle(cx - 26, cy - 22, 5); solidcircle(cx + 26, cy - 22, 5);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(220, 50, 50)); solidcircle(cx, cy - 19, 3);
            setfillcolor(RGB(255, 215, 175)); setlinecolor(RGB(255, 215, 175));
            solidrectangle(cx - 18, cy - 14, cx + 18, cy);
            solidcircle(cx - 16, cy - 8, 5); solidcircle(cx + 16, cy - 8, 5);
            setfillcolor(RGB(80, 150, 255)); setlinecolor(RGB(80, 150, 255));
            int eOff = (dir > 0) ? 5 : -5;
            solidcircle(cx + eOff - 6, cy - 10, 4); solidcircle(cx + eOff + 6, cy - 10, 4);
            setfillcolor(RGB(255, 255, 255));
            solidcircle(cx + eOff - 5, cy - 11, 2); solidcircle(cx + eOff + 7, cy - 11, 2);
            setfillcolor(RGB(255, 140, 50)); setlinecolor(RGB(255, 140, 50));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 20); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 20);
            setfillcolor(RGB(60, 60, 160)); setlinecolor(RGB(60, 60, 160));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 6);
            setfillcolor(RGB(255, 100, 0)); setlinecolor(RGB(255, 100, 0));
            solidrectangle(cx - 3, cy + 10, cx + 3, cy + 22);
            setfillcolor(RGB(40, 40, 40)); setlinecolor(RGB(40, 40, 40));
            solidrectangle(cx - 18, cy + 14, cx + 18, cy + 15);
            setfillcolor(RGB(255, 215, 175));
            solidcircle(cx - 20, cy - 3, 2); solidcircle(cx + 20, cy - 3, 2);
            solidcircle(cx - 21, cy - 1, 2); solidcircle(cx + 21, cy - 1, 2);
            solidcircle(cx - 22, cy + 1, 2); solidcircle(cx + 22, cy + 1, 2);
        } else if (g_p2.talent == 2) {
            setfillcolor(RGB(25, 25, 50)); setlinecolor(RGB(25, 25, 50));
            solidcircle(cx - 14, cy - 34, 9); solidcircle(cx + 14, cy - 34, 9);
            solidcircle(cx, cy - 38, 8);
            solidcircle(cx - 22, cy - 28, 7); solidcircle(cx + 22, cy - 28, 7);
            solidcircle(cx - 8, cy - 44, 5); solidcircle(cx + 8, cy - 44, 5);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(245, 235, 220)); setlinecolor(RGB(245, 235, 220));
            solidrectangle(cx - 16, cy - 14, cx + 16, cy);
            solidcircle(cx - 15, cy - 8, 4); solidcircle(cx + 15, cy - 8, 4);
            int eOff2 = (dir > 0) ? 5 : -5;
            setfillcolor(RGB(40, 40, 40)); setlinecolor(RGB(40, 40, 40));
            solidcircle(cx + eOff2 - 6, cy - 10, 3); solidcircle(cx + eOff2 + 6, cy - 10, 3);
            setfillcolor(RGB(200, 50, 50)); solidcircle(cx + eOff2 - 6, cy - 10, 1); solidcircle(cx + eOff2 + 6, cy - 10, 1);
            setfillcolor(RGB(240, 240, 245)); setlinecolor(RGB(240, 240, 245));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 20); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 20);
            setfillcolor(RGB(40, 40, 140)); setlinecolor(RGB(40, 40, 140));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 8);
            setfillcolor(RGB(60, 60, 60)); setlinecolor(RGB(60, 60, 60));
            solidrectangle(cx - 18, cy + 14, cx + 18, cy + 15);
        } else {
            setfillcolor(RGB(255, 160, 200)); setlinecolor(RGB(255, 160, 200));
            solidcircle(cx, cy - 36, 9);
            solidcircle(cx - 14, cy - 32, 8); solidcircle(cx + 14, cy - 32, 8);
            solidcircle(cx - 22, cy - 26, 7); solidcircle(cx + 22, cy - 26, 7);
            solidcircle(cx - 8, cy - 42, 6); solidcircle(cx + 8, cy - 42, 6);
            solidrectangle(cx - 28, cy - 20, cx - 24, cy + 6);
            solidrectangle(cx + 24, cy - 20, cx + 28, cy + 6);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(cx - 20, cy - 22, cx + 20, cy - 15);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(cx - 9, cy - 21, cx + 9, cy - 16);
            setfillcolor(RGB(255, 225, 210)); setlinecolor(RGB(255, 225, 210));
            solidrectangle(cx - 16, cy - 14, cx + 16, cy);
            solidcircle(cx - 15, cy - 8, 4); solidcircle(cx + 15, cy - 8, 4);
            int eOff3 = (dir > 0) ? 5 : -5;
            setfillcolor(RGB(80, 200, 120)); setlinecolor(RGB(80, 200, 120));
            solidcircle(cx + eOff3 - 6, cy - 10, 3); solidcircle(cx + eOff3 + 6, cy - 10, 3);
            setfillcolor(RGB(255, 255, 255));
            solidcircle(cx + eOff3 - 5, cy - 11, 1); solidcircle(cx + eOff3 + 7, cy - 11, 1);
            setfillcolor(RGB(200, 120, 100)); solidrectangle(cx - 3, cy - 3, cx + 3, cy - 2);
            setfillcolor(RGB(220, 50, 50)); setlinecolor(RGB(220, 50, 50));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 26);
            solidrectangle(cx - 22, cy + 4, cx - 18, cy + 18); solidrectangle(cx + 18, cy + 4, cx + 22, cy + 18);
            setfillcolor(RGB(255, 255, 255)); setlinecolor(RGB(255, 255, 255));
            solidrectangle(cx - 18, cy + 1, cx + 18, cy + 7);
        }
    }
    
    if (g_p2.showSkill > 0) {
        int cx = (int)g_p2.x, cy = (int)g_p2.y, dir = g_p2.facing;
        if (g_p2.talent == 1) {
            setfillcolor(RGB(255, 215, 0)); setlinecolor(RGB(255, 215, 0));
            solidcircle(cx + dir * 35, cy, 14);
            setfillcolor(RGB(255, 180, 50)); setlinecolor(RGB(255, 180, 50));
            for (int k = 0; k < 6; k++) {
                float angle = k * 3.14159f / 3;
                int sx = cx + dir * (int)(45 * cos(angle));
                int sy = cy + (int)(35 * sin(angle)) - 8;
                solidcircle(sx, sy, 4);
            }
            setfillcolor(RGB(255, 100, 0)); setlinecolor(RGB(255, 100, 0));
            solidcircle(cx + dir * 50, cy - 5, 6);
        } else if (g_p2.talent == 2) {
            setfillcolor(RGB(200, 220, 255)); setlinecolor(RGB(200, 220, 255));
            solidrectangle(cx + dir * 20, cy - 3, cx + dir * 85, cy + 3);
            POINT tip[3];
            tip[0].x = cx + dir * 90; tip[0].y = cy;
            tip[1].x = cx + dir * 82; tip[1].y = cy - 7;
            tip[2].x = cx + dir * 82; tip[2].y = cy + 7;
            solidpolygon(tip, 3);
            setfillcolor(RGB(180, 150, 80)); setlinecolor(RGB(180, 150, 80));
            solidrectangle(cx + dir * 14, cy - 7, cx + dir * 20, cy + 7);
            setfillcolor(RGB(60, 40, 20)); setlinecolor(RGB(60, 40, 20));
            solidrectangle(cx + dir * 8, cy - 2, cx + dir * 14, cy + 2);
            setfillcolor(RGB(180, 200, 255));
            for (int k = 0; k < 3; k++) { solidcircle(cx + dir * (30 + k * 20), cy, 2); }
        } else {
            setfillcolor(RGB(255, 150, 200)); setlinecolor(RGB(255, 150, 200));
            solidcircle(cx + dir * 35, cy, 18);
            setfillcolor(RGB(255, 200, 220)); solidcircle(cx + dir * 35, cy, 10);
            setfillcolor(RGB(255, 100, 200));
            for (int k = 0; k < 8; k++) {
                float angle = k * 3.14159f / 4;
                int sx = cx + dir * (int)(25 * cos(angle));
                int sy = cy + (int)(22 * sin(angle));
                solidcircle(sx, sy, 3);
            }
            setlinecolor(RGB(255, 80, 180));
            if (g_p2.showAoeRange > 0) circle(cx, cy, 90);
        }
    }
    
    setfillcolor(g_p1.color);
    solidrectangle(50, 20, 50 + g_p1.hp * 2, 40);
    setfillcolor(g_p2.color);
    solidrectangle(800, 20, 800 + g_p2.hp * 2, 40);
    
    setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255));
    char buf[100];
    sprintf(buf, "P1: %d/%d", g_p1.hp, g_p1.maxHp);
    outtextxy(50, 45, buf);
    sprintf(buf, "P2: %d/%d", g_p2.hp, g_p2.maxHp);
    outtextxy(1000, 45, buf);
    
    if (g_p1.powerMode) {
        settextcolor(RGB(255, 215, 0));
        outtextxy(50, 60, "POWER!");
        sprintf(buf, "%d", g_p1.powerTimer / 60);
        outtextxy(100, 60, buf);
    }
    if (g_p2.powerMode) {
        settextcolor(RGB(255, 215, 0));
        outtextxy(1000, 60, "POWER!");
        sprintf(buf, "%d", g_p2.powerTimer / 60);
        outtextxy(1050, 60, buf);
    }
    
    settextcolor(RGB(255,255,0));
    outtextxy(250, 20, g_msg);
    
    settextstyle(32, 0, "Arial");
    
    setfillcolor(RGB(40, 40, 60));
    setlinecolor(RGB(40, 40, 60));
    solidrectangle(480, 10, 720, 60);
    setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,0));
    sprintf(buf, "Round %d   %d", g_currentRound, g_roundTimer / 60);
    outtextxy(490, 18, buf);
    
    setfillcolor(RGB(60, 40, 40));
    setlinecolor(RGB(60, 40, 40));
    solidrectangle(530, 55, 670, 100);
    settextcolor(RGB(255,255,255));
    sprintf(buf, "%d : %d", g_p1Wins, g_p2Wins);
    outtextxy(560, 60, buf);
    
    if (g_matchOver || g_gameOver) {
        int winnerTalent = (g_winner == 1) ? g_p1.talent : g_p2.talent;
        int cx = g_width / 2, cy = g_height / 2 - 20;
        double zp = fmin(1.0, g_zoomFrame / 12.0);
        double sz = 0.2 + 0.8 * zp;
        
        setfillcolor(RGB(5, 5, 15));
        solidrectangle(0, 0, g_width, g_height);
        for (int r = 280; r > 0; r -= 15) {
            int b = (int)(20 - (280 - r) * 0.06);
            if (b < 0) b = 0;
            setfillcolor(RGB(b/3, b/3, b));
            solidcircle(cx, cy - 10, (int)(r * sz));
        }
        
        int wx = cx, wy = cy - 10;
        if (winnerTalent == 1) {
            setfillcolor(RGB(255, 200, 0)); setlinecolor(RGB(255, 200, 0));
            solidcircle(wx, wy - 78, 24); solidcircle(wx - 44, wy - 68, 20); solidcircle(wx + 44, wy - 68, 20);
            solidcircle(wx - 30, wy - 86, 18); solidcircle(wx + 30, wy - 86, 18);
            solidcircle(wx - 52, wy - 50, 16); solidcircle(wx + 52, wy - 50, 16);
            setfillcolor(RGB(255, 215, 175)); setlinecolor(RGB(255, 215, 175));
            solidcircle(wx, wy, 60);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(wx - 64, wy - 34, wx + 64, wy - 16);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(wx - 24, wy - 32, wx + 24, wy - 18);
            setfillcolor(RGB(220, 50, 50)); solidcircle(wx, wy - 25, 6);
            setfillcolor(RGB(80, 150, 255)); setlinecolor(RGB(80, 150, 255));
            solidcircle(wx - 24, wy + 4, 10); solidcircle(wx + 24, wy + 4, 10);
            setfillcolor(RGB(255, 255, 255)); solidcircle(wx - 22, wy + 2, 3); solidcircle(wx + 26, wy + 2, 3);
            setfillcolor(RGB(180, 130, 100));
            for (int k = 0; k < 3; k++) { int wy2 = wy + 8 + k * 10; solidrectangle(wx - 70, wy2, wx - 54, wy2 + 2); solidrectangle(wx + 54, wy2, wx + 70, wy2 + 2); }
            setfillcolor(RGB(200, 100, 80)); solidrectangle(wx - 8, wy + 34, wx + 8, wy + 38);
            setfillcolor(RGB(255, 140, 50)); setlinecolor(RGB(255, 140, 50));
            solidrectangle(wx - 56, wy + 44, wx + 56, wy + 116);
            solidrectangle(wx - 64, wy + 48, wx - 56, wy + 80); solidrectangle(wx + 56, wy + 48, wx + 64, wy + 80);
            setfillcolor(RGB(60, 60, 160)); solidrectangle(wx - 56, wy + 44, wx + 56, wy + 58);
            setfillcolor(RGB(255, 100, 0)); solidrectangle(wx - 4, wy + 70, wx + 4, wy + 96);
            setfillcolor(RGB(40, 40, 40)); solidrectangle(wx - 56, wy + 88, wx + 56, wy + 90);
        } else if (winnerTalent == 2) {
            setfillcolor(RGB(30, 30, 55)); setlinecolor(RGB(30, 30, 55));
            solidcircle(wx, wy - 76, 26); solidcircle(wx - 42, wy - 64, 22); solidcircle(wx + 42, wy - 64, 22);
            solidcircle(wx - 28, wy - 84, 18); solidcircle(wx + 28, wy - 84, 18);
            solidcircle(wx - 54, wy - 46, 16); solidcircle(wx + 54, wy - 46, 16);
            setfillcolor(RGB(245, 235, 220)); setlinecolor(RGB(245, 235, 220));
            solidcircle(wx, wy, 58);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(wx - 64, wy - 34, wx + 64, wy - 16);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(wx - 24, wy - 32, wx + 24, wy - 18);
            setfillcolor(RGB(40, 40, 55)); setlinecolor(RGB(40, 40, 55));
            solidcircle(wx - 24, wy + 2, 9); solidcircle(wx + 24, wy + 2, 9);
            setfillcolor(RGB(200, 50, 50)); solidcircle(wx - 24, wy + 2, 3); solidcircle(wx + 24, wy + 2, 3);
            setfillcolor(RGB(240, 240, 245)); setlinecolor(RGB(240, 240, 245));
            solidrectangle(wx - 56, wy + 44, wx + 56, wy + 116);
            solidrectangle(wx - 64, wy + 48, wx - 56, wy + 80); solidrectangle(wx + 56, wy + 48, wx + 64, wy + 80);
            setfillcolor(RGB(40, 40, 140)); solidrectangle(wx - 56, wy + 44, wx + 56, wy + 60);
            setfillcolor(RGB(60, 60, 60)); solidrectangle(wx - 56, wy + 86, wx + 56, wy + 88);
        } else {
            setfillcolor(RGB(255, 180, 200)); setlinecolor(RGB(255, 180, 200));
            solidcircle(wx, wy - 74, 26); solidcircle(wx - 40, wy - 64, 22); solidcircle(wx + 40, wy - 64, 22);
            solidcircle(wx, wy - 82, 20);
            solidrectangle(wx - 66, wy - 56, wx - 50, wy - 2); solidrectangle(wx + 50, wy - 56, wx + 66, wy - 2);
            setfillcolor(RGB(255, 225, 210)); setlinecolor(RGB(255, 225, 210));
            solidcircle(wx, wy, 58);
            setfillcolor(RGB(20, 50, 140)); setlinecolor(RGB(20, 50, 140));
            solidrectangle(wx - 64, wy - 34, wx + 64, wy - 16);
            setfillcolor(RGB(200, 200, 210)); setlinecolor(RGB(200, 200, 210));
            solidrectangle(wx - 24, wy - 32, wx + 24, wy - 18);
            setfillcolor(RGB(80, 200, 120)); setlinecolor(RGB(80, 200, 120));
            solidcircle(wx - 24, wy + 2, 10); solidcircle(wx + 24, wy + 2, 10);
            setfillcolor(RGB(255, 255, 255)); solidcircle(wx - 22, wy, 3); solidcircle(wx + 26, wy, 3);
            setfillcolor(RGB(200, 100, 80)); solidrectangle(wx - 6, wy + 34, wx + 6, wy + 37);
            setfillcolor(RGB(220, 50, 50)); setlinecolor(RGB(220, 50, 50));
            solidrectangle(wx - 56, wy + 44, wx + 56, wy + 116);
            solidrectangle(wx - 64, wy + 48, wx - 56, wy + 76); solidrectangle(wx + 56, wy + 48, wx + 64, wy + 76);
            setfillcolor(RGB(255, 255, 255)); solidrectangle(wx - 56, wy + 44, wx + 56, wy + 56);
        }
        
        settextstyle(56, 0, "Arial"); setbkmode(TRANSPARENT);
        int alpha = (int)(255 * zp);
        if (alpha > 255) alpha = 255;
        settextcolor(RGB(255, 215, 0));
        if (g_matchOver) outtextxy(cx - 120, cy + 130, "CHAMPION!");
        else { sprintf(buf, "ROUND %d", g_currentRound); outtextxy(cx - 90, cy + 130, buf); }
        settextstyle(36, 0, "Arial");
        settextcolor(RGB(0, 180, 255));
        if (g_winner == 1) outtextxy(cx - 70, cy + 170, "Player 1 Wins!");
        else outtextxy(cx - 70, cy + 170, "Player 2 Wins!");
        settextstyle(24, 0, "Arial");
        settextcolor(RGB(180, 180, 180));
        if (g_matchOver) outtextxy(cx - 80, cy + 210, "Press R to restart");
        else outtextxy(cx - 100, cy + 210, "Press R for next round");
    }
}

void GameLoop() {
    BeginBatchDraw();
    DWORD g_lastTick = GetTickCount();
    while (1) {
        if (GetAsyncKeyState(VK_ESCAPE) < 0) break;
        
        if (g_selectTalent) {
            if (GetAsyncKeyState('1') < 0 && g_talentP1 == 0) { g_talentP1 = 1; g_p1.talent = 1; g_p1.maxHp = 150; g_p1.hp = 150; }
            if (GetAsyncKeyState('2') < 0 && g_talentP1 == 0) { g_talentP1 = 2; g_p1.talent = 2; g_p1.moveSpeed = 10; }
            if (GetAsyncKeyState('3') < 0 && g_talentP1 == 0) { g_talentP1 = 3; g_p1.talent = 3; g_p1.maxHp = 140; g_p1.hp = 140; g_p1.lifesteal = 1; }
            if (GetAsyncKeyState(VK_NUMPAD7) < 0 && g_talentP2 == 0) { g_talentP2 = 1; g_p2.talent = 1; g_p2.maxHp = 160; g_p2.hp = 160; }
            if (GetAsyncKeyState(VK_NUMPAD8) < 0 && g_talentP2 == 0) { g_talentP2 = 2; g_p2.talent = 2; g_p2.moveSpeed = 10; }
            if (GetAsyncKeyState(VK_NUMPAD9) < 0 && g_talentP2 == 0) { g_talentP2 = 3; g_p2.talent = 3; g_p2.maxHp = 140; g_p2.hp = 140; g_p2.lifesteal = 1; }
            if (g_talentP1 > 0 && g_talentP2 > 0) {
                g_selectTalent = 0;
                int ret = mciSendStringA("open \"bgm/naruto.mp3\" alias battlemusic", NULL, 0, NULL);
                if (ret) { mciGetErrorStringA(ret, g_msg, 100); }
                ret = mciSendStringA("play battlemusic repeat", NULL, 0, NULL);
                if (ret) { mciGetErrorStringA(ret, g_msg, 100); }
                mciSendStringA("setaudio battlemusic volume to 500", NULL, 0, NULL);
            }
        } else if (!g_gameOver && !g_matchOver) {
            HandleP1Input();
            HandleP2Input();
            UpdatePlatforms();
            UpdatePowerBall();
            UpdateFighter(&g_p1, &g_p2);
            UpdateFighter(&g_p2, &g_p1);
            UpdateBullets();
            
            DWORD now = GetTickCount();
            int elapsed = (int)((now - g_lastTick) / 16);
            g_lastTick += elapsed * 16;
            if (elapsed > 5) elapsed = 5;
            while (elapsed-- > 0) {
                g_roundTimer--;
                if (g_roundTimer % 600 == 0 && g_roundTimer > 0) {
                    if (g_p1.talent == 1 && g_p1.hp < g_p1.maxHp) { g_p1.hp += 5; if (g_p1.hp > g_p1.maxHp) g_p1.hp = g_p1.maxHp; }
                    if (g_p2.talent == 1 && g_p2.hp < g_p2.maxHp) { g_p2.hp += 5; if (g_p2.hp > g_p2.maxHp) g_p2.hp = g_p2.maxHp; }
                }
            }
            if (g_roundTimer <= 0 || g_p1.hp <= 0 || g_p2.hp <= 0) {
                if (!g_gameOver) {
                    g_gameOver = 1;
                    g_zoomFrame = 0;
                    if (g_p1.hp > 0 && g_p2.hp <= 0) { g_p1Wins++; g_winner = 1; }
                    else if (g_p2.hp > 0 && g_p1.hp <= 0) { g_p2Wins++; g_winner = 2; }
                    else if (g_p1.hp > g_p2.hp) { g_p1Wins++; g_winner = 1; }
                    else if (g_p2.hp > g_p1.hp) { g_p2Wins++; g_winner = 2; }
                    mciSendStringA("close battlemusic", NULL, 0, NULL);
                    mciSendStringA("close winmusic", NULL, 0, NULL);
                    mciSendStringA("open \"bgm/win.mp3\" alias winmusic", NULL, 0, NULL);
                    mciSendStringA("play winmusic", NULL, 0, NULL);
                }
            }
        }
        
        if (g_gameOver) {
            g_zoomFrame++;
            if (g_p1Wins >= 2 || g_p2Wins >= 2) {
                g_matchOver = 1;
            } else if (GetAsyncKeyState('R') < 0) {
                mciSendStringA("close winmusic", NULL, 0, NULL);
                mciSendStringA("close battlemusic", NULL, 0, NULL);
                mciSendStringA("open \"bgm/naruto.mp3\" alias battlemusic", NULL, 0, NULL);
                mciSendStringA("play battlemusic repeat", NULL, 0, NULL);
                mciSendStringA("setaudio battlemusic volume to 500", NULL, 0, NULL);
                g_currentRound++;
                g_lastTick = GetTickCount();
                g_p1.hp = 150;
                g_p2.hp = 150;
                g_p1.x = 150; g_p1.y = 550;
                g_p2.x = 1050; g_p2.y = 550;
                g_p1.powerMode = 0; g_p2.powerMode = 0;
                g_p1.tripleShot = 0; g_p2.tripleShot = 0;
                g_p1.skillCooldown = 0; g_p2.skillCooldown = 0;
                g_roundTimer = 3600;
                g_gameOver = 0;
            }
        }
        
        if (GetAsyncKeyState('R') < 0 && g_matchOver) {
            mciSendStringA("close winmusic", NULL, 0, NULL);
            mciSendStringA("close battlemusic", NULL, 0, NULL);
            InitGame();
        }
        
        {
            RECT rc;
            GetClientRect(GetHWnd(), &rc);
            if (rc.right != g_width || rc.bottom != g_height) {
                g_width = rc.right; g_height = rc.bottom;
            }
        }
        
        cleardevice();
        Draw();
        FlushBatchDraw();
        Sleep(16);
    }
    EndBatchDraw();
}

int main() {
    srand(time(NULL));
    {
        char exePath[260];
        GetModuleFileNameA(NULL, exePath, 260);
        char* lastSlash = strrchr(exePath, '\\');
        if (lastSlash) { *lastSlash = 0; SetCurrentDirectoryA(exePath); }
    }
    initgraph(g_width, g_height);
    loadimage(&g_bg, "map/bg.png", 1200, 700, true);
    {
        HWND hwnd = GetHWnd();
        SetWindowLong(hwnd, GWL_STYLE, GetWindowLong(hwnd, GWL_STYLE) | WS_THICKFRAME | WS_MAXIMIZEBOX);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
    }
    InitGame();
    GameLoop();
    closegraph();
    return 0;
}

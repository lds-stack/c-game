#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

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
static int g_score1, g_score2;
static int g_gameOver;
static int g_roundTimer;
static int g_currentRound;
static int g_p1Wins, g_p2Wins;
static int g_matchOver;
static int g_selectTalent;
static int g_talentP1, g_talentP2;
static char g_msg[100];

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
    
    g_score1 = 0;
    g_score2 = 0;
    g_gameOver = 0;
    g_roundTimer = 18000;
    g_p1Wins = 0;
    g_p2Wins = 0;
    g_currentRound = 1;
    g_matchOver = 0;
    sprintf(g_msg, "P1: WASD+J/K/L  P2: Arrows+Num1/2/3");
    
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
            
            for (int t = 0; t < 2; t++) {
                Fighter* target = targets[t];
                if (g_bullets[i].bounced && target->iframes <= 0) {
                    double dx = g_bullets[i].x - target->x;
                    double dy = g_bullets[i].y - target->y;
                    if (sqrt(dx*dx + dy*dy) < 40) {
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
                    if (sqrt(dx*dx + dy*dy) < 40 && target->iframes <= 0) {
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
        if (g_p1.talent == 1) meleeDmg = 10;
        if (g_p1.talent == 1) meleeRange = 70;
        if (sqrt(dx2*dx2 + dy2*dy2) < meleeRange && g_p2.iframes <= 0) {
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
        if (g_p2.talent == 1) meleeDmg2 = 10;
        if (g_p2.talent == 1) meleeRange2 = 70;
        if (sqrt(dx2*dx2 + dy2*dy2) < meleeRange2 && g_p1.iframes <= 0) {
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
        outtextxy(150, 180, "1. WARRIOR");
        settextcolor(RGB(200,200,200));
        outtextxy(150, 220, "HP: 150");
        outtextxy(150, 250, "Melee: 10");
        outtextxy(150, 280, "Ranged: 6");
        outtextxy(150, 310, "Range+10");
        outtextxy(150, 340, "Melee+10");
        
        settextcolor(RGB(255,200,0));
        outtextxy(450, 180, "2. SHOOTER");
        settextcolor(RGB(200,200,200));
        outtextxy(450, 220, "HP: 150");
        outtextxy(450, 250, "Melee: 6");
        outtextxy(450, 280, "Ranged: 10");
        outtextxy(450, 310, "Speed+2");
        outtextxy(450, 340, "Bounce");
        
        settextcolor(RGB(200,50,200));
        outtextxy(800, 180, "3. VAMPIRE");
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
            COLORREF c = (fabs(g_bullets[i].vx) > 10) ? RGB(255,255,0) : RGB(255,100,100);
            Fighter* owner = (g_bullets[i].owner == 0) ? &g_p1 : &g_p2;
            int bsize = 6;
            if (owner->talent == 2) bsize = 10;
            setfillcolor(c);
            setlinecolor(c);
            solidcircle((int)g_bullets[i].x, (int)g_bullets[i].y, bsize);
        }
    }
    
    if (g_p1.iframes % 6 < 3) {
        setfillcolor(g_p1.color);
        setlinecolor(g_p1.color);
        solidrectangle((int)g_p1.x-20, (int)g_p1.y-25, (int)g_p1.x+20, (int)g_p1.y+25);
        
        setfillcolor(RGB(255,255,255));
        setlinecolor(RGB(255,255,255));
        int eyeX = (g_p1.facing > 0) ? (int)g_p1.x + 5 : (int)g_p1.x - 15;
        solidrectangle(eyeX, (int)g_p1.y-15, eyeX+10, (int)g_p1.y-5);
    }
    
    if (g_p1.showSkill > 0) {
        setfillcolor(RGB(100, 200, 255));
        setlinecolor(RGB(100, 200, 255));
        solidcircle((int)g_p1.x, (int)g_p1.y, 50);
    }
    
    if (g_p2.iframes % 6 < 3) {
        setfillcolor(g_p2.color);
        setlinecolor(g_p2.color);
        solidrectangle((int)g_p2.x-20, (int)g_p2.y-25, (int)g_p2.x+20, (int)g_p2.y+25);
        
        setfillcolor(RGB(255,255,255));
        setlinecolor(RGB(255,255,255));
        int eyeX = (g_p2.facing > 0) ? (int)g_p2.x + 5 : (int)g_p2.x - 15;
        solidrectangle(eyeX, (int)g_p2.y-15, eyeX+10, (int)g_p2.y-5);
    }
    
    if (g_p2.showSkill > 0) {
        setfillcolor(RGB(255, 150, 150));
        setlinecolor(RGB(255, 150, 150));
        solidcircle((int)g_p2.x, (int)g_p2.y, 50);
    }
    
    setfillcolor(g_p1.color);
    solidrectangle(50, 20, 50 + g_p1.hp * 2, 40);
    setfillcolor(g_p2.color);
    solidrectangle(900, 20, 900 + g_p2.hp * 2, 40);
    
    setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255));
    char buf[100];
    sprintf(buf, "P1: %d/%d", g_p1.hp, g_p1.maxHp);
    outtextxy(50, 45, buf);
    sprintf(buf, "P2: %d/%d", g_p2.hp, g_p2.maxHp);
    outtextxy(1100, 45, buf);
    
    if (g_p1.powerMode) {
        settextcolor(RGB(255, 215, 0));
        outtextxy(50, 60, "POWER!");
        sprintf(buf, "%d", g_p1.powerTimer / 60);
        outtextxy(100, 60, buf);
    }
    if (g_p2.powerMode) {
        settextcolor(RGB(255, 215, 0));
        outtextxy(1100, 60, "POWER!");
        sprintf(buf, "%d", g_p2.powerTimer / 60);
        outtextxy(1150, 60, buf);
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
    
    if (g_matchOver) {
        setfillcolor(RGB(20,20,30));
        setlinecolor(RGB(255,215,0));
        fillrectangle(250, 150, 950, 450);
        settextstyle(48, 0, "Arial");
        setbkmode(TRANSPARENT);
        settextcolor(RGB(255,215,0));
        outtextxy(420, 180, "MATCH OVER");
        settextcolor(RGB(0,180,255));
        if (g_p1Wins >= 2) outtextxy(380, 260, "Player 1 Wins!");
        else outtextxy(380, 260, "Player 2 Wins!");
        settextcolor(RGB(200,200,200));
        outtextxy(390, 340, "Press R to restart");
    } else if (g_p1.hp <= 0 || g_p2.hp <= 0 || g_roundTimer <= 0) {
        g_gameOver = 1;
        setfillcolor(RGB(20,20,30));
        setlinecolor(RGB(255,100,100));
        fillrectangle(250, 150, 950, 450);
        settextstyle(48, 0, "Arial");
        setbkmode(TRANSPARENT);
        settextcolor(RGB(255,100,100));
        sprintf(buf, "ROUND %d", g_currentRound);
        outtextxy(420, 180, buf);
        settextcolor(RGB(0,180,255));
        if (g_p1.hp > 0) outtextxy(380, 260, "Player 1 Wins!");
        else outtextxy(380, 260, "Player 2 Wins!");
        settextcolor(RGB(200,200,200));
        sprintf(buf, "Press R for next round");
        outtextxy(390, 340, buf);
    }
}

void GameLoop() {
    BeginBatchDraw();
    while (1) {
        if (GetAsyncKeyState(VK_ESCAPE) < 0) break;
        
        if (g_selectTalent) {
            if (GetAsyncKeyState('1') < 0 && g_talentP1 == 0) { g_talentP1 = 1; g_p1.talent = 1; g_p1.maxHp = 150; g_p1.hp = 150; }
            if (GetAsyncKeyState('2') < 0 && g_talentP1 == 0) { g_talentP1 = 2; g_p1.talent = 2; g_p1.moveSpeed = 10; }
            if (GetAsyncKeyState('3') < 0 && g_talentP1 == 0) { g_talentP1 = 3; g_p1.talent = 3; g_p1.maxHp = 140; g_p1.hp = 140; g_p1.lifesteal = 1; }
            if (GetAsyncKeyState(VK_NUMPAD7) < 0 && g_talentP2 == 0) { g_talentP2 = 1; g_p2.talent = 1; g_p2.maxHp = 160; g_p2.hp = 160; }
            if (GetAsyncKeyState(VK_NUMPAD8) < 0 && g_talentP2 == 0) { g_talentP2 = 2; g_p2.talent = 2; g_p2.moveSpeed = 10; }
            if (GetAsyncKeyState(VK_NUMPAD9) < 0 && g_talentP2 == 0) { g_talentP2 = 3; g_p2.talent = 3; g_p2.maxHp = 140; g_p2.hp = 140; g_p2.lifesteal = 1; }
            if (g_talentP1 > 0 && g_talentP2 > 0) g_selectTalent = 0;
        } else if (!g_gameOver && !g_matchOver) {
            HandleP1Input();
            HandleP2Input();
            UpdatePlatforms();
            UpdatePowerBall();
            UpdateFighter(&g_p1, &g_p2);
            UpdateFighter(&g_p2, &g_p1);
            UpdateBullets();
            
            g_roundTimer--;
            if (g_roundTimer % 540 == 0) {
                if (g_p1.talent == 1 && g_p1.hp < g_p1.maxHp) { g_p1.hp++; }
                if (g_p2.talent == 1 && g_p2.hp < g_p2.maxHp) { g_p2.hp++; }
            }
            if (g_roundTimer <= 0 || g_p1.hp <= 0 || g_p2.hp <= 0) {
                g_gameOver = 1;
                if (g_p1.hp > 0 && g_p2.hp <= 0) {
                    g_p1Wins++;
                } else if (g_p2.hp > 0 && g_p1.hp <= 0) {
                    g_p2Wins++;
                } else if (g_p1.hp > g_p2.hp) {
                    g_p1Wins++;
                } else if (g_p2.hp > g_p1.hp) {
                    g_p2Wins++;
                }
            }
        }
        
        if (g_gameOver) {
            if (g_p1Wins >= 2 || g_p2Wins >= 2) {
                g_matchOver = 1;
            } else if (GetAsyncKeyState('R') < 0) {
                g_currentRound++;
                g_p1.hp = 150;
                g_p2.hp = 150;
                g_p1.x = 150; g_p1.y = 550;
                g_p2.x = 1050; g_p2.y = 550;
                g_p1.powerMode = 0; g_p2.powerMode = 0;
                g_p1.tripleShot = 0; g_p2.tripleShot = 0;
                g_roundTimer = 10800;
                g_gameOver = 0;
            }
        }
        
        if (GetAsyncKeyState('R') < 0 && g_matchOver) InitGame();
        
        cleardevice();
        Draw();
        FlushBatchDraw();
        Sleep(16);
    }
    EndBatchDraw();
}

int main() {
    srand(time(NULL));
    initgraph(g_width, g_height);
    InitGame();
    GameLoop();
    closegraph();
    return 0;
}

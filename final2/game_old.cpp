#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

static void PlayHit() { PlaySoundA("hit.wav",NULL,SND_ASYNC|SND_NODEFAULT); }
static void PlayClick() { PlaySoundA("click.wav",NULL,SND_ASYNC|SND_NODEFAULT); }

#define WIN_W 1200
#define WIN_H 700
#define MAX_PLATFORMS 20
#define MAX_BULLETS 30
#define PI 3.1415926535

// ===================== Physics Engine =====================
#define PHYS_GRAVITY 0.55
#define PHYS_TERMINAL_VEL 16.0
#define PHYS_GROUND_FRICTION 0.88
#define PHYS_AIR_DRAG 0.97
#define PHYS_KNOCKBACK_DECAY 0.90
#define PHYS_WALL_RESTITUTION 0.25
#define PHYS_INPUT_ACCEL 0.65
#define PHYS_MIN_DIST 45

// ===================== Structs =====================

typedef struct { int x, y, w, h; int dir, minX, maxX, speed; } Platform;

typedef struct { double x, y; double vx, vy; int owner; int active; int bounce; int bounced; int hitCount; } Bullet;

typedef struct { int x, y, w, h, type, active, respawnTimer; } Trap;

typedef struct {
    double x, y;
    double vx, vy;
    int hp, maxHp, jumpCount, facing;
    int attackCD, meleeCD, iframes, dashCD, skillCD, defendCD, defending, defendTimer;
    int onPlatform;
    double knockback;
    double mass;
    int jumpPower, moveSpeed, tripleShot, lifesteal;
    int atkDebuff, spdDebuff;
    int showSkill, showAoe;
    int charId;
    int jumpHeld;
} Fighter;

typedef struct {
    double x, y;
    int active, animFrame, respawn;
} PowerBall;

// ===================== Character Definitions =====================

typedef struct {
    const char* name;
    COLORREF color;
    int hp, speed, jump;
    int meleeDmg, rangedDmg;
    int dashDmg, dashRange;
    int skillDmg, skillRange;
    double mass;
    const char* desc[4];
    void (*drawChar)(int cx, int cy, int dir);
    void (*drawSkillFX)(int cx, int cy, int dir);
} CharDef;

// Forward declarations of draw functions
static void DrawNaruto(int cx, int cy, int dir);
static void DrawSasuke(int cx, int cy, int dir);
static void DrawSakura(int cx, int cy, int dir);
static void DrawSkillRasengan(int cx, int cy, int dir);
static void DrawSkillChidori(int cx, int cy, int dir);
static void DrawSkillCherry(int cx, int cy, int dir);

static const CharDef CHAR_LIST[] = {
    // 0: Naruto
    { "Naruto", RGB(0,180,255), 150, 8, 10, 10, 6, 15, 100, 30, 80, 1.0,
      {"HP150 ATK10/6 RNG+10", "Rasengan: 30dmg", "Passive: regen 5hp/10s", ""},
      DrawNaruto, DrawSkillRasengan },
    // 1: Sasuke
    { "Sasuke", RGB(255,200,0), 150, 10, 10, 9, 10, 15, 100, 25, 90, 0.85,
      {"HP150 ATK9/10 SPD+2", "Chidori: 25dmg pierce", "Bounce bullets", ""},
      DrawSasuke, DrawSkillChidori },
    // 2: Sakura
    { "Sakura", RGB(200,50,200), 140, 8, 10, 8, 8, 15, 60, 15, 90, 0.9,
      {"HP140 Balanced", "Cherry Blossom: 15hp", "Lifesteal +2", "Heal ult"},
      DrawSakura, DrawSkillCherry },
    // 3: Naruto Sennin  (based on naruto_sennin.f)
    { "Sennin", RGB(255,100,0), 170, 10, 14, 12, 8, 18, 120, 35, 90, 1.15,
      {"HP170 SPD10 JMP14", "Sage Rasengan: 35dmg", "Frog Jump", "AOE shockwave"},
      DrawNaruto, DrawSkillRasengan },
    // 4: Sasuke Susanoo (based on sasuke_susanoo.f)
    { "Susanoo", RGB(80,80,255), 160, 10, 10, 8, 12, 20, 130, 40, 100, 1.25,
      {"HP160 RNG12", "Susanoo Arrow: 40dmg", "Armor pierce", "Wide range"},
      DrawSasuke, DrawSkillChidori },
    // 5: Sakura Byakugo (based on sakura_byakugo.f)
    { "Byakugo", RGB(255,60,120), 200, 8, 10, 14, 6, 20, 70, 25, 100, 1.35,
      {"HP200 ATK14 Tank", "Byakugo Heal: +40hp", "Auto-regen", "Durable"},
      DrawSakura, DrawSkillCherry },
};

#define CHAR_COUNT (sizeof(CHAR_LIST)/sizeof(CHAR_LIST[0]))

// ===================== Global State =====================

static int g_width = WIN_W, g_height = WIN_H;
static Fighter g_f[2];
static Platform g_platforms[MAX_PLATFORMS];
static Bullet g_bullets[MAX_BULLETS];
static PowerBall g_powerBall;
static IMAGE g_bg, g_bg_dangai, g_bg_snow;
static int g_score[2], g_wins[2];
static int g_gameOver, g_matchOver, g_selectTalent, g_selectMap;
static int g_roundTimer, g_currentRound;
static int g_zoomFrame, g_winner;
static int g_charChoice[2], g_mapChoice;
static int g_hoverChar[2];
static int g_charRects[6][4];
#define MAX_TRAPS 8
static Trap g_traps[MAX_TRAPS];
static char g_msg[100];

// ===================== Drawing Helpers =====================

static void FillRect(int x1, int y1, int x2, int y2) {
    solidrectangle(x1, y1, x2, y2);
}
static void DrawCircle(int cx, int cy, int r) { solidcircle(cx, cy, r); }

// ===================== Character Draw Functions =====================

static void DrawNaruto(int cx, int cy, int dir) {
    setfillcolor(RGB(255,200,0)); setlinecolor(RGB(255,200,0));
    DrawCircle(cx, cy-38, 10); DrawCircle(cx-14, cy-34, 8); DrawCircle(cx+14, cy-34, 8);
    DrawCircle(cx-22, cy-28, 7); DrawCircle(cx+22, cy-28, 7);
    DrawCircle(cx-8, cy-42, 6); DrawCircle(cx+8, cy-42, 6);
    DrawCircle(cx-26, cy-22, 5); DrawCircle(cx+26, cy-22, 5);
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22, cx+20, cy-15);
    setfillcolor(RGB(200,200,210)); setlinecolor(RGB(200,200,210));
    FillRect(cx-9, cy-21, cx+9, cy-16);
    setfillcolor(RGB(220,50,50)); DrawCircle(cx, cy-19, 3);
    setfillcolor(RGB(255,215,175)); setlinecolor(RGB(255,215,175));
    FillRect(cx-18, cy-14, cx+18, cy); DrawCircle(cx-16, cy-8, 5); DrawCircle(cx+16, cy-8, 5);
    int eo = (dir>0)?5:-5;
    setfillcolor(RGB(80,150,255)); setlinecolor(RGB(80,150,255));
    DrawCircle(cx+eo-6, cy-10, 4); DrawCircle(cx+eo+6, cy-10, 4);
    setfillcolor(RGB(255,255,255));
    DrawCircle(cx+eo-5, cy-11, 2); DrawCircle(cx+eo+7, cy-11, 2);
    setfillcolor(RGB(255,140,50)); setlinecolor(RGB(255,140,50));
    FillRect(cx-18, cy+1, cx+18, cy+26);
    FillRect(cx-22, cy+4, cx-18, cy+20); FillRect(cx+18, cy+4, cx+22, cy+20);
    setfillcolor(RGB(60,60,160)); FillRect(cx-18, cy+1, cx+18, cy+6);
    setfillcolor(RGB(255,100,0)); FillRect(cx-3, cy+10, cx+3, cy+22);
    setfillcolor(RGB(40,40,40)); FillRect(cx-18, cy+14, cx+18, cy+15);
    setfillcolor(RGB(255,215,175));
    DrawCircle(cx-20, cy-3, 2); DrawCircle(cx+20, cy-3, 2);
    DrawCircle(cx-21, cy-1, 2); DrawCircle(cx+21, cy-1, 2);
    DrawCircle(cx-22, cy+1, 2); DrawCircle(cx+22, cy+1, 2);
}

static void DrawSasuke(int cx, int cy, int dir) {
    setfillcolor(RGB(25,25,50)); setlinecolor(RGB(25,25,50));
    DrawCircle(cx-14, cy-34, 9); DrawCircle(cx+14, cy-34, 9);
    DrawCircle(cx, cy-38, 8);
    DrawCircle(cx-22, cy-28, 7); DrawCircle(cx+22, cy-28, 7);
    DrawCircle(cx-8, cy-44, 5); DrawCircle(cx+8, cy-44, 5);
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22, cx+20, cy-15);
    setfillcolor(RGB(200,200,210)); FillRect(cx-9, cy-21, cx+9, cy-16);
    setfillcolor(RGB(245,235,220)); setlinecolor(RGB(245,235,220));
    FillRect(cx-16, cy-14, cx+16, cy); DrawCircle(cx-15, cy-8, 4); DrawCircle(cx+15, cy-8, 4);
    int eo = (dir>0)?5:-5;
    setfillcolor(RGB(40,40,40)); setlinecolor(RGB(40,40,40));
    DrawCircle(cx+eo-6, cy-10, 3); DrawCircle(cx+eo+6, cy-10, 3);
    setfillcolor(RGB(200,50,50)); DrawCircle(cx+eo-6, cy-10, 1); DrawCircle(cx+eo+6, cy-10, 1);
    setfillcolor(RGB(240,240,245)); setlinecolor(RGB(240,240,245));
    FillRect(cx-18, cy+1, cx+18, cy+26);
    FillRect(cx-22, cy+4, cx-18, cy+20); FillRect(cx+18, cy+4, cx+22, cy+20);
    setfillcolor(RGB(40,40,140)); FillRect(cx-18, cy+1, cx+18, cy+8);
    setfillcolor(RGB(60,60,60)); FillRect(cx-18, cy+14, cx+18, cy+15);
}

static void DrawSakura(int cx, int cy, int dir) {
    setfillcolor(RGB(255,160,200)); setlinecolor(RGB(255,160,200));
    DrawCircle(cx, cy-36, 9);
    DrawCircle(cx-14, cy-32, 8); DrawCircle(cx+14, cy-32, 8);
    DrawCircle(cx-22, cy-26, 7); DrawCircle(cx+22, cy-26, 7);
    DrawCircle(cx-8, cy-42, 6); DrawCircle(cx+8, cy-42, 6);
    FillRect(cx-28, cy-20, cx-24, cy+6); FillRect(cx+24, cy-20, cx+28, cy+6);
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22, cx+20, cy-15);
    setfillcolor(RGB(200,200,210)); FillRect(cx-9, cy-21, cx+9, cy-16);
    setfillcolor(RGB(255,225,210)); setlinecolor(RGB(255,225,210));
    FillRect(cx-16, cy-14, cx+16, cy); DrawCircle(cx-15, cy-8, 4); DrawCircle(cx+15, cy-8, 4);
    int eo = (dir>0)?5:-5;
    setfillcolor(RGB(80,200,120)); setlinecolor(RGB(80,200,120));
    DrawCircle(cx+eo-6, cy-10, 3); DrawCircle(cx+eo+6, cy-10, 3);
    setfillcolor(RGB(255,255,255));
    DrawCircle(cx+eo-5, cy-11, 1); DrawCircle(cx+eo+7, cy-11, 1);
    setfillcolor(RGB(200,120,100)); FillRect(cx-3, cy-3, cx+3, cy-2);
    setfillcolor(RGB(220,50,50)); setlinecolor(RGB(220,50,50));
    FillRect(cx-18, cy+1, cx+18, cy+26);
    FillRect(cx-22, cy+4, cx-18, cy+18); FillRect(cx+18, cy+4, cx+22, cy+18);
    setfillcolor(RGB(255,255,255)); FillRect(cx-18, cy+1, cx+18, cy+7);
}

static void DrawSkillRasengan(int cx, int cy, int dir) {
    setfillcolor(RGB(255,215,0)); setlinecolor(RGB(255,215,0));
    DrawCircle(cx+dir*35, cy, 14);
    setfillcolor(RGB(255,180,50));
    for (int k=0;k<6;k++) {
        float a=k*PI/3;
        DrawCircle(cx+dir*(int)(45*cos(a)), cy+(int)(35*sin(a))-8, 4);
    }
    setfillcolor(RGB(255,100,0)); DrawCircle(cx+dir*50, cy-5, 6);
}

static void DrawSkillChidori(int cx, int cy, int dir) {
    setfillcolor(RGB(200,220,255)); setlinecolor(RGB(200,220,255));
    FillRect(cx+dir*20, cy-3, cx+dir*85, cy+3);
    POINT tip[3]={{cx+dir*90,cy},{cx+dir*82,cy-7},{cx+dir*82,cy+7}};
    solidpolygon(tip,3);
    setfillcolor(RGB(180,150,80)); FillRect(cx+dir*14, cy-7, cx+dir*20, cy+7);
    setfillcolor(RGB(60,40,20)); FillRect(cx+dir*8, cy-2, cx+dir*14, cy+2);
    setfillcolor(RGB(180,200,255));
    for (int k=0;k<3;k++) DrawCircle(cx+dir*(30+k*20), cy, 2);
}

static void DrawSkillCherry(int cx, int cy, int dir) {
    setfillcolor(RGB(255,150,200)); setlinecolor(RGB(255,150,200));
    DrawCircle(cx+dir*35, cy, 18);
    setfillcolor(RGB(255,200,220)); DrawCircle(cx+dir*35, cy, 10);
    setfillcolor(RGB(255,100,200));
    for (int k=0;k<8;k++) {
        float a=k*PI/4;
        DrawCircle(cx+dir*(int)(25*cos(a)), cy+(int)(22*sin(a)), 3);
    }
}

// ===================== Init Functions =====================

void InitPlatforms(int map) {
    for (int i=0;i<MAX_PLATFORMS;i++) g_platforms[i]={0,0,0,0,0,0,0,0};
    if (map==0) {
        // Valley of the End — 峡谷两侧阶梯 + 中央连接
        g_platforms[0]={0,650,1200,60,0,0,0,0};
        g_platforms[1]={60,600,160,20,0,0,0,0};
        g_platforms[2]={980,600,160,20,0,0,0,0};
        g_platforms[3]={30,550,140,20,0,0,0,0};
        g_platforms[4]={1030,550,140,20,0,0,0,0};
        g_platforms[5]={60,500,120,15,0,0,0,0};
        g_platforms[6]={1020,500,120,15,0,0,0,0};
        g_platforms[7]={100,450,100,15,0,0,0,0};
        g_platforms[8]={1000,450,100,15,0,0,0,0};
        g_platforms[9]={400,590,400,20,0,0,0,0};
        g_platforms[10]={350,520,500,20,0,0,0,0};
        g_platforms[11]={420,440,360,20,0,0,0,0};
        g_platforms[12]={300,360,180,15,-1,200,600,3};
        g_platforms[13]={720,360,180,15,1,600,1000,3};
        g_platforms[14]={450,280,300,15,0,0,0,0};
        g_platforms[15]={500,200,200,15,0,0,0,0};
    } else if (map==1) {
        // Dangai — 左侧阶梯陆地 + 右侧浮动孤岛
        g_platforms[0]={0,650,1200,60,0,0,0,0};
        g_platforms[1]={0,590,220,20,0,0,0,0};
        g_platforms[2]={0,540,200,20,0,0,0,0};
        g_platforms[3]={0,490,180,20,0,0,0,0};
        g_platforms[4]={0,440,160,15,0,0,0,0};
        g_platforms[5]={0,390,140,15,0,0,0,0};
        g_platforms[6]={0,340,120,15,0,0,0,0};
        g_platforms[7]={500,580,200,20,0,0,0,0};
        g_platforms[8]={700,520,180,20,-1,600,900,3};
        g_platforms[9]={850,460,200,20,-1,750,1050,3};
        g_platforms[10]={950,400,150,15,0,0,0,0};
        g_platforms[11]={800,340,160,15,1,700,1050,2};
        g_platforms[12]={900,280,120,15,0,0,0,0};
        g_platforms[13]={1000,210,100,15,0,0,0,0};
    } else {
        // Snowfield — 开阔雪原散落平台
        g_platforms[0]={0,650,1200,60,0,0,0,0};
        g_platforms[1]={250,600,200,20,0,0,0,0};
        g_platforms[2]={750,600,200,20,0,0,0,0};
        g_platforms[3]={500,550,200,20,0,0,0,0};
        g_platforms[4]={100,500,160,20,0,0,0,0};
        g_platforms[5]={940,500,160,20,0,0,0,0};
        g_platforms[6]={350,480,200,20,0,0,0,0};
        g_platforms[7]={650,480,200,20,0,0,0,0};
        g_platforms[8]={500,430,200,20,0,0,0,0};
        g_platforms[9]={200,380,160,15,0,0,0,0};
        g_platforms[10]={840,380,160,15,0,0,0,0};
        g_platforms[11]={500,320,200,15,0,0,0,0};
        g_platforms[12]={300,260,120,15,0,0,0,0};
        g_platforms[13]={780,260,120,15,0,0,0,0};
        g_platforms[14]={500,190,200,15,0,0,0,0};
    }
}

void InitTraps(int map) {
    for (int i=0;i<MAX_TRAPS;i++) g_traps[i]={0,0,0,0,0,0,0};
    if (map==0) {
        // Valley of the End — 陷阱分布在高处和移动平台, 惩罚纵身攀爬
        g_traps[0]={220,365,30,30,0,1,0};
        g_traps[1]={450,250,30,30,2,1,0};
        g_traps[2]={750,130,30,30,1,1,0};
    } else if (map==1) {
        // Dangai — 陷阱集中在右侧悬崖区, 高风险高回报
        g_traps[0]={700,460,30,30,2,1,0};
        g_traps[1]={900,340,30,30,1,1,0};
        g_traps[2]={1000,100,30,30,0,1,0};
    } else {
        // Snowfield — 陷阱隐藏在开阔雪原的平台上
        g_traps[0]={450,250,30,30,2,1,0};
        g_traps[1]={100,200,30,30,1,1,0};
        g_traps[2]={950,200,30,30,0,1,0};
    }
}

void InitFighter(Fighter* f, int id, int side) {
    const CharDef* cd = &CHAR_LIST[id];
    f->charId = id;
    f->x = side==0 ? 150 : 1050;
    f->y = 550;
    f->vx = 0; f->vy = 0;
    f->hp = cd->hp;
    f->maxHp = cd->hp;
    f->jumpCount = 0;
    f->facing = side==0 ? 1 : -1;
    f->attackCD = 0; f->meleeCD = 0; f->iframes = 0; f->dashCD = 0; f->skillCD = 0; f->defendCD = 0; f->defending = 0;
    f->showSkill = 0; f->showAoe = 0;
    f->onPlatform = 0; f->knockback = 0;
    f->mass = cd->mass;
    f->jumpPower = cd->jump;
    f->moveSpeed = cd->speed;
    f->tripleShot = 0; f->lifesteal = 0;
    f->atkDebuff = 0; f->spdDebuff = 0;
    f->defendTimer = 0;
    f->jumpHeld = 0;
}

void InitGame() {
    g_selectMap = 1; g_mapChoice = 0;
    g_selectTalent = 0;
    g_charChoice[0] = 0; g_charChoice[1] = 0;
    g_hoverChar[0] = 0; g_hoverChar[1] = 0;
    g_score[0] = 0; g_score[1] = 0;
    g_wins[0] = 0; g_wins[1] = 0;
    g_gameOver = 0; g_matchOver = 0;
    g_roundTimer = 3600;
    g_currentRound = 1;
    g_zoomFrame = 0; g_winner = 0;
    sprintf(g_msg, "P1: WASD+J/K/L  P2: Arrows+Num1/2/3");
    InitPlatforms(g_mapChoice);
    InitTraps(g_mapChoice);
    for (int i=0;i<MAX_BULLETS;i++) g_bullets[i].active=0;
    g_powerBall.x=600; g_powerBall.y=250;
    g_powerBall.active=1; g_powerBall.animFrame=0; g_powerBall.respawn=0;
}

// ===================== Game Logic =====================

void SpawnBullet(int owner, int isMelee, int vyOff) {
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

static int OnPlatform(Fighter* f) {
    for (int i=0;i<MAX_PLATFORMS;i++) {
        Platform* p = &g_platforms[i];
        if (p->w>0 && f->x+15>p->x && f->x-15<p->x+p->w &&
            f->y+25>=p->y && f->y+25<=p->y+10 && f->vy >= 0) {
            f->y = p->y - 25;
            f->vy = 0;
            f->jumpCount = 0;
            f->onPlatform = 1;
            if (p->speed>0) f->x += p->dir * p->speed;
            return 1;
        }
    }
    return 0;
}

void UpdateFighter(int idx, int enemyIdx) {
    Fighter* f = &g_f[idx];
    Fighter* e = &g_f[enemyIdx];
    if (f->iframes>0) f->iframes--;
    if (f->attackCD>0) f->attackCD--;
    if (f->meleeCD>0) f->meleeCD--;
    if (f->skillCD>0) f->skillCD--;
    if (f->showAoe>0) f->showAoe--;

    // Variable jump height — holding jump extends upward momentum
    if (f->jumpHeld > 0 && f->vy < 0) {
        f->vy *= 0.96;
        f->jumpHeld--;
    }

    // Gravity with terminal velocity
    f->vy += PHYS_GRAVITY;
    if (f->vy > PHYS_TERMINAL_VEL) f->vy = PHYS_TERMINAL_VEL;

    // Physics-based knockback decay
    if (f->onPlatform) {
        f->knockback *= PHYS_KNOCKBACK_DECAY;
    } else {
        f->knockback *= PHYS_AIR_DRAG;
    }
    if (fabs(f->knockback) < 0.3) f->knockback = 0;

    // Apply movement (input velocity + knockback)
    f->x += f->vx + f->knockback;
    f->y += f->vy;

    // Wall collision with restitution (bounce off walls)
    if (f->x < 20) { f->x = 20; f->vx = 0; f->knockback = -f->knockback * PHYS_WALL_RESTITUTION; }
    if (f->x > g_width-20) { f->x = g_width-20; f->vx = 0; f->knockback = -f->knockback * PHYS_WALL_RESTITUTION; }

    f->onPlatform = 0;
    OnPlatform(f);

    // Ground collision
    if (f->y > 680) {
        f->y = 680;
        f->vy = 0;
        f->knockback *= PHYS_GROUND_FRICTION;
        f->jumpCount = 0;
        f->onPlatform = 1;
    }
}

// Push fighters apart when they overlap (physical collision)
static void PushFighters() {
    double dx = g_f[1].x - g_f[0].x;
    double dist = fabs(dx);
    if (dist < PHYS_MIN_DIST && dist > 0.1) {
        double push = (PHYS_MIN_DIST - dist) * 0.5;
        double dir = dx > 0 ? 1 : -1;
        g_f[0].x -= dir * push;
        g_f[1].x += dir * push;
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

void UpdatePlatforms() {
    for (int i=1;i<MAX_PLATFORMS;i++) {
        Platform* p = &g_platforms[i];
        if (p->speed>0) {
            p->x += p->dir * p->speed;
            if (p->x<=p->minX || p->x+p->w>=p->maxX) p->dir*=-1;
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
    // Reflect enemy bullets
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
    // Dash forward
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
        // Byakugo heal
        if (f->charId==5) {
            int heal = (f->maxHp-f->hp)/3;
            if (heal>0) { f->hp+=heal; if(f->hp>f->maxHp) f->hp=f->maxHp; }
        }
        // Sennin shockwave
        if (f->charId==3) e->vy = -8;
        // Susanoo armor pierce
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
    // Smooth acceleration toward target velocity
    double targetVx = 0;
    if (GetAsyncKeyState(kLeft)<0)  { targetVx = -f->moveSpeed*(f->spdDebuff>0?80:100)/100; f->facing=-1; }
    if (GetAsyncKeyState(kRight)<0) { targetVx = f->moveSpeed*(f->spdDebuff>0?80:100)/100; f->facing=1; }
    f->vx += (targetVx - f->vx) * PHYS_INPUT_ACCEL;
    // Variable jump: track hold time for extended jump height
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

// ===================== Drawing =====================

void DrawCharacter(int idx) {
    Fighter* f = &g_f[idx];
    const CharDef* cd = &CHAR_LIST[f->charId];
    if (f->iframes%6>=3) return;
    int cx=(int)f->x, cy=(int)f->y, dir=f->facing;
    cd->drawChar(cx, cy, dir);
    if (f->showSkill>0&&f->showSkill<600) cd->drawSkillFX(cx, cy, dir);
    if (f->showAoe>0) { setlinecolor(RGB(255,80,180)); circle(cx,cy,90); }
}

void DrawBullets() {
    for (int i=0;i<MAX_BULLETS;i++) {
        if (!g_bullets[i].active) continue;
        Fighter* s = &g_f[g_bullets[i].owner];
        int bx=(int)g_bullets[i].x, by=(int)g_bullets[i].y;
        double vx=g_bullets[i].vx, vy=g_bullets[i].vy;
        double len=sqrt(vx*vx+vy*vy); if(len<1)len=1;
        double nx=vx/len, ny=vy/len;
        if (s->charId==1||s->charId==4) {
            setfillcolor(RGB(200,220,255)); setlinecolor(RGB(200,220,255));
            POINT bl[3]={{bx+(int)(nx*28),by+(int)(ny*28)},{bx+(int)(-nx*2-ny*2),by+(int)(-ny*2+nx*2)},{bx+(int)(-nx*2+ny*2),by+(int)(-ny*2-nx*2)}};
            solidpolygon(bl,3);
            setfillcolor(RGB(180,150,80)); setlinecolor(RGB(180,150,80));
            POINT gd[4]={{bx+(int)(-nx*1-ny*5),by+(int)(-ny*1+nx*5)},{bx+(int)(-nx*1+ny*5),by+(int)(-ny*1-nx*5)},{bx+(int)(-nx*3+ny*5),by+(int)(-ny*3-nx*5)},{bx+(int)(-nx*3-ny*5),by+(int)(-ny*3+nx*5)}};
            solidpolygon(gd,4);
            setfillcolor(RGB(60,40,20)); setlinecolor(RGB(60,40,20));
            POINT hd[4]={{bx+(int)(-nx*3-ny*1),by+(int)(-ny*3+nx*1)},{bx+(int)(-nx*3+ny*1),by+(int)(-ny*3-nx*1)},{bx+(int)(-nx*8+ny*1),by+(int)(-ny*8-nx*1)},{bx+(int)(-nx*8-ny*1),by+(int)(-ny*8+nx*1)}};
            solidpolygon(hd,4);
        } else {
            bool fast=fabs(g_bullets[i].vx)>10;
            setfillcolor(fast?RGB(255,255,0):RGB(200,200,200));
            setlinecolor(fast?RGB(255,255,0):RGB(200,200,200));
            int blen=fast?12:8;
            POINT bl[3]={{bx+(int)(nx*blen),by+(int)(ny*blen)},{bx+(int)(-nx*4-ny*4),by+(int)(-ny*4+nx*4)},{bx+(int)(-nx*4+ny*4),by+(int)(-ny*4-nx*4)}};
            solidpolygon(bl,3);
            setfillcolor(RGB(120,80,40)); setlinecolor(RGB(120,80,40));
            POINT hd[4]={{bx+(int)(-nx*4-ny*2),by+(int)(-ny*4+nx*2)},{bx+(int)(-nx*8-ny*2),by+(int)(-ny*8+nx*2)},{bx+(int)(-nx*8+ny*2),by+(int)(-ny*8-nx*2)},{bx+(int)(-nx*4+ny*2),by+(int)(-ny*4-nx*2)}};
            solidpolygon(hd,4);
            setfillcolor(RGB(180,180,180)); setlinecolor(RGB(180,180,180));
            DrawCircle(bx+(int)(-nx*9),by+(int)(-ny*9),2);
            if (fast) { setfillcolor(RGB(255,200,50)); setlinecolor(RGB(255,200,50)); DrawCircle(bx-(int)(nx*4),by-(int)(ny*4),3); }
        }
    }
}

void DrawHUD() {
    for (int p=0;p<2;p++) {
        int bx=p==0?50:800;
        COLORREF c=CHAR_LIST[g_f[p].charId].color;
        setfillcolor(c); FillRect(bx,20,bx+g_f[p].hp*2,40);
        char buf[100];
        sprintf(buf,"P%d: %d/%d",p+1,g_f[p].hp,g_f[p].maxHp);
        settextcolor(RGB(255,255,255)); outtextxy(bx,45,buf);
        if (g_f[p].atkDebuff>0) { settextcolor(RGB(200,50,50)); outtextxy(bx,65,"ATK-20%"); }
        if (g_f[p].spdDebuff>0) { settextcolor(RGB(50,50,200)); outtextxy(bx+80,65,"SPD-20%"); }
        if (g_f[p].showSkill>=600) {
            settextcolor(RGB(255,215,0));
            outtextxy(bx,85,"POWER!");
            sprintf(buf,"%d",(g_f[p].showSkill-600)/60);
            outtextxy(bx+50,85,buf);
        }
    }
    settextcolor(RGB(255,255,0)); outtextxy(250,20,g_msg);
    char buf[100];
    sprintf(buf,"Round %d   %d",g_currentRound,g_roundTimer/60);
    setfillcolor(RGB(40,40,60)); FillRect(480,10,720,60);
    setbkmode(TRANSPARENT); settextcolor(RGB(255,255,0));
    outtextxy(490,18,buf);
    setfillcolor(RGB(60,40,40)); FillRect(530,55,670,100);
    settextcolor(RGB(255,255,255));
    sprintf(buf,"%d : %d",g_wins[0],g_wins[1]);
    outtextxy(560,60,buf);
}

void DrawWinner(int cx, int cy, int charId) {
    int wx=cx, wy=cy;
    if (charId==0||charId==3) {
        setfillcolor(RGB(255,200,0)); setlinecolor(RGB(255,200,0));
        DrawCircle(wx,wy-78,24); DrawCircle(wx-44,wy-68,20); DrawCircle(wx+44,wy-68,20);
        DrawCircle(wx-30,wy-86,18); DrawCircle(wx+30,wy-86,18);
        DrawCircle(wx-52,wy-50,16); DrawCircle(wx+52,wy-50,16);
        setfillcolor(RGB(255,215,175)); setlinecolor(RGB(255,215,175));
        DrawCircle(wx,wy,60);
        setfillcolor(RGB(20,50,140)); FillRect(wx-64,wy-34,wx+64,wy-16);
        setfillcolor(RGB(200,200,210)); FillRect(wx-24,wy-32,wx+24,wy-18);
        setfillcolor(RGB(220,50,50)); DrawCircle(wx,wy-25,6);
        setfillcolor(RGB(80,150,255)); setlinecolor(RGB(80,150,255));
        DrawCircle(wx-24,wy+4,10); DrawCircle(wx+24,wy+4,10);
        setfillcolor(RGB(255,255,255)); DrawCircle(wx-22,wy+2,3); DrawCircle(wx+26,wy+2,3);
        setfillcolor(RGB(180,130,100));
        for (int k=0;k<3;k++) { int wy2=wy+8+k*10; FillRect(wx-70,wy2,wx-54,wy2+2); FillRect(wx+54,wy2,wx+70,wy2+2); }
        setfillcolor(RGB(200,100,80)); FillRect(wx-8,wy+34,wx+8,wy+38);
        setfillcolor(RGB(255,140,50)); setlinecolor(RGB(255,140,50));
        FillRect(wx-56,wy+44,wx+56,wy+116); FillRect(wx-64,wy+48,wx-56,wy+80); FillRect(wx+56,wy+48,wx+64,wy+80);
        setfillcolor(RGB(60,60,160)); FillRect(wx-56,wy+44,wx+56,wy+58);
        setfillcolor(RGB(255,100,0)); FillRect(wx-4,wy+70,wx+4,wy+96);
        setfillcolor(RGB(40,40,40)); FillRect(wx-56,wy+88,wx+56,wy+90);
    } else if (charId==1||charId==4) {
        setfillcolor(RGB(30,30,55)); setlinecolor(RGB(30,30,55));
        DrawCircle(wx,wy-76,26); DrawCircle(wx-42,wy-64,22); DrawCircle(wx+42,wy-64,22);
        DrawCircle(wx-28,wy-84,18); DrawCircle(wx+28,wy-84,18);
        DrawCircle(wx-54,wy-46,16); DrawCircle(wx+54,wy-46,16);
        setfillcolor(RGB(245,235,220)); setlinecolor(RGB(245,235,220));
        DrawCircle(wx,wy,58);
        setfillcolor(RGB(20,50,140)); FillRect(wx-64,wy-34,wx+64,wy-16);
        setfillcolor(RGB(200,200,210)); FillRect(wx-24,wy-32,wx+24,wy-18);
        setfillcolor(RGB(40,40,55)); setlinecolor(RGB(40,40,55));
        DrawCircle(wx-24,wy+2,9); DrawCircle(wx+24,wy+2,9);
        setfillcolor(RGB(200,50,50)); DrawCircle(wx-24,wy+2,3); DrawCircle(wx+24,wy+2,3);
        setfillcolor(RGB(240,240,245)); setlinecolor(RGB(240,240,245));
        FillRect(wx-56,wy+44,wx+56,wy+116); FillRect(wx-64,wy+48,wx-56,wy+80); FillRect(wx+56,wy+48,wx+64,wy+80);
        setfillcolor(RGB(40,40,140)); FillRect(wx-56,wy+44,wx+56,wy+60);
        setfillcolor(RGB(60,60,60)); FillRect(wx-56,wy+86,wx+56,wy+88);
    } else {
        setfillcolor(RGB(255,180,200)); setlinecolor(RGB(255,180,200));
        DrawCircle(wx,wy-74,26); DrawCircle(wx-40,wy-64,22); DrawCircle(wx+40,wy-64,22);
        DrawCircle(wx,wy-82,20);
        FillRect(wx-66,wy-56,wx-50,wy-2); FillRect(wx+50,wy-56,wx+66,wy-2);
        setfillcolor(RGB(255,225,210)); setlinecolor(RGB(255,225,210));
        DrawCircle(wx,wy,58);
        setfillcolor(RGB(20,50,140)); FillRect(wx-64,wy-34,wx+64,wy-16);
        setfillcolor(RGB(200,200,210)); FillRect(wx-24,wy-32,wx+24,wy-18);
        setfillcolor(RGB(80,200,120)); setlinecolor(RGB(80,200,120));
        DrawCircle(wx-24,wy+2,10); DrawCircle(wx+24,wy+2,10);
        setfillcolor(RGB(255,255,255)); DrawCircle(wx-22,wy,3); DrawCircle(wx+26,wy,3);
        setfillcolor(RGB(200,100,80)); FillRect(wx-6,wy+34,wx+6,wy+37);
        setfillcolor(RGB(220,50,50)); setlinecolor(RGB(220,50,50));
        FillRect(wx-56,wy+44,wx+56,wy+116); FillRect(wx-64,wy+48,wx-56,wy+76); FillRect(wx+56,wy+48,wx+64,wy+76);
        setfillcolor(RGB(255,255,255)); FillRect(wx-56,wy+44,wx+56,wy+56);
    }
}

static int g_mapRects[3][4];

void DrawMapSelect() {
    IMAGE* mapImgs[] = {&g_bg,&g_bg_dangai,&g_bg_snow};
    putimage(0,0,mapImgs[g_mapChoice]);
    setfillcolor(0x80000000); FillRect(0,0,g_width,g_height);
    settextstyle(36,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255)); outtextxy(450,60,"SELECT MAP");
    const char* mapNames[] = {"Valley of the End","Dangai","Snowfield"};
    int th=200, tw=320, tx0=20, ty0=110, gap=50;
    for (int i=0;i<3;i++) {
        int x=tx0+i*(tw+gap), y=ty0;
        putimage(x, y, tw, th, mapImgs[i], 0, 0);
        setlinecolor(g_mapChoice==i?RGB(255,215,0):RGB(100,100,100));
        setfillcolor(g_mapChoice==i?0x1EFFD700:0x40000000);
        FillRect(x-4, y-4, x+tw+4, y+th+4);
        putimage(x, y, tw, th, mapImgs[i], 0, 0);
        rectangle(x-4, y-4, x+tw+4, y+th+4);
        settextstyle(24,0,"Arial");
        settextcolor(g_mapChoice==i?RGB(255,215,0):RGB(200,200,200));
        outtextxy(x+tw/2-60, y+th+12, mapNames[i]);
        g_mapRects[i][0]=x-4; g_mapRects[i][1]=y-4; g_mapRects[i][2]=x+tw+4; g_mapRects[i][3]=y+th+4;
    }
    settextstyle(24,0,"Arial"); settextcolor(RGB(200,200,200));
    outtextxy(300,500,"Arrows / Mouse to choose     Enter / Click to confirm");
}

void DrawTalentScreen() {
    setfillcolor(RGB(20,20,35)); FillRect(0,0,g_width,g_height);
    settextstyle(30,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255)); outtextxy(100,30,"SELECT CHARACTER");
    int listW=520, preX=560, preY=60, preW=600, preH=580;
    setfillcolor(RGB(30,30,50)); FillRect(preX,preY,preX+preW,preY+preH);
    int ci = (g_hoverChar[0]>=0)?g_hoverChar[0]:0;
    const CharDef* cd = &CHAR_LIST[ci];
    int cx=preX+300, cy=preY+260, scale=3;
    setfillcolor(RGB(15,15,25)); FillRect(preX+60,preY+30,preX+540,preY+470);
    cd->drawChar(cx, cy, 1);
    settextstyle(36,0,"Arial");
    settextcolor(cd->color); outtextxy(preX+60,preY+490,cd->name);
    settextstyle(18,0,"Arial"); settextcolor(RGB(200,200,200));
    char stat[128]; sprintf(stat,"HP:%d  SPD:%d  JMP:%d  ATK:%d/%d  SKILL:%d",
        cd->hp,cd->speed,cd->jump,cd->meleeDmg,cd->rangedDmg,cd->skillDmg);
    outtextxy(preX+60,preY+530,stat);
    for (int i=0;i<(int)CHAR_COUNT;i++) {
        int col=i%3, row=i/3;
        int x=30+col*170, y=80+row*200;
        const CharDef* ch = &CHAR_LIST[i];
        int chosen = (g_charChoice[0]==i+1||g_charChoice[1]==i+1);
        int hover = (g_hoverChar[0]==i || g_hoverChar[1]==i);
        setlinecolor(chosen?RGB(255,215,0):hover?RGB(100,180,255):RGB(50,50,70));
        setfillcolor(chosen?0x1EFFD700:hover?0x1E64B4FF:RGB(40,40,55));
        FillRect(x,y,x+155,y+185);
        ch->drawChar(x+75, y+80, 1);
        settextstyle(18,0,"Arial");
        settextcolor(ch->color); outtextxy(x+10,y+140,ch->name);
        char buf[20]; sprintf(buf,"%d. %s",i+1,ch->name);
        g_charRects[i][0]=x; g_charRects[i][1]=y; g_charRects[i][2]=x+155; g_charRects[i][3]=y+185;
    }
    settextstyle(22,0,"Arial");
    settextcolor(RGB(0,180,255)); outtextxy(30,680,"P1: 1-6");
    settextcolor(RGB(255,200,0)); outtextxy(200,680,"P2: 7-9/4-6");
    settextcolor(RGB(200,200,200)); outtextxy(500,680,"Click to select");
}

void DrawGame() {
    setfillcolor(RGB(25,25,45)); FillRect(0,0,g_width,g_height);
    IMAGE* mapImgs[] = {&g_bg,&g_bg_dangai,&g_bg_snow};
    putimage(0,0,mapImgs[g_mapChoice]);
    // 地图独有障碍 / 地面装饰
    if (g_mapChoice==0) {
        // Valley of the End — 峡谷瀑布, 岩石柱
        setfillcolor(RGB(60,55,45));
        FillRect(0,655,1200,680);
        setfillcolor(RGB(120,160,200));
        for (int fy=40;fy<650;fy+=60) DrawCircle(600,fy,12-(fy%120)*0.04);
        setfillcolor(RGB(80,70,50));
        DrawCircle(60,620,40); DrawCircle(1140,620,40);
        DrawCircle(100,500,25); DrawCircle(1100,500,25);
    } else if (g_mapChoice==1) {
        // Dangai — 断崖深渊, 左侧陆地右侧虚空
        setfillcolor(RGB(40,35,30));
        FillRect(0,655,1200,680);
        setfillcolor(RGB(10,5,30));
        FillRect(280,0,1200,660);
        setfillcolor(RGB(80,60,40));
        FillRect(260,0,280,660);
        setfillcolor(RGB(60,40,20));
        FillRect(240,0,260,660);
        setfillcolor(RGB(120,100,255));
        for (int sy=0;sy<660;sy+=40) DrawCircle(300+(sy%80),sy,3);
    } else {
        // Snowfield — 雪原冰地, 雪堆
        setfillcolor(RGB(60,60,80));
        FillRect(0,655,1200,680);
        setfillcolor(RGB(70,90,110));
        for (int sx=50;sx<1200;sx+=200) {
            for (int sy=640;sy>600;sy-=5) DrawCircle(sx+(sy%25),sy,15);
        }
        setfillcolor(RGB(80,100,130));
        DrawCircle(150,580,30); DrawCircle(1050,580,30);
        DrawCircle(350,500,20); DrawCircle(850,500,20);
    }
    for (int i=0;i<MAX_PLATFORMS;i++) {
        if (g_platforms[i].w>0) {
            COLORREF platColor;
            if (g_mapChoice==0) platColor = (i%2==0)?RGB(110,85,55):RGB(130,100,65);
            else if (g_mapChoice==1) platColor = (i%2==0)?RGB(80,55,40):RGB(100,65,45);
            else platColor = (i%2==0)?RGB(140,150,165):RGB(160,170,185);
            setfillcolor(platColor);
            setlinecolor(platColor);
            FillRect(g_platforms[i].x,g_platforms[i].y,g_platforms[i].x+g_platforms[i].w,g_platforms[i].y+g_platforms[i].h);
            // 平台边缘亮线
            setfillcolor(RGB(255,255,255));
            FillRect(g_platforms[i].x,g_platforms[i].y,g_platforms[i].x+g_platforms[i].w,g_platforms[i].y+3);
        }
    }
    // 悬崖警示区 (Dangai)
    if (g_mapChoice==1) {
        for (int fy=100;fy<660;fy+=60) {
            setfillcolor(0x78FF3232);
            FillRect(270,fy,285,fy+30);
            FillRect(275,fy,280,fy+30);
        }
    } else if (g_mapChoice==2) {
        // 雪地冰晶闪烁
        setfillcolor(0x50C8E6FF);
        for (int fx=0;fx<1200;fx+=80+(g_roundTimer/10)%40) {
            FillRect(fx,648,fx+3,652);
            FillRect(fx+35,650,fx+38,654);
        }
    }
    if (g_powerBall.active) {
        int r=20+(g_powerBall.animFrame/10)%2*5;
        setfillcolor(RGB(255,215,0)); setlinecolor(RGB(255,215,0));
        DrawCircle((int)g_powerBall.x,(int)g_powerBall.y,r);
        setfillcolor(RGB(255,255,100)); DrawCircle((int)g_powerBall.x,(int)g_powerBall.y,10);
    }
    DrawBullets();
    for (int i=0;i<MAX_TRAPS;i++) {
        if (!g_traps[i].active) continue;
        int t=g_traps[i].type;
        setfillcolor(t==0?RGB(200,50,50):t==1?RGB(50,50,200):RGB(0,200,0));
        setlinecolor(RGB(255,255,255));
        int px=g_traps[i].x, py=g_traps[i].y, sz=30;
        for (int r=sz;r>0;r-=6) DrawCircle(px,py,r);
        setfillcolor(RGB(255,255,255)); settextstyle(20,0,"Arial");
        char tc[2]={t==0?'A':t==1?'S':'H',0};
        outtextxy(px-6,py-10,tc);
    }
    DrawCharacter(0);
    DrawCharacter(1);
    DrawHUD();
}

void DrawGameOver() {
    int winnerId = g_f[g_winner-1].charId;
    int cx=g_width/2, cy=g_height/2-20;
    double zp=fmin(1.0,g_zoomFrame/12.0);
    double sz=0.2+0.8*zp;
    setfillcolor(RGB(5,5,15)); FillRect(0,0,g_width,g_height);
    for (int r=280;r>0;r-=15) {
        int b=(int)(20-(280-r)*0.06); if(b<0)b=0;
        setfillcolor(RGB(b/3,b/3,b));
        DrawCircle(cx,cy-10,(int)(r*sz));
    }
    DrawWinner(cx,cy-10,winnerId);
    settextstyle(56,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,215,0));
    char buf[100];
    if (g_matchOver) outtextxy(cx-120,cy+130,"CHAMPION!");
    else { sprintf(buf,"ROUND %d",g_currentRound); outtextxy(cx-90,cy+130,buf); }
    settextstyle(36,0,"Arial"); settextcolor(RGB(0,180,255));
    if (g_winner==1) outtextxy(cx-70,cy+170,"Player 1 Wins!");
    else outtextxy(cx-70,cy+170,"Player 2 Wins!");
    settextstyle(24,0,"Arial"); settextcolor(RGB(180,180,180));
    if (g_matchOver) outtextxy(cx-80,cy+210,"Press R to restart");
    else outtextxy(cx-100,cy+210,"Press R for next round");
}

// ===================== Main Game Loop =====================

void GameLoop() {
    BeginBatchDraw();
    DWORD lastTick = GetTickCount();
    while (1) {
        if (GetAsyncKeyState(VK_ESCAPE)<0) {
            PlayClick();
            mciSendStringA("close battlemusic",NULL,0,NULL);
            mciSendStringA("close winmusic",NULL,0,NULL);
            InitGame(); Sleep(200);
        }
        if (g_selectMap) {
            if (GetAsyncKeyState(VK_LEFT)<0) { g_mapChoice=(g_mapChoice+2)%3; PlayClick(); Sleep(200); }
            if (GetAsyncKeyState(VK_RIGHT)<0) { g_mapChoice=(g_mapChoice+1)%3; PlayClick(); Sleep(200); }
            if (GetAsyncKeyState(VK_RETURN)<0) {
                g_selectMap=0; g_selectTalent=1; PlayClick(); Sleep(200);
            }
            if (MouseHit()) {
                MOUSEMSG msg = GetMouseMsg();
                if (msg.uMsg==WM_LBUTTONDOWN) {
                    for (int i=0;i<3;i++) {
                        if (msg.x>=g_mapRects[i][0] && msg.x<=g_mapRects[i][2] &&
                            msg.y>=g_mapRects[i][1] && msg.y<=g_mapRects[i][3]) {
                            g_mapChoice=i; g_selectMap=0; g_selectTalent=1; PlayClick();
                        }
                    }
                }
            }
        } else if (g_selectTalent) {
            g_hoverChar[0]=-1; g_hoverChar[1]=-1;
            if (MouseHit()) {
                MOUSEMSG msg = GetMouseMsg();
                for (int i=0;i<(int)CHAR_COUNT;i++) {
                    if (msg.x>=g_charRects[i][0] && msg.x<=g_charRects[i][2] &&
                        msg.y>=g_charRects[i][1] && msg.y<=g_charRects[i][3]) {
                        g_hoverChar[0]=i; g_hoverChar[1]=i;
                        if (msg.uMsg==WM_LBUTTONDOWN) {
                            if (g_charChoice[0]==0) { g_charChoice[0]=i+1; g_f[0].charId=i; PlayClick(); }
                            else if (g_charChoice[1]==0) { g_charChoice[1]=i+1; g_f[1].charId=i; PlayClick(); }
                        }
                    }
                }
            }
            int keys1[]={'1','2','3','4','5','6'};
            int keys2[]={VK_NUMPAD7,VK_NUMPAD8,VK_NUMPAD9,VK_NUMPAD4,VK_NUMPAD5,VK_NUMPAD6};
            for (int i=0;i<(int)CHAR_COUNT;i++) {
                if (g_charChoice[0]==0&&GetAsyncKeyState(keys1[i])<0) {
                    g_charChoice[0]=i+1;
                    g_f[0].charId = i; PlayClick();
                }
                if (g_charChoice[1]==0&&GetAsyncKeyState(keys2[i])<0) {
                    g_charChoice[1]=i+1;
                    g_f[1].charId = i; PlayClick();
                }
            }
            if (g_charChoice[0]>0&&g_charChoice[1]>0) {
                g_selectTalent=0;
                InitFighter(&g_f[0],g_f[0].charId,0);
                InitFighter(&g_f[1],g_f[1].charId,1);
                mciSendStringA("open \"bgm/naruto.mp3\" alias battlemusic",NULL,0,NULL);
                mciSendStringA("play battlemusic repeat",NULL,0,NULL);
                mciSendStringA("setaudio battlemusic volume to 500",NULL,0,NULL);
            }
        } else if (!g_gameOver&&!g_matchOver) {
            HandleInput(0,1);
            HandleInput(1,0);
            UpdatePlatforms();
            UpdatePowerBall();
            UpdateFighter(0,1);
            UpdateFighter(1,0);
            PushFighters();
            UpdateBullets();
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
            DWORD now=GetTickCount();
            int elapsed=(int)((now-lastTick)/16);
            lastTick+=elapsed*16;
            if (elapsed>5) elapsed=5;
            while (elapsed-->0) {
                g_roundTimer--;
                // Naruto/Sennin passive regen
                if (g_roundTimer%600==0&&g_roundTimer>0) {
                    for (int p=0;p<2;p++) {
                        if ((g_f[p].charId==0||g_f[p].charId==3)&&g_f[p].hp<g_f[p].maxHp) {
                            g_f[p].hp+=5; if(g_f[p].hp>g_f[p].maxHp) g_f[p].hp=g_f[p].maxHp;
                        }
                        // Byakugo auto regen
                        if (g_f[p].charId==5&&g_f[p].hp<g_f[p].maxHp) {
                            g_f[p].hp+=3; if(g_f[p].hp>g_f[p].maxHp) g_f[p].hp=g_f[p].maxHp;
                        }
                    }
                }
            }
            if (g_roundTimer<=0||g_f[0].hp<=0||g_f[1].hp<=0) {
                if (!g_gameOver) {
                    g_gameOver=1; g_zoomFrame=0;
                    if (g_f[0].hp>0&&g_f[1].hp<=0) { g_wins[0]++; g_winner=1; }
                    else if (g_f[1].hp>0&&g_f[0].hp<=0) { g_wins[1]++; g_winner=2; }
                    else if (g_f[0].hp>g_f[1].hp) { g_wins[0]++; g_winner=1; }
                    else if (g_f[1].hp>g_f[0].hp) { g_wins[1]++; g_winner=2; }
                    mciSendStringA("close battlemusic",NULL,0,NULL);
                    mciSendStringA("close winmusic",NULL,0,NULL);
                    mciSendStringA("open \"bgm/win.mp3\" alias winmusic",NULL,0,NULL);
                    mciSendStringA("play winmusic",NULL,0,NULL);
                }
            }
        }
        if (g_gameOver) {
            g_zoomFrame++;
            if (g_wins[0]>=2||g_wins[1]>=2) {
                g_matchOver=1;
            } else if (GetAsyncKeyState('R')<0) {
                mciSendStringA("close winmusic",NULL,0,NULL);
                mciSendStringA("close battlemusic",NULL,0,NULL);
                mciSendStringA("open \"bgm/naruto.mp3\" alias battlemusic",NULL,0,NULL);
                mciSendStringA("play battlemusic repeat",NULL,0,NULL);
                mciSendStringA("setaudio battlemusic volume to 500",NULL,0,NULL);
                g_currentRound++;
                lastTick=GetTickCount();
                InitFighter(&g_f[0],g_f[0].charId,0);
                InitFighter(&g_f[1],g_f[1].charId,1);
                g_roundTimer=3600;
                g_gameOver=0;
            }
        }
        if (GetAsyncKeyState('R')<0&&g_matchOver) {
            mciSendStringA("close winmusic",NULL,0,NULL);
            mciSendStringA("close battlemusic",NULL,0,NULL);
            InitGame();
        }
        {
            RECT rc; GetClientRect(GetHWnd(),&rc);
            if (rc.right!=g_width||rc.bottom!=g_height) { g_width=rc.right; g_height=rc.bottom; }
        }
        cleardevice();
        if (g_selectMap) DrawMapSelect();
        else if (g_selectTalent) DrawTalentScreen();
        else if (g_gameOver) { DrawGame(); DrawGameOver(); }
        else DrawGame();
        FlushBatchDraw();
        Sleep(16);
    }
    EndBatchDraw();
}

int main() {
    srand((unsigned)time(NULL));
    {
        char exePath[260];
        GetModuleFileNameA(NULL,exePath,260);
        char* ls=strrchr(exePath,'\\');
        if(ls){*ls=0;SetCurrentDirectoryA(exePath);}
    }
    initgraph(g_width,g_height);
    loadimage(&g_bg,"map/bg.png",1200,700,true);
    loadimage(&g_bg_dangai,"map/dangai.png",1200,700,true);
    loadimage(&g_bg_snow,"map/snowfield.png",1200,700,true);
    {
        HWND hwnd=GetHWnd();
        SetWindowLong(hwnd,GWL_STYLE,GetWindowLong(hwnd,GWL_STYLE)|WS_THICKFRAME|WS_MAXIMIZEBOX);
        SetWindowPos(hwnd,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_FRAMECHANGED);
    }
    InitGame();
    GameLoop();
    closegraph();
    return 0;
}

/*
============================================================
  双人格斗游戏 - 完整代码说明
============================================================

一、游戏概述
  - 基于 EasyX 图形库的 2D 双人平台格斗游戏
  - 支持地图选择、角色选择、多回合对战
  - 包含防御、弹反、陷阱、能力增强等机制

二、架构设计

  1. 核心 Struct
     - Fighter: 角色状态 (位置/血量/CD/Debuff)
     - CharDef: 角色定义 (属性/函数指针)
     - Bullet: 飞行道具
     - Platform: 平台 (含移动平台)
     - Trap: 地图陷阱
     - PowerBall: 能力增强球

  2. 游戏流程
     main → initgraph → InitGame → GameLoop
     GameLoop 状态机:
       地图选择(g_selectMap) → 角色选择(g_selectTalent)
       → 战斗(g_gameOver=0) → 回合结束(g_gameOver=1)
       → 比赛结束(g_matchOver=1) → 重置

  3. 帧循环 (GameLoop)
     输入 → 物理更新 → 子弹更新 → 陷阱检测
     → 计时器 → 胜负判定 → 绘制 → Sleep(16)

三、操作说明

  P1 (键盘):
    移动: A/D        跳跃: W
    防御: S (持续2秒, CD2秒)
    下落: S+L        近战: J
    射击: K          冲刺: L
    技能: U

  P2 (键盘):
    移动: ←/→              跳跃: ↑
    防御: ↓ (持续2秒, CD2秒)
    下落: ↓+Num3           近战: Num1
    射击: Num2              冲刺: Num3
    技能: Num4

  通用:
    选图: ←/→ + Enter (或鼠标)
    选人: 1-6 (P1) / 小键盘7-9,4-6 (P2) (或鼠标)
    ESC: 返回选图
    R: 下一回合/重开

四、角色系统

  通过 CharDef 数组 CHAR_LIST[6] 数据驱动:
  0. Naruto   (HP150 均衡, 螺旋丸30, 被动回血)
  1. Sasuke   (HP150 高速, 千鸟25, 子弹弹射)
  2. Sakura   (HP140 均衡, 樱花15HP, 吸血)
  3. Sennin   (HP170 高跳, 仙法螺旋丸35, 震波)
  4. Susanoo  (HP160 重击, 须佐箭40, 破甲)
  5. Byakugo  (HP200 坦克, 百豪+40HP, 自动回血)

  每个角色通过函数指针 drawChar/drawSkillFX 自定义绘制。

五、地图系统

  3 张地图, 每张有独特的平台布局和陷阱位置:
  - Valley of the End: 多层移动平台
  - Dangai: 对称阶梯平台
  - Snowfield: 冰面风格对称平台

  每张地图 3 个陷阱 (固定位置)。

六、战斗系统

  1. 近战(J): 范围60-70, 面朝判定, 可反弹敌方子弹
  2. 射击(K): 飞行道具, 有碰撞/反弹/对消
  3. 冲刺(L): 位移+伤害, 有短暂无敌帧
  4. 技能(U): 大伤害+特效, 各角色独特效果

  伤害受攻击力 Debuff 影响 (-20%)。

七、防御 & 弹反

  防御:
  - 按 S/↓ 进入防御, 持续 2 秒
  - 防御期间所受伤害减半
  - 结束/中断后 2 秒 CD

  弹反 (Just Guard):
  - 防御前 0.1 秒 (6帧) 内被近战/冲刺/技能命中
  - 瞬移至攻击者身后, 击飞对方
  - 造成 25 点伤害
  - 防御状态立即结束

八、陷阱系统

  类型:
  A (红) - 攻击下降: 10秒内 ATK-20%
  S (蓝) - 减速: 15秒内 SPD-20%
  H (绿) - 扣血: 立即 -10HP, 5秒后刷新

  HUD 显示角色当前 Debuff 状态。

九、增强系统 (PowerBall)

  - 随机位置刷新的金色光球
  - 拾取后 30 秒内: 跳跃/速度提升 + 三连射
  - 倒计时显示在 HUD

十、回合 & 胜负

  - 每局 60 秒倒计时
  - 血量归零或时间到判定胜负
  - 三局两胜制 (先赢2局获胜)
  - 每回合自动回血 (Naruto/Sennin + 百豪)

十一、音效

  - click.wav: 菜单选择
  - hit.wav: 打击/陷阱触发
  - naruto.mp3: 战斗 BGM (循环)
  - win.mp3: 回合胜利
*/

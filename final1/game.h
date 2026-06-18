#ifndef GAME_H
#define GAME_H

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#define WIN_W 1200
#define WIN_H 700
#define MAX_PLATFORMS 100
#define MAX_BULLETS 30
#define MAX_TRAPS 8
#define MAX_ENEMIES 20
#define MAX_POTIONS 30
#define FLOOR_HEIGHT 160
#define FLOORS_TOTAL 99
#define MAP_HEIGHT (FLOOR_HEIGHT * FLOORS_TOTAL)
#define PI 3.1415926535
#define CHAR_COUNT 6
#define ANIM_FRAMES 8
#define ANIM_SPEED 6

#define PHYS_GRAVITY 0.55
#define PHYS_TERMINAL_VEL 16.0
#define PHYS_GROUND_FRICTION 0.88
#define PHYS_AIR_DRAG 0.97
#define PHYS_KNOCKBACK_DECAY 0.90
#define PHYS_WALL_RESTITUTION 0.25
#define PHYS_INPUT_ACCEL 0.65
#define PHYS_MIN_DIST 45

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
    int animFrame;
    int animTimer;
} Fighter;

typedef struct {
    double x, y;
    int active, animFrame, respawn;
} PowerBall;

typedef struct {
    double x, y;
    double vx, vy;
    int hp, maxHp, facing;
    int attackCD, iframes;
    int charId;
    int active;
    int animFrame;
    int animTimer;
    int jumpCount, onPlatform;
    double mass;
    int jumpPower, moveSpeed;
    int knockback;
} Enemy;

typedef struct {
    double x, y;
    int active;
} Potion;

typedef struct {
    const char* name;
    COLORREF color;
    int hp, speed, jump;
    int meleeDmg, rangedDmg;
    int dashDmg, dashRange;
    int skillDmg, skillRange;
    double mass;
    const char* desc[4];
    void (*drawChar)(int cx, int cy, int dir, int anim);
    void (*drawSkillFX)(int cx, int cy, int dir);
} CharDef;

extern int g_width, g_height;
extern Fighter g_f[2];
extern Platform g_platforms[MAX_PLATFORMS];
extern Bullet g_bullets[MAX_BULLETS];
extern PowerBall g_powerBall;
extern IMAGE g_bg, g_bg_dangai, g_bg_snow;
extern int g_score[2], g_wins[2];
extern int g_gameOver, g_matchOver, g_selectTalent, g_selectMap;
extern int g_roundTimer, g_currentRound;
extern int g_zoomFrame, g_winner;
extern int g_charChoice[2], g_mapChoice;
extern int g_hoverChar[2];
extern int g_charRects[6][4];
extern int g_mapRects[3][4];
extern Trap g_traps[MAX_TRAPS];
extern char g_msg[100];
extern int g_gameMode, g_selectMode, g_paused, g_pauseSelect;
extern int g_survivalMode, g_camX, g_camY;
extern int g_currentFloor, g_gameWon;
extern Enemy g_enemies[MAX_ENEMIES];
extern Potion g_potions[MAX_POTIONS];
extern int g_killScore, g_survivalWave;
extern const CharDef CHAR_LIST[];

static inline void FillRect(int x1, int y1, int x2, int y2) { solidrectangle(x1, y1, x2, y2); }
static inline void DrawCircle(int cx, int cy, int r) { solidcircle(cx, cy, r); }

void PlayHit(void);
void PlayClick(void);

void InitPlatforms(int map);
void InitTraps(int map);
void InitFighter(Fighter* f, int id, int side);
void InitGame(void);

void UpdateFighter(int idx, int enemyIdx);
void PushFighters(void);
void UpdatePlatforms(void);

void UpdateBullets(void);
void UpdatePowerBall(void);
void DoMelee(int idx, int enemyIdx);
void DoDash(int idx, int enemyIdx);
void DoSkill(int idx, int enemyIdx);
void HandleInput(int idx, int enemyIdx);
void AIHandleInput(int idx, int enemyIdx);
void UpdateTraps(void);
void CheckPassiveRegen(void);

void DrawModeSelect(void);
void DrawMapSelect(void);
void DrawTalentScreen(void);
void DrawGame(void);
void DrawGameOver(void);
void InitSurvival(void);
void InitSurvivalPlatforms(void);
void UpdateEnemies(void);
void UpdatePotions(void);
void HandleInputSurvival(void);
void UpdateSurvivalBullets(void);
void DrawSurvivalGame(void);
void DrawSurvivalGameOver(void);

void DrawNaruto(int cx, int cy, int dir, int anim);
void DrawSasuke(int cx, int cy, int dir, int anim);
void DrawSakura(int cx, int cy, int dir, int anim);
void DrawSkillRasengan(int cx, int cy, int dir);
void DrawSkillChidori(int cx, int cy, int dir);
void DrawSkillCherry(int cx, int cy, int dir);

#endif

#include "game.h"

void InitPlatforms(int map) {
    for (int i=0;i<MAX_PLATFORMS;i++) g_platforms[i]={0,0,0,0,0,0,0,0};
    if (map==0) {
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
        g_traps[0]={220,365,30,30,0,1,0};
        g_traps[1]={450,250,30,30,2,1,0};
        g_traps[2]={750,130,30,30,1,1,0};
    } else if (map==1) {
        g_traps[0]={700,460,30,30,2,1,0};
        g_traps[1]={900,340,30,30,1,1,0};
        g_traps[2]={1000,100,30,30,0,1,0};
    } else {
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
    f->animFrame = 0;
    f->animTimer = 0;
}

void InitGame() {
    g_survivalMode = 0;
    g_selectMode = 1;
    g_selectMap = 0; g_mapChoice = 0;
    g_selectTalent = 0;
    g_gameMode = 0;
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

void InitSurvivalPlatforms() {
    for (int i=0;i<MAX_PLATFORMS;i++) g_platforms[i]={0,0,0,0,0,0,0,0};
    for (int f=0;f<FLOORS_TOTAL;f++) {
        int y = MAP_HEIGHT - (f+1)*FLOOR_HEIGHT;
        int x, w;
        if (f==0) {
            x=0; w=WIN_W;
        } else {
            x = 50 + rand()%300;
            w = 200 + rand()%300;
            if (x+w > WIN_W-20) w = WIN_W-20-x;
            if (w<120) w=120;
        }
        g_platforms[f].x = x;
        g_platforms[f].y = y;
        g_platforms[f].w = w;
        g_platforms[f].h = 20;
        g_platforms[f].dir = 0;
    }
    for (int i=0;i<MAX_POTIONS;i++) {
        int fi = 10 + rand()%(FLOORS_TOTAL-10);
        g_potions[i].x = g_platforms[fi].x + 20 + rand()%(g_platforms[fi].w-40);
        g_potions[i].y = g_platforms[fi].y - 30;
        g_potions[i].active = 1;
    }
}

void InitSurvival() {
    g_survivalMode = 1;
    g_gameOver = 0; g_matchOver = 0; g_gameWon = 0;
    g_zoomFrame = 0; g_winner = 0;
    g_killScore = 0;
    g_survivalWave = 1;
    g_camX = 0; g_camY = 0;
    g_currentFloor = 0;
    g_roundTimer = 3600;
    g_paused = 0;
    for (int i=0;i<MAX_BULLETS;i++) g_bullets[i].active=0;
    for (int i=0;i<MAX_ENEMIES;i++) g_enemies[i].active=0;
    for (int i=0;i<MAX_POTIONS;i++) g_potions[i].active=0;
    InitSurvivalPlatforms();
    int charId = rand()%CHAR_COUNT;
    g_f[0].charId = charId;
    g_f[0].x = 200; g_f[0].y = MAP_HEIGHT - 120;
    g_f[0].vx = 0; g_f[0].vy = 0;
    g_f[0].hp = CHAR_LIST[charId].hp;
    g_f[0].maxHp = CHAR_LIST[charId].hp;
    g_f[0].jumpCount = 0;
    g_f[0].facing = 1;
    g_f[0].attackCD = 0; g_f[0].meleeCD = 0; g_f[0].iframes = 0;
    g_f[0].dashCD = 0; g_f[0].skillCD = 0; g_f[0].defendCD = 0; g_f[0].defending = 0;
    g_f[0].defendTimer = 0;
    g_f[0].onPlatform = 0; g_f[0].knockback = 0;
    g_f[0].mass = CHAR_LIST[charId].mass;
    g_f[0].jumpPower = CHAR_LIST[charId].jump;
    g_f[0].moveSpeed = CHAR_LIST[charId].speed;
    g_f[0].tripleShot = 0; g_f[0].lifesteal = 0;
    g_f[0].atkDebuff = 0; g_f[0].spdDebuff = 0;
    g_f[0].showSkill = 0; g_f[0].showAoe = 0;
    g_f[0].jumpHeld = 0;
    g_f[0].animFrame = 0;
    g_f[0].animTimer = 0;
    g_charChoice[0] = charId+1;
    g_charChoice[1] = 0;
    g_powerBall.active=0;
    mciSendStringA("close battlemusic",NULL,0,NULL);
    mciSendStringA("close winmusic",NULL,0,NULL);
    mciSendStringA("open \"bgm/naruto.mp3\" alias battlemusic",NULL,0,NULL);
    mciSendStringA("play battlemusic repeat",NULL,0,NULL);
    mciSendStringA("setaudio battlemusic volume to 500",NULL,0,NULL);
}

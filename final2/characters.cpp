#include "game.h"
#include <math.h>

/* 通用行走动画：8帧正弦波循环，腿/手臂/身体弹跳 */
static void animWalk(int frame, int* lLeg, int* rLeg, int* lArm, int* rArm, int* bounce) {
    double t = frame * 2.0 * PI / ANIM_FRAMES;  // 0..2pi
    *lLeg  = (int)( sin(t) * 12);         // 左腿  ±12px
    *rLeg  = (int)(-sin(t) * 12);         // 右腿反向
    *lArm  = (int)(-sin(t) * 8);          // 左臂反向于左腿
    *rArm  = (int)( sin(t) * 8);          // 右臂反向于右腿
    *bounce = (int)(-fabs(sin(t)) * 3);   // 身体弹跳 0~-3px
}

void DrawNaruto(int cx, int cy, int dir, int anim) {
    int lLeg=0, rLeg=0, lArm=0, rArm=0, bounce=0;
    animWalk(anim, &lLeg, &rLeg, &lArm, &rArm, &bounce);

    // Hair (yellow spiky)
    setfillcolor(RGB(255,200,0)); setlinecolor(RGB(255,200,0));
    DrawCircle(cx, cy-38+bounce, 10); DrawCircle(cx-14, cy-34+bounce, 8); DrawCircle(cx+14, cy-34+bounce, 8);
    DrawCircle(cx-22, cy-28+bounce, 7); DrawCircle(cx+22, cy-28+bounce, 7);
    DrawCircle(cx-8, cy-42+bounce, 6); DrawCircle(cx+8, cy-42+bounce, 6);
    DrawCircle(cx-26, cy-22+bounce, 5); DrawCircle(cx+26, cy-22+bounce, 5);
    // Headband
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22+bounce, cx+20, cy-15+bounce);
    setfillcolor(RGB(200,200,210)); setlinecolor(RGB(200,200,210));
    FillRect(cx-9, cy-21+bounce, cx+9, cy-16+bounce);
    // Face mark (whiskers)
    setfillcolor(RGB(220,50,50)); DrawCircle(cx, cy-19+bounce, 3);
    // Face
    setfillcolor(RGB(255,215,175)); setlinecolor(RGB(255,215,175));
    FillRect(cx-18, cy-14+bounce, cx+18, cy+bounce); DrawCircle(cx-16, cy-8+bounce, 5); DrawCircle(cx+16, cy-8+bounce, 5);
    int eo = (dir>0)?5:-5;
    // Eyes
    setfillcolor(RGB(80,150,255)); setlinecolor(RGB(80,150,255));
    DrawCircle(cx+eo-6, cy-10+bounce, 4); DrawCircle(cx+eo+6, cy-10+bounce, 4);
    setfillcolor(RGB(255,255,255));
    DrawCircle(cx+eo-5, cy-11+bounce, 2); DrawCircle(cx+eo+7, cy-11+bounce, 2);
    // Jacket (orange)
    setfillcolor(RGB(255,140,50)); setlinecolor(RGB(255,140,50));
    FillRect(cx-18, cy+1+bounce, cx+18, cy+26);
    FillRect(cx-22, cy+4+bounce, cx-18, cy+20); FillRect(cx+18, cy+4+bounce, cx+22, cy+20);
    setfillcolor(RGB(60,60,160)); FillRect(cx-18, cy+1+bounce, cx+18, cy+6+bounce);
    setfillcolor(RGB(255,100,0)); FillRect(cx-3, cy+10+bounce, cx+3, cy+22+bounce);
    setfillcolor(RGB(40,40,40)); FillRect(cx-18, cy+14+bounce, cx+18, cy+15+bounce);
    // Arms with swing
    setfillcolor(RGB(255,215,175));
    DrawCircle(cx-20+lArm, cy-3+bounce, 2); DrawCircle(cx+20+rArm, cy-3+bounce, 2);
    DrawCircle(cx-21+lArm, cy-1+bounce, 2); DrawCircle(cx+21+rArm, cy-1+bounce, 2);
    DrawCircle(cx-22+lArm, cy+1+bounce, 2); DrawCircle(cx+22+rArm, cy+1+bounce, 2);
    // Arm sleeves
    setfillcolor(RGB(255,140,50)); setlinecolor(RGB(255,140,50));
    DrawCircle(cx-22+lArm, cy-1+bounce, 3); DrawCircle(cx+22+rArm, cy-1+bounce, 3);
    // Legs with swing (pants)
    setfillcolor(RGB(255,140,50)); setlinecolor(RGB(255,140,50));
    FillRect(cx-18, cy+27, cx+18, cy+48);
    FillRect(cx-22+lLeg, cy+29, cx-18+lLeg, cy+44);
    FillRect(cx+18+rLeg, cy+29, cx+22+rLeg, cy+44);
    // Sandals (follow leg swing)
    setfillcolor(RGB(40,40,40)); setlinecolor(RGB(40,40,40));
    FillRect(cx-20+lLeg, cy+44, cx+20+rLeg, cy+48);
}

void DrawSasuke(int cx, int cy, int dir, int anim) {
    int lLeg=0, rLeg=0, lArm=0, rArm=0, bounce=0;
    animWalk(anim, &lLeg, &rLeg, &lArm, &rArm, &bounce);

    // Hair (dark blue)
    setfillcolor(RGB(25,25,50)); setlinecolor(RGB(25,25,50));
    DrawCircle(cx-14, cy-34+bounce, 9); DrawCircle(cx+14, cy-34+bounce, 9);
    DrawCircle(cx, cy-38+bounce, 8);
    DrawCircle(cx-22, cy-28+bounce, 7); DrawCircle(cx+22, cy-28+bounce, 7);
    DrawCircle(cx-8, cy-44+bounce, 5); DrawCircle(cx+8, cy-44+bounce, 5);
    // Headband
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22+bounce, cx+20, cy-15+bounce);
    setfillcolor(RGB(200,200,210)); FillRect(cx-9, cy-21+bounce, cx+9, cy-16+bounce);
    // Face
    setfillcolor(RGB(245,235,220)); setlinecolor(RGB(245,235,220));
    FillRect(cx-16, cy-14+bounce, cx+16, cy+bounce); DrawCircle(cx-15, cy-8+bounce, 4); DrawCircle(cx+15, cy-8+bounce, 4);
    int eo = (dir>0)?5:-5;
    // Sharingan eyes
    setfillcolor(RGB(40,40,40)); setlinecolor(RGB(40,40,40));
    DrawCircle(cx+eo-6, cy-10+bounce, 3); DrawCircle(cx+eo+6, cy-10+bounce, 3);
    setfillcolor(RGB(200,50,50)); DrawCircle(cx+eo-6, cy-10+bounce, 1); DrawCircle(cx+eo+6, cy-10+bounce, 1);
    // White top
    setfillcolor(RGB(240,240,245)); setlinecolor(RGB(240,240,245));
    FillRect(cx-18, cy+1+bounce, cx+18, cy+26);
    FillRect(cx-22, cy+4+bounce, cx-18, cy+20); FillRect(cx+18, cy+4+bounce, cx+22, cy+20);
    setfillcolor(RGB(40,40,140)); FillRect(cx-18, cy+1+bounce, cx+18, cy+8+bounce);
    setfillcolor(RGB(60,60,60)); FillRect(cx-18, cy+14+bounce, cx+18, cy+15+bounce);
    // Arms with swing
    setfillcolor(RGB(245,235,220));
    DrawCircle(cx-20+lArm, cy-3+bounce, 2); DrawCircle(cx+20+rArm, cy-3+bounce, 2);
    DrawCircle(cx-21+lArm, cy-1+bounce, 2); DrawCircle(cx+21+rArm, cy-1+bounce, 2);
    setfillcolor(RGB(240,240,245)); setlinecolor(RGB(240,240,245));
    DrawCircle(cx-21+lArm, cy-1+bounce, 3); DrawCircle(cx+21+rArm, cy-1+bounce, 3);
    // Shorts
    setfillcolor(RGB(40,40,140)); setlinecolor(RGB(40,40,140));
    FillRect(cx-18, cy+27, cx+18, cy+36);
    // Legs with swing
    setfillcolor(RGB(245,235,220)); setlinecolor(RGB(245,235,220));
    FillRect(cx-18+lLeg, cy+37, cx-10+lLeg, cy+46);
    FillRect(cx+10+rLeg, cy+37, cx+18+rLeg, cy+46);
    // Sandals
    setfillcolor(RGB(60,60,60)); setlinecolor(RGB(60,60,60));
    FillRect(cx-20+lLeg, cy+44, cx-10+lLeg, cy+48);
    FillRect(cx+10+rLeg, cy+44, cx+20+rLeg, cy+48);
}

void DrawSakura(int cx, int cy, int dir, int anim) {
    int lLeg=0, rLeg=0, lArm=0, rArm=0, bounce=0;
    animWalk(anim, &lLeg, &rLeg, &lArm, &rArm, &bounce);

    // Pink hair
    setfillcolor(RGB(255,160,200)); setlinecolor(RGB(255,160,200));
    DrawCircle(cx, cy-36+bounce, 9);
    DrawCircle(cx-14, cy-32+bounce, 8); DrawCircle(cx+14, cy-32+bounce, 8);
    DrawCircle(cx-22, cy-26+bounce, 7); DrawCircle(cx+22, cy-26+bounce, 7);
    DrawCircle(cx-8, cy-42+bounce, 6); DrawCircle(cx+8, cy-42+bounce, 6);
    FillRect(cx-28, cy-20+bounce, cx-24, cy+6+bounce); FillRect(cx+24, cy-20+bounce, cx+28, cy+6+bounce);
    // Headband
    setfillcolor(RGB(20,50,140)); setlinecolor(RGB(20,50,140));
    FillRect(cx-20, cy-22+bounce, cx+20, cy-15+bounce);
    setfillcolor(RGB(200,200,210)); FillRect(cx-9, cy-21+bounce, cx+9, cy-16+bounce);
    // Face
    setfillcolor(RGB(255,225,210)); setlinecolor(RGB(255,225,210));
    FillRect(cx-16, cy-14+bounce, cx+16, cy+bounce); DrawCircle(cx-15, cy-8+bounce, 4); DrawCircle(cx+15, cy-8+bounce, 4);
    int eo = (dir>0)?5:-5;
    // Green eyes
    setfillcolor(RGB(80,200,120)); setlinecolor(RGB(80,200,120));
    DrawCircle(cx+eo-6, cy-10+bounce, 3); DrawCircle(cx+eo+6, cy-10+bounce, 3);
    setfillcolor(RGB(255,255,255));
    DrawCircle(cx+eo-5, cy-11+bounce, 1); DrawCircle(cx+eo+7, cy-11+bounce, 1);
    // Mouth
    setfillcolor(RGB(200,120,100)); FillRect(cx-3, cy-3+bounce, cx+3, cy-2+bounce);
    // Red dress
    setfillcolor(RGB(220,50,50)); setlinecolor(RGB(220,50,50));
    FillRect(cx-18, cy+1+bounce, cx+18, cy+26);
    FillRect(cx-22, cy+4+bounce, cx-18, cy+18); FillRect(cx+18, cy+4+bounce, cx+22, cy+18);
    setfillcolor(RGB(255,255,255)); FillRect(cx-18, cy+1+bounce, cx+18, cy+7+bounce);
    // Arms with swing
    setfillcolor(RGB(255,225,210));
    DrawCircle(cx-20+lArm, cy-3+bounce, 2); DrawCircle(cx+20+rArm, cy-3+bounce, 2);
    DrawCircle(cx-21+lArm, cy-1+bounce, 2); DrawCircle(cx+21+rArm, cy-1+bounce, 2);
    setfillcolor(RGB(220,50,50)); setlinecolor(RGB(220,50,50));
    DrawCircle(cx-21+lArm, cy-1+bounce, 3); DrawCircle(cx+21+rArm, cy-1+bounce, 3);
    // Pants below dress
    setfillcolor(RGB(220,50,50)); setlinecolor(RGB(220,50,50));
    FillRect(cx-18, cy+27, cx+18, cy+48);
    FillRect(cx-22+lLeg, cy+29, cx-18+lLeg, cy+42);
    FillRect(cx+18+rLeg, cy+29, cx+22+rLeg, cy+42);
    // Sandals
    setfillcolor(RGB(40,40,40)); setlinecolor(RGB(40,40,40));
    FillRect(cx-20+lLeg, cy+44, cx+20+rLeg, cy+48);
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

const CharDef CHAR_LIST[] = {
    { "Naruto", RGB(0,180,255), 150, 8, 15, 10, 6, 15, 100, 30, 80, 1.0,
      {"HP150 ATK10/6 RNG+10", "Rasengan: 30dmg", "Passive: regen 5hp/10s", ""},
      DrawNaruto, DrawSkillRasengan },
    { "Sasuke", RGB(255,200,0), 150, 10, 15, 9, 10, 15, 100, 25, 90, 0.85,
      {"HP150 ATK9/10 SPD+2", "Chidori: 25dmg pierce", "Bounce bullets", ""},
      DrawSasuke, DrawSkillChidori },
    { "Sakura", RGB(200,50,200), 140, 8, 15, 8, 8, 15, 60, 15, 90, 0.9,
      {"HP140 Balanced", "Cherry Blossom: 15hp", "Lifesteal +2", "Heal ult"},
      DrawSakura, DrawSkillCherry },
    { "Sennin", RGB(255,100,0), 170, 10, 15, 12, 8, 18, 120, 35, 90, 1.15,
      {"HP170 SPD10 JMP14", "Sage Rasengan: 35dmg", "Frog Jump", "AOE shockwave"},
      DrawNaruto, DrawSkillRasengan },
    { "Susanoo", RGB(80,80,255), 160, 10, 15, 8, 12, 20, 130, 40, 100, 1.25,
      {"HP160 RNG12", "Susanoo Arrow: 40dmg", "Armor pierce", "Wide range"},
      DrawSasuke, DrawSkillChidori },
    { "Byakugo", RGB(255,60,120), 200, 8, 15, 14, 6, 20, 70, 25, 100, 1.35,
      {"HP200 ATK14 Tank", "Byakugo Heal: +40hp", "Auto-regen", "Durable"},
      DrawSakura, DrawSkillCherry },
};

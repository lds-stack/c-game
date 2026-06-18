#include "game.h"
#include <math.h>

static void DrawCharacter(int idx, int camOff) {
    Fighter* f = &g_f[idx];
    const CharDef* cd = &CHAR_LIST[f->charId];
    if (f->iframes%6>=3) return;

    if (fabs(f->vx) > 0.5) {
        f->animTimer++;
        if (f->animTimer >= ANIM_SPEED) {
            f->animTimer = 0;
            f->animFrame = (f->animFrame + 1) % ANIM_FRAMES;
        }
    } else {
        f->animTimer = 0;
        f->animFrame = 0;
    }

    int cx=(int)f->x - camOff, cy=(int)f->y, dir=f->facing;
    cd->drawChar(cx, cy, dir, f->animFrame);
    if (f->showSkill>0&&f->showSkill<600) cd->drawSkillFX(cx, cy, dir);
    if (f->showAoe>0) { setlinecolor(RGB(255,80,180)); circle(cx,cy,90); }
}

static void DrawBullets(int camOff) {
    for (int i=0;i<MAX_BULLETS;i++) {
        if (!g_bullets[i].active) continue;
        Fighter* s = &g_f[g_bullets[i].owner];
        int bx=(int)g_bullets[i].x - camOff, by=(int)g_bullets[i].y;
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

static void DrawHUD() {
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

static void DrawWinner(int cx, int cy, int charId) {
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

void DrawModeSelect() {
    setfillcolor(RGB(20,20,35)); FillRect(0,0,g_width,g_height);
    settextstyle(48,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,215,0));
    outtextxy(400,120,"GAME MODE");
    int b1x=350,b1y=230,b1w=500,b1h=55;
    int b2x=350,b2y=310,b2w=500,b2h=55;
    int b3x=350,b3y=390,b3w=500,b3h=55;
    setfillcolor(0x403366FF); setlinecolor(RGB(100,180,255));
    FillRect(b1x,b1y,b1x+b1w,b1y+b1h); rectangle(b1x,b1y,b1x+b1w,b1y+b1h);
    settextstyle(26,0,"Arial");
    settextcolor(RGB(100,180,255));
    outtextxy(b1x+60,b1y+14,"1. Player vs Player");
    setfillcolor(0x40FF6666); setlinecolor(RGB(255,100,100));
    FillRect(b2x,b2y,b2x+b2w,b2y+b2h); rectangle(b2x,b2y,b2x+b2w,b2y+b2h);
    settextcolor(RGB(255,100,100));
    outtextxy(b2x+60,b2y+14,"2. Player vs Computer");
    setfillcolor(0x4044FF44); setlinecolor(RGB(100,255,100));
    FillRect(b3x,b3y,b3x+b3w,b3y+b3h); rectangle(b3x,b3y,b3x+b3w,b3y+b3h);
    settextcolor(RGB(100,255,100));
    outtextxy(b3x+60,b3y+14,"3. Survival Mode");
    if (MouseHit()) {
        MOUSEMSG msg = GetMouseMsg();
        if (msg.uMsg==WM_LBUTTONDOWN) {
            if (msg.x>=b1x&&msg.x<=b1x+b1w&&msg.y>=b1y&&msg.y<=b1y+b1h) { g_gameMode=0; g_selectMode=0; g_selectMap=1; PlayClick(); }
            if (msg.x>=b2x&&msg.x<=b2x+b2w&&msg.y>=b2y&&msg.y<=b2y+b2h) { g_gameMode=1; g_selectMode=0; g_selectMap=1; PlayClick(); }
            if (msg.x>=b3x&&msg.x<=b3x+b3w&&msg.y>=b3y&&msg.y<=b3y+b3h) { g_survivalMode=1; g_gameMode=2; g_selectMode=0; g_selectMap=0; g_selectTalent=0; InitSurvival(); PlayClick(); }
        }
    }
    settextstyle(22,0,"Arial");
    settextcolor(RGB(200,200,200));
    outtextxy(370,480,"Press 1, 2 or 3    Click to select");
}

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
    cd->drawChar(cx, cy, 1, 0);
    settextstyle(36,0,"Arial");
    settextcolor(cd->color); outtextxy(preX+60,preY+490,cd->name);
    settextstyle(18,0,"Arial"); settextcolor(RGB(200,200,200));
    char stat[128]; sprintf(stat,"HP:%d  SPD:%d  JMP:%d  ATK:%d/%d  SKILL:%d",
        cd->hp,cd->speed,cd->jump,cd->meleeDmg,cd->rangedDmg,cd->skillDmg);
    outtextxy(preX+60,preY+530,stat);
    for (int i=0;i<CHAR_COUNT;i++) {
        int col=i%3, row=i/3;
        int x=30+col*170, y=80+row*200;
        const CharDef* ch = &CHAR_LIST[i];
        int chosen = (g_charChoice[0]==i+1||g_charChoice[1]==i+1);
        int hover = (g_hoverChar[0]==i || g_hoverChar[1]==i);
        setlinecolor(chosen?RGB(255,215,0):hover?RGB(100,180,255):RGB(50,50,70));
        setfillcolor(chosen?0x1EFFD700:hover?0x1E64B4FF:RGB(40,40,55));
        FillRect(x,y,x+155,y+185);
        ch->drawChar(x+75, y+80, 1, 0);
        settextstyle(18,0,"Arial");
        settextcolor(ch->color); outtextxy(x+10,y+140,ch->name);
        char buf[20]; sprintf(buf,"%d. %s",i+1,ch->name);
        g_charRects[i][0]=x; g_charRects[i][1]=y; g_charRects[i][2]=x+155; g_charRects[i][3]=y+185;
    }
    settextstyle(22,0,"Arial");
    settextcolor(RGB(0,180,255)); outtextxy(30,680,"P1: 1-6");
    if (g_gameMode==1) {
        settextcolor(RGB(255,100,100)); outtextxy(150,680,"AI selects randomly");
    } else {
        settextcolor(RGB(255,200,0)); outtextxy(200,680,"P2: 7-9/4-6");
    }
    settextcolor(RGB(200,200,200)); outtextxy(500,680,"Click to select");
}

void DrawGame() {
    setfillcolor(RGB(25,25,45)); FillRect(0,0,g_width,g_height);
    IMAGE* mapImgs[] = {&g_bg,&g_bg_dangai,&g_bg_snow};
    putimage(0,0,mapImgs[g_mapChoice]);
    if (g_mapChoice==0) {
        setfillcolor(RGB(60,55,45));
        FillRect(0,655,1200,680);
        setfillcolor(RGB(120,160,200));
        for (int fy=40;fy<650;fy+=60) DrawCircle(600,fy,12-(fy%120)*0.04);
        setfillcolor(RGB(80,70,50));
        DrawCircle(60,620,40); DrawCircle(1140,620,40);
        DrawCircle(100,500,25); DrawCircle(1100,500,25);
    } else if (g_mapChoice==1) {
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
            setfillcolor(RGB(255,255,255));
            FillRect(g_platforms[i].x,g_platforms[i].y,g_platforms[i].x+g_platforms[i].w,g_platforms[i].y+3);
        }
    }
    if (g_mapChoice==1) {
        for (int fy=100;fy<660;fy+=60) {
            setfillcolor(0x78FF3232);
            FillRect(270,fy,285,fy+30);
            FillRect(275,fy,280,fy+30);
        }
    } else if (g_mapChoice==2) {
        setfillcolor(0x50C8E6FF);
        for (int fx=0;fx<1200;fx+=80+(g_roundTimer/10)%40) {
            FillRect(fx,648,fx+3,652);
            FillRect(fx+35,650,fx+38,654);
        }
    }
    int camOff = g_survivalMode ? g_camX : 0;
    if (g_powerBall.active) {
        int r=20+(g_powerBall.animFrame/10)%2*5;
        setfillcolor(RGB(255,215,0)); setlinecolor(RGB(255,215,0));
        DrawCircle((int)g_powerBall.x - camOff,(int)g_powerBall.y,r);
        setfillcolor(RGB(255,255,100)); DrawCircle((int)g_powerBall.x - camOff,(int)g_powerBall.y,10);
    }
    DrawBullets(camOff);
    for (int i=0;i<MAX_TRAPS;i++) {
        if (!g_traps[i].active) continue;
        int t=g_traps[i].type;
        setfillcolor(t==0?RGB(200,50,50):t==1?RGB(50,50,200):RGB(0,200,0));
        setlinecolor(RGB(255,255,255));
        int px=g_traps[i].x - camOff, py=g_traps[i].y, sz=30;
        for (int r=sz;r>0;r-=6) DrawCircle(px,py,r);
        setfillcolor(RGB(255,255,255)); settextstyle(20,0,"Arial");
        char tc[2]={t==0?'A':t==1?'S':'H',0};
        outtextxy(px-6,py-10,tc);
    }
    DrawCharacter(0, camOff);
    if (!g_survivalMode) DrawCharacter(1, camOff);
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

void DrawSurvivalGame() {
    int cam=(int)g_camY;
    setfillcolor(RGB(200,220,255));
    FillRect(0,0,g_width,g_height);
    setfillcolor(RGB(255,0,0));
    FillRect(0,g_height-40,200,g_height);
    // Platforms
    for (int i=0;i<MAX_PLATFORMS;i++) {
        if (g_platforms[i].w<=0) continue;
        int py = g_platforms[i].y - cam;
        if (py<-20 || py>g_height+20) continue;
        int px = g_platforms[i].x;
        setfillcolor(RGB(0,200,0));
        setlinecolor(RGB(255,255,0));
        FillRect(px,py,px+g_platforms[i].w,py+g_platforms[i].h);
        setfillcolor(RGB(0,255,0));
        FillRect(px,py,px+g_platforms[i].w,py+8);
        rectangle(px,py,px+g_platforms[i].w,py+g_platforms[i].h);
        int floorN = (MAP_HEIGHT - g_platforms[i].y) / FLOOR_HEIGHT;
        char flb[16];
        sprintf(flb,"F%d",floorN);
        settextstyle(20,0,"Arial"); setbkmode(TRANSPARENT);
        settextcolor(RGB(255,255,255));
        outtextxy(px+12,py+12,flb);
    }
    setfillcolor(RGB(255,0,0));
    FillRect(0,g_height-20,g_width,g_height);
    // Potions
    for (int i=0;i<MAX_POTIONS;i++) {
        if (!g_potions[i].active) continue;
        int px=(int)g_potions[i].x, py=(int)g_potions[i].y-cam;
        if (py<-20 || py>g_height+20) continue;
        setfillcolor(RGB(50,220,50)); setlinecolor(RGB(255,255,255));
        FillRect(px-8,py-12,px+8,py+4);
        FillRect(px-4,py+4,px+4,py+8);
        setfillcolor(RGB(200,255,200));
        FillRect(px-3,py-8,px+3,py-3);
        settextstyle(14,0,"Arial"); setbkmode(TRANSPARENT);
        settextcolor(RGB(255,255,255));
        outtextxy(px-6,py-24,"+20");
    }
    // Enemies
    for (int i=0;i<MAX_ENEMIES;i++) {
        if (!g_enemies[i].active) continue;
        int ex=(int)g_enemies[i].x, ey=(int)g_enemies[i].y-cam;
        if (ey<-40 || ey>g_height+40) continue;
        float hpRatio=(float)g_enemies[i].hp/g_enemies[i].maxHp;
        setfillcolor(RGB(200,50,50)); FillRect(ex-15,ey-32,ex-15+(int)(30*hpRatio),ey-26);
        setfillcolor(RGB(150,30,30)); rectangle(ex-15,ey-32,ex+15,ey-26);
        int ci = g_enemies[i].charId;
        const CharDef* cd = &CHAR_LIST[ci];
        cd->drawChar(ex, ey, g_enemies[i].facing, g_enemies[i].animFrame);
    }
    DrawBullets(0);
    // Player
    {
        Fighter* f = &g_f[0];
        int cx=(int)f->x, cy=(int)f->y-cam, dir=f->facing;
        if (f->iframes%6>=3) {}
        else {
            if (fabs(f->vx) > 0.5) {
                f->animTimer++;
                if (f->animTimer >= ANIM_SPEED) {
                    f->animTimer = 0;
                    f->animFrame = (f->animFrame + 1) % ANIM_FRAMES;
                }
            } else { f->animTimer = 0; f->animFrame = 0; }
            CHAR_LIST[f->charId].drawChar(cx, cy, dir, f->animFrame);
            if (f->showSkill>0&&f->showSkill<600) CHAR_LIST[f->charId].drawSkillFX(cx, cy, dir);
        }
    }
    // HUD
    setfillcolor(RGB(0,0,0));
    FillRect(0,0,g_width,80);
    settextstyle(22,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255));
    char hud[128];
    sprintf(hud,"HP: %d/%d  Score: %d  Floor: %d/98",g_f[0].hp,g_f[0].maxHp,g_killScore,g_currentFloor);
    outtextxy(10,10,hud);
    settextcolor(RGB(200,200,200));
    settextstyle(16,0,"Arial");
    outtextxy(10,40,"WASD Move  W Jump  J Melee  K Dash  L Skill  Space Shoot");
    float hpPct = (float)g_f[0].hp / g_f[0].maxHp;
    if (hpPct < 0) hpPct = 0;
    setfillcolor(RGB(80,20,20));
    FillRect(10,62,310,72);
    setfillcolor(RGB(200,40,40));
    FillRect(10,62,10+(int)(300*hpPct),72);
    setlinecolor(RGB(255,255,255));
    rectangle(10,62,310,72);
    // Pause
    if (g_paused) {
        setfillcolor(0x80000000);
        FillRect(0,0,g_width,g_height);
        settextstyle(48,0,"Arial");
        setbkmode(TRANSPARENT);
        settextcolor(RGB(255,255,255));
        outtextxy(g_width/2-100,g_height/2-100,"PAUSED");
        int bw=200,bh=55,by=g_height/2;
        int bx1=g_width/2-20-bw, bx2=g_width/2+20;
        setfillcolor(g_pauseSelect==0?RGB(0,120,200):RGB(50,50,70));
        setlinecolor(g_pauseSelect==0?RGB(0,180,255):RGB(100,100,120));
        FillRect(bx1,by,bx1+bw,by+bh); rectangle(bx1,by,bx1+bw,by+bh);
        settextstyle(24,0,"Arial");
        settextcolor(g_pauseSelect==0?RGB(255,255,255):RGB(150,150,150));
        outtextxy(bx1+40,by+14,"Continue");
        setfillcolor(g_pauseSelect==1?RGB(200,50,50):RGB(50,50,70));
        setlinecolor(g_pauseSelect==1?RGB(255,80,80):RGB(100,100,120));
        FillRect(bx2,by,bx2+bw,by+bh); rectangle(bx2,by,bx2+bw,by+bh);
        settextcolor(g_pauseSelect==1?RGB(255,255,255):RGB(150,150,150));
        outtextxy(bx2+18,by+14,"Quit to Menu");
        settextstyle(18,0,"Arial");
        settextcolor(RGB(200,200,200));
        outtextxy(g_width/2-170,by+70,"Use ← → to select, Space to confirm");
    }
}

void DrawSurvivalGameOver() {
    int cx=g_width/2, cy=g_height/2-20;
    double zp=fmin(1.0,g_zoomFrame/12.0);
    double sz=0.2+0.8*zp;
    setfillcolor(RGB(5,5,15)); FillRect(0,0,g_width,g_height);
    for (int r=280;r>0;r-=15) {
        int b=(int)(20-(280-r)*0.06); if(b<0)b=0;
        setfillcolor(RGB(b/3,b/3,b));
        DrawCircle(cx,cy-10,(int)(r*sz));
    }
    settextstyle(56,0,"Arial"); setbkmode(TRANSPARENT);
    settextcolor(RGB(255,215,0));
    outtextxy(cx-100,cy-40,"GAME OVER");
    settextstyle(36,0,"Arial"); settextcolor(RGB(255,100,100));
    char buf[100];
    sprintf(buf,"Score: %d   Floor: %d",g_killScore,g_currentFloor);
    outtextxy(cx-130,cy+40,buf);
    settextstyle(24,0,"Arial"); settextcolor(RGB(180,180,180));
    outtextxy(cx-80,cy+100,"Press R to restart");
}

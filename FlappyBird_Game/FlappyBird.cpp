#define _WIN32_WINNT 0x0600
#define WINVER 0x0600
#include <graphics.h>
#include <conio.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#pragma comment(lib, "winmm.lib")

#define WIDTH 350
#define HEIGHT 600
#define GRAVITY 0.45f
#define JUMP_VY -6.8f
#define PIPE_SPEED 3
#define PIPE_W 140
#define GAP_SIZE 155
#define BIRD_X 80
#define BIRD_W 34
#define BIRD_H 24
#define GROUND_Y 565
#define MAX_PIPES 4
#define MAX_COINS 8
#define COIN_R 10
#define SCORE_FILE "scores.dat"

IMAGE bg, birdImg[2], pipeUp[2], pipeDown[2];

float birdY, birdVy;
int birdFrame, frameTimer, score, coinScore, bestScore, pipeCount, coinCount;
int state;
int topScores[3] = {0, 0, 0};

void loadScores() {
    FILE* f = fopen(SCORE_FILE, "rb");
    if (f) {
        fread(topScores, sizeof(int), 3, f);
        fclose(f);
    }
    bestScore = topScores[0];
}

void saveScore(int total) {
    for (int i = 0; i < 3; i++) {
        if (total > topScores[i]) {
            for (int j = 2; j > i; j--)
                topScores[j] = topScores[j - 1];
            topScores[i] = total;
            break;
        }
    }
    bestScore = topScores[0];
    FILE* f = fopen(SCORE_FILE, "wb");
    if (f) {
        fwrite(topScores, sizeof(int), 3, f);
        fclose(f);
    }
}

struct Pipe {
    int x, gapY, upIdx, downIdx;
    bool scored;
} pipes[MAX_PIPES];

struct Coin {
    int x, y;
    bool active;
    int phase;
} coins[MAX_COINS];

void loadAssets() {
    mciSendString("open assets\\background.mp3 alias bgm", 0, 0, 0);
    mciSendString("open assets\\Jump.mp3 alias jump", 0, 0, 0);
    mciSendString("open assets\\Jump.mp3 alias coin", 0, 0, 0);
    loadimage(&bg, "assets\\background.jpg");
    loadimage(&birdImg[0], "assets\\bird1.jpg");
    loadimage(&birdImg[1], "assets\\bird2.jpg");
    loadimage(&pipeUp[0], "assets\\bar_up1.gif");
    loadimage(&pipeUp[1], "assets\\bar_up2.gif");
    loadimage(&pipeDown[0], "assets\\bar_down1.gif");
    loadimage(&pipeDown[1], "assets\\bar_down2.gif");
}

void resetGame() {
    birdY = HEIGHT / 2.0f;
    birdVy = 0;
    birdFrame = 0;
    frameTimer = 0;
    score = 0;
    coinScore = 0;
    pipeCount = 0;
    coinCount = 0;
    for (int i = 0; i < MAX_COINS; i++) coins[i].active = false;
    FlushMouseMsgBuffer();
    while (kbhit()) getch();
}

void addCoin(int px, int gapY) {
    if (coinCount >= MAX_COINS) return;
    int i = coinCount;
    coins[i].x = px + PIPE_W / 2 + (rand() % 40 - 20);
    int gapCenter = gapY + GAP_SIZE / 2;
    coins[i].y = gapCenter + (rand() % (GAP_SIZE - 40) - (GAP_SIZE - 40) / 2);
    coins[i].active = true;
    coins[i].phase = rand() % 100;
    coinCount++;
}

void addPipe() {
    if (pipeCount >= MAX_PIPES) return;
    int i = pipeCount;
    pipes[i].x = WIDTH + 30;
    pipes[i].gapY = 80 + rand() % (GROUND_Y - GAP_SIZE - 160);
    pipes[i].upIdx = rand() % 2;
    pipes[i].downIdx = rand() % 2;
    pipes[i].scored = false;
    pipeCount++;
    addCoin(pipes[i].x, pipes[i].gapY);
    if (rand() % 2 == 0)
        addCoin(pipes[i].x, pipes[i].gapY);
}

void updatePipes() {
    for (int i = 0; i < pipeCount; i++) {
        pipes[i].x -= PIPE_SPEED;
        if (!pipes[i].scored && pipes[i].x + PIPE_W < BIRD_X) {
            pipes[i].scored = true;
            score++;
        }
    }
    for (int i = 0; i < coinCount; i++) {
        if (coins[i].active) {
            coins[i].x -= PIPE_SPEED;
            coins[i].phase++;
        }
    }
    if (pipeCount == 0 || pipes[pipeCount - 1].x < WIDTH - 220)
        addPipe();
    if (pipeCount > 0 && pipes[0].x + PIPE_W < -60) {
        for (int i = 1; i < pipeCount; i++)
            pipes[i - 1] = pipes[i];
        pipeCount--;
    }
    for (int i = 0; i < coinCount; i++) {
        if (coins[i].active && coins[i].x < -COIN_R) {
            for (int j = i + 1; j < coinCount; j++)
                coins[j - 1] = coins[j];
            coinCount--;
            i--;
        }
    }
}

void collectCoins() {
    int birdCX = BIRD_X + BIRD_W / 2, birdCY = (int)birdY + BIRD_H / 2;
    for (int i = 0; i < coinCount; i++) {
        if (!coins[i].active) continue;
        int dx = birdCX - coins[i].x, dy = birdCY - coins[i].y;
        if (dx * dx + dy * dy < (COIN_R + 8) * (COIN_R + 8)) {
            coins[i].active = false;
            coinScore++;
            mciSendString("play coin", 0, 0, 0);
        }
    }
}

bool checkCollision() {
    if (birdY < -BIRD_H || birdY + BIRD_H > GROUND_Y) return true;
    for (int i = 0; i < pipeCount; i++) {
        int px = pipes[i].x, py = pipes[i].gapY;
        int birdLeft = BIRD_X + 4, birdRight = BIRD_X + BIRD_W - 4;
        int birdTop = (int)birdY + 4, birdBot = (int)birdY + BIRD_H - 4;
        if (birdRight > px && birdLeft < px + PIPE_W) {
            if (birdTop < py || birdBot > py + GAP_SIZE)
                return true;
        }
    }
    return false;
}

void updateBird() {
    birdVy += GRAVITY;
    birdY += birdVy;
    if (birdVy > 12) birdVy = 12;
    frameTimer++;
    if (frameTimer > 6) {
        birdFrame = (birdFrame + 1) % 2;
        frameTimer = 0;
    }
}

void drawGround() {
    setfillcolor(RGB(222, 202, 160));
    solidrectangle(0, GROUND_Y, WIDTH, HEIGHT);
    setfillcolor(RGB(150, 120, 70));
    solidrectangle(0, GROUND_Y, WIDTH, GROUND_Y + 4);
}

void drawScoreboard() {
    setfillcolor(RGB(30, 30, 30));
    solidrectangle(WIDTH / 2 - 70, 175, WIDTH / 2 + 70, 280);
    setcolor(RGB(255, 215, 0));
    settextstyle(16, 0, "Arial");
    outtextxy(WIDTH / 2 - 35, 180, "TOP 3");
    setcolor(WHITE);
    settextstyle(14, 0, "Arial");
    char buf[32];
    for (int i = 0; i < 3; i++) {
        if (topScores[i] > 0) {
            sprintf(buf, "No.%d: %d", i + 1, topScores[i]);
            outtextxy(WIDTH / 2 - 40, 202 + i * 24, buf);
        }
    }
}

void drawReady() {
    putimage(0, 0, &bg);
    drawGround();
    setcolor(WHITE);
    settextstyle(36, 0, "Arial");
    outtextxy(WIDTH / 2 - 90, 60, "Flappy Bird");
    drawScoreboard();
    settextstyle(18, 0, "Arial");
    outtextxy(WIDTH / 2 - 75, HEIGHT / 2 + 50, "Press SPACE to Start");
    putimage(BIRD_X, (int)birdY, BIRD_W, BIRD_H, &birdImg[0], 0, 0);
}

void drawCoins() {
    for (int i = 0; i < coinCount; i++) {
        if (!coins[i].active) continue;
        int cx = coins[i].x, cy = coins[i].y;
        float s = 1.0f + 0.1f * sin(coins[i].phase * 0.1f);
        int r = (int)(COIN_R * s);
        setfillcolor(RGB(255, 215, 0));
        setlinecolor(RGB(180, 140, 0));
        fillcircle(cx, cy, r);
        setfillcolor(RGB(255, 240, 150));
        solidcircle(cx - 2, cy - 2, r - 4);
        setcolor(RGB(200, 160, 0));
        settextstyle(r, 0, "Arial");
        outtextxy(cx - r / 2, cy - r / 2, "$");
    }
}

void drawPlaying() {
    putimage(0, 0, &bg);
    for (int i = 0; i < pipeCount; i++) {
        int topH = pipes[i].gapY < 0 ? 0 : pipes[i].gapY;
        if (topH > 0)
            putimage(pipes[i].x, 0, PIPE_W, topH, &pipeDown[pipes[i].downIdx], 0, 0);
        int bottomY = pipes[i].gapY + GAP_SIZE;
        int bottomH = GROUND_Y - bottomY;
        if (bottomH > 0)
            putimage(pipes[i].x, bottomY, PIPE_W, bottomH, &pipeUp[pipes[i].upIdx], 0, 0);
    }
    drawCoins();
    drawGround();
    putimage(BIRD_X, (int)birdY, BIRD_W, BIRD_H, &birdImg[birdFrame], 0, 0);
    setcolor(WHITE);
    settextstyle(28, 0, "Arial");
    char buf[32];
    sprintf(buf, "%d", score);
    outtextxy(WIDTH / 2 - 10, 20, buf);
    setcolor(RGB(255, 215, 0));
    settextstyle(16, 0, "Arial");
    sprintf(buf, "%d", coinScore);
    outtextxy(WIDTH - 40, 10, buf);
    setcolor(RGB(255, 215, 0));
    settextstyle(14, 0, "Arial");
    outtextxy(WIDTH - 55, 28, "COINS");
}

void drawGameOver() {
    drawPlaying();
    setfillcolor(BLACK);
    solidrectangle(20, HEIGHT / 2 - 55, WIDTH - 20, HEIGHT / 2 + 100);
    setcolor(RED);
    settextstyle(32, 0, "Arial");
    outtextxy(65, HEIGHT / 2 - 45, "Game Over");
    int total = score * 100 + coinScore;
    setcolor(WHITE);
    settextstyle(20, 0, "Arial");
    char buf[64];
    sprintf(buf, "Score: %d", score);
    outtextxy(120, HEIGHT / 2, buf);
    setcolor(RGB(255, 215, 0));
    sprintf(buf, "Coins: %d", coinScore);
    outtextxy(120, HEIGHT / 2 + 24, buf);
    setcolor(RGB(100, 200, 255));
    sprintf(buf, "Total: %d", total);
    outtextxy(120, HEIGHT / 2 + 48, buf);
    setcolor(WHITE);
    sprintf(buf, "Best: %d", bestScore);
    outtextxy(125, HEIGHT / 2 + 72, buf);
}

int main() {
    srand((unsigned)time(0));
    initgraph(WIDTH, HEIGHT);
    SetWindowText(GetHWnd(), "Flappy Bird");
    loadAssets();
    loadScores();
    resetGame();
    BeginBatchDraw();
    mciSendString("play bgm repeat", 0, 0, 0);
    state = 0;

    while (true) {
        if (state == 0) {
            drawReady();
            if (kbhit()) {
                char ch = getch();
                if (ch == ' ') {
                    state = 1;
                    resetGame();
                    birdVy = JUMP_VY;
                    addPipe();
                    mciSendString("play jump", 0, 0, 0);
                }
            }
            if (MouseHit()) {
                MOUSEMSG msg = GetMouseMsg();
                if (msg.uMsg == WM_LBUTTONDOWN) {
                    state = 1;
                    resetGame();
                    birdVy = JUMP_VY;
                    addPipe();
                    mciSendString("play jump", 0, 0, 0);
                }
            }
        } else if (state == 1) {
            if (kbhit()) {
                char ch = getch();
                if (ch == ' ') {
                    birdVy = JUMP_VY;
                    mciSendString("play jump", 0, 0, 0);
                }
            }
            if (MouseHit()) {
                MOUSEMSG msg = GetMouseMsg();
                if (msg.uMsg == WM_LBUTTONDOWN) {
                    birdVy = JUMP_VY;
                    mciSendString("play jump", 0, 0, 0);
                }
            }
            updateBird();
            updatePipes();
            collectCoins();
            if (checkCollision()) {
                state = 2;
                int total = score * 100 + coinScore;
                saveScore(total);
            }
            drawPlaying();
        } else {
            drawGameOver();
            if (kbhit() || MouseHit()) {
                bool restart = false;
                if (kbhit() && getch() == ' ') restart = true;
                if (MouseHit()) {
                    MOUSEMSG msg = GetMouseMsg();
                    if (msg.uMsg == WM_LBUTTONDOWN) restart = true;
                }
                if (restart) { state = 0; resetGame(); }
            }
        }
        FlushBatchDraw();
        Sleep(16);
    }

    EndBatchDraw();
    mciSendString("close bgm", 0, 0, 0);
    mciSendString("close jump", 0, 0, 0);
    mciSendString("close coin", 0, 0, 0);
    closegraph();
    return 0;
}

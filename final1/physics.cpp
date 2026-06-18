#include "game.h"
#include <math.h>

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

    if (f->jumpHeld > 0 && f->vy < 0) {
        f->vy *= 0.96;
        f->jumpHeld--;
    }

    f->vy += PHYS_GRAVITY;
    if (f->vy > PHYS_TERMINAL_VEL) f->vy = PHYS_TERMINAL_VEL;

    if (f->onPlatform) {
        f->knockback *= PHYS_KNOCKBACK_DECAY;
    } else {
        f->knockback *= PHYS_AIR_DRAG;
    }
    if (fabs(f->knockback) < 0.3) f->knockback = 0;

    f->x += f->vx + f->knockback;
    f->y += f->vy;

    if (f->x < 20) { f->x = 20; f->vx = 0; f->knockback = -f->knockback * PHYS_WALL_RESTITUTION; }
    if (!g_survivalMode) {
        if (f->x > g_width-20) { f->x = g_width-20; f->vx = 0; f->knockback = -f->knockback * PHYS_WALL_RESTITUTION; }
    }

    f->onPlatform = 0;
    OnPlatform(f);

    if (f->y > 680) {
        f->y = 680;
        f->vy = 0;
        f->knockback *= PHYS_GROUND_FRICTION;
        f->jumpCount = 0;
        f->onPlatform = 1;
    }
}

void PushFighters() {
    double dx = g_f[1].x - g_f[0].x;
    double dist = fabs(dx);
    if (dist < PHYS_MIN_DIST && dist > 0.1) {
        double push = (PHYS_MIN_DIST - dist) * 0.5;
        double dir = dx > 0 ? 1 : -1;
        g_f[0].x -= dir * push;
        g_f[1].x += dir * push;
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

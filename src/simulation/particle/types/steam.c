#include "steam.h"

Vector2 steamDirections[] = { {0, -1},{-1, -1}, {1, -1},{-1, 0},  {1, 0} };

int updateSteamBehavior(Map* map, uint32_t currentFrame, int x, int y) {
    int startIdx = GetRandomValue(1, 4);
    for (int i = 0; i < 4; i++) {
        int idx = 1 + (startIdx + i) % 4;
        int tx = x + (int)steamDirections[idx].x;
        int ty = y + (int)steamDirections[idx].y;

        Particle* target = getPixel(map, tx, ty);
        if (target != NULL && target->type == EMPTY) {
            movePixel(map, currentFrame, x, y, tx, ty);
            return 1;
        }
    }

    return 0;
}

void updateSteamTemperature(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {

    if (GetRandomValue(0, 100) > 95) {
        int cooling = GetRandomValue(1, 2);
        if (p->tempretature > cooling) {
            p->tempretature -= cooling;
        }
    }

    if (p->tempretature <= 360) {
        if (GetRandomValue(0, 100) > 5) return;

        Particle water = createParticleFromType(WATER);
        water.tempretature = p->tempretature;

        setPixel(map, x, y, water);
        return;
    }

    if (p->tempretature > 500) {
        if (GetRandomValue(0, 100) > 10) return;

        clearPixel(map, x, y);
    }
}
#include "simulation.h"

Vector2 baseDirections[] = { {-1, 1}, {1, 1} };
Vector2 waterDirections[] = { {-1, 1}, {1, 1}, {-1, 0}, {1, 0} };

void swapWithDisplacement(Map* map, uint32_t currentFrame, int sandX, int sandY, int waterX, int waterY) {
    int targetX = -1, targetY = -1;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int nx = waterX + dx;
            int ny = waterY + dy;

            Particle* p = getPixel(map, nx, ny);
            if (p != NULL && p->type == EMPTY) {
                targetX = nx;
                targetY = ny;
                break;
            }
        }
        if (targetX != -1) break;
    }

    if (targetX != -1) {
        movePixel(map, currentFrame, waterX, waterY, targetX, targetY);
        movePixel(map, currentFrame, sandX, sandY, waterX, waterY);
    }
    else {
        swapPixels(map, currentFrame, sandX, sandY, waterX, waterY);
    }
}

void shuffleDirections(Vector2* array, int length) {
    for (int i = length - 1; i > 0; i--) {
        int j = GetRandomValue(0, i);

        Vector2 temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int updateSand(Map* map, uint32_t currentFrame, int x, int y) {
    Particle* down = getPixel(map, x, y + 1);
    if (down != NULL && down->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x, y + 1);
        return 1;
    }

    shuffleDirections(baseDirections, 2);
    for (int i = 0; i < 2; i++) {
        int tx = x + (int)baseDirections[i].x;
        int ty = y + (int)baseDirections[i].y;

        Particle* target = getPixel(map, tx, ty);
        if (target != NULL && target->type == EMPTY) {
            movePixel(map, currentFrame, x, y, tx, ty);
            return 1;
        }
    }

    for (int i = 0; i < 2; i++) {
        int tx = x + (int)baseDirections[i].x;
        int ty = y + (int)baseDirections[i].y;

        Particle* target = getPixel(map, tx, ty);
        if (target != NULL && target->type == WATER) {
            swapWithDisplacement(map, currentFrame, x, y, tx, ty);
            return 1;
        }
    }

    return 0;
}

int updateWater(Map* map, uint32_t currentFrame, int x, int y) {

    Particle* down = getPixel(map, x, y + 1);
    if (down && down->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x, y + 1);
        return 1;
    }

    int dir = GetRandomValue(0, 1) ? 1 : -1;

    Particle* diag = getPixel(map, x + dir, y + 1);
    if (diag && diag->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x + dir, y + 1);
        return 1;
    }

    diag = getPixel(map, x - dir, y + 1);
    if (diag && diag->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x - dir, y + 1);
        return 1;
    }

    Particle* side = getPixel(map, x + dir, y);
    if (side && side->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x + dir, y);
        return 1;
    }

    side = getPixel(map, x - dir, y);
    if (side && side->type == EMPTY) {
        movePixel(map, currentFrame, x, y, x - dir, y);
        return 1;
    }

    return 0;
}

int updateParticleBehavior(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->type == SAND) return updateSand(map, currentFrame, x, y);
    else if (p->type == WATER) return updateWater(map, currentFrame, x, y);

    return 0;
}

Simulation createSimulation() {
    return (Simulation) {
        .simulationSpeed = 1,
            .isPaused = 0
    };
}

void updateSimulation(Simulation* sim, Map* map, FrameContext* fc) {
    if (sim->isPaused) return;

    if (fc->currentFrame % sim->simulationSpeed != 0) return;

    bool leftToRight = (fc->currentFrame % 2 == 0);

    for (int y = map->height - 1; y >= 0; y--) {

        for (int x = 0; x < map->width; x++) {

            int rx = leftToRight ? x : (map->width - 1 - x);

            Particle* p = getPixel(map, rx, y);

            if (p == NULL || p->type == EMPTY
                || p->lastUpdateFrame == fc->currentFrame || p->isSleeping) continue;

            int moved = updateParticleBehavior(map, p, fc->currentFrame, rx, y);

            if (!moved) p->isSleeping = 1;
        }
    }
}
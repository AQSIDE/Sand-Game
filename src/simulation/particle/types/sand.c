#include "sand.h"

Vector2 baseDirections[] = { {-1, 1}, {1, 1} };

int updateSandBehavior(Map* map, uint32_t currentFrame, int x, int y) {
    Particle* down = getPixel(map, x, y + 1);
    if (down != NULL) {
        if (down->type == EMPTY) {
            movePixel(map, currentFrame, x, y, x, y + 1);
            return 1;
        }

        if (down->type == WATER || down->type == STEAM) {
            if (GetRandomValue(0, 100) < 40) {
                int dx = (GetRandomValue(0, 1) == 0) ? -1 : 1;
                Particle* side = getPixel(map, x + dx, y + 1);

                if (side != NULL && (side->flags & (P_GAS | P_LIQUID))) {
                    swapPixels(map, currentFrame, x, y, x + dx, y + 1);
                    return 1;
                }
            }

            swapPixels(map, currentFrame, x, y, x, y + 1);
            return 1;
        }
    }

    shuffleDirections(baseDirections, 2);
    for (int i = 0; i < 2; i++) {
        int tx = x + (int)baseDirections[i].x;
        int ty = y + (int)baseDirections[i].y;

        Particle* target = getPixel(map, tx, ty);
        if (target != NULL) {
            if (target->type == EMPTY) {
                movePixel(map, currentFrame, x, y, tx, ty);
                return 1;
            }

            if (target->flags & (P_GAS | P_LIQUID)) {
                swapPixels(map, currentFrame, x, y, tx, ty);
                return 1;
            }
        }
    }

    return 0;
}
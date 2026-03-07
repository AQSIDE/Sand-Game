#include "ice.h"

void updateIceTemperature(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->tempretature >= 273) {
        if (GetRandomValue(0, 100) > 5) return;

        Particle water = createParticleFromType(WATER);
        water.tempretature = p->tempretature;

        setPixel(map, x, y, water);
        return;
    }
}
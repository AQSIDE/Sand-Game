#include "simulation.h"
#include <stdlib.h>

Vector2 baseDirections[] = { {-1, 1}, {1, 1} };
Vector2 steamDirections[] = {
    {0, -1},
    {-1, -1}, {1, -1},
    {-1, 0},  {1, 0}
};
Vector2 waterDirections[] = { {-1, 1}, {1, 1}, {-1, 0}, {1, 0} };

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
    if (down != NULL) {
        if (down->type == EMPTY) {
            movePixel(map, currentFrame, x, y, x, y + 1);
            return 1;
        }

        if (down->type == WATER || down->type == STEAM) {
            if (GetRandomValue(0, 100) < 40) {
                int dx = (GetRandomValue(0, 1) == 0) ? -1 : 1;
                Particle* side = getPixel(map, x + dx, y + 1);

                if (side != NULL && (side->type == WATER || side->type == EMPTY)) {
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

            if (target->type == WATER || target->type == STEAM) {
                swapPixels(map, currentFrame, x, y, tx, ty);
                return 1;
            }
        }
    }

    return 0;
}

int updateWater(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    Particle* down = getPixel(map, x, y + 1);
    if (down != NULL) {
        if (down != NULL) {
            if (down->type == EMPTY) {
                movePixel(map, currentFrame, x, y, x, y + 1);
                return 1;
            }

            if (down->type == STEAM) {
                swapPixels(map, currentFrame, x, y, x, y + 1);
                return 1;
            }
        }
    }

    if (p->tempretature > 320) {
        int boilChance = (p->tempretature - 320) / 2;

        if (GetRandomValue(0, 100) < boilChance) {
            int dx = GetRandomValue(-1, 1);
            int dy = GetRandomValue(-1, -4);

            Particle* target = getPixel(map, x + dx, y + dy);
            if (target != NULL && target->type == EMPTY) {

                if (GetRandomValue(0, 100) < 10) {
                    Particle steam = createParticleFromType(STEAM);
                    steam.tempretature = p->tempretature + 30;
                    setPixel(map, x, y, steam);
                    return 1;
                }

                movePixel(map, currentFrame, x, y, x + dx, y + dy);
                return 1;
            }
        }
    }

    shuffleDirections(waterDirections, 4);
    for (int i = 0; i < 4; i++) {
        int tx = x + (int)waterDirections[i].x;
        int ty = y + (int)waterDirections[i].y;

        Particle* target = getPixel(map, tx, ty);
        if (target != NULL) {
            if (target->type == EMPTY) {
                movePixel(map, currentFrame, x, y, tx, ty);
                return 1;
            }

            if (target->type == STEAM) {
                swapPixels(map, currentFrame, x, y, tx, ty);
                return 1;
            }
        }
    }

    return 0;
}

int updateSteam(Map* map, uint32_t currentFrame, int x, int y) {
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

int updateParticleBehavior(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->type == SAND) {
        return updateSand(map, currentFrame, x, y);
    }
    else if (p->type == WATER) {
        return updateWater(map, p, currentFrame, x, y);
    }
    else if (p->type == STEAM) {
        return updateSteam(map, currentFrame, x, y);
    }

    return 0;
}

void updateIce(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->tempretature >= 273) {
        if (GetRandomValue(0, 100) > 5) return;

        Particle water = createParticleFromType(WATER);
        water.tempretature = p->tempretature;

        setPixel(map, x, y, water);
        return;
    }
}

void updateWaterTemperature(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->tempretature <= 273) {
        if (GetRandomValue(0, 100) > 5) return;

        Particle ice = createParticleFromType(ICE);
        ice.tempretature = p->tempretature;

        setPixel(map, x, y, ice);
    }

    if (p->tempretature >= 373) {
        if (GetRandomValue(0, 100) > 5) return;

        Particle steam = createParticleFromType(STEAM);
        steam.tempretature = p->tempretature;

        setPixel(map, x, y, steam);
        return;
    }
}

void updateSteamTemperature(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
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

void updateParticleTemperature(Map* map, Particle* p, uint32_t currentFrame, int x, int y) {
    if (p->type == ICE) {
        updateIce(map, p, currentFrame, x, y);
        return;
    }
    else if (p->type == WATER) {
        updateWaterTemperature(map, p, currentFrame, x, y);
        return;
    }
    else if (p->type == STEAM) {
        updateSteamTemperature(map, p, currentFrame, x, y);
        return;
    }
}

Simulation createSimulation() {
    return (Simulation) {
        .simulationSpeed = 3,
            .isPaused = 0
    };
}

#define AMBIENT_TEMPERATURE 293 
#define COOLING_SPEED 0.01f 
#define THERMAL_CONDUCTIVITY 0.8f

void handleTemperature(Map* map, Particle* p, int x, int y) {
    int32_t current_temp = (int32_t)p->tempretature;
    int16_t air_diff = (int16_t)((AMBIENT_TEMPERATURE - p->tempretature) * COOLING_SPEED);

    if (air_diff == 0 && p->tempretature != AMBIENT_TEMPERATURE) {
        air_diff = (p->tempretature < AMBIENT_TEMPERATURE) ? 1 : -1;
    }
    current_temp += air_diff;

    NeighborList neighbor;
    getNeighbors(map, x, y, 1, &neighbor);
    if (neighbor.count == 0) return;

    int32_t total_transfer = 0;
    float conduct_per_neighbor = THERMAL_CONDUCTIVITY / neighbor.count;

    for (int i = 0; i < neighbor.count; i++) {
        int neighborIdx = neighbor.indices[i];
        Particle* p_neighbor = &map->particles[neighborIdx];

        if (p_neighbor->type == EMPTY) continue;

        int16_t diff = p->tempretature - p_neighbor->tempretature;
        if (diff == 0) continue;

        int16_t transfer = (int16_t)(diff * conduct_per_neighbor);

        if (transfer == 0) {
            transfer = (diff > 0) ? 1 : -1;
        }

        total_transfer += transfer;
        p_neighbor->tempretature += transfer;

        map->colorTempBuffer[neighborIdx] = getColorFromTemperature(p_neighbor->tempretature, p_neighbor->glowIntensity);
    }

    current_temp -= total_transfer;

    if (current_temp < 0) current_temp = 0;
    if (current_temp > 30000) current_temp = 30000;

    p->tempretature = (int16_t)current_temp;

    map->colorTempBuffer[getIndex(map, x, y)] = getColorFromTemperature(p->tempretature, p->glowIntensity);
    map->isDirtyTemp = 1;
}

void updateSimulation(Simulation* sim, Map* map, FrameContext* fc) {
    if (sim->isPaused) return;

    if (fc->currentFrame % sim->simulationSpeed != 0) return;

    bool leftToRight = (fc->currentFrame % 2 == 0);

    for (int y = map->height - 1; y >= 0; y--) {
        for (int x = 0; x < map->width; x++) {
            int rx = leftToRight ? x : (map->width - 1 - x);

            Particle* p = getPixel(map, rx, y);
            if (p == NULL || p->type == EMPTY || p->lastUpdateFrame == fc->currentFrame) continue;

            if (GetRandomValue(0, 100) < 15) continue;

            if (fc->currentFrame % 8 == 0)
                handleTemperature(map, p, rx, y);

            updateParticleTemperature(map, p, fc->currentFrame, rx, y);

            if (p->isSleeping) continue;

            int moved = updateParticleBehavior(map, p, fc->currentFrame, rx, y);
            if (!moved) p->isSleeping = 1;
        }
    }
}
#include "raylib.h"
#include <stdint.h>

typedef enum ParticleType {
    EMPTY = 0,
    SAND,
    WATER,
    WALL,
    ICE,
    STEAM,
} ParticleType;

typedef struct Particle {
    ParticleType type;
    Color color;
    uint16_t tempretature;
    uint8_t glowIntensity;
    uint32_t lastUpdateFrame;
    int8_t isSleeping;
} Particle;

const char* getParticleNameFromType(ParticleType type);
int16_t getTemperatureFromType(ParticleType type);
Color getColorFromType(ParticleType type);

Particle createParticleFromType(ParticleType type);
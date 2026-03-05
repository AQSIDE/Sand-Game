#include "raylib.h"
#include <stdint.h>

#define EMPTY_COLOR (Color) { 50, 50, 50, 255 }

typedef enum ParticleType {
    EMPTY = 0,
    SAND,
    WATER,
    WALL,
} ParticleType;

typedef struct Particle {
    Color color;
    ParticleType type;
    int8_t isSleeping;
    uint32_t lastUpdateFrame;
} Particle;

Color getColorFromType(ParticleType type);
Particle createParticleFromType(ParticleType type);
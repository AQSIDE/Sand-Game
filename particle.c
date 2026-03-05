#include "raylib.h"
#include "raymath.h"
#include "particle.h"

#define SAND_COLOR (Color){194, 178, 128, 255}
#define WALL_COLOR (Color){ 100, 100, 105, 255 }
#define WATER_COLOR (Color){ 40, 100, 200, 255 }

Color getRandomizedColor(Color base, int min, int max) {
    int variation = GetRandomValue(min, max);

    return (Color) {
        (unsigned char)Clamp(base.r + variation, 0, 255),
            (unsigned char)Clamp(base.g + variation, 0, 255),
            (unsigned char)Clamp(base.b + variation, 0, 255),
            255
    };
}

Color getColorFromType(ParticleType type) {
    switch (type)
    {
    case SAND:
        return getRandomizedColor(SAND_COLOR, -15, 15);
    case WALL:
        return WALL_COLOR;
    case WATER:
        return getRandomizedColor(WATER_COLOR, -15, 15);
    default:
        return EMPTY_COLOR;
    }
}

Particle createParticleFromType(ParticleType type) {
    Particle par;

    par.color = getColorFromType(type);
    par.type = type;
    par.lastUpdateFrame = 0;
    par.isSleeping = 0;

    return par;
}
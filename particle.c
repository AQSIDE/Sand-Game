#include "raylib.h"
#include "raymath.h"
#include "particle.h"

#define SAND_COLOR (Color){194, 178, 128, 255}
#define WALL_COLOR (Color){ 100, 100, 105, 255 }
#define WATER_COLOR (Color){ 40, 100, 200, 255 }
#define ICE_COLOR   (Color){ 165, 230, 255, 255 } 
#define STEAM_COLOR (Color){ 220, 235, 245, 140 } 

Color getRandomizedColor(Color base, int min, int max) {
    int variation = GetRandomValue(min, max);

    return (Color) {
        (unsigned char)Clamp(base.r + variation, 0, 255),
            (unsigned char)Clamp(base.g + variation, 0, 255),
            (unsigned char)Clamp(base.b + variation, 0, 255),
            base.a
    };
}

Color getColorFromType(ParticleType type) {
    switch (type)
    {
    case SAND:
        return getRandomizedColor(SAND_COLOR, -15, 15);
    case WALL:
        return WALL_COLOR;
    case ICE:
        return getRandomizedColor(ICE_COLOR, -15, 15);
    case STEAM:
        return getRandomizedColor(STEAM_COLOR, -15, 15);
    case WATER:
        return getRandomizedColor(WATER_COLOR, -15, 15);
    default:
        return (Color) { 0, 0, 0, 0 };
    }
}

const char* getParticleNameFromType(ParticleType type) {
    switch (type) {
    case SAND:  return "SAND";
    case WALL:  return "WALL";
    case WATER: return "WATER";
    case ICE: return "ICE";
    case STEAM: return "STEAM";
    case EMPTY: return "EMPTY";
    default:    return "UNKNOWN";
    }
}

int16_t getTemperatureFromType(ParticleType type) {
    switch (type)
    {
    case SAND:
        return 293;
    case WATER:
        return 283;
    case ICE:
        return 150;
    case STEAM:
        return 400;
    case EMPTY:
        return 293;
    default:
        return 293;
    }
}

int8_t getGlow(ParticleType type) {
    switch (type)
    {
    case SAND:
        return 200;
    case WALL:
        return 200;
    case WATER:
        return 100;
    case ICE:
        return 150;
    case STEAM:
        return 30;
    case EMPTY:
        return 30;
    default:
        return 0;
    }
}

Particle createParticleFromType(ParticleType type) {
    Particle par;

    par.color = getColorFromType(type);
    par.tempretature = getTemperatureFromType(type);
    par.glowIntensity = getGlow(type);
    par.type = type;
    par.lastUpdateFrame = 0;
    par.isSleeping = 0;

    return par;
}
#include "raylib.h"
#include <stdint.h>

typedef enum ParticleType {
    EMPTY = 0,
    SAND,
    WATER,
    WALL,
    ICE,
    STEAM,
    FIRE,
    WOOD,
    MAGMA,
    BASALT,
} ParticleType;

typedef enum ParticleFlags {
    P_NONE = 0,      // 00000000
    P_SOLID = 1 << 0, // 00000001
    P_POWDER = 1 << 1, // 00000010
    P_LIQUID = 1 << 2, // 00000100
    P_GAS = 1 << 3, // 00001000
} ParticleFlags;

typedef struct Particle {
    ParticleType type;
    Color color;
    uint16_t temperature;
    uint8_t glowIntensity;
    uint32_t lastUpdateFrame;
    int8_t isSleeping;
    float sleepingCounter;
    int8_t flags;
} Particle;

void shuffleDirections(Vector2* array, int length);

const char* getParticleNameFromType(ParticleType type);
int16_t getTemperatureFromType(ParticleType type);
Color getColorFromType(ParticleType type);

Particle createParticleFromType(ParticleType type);
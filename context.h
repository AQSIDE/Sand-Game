#include "raylib.h"
#include <stdint.h>

typedef struct FrameContext {
    Vector2 screenMouse;
    Vector2 worldMouse;
    Vector2 mapPoint;
    Particle* pointedParticle;
    float wheel;
    uint32_t currentFrame;
    float deltaTime;
    Vector2  screenSize;
} FrameContext;
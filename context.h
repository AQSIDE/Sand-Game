#include "raylib.h"
#include <stdint.h>

typedef struct FrameContext {
    Vector2 screenMouse;
    Vector2 worldMouse;
    Vector2 mapPoint;
    float wheel;
    uint32_t currentFrame;
    float deltaTime;
} FrameContext;
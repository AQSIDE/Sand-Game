#include "raylib.h"
#include "particle.h"
#include "player.h"
#include "simulation.h"
#include <stdlib.h>
#include <stdint.h>
#include "map.h"
#include "window.h"

void drawDebugUI(Player* p, Map* map, Simulation* sim, FrameContext* fc) {
    int startY = 10;
    int stepY = 25;
    Color textColor = RAYWHITE;

    Particle* pointedParticle = fc->pointedParticle;
    int8_t hasPointed = pointedParticle != NULL;

    DrawText(TextFormat("Selected: [%d, %d]", (int)fc->mapPoint.x, (int)fc->mapPoint.y), 10, startY, 20, textColor);

    if (hasPointed) {
        const char* pName = getParticleNameFromType(pointedParticle->type);

        DrawText(TextFormat("Type: %s", pName), 10, startY + stepY * 5, 20, YELLOW);

        DrawText(TextFormat("Temp: %u K (%d C)",
            pointedParticle->tempretature,
            (int)pointedParticle->tempretature - 273),
            10, startY + stepY * 6, 20, ORANGE);

        const char* sleepStatus = pointedParticle->isSleeping ? "ASLEEP" : "AWAKE";
        DrawText(TextFormat("State: %s", sleepStatus), 10, startY + stepY * 7, 20, LIGHTGRAY);
    }
    else {
        DrawText("Type: OUT OF BOUNDS", 10, startY + stepY * 5, 20, RED);
    }

    const char* typeName = getParticleNameFromType(p->selectedParticle);

    const char* mode = p->canReplaceParticles ? "REPLACE" : "NORMAL";
    const char* brushModeName = (p->brushMode == BRUSH_PARTICLE) ? "PARTICLE" :
        (p->brushMode == BRUSH_HEAT) ? "HEAT (+)" : "COLD (-)";

    DrawText(TextFormat("Tool: %s (Size: %d) Write Mode: %s (R) / Brush Mode: %s (C)",
        typeName, p->brushSize, mode, brushModeName),
        10, startY + stepY, 20, textColor);

    const char* status = sim->isPaused ? "PAUSED (Space)" : "RUNNING (Space)";
    Color statusColor = sim->isPaused ? ORANGE : GREEN;
    DrawText(TextFormat("Status: %s", status), 10, startY + stepY * 2, 20, statusColor);

    DrawText(TextFormat("Pixels: %d/%d", map->filledPixels, map->width * map->height), 10, startY + stepY * 3, 20, textColor);

    DrawText(TextFormat("Sim Speed: %.1f (Q/E)", sim->simulationSpeed), 10, startY + stepY * 4, 20, textColor);

    DrawFPS(fc->window->width - 100, 10);
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

    WindowState window = createWindow(1280, 720);
    Map map = createMap(426, 240);
    //Map map = createMap(16, 16);
    Player player = createPlayer(map.width, map.height);
    Simulation sim = createSimulation();
    uint32_t currentFrame = 0;

    const float timeStep = 1.0f / 60.0f;
    float accumulator = 0.0f;

    while (!WindowShouldClose()) {
        currentFrame++;
        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), player.camera);
        Vector2 point = getPointInMap(mouseWorldPos.x, mouseWorldPos.y, &map);
        Particle* pointedParticle = getPixel(&map, point.x, point.y);

        window.width = GetScreenWidth();
        window.height = GetScreenHeight();
        window.monitor = GetCurrentMonitor();

        FrameContext fc = (FrameContext){
            .currentFrame = currentFrame,
            .deltaTime = GetFrameTime(),
            .mapPoint = point,
            .screenMouse = GetMousePosition(),
            .worldMouse = GetScreenToWorld2D(GetMousePosition(), player.camera),
            .pointedParticle = pointedParticle,
            .wheel = GetMouseWheelMove(),
            .window = &window
        };

        handlePlayerInput(&player, &sim, &map, &fc);

        accumulator += fc.deltaTime * sim.simulationSpeed;

        while (accumulator >= timeStep) {
            currentFrame++;

            updateSimulation(&sim, &map, &fc);

            accumulator -= timeStep;
        }

        BeginDrawing();
        ClearBackground((Color) { 30, 30, 30, 255 });

        BeginMode2D(player.camera);
        drawMap(&map);
        drawPlayerUI(&player, &fc);
        EndMode2D();

        drawDebugUI(&player, &map, &sim, &fc);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
#include "raylib.h"
#include "particle.h"
#include "player.h"
#include "simulation.h"
#include <stdlib.h>
#include <stdint.h>
#include "map.h"

void drawDebugUI(Player* p, Map* map, Simulation* sim, FrameContext* fc) {
    int startY = 10;
    int stepY = 25;
    Color textColor = RAYWHITE;

    DrawText(TextFormat("Map Pos: [%d, %d]", (int)fc->mapPoint.x, (int)fc->mapPoint.y), 10, startY, 20, textColor);

    const char* typeName = (p->selectedParticle == SAND) ? "SAND" :
        (p->selectedParticle == WALL) ? "WALL" : "WATER";

    const char* mode = p->canReplaceParticles ? "REPLACE" : "NORMAL";

    DrawText(TextFormat("Tool: %s (Size: %d) Mode: %s (R)",
        typeName, p->brushSize, mode),
        10, startY + stepY, 20, textColor);

    const char* status = sim->isPaused ? "PAUSED (Space)" : "RUNNING (Space)";
    Color statusColor = sim->isPaused ? ORANGE : GREEN;
    DrawText(TextFormat("Status: %s", status), 10, startY + stepY * 2, 20, statusColor);

    DrawText(TextFormat("Pixels: %d/%d", map->filledPixels, map->width * map->height), 10, startY + stepY * 3, 20, textColor);

    DrawText(TextFormat("Sim Speed: %d (Q/E)", sim->simulationSpeed), 10, startY + stepY * 4, 20, textColor);

    DrawFPS(10, startY + stepY * 5 + 10);
}

int main() {
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Sand Game");

    Map map = createMap(640, 480);
    Player player = createPlayer(map.width, map.height);
    Simulation sim = createSimulation();
    uint32_t currentFrame = 0;

    while (!WindowShouldClose()) {
        currentFrame++;
        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), player.camera);

        FrameContext fc = (FrameContext){
            .currentFrame = currentFrame,
            .deltaTime = 0,
            .mapPoint = getPointInMap(mouseWorldPos.x, mouseWorldPos.y, &map),
            .screenMouse = GetMousePosition(),
            .worldMouse = GetScreenToWorld2D(GetMousePosition(), player.camera),
            .wheel = GetMouseWheelMove(),
        };

        handlePlayerInput(&player, &sim, &map, &fc);
        updateSimulation(&sim, &map, &fc);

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
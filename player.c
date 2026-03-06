#include "player.h"

void handleMouseWheel(Player* p, FrameContext* fc) {
    float scroll = fc->wheel;
    if (scroll == 0) return;

    int ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

    if (ctrl) {
        p->camera.offset = fc->screenMouse;
        p->camera.target = fc->worldMouse;

        p->camera.zoom += scroll * 0.1f;
        if (p->camera.zoom < 0.1f) p->camera.zoom = 0.1f;
    }

    if (ctrl) return;

    if (scroll > 0) {
        p->brushSize++;
        if (p->brushSize > 100) (p->brushSize) = 100;
    }

    if (scroll < 0) {
        p->brushSize--;
        if (p->brushSize <= 0) (p->brushSize) = 1;
    }
}

Player createPlayer(int mapW, int mapH) {
    Camera2D camera = { 0 };
    camera.target = (Vector2){ mapW / 2, mapH / 2 };
    camera.offset = (Vector2){ GetScreenWidth() / 2, GetScreenHeight() / 2 };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    return (Player) {
        .selectedParticle = SAND,
            .brushSize = 5,
            .camera = camera,
            .brushMode = BRUSH_PARTICLE,
    };
}

void handlePlayerInput(Player* player, Simulation* sim, Map* map, FrameContext* fc) {
    if (IsKeyPressed(KEY_ONE)) player->selectedParticle = WALL;
    if (IsKeyPressed(KEY_TWO)) player->selectedParticle = SAND;
    if (IsKeyPressed(KEY_THREE)) player->selectedParticle = WATER;
    if (IsKeyPressed(KEY_FOUR)) player->selectedParticle = ICE;
    if (IsKeyPressed(KEY_FIVE)) player->selectedParticle = STEAM;

    if (IsKeyPressed(KEY_SPACE)) {
        sim->isPaused = !sim->isPaused;
    }

    if (IsKeyPressed(KEY_R)) {
        player->canReplaceParticles = !player->canReplaceParticles;
    }

    if (IsKeyPressed(KEY_C)) {
        player->brushMode = (player->brushMode + 1) % 3;
    }

    if (fc->currentFrame % 8 == 0) {
        if (IsKeyDown(KEY_Q)) {
            sim->simulationSpeed++;
            if (sim->simulationSpeed > 30) sim->simulationSpeed = 30;
        }
        if (IsKeyDown(KEY_E)) {
            sim->simulationSpeed--;
            if (sim->simulationSpeed < 1) sim->simulationSpeed = 1;
        }
    }

    Vector2 point = fc->mapPoint;

    handleMouseWheel(player, fc);

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if (point.x != -1 && point.y != -1) {
            for (int y = -player->brushSize; y <= player->brushSize; y++) {
                int py = point.y + y;
                if (py < 0 || py >= map->height) continue;

                for (int x = -player->brushSize; x <= player->brushSize; x++) {
                    int px = point.x + x;
                    if (px < 0 || px >= map->width) continue;

                    if (x * x + y * y <= player->brushSize * player->brushSize) {
                        switch (player->brushMode)
                        {
                        case BRUSH_PARTICLE:
                            if (!player->canReplaceParticles) {
                                Particle* existing = getPixel(map, px, py);
                                if (existing == NULL || existing->type != EMPTY)
                                    continue;
                            }

                            Particle par = createParticleFromType(player->selectedParticle);
                            setPixel(map, px, py, par);
                            break;

                        case BRUSH_HEAT: {
                            Particle* target = getPixel(map, px, py);
                            if (target != NULL) {
                                uint32_t newTemp = target->tempretature + 2;
                                if (newTemp > 5000) newTemp = 5000;
                                setTemperature(map, px, py, (uint16_t)newTemp);
                            }
                            break;
                        }

                        case BRUSH_COLD: {
                            Particle* target = getPixel(map, px, py);
                            if (target != NULL) {
                                int32_t newTemp = target->tempretature - 2;
                                if (newTemp < 0) newTemp = 0;
                                setTemperature(map, px, py, (uint16_t)newTemp);
                            }
                            break;
                        }
                        }
                    }
                }
            }
        }
    }
    else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        if (point.x != -1 && point.y != -1) {
            for (int y = -player->brushSize; y <= player->brushSize; y++) {
                int py = point.y + y;
                if (py < 0 || py >= map->height) continue;

                for (int x = -player->brushSize; x <= player->brushSize; x++) {
                    int px = point.x + x;
                    if (px < 0 || px >= map->width) continue;

                    if (x * x + y * y <= player->brushSize * player->brushSize) {
                        clearPixel(map, px, py);
                    }
                }
            }
        }
    }
}

void drawPlayerUI(Player* player, FrameContext* fc) {
    float worldThickness = 1.0f / player->camera.zoom;
    float innerRadius = player->brushSize - worldThickness;

    // Рисуем кольцо
    DrawRing(fc->worldMouse, innerRadius, player->brushSize, 0, 360, 36, WHITE);
}

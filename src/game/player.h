#include "map.h"
#include "context.h"
#include "simulation.h"

typedef enum BrushMode {
    BRUSH_PARTICLE,
    BRUSH_HEAT,
    BRUSH_COLD
} BrushMode;

typedef struct Player {
    BrushMode brushMode;
    ParticleType selectedParticle;
    Camera2D camera;
    float targetZoom;
    uint16_t brushSize;
    int8_t canReplaceParticles;
} Player;

Player createPlayer(int mapW, int mapH);
void handlePlayerInput(Player* player, Simulation* sim, Map* map, FrameContext* fc);
void drawPlayerUI(Player* player, FrameContext* fc);
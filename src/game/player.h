#include "map.h"
#include "context.h"
#include "simulation.h"

typedef enum BrushMode {
    BRUSH_PARTICLE,
    BRUSH_HEAT,
    BRUSH_COLD
} BrushMode;

typedef enum { BRUSH_CIRCLE, BRUSH_SQUARE } BrushType;

typedef struct {
    BrushType type;
    uint16_t size;
    uint16_t width;
    uint16_t height;
} Brush;

typedef struct Player {
    BrushMode brushMode;
    ParticleType selectedParticle;
    Brush brush;
    Camera2D camera;
    float targetZoom;
    int8_t canReplaceParticles;
} Player;

Player createPlayer(int mapW, int mapH);
void handlePlayerInput(Player* player, Simulation* sim, Map* map, FrameContext* fc);
void drawPlayerUI(Player* player, FrameContext* fc);
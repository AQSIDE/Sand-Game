#include "map.h"
#include "context.h"
#include "simulation.h"

typedef struct Player {
    ParticleType selectedParticle;
    Camera2D camera;
    uint16_t brushSize;
    int8_t canReplaceParticles;
} Player;

Player createPlayer(int mapW, int mapH);
void handlePlayerInput(Player* player, Simulation* sim, Map* map, FrameContext* fc);
void drawPlayerUI(Player* player, FrameContext* fc);
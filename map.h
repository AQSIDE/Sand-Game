#include "raylib.h"
#include "particle.h"

typedef struct Map {
    int width;
    int height;
    int filledPixels;
    __int8 isDirty;
    Particle* particles;
    Color* colorBuffer;
    Texture2D texture;
} Map;

void movePixel(Map* map, uint32_t currentFrame, int fromX, int fromY, int toX, int toY);
void swapPixels(Map* map, uint32_t currentFrame, int aX, int aY, int bX, int bY);

Map createMap(int width, int height);
void setPixel(Map* map, int x, int y, Particle particle);
void clearPixel(Map* map, int x, int y);
Particle* getPixel(Map* map, int x, int y);
void drawMap(Map* map);
int isInBounds(Map* map, int x, int y);
Vector2 getPointInMap(float x, float y, Map* map);
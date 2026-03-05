#include "map.h"
#include <stdlib.h>

void wakeNeighbors(Map* map, int x, int y) {
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;

            Particle* p = getPixel(map, x + dx, y + dy);
            if (p != NULL) p->isSleeping = 0;
        }
    }
}

int getIndex(Map* map, int x, int y) {
    return y * map->width + x;
}

int isInBounds(Map* map, int x, int y) {
    return x >= 0 && x < map->width && y >= 0 && y < map->height;
}

void updateColorBuffer(Map* map) {
    for (int i = 0; i < map->width * map->height; i++) {
        map->colorBuffer[i] = map->particles[i].color;
    }
}

Map createMap(int width, int height) {
    Map map;
    map.width = width;
    map.height = height;
    map.filledPixels = 0;
    map.isDirty = 1;

    map.particles = malloc(sizeof(Particle) * width * height);
    map.colorBuffer = (Color*)malloc(sizeof(Color) * width * height);
    for (int i = 0; i < width * height; i++) {
        map.particles[i].color = getColorFromType(EMPTY);
        map.particles[i].type = EMPTY;
    }

    updateColorBuffer(&map);

    Image img = GenImageColor(width, height, BLANK);
    map.texture = LoadTextureFromImage(img);

    UnloadImage(img);

    return map;
}

void movePixel(Map* map, uint32_t currentFrame, int fromX, int fromY, int toX, int toY) {
    if (!isInBounds(map, fromX, fromY)
        || !isInBounds(map, toX, toY))
        return;

    int fromIndex = getIndex(map, fromX, fromY);
    int toIndex = getIndex(map, toX, toY);

    map->particles[toIndex] = map->particles[fromIndex];
    map->colorBuffer[toIndex] = map->colorBuffer[fromIndex];
    map->particles[toIndex].lastUpdateFrame = currentFrame;

    map->particles[fromIndex] = createParticleFromType(EMPTY);
    map->colorBuffer[fromIndex] = EMPTY_COLOR;
    map->particles[fromIndex].lastUpdateFrame = currentFrame;

    wakeNeighbors(map, fromX, fromY);
    wakeNeighbors(map, toX, toY);

    map->isDirty = 1;
}

void swapPixels(Map* map, uint32_t currentFrame, int aX, int aY, int bX, int bY) {
    if (!isInBounds(map, aX, aY)
        || !isInBounds(map, bX, bY))
        return;

    int aIndex = getIndex(map, aX, aY);
    int bIndex = getIndex(map, bX, bY);

    Particle tempA = map->particles[aIndex];
    Particle tempB = map->particles[bIndex];

    map->particles[aIndex] = tempB;
    map->colorBuffer[aIndex] = tempB.color;
    map->particles[aIndex].lastUpdateFrame = currentFrame;

    map->particles[bIndex] = tempA;
    map->colorBuffer[bIndex] = tempA.color;
    map->particles[bIndex].lastUpdateFrame = currentFrame;

    wakeNeighbors(map, aX, aY);
    wakeNeighbors(map, bX, bY);

    map->isDirty = 1;
}

void setPixel(Map* map, int x, int y, Particle particle) {
    if (!isInBounds(map, x, y)) return;

    int index = getIndex(map, x, y);
    map->particles[index] = particle;
    map->colorBuffer[index] = particle.color;
    map->filledPixels++;

    wakeNeighbors(map, x, y);

    map->isDirty = 1;
}

void clearPixel(Map* map, int x, int y) {
    if (!isInBounds(map, x, y)) return;

    int index = getIndex(map, x, y);
    Particle* p = &map->particles[index];

    if (p->type != EMPTY) {
        *p = createParticleFromType(EMPTY);
        map->colorBuffer[index] = EMPTY_COLOR;
        map->filledPixels--;

        wakeNeighbors(map, x, y);

        map->isDirty = 1;
    }
}

void drawMap(Map* map) {
    if (map->isDirty) {
        UpdateTexture(map->texture, map->colorBuffer);
        map->isDirty = 0;
    }

    DrawTexture(map->texture, 0, 0, WHITE);
}

Particle* getPixel(Map* map, int x, int y) {
    if (!isInBounds(map, x, y)) {
        return NULL;
    }

    return &map->particles[getIndex(map, x, y)];
}

Vector2 getPointInMap(float x, float y, Map* map) {
    Vector2 result = { -1, -1 };

    if (x >= 0 && x < map->width && y >= 0 && y < map->height) {
        result.x = x;
        result.y = y;
    }

    return result;
}
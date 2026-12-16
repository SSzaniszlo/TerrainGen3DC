#ifndef TERRAIN_H
#define TERRAIN_H
#include "structs.h"

typedef struct terrain {
    int width,length,height;
    double scaleFactor;
    double *heightMap;
} terrain;

terrain *generateTerrain(int width, int length, int height, double scaleFactor);
void freeTerrain(terrain *t);
#endif
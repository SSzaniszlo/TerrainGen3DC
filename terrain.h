#ifndef TERRAIN_H
#define TERRAIN_H
#include "structs.h"

typedef struct terrain {
    int width,length,height;
    double scaleFactor;
    mesh *mesh;
} terrain;

terrain *generateTerrain(int width, int length, int height, double scaleFactor);
void freeTerrain(terrain *t);
#endif
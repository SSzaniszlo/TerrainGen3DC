#include "terrain.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

double dotProduct(vec2 a, vec2 b) {
    return a.x*b.x + a.y*b.y;
}

double randf(double low, double high){
    return (rand()/(double)(RAND_MAX))*fabs(low-high)+low;
}

double interpolate(double a0, double a1, double w) {
  return (a1 - a0) * ((w * (w * 6.0 - 15.0) + 10.0) * w * w * w) + a0;
}

vec2 offset(vec2 a, vec2 b) {
    return (vec2) {(a.x-b.x),(a.y-b.y)};
}

double perlin(terrain *t, vec2 gradients[t->width][t->length], vec2 point) {
    int xCell = (int) floor(point.x);
    int yCell = (int) floor(point.y);

    vec2 cornerGradients[4];
    int x1 = (xCell + 1) % t->width;
    int y1 = (yCell + 1) % t->length;

    cornerGradients[0] = gradients[xCell][yCell];
    cornerGradients[1] = gradients[x1][yCell];
    cornerGradients[2] = gradients[xCell][y1];
    cornerGradients[3] = gradients[x1][y1];

    vec2 corners[4] = {
        {xCell, yCell},
        {xCell + 1, yCell},
        {xCell, yCell + 1},
        {xCell + 1, yCell + 1}
    };


    double dotProducts[4];   
    for (int i = 0; i < 4; i++) {
        dotProducts[i] = dotProduct(offset(point, corners[i]),cornerGradients[i]);
    }

    double topEdge = interpolate(dotProducts[0],dotProducts[1], (double)(point.x-xCell));
    double bottomEdge = interpolate(dotProducts[2], dotProducts[3], (double)(point.x-xCell));

    return interpolate(topEdge, bottomEdge, (double)(point.y - yCell)) * 0.5 + 0.5;

}


void randomGradients(terrain *t, vec2 gradients[t->width][t->length]) {
    for (int w = 0; w < t->width; w++) {
        for (int l = 0; l < t->length; l++) {
            gradients[w][l] = (vec2) {randf(-1,1),randf(-1,1)};
            //printf("%f %f\n", gradients[w][l].x, gradients[w][l].y);
        }
    }
}

void fillHeightMap(terrain *t, vec2 gradients[t->width][t->length]) {
    for (int w = 0; w < t->width; w++) {
        for (int l = 0; l < t->length; l++) {
            vec2 point = (vec2) {(double)w * t->scaleFactor, (double) l *t->scaleFactor};
            double (*heightGrid)[t->length] = (double (*)[t->length]) t->heightMap;
            heightGrid[w][l] = perlin(t,gradients,point) * (double) t->height;
            //printf("%f\n", heightGrid[w][l]);
        }
    }
}

void createMesh(terrain *t) {
    double (*heightGrid)[t->length] = (double (*)[t->length]) t->heightMap;
}


terrain *generateTerrain(int width, int length, int height, double scaleFactor) {
    terrain *t = malloc(sizeof(terrain));
    double *heightMap = (double*) malloc(sizeof(double)* width * length);
    *t = (terrain) {width,length,height,scaleFactor,heightMap};

    vec2 (*gradients)[length] = malloc(sizeof(vec2) * width * length);
    randomGradients(t, gradients);
    fillHeightMap(t, gradients);
    createMesh(t);
    free(gradients);
    
    return t;
}


void freeTerrain(terrain *t) {
    free(t->heightMap);
    free(t);
}
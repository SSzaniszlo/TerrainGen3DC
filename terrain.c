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

vec3 normal(tri t) {
    vec3 u = (vec3){t.p1.x - t.p0.x, t.p1.y - t.p0.y, t.p1.z- t.p0.z};
    vec3 v = (vec3){t.p2.x - t.p0.x, t.p2.y - t.p0.y, t.p2.z- t.p0.z};

    return(vec3){(u.y*v.z - u.z*v.y),(u.z*v.x - u.x*v.z),(u.x*v.y - u.y*v.x)};
}


void randomGradients(terrain *t, vec2 gradients[t->width][t->length]) {
    for (int w = 0; w < t->width; w++) {
        for (int l = 0; l < t->length; l++) {
            gradients[w][l] = (vec2) {randf(-1,1),randf(-1,1)};
            //printf("%f %f\n", gradients[w][l].x, gradients[w][l].y);
        }
    }
}

void fillHeightMap(terrain *t, vec2 gradients[t->width][t->length], double heightMap[t->width][t->length]) {
    for (int w = 0; w < t->width; w++) {
        for (int l = 0; l < t->length; l++) {
            vec2 point = (vec2) {(double)w * t->scaleFactor, (double) l *t->scaleFactor};
            double h = perlin(t,gradients,point) * (double) t->height;
            //if (h <= t->height / 2) h = t->height / 2;
            heightMap[w][l] = h;
            //printf("%f\n", heightGrid[w][l]);
        }
    }
}

void createMesh(terrain *t, double heightMap[t->width][t->length], mesh *m) {
    m->size = ((t->width - 1) * (t->length - 1)) * 2;
    tri *tris = malloc(sizeof(tri) * m->size);
    
    int i = 0;
    for (int w = 0; w < t->width - 1; w+= 1) {
        for (int l = 0; l < t->length - 1; l+= 1) {
            tri t0 = (tri) {(vec3){w,heightMap[w][l],l},(vec3){w+1,heightMap[w+1][l+1],l+1},(vec3){w+1,heightMap[w+1][l],l}};
            tri t1 = (tri) {(vec3){w,heightMap[w][l],l},(vec3){w,heightMap[w][l+1],l+1},(vec3){w+1,heightMap[w+1][l+1],l+1}};

            t0.normal = normal(t0);
            t1.normal = normal(t1);

            tris[i] = t0;
            tris[i+1] = t1;
            i+=2;
        }
    }
    
    m->tris = tris;
    t->mesh = m;
}


terrain *generateTerrain(int width, int length, int height, double scaleFactor) {
    terrain *t = malloc(sizeof(terrain));
    // = (double*) malloc(sizeof(double)* width * length);
    
    mesh *mesh = malloc(sizeof(mesh));
    
    *t = (terrain) {width,length,height,scaleFactor,mesh};

    double heightMap[width][length];
    vec2 (*gradients)[length] = malloc(sizeof(vec2) * width * length);
    randomGradients(t, gradients);
    fillHeightMap(t, gradients, heightMap);
    createMesh(t, heightMap, mesh);
    free(gradients);
    
    return t;
}


void freeTerrain(terrain *t) {
    free(t->mesh);
    free(t);
}
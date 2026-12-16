#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct vec3 {
    float x,y,z;
} vec3;

typedef struct vec2 {
    float x,y;
} vec2;

typedef struct tri {
    vec3 p0,p1,p2;
    vec3 normal;
} tri;

typedef struct mesh {
    int size;
    tri *tris;
} mesh;

#endif
#include <SDL.h>
#include "structs.h"
#include "terrain.h"

typedef struct camera {
    vec3 pos;
    vec3 ori;
    vec3 surfacePos;
    vec3 velocity;
} camera;

typedef struct display {
    int width,height;
} display;

void startRenderer(display d, camera *cam, terrain *t);
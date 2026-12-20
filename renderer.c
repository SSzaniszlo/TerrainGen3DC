#include "renderer.h"
#include <stdbool.h>
#include <stdio.h>
#include <math.h>

vec3 project(vec3 point, camera *cam) {
    
    double x = point.x - cam->pos.x;
    double y = point.y - cam->pos.y;
    double z = point.z - cam->pos.z;

    double tx = cam->ori.x;
    double ty = cam->ori.y;
    double tz = cam->ori.z;
    
    double dx = cos(ty) * (sin(tz) * y + cos(tz) * x) - sin(ty) * z;
    double dy = sin(tx) * (cos(ty) * z + sin(ty) * (sin(tz) * y + cos(tz) * x)) + cos(tx) * (cos(tz) * y - sin(tz) * x);
    double dz = cos(tx) * (cos(ty) * z + sin(ty) * (sin(tz) * y + cos(tz) * x)) - sin(tx) * (cos(tz) * y - sin(tz) * x);

    double projectedX = (cam->surfacePos.z / dz) * dx + cam->surfacePos.x;
    double projectedY = (cam->surfacePos.z / dz) * (-dy) + cam->surfacePos.y;


    return (vec3) {projectedX, projectedY, dz};
}


bool behindCamera(tri t) {
    return (t.p0.z <= 0 || t.p1.z <= 0 || t.p2.z <= 0);
}

int compZValue(const void *a, const void *b) {
    tri x = *(const tri *)a;
    tri y = *(const tri *)b;

    if (x.p0.z > y.p0.z) {
        return - 1; 
    }

    if (x.p0.z < y.p0.z) {
        return 1;
    }

    return 0;
}

void render(camera *cam, terrain *terrain, SDL_Renderer *r, SDL_Vertex *vertices) {
    SDL_SetRenderDrawColor(r,0,0,0,0xff);
    SDL_RenderClear(r);

    SDL_SetRenderDrawColor(r,0xff,0xff,0xff,0xff);


    mesh *m = terrain->mesh;
    tri triangles[m->size];
    int n = 0;
    for (int i = 0; i < m->size; i++) {
        tri t = m->tris[i];
        tri proj = (tri) {project(t.p0, cam),project(t.p1, cam),project(t.p2, cam), t.normal};
        

        if (!behindCamera(proj)) {
            triangles[n] = proj;
            n++;

        }
    }

    qsort(triangles, n, sizeof(tri), compZValue);
    int vertexCount = 0;
    for (int i = 0; i < n; i++) {
        
        tri proj = triangles[i];
        vec3 n = proj.normal;

        float colourF = ((n.y*255) / sqrt((n.x*n.x + n.y*n.y + n.z*n.z))) + 0.5f;
        if (colourF < 0.0f) colourF = 0.0f;
        if (colourF > 255.0f) colourF = 255.0f;
        Uint8 colour = (Uint8) floor(colourF);

        vertices[vertexCount]   = (SDL_Vertex) {(SDL_FPoint){proj.p0.x, proj.p0.y}, (SDL_Color){colour,colour,colour,0xff}};
        vertices[vertexCount+1] = (SDL_Vertex) {(SDL_FPoint){proj.p1.x, proj.p1.y},(SDL_Color){colour,colour,colour,0xff}};
        vertices[vertexCount+2] = (SDL_Vertex) {(SDL_FPoint){proj.p2.x, proj.p2.y}, (SDL_Color){colour,colour,colour,0xff}};
        vertexCount+=3;
    }

    
    SDL_RenderGeometry(r,NULL,vertices,vertexCount,NULL,0);
    SDL_RenderPresent(r);
}

void init(display d, SDL_Window **w, SDL_Renderer **r) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Unable to init SDL: %s", SDL_GetError());
        exit(1);
    }

    *w = SDL_CreateWindow("TerrainGen",0,0,d.width,d.height,0);

    if (!*w) {
        SDL_Log("Enable to init window %s" , SDL_GetError());
        exit(1);
    }

    *r = SDL_CreateRenderer(*w, -1, 0);

    if (!*r) {
        SDL_Log("Failed to create renderer: %s", SDL_GetError());
        exit(1);
    }


}

void processInput(double deltaTime, camera *cam, terrain *t, bool *run) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) *run = false;
    }
    
    
    const Uint8 *keyState = SDL_GetKeyboardState(0);

    if (keyState[SDL_SCANCODE_ESCAPE]) *run = false;

    if (keyState[SDL_SCANCODE_W]) {
        cam->velocity.z += (deltaTime * 20) * cos(cam->ori.y);
        cam->velocity.x += (deltaTime * 20) * sin(cam->ori.y);
    }

    if (keyState[SDL_SCANCODE_A]) {
        cam->velocity.z -= (deltaTime * 20) * cos(cam->ori.y + M_PI_2);
        cam->velocity.x -= (deltaTime * 20) * sin(cam->ori.y + M_PI_2);
    }

    if (keyState[SDL_SCANCODE_D]) {
        cam->velocity.z += (deltaTime * 20) * cos(cam->ori.y + M_PI_2);
        cam->velocity.x += (deltaTime * 20) * sin(cam->ori.y + M_PI_2);
    }

    if (keyState[SDL_SCANCODE_S]) {
        cam->velocity.z -= (deltaTime * 20) * cos(cam->ori.y);
        cam->velocity.x -= (deltaTime * 20) * sin(cam->ori.y);
    }

    if (keyState[SDL_SCANCODE_Q]) {
        cam->velocity.y += deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_Z]) {
        cam->velocity.y -= deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_RIGHT]) {
        cam->ori.y += deltaTime * 0.5f;
    }

    if (keyState[SDL_SCANCODE_LEFT]) {
        cam->ori.y -= deltaTime * 0.5f;
    }

    if (keyState[SDL_SCANCODE_UP]) {
        cam->ori.x -= deltaTime * 0.5f;
    }

    if (keyState[SDL_SCANCODE_DOWN]) {
        cam->ori.x += deltaTime * 0.5f;
    }

    cam->pos.x += cam->velocity.x * deltaTime;
    cam->pos.y += cam->velocity.y * deltaTime;
    cam->pos.z += cam->velocity.z * deltaTime;


    if (fabs(cam->velocity.x) > 0.5f) cam->velocity.x -= (10 * deltaTime * copysign(1,cam->velocity.x)); else cam->velocity.x = 0;
    if (fabs(cam->velocity.y) > 0.5f) cam->velocity.y -= (10 * deltaTime * copysign(1,cam->velocity.y)); else cam->velocity.y = 0;
    if (fabs(cam->velocity.z) > 0.5f) cam->velocity.z -= (10 * deltaTime * copysign(1,cam->velocity.z)); else cam->velocity.z = 0;
}

void startRenderer(display d, camera *cam, terrain *t) {
    
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    
    init(d, &window, &renderer);
    double ticksCount = 0.0f;
    bool run = true;
    SDL_Vertex *vertices = malloc(sizeof(SDL_Vertex) * t->mesh->size * 3);
    while (run) {

        //printf("Cam pos: %f %f %f Orientation: %f %f %f Velocity %f %f %f\n", cam->pos.x,cam->pos.y,cam->pos.z, cam->ori.x,cam->ori.y,cam->ori.z,cam->velocity.x,cam->velocity.y,cam->velocity.z);
        
        while (!SDL_TICKS_PASSED(SDL_GetTicks(), ticksCount + 16));
        
        double deltaTime = (SDL_GetTicks() - ticksCount) / 1000.0f;
        ticksCount = SDL_GetTicks();

        processInput(deltaTime, cam, t, &run);
        render(cam, t, renderer, vertices);

    }

    free(vertices);


}
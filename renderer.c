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


vec3 normal(tri t) {
    vec3 u = (vec3){t.p1.x - t.p0.x, t.p1.y - t.p0.y, t.p1.z- t.p0.z};
    vec3 v = (vec3){t.p2.x - t.p0.x, t.p2.y - t.p0.y, t.p2.z- t.p0.z};

    return(vec3){(u.y*v.z - u.z*v.y),(u.z*v.x - u.x*v.z),(u.x*v.y - u.y*v.x)};
}

bool behindCamera(tri t) {
    return (t.p0.z <= 0 || t.p1.z <= 0 || t.p2.z <= 0);
}


void render(camera *cam, terrain *terrain, SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r,0,0,0,0xff);
    SDL_RenderClear(r);

    SDL_SetRenderDrawColor(r,0xff,0xff,0xff,0xff);

    //int divideFactor = t->width;

    mesh *m = terrain->mesh;

    int count = 0;
    SDL_Vertex vertices[m->size*3];

    for (int i = 0; i < m->size; i++) {
        tri t = m->tris[i];
        
        vec3 n = normal(t);
        
        float colourF = ((n.y*255) / (n.x*n.x + n.y*n.y + n.z*n.z)) + 0.5f;
        if (colourF < 0.0f) colourF = 0.0f;

        Uint8 colour = (Uint8) colourF;
        //printf("%f\n", n.y);
        tri proj = (tri) {project(t.p0, cam),project(t.p1, cam),project(t.p2, cam)};
        
        if (!behindCamera(proj)) {
            
            /*
            if (t.p0.y < terrain->height / 2) {
                SDL_SetRenderDrawColor(r,0xff,0,0,0);
            } else {
                SDL_SetRenderDrawColor(r,0xff,0xff,0xff,0xff);
            }*/
            vertices[count] = (SDL_Vertex) {(SDL_FPoint){proj.p0.x, proj.p0.y}, (SDL_Color){colour,colour,colour,255}};
            vertices[count+1] = (SDL_Vertex) {(SDL_FPoint){proj.p1.x, proj.p1.y},(SDL_Color){colour,colour,colour,255}};
            vertices[count+2] = (SDL_Vertex) {(SDL_FPoint){proj.p2.x, proj.p2.y}, (SDL_Color){colour,colour,colour,255}};
            count+=3;
        
        }
    }

    SDL_RenderGeometry(r,NULL,vertices,count,NULL,0);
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
        cam->pos.z += deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_A]) {
        cam->pos.x -= deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_D]) {
        cam->pos.x += deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_S]) {
        cam->pos.z -= deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_Q]) {
        cam->pos.y += deltaTime * 20;
    }

    if (keyState[SDL_SCANCODE_Z]) {
        cam->pos.y -= deltaTime * 20;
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

}

void startRenderer(display d, camera *cam, terrain *t) {
    
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    
    init(d, &window, &renderer);
    double ticksCount = 0.0f;
    bool run = true;
    while (run) {

        //printf("Cam pos: %f %f %f Orientation: %f %f %f\n", cam->pos.x,cam->pos.y,cam->pos.z, cam->ori.x,cam->ori.y,cam->ori.z);
        
        while (!SDL_TICKS_PASSED(SDL_GetTicks(), ticksCount + 8));
        
        double deltaTime = (SDL_GetTicks() - ticksCount) / 1000.0f;
        ticksCount = SDL_GetTicks();

        processInput(deltaTime, cam, t, &run);
        render(cam, t, renderer);

    }


}
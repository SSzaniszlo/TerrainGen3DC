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


void drawTriangle(SDL_Renderer *r, vec3 p0, vec3 p1, vec3 p2) {
    SDL_RenderDrawLineF(r, p0.x, p0.y, p1.x, p1.y);
    SDL_RenderDrawLineF(r, p1.x, p1.y, p2.x, p2.y);
    SDL_RenderDrawLineF(r, p2.x, p2.y, p0.x, p0.y);
}


void render(camera *cam, terrain *t, SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r,0,0,0,0xff);
    SDL_RenderClear(r);

    SDL_SetRenderDrawColor(r,0xff,0xff,0xff,0xff);

    //int divideFactor = t->width;

    for (int w = 0; w < t->width; w+= 1) {
        for (int l = 0; l < t->length; l+= 1) {
            double (*heightGrid)[t->length] = (double (*)[t->length]) t->heightMap;
            vec3 point = (vec3) {(double) w, heightGrid[w][l], (double) l};
            vec3 proj = project(point, cam);
            
            if (proj.z > 0) SDL_RenderDrawPointF(r,proj.x, proj.y);
        }
    }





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

void processInput(double deltaTime, camera *cam, terrain *t) {
    const Uint8 *keyState = SDL_GetKeyboardState(0);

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

    if (keyState[SDL_SCANCODE_SPACE]) {
        
        
        free(t->heightMap);
        t = generateTerrain(255,255,50,0.01f);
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
        
        while (!SDL_TICKS_PASSED(SDL_GetTicks(), ticksCount + 16));
        
        double deltaTime = (SDL_GetTicks() - ticksCount) / 1000.0f;
        ticksCount = SDL_GetTicks();
        
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) run = false;
        }

        processInput(deltaTime, cam, t);
        render(cam, t, renderer);

    }


}
#include "renderer.h"
#include "terrain.h"


int main(void) {
    terrain *t = generateTerrain(255,255,100,0.1f);
    display d = (display) {800,800};
    camera *cam = malloc(sizeof(camera));
    *cam = (camera) {(vec3) {0,0,0}, (vec3) {0,M_PI_4,0}, (vec3) {d.width / 2, d.height / 2, (d.width / 2.0f)}};

    startRenderer(d,cam,t);

}
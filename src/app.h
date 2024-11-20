
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "raylib.h"

#define SCREEN_W 800
#define SCREEN_H 600

#define SCREEN_W_C SCREEN_W / 2
#define SCREEN_H_C SCREEN_H / 2

#define DRONE_SIZE 16
#define DRONE_POS_OFFSET 16
#define DRONE_RADIUS 64

typedef struct Drone {
    int id;
    Vector2 size;
    Vector2 pos;
} Drone;

typedef struct Swarm {
    Drone* drone;
    struct Swarm* next;
} Swarm;

typedef struct App {
    Swarm* swarm;
    Swarm* iter;


} App;

App* app;

Swarm*  swarm_create(int pSize); // create pSize swarm
void    swarm_free(Swarm* head); // cleanup linked list

Drone*  drone_create(Vector2 pPosition); // pX, pY starting position. Function adds offset

// utils
Vector2 calculate_drone_position(int pIndex, int pTotalDrones); // circle center
Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones); // grid center 


int app_init();
void app_run();
void app_close();
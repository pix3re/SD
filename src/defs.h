#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "SDL.h"
#include "vector.h"

#define DRONE_SIZE 16
#define DRONE_POS_OFFSET 16
#define DRONE_RADIUS 64
#define DRONE_SPEED 1

#define SEPARATION_WEIGHT 1.5f
#define ALIGNMENT_WEIGHT 1.0f
#define COHESION_WEIGHT 1.0f
#define PERCEPTION_RADIUS 50.0f

#define PI 3.14

typedef struct Drone {
    int id;

    float speed;
    float scale;

    Vector2 size;
    Vector2 pos;
    Vector2 velocity;

    int selected;

    struct Drone* next;
} Drone;

typedef struct {
    Drone** drones;
    int size;
    int capacity;
} Drone_a;

typedef enum SwarmForm {
    eCircular,
    eGrid,
    eFlock,
} SwarmForm;

typedef struct Swarm {
    Drone_a* drones;

    int swarmSize;

    float droneScale;

    Vector2 target;
    SwarmForm form : eGrid;
} Swarm;

typedef struct App {
    SDL_Window*     win;
    SDL_Renderer*   ren;

    Swarm*          swarm;

    int             running;
} App_t;

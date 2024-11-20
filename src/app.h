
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
#define DRONE_SPEED 1

typedef struct Drone {
    int id;

    float speed;

    Vector2 size;
    Vector2 pos;

    int selected;
} Drone;

typedef enum SwarmForm {
    eCircular,
    eGrid
} SwarmForm;


// move drone linked list outside from Swarm struct
typedef struct Swarm {
    Drone* drone;
    struct Swarm* next;

    int swarmSize;

    Vector2 target;
    SwarmForm form : eGrid;
} Swarm;

typedef struct App {
    Swarm* swarm;
    Swarm* iter;


} App;

App* app;

Swarm*  swarm_create(int pSize); // create pSize swarm
void    swarm_free(Swarm* head); // cleanup linked list

void    swarm_set_target(Swarm* pSwarm, Vector2 pTarget);
void    swarm_update_drone_pos(Swarm* pSwarm); // updates drone position to swarm target
void    swarm_set_formation(Swarm* pSwarm, SwarmForm pForm);

int     swarm_get_size(Swarm* pSwarm); // total count of drones

void    swarm_drone_push(Swarm* pSwarm); // add drone to the tail
void    swarm_drone_pop(Swarm* pSwarm); // remove last drone from tail

Drone*  drone_create(Vector2 pPosition); // pX, pY starting position. Function adds offset
void    drone_info_box(Swarm* pSwarm); // display selected drone info
void    drone_select(Swarm* pSwarm); // mark drone as selected

// utils
Vector2 calculate_drone_position(int pIndex, int pTotalDrones); // circle center
Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones); // grid center 


int app_init();
void app_run();
void app_close();
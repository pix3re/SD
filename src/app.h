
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


// move drone linked list outside from Swarm struct
typedef struct Swarm {
    Drone* drone;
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
void    drone_free(Swarm* pSwarm);
void    drone_draw(Swarm* pSwarm);

Drone_a*    drone_array_create(int pCapacity);
void        drone_array_add(Drone_a* pArray, Drone* pDrone);
void        drone_array_free(Drone_a* pArray);

// utils
Vector2 calculate_drone_position(int pIndex, int pTotalDrones); // circle center
Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones); // grid center 
Vector2 calculate_drone_position_flock(int pIndex, int pTotalDrones); // calculate flock


int app_init(App_t* app);
void app_run(App_t* app);
void app_close(App_t* app);
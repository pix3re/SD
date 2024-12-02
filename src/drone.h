#pragma once

#include "defs.h"

Drone*  drone_create(Vector2 pPosition); // pX, pY starting position. Function adds offset
void    drone_info_box(Swarm* pSwarm); // display selected drone info
void    drone_select(Swarm* pSwarm); // mark drone as selected
void    drone_free(Drone* pDrone);
void    drone_draw(SDL_Renderer* pRen, Swarm* pSwarm);

Drone_a*    drone_array_create(int pCapacity);
void        drone_array_add(Drone_a* pArray, Drone* pDrone);
void        drone_array_free(Drone_a* pArray);
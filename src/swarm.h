#pragma once

#include "defs.h"
#include "drone.h"
#include "utils.h"

Swarm*  swarm_create(SDL_Renderer* pRen, int pSize); // create pSize swarm
void    swarm_free(Swarm* head); // cleanup linked list


void    swarm_drone_push(Swarm* pSwarm);
void    swarm_drone_pop(Swarm* pSwarm);

void    swarm_set_target(Swarm* pSwarm, Vector2 pTarget);
void    swarm_update_drone_pos(SDL_Renderer* pRen,Swarm* pSwarm); // updates drone position to swarm target
void    swarm_set_formation(Swarm* pSwarm, SwarmForm pForm);


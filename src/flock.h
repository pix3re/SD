#pragma once

#include "app.h"
#include "vector.h"

Vector2 calculate_separation(Drone* pCurrDrone, Swarm* pSwarm, float pRadius);
Vector2 calculate_alignment(Drone* pCurrDrone, Swarm* pSwarm, float radius);
Vector2 calculate_cohesion(Drone* pCurrDrone, Swarm* pSwarm, float radius);

void calculate_drone_flock(Drone* pCurrDrone, Swarm* pSwarm, float pSepW, float pAlW, float pCohW, float pRadius);
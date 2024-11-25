#include "flock.h"

Vector2 calculate_separation(Drone* pCurrDrone, Swarm* pSwarm, float pRadius)
{
   Vector2 steer = {0, 0};
   int count = 0;

   for(Drone* other = pSwarm->drone; other != NULL; other = other->next)
   {

   } 

   return steer;
}

Vector2 calculate_alignment(Drone* pCurrDrone, Swarm* pSwarm, float radius)
{
    Vector2 avgVelocity = {0, 0};
    int count = 0;

    return avgVelocity;
}

Vector2 calculate_cohesion(Drone* pCurrDrone, Swarm* pSwarm, float radius)
{
    Vector2 centerMass = {0, 0}; 
    int count = 0;

    return centerMass;
}

void calculate_drone_flock(Drone* pCurrDrone, Swarm* pSwarm, float pSepW, float pAlW, float pCohW, float pRadius)
{

}
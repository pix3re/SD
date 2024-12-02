#include "swarm.h"

void swarm_drone_push(Swarm* pSwarm)
{
    Drone* current = drone_create((Vector2){800 / 2.0, 600 / 2.0}); 
    drone_array_add(pSwarm->drones, current);
}
void swarm_drone_pop(Swarm* pSwarm)
{
    // TODO: implement removing drones from list
}

Swarm* swarm_create(SDL_Renderer* pRen, int pSize)
{
    Swarm* swarm = malloc(sizeof(Swarm));
    
    swarm->swarmSize = pSize;
    swarm->droneScale = 1.0f;

    Drone_a* drArr = drone_array_create(pSize);

    int renW =0, renH =0;

    SDL_GetRendererOutputSize(pRen, &renW, &renH);

    for (int i=0; i<pSize; i++) {
        Drone* newDrone = drone_create(calculate_drone_position_grid(i, pSize, renW, renH));

        drone_array_add(drArr, newDrone);
    }

    swarm->drones = drArr;
    
    return swarm;
}

void swarm_free(Swarm* head)
{
    //drone_free(head->drone);
}

void swarm_set_target(Swarm* pSwarm, Vector2 pTarget)
{
    if (pSwarm == NULL)
    {
        fprintf(stderr, "[SWARM] - Failed to access swarm for target\n.");
    }
    else 
    {
        pSwarm->target.x = pTarget.x;
        pSwarm->target.y = pTarget.y;
    }        
}

void swarm_update_drone_pos(SDL_Renderer* pRen, Swarm* pSwarm)
{
    if (pSwarm == NULL)
    {
        fprintf(stderr, "[SWARM] - Invalid swarm pointer.\n");
        return;
    }

    Drone_a* drones = pSwarm->drones;
    Vector2 target = pSwarm->target; // Center of the formation

    int renW = 0;
    int renH = 0;

    SDL_GetRendererOutputSize(pRen, &renW, &renH);

    for (int i=0; i<drones->size; i++)
    {
        Drone* cd = drones->drones[i]; // Current drone

        // Calculate target position in the formation
        Vector2 targetFormationPos;

        if (pSwarm->form == eCircular)
        {
            targetFormationPos = calculate_drone_position(i, drones->size, renW, renH);
        }
        else
        {
            targetFormationPos = calculate_drone_position_grid(i, drones->size, renW, renH);
        }

        // Offset formation position to align with the swarm's target center

        targetFormationPos.x += target.x - renW / 2;
        targetFormationPos.y += target.y - renH / 2;

        // Check if the drone is not yet at its target position
        if (fabs(cd->pos.x - targetFormationPos.x) > 0.01f || 
            fabs(cd->pos.y - targetFormationPos.y) > 0.01f) // Small tolerance for floating-point inaccuracies
        {
            // Calculate direction vector
            float dx = targetFormationPos.x - cd->pos.x;
            float dy = targetFormationPos.y - cd->pos.y;

            // Calculate distance to target
            float distance = sqrtf(dx * dx + dy * dy);

            if (distance > cd->speed) // Only move if distance is greater than speed
            {
                // Normalize direction vector and scale by speed
                cd->pos.x += (dx / distance) * cd->speed;
                cd->pos.y += (dy / distance) * cd->speed;
            }
            else
            {
                // Snap to target if within one step of it
                cd->pos.x = targetFormationPos.x;
                cd->pos.y = targetFormationPos.y;
            }
        }
    }
}


void swarm_set_formation(Swarm* pSwarm, SwarmForm pForm)
{
    pSwarm->form = pForm;
}

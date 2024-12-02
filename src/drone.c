#include "drone.h"

Drone_a* drone_array_create(int pCapacity)
{
    if (pCapacity <= 0) pCapacity = 10;

    Drone_a* array = malloc(sizeof(Drone_a));

    array->drones = malloc(pCapacity * sizeof(Drone*));

    array->size = 0;
    array->capacity = pCapacity;

    return array;
}

void drone_array_add(Drone_a* pArray, Drone* pDrone)
{
    if (!pArray || !pDrone) return;

    if (pArray->size >= pArray->capacity)
    {
        int newCapacity = pArray->capacity * 2;
        Drone** newDrones = realloc(pArray->drones, newCapacity * sizeof(Drone*));

        pArray->drones = newDrones;
        pArray->capacity = newCapacity;
    }

    pArray->drones[pArray->size++] = pDrone;
}

void drone_array_free(Drone_a* pArray)
{
    if (!pArray) return;

    for (int i=0; i< pArray->size; i++)
    {
        if (pArray->drones[i])
        {
            free(pArray->drones[i]);
        }
    }

    free(pArray->drones);
    free(pArray);
}

Drone* drone_create(Vector2 pPosition)
{
    Drone* tmp = malloc(sizeof(Drone));

    if (tmp == NULL)
    {
        fprintf(stderr, "[MEMORY] - Failed to allocate memory for Drone.\n");
        exit(1);
    }

    tmp->id = 0;
    tmp->speed = DRONE_SPEED;
    tmp->size.x = DRONE_SIZE;
    tmp->size.y = DRONE_SIZE;
    tmp->pos.x = pPosition.x;
    tmp->pos.y = pPosition.y;
    tmp->next = NULL;

    return tmp;
}
/*
void drone_select(Swarm* pSwarm)
{
    Vector2 mousePos = GetMousePosition();
    Drone_a* drArr = pSwarm->drones;

    for(int i=0; i<drArr->size; i++)
    {
        Drone* cd = drArr->drones[i]; // TODO: No need to do usless copy

        if (cd->pos.x < mousePos.x && cd->pos.x + cd->size.x > mousePos.x && 
            cd->pos.y < mousePos.y && cd->pos.y + cd->size.y > mousePos.y)
        {
            cd->selected = 1;
        }
        else
        {
            cd->selected = 0;
        }
    }
}

void drone_info_box(Swarm* pSwarm)
{
    for (int i=0; i<pSwarm->drones->size; i++)
    {
        Drone* cd = pSwarm->drones->drones[i];

        if (cd->selected)
        {
            //DrawRectangleV((Vector2){10, 140}, (Vector2){200, 60}, GRAY);
            //DrawText(TextFormat("Drone id: [%i]", cd->id), 15, 150, 10, LIGHTGRAY);
            //DrawText(TextFormat("Drone position: [%.2f, %.2f]", cd->pos.x, cd->pos.y), 15, 160, 10, LIGHTGRAY);
            //DrawText(TextFormat("Drone speed: [%i]", cd->speed), 15, 170, 10, LIGHTGRAY);
        }
    }
}
*/

// TODO: adapt to free one drone at the time
void drone_free(Drone* pDrone)
{
    Drone* head = pDrone;
    Drone* tmp;

    while (head != NULL)
    {
        tmp = head->next;
        free(head);
        head = tmp;
    }
}

void drone_draw(SDL_Renderer* pRen, Swarm* pSwarm)
{
    Drone_a* drones = pSwarm->drones;
    SDL_FRect droRect;

    SDL_SetRenderDrawColor(pRen, 255, 255, 255, 255);

    for(int i=0; i<drones->size; i++)
    {
        Drone* dr = drones->drones[i];
        dr->size.x *= pSwarm->droneScale;
        dr->size.y *= pSwarm->droneScale;

        droRect.w = dr->size.x;
        droRect.h = dr->size.y;
        droRect.x = dr->pos.x;
        droRect.y = dr->pos.y;

        SDL_RenderDrawRectF(pRen, &droRect);
    }
        
    SDL_SetRenderDrawColor(pRen, 0, 0, 0, 0);
}

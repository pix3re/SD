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


Swarm*  swarm_create(int pSize); // create pSize swarm
void    swarm_free(Swarm* head); // cleanup linked list

Drone*  drone_create(Vector2 pPosition); // pX, pY starting position. Function adds offset

// utils
Vector2 calculate_drone_position(int pIndex, int pTotalDrones); // circle center
Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones); // grid center 

int main(void)
{
    InitWindow(SCREEN_W, SCREEN_H, "Sandbox");

    Swarm* swarm = swarm_create(32);
    Swarm* current = swarm;


    while (!WindowShouldClose())
    {
        // UPDATE


        // DRAW
        BeginDrawing();

            ClearBackground(DARKGRAY);

            while(current != NULL) 
            {
                DrawRectangleV(current->drone->pos, current->drone->size, MAROON);
                current = current->next;
            }


            //DrawText("Drone Swarm", 190, 200, 20, LIGHTGRAY);
        EndDrawing();

        current = swarm;
    }

    swarm_free(current);
    swarm_free(swarm);

    CloseWindow();

    return 0;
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
    tmp->size.x = DRONE_SIZE;
    tmp->size.y = DRONE_SIZE;
    tmp->pos.x = pPosition.x;
    tmp->pos.y = pPosition.y;

    return tmp;
}

Swarm* swarm_create(int pSize)
{
    Swarm* head = NULL;
    Swarm* current = NULL;
    
    for (int i=0; i<pSize; i++) {
        Swarm* new_node = malloc(sizeof(Swarm));

        if (new_node == NULL)
        {
            fprintf(stderr, "[MEMORY] - Failed to allocate memory for Swarm node.\n");
            exit(1);
        }

        new_node->drone = drone_create(calculate_drone_position_grid(i, pSize));
        new_node->next = NULL;

        if (head == NULL)
        {
            head = new_node;
            current = head;
        } 
        else 
        {
            current->next = new_node;
            current = new_node;
        }
    }

    return head;
}

void swarm_free(Swarm* head)
{
    Swarm* current = head;

    while (current != NULL)
    {
        Swarm* next = current->next;
        free(current->drone);
        free(current);

        current = next;
    }
}

Vector2 calculate_drone_position(int pIndex, int pTotalDrones)
{
    // Calculate the angle for this drone
    float angle = (2 * PI / pTotalDrones) * pIndex;

    // Calculate the x and y coordinates based on the angle
    Vector2 pos;
    pos.x = SCREEN_W_C + (float)(DRONE_RADIUS * cos(angle));
    pos.y = SCREEN_H_C + (float)(DRONE_RADIUS * sin(angle));

    return pos;
}

Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones)
{
    int cols = (int)ceil(sqrt(pTotalDrones));
    int rows = (pTotalDrones + cols - 1) / cols;

    int cell_w = SCREEN_W / DRONE_POS_OFFSET; //(cols + 1);
    int cell_h = SCREEN_H / DRONE_POS_OFFSET; //(rows + 1);

    int row = pIndex / cols;
    int col = pIndex % cols;

    Vector2 pos;
    pos.x = (float)SCREEN_W_C - (cols / 2) * cell_w + col * cell_w;
    pos.y = (float)SCREEN_H_C - (rows / 2) * cell_h + row * cell_h;

    return pos;
}
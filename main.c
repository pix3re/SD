#include <stdlib.h>

#include "raylib.h"

#define SCREEN_W 800
#define SCREEN_H 600

#define DRONE_SIZE 16

typedef struct {
    int id;
    Vector2 size;
    Vector2 pos;
} Drone;

int main(void)
{
    InitWindow(SCREEN_W, SCREEN_H, "Sandbox");

    Drone* d1 = malloc(sizeof(Drone));
    d1->id = 0;
    d1->size.x = DRONE_SIZE;
    d1->size.y = DRONE_SIZE;
    d1->pos.x = (SCREEN_W + DRONE_SIZE) / 2;
    d1->pos.y = (SCREEN_H + DRONE_SIZE) / 2;

    while (!WindowShouldClose())
    {
        // UPDATE


        // DRAW
        BeginDrawing();

            ClearBackground(DARKGRAY);

            DrawRectangleV(d1->pos, d1->size, MAROON);

            DrawText("Drone swarms", 190, 200, 20, LIGHTGRAY);

        EndDrawing();
    }

    free(d1);

    CloseWindow();

    return 0;
}
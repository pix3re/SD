#include "app.h"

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

void drone_select(Swarm* pSwarm)
{
    Drone* head = pSwarm->drone;
    Vector2 mousePos = GetMousePosition();

    while (head != NULL)
    {
        Drone* cd = head; // TODO: No need to do usless copy

        if (cd->pos.x < mousePos.x && cd->pos.x + cd->size.x > mousePos.x && 
            cd->pos.y < mousePos.y && cd->pos.y + cd->size.y > mousePos.y)
        {
            cd->selected = 1;
        }
        else
        {
            cd->selected = 0;
        }

        head = head->next;
    }
}

void drone_info_box(Swarm* pSwarm)
{
    Drone* head = pSwarm->drone;

    while (head != NULL)
    {
        Drone* cd = head;

        if (cd->selected)
        {
            DrawRectangleV((Vector2){10, 140}, (Vector2){200, 60}, GRAY);
            DrawText(TextFormat("Drone id: [%i]", cd->id), 15, 150, 10, LIGHTGRAY);
            DrawText(TextFormat("Drone position: [%.2f, %.2f]", cd->pos.x, cd->pos.y), 15, 160, 10, LIGHTGRAY);
            DrawText(TextFormat("Drone speed: [%i]", cd->speed), 15, 170, 10, LIGHTGRAY);
        }

        head = head->next;
    }
}

Swarm* swarm_create(int pSize)
{
    Swarm* swarm = malloc(sizeof(Swarm));
    Drone* head = NULL;
    
    swarm->drone = NULL;
    swarm->swarmSize = pSize;

    for (int i=0; i<pSize; i++) {
        Drone* newDrone = drone_create(calculate_drone_position_grid(i, pSize));
        newDrone->next = NULL;

        if (swarm->drone == NULL) 
        {
            swarm->drone = newDrone;
        }
        else
        {
            head->next = newDrone;
        }

        head = newDrone;
    }

    return swarm;
}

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

void swarm_free(Swarm* head)
{
    drone_free(head->drone);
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

void swarm_update_drone_pos(Swarm* pSwarm)
{
    if (pSwarm == NULL)
    {
        fprintf(stderr, "[SWARM] - Invalid swarm pointer.\n");
        return;
    }

    Drone* head = pSwarm->drone;
    Vector2 target = pSwarm->target; // Center of the formation
    int droneIndex = 0;

    while (head != NULL)
    {
        Drone* cd = head; // Current drone

        if (cd == NULL)
        {
            fprintf(stderr, "[SWARM] - Found a node with no drone.\n");
            head = head->next;
            droneIndex++;
            continue;
        }

        // Calculate target position in the formation
        Vector2 targetFormationPos;

        if (pSwarm->form == eCircular)
        {
            targetFormationPos = calculate_drone_position(droneIndex, swarm_get_size(pSwarm));
        }
        else
        {
            targetFormationPos = calculate_drone_position_grid(droneIndex, swarm_get_size(pSwarm));
        }

        // Offset formation position to align with the swarm's target center
        targetFormationPos.x += target.x - GetRenderWidth() / 2;
        targetFormationPos.y += target.y - GetRenderHeight() / 2;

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

        droneIndex++;
        head = head->next;
    }
}


void swarm_set_formation(Swarm* pSwarm, SwarmForm pForm)
{
    pSwarm->form = pForm;
}

int swarm_get_size(Swarm* pSwarm)
{
    return pSwarm->swarmSize;
}

void swarm_drone_push(Swarm* pSwarm)
{
    Drone* head = pSwarm->drone;

    while (head != NULL)
    {
        if (head->next == NULL)
        {
            Drone* current = drone_create((Vector2){GetRenderWidth() / 2.0, GetRenderHeight() / 2.0}); 
            current->next = NULL;

            head->next = current;
            pSwarm->swarmSize++;
        
            break;
        }

        head = head->next;
    }
}

void swarm_drone_pop(Swarm* pSwarm)
{
    // TODO: implement removing drones from list
}

void drone_draw(Swarm* pSwarm)
{
    Drone* head = pSwarm->drone;
    while(head != NULL) 
    {
        DrawRectangleV(head->pos, head->size, MAROON);
        head = head->next;
    }
        
}

Vector2 calculate_drone_position(int pIndex, int pTotalDrones)
{
    // Calculate the angle for this drone
    float angle = (2 * PI / pTotalDrones) * pIndex;

    // Calculate the x and y coordinates based on the angle
    Vector2 pos;
    pos.x = GetRenderWidth() / 2  + (float)(DRONE_RADIUS * cos(angle));
    pos.y = GetRenderHeight() / 2 + (float)(DRONE_RADIUS * sin(angle));

    return pos;
}

Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones)
{
    int cols = (int)ceil(sqrt(pTotalDrones));
    int rows = (pTotalDrones + cols - 1) / cols;

    int cell_w = GetRenderWidth() / DRONE_POS_OFFSET; //(cols + 1);
    int cell_h = GetRenderHeight() / DRONE_POS_OFFSET; //(rows + 1);

    int row = pIndex / cols;
    int col = pIndex % cols;

    Vector2 pos;
    pos.x = (float)GetRenderWidth() / 2 - (cols / 2) * cell_w + col * cell_w;
    pos.y = (float)GetRenderHeight() / 2 - (rows / 2) * cell_h + row * cell_h;

    return pos;
}

Vector2 calculate_drone_position_flock(int pIndex, int pTotalDrones)
{

}

int app_init()
{
    InitWindow(800, 600, "Sandbox");

    SetWindowState(FLAG_WINDOW_RESIZABLE);

    SetTargetFPS(120);

    app = malloc(sizeof(App));

    if (app == NULL)
    {
        fprintf(stderr, "[MEMORY] - Failed to allocate memory for App.\n");
        
        return 0;
    }

    app->swarm = swarm_create(8);

    swarm_set_target(app->swarm, (Vector2){GetRenderWidth() / 2, GetRenderHeight() / 2});

    return 1;
}

void app_run()
{
    while (!WindowShouldClose())
    {
        // UPDATE
       if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
       {
            swarm_set_target(app->swarm, GetMousePosition());
       } 
       if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
       {
            drone_select(app->swarm);
       }

       if (IsKeyPressed(KEY_Q))
       {
            swarm_set_formation(app->swarm, eCircular);
       }
       if (IsKeyPressed(KEY_W))
       {
            swarm_set_formation(app->swarm, eGrid);
       }
       if (IsKeyPressed(KEY_E))
       {
            swarm_set_formation(app->swarm, eFlock);
       }
       if (IsKeyPressed(KEY_A))
       {
            swarm_drone_push(app->swarm);
       }

       swarm_update_drone_pos(app->swarm);

        // DRAW
        BeginDrawing();

            ClearBackground(DARKGRAY);

            drone_draw(app->swarm);

            DrawFPS(10, 10);

            //DrawText("Drone Swarm", 190, 200, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm target position: [%.2f, %.2f]", app->swarm->target.x, app->swarm->target.y), 10, 40, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm formation: [%s]", app->swarm->form == eCircular ? "Circular" : "Grid"), 10, 80, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm size: [%i]", swarm_get_size(app->swarm)), 10, 120, 20, LIGHTGRAY);

            drone_info_box(app->swarm);

        EndDrawing();
    }
}

void app_close()
{

    swarm_free(app->swarm);
    free(app->swarm);

    free(app);

    CloseWindow();
}
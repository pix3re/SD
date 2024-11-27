#include "app.h"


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
Swarm* swarm_create(SDL_Renderer* pRen, int pSize)
{
    Swarm* swarm = malloc(sizeof(Swarm));
    
    swarm->drone = NULL;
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

void drone_draw(SDL_Renderer* pRen, Swarm* pSwarm)
{
    Drone_a* drones = pSwarm->drones;
    SDL_Rect droRect;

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

        SDL_RenderDrawRect(pRen, &droRect);
    }
        
    SDL_SetRenderDrawColor(pRen, 0, 0, 0, 0);
}

Vector2 calculate_drone_position(int pIndex, int pTotalDrones, int pRenW, int pRenH)
{
    // Calculate the angle for this drone
    float angle = (2 * PI / pTotalDrones) * pIndex;

    // Calculate the x and y coordinates based on the angle
    Vector2 pos;
    pos.x = pRenW / 2  + (float)(DRONE_RADIUS * cos(angle));
    pos.y = pRenH / 2 + (float)(DRONE_RADIUS * sin(angle));

    return pos;
}

Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones, int pRenW, int pRenH)
{
    int cols = (int)ceil(sqrt(pTotalDrones));
    int rows = (pTotalDrones + cols - 1) / cols;

    int cell_w = pRenW / DRONE_POS_OFFSET; //(cols + 1);
    int cell_h = pRenH / DRONE_POS_OFFSET; //(rows + 1);

    int row = pIndex / cols;
    int col = pIndex % cols;

    Vector2 pos;
    pos.x = (float)pRenW / 2 - (cols / 2) * cell_w + col * cell_w;
    pos.y = (float)pRenH / 2 - (rows / 2) * cell_h + row * cell_h;

    return pos;
}

Vector2 calculate_drone_position_flock(int pIndex, int pTotalDrones)
{

}

int app_init(App_t* app)
{
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
    {
        fprintf(stderr, "Failed to init SDL.\n%s", SDL_GetError());
        exit(1);
    }

    app->win = SDL_CreateWindow("Sandbox", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, SDL_WINDOW_RESIZABLE);

    if (!app->win)
    {
        fprintf(stderr, "Failed to create window.\n%s", SDL_GetError());
        exit(1);
    }

    app->ren = SDL_CreateRenderer(app->win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!app->ren)
    {
        fprintf(stderr, "Failed to create renderer.\n%s", SDL_GetError());
        exit(1);
    }

    app->swarm = swarm_create(app->ren, 8);
    
    swarm_set_target(app->swarm, (Vector2){800 / 2, 600 / 2});

    app->running = 1;

    return 1;
}

void app_run(App_t* app)
{
    SDL_Event e;

    SDL_Rect rect = {0, 0, 20, 20};

    while (app->running)
    {
        /*
        // UPDATE
       if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
       {
            swarm_set_target(app->swarm, GetMousePosition());
       } 
       if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
       {
            drone_select(app->swarm);
       }

       if (IsKeyPressed(KEY_N)) {
            if (app->swarm->droneScale <= 0.1) return;

            app->swarm->droneScale -= 0.1f;
       }

       if (IsKeyPressed(KEY_M)) {
            if (app->swarm->droneScale >= 2.0) return;

            app->swarm->droneScale += 0.1f;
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
        */

        // DRAW
        /*
        BeginDrawing();

            ClearBackground(DARKGRAY);

            drone_draw(app->swarm);

            DrawFPS(10, 10);

            //DrawText("Drone Swarm", 190, 200, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm target position: [%.2f, %.2f]", app->swarm->target.x, app->swarm->target.y), 10, 40, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm formation: [%s]", app->swarm->form == eCircular ? "Circular" : "Grid"), 10, 80, 20, LIGHTGRAY);
            DrawText(TextFormat("Swarm size: [%i]", app->swarm->drones->size), 10, 120, 20, LIGHTGRAY);

            drone_info_box(app->swarm);

        EndDrawing();
        */

       while(SDL_PollEvent(&e) != 0)
       {
            if(e.type == SDL_QUIT)
            {
                app->running = 0;
            } 
       }

       swarm_update_drone_pos(app->ren, app->swarm);

        SDL_RenderClear(app->ren);

        drone_draw(app->ren, app->swarm);

        SDL_RenderPresent(app->ren);
    }
}

void app_close(App_t* app)
{
    //drone_array_free(app->swarm->drones);
    //swarm_free(app->swarm);
    free(app->swarm);

    SDL_DestroyRenderer(app->ren);
    SDL_DestroyWindow(app->win);

    free(app);

    SDL_Quit();
}
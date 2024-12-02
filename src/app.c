#include "app.h"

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
        */

       while(SDL_PollEvent(&e) != 0)
       {
            if(e.type == SDL_QUIT)
            {
                app->running = 0;
            } 

            if (e.type == SDL_KEYUP)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_a:
                    swarm_drone_push(app->swarm);
                    break;

                case SDLK_q:
                    swarm_set_formation(app->swarm, eCircular);
                    break;

                case SDLK_w:
                    swarm_set_formation(app->swarm, eGrid);
                    break;

                case SDLK_e:
                    swarm_set_formation(app->swarm, eFlock);
                    break;

                default:
                    break;
                }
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
    drone_array_free(app->swarm->drones);
    //swarm_free(app->swarm);
    free(app->swarm);

    SDL_DestroyRenderer(app->ren);
    SDL_DestroyWindow(app->win);

    free(app);

    SDL_Quit();
}
#include "app.h"

int main(int argc, char** argv)
{
    App_t app;

    if (app_init(&app))
    {
        app_run(&app);
    }

    app_close(&app);

    return 0;
}

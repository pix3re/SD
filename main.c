#include "app.h"

int main(void)
{
    if (app_init())
    {
        app_run();
    }

    app_close();

    return 0;
}

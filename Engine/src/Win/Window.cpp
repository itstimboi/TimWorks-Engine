
#include "Window.hpp"
#include "../Debug/Debug.hpp"

TWOM_Vector openWindows;
TWOM_Vector usedContexts;

bool Init_TWAPI(void)
{
    TWOM_VectorInit(&openWindows, 1);
    TWOM_VectorInit(&usedContexts, 1);

    /* TRUE means initialization succeeded. */
    if (!TWAPI_Init())
    {
        Debug_Print("TWAPI FAILED TO INITIALIZE!");
        TWOM_VectorFree(&openWindows);
        TWOM_VectorFree(&usedContexts);
        return false;
    }

    return true;
}

bool CreateWindow(
    TWAPI_Window** window,
    int width,
    int height,
    const char* title,
    int fullscreen
)
{
    TWAPI_WindowConfig winConfig;
    TWAPI_Window* newWindow;

    if (window == NULL)
    {
        Debug_Print("Invalid window pointer.");
        return false;
    }

    *window = NULL;

    /* Configure the window. */
    winConfig.x = 100;
    winConfig.y = 100;
    winConfig.width = width;
    winConfig.height = height;
    winConfig.title = title;
    winConfig.resizable = 0;
    winConfig.fullscreen = fullscreen;

    /* if(fullscreen)
    {
        winConfig.fullscreen = 0;
    }
    else
    {
        winConfig.fullscreen = 1;
    } */

    /* Create the actual window. */
    newWindow = TWAPI_CreateWindowEx(&winConfig);

    if (newWindow == NULL)
    {
        Debug_Print("Failed to create Window.");
        return false;
    }

    /* Return the newly created window. */
    *window = newWindow;

    /* Register it with the engine. */
    TWOM_VectorInsert(&openWindows, 0, newWindow);

    Debug_Print("Window created successfully!");

    return true;
}

void Shutdown_TWAPI(void)
{
    while (TWOM_VectorSize(&openWindows) > 0)
    {
        TWAPI_Window* window;

        window = (TWAPI_Window*)TWOM_VectorAt(&openWindows, 0);

        if (window != NULL)
        {
            
            TWAPI_DestroyWindow(window);
        }

        TWOM_VectorErase(&openWindows, 0);
    }

    TWOM_VectorFree(&openWindows);
    TWOM_VectorFree(&usedContexts);

    TWAPI_ShutDown();
}

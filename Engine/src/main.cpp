
#include <glad/gl10.h>

#include "Debug/Debug.hpp"
#include "Win/Window.hpp"
#include "Backend/Backend.hpp"

int main(void)
{
    TWAPI_Window* window = NULL;
    RenderingBackend gl10;

    SetDebugLevel(DEBUG_LEVEL_PRINT);

    Debug_Print("Starting Tabuewin.");

    if (!Init_TWAPI())
    {
        Debug_Print("Failed to initialize TimWorks API.");
        return -1;
    }

    if (!CreateWindow(&window, 800, 600, "Tabuewin", 0))
    {
        Debug_Print("Failed to create TimWorks API window.");
        Shutdown_TWAPI();
        return -1;
    }

    TWAPI_SetVSync(window, 1);

    Debug_Print("Creating GL10 context.");

    gl10.Backend = RenderingBackend::API_OpenGL;
    gl10.majorVersion = 1;
    gl10.minorVersion = 0;
    gl10.samples = 4;

    if (!CreateBackendContext(window, &gl10))
    {
        Debug_Print("Failed to create GL10 context.");
        Shutdown_TWAPI();
        return -1;
    }

    glViewport(0, 0, 800, 600);

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    /* Initialize mouse position */

    Debug_Print("Entering main loop.");

    while (!TWAPI_WindowShouldClose(window))
    {
        TWAPI_PollEvents();

        glClear(GL10_COLOR_BUFFER_BIT | GL10_DEPTH_BUFFER_BIT);

        glMatrixMode(GL10_MODELVIEW);
        glLoadIdentity();

        /* Draw triangle in front of camera */

        glBegin(GL10_TRIANGLES);

            glColor3f(1.0f, 0.0f, 0.0f);
            glVertex3f(0.0f, 1.0f, -3.0f);

            glColor3f(0.0f, 1.0f, 0.0f);
            glVertex3f(-1.0f, -1.0f, -3.0f);

            glColor3f(0.0f, 0.0f, 1.0f);
            glVertex3f(1.0f, -1.0f, -3.0f);

        glEnd();

        TWAPI_SwapOpenGLBuffers(window);
    }

    Shutdown_TWAPI();

    return 0;
}

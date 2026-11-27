#ifndef TWSTUFF_H
#define TWSTUFF_H

#include <TWAPI/TWAPI.h>

#include "../Export.h"

namespace TWE
{
    enum class TWBackend
    {
        None,
        TimWorksAPI
    };

    enum class OpenGLProfile
    {
        None,
        Core,
        Compatability,
        Default
    };

    TWE_API TWBackend GetTWBackend();

    TWE_API bool InitializeTWBackend();
    TWE_API void ShutdownTWBackend();

    TWE_API bool SetTWGLVersion(int major = 3, int minor = 3, OpenGLProfile profile = OpenGLProfile::Default, int debug = 0, int samples = 0);

    TWE_API void* CreateTWWindow(
        int width,
        int height,
        const char* title,
        bool fullscreen = false,
        bool visible = true
    );

    TWE_API TWAPI_Window* GetTWAPIWindow(void* window);

    TWE_API bool GLClear();
    TWE_API bool GLInit();

    TWE_API void DestroyTWWindow(void* window);
    TWE_API void MakeTWContextCurrent(void* window);
    TWE_API void SwapTWBuffers(void* window, bool debug);

    TWE_API bool TWWindowShouldClose(void* window);
    TWE_API void PollTWEvents();

    TWE_API void SetTWWindowTitle(
        void* window,
        const char* title
    );

    TWE_API void SetTWWindowSize(
        void* window,
        int width,
        int height
    );

    TWE_API bool GetTWWindowSize(
        void* window,
        int* width,
        int* height
    );

    TWE_API const char* GetGLVersionString();
}

#endif
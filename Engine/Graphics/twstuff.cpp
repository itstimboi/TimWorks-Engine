#include "twstuff.h"

#include <TWAPI/TWAPI.h>

#include <cstdio>
#include <iostream>

#include <glad/gl10.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>

namespace TWE
{
    namespace
    {
        bool initialized = false;

        int requestedGLMajor = 1;
        int requestedGLMinor = 0;
        TWE::OpenGLProfile requestedGLProfile = TWE::OpenGLProfile::Default;
        int requestedGLDebug = 0;
        int requestedGLSamples = 0;

        struct WindowData
        {
            TWAPI_Window* window = NULL;
            bool contextCreated = false;
        };

        // ============================================================
        // OpenGL Function Resolver
        // ============================================================

        GL10ADapiproc LoadGL10Function(const char* name)
        {
            if (!name)
                return NULL;

            // First, ask the TimWorks API.
            auto proc = reinterpret_cast<GL10ADapiproc>(
                TWAPI_GetOpenGLProcAddress(name)
            );

            // wglGetProcAddress can return invalid sentinel values.
            std::uintptr_t address =
                reinterpret_cast<std::uintptr_t>(proc);

            if (address <= 3 || address == UINTPTR_MAX)
                proc = NULL;

        #ifdef _WIN32

            // OpenGL 1.0 and 1.1 functions are exported by opengl32.dll.
            if (!proc)
            {
                static HMODULE openGLModule = []() -> HMODULE
                {
                    HMODULE module = GetModuleHandleA("opengl32.dll");

                    if (!module)
                        module = LoadLibraryA("opengl32.dll");

                    return module;
                }();

                if (openGLModule)
                {
                    proc = reinterpret_cast<GL10ADapiproc>(
                        GetProcAddress(openGLModule, name)
                    );
                }
            }

        #endif

            return proc;
        }
    }

    TWBackend GetTWBackend()
    {
        return TWBackend::TimWorksAPI;
    }

    bool InitializeTWBackend()
    {
        if (initialized)
            return true;

        if (!TWAPI_Init())
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "TimWorks API initialization failed.\n"
            );

            return false;
        }

        initialized = true;

        return true;
    }

    void ShutdownTWBackend()
    {
        /*
         * TimWorks API currently exposes TWAPI_Init(),
         * but no global TWAPI_Shutdown() function.
         *
         * Destroy all windows before calling this function.
         * Do not call a nonexistent shutdown function.
        */

        TWAPI_AudioShutdown();

        initialized = false;
    }

    bool SetTWGLVersion(int major, int minor, OpenGLProfile profile, int debug, int samples)
    {
        if (!initialized || major < 1 || minor < 0 || profile == OpenGLProfile::None)
            return false;

        requestedGLMajor = major;
        requestedGLMinor = minor;
        requestedGLProfile = profile;
        requestedGLDebug = debug;
        requestedGLSamples = samples;

        return true;
    }

    void* CreateTWWindow(
        int width,
        int height,
        const char* title,
        bool fullscreen,
        bool visible
    )
    {
        if (!initialized || width <= 0 || height <= 0)
            return NULL;

        if (!title)
            title = "TimWorks Engine Window";

        /*
         * The current public TimWorks API has no
         * window-visibility setting.
         */
        if (!visible)
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "The current TimWorks API does not "
                "support creating hidden windows.\n"
            );
        }

        auto* data = new WindowData{};

        TWAPI_WindowConfig windowConfig{};

        windowConfig.x = 0;
        windowConfig.y = 0;
        windowConfig.width = width;
        windowConfig.height = height;
        windowConfig.title = title;
        windowConfig.resizable = 1;
        windowConfig.fullscreen = fullscreen ? 1 : 0;

        data->window = TWAPI_CreateWindowEx(
            &windowConfig
        );

        if (!data->window)
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "Window creation failed.\n"
            );

            delete data;
            return NULL;
        }

        TWAPI_OpenGLContextConfig glConfig{};

        glConfig.majorVersion = requestedGLMajor;
        glConfig.minorVersion = requestedGLMinor;
        if (requestedGLProfile == OpenGLProfile::Core)
        {
            glConfig.profile = TWAPI_OPENGL_PROFILE_CORE;
        }
        else if (requestedGLProfile == OpenGLProfile::Compatability)
        {
            glConfig.profile = TWAPI_OPENGL_PROFILE_COMPATIBILITY;
        }
        else if (requestedGLProfile == OpenGLProfile::Default)
        {
            glConfig.profile = TWAPI_OPENGL_PROFILE_DEFAULT;
        }
        else
        {
            glConfig.profile = TWAPI_OPENGL_PROFILE_DEFAULT;
        }

        glConfig.debug = requestedGLDebug;
        glConfig.samples = requestedGLSamples;

        if (!TWAPI_CreateOpenGLContextEx(
                data->window,
                &glConfig))
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "OpenGL context creation failed.\n"
            );

            TWAPI_DestroyWindow(data->window);

            delete data;
            return NULL;
        }

        data->contextCreated = true;

        if (!TWAPI_MakeOpenGLCurrent(data->window))
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "Making the OpenGL context current failed.\n"
            );

            TWAPI_DestroyOpenGLContext(data->window);
            TWAPI_DestroyWindow(data->window);

            delete data;
            return NULL;
        }

        return data;
    }

    TWAPI_Window* GetTWAPIWindow(void* window)
    {
        if (!window)
            return NULL;

        auto* data = static_cast<WindowData*>(window);

        return data->window;
    }

    bool GLInit()
    {
        std::cout << "[TWE GL] Initializing OpenGL..." << std::endl;

        std::cout << "[TWE GL] Loading OpenGL functions..." << std::endl;

        if (!gladLoadGL10(LoadGL10Function))
        {
            std::cerr << "[TWE ERROR] Failed to initialize GLAD!" << std::endl;
            return false;
        }

        std::cout << "[TWE GL] GLAD initialized successfully." << std::endl;

        if (!glEnable || !glClearColor || !glClear || !glGetString)
        {
            std::cerr << "[TWE ERROR] Required OpenGL functions are missing!" << std::endl;
            return false;
        }

        const GL10ubyte* version = glGetString(GL10_VERSION);

        if (!version)
        {
            std::cerr << "[TWE ERROR] Could not retrieve OpenGL version!" << std::endl;
            return false;
        }

        std::cout << "[TWE GL] OpenGL Version: "
                << reinterpret_cast<const char*>(version)
                << std::endl;

        glEnable(GL10_DEPTH_TEST);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        std::cout << "[TWE GL] OpenGL initialization complete." << std::endl;

        return true;
    }

    bool GLClear()
    {
        glClear(GL10_COLOR_BUFFER_BIT | GL10_DEPTH_BUFFER_BIT);

        return true;
    }

    void DestroyTWWindow(void* window)
    {
        if (!window)
            return;

        auto* data = static_cast<WindowData*>(window);

        if (data->window)
        {
            if (data->contextCreated)
            {
                TWAPI_DestroyOpenGLContext(
                    data->window
                );

                data->contextCreated = false;
            }

            TWAPI_DestroyWindow(data->window);
            data->window = NULL;
        }

        delete data;
    }

    void MakeTWContextCurrent(void* window)
    {
        if (!window)
            return;

        auto* data = static_cast<WindowData*>(window);

        if (!data->window || !data->contextCreated)
            return;

        if (!TWAPI_MakeOpenGLCurrent(data->window))
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "Failed to make OpenGL context current.\n"
            );
        }
    }

    void SwapTWBuffers(void* window, bool debug)
    {
        if (!window)
            return;

        auto* data = static_cast<WindowData*>(window);

        if (!data->window || !data->contextCreated)
            return;

        if (!TWAPI_SwapOpenGLBuffers(data->window) && debug)
        {
            std::fprintf(
                stderr,
                "TimWorks Engine: "
                "OpenGL buffer swap failed.\n"
            );
        }
    }

    void PollTWEvents()
    {
        if (!initialized)
            return;

        TWAPI_PollEvents();
    }

    bool TWWindowShouldClose(void* window)
    {
        if (!window)
            return true;

        auto* data = static_cast<WindowData*>(window);

        if (!data->window)
            return true;

        return TWAPI_WindowShouldClose(data->window) != 0;
    }

    void SetTWWindowTitle(
        void* window,
        const char* title
    )
    {
        /*
         * The current public TimWorks API does not
         * expose a window-title setter.
         *
         * The title can be specified when creating
         * the window with CreateTWWindow().
         */

        (void)window;
        (void)title;
    }

    void SetTWWindowSize(
        void* window,
        int width,
        int height
    )
    {
        /*
         * The current public TimWorks API does not
         * expose a window-resize setter.
         */

        (void)window;
        (void)width;
        (void)height;
    }

    bool GetTWWindowSize(
        void* window,
        int* width,
        int* height
    )
    {
        if (!window || !width || !height)
            return false;

        auto* data = static_cast<WindowData*>(window);

        if (!data->window)
            return false;

        TWAPI_GetWindowSize(
            data->window,
            width,
            height
        );

        return *width > 0 && *height > 0;
    }

    const char* GetGLVersionString()
    {
        const GL10ubyte* version = glGetString(GL10_VERSION);

        if (!version)
        {
            std::cerr
                << "[Graphics] glGetString returned NULL.\n";

            return NULL;
        }

        return reinterpret_cast<const char*>(version);
    }
}
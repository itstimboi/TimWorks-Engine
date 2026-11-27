#include "Graphics.h"
#include "twstuff.h"

#include <iostream>
#include <string>
#include <vector>

#define TWE_VERSION_MAJOR 0
#define TWE_VERSION_MINOR 0
#define TWE_VERSION_PATCH 1

namespace TWE
{

    // ============================================================
    // Internal State
    // ============================================================

    static std::vector<GraphicsWindow*> graphicsWindows;

    static GraphicsWindow* currentWindow = NULL;

    static bool graphicsInitialized = false;


    // ============================================================
    // Graphics Window
    // ============================================================

    struct GraphicsWindow
    {
        TWAPI_Window* backendWindow = NULL;

        // void* nativeDeviceContext = NULL;
        // void* nativeContext = NULL;

        int width = 0;
        int height = 0;

        std::string title;

        GraphicsRenderer renderer;
        
        bool legacyOpenGL = false;
    };

    const char* GetTWEVersion()
    {
        return "0.0.1-x64";
    }

    bool GetTWEVersion(int &major, int &minor, int &patch)
    {
        major = TWE_VERSION_MAJOR;
        minor = TWE_VERSION_MINOR;
        patch = TWE_VERSION_PATCH;

        return true;
    }


    // ============================================================
    // Renderer Names
    // ============================================================

    const char* RendererName(
        Renderer renderer
    )
    {
        switch (renderer)
        {
            case Renderer::GL:
                return "OpenGL";

            case Renderer::DX:
                return "DirectX";

            case Renderer::VK:
                return "Vulkan";

            case Renderer::Software:
                return "Software";

            case Renderer::R_None:
                return "None";
        }

        return "Unknown";
    }


    const char* GLRendererName(
        GLRenderer renderer
    )
    {
        switch (renderer)
        {
            case GLRenderer::gl46: return "OpenGL 4.6";
            case GLRenderer::gl45: return "OpenGL 4.5";
            case GLRenderer::gl44: return "OpenGL 4.4";
            case GLRenderer::gl43: return "OpenGL 4.3";
            case GLRenderer::gl42: return "OpenGL 4.2";
            case GLRenderer::gl41: return "OpenGL 4.1";
            case GLRenderer::gl40: return "OpenGL 4.0";

            case GLRenderer::gl33: return "OpenGL 3.3";
            case GLRenderer::gl32: return "OpenGL 3.2";
            case GLRenderer::gl31: return "OpenGL 3.1";
            case GLRenderer::gl30: return "OpenGL 3.0";

            case GLRenderer::gl21: return "OpenGL 2.1";
            case GLRenderer::gl20: return "OpenGL 2.0";

            case GLRenderer::gl15: return "OpenGL 1.5";
            case GLRenderer::gl14: return "OpenGL 1.4";
            case GLRenderer::gl13: return "OpenGL 1.3";
            case GLRenderer::gl12: return "OpenGL 1.2";
            case GLRenderer::gl11: return "OpenGL 1.1";
            case GLRenderer::gl10: return "OpenGL 1.0";

            case GLRenderer::GL_None:
                return "None";
        }

        return "Unknown";
    }


    const char* DXRendererName(
        DXRenderer renderer
    )
    {
        switch (renderer)
        {
            case DXRenderer::dx120: return "DirectX 12";
            case DXRenderer::dx110: return "DirectX 11";
            case DXRenderer::dx100: return "DirectX 10";

            case DXRenderer::dx90c: return "DirectX 9.0c";
            case DXRenderer::dx90b: return "DirectX 9.0b";
            case DXRenderer::dx90a: return "DirectX 9.0a";
            case DXRenderer::dx90:  return "DirectX 9";

            case DXRenderer::dx81b: return "DirectX 8.1b";
            case DXRenderer::dx81:  return "DirectX 8.1";
            case DXRenderer::dx80:  return "DirectX 8.0";

            case DXRenderer::dx70a: return "DirectX 7.0a";
            case DXRenderer::dx70:  return "DirectX 7.0";

            case DXRenderer::dx61: return "DirectX 6.1";
            case DXRenderer::dx60: return "DirectX 6.0";

            case DXRenderer::dx52a: return "DirectX 5.2a";
            case DXRenderer::dx52:  return "DirectX 5.2";
            case DXRenderer::dx51:  return "DirectX 5.1";
            case DXRenderer::dx50:  return "DirectX 5.0";

            case DXRenderer::dx30a: return "DirectX 3.0a";
            case DXRenderer::dx30:  return "DirectX 3.0";

            case DXRenderer::dx20: return "DirectX 2.0";
            case DXRenderer::dx10: return "DirectX 1.0";

            case DXRenderer::DX_None:
                return "None";
        }

        return "Unknown";
    }


    const char* VKRendererName(
        VKRenderer renderer
    )
    {
        switch (renderer)
        {
            case VKRenderer::vk14: return "Vulkan 1.4";
            case VKRenderer::vk13: return "Vulkan 1.3";
            case VKRenderer::vk12: return "Vulkan 1.2";
            case VKRenderer::vk11: return "Vulkan 1.1";
            case VKRenderer::vk10: return "Vulkan 1.0";
            case VKRenderer::VK_None: return "None";
        }

        return "Unknown";
    }

    // ============================================================
    // Initialization
    // ============================================================

    bool InitializeGraphics()
    {
        if (graphicsInitialized)
            return true;

        graphicsInitialized =
            InitializeTWBackend();

        if (!graphicsInitialized)
        {
            std::cout
                << "Failed to initialize graphics backend.\n";

            return false;
        }

        return true;
    }


    // ============================================================
    // OpenGL Version
    // ============================================================

    GLRenderer bestGLVersion()
    {
        if (!InitializeGraphics())
            return GLRenderer::GL_None;

        return GetGLRenderer();
    }


    // ============================================================
    // Renderer Detection
    // ============================================================

    GraphicsRenderer DetectBestRenderer()
    {
        GraphicsRenderer renderer{};

        // --------------------------------------------------------
        // Vulkan
        // --------------------------------------------------------

        // TODO:
        // Vulkan detection will go here.


        // --------------------------------------------------------
        // DirectX
        // --------------------------------------------------------

        // TODO:
        // DirectX detection will go here.


        // --------------------------------------------------------
        // OpenGL
        // --------------------------------------------------------

        GLRenderer gl =
            bestGLVersion();

        if (gl != GLRenderer::GL_None)
        {
            renderer.API =
                Renderer::GL;

            renderer.GL =
                gl;

            renderer.DX =
                DXRenderer::DX_None;

            renderer.VK =
                VKRenderer::VK_None;

            return renderer;
        }


        // --------------------------------------------------------
        // Software
        // --------------------------------------------------------

        renderer.API =
            Renderer::Software;

        renderer.GL =
            GLRenderer::GL_None;

        renderer.DX =
            DXRenderer::DX_None;

        renderer.VK =
            VKRenderer::VK_None;

        return renderer;
    }

    // ============================================================
    // Create Window
    // ============================================================

    GraphicsWindow* CreateGraphicsWindow(
        int width,
        int height,
        const char* title
    )
    {
        GraphicsRenderer renderer =
            DetectBestRenderer();

        return CreateGraphicsWindow(
            width,
            height,
            title,
            renderer
        );
    }


    GraphicsWindow* CreateGraphicsWindow(
        int width,
        int height,
        const char* title,
        GraphicsRenderer renderer
    )
    {
        if (!InitializeGraphics())
            return NULL;

        if (!title)
            title = "TimWorks Engine";


        GraphicsWindow* window =
            new GraphicsWindow();


        window->width =
            width;

        window->height =
            height;

        window->title =
            title;

        window->renderer =
            renderer;

        window->legacyOpenGL =
            false;


        // --------------------------------------------------------
        // OpenGL
        // --------------------------------------------------------

        if (renderer.API == Renderer::GL)
        {
            if (renderer.GL == GLRenderer::GL_None)
            {
                delete window;
                return NULL;
            }


            // ----------------------------------------------------
            // Version conversion
            // ----------------------------------------------------

            int major = 0;
            int minor = 0;
            OpenGLProfile profile = OpenGLProfile::Default;

            switch (renderer.GL)
            {
                case GLRenderer::gl46: major = 4; minor = 6; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl45: major = 4; minor = 5; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl44: major = 4; minor = 4; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl43: major = 4; minor = 3; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl42: major = 4; minor = 2; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl41: major = 4; minor = 1; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl40: major = 4; minor = 0; profile = OpenGLProfile::Compatability; break;

                case GLRenderer::gl33: major = 3; minor = 3; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl32: major = 3; minor = 2; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl31: major = 3; minor = 1; profile = OpenGLProfile::Compatability; break;
                case GLRenderer::gl30: major = 3; minor = 0; profile = OpenGLProfile::Compatability; break;

                case GLRenderer::gl21: major = 2; minor = 1; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl20: major = 2; minor = 0; profile = OpenGLProfile::Default; break;

                case GLRenderer::gl15: major = 1; minor = 5; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl14: major = 1; minor = 4; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl13: major = 1; minor = 3; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl12: major = 1; minor = 2; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl11: major = 1; minor = 1; profile = OpenGLProfile::Default; break;
                case GLRenderer::gl10: major = 1; minor = 0; profile = OpenGLProfile::Default; break;

                case GLRenderer::GL_None:
                    break;
            }


            if (major == 0)
            {
                delete window;
                return NULL;
            }


            // ----------------------------------------------------
            // Backend creates the actual window/context.
            // ----------------------------------------------------

            SetTWGLVersion(major, minor, profile, 0);

            window->backendWindow =
                (TWAPI_Window*)CreateTWWindow(
                    width,
                    height,
                    title
                );

            std::cout << "[TWE DEBUG] Backend window: "
                << window->backendWindow << std::endl;


            if (!window->backendWindow)
            {
                delete window;
                return NULL;
            }


            window->legacyOpenGL =
                major == 1;


            std::cout
                << "Created "
                << GLRendererName(renderer.GL)
                << " window.\n";

            std::cout << "[TWE DEBUG] Before GLInit" << std::endl;

            if (!GLInit())
            {
                std::cerr << "[TWE ERROR] OpenGL initialization failed!"
                        << std::endl;

                DestroyTWWindow(window->backendWindow);

                delete window;
                return NULL;
            }

            std::cout << "[TWE DEBUG] After GLInit" << std::endl;


            // const char* actualVersion =
            //     GetGLVersionString();


            // if (actualVersion)
            // {
            //     std::cout
            //         << "Actual OpenGL: "
            //         << actualVersion
            //         << '\n';
            // }
        }


        // --------------------------------------------------------
        // DirectX
        // --------------------------------------------------------

        else if (renderer.API == Renderer::DX)
        {
            std::cout
                << "DirectX renderer is not implemented yet.\n";

            delete window;
            return NULL;
        }


        // --------------------------------------------------------
        // Vulkan
        // --------------------------------------------------------

        else if (renderer.API == Renderer::VK)
        {
            std::cout
                << "Vulkan renderer is not implemented yet.\n";

            delete window;
            return NULL;
        }


        // --------------------------------------------------------
        // Software
        // --------------------------------------------------------

        else if (renderer.API == Renderer::Software)
        {
            std::cout
                << "Software renderer is not implemented yet.\n";

            delete window;
            return NULL;
        }


        else
        {
            delete window;
            return NULL;
        }


        std::cout << "[TWE DEBUG] Before push_back" << std::endl;

        graphicsWindows.push_back(window);

        std::cout << "[TWE DEBUG] After push_back" << std::endl;

        currentWindow = window;

        std::cout << "[TWE DEBUG] Before return" << std::endl;

        return window;
    }

    bool Clear()
    {
        return GLClear();
    }

    void* GraphicsGetTWAPIWindowHandle(GraphicsWindow* window)
    {
        return (void*)window->backendWindow;
    }

    // ============================================================
    // Destroy Window
    // ============================================================

    void DestroyGraphicsWindow(
        GraphicsWindow* window
    )
    {
        if (!window)
            return;


        if (currentWindow == window)
        {
            MakeTWContextCurrent(
                NULL
            );

            currentWindow =
                NULL;
        }


        if (window->backendWindow)
        {
            DestroyTWWindow(
                window->backendWindow
            );

            window->backendWindow =
                NULL;
        }


        for (auto it =
            graphicsWindows.begin();
            it != graphicsWindows.end();
            ++it)
        {
            if (*it == window)
            {
                graphicsWindows.erase(it);
                break;
            }
        }


        if (currentWindow == NULL &&
            !graphicsWindows.empty())
        {
            currentWindow =
                graphicsWindows.front();
        }


        delete window;
    }


    // ============================================================
    // Renderer Switching
    // ============================================================

    bool SwitchRenderer(
        GraphicsWindow* window,
        GraphicsRenderer renderer
    )
    {
        if (!window)
            return false;

        /*
            Renderer switching needs a new backend context.

            We intentionally do not destroy the supplied pointer
            here because GraphicsWindow is owned by the caller.

            This will be implemented once the renderer backend
            interface exists.
        */

        (void)renderer;

        return false;
    }


    // ============================================================
    // Make Current
    // ============================================================

    void GraphicsMakeCurrent(
        GraphicsWindow* window
    )
    {
        if (!window)
            return;

        currentWindow =
            window;

        MakeTWContextCurrent(
            window->backendWindow
        );
    }


    // ============================================================
    // Window Information
    // ============================================================

    int GraphicsGetWidth(
        GraphicsWindow* window
    )
    {
        if (!window)
            return 0;

        return window->width;
    }


    int GraphicsGetHeight(
        GraphicsWindow* window
    )
    {
        if (!window)
            return 0;

        return window->height;
    }


    // ============================================================
    // Renderer Information
    // ============================================================

    GraphicsRenderer GetGraphicsRenderer()
    {
        GraphicsRenderer renderer = {};

        if (!currentWindow)
            return renderer;

        return currentWindow->renderer;
    }


    Renderer GetRenderer()
    {
        if (!currentWindow)
            return Renderer::R_None;

        return currentWindow->renderer.API;
    }

    GLRenderer GetGLRenderer()
    {
        if (!currentWindow)
            return GLRenderer::GL_None;

        if (currentWindow->renderer.API != Renderer::GL)
            return GLRenderer::GL_None;

        return currentWindow->renderer.GL;
    }

    DXRenderer GetDXRenderer()
    {
        if (!currentWindow)
            return DXRenderer::DX_None;

        return currentWindow->renderer.DX;
    }


    VKRenderer GetVKRenderer()
    {
        if (!currentWindow)
            return VKRenderer::VK_None;

        return currentWindow->renderer.VK;
    }


    // ============================================================
    // Legacy OpenGL
    // ============================================================

    bool IsUsingLegacyOpenGL()
    {
        if (!currentWindow)
            return false;

        return currentWindow->legacyOpenGL;
    }


    // ============================================================
    // Swap Buffers
    // ============================================================

    void GraphicsSwapBuffers(
        GraphicsWindow* window
    )
    {
        if (!window)
            return;

        if (window->renderer.API ==
            Renderer::GL)
        {
            SwapTWBuffers(
                window->backendWindow, false
            );
        }
    }


    // ============================================================
    // Window Close
    // ============================================================

    bool GraphicsWindowShouldClose(
        GraphicsWindow* window
    )
    {
        if (!window)
            return true;

        return TWWindowShouldClose(
            window->backendWindow
        );
    }


    // ============================================================
    // Events
    // ============================================================

    void GraphicsPollEvents()
    {
        if (!graphicsInitialized)
            return;

        PollTWEvents();
    }


    // ============================================================
    // Shutdown
    // ============================================================

    void DeInitGraphics()
    {
        while (!graphicsWindows.empty())
        {
            DestroyGraphicsWindow(
                graphicsWindows.back()
            );
        }


        currentWindow =
            NULL;


        if (graphicsInitialized)
        {
            ShutdownTWBackend();

            graphicsInitialized =
                false;
        }
    }

}
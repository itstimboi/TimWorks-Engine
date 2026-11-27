#pragma once

#include "../Export.h"

namespace TWE
{

    // ============================================================
    // Graphics Window
    // ============================================================

    struct GraphicsWindow;

    TWE_API const char* GetTWEVersion();

    TWE_API bool GetTWEVersion(int &major, int &minor, int &patch);

    // ============================================================
    // Renderer Types
    // ============================================================

    enum Renderer
    {
        GL,
        DX,
        VK,
        Software,
        R_None
    };

    enum GLRenderer
    {
        gl46,
        gl45,
        gl44,
        gl43,
        gl42,
        gl41,
        gl40,

        gl33,
        gl32,
        gl31,
        gl30,

        gl21,
        gl20,

        gl15,
        gl14,
        gl13,
        gl12,
        gl11,
        gl10,

        GL_None
    };


    enum DXRenderer
    {
        dx120,

        dx110,
        dx100,

        dx90c,
        dx90b,
        dx90a,
        dx90,

        dx81b,
        dx81,
        dx80,

        dx70a,
        dx70,

        dx61,
        dx60,

        dx52a,
        dx52,
        dx51,
        dx50,

        dx30a,
        dx30,

        dx20,

        dx10,

        DX_None
    };


    enum VKRenderer
    {
        vk14,
        vk13,
        vk12,
        vk11,
        vk10,

        VK_None
    };


    struct GraphicsRenderer
    {
        Renderer API;
        GLRenderer GL;
        DXRenderer DX;
        VKRenderer VK;

        GraphicsRenderer()
            : API(R_None),
            GL(GL_None),
            DX(DX_None),
            VK(VK_None)
        {
        }
    };


    // ============================================================
    // Detection
    // ============================================================

    TWE_API GLRenderer bestGLVersion();

    TWE_API GraphicsRenderer DetectBestRenderer();

    // ============================================================
    // Window Creation
    // ============================================================

    TWE_API GraphicsWindow* CreateGraphicsWindow(
        int width,
        int height,
        const char* title
    );

    TWE_API GraphicsWindow* CreateGraphicsWindow(
        int width,
        int height,
        const char* title,
        GraphicsRenderer renderer
    );

    TWE_API bool Clear();

    TWE_API void* GraphicsGetTWAPIWindowHandle(GraphicsWindow* window);


    // ============================================================
    // Window Destruction
    // ============================================================

    TWE_API void DestroyGraphicsWindow(
        GraphicsWindow* window
    );


    // ============================================================
    // Renderer Switching
    // ============================================================

    TWE_API bool SwitchRenderer(
        GraphicsWindow* window,
        GraphicsRenderer renderer
    );


    // ============================================================
    // Current Window
    // ============================================================

    TWE_API void GraphicsMakeCurrent(
        GraphicsWindow* window
    );


    // ============================================================
    // Window Information
    // ============================================================

    TWE_API int GraphicsGetWidth(
        GraphicsWindow* window
    );

    TWE_API int GraphicsGetHeight(
        GraphicsWindow* window
    );


    // ============================================================
    // Renderer Information
    // ============================================================

    TWE_API GraphicsRenderer GetGraphicsRenderer();

    TWE_API Renderer GetRenderer();

    TWE_API GLRenderer GetGLRenderer();

    TWE_API DXRenderer GetDXRenderer();

    TWE_API VKRenderer GetVKRenderer();


    // ============================================================
    // Renderer Names
    // ============================================================

    TWE_API const char* RendererName(
        Renderer renderer
    );

    TWE_API const char* GLRendererName(
        GLRenderer renderer
    );

    TWE_API const char* DXRendererName(
        DXRenderer renderer
    );

    TWE_API const char* VKRendererName(
        VKRenderer renderer
    );

    TWE_API bool InitializeGraphics();


    // ============================================================
    // Window Operations
    // ============================================================

    TWE_API void GraphicsSwapBuffers(
        GraphicsWindow* window
    );

    TWE_API bool GraphicsWindowShouldClose(
        GraphicsWindow* window
    );

    TWE_API void GraphicsPollEvents();


    // ============================================================
    // Legacy OpenGL
    // ============================================================

    TWE_API bool IsUsingLegacyOpenGL(
        GraphicsWindow* window
    );


    // ============================================================
    // Shutdown
    // ============================================================

    TWE_API void DeInitGraphics();

}
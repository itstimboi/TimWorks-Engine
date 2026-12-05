#ifndef TWE_BACKEND_HPP
#define TWE_BACKEND_HPP

struct RenderingBackend
{
    enum GraphicsAPI
    {
        API_OpenGL,
        API_Direct3D,
        API_Vulkan,
        API_Software,
        API_None
    };

    GraphicsAPI Backend;

    int majorVersion;
    int minorVersion;

    int samples;
};

#include "../Win/Window.hpp"

bool CreateBackendContext(TWAPI_Window* window, RenderingBackend* rendBackend);

#endif
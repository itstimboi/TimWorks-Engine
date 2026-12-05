
#include "Backend.hpp"
#include "../Debug/Debug.hpp"

#include <glad/gl10.h>

bool CreateBackendContext(
    TWAPI_Window* window,
    RenderingBackend* rendBackend
)
{
    TWAPI_OpenGLContextConfig config;
    bool DefaultProfile;

    if (window == NULL || rendBackend == NULL)
    {
        Debug_Print("Invalid backend context arguments.");
        return false;
    }

    if (rendBackend->Backend != RenderingBackend::API_OpenGL)
    {
        Debug_Print("Unsupported rendering backend.");
        return false;
    }

    config.majorVersion = rendBackend->majorVersion;
    config.minorVersion = rendBackend->minorVersion;

    /*
        OpenGL 3.2+ supports core and
        compatibility profiles.
    */

    DefaultProfile = (
        rendBackend->majorVersion < 3 ||
        (
            rendBackend->majorVersion == 3 &&
            rendBackend->minorVersion < 2
        )
    );

    if (DefaultProfile)
    {
        config.profile = TWAPI_OPENGL_PROFILE_DEFAULT;
    }
    else
    {
        config.profile = TWAPI_OPENGL_PROFILE_COMPATIBILITY;
    }

    config.samples = rendBackend->samples;
    config.debug = 0;

    if (!TWAPI_CreateOpenGLContextEx(window, &config))
    {
        Debug_Print("Could not create OpenGL context.");
        return false;
    }

    /*
        Initialize the appropriate GLAD loader.
    */

    if (
        rendBackend->majorVersion == 1 &&
        rendBackend->minorVersion == 0
    )
    {
        if (!gladLoadGL10(
            (GL10ADloadfunc)TWAPI_GetOpenGLProcAddress
        ))
        {
            Debug_Print("Couldn't initialize GLAD GL10.");
            return false;
        }
    }

    Debug_Print("Successfully created OpenGL context.");

    return true;
}

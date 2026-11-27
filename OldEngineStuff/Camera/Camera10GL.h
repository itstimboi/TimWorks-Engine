
#ifndef TWE_CAMERA10GL_H
#define TWE_CAMERA10GL_H

#include "Camera.h"

namespace TWE
{
    class Camera10GL final
    {
    public:
        static void ApplyProjection(
            const Camera& camera,
            float fov = 70.0f,
            float nearPlane = 0.1f,
            float farPlane = 1000.0f
        );

        static void ApplyView(
            const Camera& camera
        );

        static void Apply(
            const Camera& camera,
            float fov = 70.0f,
            float nearPlane = 0.1f,
            float farPlane = 1000.0f
        );
    };
}

#endif

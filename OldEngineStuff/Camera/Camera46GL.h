
#ifndef TWE_CAMERA_GL46_H
#define TWE_CAMERA_GL46_H

#include "Camera.h"
#include "Rendering/shaderClass.h"

namespace TWE
{
    class CameraGL46 final
    {
    public:
        static void ApplyMatrix(
            const Camera& camera,
            Shader& shader
        );

        static bool UpdateAndApply(
            Camera& camera,
            Shader& shader,
            float fovDegrees = 70.0f,
            float nearPlane = 0.1f,
            float farPlane = 1000.0f
        );
    };
}

#endif


#include "Camera46GL.h"

namespace TWE
{
    void CameraGL46::ApplyMatrix(
        const Camera& camera,
        Shader& shader
    )
    {
        shader.SetMat4(
            "camMatrix",
            camera.camMatrix
        );
    }

    bool CameraGL46::UpdateAndApply(
        Camera& camera,
        Shader& shader,
        float fovDegrees,
        float nearPlane,
        float farPlane
    )
    {
        if (camera.width <= 0 || camera.height <= 0)
            return false;

        if (fovDegrees <= 0.0f || fovDegrees >= 180.0f)
            return false;

        if (nearPlane <= 0.0f || farPlane <= nearPlane)
            return false;

        camera.UpdateMatrix(
            fovDegrees,
            nearPlane,
            farPlane
        );

        ApplyMatrix(camera, shader);

        return true;
    }
}

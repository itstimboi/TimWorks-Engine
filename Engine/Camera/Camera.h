#ifndef TWE_CAMERA_H
#define TWE_CAMERA_H

#include <glm/glm.hpp>

#include "../Graphics/Graphics.h"
#include "../Export.h"

namespace TWE
{
    class Shader;

    class TWE_API Camera
    {
    public:

        enum Backend
        {
            BE_OpenGL10,
            BE_OpenGL46,
            BE_None
        };

        // --------------------------------------------------------
        // Constructor
        // --------------------------------------------------------

        Camera(
            int width,
            int height,
            glm::vec3 position,
            GraphicsWindow* window,
            Backend backend = Backend::BE_OpenGL46
        );

        // --------------------------------------------------------
        // Update
        // --------------------------------------------------------

        void Update(float deltaTime);

        // --------------------------------------------------------
        // Graphics
        // --------------------------------------------------------

        bool Apply();

        bool Apply(Shader& shader);

        void SetBackend(Backend backend);
        Backend GetBackend() const;

        // --------------------------------------------------------
        // Transform
        // --------------------------------------------------------

        void SetPosition(const glm::vec3& position);

        void SetRotation(float yaw, float pitch);

        void SetViewportSize(int width, int height);

        void SetProjection(
            float fov,
            float nearPlane,
            float farPlane
        );

        glm::vec3 GetForward() const;
        glm::vec3 GetRight() const;

        // --------------------------------------------------------
        // Camera properties
        // --------------------------------------------------------

        glm::vec3 Position;

        glm::vec3 Orientation =
            glm::vec3(0.0f, 0.0f, -1.0f);

        glm::vec3 Up =
            glm::vec3(0.0f, 1.0f, 0.0f);

        glm::mat4 camMatrix =
            glm::mat4(1.0f);

        int width;
        int height;

        float movementSpeed = 5.0f;
        float mouseSensitivity = 0.1f;

        float yaw = -90.0f;
        float pitch = 0.0f;

        float FOV = 70.0f;
        float nearPlane = 0.1f;
        float farPlane = 1000.0f;

        bool mouseLookEnabled = true;
        bool verticalMovementEnabled = true;

    private:

        // --------------------------------------------------------
        // Internal camera calculations
        // --------------------------------------------------------

        void UpdateOrientation();

        void UpdateMatrix();

        // --------------------------------------------------------
        // Mouse input
        // --------------------------------------------------------

        void UpdateMouse();

        double lastMouseX = 0.0;
        double lastMouseY = 0.0;

        bool firstMouse = true;

        // --------------------------------------------------------
        // Graphics
        // --------------------------------------------------------

        GraphicsWindow* Window = NULL;

        Backend backend = Backend::BE_None;
    };
}

#endif
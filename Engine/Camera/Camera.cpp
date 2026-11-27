#include "Camera.h"

#include <TWAPI/TWAPI.h>
#include "../Graphics/twstuff.h"

#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

/* // OpenGL 1.0 */
#include <glad/gl10.h>

/* // #ifndef GL_PROJECTION
// #define GL_PROJECTION 0x1701
// #endif

// #ifndef GL_MODELVIEW
// #define GL_MODELVIEW 0x1700
// #endif

// OpenGL 4.6 */
#include "Rendering/shaderClass.h"

namespace TWE
{
    namespace
    {
        #define PI (float)3.14159265358979323846f
        #define DEG_TO_RAD (float)(PI / 180.0f)

        TWAPI_Window* GetWindowHandle(GraphicsWindow* window)
        {
            if (window == NULL)
                return NULL;

            return GetTWAPIWindow(
                GraphicsGetTWAPIWindowHandle(window)
            );
        }
    }

    /* // ============================================================
    // Constructor
    // ============================================================ */

    Camera::Camera(
        int width,
        int height,
        glm::vec3 position,
        GraphicsWindow* window,
        Backend backend
    )
    : 
      Position(position),
      Orientation(0.0f, 0.0f, -1.0f),
      Up(0.0f, 1.0f, 0.0f),
      camMatrix(1.0f),
      width(width),
      height(height),
      movementSpeed(5.0f),
      mouseSensitivity(0.1f),
      yaw(-90.0f),
      pitch(0.0f),
      FOV(70.0f),
      nearPlane(0.1f),
      farPlane(1000.0f),
      mouseLookEnabled(true),
      verticalMovementEnabled(true),
      lastMouseX(0.0),
      lastMouseY(0.0),
      firstMouse(true),
      Window(window),
      backend(backend)

    {
        UpdateOrientation();

        TWAPI_Window* handle = GetWindowHandle(Window);

        if (handle != NULL)
        {
            lastMouseX = TWAPI_GetMouseX(handle);
            lastMouseY = TWAPI_GetMouseY(handle);
        }
    }

    /* // ============================================================
    // Update
    // ============================================================ */

    void Camera::Update(float deltaTime)
    {
        if (deltaTime < 0.0f)
            deltaTime = 0.0f;

        // Prevent enormous movement after pauses.
        deltaTime = std::min(deltaTime, 0.1f);

        if (mouseLookEnabled)
        {
            UpdateMouse();
        }
        else
        {
            firstMouse = true;
        }
    }

    /* // ============================================================
    // Mouse
    // ============================================================ */

    void Camera::UpdateMouse()
    {
        TWAPI_Window* handle = GetWindowHandle(Window);

        if (handle == NULL)
            return;

        const double mouseX = TWAPI_GetMouseX(handle);
        const double mouseY = TWAPI_GetMouseY(handle);

        if (firstMouse)
        {
            lastMouseX = mouseX;
            lastMouseY = mouseY;

            firstMouse = false;

            return;
        }

        const float offsetX =
            static_cast<float>(mouseX - lastMouseX);

        const float offsetY =
            static_cast<float>(lastMouseY - mouseY);

        lastMouseX = mouseX;
        lastMouseY = mouseY;

        yaw += offsetX * mouseSensitivity;
        pitch += offsetY * mouseSensitivity;

        if (pitch > 89.0f)
            pitch = 89.0f;

        if (pitch < -89.0f)
            pitch = -89.0f;

        UpdateOrientation();
    }

    // ============================================================
    // Orientation
    // ============================================================

    void Camera::UpdateOrientation()
    {
        const float yawRadians = yaw * DEG_TO_RAD;
        const float pitchRadians = pitch * DEG_TO_RAD;

        Orientation = glm::normalize(
            glm::vec3(
                std::cos(yawRadians) * std::cos(pitchRadians),
                std::sin(pitchRadians),
                std::sin(yawRadians) * std::cos(pitchRadians)
            )
        );
    }

    glm::vec3 Camera::GetForward() const
    {
        return Orientation;
    }

    glm::vec3 Camera::GetRight() const
    {
        return glm::normalize(
            glm::cross(Orientation, Up)
        );
    }

    // ============================================================
    // Transform
    // ============================================================

    void Camera::SetPosition(const glm::vec3& position)
    {
        Position = position;
    }

    void Camera::SetRotation(float newYaw, float newPitch)
    {
        yaw = newYaw;
        pitch = newPitch;

        if (pitch > 89.0f)
            pitch = 89.0f;

        if (pitch < -89.0f)
            pitch = -89.0f;

        UpdateOrientation();
        firstMouse = true;
    }

    void Camera::SetViewportSize(int newWidth, int newHeight)
    {
        width = newWidth;
        height = newHeight;
    }

    void Camera::SetProjection(
        float fov,
        float newNearPlane,
        float newFarPlane
    )
    {
        if (fov <= 0.0f || fov >= 180.0f)
            return;

        if (newNearPlane <= 0.0f ||
            newFarPlane <= newNearPlane)
            return;

        FOV = fov;
        nearPlane = newNearPlane;
        farPlane = newFarPlane;
    }

    // ============================================================
    // Matrix
    // ============================================================

    void Camera::UpdateMatrix()
    {
        if (width <= 0 || height <= 0)
            return;

        const float aspect =
            static_cast<float>(width) /
            static_cast<float>(height);

        const glm::mat4 view = glm::lookAt(
            Position,
            Position + Orientation,
            Up
        );

        const glm::mat4 projection = glm::perspective(
            glm::radians(FOV),
            aspect,
            nearPlane,
            farPlane
        );

        camMatrix = projection * view;
    }

    // ============================================================
    // OpenGL 1.0
    // ============================================================

    bool Camera::Apply()
    {
        if (backend != Backend::BE_OpenGL10)
            return false;

        if (width <= 0 || height <= 0)
            return false;

        UpdateMatrix();

        // --------------------------------------------------------
        // Projection
        // --------------------------------------------------------

        glViewport(
            0,
            0,
            width,
            height
        );

        glMatrixMode(GL10_PROJECTION);

        glLoadMatrixf(
            glm::value_ptr(
                glm::perspective(
                    glm::radians(FOV),
                    static_cast<float>(width) /
                        static_cast<float>(height),
                    nearPlane,
                    farPlane
                )
            )
        );

        // --------------------------------------------------------
        // View
        // --------------------------------------------------------

        glMatrixMode(GL10_MODELVIEW);

        const glm::mat4 view = glm::lookAt(
            Position,
            Position + Orientation,
            Up
        );

        glLoadMatrixf(glm::value_ptr(view));

        return true;
    }

    // ============================================================
    // OpenGL 4.6
    // ============================================================

    bool Camera::Apply(Shader& shader)
    {
        if (backend != Backend::BE_OpenGL46)
            return false;

        if (width <= 0 || height <= 0)
            return false;

        UpdateMatrix();

        shader.SetMat4(
            "camMatrix",
            camMatrix
        );

        return true;
    }

    // ============================================================
    // Backend
    // ============================================================

    void Camera::SetBackend(Backend newBackend)
    {
        backend = newBackend;
    }

    Camera::Backend Camera::GetBackend() const
    {
        return backend;
    }
}
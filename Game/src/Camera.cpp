
#include "Camera.h"

#include <algorithm>
#include <cmath>

Camera::Camera(glm::vec3 position, TWE::GraphicsWindow* window)
    : camera(
          TWE::GraphicsGetWidth(window),
          TWE::GraphicsGetHeight(window),
          position,
          window,
          TWE::Camera::Backend::OpenGL10
      ),
      window(window)
{
    camera.mouseLookEnabled = mouseLookEnabled;
    camera.mouseSensitivity = mouseSensitivity;
}

void Camera::Update(float deltaTime)
{
    if (deltaTime < 0.0f)
    {
        deltaTime = 0.0f;
    }

    deltaTime = std::min(deltaTime, 0.1f);

    // Sync camera settings.
    camera.mouseLookEnabled = mouseLookEnabled;
    camera.mouseSensitivity = mouseSensitivity;

    // Update mouse rotation.
    camera.Update(deltaTime);

    // --------------------------------------------------------
    // Movement
    // --------------------------------------------------------

    glm::vec3 forward = camera.GetForward();

    // Horizontal movement direction.
    forward.y = 0.0f;

    if (glm::length(forward) > 0.001f)
    {
        forward = glm::normalize(forward);
    }

    // Calculate right relative to horizontal forward.
    glm::vec3 right = glm::normalize(
        glm::cross(forward, glm::vec3(0, 1, 0))
    );

    // Keep normal movement horizontal.
    forward.y = 0.0f;
    right.y = 0.0f;

    if (glm::length(forward) > 0.001f)
        forward = glm::normalize(forward);

    if (glm::length(right) > 0.001f)
        right = glm::normalize(right);

    glm::vec3 movement(0.0f);

    // // Forward / backward.
    // if (TWE::Input::IsKeyDown(TWE::Input::Key::W))
    // {
    //     movement += forward;
    // }

    // if (TWE::Input::IsKeyDown(TWE::Input::Key::S))
    // {
    //     movement -= forward;
    // }

    // // Left / right.
    // if (TWE::Input::IsKeyDown(TWE::Input::Key::A))
    // {
    //     movement -= right;
    // }

    // if (TWE::Input::IsKeyDown(TWE::Input::Key::D))
    // {
    //     movement += right;
    // }

    // // Vertical movement.
    // if (verticalMovementEnabled)
    // {
    //     if (TWE::Input::IsKeyDown(TWE::Input::Key::Space))
    //     {
    //         movement.y += 1.0f;
    //     }

    //     if (TWE::Input::IsKeyDown(TWE::Input::Key::Control))
    //     {
    //         movement.y -= 1.0f;
    //     }
    // }

    // Prevent diagonal movement from being faster.
    if (glm::length(movement) > 0.001f)
        movement = glm::normalize(movement);

    // --------------------------------------------------------
    // Sprint
    // --------------------------------------------------------

    float speed = movementSpeed;

    if (TWE::Input::IsKeyDown(TWE::Input::Key::Shift))
    {
        speed *= sprintMultiplier;
    }

    // --------------------------------------------------------
    // Apply movement
    // --------------------------------------------------------

    glm::vec3 newPosition =
        camera.Position + movement * speed * deltaTime;

    camera.SetPosition(newPosition);
}

TWE::Camera& Camera::GetTWECamera()
{
    return camera;
}


#pragma once

#include <TWE/TimWorksEngine.h>
#include <glm/glm.hpp>

class Camera
{
public:

    Camera(glm::vec3 position, TWE::GraphicsWindow* window);

    void Update(float deltaTime);

    TWE::Camera& GetTWECamera();

    void SetMouseLook(bool enabled)
    {
        mouseLookEnabled = enabled;
    }

    float movementSpeed = 5.0f;
    float sprintMultiplier = 2.0f;
    float mouseSensitivity = 0.1f;

    bool mouseLookEnabled = true;
    bool verticalMovementEnabled = true;

private:

    TWE::Camera camera;

    TWE::GraphicsWindow* window = nullptr;
};

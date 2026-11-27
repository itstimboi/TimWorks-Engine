#pragma once

#include <cstdint>
#include <string>

#include <glm/glm.hpp>

#include "../Export.h"

namespace TWE
{
    namespace Audio
    {
        using SoundHandle = uint32_t;

        // ---------------------------------------------------------
        // Initialization
        // ---------------------------------------------------------

        TWE_API bool Init();
        TWE_API void Shutdown();

        // ---------------------------------------------------------
        // Loading
        // ---------------------------------------------------------

        TWE_API SoundHandle Pre_CacheSound(const std::string& path);

        // ---------------------------------------------------------
        // 2D Playback
        // ---------------------------------------------------------

        TWE_API void PlaySound(SoundHandle sound, bool loop = false);
        TWE_API void StopSound(SoundHandle sound);

        // ---------------------------------------------------------
        // 2D Properties
        // ---------------------------------------------------------

        TWE_API void SetVolume(SoundHandle sound, float volume);
        TWE_API void SetPanning(SoundHandle sound, float panning);

        // ---------------------------------------------------------
        // 3D Playback
        // ---------------------------------------------------------

        TWE_API void PlaySound3D(
            SoundHandle sound,
            glm::vec3 position,
            bool loop = false
        );

        TWE_API void StopSound3D(SoundHandle sound);

        // ---------------------------------------------------------
        // 3D Properties
        // ---------------------------------------------------------

        TWE_API void SetVolume3D(SoundHandle sound, float volume);
        TWE_API void SetPanning3D(SoundHandle sound, float panning);

        TWE_API void SetPosition3D(
            SoundHandle sound,
            glm::vec3 position
        );

        // ---------------------------------------------------------
        // 3D Listener
        // ---------------------------------------------------------

        TWE_API void SetListener(
            glm::vec3 position,
            glm::vec3 forward,
            glm::vec3 up
        );

        // ---------------------------------------------------------
        // Audio Update
        // ---------------------------------------------------------

        TWE_API void Update(float deltaTime);
    }
}

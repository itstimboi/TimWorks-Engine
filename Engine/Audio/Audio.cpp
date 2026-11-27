#include "Audio.h"

#include <TWAPI/TW_audio.h>

#include <iostream>
#include <map>
#include <string>
#include <utility>

namespace
{
    // =============================================================
    // Cached sound
    // =============================================================

    struct CachedSound
    {
        std::string path;

        TWAPI_Audio* audio;

        float volume;
        float panning;

        bool is3D;

        CachedSound()
        {
            audio = NULL;
            volume = 1.0f;
            panning = 0.0f;
            is3D = false;
        }
    };


    // =============================================================
    // Global audio state
    // =============================================================

    bool g_Initialized = false;

    TWE::Audio::SoundHandle g_NextSoundHandle = 1;

    typedef std::map<
        TWE::Audio::SoundHandle,
        CachedSound
    > SoundMap;

    SoundMap g_Sounds;


    // =============================================================
    // Helpers
    // =============================================================

    float ClampVolume(float volume)
    {
        if (volume < 0.0f)
            return 0.0f;

        if (volume > 1.0f)
            return 1.0f;

        return volume;
    }


    float ClampPanning(float panning)
    {
        if (panning < -1.0f)
            return -1.0f;

        if (panning > 1.0f)
            return 1.0f;

        return panning;
    }


    CachedSound* GetSound(
        TWE::Audio::SoundHandle handle
    )
    {
        SoundMap::iterator it = g_Sounds.find(handle);

        if (it == g_Sounds.end())
            return NULL;

        return &it->second;
    }


    TWAPI_Vector3 ToTWAPI(const glm::vec3& position)
    {
        TWAPI_Vector3 result;

        result.x = position.x;
        result.y = position.y;
        result.z = position.z;

        return result;
    }


    void ApplyProperties(CachedSound& sound)
    {
        if (sound.audio == NULL)
            return;

        TWAPI_SetAudioVolume(
            sound.audio,
            sound.volume
        );

        TWAPI_SetAudioPan(
            sound.audio,
            sound.panning
        );
    }
}


// ================================================================
// TWE Audio
// ================================================================

namespace TWE
{
    namespace Audio
    {
        // =========================================================
        // Init
        // =========================================================

        bool Init()
        {
            if (g_Initialized)
                return true;

            if (!TWAPI_AudioInit())
            {
                std::cerr
                    << "Audio: Failed to initialize TWAPI audio.\n";

                return false;
            }

            g_Initialized = true;

            std::cout
                << "Audio initialized using TWAPI.\n";

            return true;
        }


        // =========================================================
        // Shutdown
        // =========================================================

        void Shutdown()
        {
            if (!g_Initialized)
                return;

            SoundMap::iterator it;

            for (it = g_Sounds.begin(); it != g_Sounds.end(); ++it)
            {
                CachedSound& sound = it->second;

                if (sound.audio != NULL)
                {
                    TWAPI_StopAudio(sound.audio);
                    TWAPI_FreeAudio(sound.audio);

                    sound.audio = NULL;
                }
            }

            g_Sounds.clear();

            TWAPI_AudioShutdown();

            g_Initialized = false;
            g_NextSoundHandle = 1;

            std::cout
                << "Audio shut down.\n";
        }


        // =========================================================
        // Pre_CacheSound
        // =========================================================

        SoundHandle Pre_CacheSound(const std::string& path)
        {
            if (!g_Initialized)
            {
                std::cerr
                    << "Audio: Audio system is not initialized.\n";

                return 0;
            }

            if (path.empty())
            {
                std::cerr
                    << "Audio: Invalid audio path.\n";

                return 0;
            }


            // Check existing cache.

            SoundMap::iterator it;

            for (it = g_Sounds.begin(); it != g_Sounds.end(); ++it)
            {
                if (it->second.path == path)
                    return it->first;
            }


            std::cout
                << "Audio: Loading:\n"
                << "  " << path << "\n";


            // Load audio using TWAPI.

            TWAPI_Audio* audio = TWAPI_LoadAudio(
                path.c_str()
            );

            if (audio == NULL)
            {
                std::cerr
                    << "Audio: TWAPI failed to load:\n"
                    << "  " << path << "\n";

                return 0;
            }


            // Generate a handle.

            SoundHandle handle = g_NextSoundHandle++;

            if (handle == 0)
                handle = g_NextSoundHandle++;


            // Store sound.

            CachedSound cachedSound;

            cachedSound.path = path;
            cachedSound.audio = audio;
            cachedSound.volume = 1.0f;
            cachedSound.panning = 0.0f;
            cachedSound.is3D = false;

            g_Sounds.insert(
                std::make_pair(handle, cachedSound)
            );


            std::cout
                << "Audio: Precached \""
                << path
                << "\" as sound "
                << handle
                << "\n";

            return handle;
        }


        // =========================================================
        // PlaySound
        // =========================================================

        void PlaySound(
            SoundHandle sound,
            bool loop
        )
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL)
            {
                std::cerr
                    << "Audio: Invalid sound handle: "
                    << sound
                    << "\n";

                return;
            }

            TWAPI_Audio* audio = cachedSound->audio;

            if (audio == NULL)
                return;


            // Disable 3D spatialization.

            TWAPI_DisableAudio3D(audio);

            cachedSound->is3D = false;


            // Apply looping.

            TWAPI_SetAudioLooping(
                audio,
                loop ? 1 : 0
            );


            // Apply volume and panning.

            ApplyProperties(*cachedSound);


            // Restart from beginning.

            TWAPI_RewindAudio(audio);


            // Play.

            if (!TWAPI_PlayAudio(audio))
            {
                std::cerr
                    << "Audio: Failed to play sound "
                    << sound
                    << "\n";
            }
        }


        // =========================================================
        // StopSound
        // =========================================================

        void StopSound(SoundHandle sound)
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL || cachedSound->audio == NULL)
                return;

            TWAPI_StopAudio(cachedSound->audio);

            TWAPI_RewindAudio(cachedSound->audio);
        }


        // =========================================================
        // SetVolume
        // =========================================================

        void SetVolume(
            SoundHandle sound,
            float volume
        )
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL || cachedSound->audio == NULL)
                return;

            cachedSound->volume = ClampVolume(volume);

            TWAPI_SetAudioVolume(
                cachedSound->audio,
                cachedSound->volume
            );
        }


        // =========================================================
        // SetPanning
        // =========================================================

        void SetPanning(
            SoundHandle sound,
            float panning
        )
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL || cachedSound->audio == NULL)
                return;

            cachedSound->panning = ClampPanning(panning);

            TWAPI_SetAudioPan(
                cachedSound->audio,
                cachedSound->panning
            );
        }


        // =========================================================
        // PlaySound3D
        // =========================================================

        void PlaySound3D(
            SoundHandle sound,
            glm::vec3 position,
            bool loop
        )
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL)
            {
                std::cerr
                    << "Audio: Invalid 3D sound handle: "
                    << sound
                    << "\n";

                return;
            }

            TWAPI_Audio* audio = cachedSound->audio;

            if (audio == NULL)
                return;


            // Set 3D position.

            TWAPI_SetAudioPosition(
                audio,
                ToTWAPI(position)
            );

            cachedSound->is3D = true;


            // Apply looping.

            TWAPI_SetAudioLooping(
                audio,
                loop ? 1 : 0
            );


            // Apply properties.

            ApplyProperties(*cachedSound);


            // Restart.

            TWAPI_RewindAudio(audio);


            // Play.

            if (!TWAPI_PlayAudio(audio))
            {
                std::cerr
                    << "Audio: Failed to play 3D sound "
                    << sound
                    << "\n";
            }
        }


        // =========================================================
        // StopSound3D
        // =========================================================

        void StopSound3D(SoundHandle sound)
        {
            StopSound(sound);
        }


        // =========================================================
        // SetVolume3D
        // =========================================================

        void SetVolume3D(
            SoundHandle sound,
            float volume
        )
        {
            SetVolume(sound, volume);
        }


        // =========================================================
        // SetPanning3D
        // =========================================================

        void SetPanning3D(
            SoundHandle sound,
            float panning
        )
        {
            SetPanning(sound, panning);
        }


        // =========================================================
        // SetPosition3D
        // =========================================================

        void SetPosition3D(
            SoundHandle sound,
            glm::vec3 position
        )
        {
            if (!g_Initialized)
                return;

            CachedSound* cachedSound = GetSound(sound);

            if (cachedSound == NULL || cachedSound->audio == NULL)
                return;

            TWAPI_SetAudioPosition(
                cachedSound->audio,
                ToTWAPI(position)
            );

            cachedSound->is3D = true;
        }


        // =========================================================
        // SetListener
        // =========================================================

        void SetListener(
            glm::vec3 position,
            glm::vec3 forward,
            glm::vec3 up
        )
        {
            if (!g_Initialized)
                return;

            TWAPI_SetAudioListener(
                ToTWAPI(position),
                ToTWAPI(forward),
                ToTWAPI(up)
            );
        }


        // =========================================================
        // Update
        // =========================================================

        void Update(float deltaTime)
        {
            if (!g_Initialized)
                return;

            TWAPI_UpdateAudio(deltaTime);
        }
    }
}

#include "DSP.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace TWE
{
    namespace Audio
    {
        namespace
        {
            // =====================================================
            // DSP State
            // =====================================================

            DSP::Settings settings;

            std::vector<float> echoBuffer;
            std::vector<float> reverbBuffer;

            unsigned int echoPosition = 0;
            unsigned int reverbPosition = 0;

            float filterState[2] = { 0.0f, 0.0f };

            unsigned int previousSampleRate = 0;
            unsigned int previousChannels = 0;

            // =====================================================
            // Initialize Buffers
            // =====================================================

            void InitializeBuffers(
                unsigned int sampleRate,
                unsigned int channels
            )
            {
                if (
                    previousSampleRate == sampleRate &&
                    previousChannels == channels
                )
                {
                    return;
                }

                previousSampleRate = sampleRate;
                previousChannels = channels;

                const size_t echoSize =
                    static_cast<size_t>(sampleRate) * channels;

                const size_t reverbSize =
                    static_cast<size_t>(sampleRate) * channels;

                echoBuffer.assign(echoSize, 0.0f);
                reverbBuffer.assign(reverbSize, 0.0f);

                echoPosition = 0;
                reverbPosition = 0;

                filterState[0] = 0.0f;
                filterState[1] = 0.0f;
            }

            // =====================================================
            // Clamp
            // =====================================================

            float Clamp(
                float value,
                float minimum,
                float maximum
            )
            {
                return std::max(
                    minimum,
                    std::min(value, maximum)
                );
            }
        }

        // =========================================================
        // Initialize
        // =========================================================

        void DSP::Initialize()
        {
            settings = Settings{};

            echoBuffer.clear();
            reverbBuffer.clear();

            echoPosition = 0;
            reverbPosition = 0;

            filterState[0] = 0.0f;
            filterState[1] = 0.0f;

            previousSampleRate = 0;
            previousChannels = 0;
        }

        // =========================================================
        // Shutdown
        // =========================================================

        void DSP::Shutdown()
        {
            echoBuffer.clear();
            reverbBuffer.clear();

            echoBuffer.shrink_to_fit();
            reverbBuffer.shrink_to_fit();

            echoPosition = 0;
            reverbPosition = 0;
        }

        // =========================================================
        // Set Reverb
        // =========================================================

        void DSP::SetReverb(float strength)
        {
            settings.reverbEnabled = strength > 0.0f;

            settings.reverbStrength = Clamp(
                strength,
                0.0f,
                1.0f
            );
        }

        // =========================================================
        // Set Echo
        // =========================================================

        void DSP::SetEcho(
            float delay,
            float feedback
        )
        {
            settings.echoEnabled = delay > 0.0f;

            settings.echoDelay = Clamp(
                delay,
                0.01f,
                2.0f
            );

            settings.echoFeedback = Clamp(
                feedback,
                0.0f,
                0.95f
            );
        }

        // =========================================================
        // Process Audio
        // =========================================================

        void DSP::Process(
            float* samples,
            unsigned int sampleCount,
            unsigned int channels,
            unsigned int sampleRate
        )
        {
            if (
                samples == nullptr ||
                sampleCount == 0 ||
                channels == 0 ||
                sampleRate == 0
            )
            {
                return;
            }

            InitializeBuffers(
                sampleRate,
                channels
            );

            // -----------------------------------------------------
            // Echo configuration
            // -----------------------------------------------------

            unsigned int echoDelaySamples =
                static_cast<unsigned int>(
                    settings.echoDelay * sampleRate
                ) * channels;

            echoDelaySamples = std::max(
                1u,
                echoDelaySamples
            );

            echoDelaySamples = std::min(
                echoDelaySamples,
                static_cast<unsigned int>(echoBuffer.size())
            );

            // -----------------------------------------------------
            // Reverb configuration
            // -----------------------------------------------------

            const float reverbStrength = Clamp(
                settings.reverbStrength,
                0.0f,
                1.0f
            );

            // -----------------------------------------------------
            // Process samples
            // -----------------------------------------------------

            for (unsigned int i = 0; i < sampleCount; ++i)
            {
                const unsigned int channel = i % channels;

                float input = samples[i];
                float output = input;

                // -------------------------------------------------
                // Low-pass filter
                // -------------------------------------------------

                if (settings.lowPassEnabled)
                {
                    const float cutoff = Clamp(
                        settings.lowPassFrequency,
                        20.0f,
                        static_cast<float>(sampleRate) * 0.49f
                    );

                    const float RC =
                        1.0f / (2.0f * 3.14159265f * cutoff);

                    const float dt =
                        1.0f / static_cast<float>(sampleRate);

                    const float alpha =
                        dt / (RC + dt);

                    filterState[channel] +=
                        alpha * (output - filterState[channel]);

                    output = filterState[channel];
                }

                // -------------------------------------------------
                // Echo
                // -------------------------------------------------

                if (
                    settings.echoEnabled &&
                    !echoBuffer.empty()
                )
                {
                    const unsigned int readPosition =
                        (echoPosition + echoBuffer.size()
                            - echoDelaySamples)
                        % echoBuffer.size();

                    const float delayed =
                        echoBuffer[readPosition];

                    output += delayed;

                    echoBuffer[echoPosition] =
                        input +
                        delayed * settings.echoFeedback;

                    echoPosition++;

                    if (echoPosition >= echoBuffer.size())
                    {
                        echoPosition = 0;
                    }
                }

                // -------------------------------------------------
                // Simple feedback reverb
                // -------------------------------------------------

                if (
                    settings.reverbEnabled &&
                    !reverbBuffer.empty()
                )
                {
                    const float delayed =
                        reverbBuffer[reverbPosition];

                    const float reverberated =
                        input +
                        delayed * (0.65f * reverbStrength);

                    reverbBuffer[reverbPosition] =
                        reverberated;

                    output +=
                        delayed * reverbStrength;

                    reverbPosition++;

                    if (reverbPosition >= reverbBuffer.size())
                    {
                        reverbPosition = 0;
                    }
                }

                // -------------------------------------------------
                // Output
                // -------------------------------------------------

                samples[i] = Clamp(
                    output,
                    -1.0f,
                    1.0f
                );
            }
        }
    }
}

#pragma once

namespace TWE
{
    namespace Audio
    {
        class DSP
        {
        public:
            static void Initialize();
            static void Shutdown();

            static void SetReverb(float strength);
            static void SetEcho(float delay, float feedback);

            static void Process(
                float* samples,
                unsigned int sampleCount,
                unsigned int channels,
                unsigned int sampleRate
            );

            struct Settings
            {
                bool reverbEnabled = false;
                float reverbStrength = 0.5f;

                bool echoEnabled = false;
                float echoDelay = 0.25f;
                float echoFeedback = 0.3f;

                bool lowPassEnabled = false;
                float lowPassFrequency = 12000.0f;
            };
        };
    }
}
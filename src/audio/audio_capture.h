#pragma once

#include "portaudio.h"

namespace ocs
{
    namespace audio
    {
        class AudioCapture
        {
        private:
        public:
            static int patestCallback(const void* inputBuffer, void* outputBuffer,
                unsigned long framesPerBuffer,
                const PaStreamCallbackTimeInfo* timeInfo,
                PaStreamCallbackFlags statusFlags,
                void* userData);
        };
    }
}

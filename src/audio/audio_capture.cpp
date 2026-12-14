#include "audio_capture.h"
namespace ocs
{
    namespace audio
    {
        int AudioCapture::patestCallback(const void* inputBuffer, void* outputBuffer,
            unsigned long framesPerBuffer,
            const PaStreamCallbackTimeInfo* timeInfo,
            PaStreamCallbackFlags statusFlags,
            void* userData)
        {
            return 0;
        }
    }

}

#pragma once

#include "portaudio.h"
#include <atomic>

/* Check for lock free atomic as locking atomic will make callback block */
static_assert(std::atomic<float>::is_always_lock_free);

namespace ocs
{
    namespace audio
    {
        class AudioCapture
        {
        private: 
        /* ~AudioCapture() closes the stream in its body.Members are destroyed only after the body returns,
           so m_level is guaranteed to still be alive at the moment the callback can no longer run.
           If the stream handle ever becomes a member with its own destructor, 
           this guarantee moves into declaration order and m_level must be declared first.*/

            std::atomic<float> m_level = 0.0f;

            PaStream* m_stream = nullptr;

        public:

            explicit AudioCapture(PaDeviceIndex device_index);
            ~AudioCapture();
            static int pa_capture(const void* inputBuffer, void* outputBuffer,
                unsigned long framesPerBuffer,
                const PaStreamCallbackTimeInfo* timeInfo,
                PaStreamCallbackFlags statusFlags,
                void* userData);

            float get_level() const;

            /* A copy would mean two objects owning one stream handle, and both closing it. */
            AudioCapture(const AudioCapture&) = delete;
            AudioCapture& operator=(const AudioCapture&) = delete;
            /* No move either: this is passed to Pa_OpenStream as userData, and PortAudio stores
               that address and dereferences it from the audio thread. A move does not update the
               stored pointer - the callback would go on reading the moved-from object. The
               address must stay fixed for the stream lifetime. */
            AudioCapture(AudioCapture&&) = delete;
            AudioCapture& operator=(AudioCapture&&) = delete;
        };
    }
}

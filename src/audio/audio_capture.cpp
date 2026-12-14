#include "audio_capture.h"
#include <cmath>
#include <stdexcept>

namespace ocs
{
    namespace audio
    {
        namespace
        {
            /* The callback loops over framesPerBuffer alone because the stream is mono.
               If channel_count ever changes, that loop has to change with it. */
            constexpr int channel_count = 1;
            constexpr double sample_rate = 16000.0;
            constexpr unsigned long frames_per_buffer = 512;
        }

        AudioCapture::AudioCapture()
        {
            const PaDeviceIndex device_index = Pa_GetDefaultInputDevice();
            if (device_index == paNoDevice)
            {
                /* paNoDevice is not a PaError, so Pa_GetErrorText has nothing useful to say. */
                throw std::runtime_error("No default input device available");
            }

            const PaDeviceInfo* device_info = Pa_GetDeviceInfo(device_index);
            if (device_info == nullptr)
            {
                throw std::runtime_error("No device information for the default input device");
            }

            /* Value-initialized: a field left unset would be stack garbage that
               Pa_OpenStream reads anyway. */
            PaStreamParameters input_parameters{};
            input_parameters.device = device_index;
            input_parameters.channelCount = channel_count;
            input_parameters.sampleFormat = paFloat32;
            input_parameters.suggestedLatency = device_info->defaultLowInputLatency;
            input_parameters.hostApiSpecificStreamInfo = nullptr;

            PaError error = Pa_OpenStream(&m_stream, &input_parameters, nullptr,
                sample_rate, frames_per_buffer, paNoFlag, &AudioCapture::pa_capture, this);
            if (error != paNoError)
            {
                /* Nothing acquired yet, so nothing to release before throwing. */
                throw std::runtime_error(Pa_GetErrorText(error));
            }

            /* Started last: from here the callback can run, so everything it touches has
               to be built already. */
            error = Pa_StartStream(m_stream);
            if (error != paNoError)
            {
                /* This constructor is throwing, so ~AudioCapture() will never run. The
                   stream opened above has to be closed here or it leaks. */
                Pa_CloseStream(m_stream);
                throw std::runtime_error(Pa_GetErrorText(error));
            }
        }

        AudioCapture::~AudioCapture()
        {
            /* No "is the stream open?" check: construction either finished or threw, and a
               throwing constructor means this destructor is never called - so whenever it
               runs, the stream is open.
               Pa_CloseStream alone would discard pending buffers as if aborted; stopping
               first lets the current buffer finish. Return values are dropped because a
               destructor has no channel to report on and must not throw. */
            Pa_StopStream(m_stream);
            Pa_CloseStream(m_stream);
        }

        int AudioCapture::pa_capture(const void* inputBuffer, [[maybe_unused]]void* outputBuffer,
            unsigned long framesPerBuffer,
            [[maybe_unused]] const PaStreamCallbackTimeInfo* timeInfo,
            [[maybe_unused]] PaStreamCallbackFlags statusFlags,
            void* userData)
        {
            if (inputBuffer == nullptr) return paContinue;

            float peak = 0.0f;
            const float* input = static_cast<const float*>(inputBuffer);
            AudioCapture* capture = static_cast<AudioCapture*>(userData);

            /* Loop size is framesPerBuffer as we have only one channel open*/
            for (unsigned long i = 0; i < framesPerBuffer; i++)
            {
                float sample = input[i];
                sample = std::fabs(sample);

                if (sample > peak)
                {
                    peak = sample;
                }
            }

            capture->m_level.store(peak, std::memory_order_relaxed);
            return paContinue;
        }
        
        float AudioCapture::get_level() const
        {
            return m_level.load(std::memory_order_relaxed);
        }
    }
}

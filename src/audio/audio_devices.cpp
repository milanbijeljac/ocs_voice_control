#include "audio_devices.h"
#include "portaudio.h"
#include <stdexcept>

namespace ocs
{
	namespace audio
	{

		std::vector<input_device> get_input_devices()
		{
			PaDeviceIndex number_of_devices = Pa_GetDeviceCount();

			if (number_of_devices < 0)
			{
				const char* error = Pa_GetErrorText(static_cast<PaError>(number_of_devices));
				throw std::runtime_error(error);
			}

			std::vector<input_device> list_of_devices;

			for (PaDeviceIndex i = 0; i < number_of_devices; i++)
			{
				const PaDeviceInfo* p_pa_device_info = Pa_GetDeviceInfo(i);

				if (p_pa_device_info == nullptr) continue;

				if (p_pa_device_info->maxInputChannels > 0)
				{
					list_of_devices.push_back({ p_pa_device_info->name, i });
				}
			}

			return list_of_devices;
		}
	}
}

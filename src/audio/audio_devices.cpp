#include "audio_devices.h"
#include "portaudio.h"
#include <stdexcept>
#include <vector>
#include <string>
#include <string_view>
#include <cctype>

namespace ocs
{
	namespace audio
	{
		namespace
		{
			/* std::tolower takes an int that must be representable as unsigned char, so a
			   plain char has to be cast before it is passed - a negative char is UB. */
			std::string to_lower(std::string_view text)
			{
				std::string lowered;
				lowered.reserve(text.size());

				for (const char character : text)
				{
					lowered.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(character))));
				}

				return lowered;
			}
		}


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

		PaDeviceIndex get_device_by_name(std::string_view search_word)
		{
			PaDeviceIndex device_index{ paNoDevice };

			/* Both sides are lowercased before searching: a single find() cannot be made
			   case-insensitive. */
			const std::string needle = to_lower(search_word);
			
			const std::vector<ocs::audio::input_device> input_devices =
				ocs::audio::get_input_devices();

			for (const auto& device : input_devices)
			{
				if (to_lower(device.name).find(needle) != std::string::npos)
				{
					const PaDeviceInfo* device_info = Pa_GetDeviceInfo(device.index);

					if (device_info == nullptr) continue;

					const PaHostApiInfo* host = Pa_GetHostApiInfo(device_info->hostApi);

					if (host != nullptr && host->type == paMME)
					{
						device_index = device.index;
						break;
					}
				}
			}

			return device_index;
		}
	}
}

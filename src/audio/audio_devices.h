#pragma once

#include "portaudio.h"
#include <vector>
#include <string>
#include <string_view>

namespace ocs
{
	namespace audio
	{
		struct input_device
		{
			std::string name;
			PaDeviceIndex index;
		};

		/* Requires PortAudio to be initialized (see PortAudioGuard).
		Throws std::runtime_error if PortAudio fails to report the device count. */
		std::vector<input_device> get_input_devices();

		/* Returns the index of the first MME input device whose name contains search_word,
		case-insensitively, or paNoDevice if there is none. Requires PortAudio to be
		initialized. */
		PaDeviceIndex get_device_by_name(std::string_view search_word);
	}

}

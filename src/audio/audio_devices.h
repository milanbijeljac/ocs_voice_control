#pragma once

#include "portaudio.h"
#include <vector>
#include <string>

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

	}

}

#include "app.h"

#include "audio/audio_devices.h"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <thread>

namespace
{
	constexpr std::string_view preferred_device = "jabra";

	/* Called from App's member-initializer list, after the PortAudio guard has run. */
	PaDeviceIndex choose_input_device()
	{
		PaDeviceIndex device_index = ocs::audio::get_device_by_name(preferred_device);

		if (device_index == paNoDevice)
		{
			std::cout << "Preferred device not found, falling back to the default input device.\n";
			device_index = Pa_GetDefaultInputDevice();
		}
		else
		{
			std::cout << "Using preferred device at index " << device_index << '\n';
		}

		if (device_index == paNoDevice)
		{
			/* paNoDevice is not a PaError, so Pa_GetErrorText has nothing useful to say. */
			throw std::runtime_error("No input device available");
		}

		return device_index;
	}
}

namespace ocs
{
	App::App() : m_capture(choose_input_device())
	{
	}

	void App::run()
	{
		while (true)
		{
			const float level = m_capture.get_level();
			std::cout << "Level: " << level << '\n';

			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		}
	}
}

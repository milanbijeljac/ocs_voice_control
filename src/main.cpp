#include <iostream>
#include <exception>
#include "app/app.h"
#include "audio/audio_devices.h"
#include <vector>

int main()
{
    
	try
	{
		ocs::App app;
		const std::vector<ocs::audio::input_device> input_devices =
			ocs::audio::get_input_devices();

		for (const auto& device : input_devices)
		{
			std::cout << "Device " << device.name << " at index " << device.index << '\n';
		}

		app.run();
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
    
    return 0;
}


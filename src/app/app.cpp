#include "app.h"

#include <iostream>
#include <thread>
#include <chrono>

namespace ocs
{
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


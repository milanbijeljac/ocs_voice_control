#pragma once

#include "audio/port_audio_guard.h"
#include "audio/audio_capture.h"

namespace ocs
{
	class App
	{
	private:
		/* m_pa_guard needs to be first to instantiate as it will trigger init of PA so it will be ready for stream
		PA needs to be destroyed last, or after the stream ends */
		ocs::audio::PortAudioGuard m_pa_guard;

		/* Declared after the guard, so it is destroyed before it: the stream has to be
		   closed while PortAudio is still initialized. */
		ocs::audio::AudioCapture m_capture;
	public:

		void run();

	public:
		App() = default;
		~App() = default;

		App(const App& other) = delete;
		App& operator=(const App& other) = delete;

	};
}


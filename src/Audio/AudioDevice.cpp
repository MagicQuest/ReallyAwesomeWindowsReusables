#include "RAWR/AudioManager.h"

namespace RAWR {

	AudioDevice::AudioDevice() {};
	AudioDevice::AudioDevice(IMMDevice* endpoint) {
		this->endpoint = endpoint;
	}
	void AudioDevice::Release() {
		printf("AudioDevice released!\n");
		if (this->endpoint) {
			this->endpoint->Release();
		}
	}
	AudioDevice::~AudioDevice() {
		this->Release();
	}

} //namespace RAWR
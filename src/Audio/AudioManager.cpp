#include "RAWR/AudioManager.h"
#include "RAWR/ConsoleColor.h"

#include <comdef.h>

namespace RAWR {

	AudioManager::AudioManager() {};

	HRESULT AudioManager::Init() {
		HRESULT res = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (LPVOID*)&devEnumerator);
		return res;
	}

	HRESULT AudioManager::GetDefaultDevice(EDataFlow kind, ERole role, OUT AudioDevice** deviceOut, REFERENCE_TIME bufferDuration) const {
		if (!this->devEnumerator) {
			throw std::exception("AudioDevice::GetDefaultDevice called before AudioDevice::Init succeeded!");
		}

		IMMDevice* endpoint;
		HRESULT res = this->devEnumerator->GetDefaultAudioEndpoint(kind, role, &endpoint);
		if (FAILED(res)) {
			return res;
		}

		if (kind == eRender) {
			*deviceOut = new AudioOutputDevice(endpoint);
		}
		else {
			throw std::exception("Not implemented!");
		}

		return (*deviceOut)->Init(bufferDuration);

		//if (kind == eRender) {
		//	*deviceOut = AudioOutputDevice(endpoint);
		//}
		//else {
		//	throw std::exception("Not implemented!");
		//}
		//return deviceOut->Init(bufferDuration);
	}

	void AudioManager::Release() {
		printf("AudioManager released!\n");
		if (this->devEnumerator) {
			this->devEnumerator->Release();
			this->devEnumerator = NULL;
		}
	}

	AudioManager::~AudioManager() {
		this->Release();
	}

} //namespace RAWR
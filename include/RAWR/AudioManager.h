#pragma once

/* Implementation:

#include "E:\Users\megal\source\repos\WindowsAudioSamplingApplicationeryProgrammaticInterfacious2\AudioManager.h"

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "ole32.lib")

#define PI 3.14159265358979323

void WriteAudio(AudioOutputDevice* device, BYTE* pData, UINT32 availableFrameCount, DWORD* flags) {
	int nSize = device->pwfx->nChannels * device->pwfx->nSamplesPerSec; //OHHHHHHHH EACH AUDIO FRAME TRANSLATES TO pwfx->nChannels * pwfx->wBitsPerSample IN pData
	//oops, it said the bits per sample was 32 (float!)
	for (int i = 0; i < availableFrameCount; i++) { //so is each frame like a group of samples? (nooooo each frame is ${nChannels} samples!)
		//((float*)pData)[448 + (i * nSize)] = 1.0;
		//((double*)pData)[i] = sin(i / (31.4159265358979323846264338327950));
		//((double*)pData)[i] = sin(i);
		//((double*)pData)[i] = (double(i % 2) - 0.5)*2.0;
		//((double*)pData)[448 + (i*pwfx->nSamplesPerSec)] = 1.0; //sample count
		//for (int j = 0; j < nSize; j++) {
		//    ((float*)pData)[i*nSize + j] = sin(j / (31.4159265358979323846264338327950));
		//}

		//float f = sin(i / (31.4159265358979323846264338327950));
		//float f = sin(double(i)/((frequency/4.0)/3.14159265358979323846264338327950)); //wait i was trolling
		float f = sin((523.25 * PI) * (double((ULONGLONG)device->data*2) / device->pwfx->nSamplesPerSec));

		//f = f > 0 ? 1.0 : -1.0;

		for (int j = 0; j < device->pwfx->nChannels; j++) {
			((float*)pData)[i * 2 + j] = f / 2;
		}

		device->data = (void*)((ULONGLONG)device->data + 1);
	}
}

int main() {
	HRESULT res = CoInitialize(NULL);
	if (FAILED(res)) {
		ConsoleColor _(FOREGROUND_RED);
		printf("CoInitialize failed???! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
		return -1;
	}
	AudioManager audiomgr{};
	res = audiomgr.Init();
	if (FAILED(res)) {
		ConsoleColor _(FOREGROUND_RED);
		printf("AudioManager::Init failed! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
		return -1;
	}
	AudioOutputDevice* device;
	res = audiomgr.GetDefaultDevice(eRender, eConsole, (AudioDevice**) & device, REFTIMES_PER_SEC);
	if (FAILED(res)) {
		ConsoleColor _(FOREGROUND_RED);
		printf("AudioManager::GetDefaultDevice failed! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
		return -1;
	}
	device->callback = WriteAudio;

	device->Start(true);

	delete device;

	return 0; // fmain();
}
*/


#include <iostream>
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>

#define REFTIMES_PER_SEC  10000000
#define REFTIMES_PER_MILLISEC  10000

namespace RAWR {

	class AudioDevice { //: public IHasRefs {
	protected:
		friend class AudioManager;
		IMMDevice* endpoint = NULL;
		AudioDevice();
		virtual HRESULT Init(REFERENCE_TIME bufferDuration) = 0; //LEL!
	public:
		AudioDevice(IMMDevice* endpoint);
		void Release();
		~AudioDevice();
	};

	class AudioOutputDevice : public AudioDevice {
	protected:
		friend class AudioManager;
		IAudioClient* client = NULL;
		IAudioRenderClient* renderer = NULL;
		HRESULT Init(REFERENCE_TIME bufferDuration);
	public:
		WAVEFORMATEX* pwfx = NULL;
		UINT32 bufferFrameCount = NULL;
		bool playing = false;
		void(*callback)(AudioOutputDevice* device, BYTE* pData, UINT32 availableFrames, DWORD* flags) = NULL;
		void* data = NULL;
		HANDLE hDonePlaying = NULL;

		AudioOutputDevice();
		AudioOutputDevice(IMMDevice* endpoint);
		HRESULT Start(bool mainthread);
		void Stop(bool wait);
		void Release();
		~AudioOutputDevice();
	};

	class AudioManager //: public IHasRefs
	{
		IMMDeviceEnumerator* devEnumerator;
	public:
		HRESULT Init();
		AudioManager();
		HRESULT GetDefaultDevice(EDataFlow kind, ERole role, OUT AudioDevice** deviceOut, REFERENCE_TIME bufferDuration) const;
		void Release();
		~AudioManager();
	};

}
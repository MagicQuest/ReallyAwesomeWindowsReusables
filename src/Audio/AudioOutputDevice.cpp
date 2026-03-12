#include "RAWR/AudioManager.h"
#include "RAWR/ConsoleColor.h"

#include <comdef.h>
#include <chrono>

namespace RAWR {

	HRESULT AudioOutputDevice::Init(REFERENCE_TIME bufferDuration) {
		HRESULT res = this->endpoint->Activate(__uuidof(IAudioClient), CLSCTX_ALL, NULL, (void**)&this->client);
		if (FAILED(res)) {
			return res;
		}
		res = client->GetMixFormat(&pwfx);
		if (FAILED(res)) {
			return res;
		}
		res = client->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, bufferDuration, 0, this->pwfx, NULL);
		if (FAILED(res)) {
			return res;
		}
		res = client->GetBufferSize(&this->bufferFrameCount);
		if (FAILED(res)) {
			return res;
		}

		res = client->GetService(__uuidof(IAudioRenderClient), (void**)&this->renderer);
		if (FAILED(res)) {
			return res;
		}

		this->hDonePlaying = CreateEvent(NULL, FALSE, FALSE, NULL);
		if (!this->hDonePlaying) {
			ConsoleColor _(FOREGROUND_RED);
			printf("hDonePlaying event creation failed?!\n");
		}

		return res;
	}

	AudioOutputDevice::AudioOutputDevice() {};
	AudioOutputDevice::AudioOutputDevice(IMMDevice* endpoint) : AudioDevice(endpoint) {};

	HRESULT AudioOutputDevice::Start(bool mainthread) {
		if (!this->callback) {
			throw std::exception("AudioOutputDevice::Start called but callback hasn't been set!");
		}
		DWORD flags = 0;
		BYTE* pData;
		HRESULT res = this->renderer->GetBuffer(this->bufferFrameCount, &pData);
		if (FAILED(res)) {
			return res;
		}

		this->callback(this, pData, this->bufferFrameCount, &flags);

		//LoadData(bufferFrameCount, pData, pwfx, &flags);

		res = this->renderer->ReleaseBuffer(this->bufferFrameCount, flags);
		if (FAILED(res)) {
			return res;
		}

		res = this->client->Start();
		if (FAILED(res)) {
			return res;
		}

		this->playing = true;

		if (mainthread) {
			REFERENCE_TIME hnsActualDuration = (double)REFTIMES_PER_SEC *
				this->bufferFrameCount / this->pwfx->nSamplesPerSec;

			UINT32 numFramesAvailable;
			UINT32 numFramesPadding;

			TIMECAPS tc;
			timeGetDevCaps(&tc, sizeof(tc));

			if (timeBeginPeriod(tc.wPeriodMin) != TIMERR_NOERROR) {
				//ConsoleColor _(FOREGROUND_RED);
				//printf("%ws\n", _com_error(GetLastError()).ErrorMessage());
				return HRESULT_FROM_WIN32(GetLastError());
			}

			while (flags != AUDCLNT_BUFFERFLAGS_SILENT && this->playing) {
				long long t = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
				Sleep((DWORD)(hnsActualDuration / REFTIMES_PER_MILLISEC / 2));
				long long spent = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count() - t;
				//double $samples = ((double(spent) * (REFTIMES_PER_MILLISEC * 2)) / REFTIMES_PER_SEC) * this->pwfx->nSamplesPerSec;
				double $samples = this->bufferFrameCount / double(spent); //((double(spent)) * this->pwfx->nSamplesPerSec) / 500.;
				{
					char max[32];
					sprintf_s(max, 32, "c_smpls: %f\n", $samples);
					OutputDebugStringA(max);
				}
				//int halfframes = this->bufferFrameCount/2;

				//std::cout << "Enter le new frequency: ";
				//std::string str;
				//getline(std::cin, str);
				//try {
				//    frequency = std::stod(str);
				//}
				//catch (std::exception& e) {
				//    ConsoleColor c(FOREGROUND_RED);
				//    std::cout << e.what() << std::endl;
				//}

				// See how much buffer space is available.
				res = this->client->GetCurrentPadding(&numFramesPadding);
				if (FAILED(res)) {
					ConsoleColor _(FOREGROUND_RED);
					printf("IAudioClient::GetCurrentPadding failed! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
					continue;
				}

				numFramesAvailable = this->bufferFrameCount - numFramesPadding;

				// Grab all the available space in the shared buffer.
				res = this->renderer->GetBuffer(numFramesAvailable, &pData);
				if (FAILED(res)) {
					ConsoleColor _(FOREGROUND_RED);
					printf("IAudioRenderClient::GetBuffer failed! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
					continue;
				}

				// Get next 1/2-second of data from the audio source.
				this->callback(this, pData, numFramesAvailable, &flags);

				res = this->renderer->ReleaseBuffer(numFramesAvailable, flags);
				if (FAILED(res)) {
					ConsoleColor _(FOREGROUND_RED);
					printf("IAudioRenderClient::ReleaseBuffer failed! \"%ws\" (%d)", _com_error(res).ErrorMessage(), res);
					continue;
				}
			}

			timeEndPeriod(tc.wPeriodMin);
		}

		SetEvent(this->hDonePlaying);

		return res;
	}
	void AudioOutputDevice::Stop(bool wait) {
		this->playing = false;
		if (wait) {
			WaitForSingleObjectEx(this->hDonePlaying, INFINITE, FALSE);
		}
	}

	void AudioOutputDevice::Release() {
		//__super::Release();
		printf("AudioOutputDevice released!\n");
		if (this->pwfx) {
			CoTaskMemFree(this->pwfx);
			this->pwfx = NULL;
		}
		if (this->renderer) {
			this->renderer->Release();
			this->renderer = NULL;
		}
		if (this->client) {
			this->client->Release();
			this->client = NULL;
		}
	}

	AudioOutputDevice::~AudioOutputDevice() {
		this->Release();
	} //parent destructor is called at the end

} //namespace RAWR
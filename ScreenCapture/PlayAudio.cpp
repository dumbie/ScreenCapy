#pragma once
#include "pch.h"
#include "CaptureVariables.h"

namespace
{
	CaptureResult PlayAudio(const WCHAR* audioFile)
	{
		try
		{
			//Check settings
			if (!vCaptureSettings.SoundEffect)
			{
				return CaptureResult(CaptureStatus::Success, 0, L"");
			}

			//Set resources
			CComPtr<IGraphBuilder> iGraphBuilder;
			CComPtr<IMediaControl> iMediaControl;
			CComPtr<IMediaSeeking> iMediaSeeking;
			CComPtr<IMediaEvent> iMediaEvent;

			//Create graph builder
			hResult = CoCreateInstance(CLSID_FilterGraph, NULL, CLSCTX_ALL, IID_IGraphBuilder, (LPVOID*)&iGraphBuilder);
			if (FAILED(hResult))
			{
				return CaptureResult(CaptureStatus::Failed, hResult, L"Initializing audio file failed");
			}

			//Convert variables
			iGraphBuilder->QueryInterface(&iMediaControl);
			iGraphBuilder->QueryInterface(&iMediaSeeking);
			iGraphBuilder->QueryInterface(&iMediaEvent);

			//Load audio file
			hResult = iGraphBuilder->RenderFile(audioFile, NULL);
			if (FAILED(hResult))
			{
				return CaptureResult(CaptureStatus::Failed, hResult, L"Rendering audio file failed");
			}

			//Play audio file
			hResult = iMediaControl->Run();
			if (FAILED(hResult))
			{
				return CaptureResult(CaptureStatus::Failed, hResult, L"Playing audio file failed");
			}

			//Get audio duration
			LONGLONG audioDuration;
			iMediaSeeking->GetDuration(&audioDuration);
			LONGLONG audioDurationMs = audioDuration / vReferenceTimeToMilliseconds;
			if (audioDurationMs < 2500)
			{
				audioDurationMs = 2500;
			}

			//Wait for completion
			long eventCode;
			iMediaEvent->WaitForCompletion(audioDurationMs, &eventCode);

			//Return result
			return CaptureResult(CaptureStatus::Success, 0, L"");
		}
		catch (...)
		{
			//Return result
			return CaptureResult(CaptureStatus::Failed, 0, L"PlayAudio failed (Exception)");
		}
	}
}
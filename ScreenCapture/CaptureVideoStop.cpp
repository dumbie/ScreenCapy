#pragma once
#include "pch.h"
#include "CaptureVariables.h"
#include "CaptureReset.cpp"
#include "PlayAudio.cpp"

namespace
{
	CaptureResult CaptureVideoStopCode()
	{
		AVFinally(
			{
				//Release resources
				DirectXResetVariablesLoop();
				MediaFoundationResetVariablesAll();
			});
		try
		{
			//Stop media capture loop
			MediaFoundationLoopStop();

			////Flush media capture
			//hResult = vMediaFoundationInstance.imfSinkWriter->Flush(MF_SINK_WRITER_ALL_STREAMS);
			//if (FAILED(hResult))
			//{
			//	//Play audio effect
			//	PlayAudio(L"Assets\\Capture\\CaptureFailed.mp3");

			//	//Return result
			//	return CaptureResult(CaptureStatus::Failed, hResult, L"Failed flushing media capture");
			//}

			////Notify end of segment media capture
			//hResult = vMediaFoundationInstance.imfSinkWriter->NotifyEndOfSegment(MF_SINK_WRITER_ALL_STREAMS);
			//if (FAILED(hResult))
			//{
			//	//Play audio effect
			//	PlayAudio(L"Assets\\Capture\\CaptureFailed.mp3");

			//	//Return result
			//	return CaptureResult(CaptureStatus::Failed, hResult, L"Failed notifying end of segment media capture");
			//}

			//Finalize media capture
			hResult = vMediaFoundationInstance.imfSinkWriter->Finalize();
			if (FAILED(hResult))
			{
				//Play audio effect
				PlayAudio(L"Assets\\Capture\\CaptureFailed.mp3");

				//Return result
				return CaptureResult(CaptureStatus::Failed, hResult, L"Failed finalizing media capture");
			}

			//Stop media foundation
			hResult = MFShutdown();
			if (FAILED(hResult))
			{
				//Play audio effect
				PlayAudio(L"Assets\\Capture\\CaptureFailed.mp3");

				//Return result
				return CaptureResult(CaptureStatus::Failed, hResult, L"Failed stopping media foundation");
			}

			//Play audio effect
			PlayAudio(L"Assets\\Capture\\CaptureVideoStop.mp3");

			//Return result
			AVDebugWriteLine("Stopped media capture successfully.");
			return CaptureResult(CaptureStatus::Success, 0, L"");
		}
		catch (...)
		{
			//Play audio effect
			PlayAudio(L"Assets\\Capture\\CaptureFailed.mp3");

			//Return result
			return CaptureResult(CaptureStatus::Failed, 0, L"CaptureVideoStopCode failed (Exception)");
		}
	}
}
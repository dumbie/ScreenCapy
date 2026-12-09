#pragma once
#include "pch.h"
#include "CaptureVariables.h"
#include "CaptureScreen.cpp"
#include "CaptureAudio.cpp"
#include "CaptureVideoStop.cpp"
#include "CaptureWrite.cpp"

namespace
{
	LONGLONG QpcToReferenceTime(LONGLONG qpcTime)
	{
		return MFllMulDiv(qpcTime, vReferenceTimeToSeconds, vMediaFoundationInstance.vMediaTimeFrequencyQpc, 0);
	}

	VOID LoopCaptureStatus()
	{
		try
		{
			//Check capture status while allowed
			while (vCaptureInstance.vCaptureStatusLoopAllowed)
			{
				try
				{
					//Check capture device change
					if (!vDirectXInstance.iDxgiFactory7->IsCurrent())
					{
						//Note: triggers before monitor finishes powering on failing DxgiAdapter EnumOutputs.
						//Note: triggers on resolution change, monitor power on, hdr switch, uac prompt and driver resets.
						AVDebugWriteLine("Capture device has changed, reset recommended.");

						if (vCaptureEventDeviceChangeDetected)
						{
							//Trigger capture event
							std::thread threadEvent(vCaptureEventDeviceChangeDetected);
							threadEvent.detach();
						}
					}
				}
				catch (...) {}

				//Delay status update
				AVHighResDelay(1000.0F);
			}
		}
		catch (...) {}

		//Reset thread variables
		vCaptureInstance.vCaptureStatusLoopFinished = true;
	}

	VOID LoopWriteScreen()
	{
		try
		{
			LONGLONG nextScreenTimeStart = 0;
			LONGLONG previousScreenTimeCapture = 0;
			LONGLONG defaultScreenTimeDuration = vReferenceTimeToSeconds / vMediaSettings.VideoFrameRate;
			AVDebugWriteLine("Screen sample duration: " << defaultScreenTimeDuration);

			//Write media in loop while allowed
			while (vMediaFoundationInstance.vMediaWriteLoopAllowed)
			{
				try
				{
					//Get media sample start time
					LARGE_INTEGER qpcTimeCurrent;
					QueryPerformanceCounter(&qpcTimeCurrent);
					LONGLONG currentScreenTimeStart = QpcToReferenceTime(qpcTimeCurrent.QuadPart) - vMediaFoundationInstance.vMediaTimeStartReferenceTime;
					//LONGLONG currentScreenTimeStart = QpcToReferenceTime(dataScreen.ScreenCaptureTime) - vMediaFoundationInstance.vMediaTimeStartReferenceTime;

					//Wait for next media capture time
					if (currentScreenTimeStart >= nextScreenTimeStart)
					{
						//Get screen data
						CaptureDataScreen dataScreen = GetScreenData(previousScreenTimeCapture, false);

						//Check screen data
						if (dataScreen.Status == CaptureStatus::Success && !dataScreen.Duplicate)
						{
							//Set media duration time
							LONGLONG currentScreenTimeDuration = defaultScreenTimeDuration;
							if (dataScreen.ScreenDuration > 0)
							{
								currentScreenTimeDuration = dataScreen.ScreenDuration;
							}

							//Update capture times
							nextScreenTimeStart += defaultScreenTimeDuration;
							previousScreenTimeCapture = dataScreen.ScreenCaptureTime;

							//Write media bytes to sink
							//AVDebugWriteLine("Screen write details: " << currentScreenTimeStart << " / " << dataScreen.ScreenCaptureTime << " / " << currentScreenTimeDuration << " / " << dataScreen.Duplicate);
							WriteMediaTexture2D(vDirectXInstance.iD3D11Texture2D0RenderTargetViewPassOutput1, vCaptureDetails.MediaTotalByteSize, false, vMediaFoundationInstance.vOutVideoStreamIndex, currentScreenTimeStart, currentScreenTimeDuration);
							//std::thread threadWriteSample(WriteMediaTexture2D, vDirectXInstance.iD3D11Texture2D0RenderTargetViewPassOutput1, vCaptureDetails.MediaTotalByteSize, false, vMediaFoundationInstance.vOutVideoStreamIndex, currentScreenTimeStart, currentScreenTimeDuration);
							//threadWriteSample.detach();

							////Delay screen capture
							//AVHighResDelay(defaultScreenTimeDuration / vReferenceTimeToMilliseconds);
						}
						else
						{
							//Delay screen capture
							//AVDebugWriteLine("Screen write delayed, waiting for next capture time.");
							AVHighResDelay(0.1F);
						}
					}
					else
					{
						//Delay screen capture
						//AVDebugWriteLine("Empty or duplicate screen capture, delaying write.");
						AVHighResDelay(0.1F);
					}
				}
				catch (...) {}
			}
		}
		catch (...) {}

		//Reset thread variables
		vMediaFoundationInstance.vMediaWriteLoopFinishedScreen = true;
	}

	VOID LoopWriteAudio()
	{
		try
		{
			LONGLONG previousAudioTimeCapture = 0;
			LONGLONG defaultAudioTimeDuration = ((vMediaFoundationInstance.iAudioWaveFormatExCapture.Format.nSamplesPerSec / 100) * vReferenceTimeToSeconds) / vMediaFoundationInstance.iAudioWaveFormatExCapture.Format.nSamplesPerSec;
			AVDebugWriteLine("Audio sample duration: " << defaultAudioTimeDuration);

			//Write media in loop while allowed
			while (vMediaFoundationInstance.vMediaWriteLoopAllowed)
			{
				try
				{
					//Get audio data
					CaptureDataAudio dataAudio = GetAudioData(previousAudioTimeCapture);

					//Check audio data
					if (dataAudio.Status == CaptureStatus::Success && !dataAudio.Duplicate)
					{
						//Get media sample start time
						LARGE_INTEGER qpcTimeCurrent;
						QueryPerformanceCounter(&qpcTimeCurrent);
						LONGLONG mediaTimeStart = QpcToReferenceTime(qpcTimeCurrent.QuadPart) - vMediaFoundationInstance.vMediaTimeStartReferenceTime;
						//LONGLONG mediaTimeStart = QpcToReferenceTime(dataAudio.AudioCaptureTime) - vMediaFoundationInstance.vMediaTimeStartReferenceTime;

						//Update capture times
						previousAudioTimeCapture = dataAudio.AudioCaptureTime;

						//Write media bytes to sink
						//AVDebugWriteLine("Audio write details: " << mediaTimeStart << " / " << dataAudio.AudioCaptureTime << " / " << dataAudio.AudioDuration << " / " << dataAudio.Silent << " / " << dataAudio.DataDiscontinuity << " / " << dataAudio.TimestampError << " / " << dataAudio.Duplicate);
						WriteMediaDataBytes(dataAudio.AudioBytes, true, dataAudio.DataDiscontinuity || dataAudio.TimestampError, vMediaFoundationInstance.vOutAudioStreamIndex, mediaTimeStart, dataAudio.AudioDuration);
						//std::thread threadWriteSample(WriteMediaDataBytes, dataAudio.AudioBytes, true, dataAudio.DataDiscontinuity || dataAudio.TimestampError, vMediaFoundationInstance.vOutAudioStreamIndex, mediaTimeStart, dataAudio.AudioDuration);
						//threadWriteSample.detach();
					}
					else
					{
						//Delay audio capture
						//AVDebugWriteLine("Empty or duplicate audio capture, delaying write.");
						AVHighResDelay(0.1F);
					}
				}
				catch (...) {}
			}
		}
		catch (...) {}

		//Reset thread variables
		vMediaFoundationInstance.vMediaWriteLoopFinishedAudio = true;
	}
}
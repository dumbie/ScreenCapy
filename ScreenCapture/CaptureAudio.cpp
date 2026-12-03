#pragma once
#include "pch.h"
#include "CaptureVariables.h"

namespace
{
	CaptureDataAudio GetAudioData(LONGLONG previousAudioCaptureTime)
	{
		CaptureDataAudio dataAudio{};
		try
		{
			//Get audio buffer
			DWORD mediaFlags;
			UINT32 mediaFramesRead;
			BYTE* mediaBuffer;
			UINT64 devicePosition;
			UINT64 qpcPosition;
			hResult = vMediaFoundationInstance.iAudioClientCapture->GetBuffer(&mediaBuffer, &mediaFramesRead, &mediaFlags, &devicePosition, &qpcPosition);
			if (FAILED(hResult))
			{
				//AVDebugWriteLine("Failed to get audio buffer.");
				return dataAudio;
			}

			//Release audio buffer
			hResult = vMediaFoundationInstance.iAudioClientCapture->ReleaseBuffer(mediaFramesRead);
			if (FAILED(hResult))
			{
				//AVDebugWriteLine("Failed to release audio buffer.");
				return dataAudio;
			}

			//Check if audio frames are read
			if (mediaFramesRead == 0)
			{
				//AVDebugWriteLine("No audio frames read, no rendering needed.");
				return dataAudio;
			}

			//Set audio capture time
			dataAudio.AudioCaptureTime = qpcPosition;

			//Check duplicate audio capture time
			if (previousAudioCaptureTime > 0 && dataAudio.AudioCaptureTime <= previousAudioCaptureTime)
			{
				//AVDebugWriteLine("Audio capture duplicate, no rendering needed.");
				dataAudio.Status = CaptureStatus::Success;
				dataAudio.Duplicate = true;
				return dataAudio;
			}

			//Check if audio needs to be silenced
			if (mediaFlags & AUDCLNT_BUFFERFLAGS_SILENT)
			{
				//AVDebugWriteLine("AUDCLNT_BUFFERFLAGS_SILENT");
				dataAudio.Silent = true;
			}

			//Check for audio data discontinuity
			if (mediaFlags & AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY)
			{
				//AVDebugWriteLine("AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY");
				dataAudio.DataDiscontinuity = true;
			}

			//Check for audio timestamp error
			if (mediaFlags & AUDCLNT_BUFFERFLAGS_TIMESTAMP_ERROR)
			{
				//AVDebugWriteLine("AUDCLNT_BUFFERFLAGS_TIMESTAMP_ERROR");
				dataAudio.TimestampError = true;
			}

			//Check media frames read
			if (mediaFramesRead > 0)
			{
				//Calculate audio duration
				dataAudio.AudioDuration = (mediaFramesRead * vReferenceTimeToSeconds) / vMediaFoundationInstance.iAudioWaveFormatExCapture.Format.nSamplesPerSec;

				//Calculate audio size
				dataAudio.AudioBytesSize = mediaFramesRead * vMediaFoundationInstance.iAudioWaveFormatExCapture.Format.nBlockAlign;

				//Resize bytes array
				dataAudio.AudioBytes.resize(dataAudio.AudioBytesSize);

				//Check if audio is silent
				if (dataAudio.Silent)
				{
					//Fill bytes with silence
					memset(dataAudio.AudioBytes.data(), 0, dataAudio.AudioBytesSize);
				}
				else
				{
					//Copy buffer to bytes
					memcpy(dataAudio.AudioBytes.data(), mediaBuffer, dataAudio.AudioBytesSize);
				}

				//Update capture status
				dataAudio.Status = CaptureStatus::Success;
			}

			//Return result
			//AVDebugWriteLine("Capture audio details: " << dataAudio.AudioCaptureTime << "/" << dataAudio.AudioDuration << "/" << dataAudio.AudioBytesSize << "/" << dataAudio.Duplicate << "/" << dataAudio.Silent << "/" << dataAudio.DataDiscontinuity << "/" << dataAudio.TimestampError);
			return dataAudio;
		}
		catch (...)
		{
			//Return result
			AVDebugWriteLine("GetAudioData failed (Exception)");
			dataAudio.Status = CaptureStatus::Failed;
			return dataAudio;
		}
	}
}
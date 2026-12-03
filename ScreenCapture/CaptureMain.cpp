#pragma once
#include "pch.h"
#include "CaptureVariables.h"
#include "CaptureInitialize.cpp"
#include "CaptureImage.cpp"
#include "CaptureVideoStart.cpp"
#include "CaptureVideoStop.cpp"

namespace
{
	extern "C"
	{
		__declspec(dllexport) CaptureResult CaptureInitialize(CaptureSettings captureSettings, BOOL forceInitialize)
		{
			try
			{
				return CaptureInitializeCode(captureSettings, forceInitialize);
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed initializing capture (Exception)");
			}
		}

		__declspec(dllexport) CaptureDetails CaptureGetDetails()
		{
			return vCaptureDetails;
		}

		__declspec(dllexport) CaptureSettings CaptureGetSettings()
		{
			return vCaptureSettings;
		}

		__declspec(dllexport) CaptureResult CaptureUpdateSettings(CaptureSettings captureSettings)
		{
			try
			{
				//Check if initialized
				if (!vCaptureInstance.vInstanceInitialized)
				{
					return CaptureResult(CaptureStatus::Failed, 0, L"Capture is not initialized");
				}

				//Update capture settings
				vCaptureSettings = captureSettings;

				//Set shader variables
				return SetShaderVariables();
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed updating capture settings (Exception)");
			}
		}

		__declspec(dllexport) CaptureResult CaptureReset()
		{
			try
			{
				return ResetVariablesAll();
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed resetting capture (Exception)");
			}
		}

		__declspec(dllexport) BYTE* CaptureScreenBytes()
		{
			try
			{
				//Clear screen bytes cache
				vCaptureInstance.vCaptureDataScreenCache.ScreenBytes.clear();

				//Update screen bytes cache
				vCaptureInstance.vCaptureDataScreenCache = GetScreenData(0, true);

				//Return screen bytes
				return vCaptureInstance.vCaptureDataScreenCache.ScreenBytes.data();
			}
			catch (...)
			{
				return NULL;
			}
		}

		__declspec(dllexport) CaptureResult CaptureImage(const WCHAR* filePath, UINT imageQuality, ImageFormats imageFormat)
		{
			try
			{
				return CaptureImageCode(filePath, imageQuality, imageFormat);
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed capturing image (Exception)");
			}
		}

		__declspec(dllexport) CaptureResult CaptureVideoStart(const WCHAR* filePath, MediaSettings mediaSettings)
		{
			try
			{
				return CaptureVideoStartCode(filePath, mediaSettings);
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed starting video capture (Exception)");
			}
		}

		__declspec(dllexport) CaptureResult CaptureVideoStop()
		{
			try
			{
				return CaptureVideoStopCode();
			}
			catch (...)
			{
				return CaptureResult(CaptureStatus::Failed, 0, L"Failed stopping video capture (Exception)");
			}
		}

		__declspec(dllexport) BOOL CaptureVideoIsRecording()
		{
			return vMediaFoundationInstance.vMediaCapturing;
		}

		__declspec(dllexport) void CaptureEventVideoCaptureStopped(CaptureEvent captureEvent)
		{
			vCaptureEventVideoCaptureStopped = captureEvent;
		}

		__declspec(dllexport) void CaptureEventDeviceChangeDetected(CaptureEvent captureEvent)
		{
			vCaptureEventDeviceChangeDetected = captureEvent;
		}
	}
};
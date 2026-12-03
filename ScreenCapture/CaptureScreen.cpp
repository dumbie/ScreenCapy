#pragma once
#include "pch.h"
#include "CaptureVariables.h"
#include "CaptureReset.cpp"
#include "CaptureTexture.cpp"
#include "CaptureRender.cpp"

namespace
{
	CaptureDataScreen GetScreenData(LONGLONG previousScreenCaptureTime, BOOL includeBytes)
	{
		CaptureDataScreen dataScreen{};
		AVFinally(
			{
				//Release resources
				DirectXResetVariablesLoop();
			});
		try
		{
			//Get frame from capture pool
			auto frame = vWgcInstance.vGraphicsCaptureFramePool.TryGetNextFrame();

			//Check if screen capture failed
			if (frame == NULL)
			{
				dataScreen.Status = CaptureStatus::Failed;
				dataScreen.Message = L"Frame is empty skipping convert";
				return dataScreen;
			}

			//Set screen capture time
			dataScreen.ScreenCaptureTime = frame.SystemRelativeTime().count();

			//Set screen capture duration
			if (previousScreenCaptureTime > 0)
			{
				dataScreen.ScreenDuration = dataScreen.ScreenCaptureTime - previousScreenCaptureTime;
			}

			//Check duplicate screen capture time
			if (previousScreenCaptureTime > 0 && dataScreen.ScreenCaptureTime <= previousScreenCaptureTime)
			{
				//AVDebugWriteLine("Screen capture duplicate, no rendering needed.");
				dataScreen.Status = CaptureStatus::Success;
				dataScreen.Duplicate = true;
				return dataScreen;
			}

			//Convert frame capture to texture
			auto access = frame.Surface().as<Windows::Graphics::DirectX::Direct3D11::IDirect3DDxgiInterfaceAccess>();
			hResult = access->GetInterface(winrt::guid_of<ID3D11Texture2D>(), (void**)&vDirectXInstance.iD3D11Texture2D0ScreenCapture);
			if (FAILED(hResult))
			{
				dataScreen.Status = CaptureStatus::Failed;
				dataScreen.ResultCode = hResult;
				dataScreen.Message = L"Failed converting frame capture to texture";
				return dataScreen;
			}

			//Draw screen capture texture
			capResult = RenderDrawTexture2D(vDirectXInstance.iD3D11Texture2D0ScreenCapture, VertexVerticesCountScreen);
			if (capResult.Status != CaptureStatus::Success)
			{
				dataScreen.Status = capResult.Status;
				dataScreen.ResultCode = capResult.ResultCode;
				dataScreen.Message = capResult.Message;
				return dataScreen;
			}

			//Convert frame capture to bytes
			if (includeBytes)
			{
				//Convert to cpu read texture
				capResult = Texture2DConvertToCpuRead(vDirectXInstance.iD3D11Texture2D0RenderTargetViewPassOutput1);
				if (capResult.Status != CaptureStatus::Success)
				{
					dataScreen.Status = capResult.Status;
					dataScreen.ResultCode = capResult.ResultCode;
					dataScreen.Message = capResult.Message;
					return dataScreen;
				}

				//Convert texture to screen bytes
				dataScreen.ScreenBytesSize = vCaptureDetails.MediaTotalByteSize;
				dataScreen.ScreenBytes = Texture2DConvertToScreenBytes(vDirectXInstance.iD3D11Texture2D0CpuRead);
			}

			//Return result
			dataScreen.Status = CaptureStatus::Success;
			//AVDebugWriteLine("Capture screen details: " << dataScreen.ScreenCaptureTime << "/" << dataScreen.ScreenDuration << "/" << dataScreen.ScreenBytesSize << "/" << dataScreen.Duplicate);
			return dataScreen;
		}
		catch (...)
		{
			//Return result
			AVDebugWriteLine("GetScreenData failed (Exception)");
			dataScreen.Status = CaptureStatus::Failed;
			return dataScreen;
		}
	}
}
#pragma once
#include "pch.h"

namespace
{
	//Enumerators
	enum class CaptureStatus
	{
		Unknown = 0,
		Success = 1,
		Failed = 2,
		Busy = 3
	};

	enum class CaptureTypes
	{
		Unknown = 0,
		Failed = 1,
		Image = 2,
		Video = 3
	};

	enum class ImageFormats
	{
		JXR = 0,
		JPG = 1,
		PNG = 2,
		BMP = 3,
		TIF = 4,
		HEIF = 5
	};

	enum class VideoRateControls
	{
		VBR = 0,
		CBR = 1
	};

	enum class VideoFormats
	{
		H264 = 0,
		HEVC = 1,
		AV1 = 2
	};

	enum class AudioFormats
	{
		AAC = 0,
		MP3 = 1,
		FLAC = 2
	};

	enum class TextureFilters
	{
		Nearest = 0,
		Bilinear = 1
	};

	//Structures
	struct MediaSettings
	{
		AudioFormats AudioFormat = AudioFormats::AAC;
		UINT AudioChannels = 2;
		UINT AudioBitRate = 192;
		UINT AudioBitDepth = 16;
		UINT AudioSampleRate = 48000;
		VideoFormats VideoFormat = VideoFormats::H264;
		VideoRateControls VideoRateControl = VideoRateControls::VBR;
		UINT VideoBitRate = 40000;
		UINT VideoFrameRate = 60;
		FLOAT VideoGopMultiplier = 3.00F;
	};

	struct CaptureSettings
	{
		CaptureTypes CaptureType = CaptureTypes::Image;
		UINT MonitorId = 0;
		UINT MaxPixelDimension = 0;
		BOOL SoundEffect = true;
		BOOL DrawBorder = false;
		BOOL DrawMouseCursor = true;
		BOOL HDRtoSDR = false;
		FLOAT HDRPaperWhite = 90.0F;
		FLOAT HDRBrightness = 2.0F;
		FLOAT Saturation = 1.0F;
		FLOAT RedChannel = 1.0F;
		FLOAT GreenChannel = 1.0F;
		FLOAT BlueChannel = 1.0F;
		FLOAT Brightness = 1.0F;
		FLOAT Contrast = 0.0F;
		FLOAT Gamma = 1.0F;
		FLOAT Blur = 0.0F;
		FLOAT Sharpness = 0.0F;
		TextureFilters TextureFilter = TextureFilters::Bilinear;
	};

	struct CaptureDetails
	{
		UINT OriginalWidth;
		UINT OriginalHeight;
		UINT OriginalRefreshRate;
		UINT MediaWidth;
		UINT MediaHeight;
		UINT MediaRowCount;
		UINT MediaRowByteSize;
		UINT MediaPixelByteSize;
		UINT MediaTotalByteSize;
		BOOL HDREnabled;
		BOOL HDRtoSDR;
		FLOAT SDRWhiteLevel;
	};

	struct ShaderVariables
	{
		int TextureFilter;
		int TextureFormat;
		BOOL HDRtoSDR;
		FLOAT HDRPaperWhite;
		FLOAT HDRBrightness;
		FLOAT SDRWhiteLevel;
		FLOAT Saturation;
		FLOAT RedChannel;
		FLOAT GreenChannel;
		FLOAT BlueChannel;
		FLOAT Brightness;
		FLOAT Contrast;
		FLOAT Gamma;
		FLOAT Blur;
		FLOAT Sharpness;
		FLOAT Unused1;
	};

	struct WgcInstance
	{
		//Frame
		winrt::Windows::Graphics::SizeInt32 vFrameSizeCurrent = { 0 ,0 };
		winrt::Windows::Graphics::DirectX::DirectXPixelFormat vFramePixelFormat = winrt::Windows::Graphics::DirectX::DirectXPixelFormat::Unknown;

		//Direct3D
		winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice vGraphicsD3D11Device = NULL;

		//Capture
		winrt::Windows::Graphics::Capture::GraphicsCaptureItem vGraphicsCaptureItem = NULL;
		winrt::Windows::Graphics::Capture::GraphicsCaptureSession vGraphicsCaptureSession = NULL;
		winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool vGraphicsCaptureFramePool = NULL;
	};

	struct DirectXInstance
	{
		//Information
		DXGI_OUTPUT_DESC1 iDxgiOutputDescription1;

		//Texture
		BOOL TextureResizing;
		UINT TextureWidthCapture;
		UINT TextureHeightCapture;
		DXGI_FORMAT TextureFormatCapture;
		UINT TextureWidthOutput;
		UINT TextureHeightOutput;
		DXGI_FORMAT TextureFormatOutput;

		//Direct3D
		CComPtr<IDXGIDevice4> iDxgiDevice4;
		CComPtr<IDXGIAdapter4> iDxgiAdapter4;
		CComPtr<IDXGIFactory7> iDxgiFactory7;
		CComPtr<IDXGIOutput6> iDxgiOutput6;
		CComPtr<ID3D11Device5> iD3D11Device5;
		CComPtr<ID3D11Multithread> iD3D11Multithread0;
		CComPtr<ID3D11DeviceContext4> iD3D11DeviceContext4;

		//States
		CComPtr<ID3D11SamplerState> iD3D11SamplerStatePoint;
		CComPtr<ID3D11SamplerState> iD3D11SamplerStateLinear;

		//Views
		D3D11_VIEWPORT iD3D11ViewPortFull;
		D3D11_VIEWPORT iD3D11ViewPortHalf;
		CComPtr<ID3D11InputLayout> iD3D11InputLayout0;
		CComPtr<ID3D11RenderTargetView> iD3D11RenderTargetView0PassCapture1;
		CComPtr<ID3D11RenderTargetView> iD3D11RenderTargetView0PassCapture2;
		CComPtr<ID3D11RenderTargetView> iD3D11RenderTargetView0PassOutput1;
		CComPtr<ID3D11RenderTargetView> iD3D11RenderTargetView0PassOutput2;
		CComPtr<ID3D11ShaderResourceView> iD3D11ShaderResourceView0PassCapture1;
		CComPtr<ID3D11ShaderResourceView> iD3D11ShaderResourceView0PassCapture2;
		CComPtr<ID3D11ShaderResourceView> iD3D11ShaderResourceView0PassOutput1;

		//Shaders
		CComPtr<ID3D11Buffer> iD3D11BufferVertex0;
		CComPtr<ID3D11Buffer> iD3D11BufferPixel0;
		CComPtr<ID3DBlob> iD3DBlobShaderVertex0;
		CComPtr<ID3DBlob> iD3DBlobShaderPixel0PassCapture1;
		CComPtr<ID3DBlob> iD3DBlobShaderPixel0PassCapture2;
		CComPtr<ID3DBlob> iD3DBlobShaderPixel0PassOutput1;
		CComPtr<ID3DBlob> iD3DBlobShaderPixel0PassOutput2;
		CComPtr<ID3D11PixelShader> iD3D11ShaderPixel0PassCapture1;
		CComPtr<ID3D11PixelShader> iD3D11ShaderPixel0PassCapture2;
		CComPtr<ID3D11PixelShader> iD3D11ShaderPixel0PassOutput1;
		CComPtr<ID3D11PixelShader> iD3D11ShaderPixel0PassOutput2;
		CComPtr<ID3D11VertexShader> iD3D11ShaderVertex0;

		//Textures
		CComPtr<ID3D11Texture2D> iD3D11Texture2D0CpuRead;
		CComPtr<ID3D11Texture2D> iD3D11Texture2D0ScreenCapture;
		CComPtr<ID3D11Texture2D> iD3D11Texture2D0RenderTargetViewPassCapture1;
		CComPtr<ID3D11Texture2D> iD3D11Texture2D0RenderTargetViewPassCapture2;
		CComPtr<ID3D11Texture2D> iD3D11Texture2D0RenderTargetViewPassOutput1;
	};

	struct BitmapImageInstance
	{
		//Bitmap image
		WICPixelFormatGUID iWicPixelFormatGuidSource = GUID_WICPixelFormatDontCare;
		WICPixelFormatGUID iWicPixelFormatGuidJpeg = GUID_WICPixelFormat24bppBGR;
		CComPtr<IPropertyBag2> iPropertyBag2;
		CComPtr<IWICImagingFactory> iWICImagingFactory;
		CComPtr<IWICStream> iWICStream;
		CComPtr<IWICBitmapEncoder> iWICBitmapEncoder;
		CComPtr<IWICBitmapFrameEncode> iWICBitmapFrameEncode;
		CComPtr<IWICMetadataQueryWriter> iWICMetadataQueryWriter;
		CComPtr<IWICFormatConverter> iWICFormatConverter;
		CComPtr<IWICBitmap> iWICBitmap;
	};

	struct MediaFoundationInstance
	{
		//Media foundation
		CComPtr<IMFByteStream> imfByteStream;
		CComPtr<IMFMediaSink> imfMediaSink;
		CComPtr<IMFSinkWriterEx> imfSinkWriter;
		CComPtr<IMFDXGIDeviceManager> imfDXGIDeviceManager;
		BOOL vMediaCapturing;
		BOOL vMediaWriteLoopAllowed;
		BOOL vMediaWriteLoopFinishedScreen;
		BOOL vMediaWriteLoopFinishedAudio;
		DWORD vImfSinkWriterIndex;
		DWORD vOutVideoStreamIndex;
		DWORD vOutAudioStreamIndex;
		LONGLONG vMediaTimeStartQpc;
		LONGLONG vMediaTimeFrequencyQpc;
		LONGLONG vMediaTimeStartReferenceTime;

		//Device audio
		CComPtr<IMMDevice> iDevice;
		CComPtr<IAudioClient3> iAudioDeviceCapture;
		CComPtr<IAudioClient3> iAudioDeviceRender;
		CComPtr<IAudioCaptureClient> iAudioClientCapture;
		CComPtr<IAudioRenderClient> iAudioClientRender;
		WAVEFORMATEXTENSIBLE iAudioWaveFormatExCapture;
		CComHeapPtr<WAVEFORMATEXTENSIBLE> iAudioWaveFormatExRender;
	};

	struct VertexVertice
	{
		DirectX::XMFLOAT3 Position;
		DirectX::XMFLOAT2 TexCoord;
	};

	struct CaptureDataScreen
	{
		//Status
		CaptureStatus Status;
		std::wstring Message;
		LONG ResultCode;
		BOOL Duplicate;

		//Timing
		LONGLONG ScreenCaptureTime;
		LONGLONG ScreenDuration;

		//Bytes
		UINT ScreenBytesSize;
		std::vector<BYTE> ScreenBytes;
	};

	struct CaptureDataAudio
	{
		//Status
		CaptureStatus Status;
		std::wstring Message;
		LONG ResultCode;
		BOOL Duplicate;
		BOOL Silent;
		BOOL TimestampError;
		BOOL DataDiscontinuity;

		//Timing
		LONGLONG AudioCaptureTime;
		LONGLONG AudioDuration;

		//Bytes
		UINT AudioBytesSize;
		std::vector<BYTE> AudioBytes;
	};

	struct CaptureInstance
	{
		//Status
		BOOL vInstanceInitialized;
		BOOL vInstanceInitializing;
		BOOL vCaptureStatusLoopAllowed;
		BOOL vCaptureStatusLoopFinished;

		//Bytes
		CaptureDataScreen vCaptureDataScreenCache;
	};

	struct CaptureResult
	{
		//Status
		CaptureStatus Status;

		//Result Code
		LONG ResultCode;

		//Message
		wchar_t Message[1024]{};

		//Functions
		CaptureResult() = default;
		CaptureResult(CaptureStatus setStatus, LONG setResultCode, std::wstring setMessage)
		{
			//Set capture status
			Status = setStatus;

			//Set result code
			ResultCode = setResultCode;

			//Copy wstring to char array
			if (setMessage.length() > 0)
			{
				wcsncpy_s(Message, 1024, setMessage.c_str(), _TRUNCATE);
			}
		}
	};
};
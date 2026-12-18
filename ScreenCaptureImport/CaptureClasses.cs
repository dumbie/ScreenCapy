using System.Runtime.InteropServices;

namespace ScreenCaptureImport
{
    //Enumerators
    public enum CaptureTypes : int
    {
        Unknown = 0,
        Failed = 1,
        Image = 2,
        Video = 3
    }

    public enum CaptureStatus : int
    {
        Unknown = 0,
        Success = 1,
        Failed = 2,
        Busy = 3
    }

    public enum ImageFormats : int
    {
        JXR = 0,
        JPG = 1,
        PNG = 2,
        BMP = 3,
        TIF = 4,
        HEIF = 5
    }

    public enum VideoRateControls : int
    {
        VBR = 0,
        CBR = 1
    }

    public enum VideoFormats : int
    {
        H264 = 0,
        HEVC = 1,
        AV1 = 2
    }

    public enum AudioFormats : int
    {
        AAC = 0,
        MP3 = 1,
        FLAC = 2
    }

    //Structures
    public struct MediaSettings
    {
        public MediaSettings() { }
        public AudioFormats AudioFormat { get; set; } = AudioFormats.AAC;
        public int AudioChannels { get; set; } = 2;
        public int AudioBitRate { get; set; } = 192;
        public int AudioBitDepth { get; set; } = 16;
        public int AudioSampleRate { get; set; } = 48000;
        public VideoFormats VideoFormat { get; set; } = VideoFormats.H264;
        public VideoRateControls VideoRateControl { get; set; } = VideoRateControls.VBR;
        public int VideoBitRate { get; set; } = 40000;
        public int VideoFrameRate { get; set; } = 60;
        public float VideoGopMultiplier { get; set; } = 3.00F;
    };

    public struct CaptureSettings
    {
        public CaptureSettings() { }
        public CaptureTypes CaptureType { get; set; } = CaptureTypes.Image;
        public int MonitorId { get; set; } = 0;
        public int MaxPixelDimension { get; set; } = 0;
        public bool SoundEffect { get; set; } = true;
        public bool DrawBorder { get; set; } = false;
        public bool DrawMouseCursor { get; set; } = true;
        public bool HDRtoSDR { get; set; } = false;
        public float HDRPaperWhite { get; set; } = 90.0F;
        public float HDRBrightness { get; set; } = 2.0F;
        public float Saturation { get; set; } = 1.0F;
        public float RedChannel { get; set; } = 1.0F;
        public float GreenChannel { get; set; } = 1.0F;
        public float BlueChannel { get; set; } = 1.0F;
        public float Brightness { get; set; } = 1.0F;
        public float Contrast { get; set; } = 0.0F;
        public float Gamma { get; set; } = 1.0F;
        public float Blur { get; set; } = 0.0F;
        public float Sharpness { get; set; } = 0.0F;
    }

    public struct CaptureDetails
    {
        public int OriginalWidth { get; set; }
        public int OriginalHeight { get; set; }
        public int OriginalRefreshRate { get; set; }
        public int MediaWidth { get; set; }
        public int MediaHeight { get; set; }
        public int MediaRowCount { get; set; }
        public int MediaRowByteSize { get; set; }
        public int MediaPixelByteSize { get; set; }
        public int MediaTotalByteSize { get; set; }
        public bool HDREnabled { get; set; }
        public bool HDRtoSDR { get; set; }
        public float SDRWhiteLevel { get; set; }
    }

    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    public struct CaptureResult
    {
        public CaptureStatus Status;
        public int ResultCode;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 1024)]
        public string Message;
    }
}
using System.Diagnostics;

namespace ScreenCapture
{
    public partial class CaptureScreen
    {
        public static async void CaptureEventDeviceChangeDetected()
        {
            try
            {
                Debug.WriteLine("Device change event triggered, stopping capture and closing application.");
                await AppExit.Exit();
            }
            catch { }
        }
    }
}
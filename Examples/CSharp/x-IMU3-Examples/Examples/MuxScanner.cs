namespace Ximu3Examples
{
    class MuxScanner
    {
        public MuxScanner()
        {
            // Search for connection
            var usbDevices = Ximu3.PortScanner.ScanFilter(Ximu3.CApi.XIMU3_PortType.XIMU3_PortTypeUsb);

            System.Threading.Thread.Sleep(1000); // wait for OS to release port

            if (usbDevices.Length == 0)
            {
                Console.WriteLine("No USB connections available");
                return;
            }

            Console.WriteLine("Found " + usbDevices[0].ToString());

            // Open connection
            var usbConnection = new Ximu3.Connection(Ximu3.ConnectionConfig.From(usbDevices[0])!);

            var result = usbConnection.Open();

            if (result != Ximu3.CApi.XIMU3_Result.XIMU3_ResultOk)
            {
                Console.WriteLine("Unable to open " + usbConnection.GetConfig() + ": " + Ximu3.Helpers.ToString(Ximu3.CApi.XIMU3_result_to_string(result)));
                return;
            }

            // Mux scanner (blocking)
            var muxDevices = Ximu3.MuxScanner.Scan(usbConnection);

            PrintDevices(muxDevices);

            // Mux scanner (non-blocking)
            using var muxScanner = new Ximu3.MuxScanner(usbConnection);

            muxScanner.AddCallback(Callback);

            System.Threading.Thread.Sleep(60000);

            // Close connection
            usbConnection.Close();
        }

        private static void Callback(Ximu3.Device[] devices)
        {
            PrintDevices(devices);
        }

        private static void PrintDevices(Ximu3.Device[] devices)
        {
            Console.WriteLine(devices.Length + " device(s) found");

            foreach (var device in devices)
            {
                Console.WriteLine(
                    Ximu3.Helpers.ToString(device.wrapped.device_name) + " (" +
                    Ximu3.Helpers.ToString(device.wrapped.model) + " " +
                    Ximu3.Helpers.ToString(device.wrapped.serial_number) + ", " +
                    Ximu3.ConnectionConfig.From(device) + ")"
                );
                // Console.WriteLine(device.ToString()); // alternative to above
            }
        }
    }
}

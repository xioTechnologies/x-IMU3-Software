namespace Ximu3Examples
{
    class Ping
    {
        public Ping()
        {
            // Search for connection
            var devices = Ximu3.PortScanner.ScanFilter(Ximu3.CApi.XIMU3_PortType.XIMU3_PortTypeUsb);

            System.Threading.Thread.Sleep(1000); // wait for OS to release port

            if (devices.Length == 0)
            {
                Console.WriteLine("No USB connections available");
                return;
            }

            Console.WriteLine("Found " + devices[0].ToString());

            // Open connection
            var connection = new Ximu3.Connection(Ximu3.ConnectionConfig.From(devices[0])!);

            var result = connection.Open();

            if (result != Ximu3.CApi.XIMU3_Result.XIMU3_ResultOk)
            {
                Console.WriteLine("Unable to open " + connection.GetConfig() + ": " + Ximu3.Helpers.ToString(Ximu3.CApi.XIMU3_result_to_string(result)));
                return;
            }

            // Ping (blocking)
            var response = connection.Ping();

            PrintResponse(response);

            // Ping (non-blocking)
            connection.PingAsync(Callback);

            System.Threading.Thread.Sleep(3000);

            // Close connection
            connection.Close();
        }

        private static void Callback(Ximu3.CApi.XIMU3_PingResponse? response)
        {
            PrintResponse(response);
        }

        private static void PrintResponse(Ximu3.CApi.XIMU3_PingResponse? response)
        {
            if (response == null)
            {
                Console.WriteLine("No response");
                return;
            }

            Console.WriteLine(
                Ximu3.Helpers.ToString(response.Value.device_name) + " (" +
                Ximu3.Helpers.ToString(response.Value.model) + " " +
                Ximu3.Helpers.ToString(response.Value.serial_number) + ", " +
                Ximu3.Helpers.ToString(response.Value.interface_) + ")"
            );
            // Console.WriteLine(Ximu3.Helpers.ToString(Ximu3.CApi.XIMU3_ping_response_to_string(response.Value))); // alternative to above
        }
    }
}

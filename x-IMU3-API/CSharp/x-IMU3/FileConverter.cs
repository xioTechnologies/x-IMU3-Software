using System;
using System.Runtime.InteropServices;

namespace Ximu3
{
    public class FileConverter(string destination, string name, string[] filePaths) : IDisposable
    {
        ~FileConverter() => Dispose();

        public void Dispose()
        {
            if (wrapped != IntPtr.Zero)
            {
                CApi.XIMU3_file_converter_free(wrapped);

                wrapped = IntPtr.Zero;
            }

            GC.SuppressFinalize(this);
        }

        public CApi.XIMU3_Result GetResult()
        {
            return CApi.XIMU3_file_converter_get_result(wrapped);
        }

        public CApi.XIMU3_FileConverterProgress GetProgress()
        {
            return CApi.XIMU3_file_converter_get_progress(wrapped);
        }

        public static CApi.XIMU3_Result Convert(string destination, string name, string[] filePaths)
        {
            return CApi.XIMU3_file_converter_convert(
                Helpers.ToPointer(destination),
                Helpers.ToPointer(name),
                Marshal.UnsafeAddrOfPinnedArrayElement(Helpers.ToPointers(filePaths), 0),
                (UInt32)filePaths.Length
            );
        }

        private IntPtr wrapped = CApi.XIMU3_file_converter_new(
            Helpers.ToPointer(destination),
            Helpers.ToPointer(name),
            Marshal.UnsafeAddrOfPinnedArrayElement(Helpers.ToPointers(filePaths), 0),
            (UInt32)filePaths.Length
        );
    }
}

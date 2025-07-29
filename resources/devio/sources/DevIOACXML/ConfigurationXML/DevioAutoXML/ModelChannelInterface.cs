using System;
using System.Runtime.InteropServices;

namespace DevioAutoXML
{
    class ModelChannelInterface
    {
        public ModelChannelInterface(s_DEVIO_CHANNEL_INTERFACE sDevio)
        {
            unsafe
            {
                exe = Marshal.PtrToStringAnsi((IntPtr)sDevio.aucDirFile);
                type = sDevio.usType;
            }
        }

        public string exe { get; set; }
        public UInt16 type { get; set; }
    }
}

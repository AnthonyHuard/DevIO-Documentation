using System;
using System.Runtime.InteropServices;

namespace DevioAutoXML
{
    class ModelEquipmentInterface
    {
        public ModelEquipmentInterface(s_DEVIO_EQUIPMENT_INTERFACE sDevio)
        {
            unsafe
            {
                exe = Marshal.PtrToStringAnsi((IntPtr)sDevio.aucDirFile);
                arguments = Marshal.PtrToStringAnsi((IntPtr)sDevio.aucArguments);
            }
        }

        public string exe { get; private set; }
        public string arguments { get; private set; }
    }
}

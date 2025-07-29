using System;
using System.Runtime.InteropServices;

namespace DevioAutoXML
{
    public class ModelEquipment
    {
        public ModelEquipment(s_DEVIO_EQUIPMENT sDevio)
        {
            unsafe
            {
                mnemonic = Marshal.PtrToStringAnsi((IntPtr)sDevio.sHeader.aucName);
                interfaceNumber = sDevio.usEquipmentInterfaceNumber;
                parameters = Marshal.PtrToStringAnsi((IntPtr)sDevio.aucParameters);

                channels = new int[(int)DevioConst.MAX_CALL_OUTGOING];
                for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    channels[i] = sDevio.ausChannelNumber[i];

            }
        }

        public string mnemonic { get; set; }
        public int interfaceNumber { get; set; }
        public int[] channels { get; set; }
        public string parameters { get; set; }
    }
}

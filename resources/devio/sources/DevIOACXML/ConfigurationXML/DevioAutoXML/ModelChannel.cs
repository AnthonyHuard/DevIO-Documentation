using System;

namespace DevioAutoXML
{
    class ModelChannel
    {
        public ModelChannel(s_DEVIO_CHANNEL sDevio)
        {
            unsafe
            {
                interfaceNumber = sDevio.usChannelInterfaceNumber;
            }
        }
        
        public int interfaceNumber { get; set; }
    }
}

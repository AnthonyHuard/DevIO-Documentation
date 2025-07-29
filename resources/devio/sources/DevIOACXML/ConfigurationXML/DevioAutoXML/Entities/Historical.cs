using System;

namespace DevioAutoXML.Entities
{
	public class Historical
	{
	    public Historical()
		{
		}

        public string Id { get; set; }
        public string Mnemonic { get; set; }
        public string Address { get; set; }
        public string Model { get; set; }
        public string IEquipment { get; set; }
        public string User { get; set; }
        public string Password { get; set; }
        public string Tool { get; set; }
        public string PathFile { get; set; }
        public string CallPSTN { get; set; }
        public string CallIP { get; set; }
        public string CallPort { get; set; }
        public string CallClientServer { get; set; }
        public string CallRAS { get; set; }
        public string CallNULL { get; set; }
        public bool Transformation { get; set; }
        public string Conversion { get; set; }
        public string PathBase { get; set; }
        public string PathModels { get; set; }
        public string PathXML { get; set; }
        public string FileUnicity { get; set; }
    }
}


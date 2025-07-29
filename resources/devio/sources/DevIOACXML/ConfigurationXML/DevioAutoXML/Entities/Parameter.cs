using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace DevioAutoXML.Entities
{
    public class Parameter
    {
	    public Parameter()
		{
		}

        public Guid Id { get; set; }
        public string Mnemonic { get; set; }
        public string Address { get; set; }
        public string Model { get; set; }
        public string IEquipment { get; set; }
        public string User { get; set; }
        public string Password { get; set; }
        public string Tool { get; set; }
        public string PathFile { get; set; }
        public string CallAddress1 { get; set; }
        public string CallAddress2 { get; set; }
        public string CallAddress3 { get; set; }
        public string CallAddress4 { get; set; }
        public string CallAddress5 { get; set; }
        public string CallAddress6 { get; set; }
        public string CallAddress7 { get; set; }
        public string CallAddress8 { get; set; }
        public string CallAddress9 { get; set; }
        public string CallAddress10 { get; set; }
        public string CallAddress11 { get; set; }
        public string CallAddress12 { get; set; }
        public string CallAddress13 { get; set; }
        public string CallAddress14 { get; set; }
        public string CallAddress15 { get; set; }
        public string CallAddress16 { get; set; }
        public bool Transformation { get; set; }
        public string Conversion { get; set; }
        public string PathBase { get; set; }
        public string PathModels { get; set; }
        public string PathXML { get; set; }
        public string FileUnicity { get; set; }
    }
}

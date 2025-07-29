using System.Data.Entity.ModelConfiguration;
using DevioAutoXML.Entities;

namespace DevioAutoXML.Mapping
{
    public class ParameterMap : EntityTypeConfiguration<Parameter>
    {
        public ParameterMap()
        {
            // Primary Key
            this.HasKey(t => t.Id);

            // Table & Column Mappings
            this.ToTable("Parameter");
            this.Property(t => t.Id).IsRequired();
            this.Property(t => t.Mnemonic).IsRequired().HasMaxLength((int)DevioConst.LEN_OBJECT_NAME);
            this.Property(t => t.Address).IsRequired().HasMaxLength((int)DevioConst.LEN_ADDRESS_EQUIPMENT);
            this.Property(t => t.Model).IsRequired().HasMaxLength((int)DevioConst.LEN_OBJECT_NAME);
            this.Property(t => t.IEquipment).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.User).IsRequired().HasMaxLength((int)DevioConst.LEN_USER);
            this.Property(t => t.Password).IsRequired().HasMaxLength((int)DevioConst.LEN_PASSWORD);
            this.Property(t => t.Tool).IsRequired().HasMaxLength(100);
            this.Property(t => t.PathFile).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.CallAddress1).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress2).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress3).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress4).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress5).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress6).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress7).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress8).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress9).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress10).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress11).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress12).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress13).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress14).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress15).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallAddress16).IsRequired().HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.Transformation).IsRequired();
            this.Property(t => t.Conversion).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.PathBase).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.PathModels).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.PathXML).IsRequired().HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.FileUnicity).IsRequired().HasMaxLength(17);
        }
    }
}

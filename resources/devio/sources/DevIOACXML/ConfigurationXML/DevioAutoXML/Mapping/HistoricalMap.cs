using System.Data.Entity.ModelConfiguration;
using DevioAutoXML.Entities;

namespace DevioAutoXML.Mapping
{
    public class HistoricalMap : EntityTypeConfiguration<Historical>
    {
        public HistoricalMap()
        {
            // Les clés et les valeurs générées par le serveur ne sont pas prises en charge par SQL Server Compact
            // Nécessite une clé primaire (entity Framework) mais ne peut pas être numérique !?
            // => génération automatique par rapport à l'horodatage (AAAAMMJJHHMMSSsss)
            // si plusieurs process (locaux) accède à cette base, il y a donc peu de chance que l'Id soit identique  

            // Primary Key
            this.HasKey(t => t.Id);

            // Properties
            this.Property(t => t.Id)
                .IsRequired()
                .HasMaxLength(17);
            this.Property(t => t.Mnemonic)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_OBJECT_NAME);
            this.Property(t => t.Address)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_ADDRESS_EQUIPMENT);
            this.Property(t => t.Model)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_OBJECT_NAME);
            this.Property(t => t.IEquipment)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.User)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_USER);
            this.Property(t => t.Password)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_PASSWORD);
            this.Property(t => t.Tool)
                .IsRequired()
                .HasMaxLength(100);
            this.Property(t => t.PathFile)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.CallPSTN)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallIP)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallPort)
                .IsRequired()
                .HasMaxLength(5);
            this.Property(t => t.CallClientServer)
                .IsRequired()
                .HasMaxLength(1);
            this.Property(t => t.CallRAS)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.CallNULL)
                .IsRequired()
                .HasMaxLength((int)DevioConst.LEN_CALL_ADDRESS);
            this.Property(t => t.PathBase)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.Transformation)
                .IsRequired();
            this.Property(t => t.Conversion)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.PathModels)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.PathXML)
                .IsRequired()
                .HasMaxLength((int)CConst.MAX_PATH);
            this.Property(t => t.FileUnicity)
                .IsRequired()
                .HasMaxLength(17);

            // Table & Column Mappings
            this.ToTable("Historical");
            this.Property(t => t.Id).HasColumnName("Id");
            this.Property(t => t.Mnemonic).HasColumnName("Mnemonic");
            this.Property(t => t.Address).HasColumnName("Address");
            this.Property(t => t.Model).HasColumnName("Model");
            this.Property(t => t.IEquipment).HasColumnName("IEquipment");
            this.Property(t => t.User).HasColumnName("User");
            this.Property(t => t.Password).HasColumnName("Password");
            this.Property(t => t.Tool).HasColumnName("Tool");
            this.Property(t => t.PathFile).HasColumnName("PathFile");
            this.Property(t => t.CallPSTN).HasColumnName("CallPSTN");
            this.Property(t => t.CallIP).HasColumnName("CallIP");
            this.Property(t => t.CallPort).HasColumnName("CallPort");
            this.Property(t => t.CallClientServer).HasColumnName("CallClientServer");
            this.Property(t => t.CallRAS).HasColumnName("CallRAS");
            this.Property(t => t.CallNULL).HasColumnName("CallNULL");
            this.Property(t => t.Transformation).HasColumnName("Transformation");
            this.Property(t => t.Conversion).HasColumnName("Conversion");
            this.Property(t => t.PathBase).HasColumnName("PathBase");
            this.Property(t => t.PathModels).HasColumnName("PathModels");
            this.Property(t => t.PathXML).HasColumnName("PathXML");
            this.Property(t => t.FileUnicity).HasColumnName("FileUnicity");
        }
    }
}


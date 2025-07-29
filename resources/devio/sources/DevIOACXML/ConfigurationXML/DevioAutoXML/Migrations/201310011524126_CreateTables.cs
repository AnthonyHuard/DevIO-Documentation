namespace DevioAutoXML.Migrations
{
    using System;
    using System.Data.Entity.Migrations;
    
    public partial class CreateTables : DbMigration
    {
        public override void Up()
        {
            CreateTable(
                "dbo.Parameters",
                c => new
                    {
                        Id = c.Guid(nullable: false),
                        Mnemonic = c.String(maxLength: 40),
                        Address = c.String(maxLength: 100),
                        Model = c.String(maxLength: 40),
                        IEquipment = c.String(maxLength: 260),
                        User = c.String(maxLength: 30),
                        Password = c.String(maxLength: 30),
                        Tool = c.String(maxLength: 100),
                        PathFile = c.String(maxLength: 260),
                        CallAddress1 = c.String(maxLength: 60),
                        CallAddress2 = c.String(maxLength: 60),
                        CallAddress3 = c.String(maxLength: 60),
                        CallAddress4 = c.String(maxLength: 60),
                        CallAddress5 = c.String(maxLength: 60),
                        CallAddress6 = c.String(maxLength: 60),
                        CallAddress7 = c.String(maxLength: 60),
                        CallAddress8 = c.String(maxLength: 60),
                        Transformation = c.Boolean(nullable: false),
                        Conversion = c.String(maxLength: 260),
                        PathBase = c.String(maxLength: 260),
                        PathModels = c.String(maxLength: 260),
                        PathXML = c.String(maxLength: 260),
                        FileUnicity = c.String(maxLength: 17),
                    })
                .PrimaryKey(t => t.Id);
            
        }
        
        public override void Down()
        {
            DropTable("dbo.Parameters");
        }
    }
}

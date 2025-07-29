namespace DevioAutoXML.Migrations
{
    using System;
    using System.Data.Entity.Migrations;
    
    public partial class AddChannelColumns : DbMigration
    {
        public override void Up()
        {
            AddColumn("dbo.Parameters", "CallAddress9",  c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress10", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress11", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress12", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress13", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress14", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress15", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AddColumn("dbo.Parameters", "CallAddress16", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
        }
        
        public override void Down()
        {
            DropColumn("dbo.Parameters", "CallAddress16");
            DropColumn("dbo.Parameters", "CallAddress15");
            DropColumn("dbo.Parameters", "CallAddress14");
            DropColumn("dbo.Parameters", "CallAddress13");
            DropColumn("dbo.Parameters", "CallAddress12");
            DropColumn("dbo.Parameters", "CallAddress11");
            DropColumn("dbo.Parameters", "CallAddress10");
            DropColumn("dbo.Parameters", "CallAddress9");
        }
    }
}

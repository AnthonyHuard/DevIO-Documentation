namespace DevioAutoXML.Migrations
{
    using System;
    using System.Data.Entity.Migrations;
    
    public partial class UpdateLengths : DbMigration
    {
        public override void Up()
        {


            AlterColumn("dbo.Parameters", "Mnemonic", c => c.String(maxLength: (int)DevioConst.LEN_OBJECT_NAME));
            AlterColumn("dbo.Parameters", "Address", c => c.String(maxLength: (int)DevioConst.LEN_ADDRESS_EQUIPMENT));
            AlterColumn("dbo.Parameters", "Model", c => c.String(maxLength: (int)DevioConst.LEN_OBJECT_NAME));
            AlterColumn("dbo.Parameters", "User", c => c.String(maxLength: (int)DevioConst.LEN_USER));
            AlterColumn("dbo.Parameters", "Password", c => c.String(maxLength: (int)DevioConst.LEN_PASSWORD));
            AlterColumn("dbo.Parameters", "CallAddress1", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress2", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress3", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress4", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress5", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress6", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress7", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
            AlterColumn("dbo.Parameters", "CallAddress8", c => c.String(maxLength: (int)DevioConst.LEN_CALL_ADDRESS));
        }

        public override void Down()
        {
            AlterColumn("dbo.Parameters", "Mnemonic", c => c.String(maxLength: 40));
            AlterColumn("dbo.Parameters", "Address", c => c.String(maxLength: 100));
            AlterColumn("dbo.Parameters", "Model", c => c.String(maxLength: 40));
            AlterColumn("dbo.Parameters", "User", c => c.String(maxLength: 30));
            AlterColumn("dbo.Parameters", "Password", c => c.String(maxLength: 30));
            AlterColumn("dbo.Parameters", "CallAddress1", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress2", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress3", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress4", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress5", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress6", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress7", c => c.String(maxLength: 60));
            AlterColumn("dbo.Parameters", "CallAddress8", c => c.String(maxLength: 60));
        }
    }
}

using System.Data.Entity;
using DevioAutoXML.Entities;
using DevioAutoXML.Migrations;

namespace DevioAutoXML
{
    public class DevioAutoXML2Context : DbContext
    {
        static DevioAutoXML2Context()
        {
        }

        public DbSet<Parameter> Parameters { get; set; }

        #region Database creation
        protected override void OnModelCreating(DbModelBuilder modelBuilder)
        {
            Database.SetInitializer(new MigrateDatabaseToLatestVersion<DevioAutoXML2Context, Configuration>());
        }
        #endregion
    }
}


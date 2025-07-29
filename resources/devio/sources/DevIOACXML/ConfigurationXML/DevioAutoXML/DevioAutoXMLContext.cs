using System.Data.Entity;
using System.Data.Entity.Infrastructure;
using DevioAutoXML.Entities;
using DevioAutoXML.Mapping;

namespace DevioAutoXML
{
    public class DevioAutoXMLContext : DbContext
    {
        static DevioAutoXMLContext()
        {
            Database.SetInitializer<DevioAutoXMLContext>(null);
        }

        public DbSet<Historical> Historicals { get; set; }

        protected override void OnModelCreating(DbModelBuilder modelBuilder)
        {
            modelBuilder.Configurations.Add(new HistoricalMap());
        }
    }
}


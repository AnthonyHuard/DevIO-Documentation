using System;
using System.Collections.Generic;
using System.Configuration;
using System.Data;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;

namespace ExportWonderwareGui
{
    /// <summary>
    /// Logique d'interaction pour App.xaml
    /// </summary>
    public partial class App : Application
    {
        private void Application_Startup(object sender, StartupEventArgs e)
        {
            if (e.Args.Length != 5)
            {
                MessageBox.Show("This program requires 5 parameters", "ExportWonderware", MessageBoxButton.OK, MessageBoxImage.Error);
                Application.Current.Shutdown();
            }

            GalaxyName = e.Args[0];
            UserName = e.Args[1];
            Password = e.Args[2];
            ModelName = e.Args[3];
            ConfigFile = e.Args[4];
        }

        public string GalaxyName { get; set; }
        public string UserName { get; set; }
        public string Password { get; set; }
        public string ModelName { get; set; }
        public string ConfigFile { get; set; }
    }
}

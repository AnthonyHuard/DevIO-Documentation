using ArchestrA.GRAccess;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Xml.Linq;
using System.Xml.XPath;
using WpfUtils;

namespace ExportWonderwareGui
{
    class MainWindowVM : BindableObject, IViewModel
    {
        string galaxyName;
        string userName;
        string password;
        string modelName;
        string configFile;

        public IView View { get; set; }

        public MainWindowVM(string galaxyName, string userName, string password, string modelName, string configFile)
        {
            this.galaxyName = galaxyName;
            this.userName = userName;
            this.password = password;
            this.modelName = modelName;
            this.configFile = configFile;

            string nodeName = Environment.MachineName;
            GRAccessApp grAccess = new GRAccessApp();
            IGalaxies gals = grAccess.QueryGalaxies(nodeName);
            if (gals == null || grAccess.CommandResult.Successful == false)
            {
                Console.WriteLine($"Unable to get galaxies on {nodeName}");
                return;
            }

            IGalaxy galaxy = gals[galaxyName];
            if (galaxy == null)
            {
                Console.WriteLine($"Unable to find galaxy {galaxyName} on {nodeName}");
                return;
            }

            // log in
            galaxy.Login(userName, password);
            ICommandResult cmd = galaxy.CommandResult;
            if (!cmd.Successful)
            {
                Console.WriteLine($"Unable to log to galaxy {galaxyName} with user {userName}");
                return;
            }

            // get the $UserDefined template
            string[] tagnames = { this.modelName };

            IgObjects queryResult = galaxy.QueryObjectsByName(
                EgObjectIsTemplateOrInstance.gObjectIsTemplate,
                ref tagnames);

            cmd = galaxy.CommandResult;
            if (!cmd.Successful)
            {
                MessageBox.Show($"QueryObjectsByName Failed for {this.modelName} Template :" +
                                cmd.Text + " : " +
                                cmd.CustomMessage, "Wonderware", MessageBoxButton.OK, MessageBoxImage.Error);
                return;
            }

            ITemplate template = (ITemplate)queryResult[1];
            IAttributes attrs = template.ConfigurableAttributes;
            MxValue udas = attrs["UDAs"].value;
            string strudas = udas.GetString();
            //MessageBox.Show(strudas, "Wonderware", MessageBoxButton.OK, MessageBoxImage.Error);
            XElement doc = XDocument.Parse(strudas).Root;
            wonderwareMappings = new ObservableCollection<WonderwareMapping>();
            foreach (var e in doc.Elements())
            {
                wonderwareMappings.Add(new WonderwareMapping() { Wonderware = e.Attribute("Name").Value, WonderwareType = e.Attribute("DataType").Value });
            }
            RaisePropertyChanged("WonderwareMappings");

            devioMappings = new ObservableCollection<DevIOMapping>();
            XElement config = XDocument.Load(configFile).Root;
            foreach (var e in config.XPathSelectElements("//Blocks/IO"))
            {
                devioMappings.Add(new DevIOMapping() { DevIO = e.Attribute("Mnemonic").Value, DevIOType = e.Attribute("Type").Value });
            }
            RaisePropertyChanged("DevIOMappings");
        }

        public class WonderwareMapping
        {
            public string Wonderware { get; set; }
            public string WonderwareType { get; set; }
        };

        public class DevIOMapping
        {
            public string DevIO { get; set; }
            public string DevIOType { get; set; }
        }

        private ObservableCollection<WonderwareMapping> wonderwareMappings;
        public ObservableCollection<WonderwareMapping> WonderwareMappings
        {
            get { return wonderwareMappings; }
            set
            {
                wonderwareMappings = value;
                RaisePropertyChanged("WonderwareMappings");
            }
        }

        private ObservableCollection<DevIOMapping> devioMappings;
        public ObservableCollection<DevIOMapping> DevIOMappings
        {
            get { return devioMappings; }
            set
            {
                devioMappings = value;
                RaisePropertyChanged("DevIOMappings");
            }
        }

        private int wonderwareMappingsSelectedIndex;
        public int WonderwareMappingSelectedIndex
        {
            get { return wonderwareMappingsSelectedIndex; }
            set
            {
                wonderwareMappingsSelectedIndex = value;
                RaisePropertyChanged("WonderwareMappingSelectedIndex");
            }
        }

        private int devioMappingsSelectedIndex;
        public int DevIOMappingSelectedIndex
        {
            get { return devioMappingsSelectedIndex; }
            set
            {
                devioMappingsSelectedIndex = value;
                RaisePropertyChanged("DevIOMappingSelectedIndex");
            }
        }

        private WonderwareMapping wonderwareMappingsSelectedItem;
        public WonderwareMapping WonderwareMappingSelectedItem
        {
            get { return wonderwareMappingsSelectedItem; }
            set
            {
                wonderwareMappingsSelectedItem = value;
                RaisePropertyChanged("WonderwareMappingSelectedItem");
            }
        }

        private DevIOMapping devioMappingsSelectedItem;
        public DevIOMapping DevIOMappingSelectedItem
        {
            get { return devioMappingsSelectedItem; }
            set
            {
                devioMappingsSelectedItem = value;
                RaisePropertyChanged("DevIOMappingSelectedItem");
            }
        }

    }
}

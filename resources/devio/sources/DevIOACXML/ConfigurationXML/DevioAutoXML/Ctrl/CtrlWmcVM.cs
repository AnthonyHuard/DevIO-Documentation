using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlWmcVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlWmcVM()
        {
        }
        #endregion

        #region propriétés
        private Visibility visibility = Visibility.Collapsed;
        public Visibility Visibility
        {
            get { return visibility; }
            set
            {
                visibility = value;
                RaisePropertyChanged("Visibility");
            }
        }

        private string textP1 = "";
        public string TextP1
        {
            get { return textP1; }
            set
            {
                textP1 = value;
                RaisePropertyChanged("TextP1");
            }
        }

        private string textP2 = "";
        public string TextP2
        {
            get { return textP2; }
            set
            {
                textP2 = value;
                RaisePropertyChanged("TextP2");
            }
        }

        private string textAddress = "";
        public string TextAddress
        {
            get { return textAddress; }
            set
            {
                textAddress = value;
                RaisePropertyChanged("TextAddress");
            }
        }

        private string textLabel = "";
        public string TextLabel
        {
            get { return textLabel; }
            set
            {
                textLabel = value;
                RaisePropertyChanged("TextLabel");
            }
        }

        #endregion

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "")
            {
                user = "";
                password = "";
                address = textAddress;
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("deviceEUI/device Address est obligatoire", "WMC", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            TextAddress = address;
        }

        public void PinAddressSet(string user, string password, string address)
        {
            try
            {
                TextP1 = user;
                TextP2 = password;
                SetAddress(address);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "WMC", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        public bool VirtualCallAddressGet(ref string callAddress)
        {
            callAddress = "";
            return true;
        }

        public void VirtualCallAddressSet(string callAddress)
        {

        }

        public string PreferedTool
        {
            get { return MainWindowVM.ImportTools.WMC.ToString(); }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, string virtualCallAddress, string agruments)
        {
            Visibility = Visibility.Visible;
            PinAddressSet(user, password, address);
            VirtualCallAddressSet(virtualCallAddress);
            OneDevice = agruments.Contains("-ONE");
            preferedTool = OneDevice ? MainWindowVM.ImportTools.Discovery.ToString() : PreferedTool;
        }
        #endregion

        #region Implémentation de IViewModel
        public IView View
        {
            get;
            set;
        }
        #endregion

        private bool oneDevice;
        public bool OneDevice
        {
            get
            {
                return oneDevice;
            }
            set
            {
                oneDevice = value;
                if (oneDevice)
                    TextLabel = "DeviceEUI   :";
                else
                    TextLabel = "Device Address :";
            }
        }
    }
}

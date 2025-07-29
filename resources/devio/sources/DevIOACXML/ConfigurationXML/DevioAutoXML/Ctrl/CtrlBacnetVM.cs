using System;
using System.Text.RegularExpressions;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlBacnetVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlBacnetVM()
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

        private Visibility bACnetSCParametersVisibility = Visibility.Collapsed;
        public Visibility BACnetSCParametersVisibility
        {
            get
            { return bACnetSCParametersVisibility; }

            set
            {
                bACnetSCParametersVisibility = value;
                RaisePropertyChanged("BACnetSCParametersVisibility");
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

        private string textPath = "";
        public string TextPath
        {
            get { return textPath; }
            set
            {
                textPath = value;
                RaisePropertyChanged("TextPath");
            }
        }
        private string textBacnetSC= "";
        public string TextBacnetSC
        {
            get { return textBacnetSC; }
            set
            {
                textBacnetSC = value;
                RaisePropertyChanged("TextBacnetSC");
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

                if (textBacnetSC != "")
                {
                    address += " -SC ";
                    address += textBacnetSC;
                }

                if (textPath != "")
                {
                    address += " -PATH ";
                    address += textPath;
                }

                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("L'adresse est obligatoire", "Bacnet", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            string _Address = "";
            string _Parameters = "";

            // adresse : <address bacnet> <secure connection type> <URL Endpoint path>
            if (address != "")
            {
                int p = address.IndexOf(" ");
                if (p >= 0)
                {
                    _Parameters = address.Substring(p + 1);
                    _Address = address.Substring(0, p);
                }
            }

            if (_Parameters != "")
            {
                int p = _Parameters.IndexOf("-SC");
                if (p >= 0)
                    TextBacnetSC = _Parameters.Substring(p + 3, p + 2).Trim();

                p = _Parameters.IndexOf("-PATH");
                if (p >= 0)
                    TextPath = _Parameters.Substring(p + 5).Trim();
            }

            TextAddress = _Address;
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
                MessageBox.Show(e.ToString(), "Bacnet", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        public void GetBACnetSCParam(string parameters)
        {
            try
            {
                int p = parameters.IndexOf("-SC");
                if (p >= 0)
                    TextBacnetSC = parameters.Substring(p + 3, p + 2).Trim();

                p = parameters.IndexOf("-PATH");
                if (p >= 0)
                    TextPath = parameters.Substring(p + 5).Trim();
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "Bacnet", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.BACnet.ToString(); }
        }

         public bool ChannelNull
        {
            get { return true; }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address,
            string virtualCallAddress, string parameters, string arguments)
        {
            Visibility = Visibility.Visible;
            if (arguments.Contains("-CN"))
            {
                BACnetSCParametersVisibility = Visibility.Visible;
            }     
            else
            {
                BACnetSCParametersVisibility = Visibility.Collapsed;
            }

            GetBACnetSCParam(parameters);
            PinAddressSet(user, password, address);
            VirtualCallAddressSet(virtualCallAddress);
            preferedTool = PreferedTool;
        }
        #endregion

        #region Implémentation de IViewModel
        public IView View
        {
            get;
            set;
        }
        #endregion
    }
}

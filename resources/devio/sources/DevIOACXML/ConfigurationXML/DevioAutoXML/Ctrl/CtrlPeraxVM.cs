using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlPeraxVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlPeraxVM()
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

        private string textModbus = "";
        public string TextModbus
        {
            get { return textModbus; }
            set
            {
                textModbus = value;
                RaisePropertyChanged("TextModbus");
            }
        }
        #endregion

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "" && textModbus != "")
            {
                user = "";
                password = "";
                address = textModbus + " " + textAddress;
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("Tous les champs sont obligatoires", "Perax", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            string _Address = "";
            string _Modbus = "";

            // adresse : <adresse modbus> <nom station>
            if (address != "")
            {
                int p = address.IndexOf(" ");
                if (p >= 0)
                {
                    _Address = address.Substring(p + 1);
                    _Modbus = address.Substring(0, p);
                }
            }

            TextAddress = _Address;
            TextModbus = _Modbus;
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
                MessageBox.Show(e.ToString(), "Perax", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.PERAX.ToString(); }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, string virtualCallAddress)
        {
            Visibility = Visibility.Visible;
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

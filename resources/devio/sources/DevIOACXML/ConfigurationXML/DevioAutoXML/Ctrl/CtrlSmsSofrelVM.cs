using System;
using System.Linq;
using System.Windows;
using WpfUtils;


namespace DevioAutoXML
{
    class CtrlSmsSofrelVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlSmsSofrelVM()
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
                    MessageBox.Show("Tous les champs sont obligatoires", "SMS Sofrel", MessageBoxButton.OK, MessageBoxImage.Warning);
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
                MessageBox.Show(e.ToString(), "SMS Sofrel", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.SMS_SOFREL.ToString(); }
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

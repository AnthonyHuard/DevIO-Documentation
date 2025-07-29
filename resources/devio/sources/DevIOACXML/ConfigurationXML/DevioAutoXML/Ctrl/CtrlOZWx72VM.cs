using System;
using WpfUtils;
using System.Windows;
using System.Runtime.InteropServices;
using System.Text;

namespace DevioAutoXML
{
    class CtrlOZWx72VM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlOZWx72VM()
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
                if (textP2 == value)
                    return;
                textP2 = value;
                if (SetPassword != null)
                    SetPassword(textP2);
                RaisePropertyChanged("TextP2");
            }
        }

        public delegate void SetPasswordDelegate(string pwd);
        public SetPasswordDelegate SetPassword { get; set; }

        #endregion
        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "")
            {
                user = textP1;
                password = textP2;
                address = textAddress;
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("le numéro de série est obligatoire", "OZWx72", MessageBoxButton.OK, MessageBoxImage.Warning);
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
                MessageBox.Show(e.ToString(), "OZWx72", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return Translations.MainWindow.Discovery; }
        }

        public bool ChannelNull
        {
            get { return true; }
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

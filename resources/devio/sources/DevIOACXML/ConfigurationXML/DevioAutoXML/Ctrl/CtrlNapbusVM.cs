using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlNapbusVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlNapbusVM()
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
                SetPassword?.Invoke(textP2);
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

        public delegate void SetPasswordDelegate(string pwd);
        public SetPasswordDelegate SetPassword { get; set; }
        #endregion

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "" && textP1 != "" && textP2 != "" && textModbus != "")
            {
                if (textP1 != MainWindowVM.ARG_P1 && textP1 != MainWindowVM.ARG_P2 &&
                    textP2 != MainWindowVM.ARG_P1 && textP2 != MainWindowVM.ARG_P2)
                {
                    user = textP1;
                    password = textP2;
                    address = textModbus + " " + textAddress;
                    return true;
                }
                else
                {
                    if (message)
                        MessageBox.Show("Un des contenu des champs Login/mot de passe n'est pas autorisé", "Napbus", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            }
            else
            {
                if (message)
                    MessageBox.Show("Tous les champs sont obligatoires", "Napbus", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            string _Address = "";
            string _Modbus = "";

            // adresse : <adresse modbus> <nom>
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
                MessageBox.Show(e.ToString(), "Napbus", MessageBoxButton.OK, MessageBoxImage.Error);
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

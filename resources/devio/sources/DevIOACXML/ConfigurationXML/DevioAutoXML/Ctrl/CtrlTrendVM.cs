using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlTrendVM : BindableObject, IViewModel
    {
        private const string PREFIX_LAN = "L";
        private const string PREFIX_CONTROLLER = "O";

        #region constructeur
        public CtrlTrendVM()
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

        public delegate void SetPasswordDelegate(string pwd);
        public SetPasswordDelegate SetPassword { get; set; }

        private string textLAN = "";
        public string TextLAN
        {
            get { return textLAN; }
            set
            {
                textLAN = value;
                RaisePropertyChanged("TextLAN");
            }
        }

        private string textController = "";
        public string TextController
        {
            get { return textController; }
            set
            {
                textController = value;
                RaisePropertyChanged("TextController");
            }
        }
        #endregion

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "" && textLAN != "" && textController != "")
                if (textLAN.Contains(" ") == false && textController.Contains(" ") == false)
                {
                    if (textP2 != MainWindowVM.ARG_P1 && textP2 != MainWindowVM.ARG_P2)
                    {
                        user = "";
                        password = textP2;
                        address = PREFIX_LAN + textLAN + PREFIX_CONTROLLER + textController + " " + textAddress;
                        return true;
                    }
                    else
                    {
                        if (message)
                            MessageBox.Show("Ce contenu du champs code pin n'est pas autorisé", "Trend", MessageBoxButton.OK, MessageBoxImage.Warning);
                    }
                }
                else
                {
                    if (message)
                        MessageBox.Show("Les champs LAN et Controleur ne peuvent contenir des 'espaces'", "Trend", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            else
            {
                if (message)
                    MessageBox.Show("Tous les champs sont obligatoires (excepté le code pin)", "Trend", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            string _Address = "";
            string _Controller = "";
            string _LAN = "";

            // adresse : L<LAN>O<controleur> <identifiant>
            if (address != "")
            {
                int p = address.IndexOf(" ");
                if (p >= 0)
                {
                    _Address = address.Substring(p + 1);
                    string LO = address.Substring(0, p);

                    string L;
                    p = address.IndexOf(PREFIX_CONTROLLER);
                    if (p >= 0)
                    {
                        _Controller = LO.Substring(p + PREFIX_CONTROLLER.Length);
                        L = LO.Substring(0, p);
                    }
                    else
                        L = LO;

                    p = L.IndexOf(PREFIX_LAN);
                    if (p >= 0)
                        _LAN = L.Substring(p + PREFIX_LAN.Length);

                }
            }

            TextAddress = _Address;
            TextController = _Controller;
            TextLAN = _LAN;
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
                MessageBox.Show(e.ToString(), "Trend", MessageBoxButton.OK, MessageBoxImage.Error);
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

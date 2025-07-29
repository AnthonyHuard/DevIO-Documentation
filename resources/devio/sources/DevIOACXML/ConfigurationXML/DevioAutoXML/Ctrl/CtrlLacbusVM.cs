using System;
using System.Linq;
using System.Text.RegularExpressions;
using System.Windows;
using WpfUtils;


namespace DevioAutoXML
{
    class CtrlLacbusVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlLacbusVM()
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
                RaisePropertyChanged();
            }
        }

        private Visibility notAsnVisibility = Visibility.Collapsed;
        public Visibility NotAsnVisibility
        {
            get { return notAsnVisibility; }
            set
            {
                notAsnVisibility = value;
                RaisePropertyChanged();
            }
        }

        private Visibility asnVisibility = Visibility.Collapsed;
        public Visibility AsnVisibility
        {
            get { return asnVisibility; }
            set
            {
                asnVisibility = value;
                RaisePropertyChanged();
            }
        }

        private string textP1 = "";
        public string TextP1
        {
            get { return textP1; }
            set
            {
                textP1 = value;
                RaisePropertyChanged();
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
                RaisePropertyChanged();
            }
        }

        private string textAddress = "";
        public string TextAddress
        {
            get { return textAddress; }
            set
            {
                textAddress = value;
                RaisePropertyChanged();
            }
        }

        private string textID1 = "";
        public string TextID1
        {
            get { return textID1; }
            set
            {
                textID1 = value;
                RaisePropertyChanged();
            }
        }

        private string textID2 = "";
        public string TextID2
        {
            get { return textID2; }
            set
            {
                textID2 = value;
                RaisePropertyChanged();
            }
        }

        private string textSN = "";
        public string TextSN
        {
            get { return textSN; }
            set
            {
                textSN = value;
                RaisePropertyChanged();
            }
        }

        public delegate void SetPasswordDelegate(string pwd);
        public SetPasswordDelegate SetPassword { get; set; }
        #endregion

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (AsnVisibility == Visibility.Visible && textSN != "")
            {
                if (!Regex.Match(textSN, "[0-9]{3}-[0-9]{4}-[0-9]{6}").Success && !Regex.Match(textSN, "[0-9]{2}-[0-9]{3}-[0-9]{5}").Success && message)
                    MessageBox.Show("Le numéro de série n'est pas au bon format (xxx-xxxx-xxxxxx ou xx-xxx-xxxxx)", "Lacbus", MessageBoxButton.OK, MessageBoxImage.Warning);
                else
                {
                    user = "";
                    password = textP2;
                    address = textSN;
                    return true;
                }
            }
            else if (textAddress != "" && textID1 != "" && textID2 != "")
            {
                //pin = MainWindowVM.ARG_P1 + MainWindowVM.ARG_P2;
                user = "";
                password = textP2;
                address = textAddress + " " + textID1 + " " + textID2;
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("Tous les champs sont obligatoires", "Lacbus", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            if (AsnVisibility == Visibility.Visible && address != "" && (Regex.Match(address, "[0-9]{3}-[0-9]{4}-[0-9]{6}").Success || Regex.Match(address, "[0-9]{2}-[0-9]{3}-[0-9]{5}").Success))
            {
                TextSN = address;
            }
            else
            {
                string _Address = "";
                string _ID1 = "";
                string _ID2 = "";

                // adresse : <adresse modbus> <ID1> <ID2>
                if (address != "")
                {
                    string[] separators = { " " };
                    string[] result;
                    result = address.Split(separators, StringSplitOptions.RemoveEmptyEntries);

                    if (result.Count() == 3)
                    {
                        _Address = result[0];
                        _ID1 = result[1];
                        _ID2 = result[2];
                    }
                }

                TextAddress = _Address;
                TextID1 = _ID1;
                TextID2 = _ID2;
            }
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
                MessageBox.Show(e.ToString(), "Lacbus", MessageBoxButton.OK, MessageBoxImage.Error);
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

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, string virtualCallAddress, string arguments)
        {
            Visibility = Visibility.Visible;
            PinAddressSet(user, password, address);
            VirtualCallAddressSet(virtualCallAddress);
            preferedTool = PreferedTool;

            int p;
            if ((p = arguments.IndexOf("-ASN")) != -1 && (arguments.Length == p + 4 || arguments.ElementAt(p + 4) == ' '))
            {
                AsnVisibility = Visibility.Visible;
                NotAsnVisibility = Visibility.Collapsed;
            }
            else
            {
                NotAsnVisibility = Visibility.Visible;
                AsnVisibility = Visibility.Collapsed;
            }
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

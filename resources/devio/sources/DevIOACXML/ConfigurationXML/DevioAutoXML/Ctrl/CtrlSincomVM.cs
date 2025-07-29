using System;
using WpfUtils;
using System.Windows;
using System.Runtime.InteropServices;
using System.Text;

namespace DevioAutoXML
{
    class CtrlSincomVM : BindableObject, IViewModel
    {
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
                if (textP2 == value)
                    return;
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

        private string textHost = "";
        public string TextHost
        {
            get { return textHost; }
            set
            {
                textHost = value;
                bool oldHostOk = hostOk;
                HostOk = !string.IsNullOrEmpty(textHost);
                if (!HostOk && oldHostOk)
                {
                    oldAltHost = textAltHost;
                    TextAltHost = "";
                }
                else if (!oldHostOk && HostOk)
                {
                    TextAltHost = oldAltHost;
                }
                RaisePropertyChanged("TextHost");
            }
        }

        private string oldAltHost = "";
        private string textAltHost = "";
        public string TextAltHost
        {
            get { return textAltHost; }
            set
            {
                textAltHost = value;
                RaisePropertyChanged("TextAltHost");
            }
        }

        private bool hostOk = false;
        public bool HostOk
        {
            get { return hostOk; }
            set
            {
                hostOk = value;
                RaisePropertyChanged("HostOk");
            }
        }


        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "")
            {
                user = textP1;
                password = textP2;
                address = textAddress;
                if (textHost.Length != 0)
                {
                    address += " " + textHost;
                    if (textAltHost.Length != 0)
                    {
                        address += " " + textAltHost;
                    }
                }
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("L'adresse est obligatoire", "Sincom", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            string[] elems = address.Split(' ');
            if (elems.Length >= 1)
                TextAddress = elems[0];
            if (elems.Length >= 2)
                TextHost = elems[1];
            if (elems.Length == 3)
                TextAltHost = elems[2];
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
                MessageBox.Show(e.ToString(), "Sincom", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.SCVARSET.ToString(); }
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

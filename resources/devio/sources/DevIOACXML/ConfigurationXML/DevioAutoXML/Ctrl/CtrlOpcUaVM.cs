using System;
using WpfUtils;
using System.Windows;
using System.Runtime.InteropServices;
using System.Text;

namespace DevioAutoXML
{
    class CtrlOpcUaVM : BindableObject, IViewModel
    {

        #region constructeur
        public CtrlOpcUaVM()
        {
        }
        #endregion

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

        private Visibility urlDirectoryVisibility = Visibility.Collapsed;
        public Visibility UrlDirectoryVisibility
        {
            get
            { return urlDirectoryVisibility; }

            set
            {
                urlDirectoryVisibility = value;
                RaisePropertyChanged("UrlDirectoryVisibility");
            }
        }
        private string textIdent = "";
        public string TextIdent
        {
            get { return textIdent; }
            set
            {
                textIdent = value;
                RaisePropertyChanged("TextIdent");
            }
        }

        private string urlDirectory = "";
        public string UrlDirectory
        {
            get { return urlDirectory; }
            set
            {
                urlDirectory = value;
                RaisePropertyChanged("UrlDirectory");
            }
        }

        private string textUser = "";
        public string TextUser
        {
            get { return textUser; }
            set
            {
                textUser = value;
                RaisePropertyChanged("TextUser");
            }
        }

        private string textPassword = "";
        public string TextPassword
        {
            get { return textPassword; }
            set
            {
                textPassword = value;
                RaisePropertyChanged("TextPassword");
            }
        }
        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textIdent != "")
            {
                if (textUser != "" && textPassword != "")
                {
                    user = textUser;
                    password = textPassword;
                }
                
                address = textIdent;

                if (urlDirectory != "")
                {
                    address += " -UD ";
                    address += urlDirectory;
                }
                   
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("Le champs nom de la branche est vide !", "OPCUA", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            int pos = address.IndexOf(" -UD ");
            if (pos == -1)
            {
                TextIdent = address;
                UrlDirectory = "";
            }
            else
            {
                TextIdent = address.Substring(0, pos).Trim();
                UrlDirectory = address.Substring(pos + 5).Trim();
            }
        }

        public void PinAddressSet(string user, string password, string address)
        {
            try
            {
                TextUser = user;
                TextPassword = password;
                SetAddress(address);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "OPCUA", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.OPCUA.ToString(); }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, string virtualCallAddress, string agruments)
        {
            Visibility = Visibility.Visible;
            if (agruments.Contains("{$p}"))
                UrlDirectoryVisibility = Visibility.Visible;
            else
                UrlDirectoryVisibility = Visibility.Collapsed;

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

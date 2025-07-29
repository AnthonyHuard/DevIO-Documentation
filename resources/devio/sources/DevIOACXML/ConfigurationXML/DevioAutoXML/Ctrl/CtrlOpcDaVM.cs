using System;
using WpfUtils;
using System.Windows;
using System.Runtime.InteropServices;
using System.Text;

namespace DevioAutoXML
{
    class CtrlOpcDaVM : BindableObject, IViewModel
    {

        #region constructeur
        public CtrlOpcDaVM()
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

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textIdent != "")
            {
                user = "";
                password = "";
                address = textIdent;
                return true;
            }
            else
            {
                if (message)
                    MessageBox.Show("Le champs nom de la branche est vide !", "OPCDA", MessageBoxButton.OK, MessageBoxImage.Warning);
            }

            return false;
        }

        private void SetAddress(string address)
        {
            TextIdent = address;
        }

        public void PinAddressSet(string user, string password, string address)
        {
            try
            {
                SetAddress(address);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "OPCDA", MessageBoxButton.OK, MessageBoxImage.Error);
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
        #endregion
        #region Implémentation de IViewModel
        public IView View
        {
            get;
            set;
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, string virtualCallAddress)
        {
            Visibility = Visibility.Visible;
            PinAddressSet(user, password, address);
            VirtualCallAddressSet(virtualCallAddress);
            preferedTool = PreferedTool;
        }
        #endregion
    }
}

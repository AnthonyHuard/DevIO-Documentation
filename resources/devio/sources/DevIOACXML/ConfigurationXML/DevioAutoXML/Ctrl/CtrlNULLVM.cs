using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlNULLVM : BindableObject, IViewModel
    {
        private int Index;

        public event EventChangePhone CallBackChangeCallAddress;

        #region constructeur
        public CtrlNULLVM()
        {
        }
        public CtrlNULLVM(int index)
        {
            Index = index;
        }
        #endregion

        #region propriétés
        private Visibility visibility = Visibility.Hidden;
        public Visibility Visibility
        {
            get { return visibility; }
            set
            {
                visibility = value;
                RaisePropertyChanged("Visibility");
            }
        }

        private bool isEnabled = true;
        public bool IsEnabled
        {
            get { return isEnabled; }
            set
            {
                isEnabled = value;
                RaisePropertyChanged("IsEnabled");
            }
        }

        private string textAddress = "";
        public string TextAddress
        {
            get { return textAddress; }
            set
            {
                if (CallBackChangeCallAddress != null)
                    CallBackChangeCallAddress(Index, textAddress, value);

                textAddress = value;
                RaisePropertyChanged("TextAddress");
            }
        }
        #endregion

        #region fonctions
        public bool CallAddressGet(ref string address, string firstAddress)
        {
            bool ok = false;

            if (textAddress != "")
            {
                address = textAddress;
                ok = true;
            }
            else
            {
                if (firstAddress != "")
                {
                    address = firstAddress;
                    ok = true;
                }
            }

            if (!ok)
                MessageBox.Show("Champs non renseigné.", "Laison NULL", MessageBoxButton.OK, MessageBoxImage.Warning);

            return ok;
        }

        private void SetAddress(string address)
        {
            TextAddress = address;
        }

        public void CallAddressSet(string address)
        {
            try
            {
                SetAddress(address);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "Laison NULL", MessageBoxButton.OK, MessageBoxImage.Error);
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

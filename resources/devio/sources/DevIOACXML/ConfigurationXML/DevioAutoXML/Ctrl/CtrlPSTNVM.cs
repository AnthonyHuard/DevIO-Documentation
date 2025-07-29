using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    public delegate void EventChangePhone(int Index, string oldValue, string newValue);

    class CtrlPSTNVM : BindableObject, IViewModel
    {
        private int Index;

        public event EventChangePhone CallBackChangePhone;

        #region constructeur
        public CtrlPSTNVM()
        {
        }

        public CtrlPSTNVM(int index)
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
                if (CallBackChangePhone != null)
                    CallBackChangePhone(Index, textAddress, value);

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
                MessageBox.Show("Champs non renseigné.", "RTC/RNIS", MessageBoxButton.OK, MessageBoxImage.Warning);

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
                MessageBox.Show(e.ToString(), "RTC/RNIS", MessageBoxButton.OK, MessageBoxImage.Error);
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

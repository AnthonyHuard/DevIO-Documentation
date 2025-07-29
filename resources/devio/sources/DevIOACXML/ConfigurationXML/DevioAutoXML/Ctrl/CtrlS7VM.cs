using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlS7VM : BindableObject, IViewModel
    {

        #region constructeur
        public CtrlS7VM()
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
        private Visibility s7RSVisibility = Visibility.Collapsed;
        public Visibility S7RSVisibility
        {
            get
            { return s7RSVisibility; }

            set
            {
                s7RSVisibility = value;
                RaisePropertyChanged("S7RSVisibility");
            }
        }
        private Visibility s7TSPVisibility = Visibility.Collapsed;
        public Visibility S7TSPVisibility
        {
            get
            { return s7TSPVisibility; }

            set
            {
                s7TSPVisibility = value;
                RaisePropertyChanged("S7TSPVisibility");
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
        private string textRackOrLTsap = "";
        public string TextRackOrLTsap
        {
            get { return textRackOrLTsap; }
            set
            {
                textRackOrLTsap = value;
                RaisePropertyChanged("TextRackOrLTsap");
            }
        }
        private string textTypeCnx = "";
        public string TextTypeCnx
        {
            get { return textTypeCnx; }
            set
            {
                textTypeCnx = value;
                RaisePropertyChanged("TextTypeCnx");
            }
        }
        private string textSlotOrRTsap = "";
        public string TextSlotOrRTsap
        {
            get { return textSlotOrRTsap; }
            set
            {
                textSlotOrRTsap = value;
                RaisePropertyChanged("TextSlotOrRTsap");
            }
        }
        private string modeName = "";
        public string ModeName
        {
            get { return modeName; }
            set
            {
                modeName = value;
            }
        }
        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (textAddress != "")
            {
                user = "";
                password = "";
                address = textAddress;
                if (modeName == "RS" )
                {
                    if (textTypeCnx != "" && textRackOrLTsap != "" && textSlotOrRTsap != "")
                    {
                        address += " " + modeName + " " + textTypeCnx + " " + textRackOrLTsap + " " + textSlotOrRTsap;
                    }
                }
                else if (modeName == "TSAP" && textRackOrLTsap != "" && textSlotOrRTsap != "")
                {
                    address += " " + modeName + " " + textRackOrLTsap + " " + textSlotOrRTsap;
                }
                return true;  
            }
            else
            {
                if (message)
                    MessageBox.Show("L'adresse de l'equipement est obligatoire", "S7", MessageBoxButton.OK, MessageBoxImage.Warning);
            }
            return false;
        }
        private void SetAddress(string address)
        {
            string[] elems = address.Split(' ');
            if (elems.Length >= 1)
                TextAddress = elems[0];
            if (modeName == "RS")
            {
                if (elems.Length >= 3)
                    TextTypeCnx = elems[2];
                if (elems.Length >= 4)
                    TextRackOrLTsap = elems[3];
                if (elems.Length == 5)
                    TextSlotOrRTsap = elems[4];
            }
            else if (modeName == "TSAP")
            {
                if (elems.Length >= 3)
                    TextRackOrLTsap = elems[2];
                if (elems.Length == 4)
                    TextSlotOrRTsap = elems[3];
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
                MessageBox.Show(e.ToString(), "S7", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        public void GetMode(string parameters)
        {
            try
            {
                int foundM = parameters.IndexOf("-MODE");

                if (foundM >= 0)
                {
                    modeName = parameters.Substring(foundM + 5).Trim();
                }
                else
                {
                    MessageBox.Show("Mode missing in Model_Equipment parameters", "S7", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "S7", MessageBoxButton.OK, MessageBoxImage.Error);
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
            get { return MainWindowVM.ImportTools.S7.ToString(); }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address,
            string virtualCallAddress, string parameters, string arguments)
        {
            Visibility = Visibility.Visible;
            if (parameters.Contains("-MODE RS"))
            {
                S7TSPVisibility = Visibility.Collapsed;
                S7RSVisibility = Visibility.Visible;
            }
            else if (parameters.Contains("-MODE TSAP"))
            {
                S7RSVisibility = Visibility.Collapsed;
                S7TSPVisibility = Visibility.Visible;
            }
            else
            {
                S7RSVisibility = Visibility.Collapsed;
                S7TSPVisibility = Visibility.Collapsed;
            }
            GetMode(parameters);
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

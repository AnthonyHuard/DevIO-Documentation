using System;
using System.Windows;
using System.Linq;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlTCPIPVM : BindableObject, IViewModel
    {
        private int Index;

        public event EventChangePhone CallBackChangeIP;
        public event EventChangePhone CallBackChangePort;

        #region constructeur
        public CtrlTCPIPVM()
        {
        }

        public CtrlTCPIPVM(int index)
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

        private string textIP = "";
        public string TextIP
        {
            get { return textIP; }
            set
            {
                if (CallBackChangeIP != null)
                    CallBackChangeIP(Index, textIP, value);

                textIP = value;
                RaisePropertyChanged("TextIP");
            }
        }

        private string textPort = "";
        public string TextPort
        {
            get { return textPort; }
            set
            {
                if (CallBackChangePort != null)
                    CallBackChangePort(Index, textPort, value);

                textPort = value;
                RaisePropertyChanged("TextPort");
            }
        }

        private bool isCheckedClient = false;
        public bool IsCheckedClient
        {
            get { return isCheckedClient; }
            set
            {
                isCheckedClient = value;
                RaisePropertyChanged("IsCheckedClient");
            }
        }
        #endregion

        #region fonctions
        public bool CallAddressGet(ref string address, string firstAddress)
        {
            bool ok = false;

            if (textIP != "" && textPort != "")
            {
                address = textIP + MainWindowVM.SEPARATOR_IP_PORT + textPort;
                ok = true;
            }
            else
            {
                if (firstAddress != "")
                {
                    // soit erreur, soit aucun renseignement et donc reprise 1ere call address
                    if (textIP == "" && textPort == "")
                    {
                        address = firstAddress;
                        ok = true;
                    }
                }
            }

            if (!ok)
                MessageBox.Show("Tous les champs sont obligatoires.", "TCP/IP", MessageBoxButton.OK, MessageBoxImage.Warning);

            return ok;
        }

        public bool CallAddressGet(ref string ip, ref string port, ref string server)
        {
            bool ok = false;

            if (textIP != "" && textPort != "")
            {
                if (isCheckedClient)
                    server = MainWindowVM.TCP_CLIENT;
                else
                    server = MainWindowVM.TCP_SERVER;

                ip = textIP;
                port = textPort;
                ok = true;
            }
            else
                MessageBox.Show("Tous les champs sont obligatoires.", "TCP/IP", MessageBoxButton.OK, MessageBoxImage.Warning);

            return ok;
        }

        private void SetAddress(string address, string port = "", string server = "")
        {
            TextIP = address;
            TextPort = port;
            if (server == MainWindowVM.TCP_CLIENT)
                IsCheckedClient = true;
            else
                IsCheckedClient = false;
        }

        public void CallAddressSet(string address, string port = "", string server = "")
        {
            try
            {
                SetAddress(address, port, server);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "TCP/IP", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        public void CallAddressSet(string address)
        {
            string _IP = "";
            string _port = "";

            // adresse : <IP>:<port>
            if (address != "")
            {
                string[] separators = { ":" };
                string[] result;
                result = address.Split(separators, StringSplitOptions.RemoveEmptyEntries);

                if (result.Count() == 2)
                {
                    _IP = result[0];
                    _port = result[1];
                }
            }

            SetAddress(_IP, _port, "");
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

using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlWitnet.xaml
    /// </summary>
    public partial class CtrlWitnet : UserControl
    {
        public CtrlWitnet()
        {
            InitializeComponent();
            DataContext = new CtrlWitnetVM();
        }

        private void PasswordBox_PasswordChanged(object sender, RoutedEventArgs e)
        {
            (DataContext as CtrlWitnetVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            WitnetPassword.Password = result.ToString();
#else
            WitnetPassword.Password = "";
#endif
        }

        public void Init()
        {
            // (DataContext as CtrlWitnetVM).SetPassword += SetPassword;
        }
    }
}

using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlEDU.xaml
    /// </summary>
    public partial class CtrlEDU : UserControl
    {
        public CtrlEDU()
        {
            InitializeComponent();
        }

        private void PasswordBox_PasswordChanged(object sender, RoutedEventArgs e)
        {
            (DataContext as CtrlEDUVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            EDUPassword.Password = result.ToString();
#else
            EDUPassword.Password = "";
#endif
        }
        public void Init()
        {
            //   (DataContext as CtrlEDUVM).SetPassword += SetPassword;
        }
    }
}

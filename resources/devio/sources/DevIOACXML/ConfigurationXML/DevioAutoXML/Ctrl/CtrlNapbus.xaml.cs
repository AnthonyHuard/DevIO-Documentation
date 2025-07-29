using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlNabus.xaml
    /// </summary>
    public partial class CtrlNapbus : UserControl
    {
        public CtrlNapbus()
        {
            InitializeComponent();
            DataContext = new CtrlNapbusVM();
        }

        private void PasswordBox_PasswordChanged(object sender, System.Windows.RoutedEventArgs e)
        {
            (DataContext as CtrlNapbusVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            NapbusPassword.Password = result.ToString();
#else
            NapbusPassword.Password = "";
#endif
        }

        public void Init()
        {
            // (DataContext as CtrlNapbusVM).SetPassword += SetPassword;
        }
    }
}

using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlLacbus.xaml
    /// </summary>
    public partial class CtrlLacbus : UserControl
    {
        public CtrlLacbus()
        {
            InitializeComponent();
            DataContext = new CtrlLacbusVM();
        }

        private void PasswordBox_PasswordChanged(object sender, System.Windows.RoutedEventArgs e)
        {
            (DataContext as CtrlLacbusVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            LacbusPassword.Password = result.ToString();
#else
            LacbusPassword.Password = "";
#endif
        }

        public void Init()
        {
            // (DataContext as CtrlLacbusVM).SetPassword += SetPassword;
        }
    }
}

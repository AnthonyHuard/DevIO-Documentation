using System;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlTrend.xaml
    /// </summary>
    public partial class CtrlTrend : UserControl
    {
        public CtrlTrend()
        {
            InitializeComponent();
            DataContext = new CtrlTrendVM();
        }

        private void PasswordBox_PasswordChanged(object sender, RoutedEventArgs e)
        {
            (DataContext as CtrlTrendVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            TrendPassword.Password = result.ToString();
#else
            TrendPassword.Password = "";
#endif
        }

        public void Init()
        {
            // (DataContext as CtrlTrendVM).SetPassword += SetPassword;
        }
    }
}

using System.Windows.Controls;
using System.Runtime.InteropServices;
using System.Text;
using System;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlGeneric.xaml
    /// </summary>
    public partial class CtrlGeneric : UserControl
    {
        public CtrlGeneric()
        {
            InitializeComponent();
            DataContext = new CtrlGenericVM();
        }

        private void PasswordBox_PasswordChanged(object sender, System.Windows.RoutedEventArgs e)
        {
            (DataContext as CtrlGenericVM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }

        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            GenericPassword.Password = result.ToString();
#else
            GenericPassword.Password = "";
#endif
        }

        public void Init()
        {
            // (DataContext as CtrlGenericVM).SetPassword += SetPassword;
        }
    }
}

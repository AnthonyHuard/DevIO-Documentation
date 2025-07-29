using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Runtime.InteropServices;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlOZWx72.xaml
    /// </summary>
    public partial class CtrlOZWx72 : UserControl
    {
        public CtrlOZWx72()
        {
            InitializeComponent();
        }

        private void PasswordBox_PasswordChanged(object sender, RoutedEventArgs e)
        {
            (DataContext as CtrlOZWx72VM).TextP2 = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }
        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            OZWx72Password.Password = result.ToString();
#else
            OZWx72Password.Password = "";
#endif                                                                                               
        }

        public void Init()
        {
//            (DataContext as CtrlOZWx72VM).SetPassword += SetPassword;
        }
    }
    }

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
    /// Logique d'interaction pour CtrlSql.xaml
    /// </summary>
    public partial class CtrlSql : UserControl
    {
        public CtrlSql()
        {
            InitializeComponent();
        }

        private void PasswordBox_PasswordChanged(object sender, RoutedEventArgs e)
        {
            (DataContext as CtrlSqlVM).TextPwd = MainWindowVM.EncryptString_Aes((sender as PasswordBox).Password);
        }
        private void SetPassword(string pwd)
        {
#if SET_PASSWORD
            StringBuilder result = new StringBuilder(256);
            DevIOKitUnscrambleText64(pwd, result, 256);
            SqlPassword.Password = result.ToString();
#else
            SqlPassword.Password = "";
#endif
        }

        public void Init()
        {
//            (DataContext as CtrlSqlVM).SetPassword += SetPassword;
        }
    }
    }

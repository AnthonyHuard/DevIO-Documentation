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
    /// Logique d'interaction pour CtrlS7.xaml
    /// </summary>
    public partial class CtrlS7 : UserControl
    {
        public CtrlS7()
        {
            InitializeComponent();
            DataContext = new CtrlS7VM();
        }
    }
}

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

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlFocas.xaml
    /// </summary>
    public partial class CtrlFocas : UserControl
    {
        public CtrlFocas()
        {
            InitializeComponent();
            DataContext = new CtrlFocasVM();
        }
    }
}

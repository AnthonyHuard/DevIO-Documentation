using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlLW.xaml
    /// </summary>
    public partial class CtrlLW : UserControl
    {
        public CtrlLW()
        {
            InitializeComponent();
            DataContext = new CtrlLWVM();
        }
    }
}

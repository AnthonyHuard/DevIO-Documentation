using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlTCPIP.xaml
    /// </summary>
    public partial class CtrlTCPIP : UserControl
    {
        public CtrlTCPIP()
        {
            InitializeComponent();
            DataContext = new CtrlTCPIPVM();
        }
    }
}

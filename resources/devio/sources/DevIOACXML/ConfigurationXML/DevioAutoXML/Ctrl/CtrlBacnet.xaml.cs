using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlBacnet.xaml
    /// </summary>
    public partial class CtrlBacnet : UserControl
    {
        public CtrlBacnet()
        {
            InitializeComponent();
            DataContext = new CtrlBacnetVM();
        }
    }
}

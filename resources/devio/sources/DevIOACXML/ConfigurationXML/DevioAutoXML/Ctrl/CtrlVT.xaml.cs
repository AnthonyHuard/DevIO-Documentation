using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlVT.xaml
    /// </summary>
    public partial class CtrlVT : UserControl
    {
        public CtrlVT()
        {
            InitializeComponent();
            DataContext = new CtrlVTVM();
        }
    }
}

using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlPSTN.xaml
    /// </summary>
    public partial class CtrlPSTN : UserControl
    {
        public CtrlPSTN()
        {
            InitializeComponent();
            DataContext = new CtrlPSTNVM();
        }
    }
}

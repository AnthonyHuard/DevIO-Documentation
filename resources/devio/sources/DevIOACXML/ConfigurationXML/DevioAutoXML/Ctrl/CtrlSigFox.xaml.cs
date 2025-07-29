using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlSigFox.xaml
    /// </summary>
    public partial class CtrlSigFox : UserControl
    {
        public CtrlSigFox()
        {
            InitializeComponent();
            DataContext = new CtrlSigFoxVM();
        }
    }
}

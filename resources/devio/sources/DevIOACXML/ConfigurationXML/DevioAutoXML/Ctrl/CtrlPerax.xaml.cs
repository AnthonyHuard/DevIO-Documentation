using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlPerax.xaml
    /// </summary>
    public partial class CtrlPerax : UserControl
    {
        public CtrlPerax()
        {
            InitializeComponent();
            DataContext = new CtrlPeraxVM();
        }
    }
}

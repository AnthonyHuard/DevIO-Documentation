using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlRAS.xaml
    /// </summary>
    public partial class CtrlRAS : UserControl
    {
        public CtrlRAS()
        {
            InitializeComponent();
            DataContext = new CtrlRASVM();
        }
    }
}

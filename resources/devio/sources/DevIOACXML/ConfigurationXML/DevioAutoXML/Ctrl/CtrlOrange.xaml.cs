using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlOrange.xaml
    /// </summary>
    public partial class CtrlOrange : UserControl
    {
        public CtrlOrange()
        {
            InitializeComponent();
            DataContext = new CtrlOrangeVM();
        }
    }
}

using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlPCText.xaml
    /// </summary>
    public partial class CtrlPCText : UserControl
    {
        public CtrlPCText()
        {
            InitializeComponent();
            DataContext = new CtrlPCTextVM();
        }
    }
}

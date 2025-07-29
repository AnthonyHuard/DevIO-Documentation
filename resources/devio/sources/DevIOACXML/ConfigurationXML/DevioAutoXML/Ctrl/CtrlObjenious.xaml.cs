using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlObjenious.xaml
    /// </summary>
    public partial class CtrlObjenious : UserControl
    {
        public CtrlObjenious()
        {
            InitializeComponent();
            DataContext = new CtrlObjeniousVM();
        }
    }
}

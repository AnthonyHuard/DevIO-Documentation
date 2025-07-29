using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlNULL.xaml
    /// </summary>
    public partial class CtrlNULL : UserControl
    {
        public CtrlNULL()
        {
            InitializeComponent();
            DataContext = new CtrlNULLVM();
        }
    }
}

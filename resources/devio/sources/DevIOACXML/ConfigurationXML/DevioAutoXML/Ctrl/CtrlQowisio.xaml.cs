using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlQowision.xaml
    /// </summary>
    public partial class CtrlQowisio : UserControl
    {
        public CtrlQowisio()
        {
            InitializeComponent();
            DataContext = new CtrlObjeniousVM();
        }
    }
}
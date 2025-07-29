using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlChannel.xaml
    /// </summary>
    public partial class CtrlChannel : UserControl
    {
        public CtrlChannel()
        {
            InitializeComponent();
            DataContext = new CtrlChannelVM();
        }
    }
}

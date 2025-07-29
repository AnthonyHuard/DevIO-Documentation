using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlSmsSofrel.xaml
    /// </summary>
    public partial class CtrlSmsSofrel : UserControl
    {
        public CtrlSmsSofrel()
        {
            InitializeComponent();
            DataContext = new CtrlSmsSofrelVM();
        }
    }
}

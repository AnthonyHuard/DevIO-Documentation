using System.Windows.Controls;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour CtrlParisHabitat.xaml
    /// </summary>
    public partial class CtrlParisHabitat : UserControl
    {
        public CtrlParisHabitat()
        {
            InitializeComponent();
            DataContext = new CtrlParisHabitatVM();
        }
    }
}
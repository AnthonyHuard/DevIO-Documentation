using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using WpfUtils;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            InitializeComponent();
            DataContext = new MainWindowVM();
            ((IViewModel)DataContext).View = WpfUtils.ViewFactory.CreateView(this);
        }

        private void MainWindow_Closing(object sender, System.ComponentModel.CancelEventArgs e)
        {
            // annule la fermeture si clic sur croix
            MainWindowVM mainWindowVM = DataContext as MainWindowVM;
            if (mainWindowVM != null)
            {
                if (mainWindowVM.exit == false)
                {
                    if (mainWindowVM.EnabledWork == false)
                        e.Cancel = true;
                }
            }
        }

        private void Historical_MouseDoubleClick(object sender, MouseButtonEventArgs e)
        {
            ListViewItem item = sender as ListViewItem;
            Entities.Parameter historical = item.Content as Entities.Parameter;

            MainWindowVM mainWindowVM = DataContext as MainWindowVM;
            if (mainWindowVM != null)
                mainWindowVM.CommandHistorical.Execute(historical);

        }

        private void gvTransformation_Click(object sender, RoutedEventArgs e)
        {
            CheckBox cb = sender as CheckBox;
            // annule le clic sur la checkbox de l'historique
            if (cb.IsChecked == true)
                cb.IsChecked = false;
            else
                cb.IsChecked = true;
        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            GenericCtrl.Init();
            LacbusCtrl.Init();
            NapbusCtrl.Init();
            SincomCtrl.Init();
            EDUCtrl.Init();
            SqlCtrl.Init();
            TrendCtrl.Init();
            WitnetCtrl.Init();
        }
    }
}

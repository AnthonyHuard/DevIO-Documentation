using System;
using System.IO;
using System.Linq;
using System.Windows;
using WpfUtils;
using System.Threading;
using System.Globalization;

namespace DevioAutoXML
{
    /// <summary>
    /// Logique d'interaction pour App.xaml
    /// </summary>
    public partial class App : Application
    {
        private System.Threading.Mutex m_mutexOnlyOneInstance;

        protected override void OnStartup(StartupEventArgs e)
        {
            base.OnStartup(e);

            // un seul process par base Devio sur le poste local donc gestion par rapport aux arguments
            // 1 seul sans l'argument PATH_BASE, et 1 seul par PATH_BASE différent
            string nickname = "";
            int count = e.Args.Count();
            for (int i = 0; i < count; i++)
            {
                if (e.Args[i] == MainWindowVM.ARG_PATHBASE)
                {
                    if ((i + 1) < count)
                        nickname = e.Args[i + 1];
                    break;
                }
            }

            m_mutexOnlyOneInstance = new System.Threading.Mutex(false, "technilog.com.DevioAutoXML" + nickname);
            if (m_mutexOnlyOneInstance.WaitOne(TimeSpan.FromSeconds(0), false))
            {
                //
            }
            else
            {
                m_mutexOnlyOneInstance.Dispose();
                m_mutexOnlyOneInstance = null;
                Shutdown();
            }

            CultureHelper.UseCurrentCulture();
            // Pour forcer la version anglaise :
            //Thread.CurrentThread.CurrentUICulture = CultureInfo.CreateSpecificCulture("en");
        }

        protected override void OnExit(ExitEventArgs e)
        {
            base.OnExit(e);

            if (m_mutexOnlyOneInstance != null)
            {
                m_mutexOnlyOneInstance.Dispose();
                m_mutexOnlyOneInstance = null;
            }
        }

        private void Application_DispatcherUnhandledException(object sender, System.Windows.Threading.DispatcherUnhandledExceptionEventArgs e)
        {
            string log = string.Format("{0:G} : {1}", DateTime.Now, e.Exception);
            StreamWriter logStreamW = new StreamWriter(Environment.CurrentDirectory + "\\DevioAutoXML.log", true);
            logStreamW.Write(log);
            logStreamW.Flush();
            logStreamW.Close();
            MessageBox.Show(e.Exception.Message, "Erreur fatale", MessageBoxButton.OK, MessageBoxImage.Error);
        }
    }
}

using System;
using System.Windows;
using WPF.MDI;
using System.Collections.Generic;
using System.Linq;
using System.Text;
namespace WpfUtils
{
    /// <summary>
    /// Permet aux ViewModels de controler leur fenêtre.
    /// </summary>
    public interface IView
    {
        /// <summary>
        /// Obtient la fenêtre qui contient la View.
        /// </summary>
        Window OwnerWindow { get; }

        /// <summary>
        /// Ferme la View.
        /// </summary>
        void Close();
    }

    /// <summary>
    /// View dans une fenêtre WPF.
    /// </summary>
    public class WindowView : IView
    {
        public WindowView(Window window)
        {
            this.window = window;
        }

        public Window OwnerWindow
        {
            get { return window; }
        }

        public void Close()
        {
            window.Close();
        }

        private Window window;
    }
    /// <summary>
    /// View dans une fenêtre MDI enfant.
    /// </summary>
    public class MdiChildView : WpfUtils.IView
    {
        public MdiChildView(MdiChild mdiChild)
        {
            this.mdiChild = mdiChild;
            this.ownerWindow = mdiChild.TryFindParent<Window>();
        }

        public Window OwnerWindow
        {
            get { return ownerWindow; }
        }

        public void Close()
        {
            mdiChild.Close();
        }

        private Window ownerWindow;
        private MdiChild mdiChild;
    }

    /// <summary>
    /// Permet d'obtenir des objets <see cref="IView"/>.
    /// </summary>
    static public class ViewFactory
    {
        /// <summary>
        /// Créer un objet <see cref="IView"/> adapté à <paramref name="dependencyObject"/>.
        /// </summary>
        /// <param name="dependencyObject"><see cref="DependencyObject"/> contenu dans une fenêtre dont on veut obtenir la <see cref="IView"/>.</param>
        /// <returns>La IView adaptée à <paramref name="dependencyObject"/>.</returns>
        static public IView CreateView(DependencyObject dependencyObject)
        {
            MdiChild mdiChild = dependencyObject as MdiChild;
            if (mdiChild == null)
                mdiChild = dependencyObject.TryFindParent<MdiChild>();

            if (mdiChild != null)
                return new MdiChildView(mdiChild);

            Window window = dependencyObject as Window;
            if (window == null)
                window = dependencyObject.TryFindParent<Window>();

            if (window != null)
                return new WindowView(window);

            throw new ArgumentException("'dependencyObject' n'est pas dans une fenêtre.");
        }
    }
}

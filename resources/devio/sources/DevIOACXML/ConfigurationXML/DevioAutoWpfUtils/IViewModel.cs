using System;
using System.Windows;

namespace WpfUtils
{
    /// <summary>
    /// Permet aux fenêtres de se faire connaitre de leur ViewModel.
    /// </summary>
    public interface IViewModel
    {
        /// <summary>
        /// View du ViewModel.
        /// </summary>
        IView View { get; set; }
    }

    /// <summary>
    /// Permet aux fenêtres de prevenir leur ViewModel qu'elles ont reçu ou perdu le focus.
    /// </summary>
    public interface IFocusableViewModel : IViewModel
    {
        /// <summary>
        /// Appelé quand la View du ViewModel a reçu le focus.
        /// </summary>
        void OnViewGotFocus(object sender, RoutedEventArgs e);

        /// <summary>
        /// Appelé quand la View du ViewModel a perdu le focus.
        /// </summary>
        void OnViewLostFocus(object sender, RoutedEventArgs e);
    }

    /// <summary>
    /// Permet aux fenêtres de prevenir leur ViewModel qu'elles sont sur le point d'être fermées.
    /// </summary>
    public interface IClosableViewModel : IViewModel
    {
        /// <summary>
        /// Appelé quand la View du ViewModel est sur le point d'être fermée.
        /// </summary>
        void OnViewClosing(object sender, System.ComponentModel.CancelEventArgs e);
    }

    /// <summary>
    /// Permet aux fenêtres de prevenir leur ViewModel qu'elles ont été déssinées pour la 1ère fois.
    /// </summary>
    public interface IContentRenderedViewModel : IViewModel
    {
        /// <summary>
        /// Appelé quand la View du ViewModel vient d'être déssinée pour la 1ère fois.
        /// </summary>
        void OnViewContentRendered(object sender, EventArgs e);
    }

    /// <summary>
    /// Permet aux fenêtres d'obtenir leur titre depuis leur ViewModel.
    /// </summary>
    public interface ITitleableViewModel : IViewModel
    {
        string ViewTitle { get; }
    }
}

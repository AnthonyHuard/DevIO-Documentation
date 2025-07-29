using System.Windows;

namespace WpfUtils
{
    public static class CultureHelper
    {
        /// <summary>
        /// Utilise la culture définie par le système d'exploitation.
        /// </summary>
        public static void UseCurrentCulture()
        {
            FrameworkElement.LanguageProperty.OverrideMetadata(
                typeof(FrameworkElement),
                new FrameworkPropertyMetadata(
                    System.Windows.Markup.XmlLanguage.GetLanguage(System.Globalization.CultureInfo.CurrentCulture.IetfLanguageTag)));
        }
    }
}

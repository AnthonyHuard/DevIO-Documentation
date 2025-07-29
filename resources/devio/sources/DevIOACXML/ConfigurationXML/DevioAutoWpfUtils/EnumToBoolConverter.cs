using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows.Data;

namespace WpfUtils
{
    /// <summary>
    /// Convertisseur d'enum en bool?.
    /// Utilisé pour binder les boutons radio avec une propriété de type enum.
    /// </summary>
    [ValueConversion(typeof(Enum), typeof(bool?))]
    public class EnumToBoolConverter : IValueConverter
    {
        #region Implémentation de IValueConverter

        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            string modeAcquisition = ((Enum)value).ToString();
            string valeurDemande = (string)parameter;
            return modeAcquisition == valeurDemande;
        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            if ((bool)value)
            {
                string valeurDemande = (string)parameter;
                return Enum.Parse(targetType, valeurDemande, true);
            }
            else
            {
                // Normallement, on arrive pas ici, car ConvertBack n'est appelé que quand on clique sur un bouton radio,
                // ce qui implique que (bool)value == true.
                return null;
            }
        }

        #endregion Implémentation de IValueConverter
    }
}

using System;
using System.ComponentModel;
using System.Reflection;
using System.Windows.Data;

namespace WpfUtils
{
    /// <summary>
    /// Convertisseur d'enum en chaine.
    /// Si la valeur de l'enum est décorée avec l'attribut <see cref="DescriptionAttribute"/>,
    /// retourne la description stockée dans l'attribut,
    /// sinon retourne la représentation en chaine de la valeur de l'enum.
    /// </summary>
    [ValueConversion(typeof(Enum), typeof(string))]
    public class EnumValueDescriptionConverter : IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            if (value is Enum == false)
                throw new ArgumentException("La valeur doit être de type Enum.", "value");

            string enumValueString = ((Enum)value).ToString();
            FieldInfo fieldInfo = value.GetType().GetField(enumValueString);

            object[] descriptionAttributes = fieldInfo.GetCustomAttributes(typeof(DescriptionAttribute), false);
            if (descriptionAttributes.Length == 0)
                return enumValueString;

            return ((DescriptionAttribute)descriptionAttributes[0]).Description;
        }

        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            throw new NotImplementedException();
        }
    }
}

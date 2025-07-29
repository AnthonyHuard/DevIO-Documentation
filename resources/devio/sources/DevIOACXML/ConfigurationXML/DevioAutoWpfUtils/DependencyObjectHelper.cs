using System.Windows;
using System.Windows.Media;

namespace WpfUtils
{
    /// <summary>
    /// Fournit des methodes d'extension à <see cref="DependencyObject"/>.
    /// </summary>
    static public class DependencyObjectHelper
    {
        /// <summary>
        /// Obtient l'ancêtre de type <typeparamref name="T"/> le plus proche de <paramref name="dependencyObject"/>.
        /// </summary>
        /// <typeparam name="T">Le type de l'ancêtre.</typeparam>
        /// <param name="dependencyObject">Object dont on cherche l'ancêtre.</param>
        /// <returns>Ancêtre de <paramref name="dependencyObject"/>.</returns>
        static public T TryFindParent<T>(this DependencyObject dependencyObject)
             where T : DependencyObject
        {
            DependencyObject dependencyObjectParent = dependencyObject.GetParentObject();
            if (dependencyObjectParent == null)
                return null;

            T parent = dependencyObjectParent as T;

            if (parent != null)
            {
                return parent;
            }
            else
            {
                return dependencyObjectParent.TryFindParent<T>();
            }
        }

        /// <summary>
        /// Obtient le parent d'un DependencyObject;
        /// </summary>
        /// <param name="dependencyObject">Object dont on cherche le parent.</param>
        /// <returns>Parent de <paramref name="dependencyObject"/>.</returns>
        static public DependencyObject GetParentObject(this DependencyObject dependencyObject)
        {
            if (dependencyObject == null)
                return null;

            // Si dependencyObject est un ContentElement
            ContentElement contentElement = dependencyObject as ContentElement;
            if (contentElement != null)
            {
                DependencyObject parent = ContentOperations.GetParent(contentElement);
                if (parent != null)
                    return parent;

                // Si dependencyObject est un FrameworkContentElement
                FrameworkContentElement frameworkContentElement = contentElement as FrameworkContentElement;
                if (frameworkContentElement == null)
                    return null;

                return frameworkContentElement.Parent;
            }

            // Si dependencyObject est un FrameworkElement
            FrameworkElement frameworkElement = dependencyObject as FrameworkElement;
            if (frameworkElement != null)
            {
                DependencyObject parent = frameworkElement.Parent;
                if (parent != null)
                    return parent;
            }

            // Si dependencyObject est un Visual ou un Visual3D
            return VisualTreeHelper.GetParent(dependencyObject);
        }
    }
}

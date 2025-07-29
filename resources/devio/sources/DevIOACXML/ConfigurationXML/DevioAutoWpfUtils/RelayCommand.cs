using System;
using System.Diagnostics;
using System.Windows.Input;

namespace WpfUtils
{
    /// <summary>
    /// Relaye <see cref="Execute"/> et <see cref="CanExecute"/> à un autre objet via des délégués.
    /// Par défaut, <see cref="CanExecute"/> retourne true.
    /// </summary>
    public class RelayCommand : ICommand
    {
        /// <summary>
        /// Délégué chargé de l'execution de la commande.
        /// </summary>
        private readonly Action<object> execute;

        /// <summary>
        /// Délégué chargé d'autoriser l'execution de la commande.
        /// </summary>
        private readonly Func<object, bool> canExecute;

        /// <summary>
        /// Construit un objet RelayCommand qui autorise toujours l'execution de la commande.
        /// </summary>
        /// <param name="execute">Délégué chargé de l'execution de la commande.</param>
        /// <exception cref="ArgumentNullException">Si <paramref name="execute"/> est null.</exception>
        public RelayCommand(Action<object> execute)
            : this(execute, null)
        {
        }

        /// <summary>
        /// Construit un objet RelayCommand.
        /// </summary>
        /// <param name="execute">Délégué chargé de l'execution de la commande.</param>
        /// <param name="canExecute">Délégué chargé d'autoriser l'execution de la commande.</param>
        /// <exception cref="ArgumentNullException">Si <paramref name="execute"/> est null.</exception>
        public RelayCommand(Action<object> execute, Func<object, bool> canExecute)
        {
            if (execute == null)
                throw new ArgumentNullException("execute");

            this.execute = execute;
            this.canExecute = canExecute;
        }

        /// <summary>
        /// Déclenche l'évènement <see cref="CanExecuteChanged" /> de toutes les commandes.
        /// </summary>
        static public void RaiseCanExecuteChanged()
        {
            CommandManager.InvalidateRequerySuggested();
        }

        #region ICommand Membres

        /// <summary>
        /// Se produit lorsque des modifications influent sur l'exécution de la commande.
        /// </summary>
        public event EventHandler CanExecuteChanged
        {
            add
            {
                if (canExecute != null)
                    CommandManager.RequerySuggested += value;
            }

            remove
            {
                if (canExecute != null)
                    CommandManager.RequerySuggested -= value;
            }
        }

        /// <summary>
        /// Définit la méthode qui détermine si la commande peut s'exécuter dans son état actuel.
        /// </summary>
        /// <param name="parameter">
        /// Données utilisées par la commande.
        /// Si la commande ne requiert pas que les données soient passées, cet objet peut avoir la valeur null.
        /// </param>
        /// <returns>true si cette commande peut être exécutée ; sinon false.</returns>
        public bool CanExecute(object parameter)
        {
            return canExecute == null ? true : canExecute(parameter);
        }

        /// <summary>
        /// Définit la méthode à appeler lorsque la commande est appelée.
        /// </summary>
        /// <param name="parameter">
        /// Données utilisées par la commande.
        /// Si la commande ne requiert pas que les données soient passées, cet objet peut avoir la valeur null.
        /// </param>
        public void Execute(object parameter)
        {
            execute(parameter);
        }

        #endregion
    }
}
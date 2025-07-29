using System;
using System.Windows;
using WpfUtils;

namespace DevioAutoXML
{
    class CtrlChannelVM : BindableObject, IViewModel
    {
        #region constructeur
        public CtrlChannelVM()
        {
        }
        #endregion

        #region propriétés
        private bool isEnabled = false;
        public bool IsEnabled
        {
            get { return isEnabled; }
            set
            {
                isEnabled = value;
                RaisePropertyChanged("IsEnabled");
            }
        }

        private string labelChannel = "";
        public string LabelChannel
        {
            get { return labelChannel; }
            set
            {
                labelChannel = value;
                RaisePropertyChanged("LabelChannel");
            }
        }
        #endregion

        #region Implémentation de IViewModel
        public IView View
        {
            get;
            set;
        }
        #endregion
    }
}

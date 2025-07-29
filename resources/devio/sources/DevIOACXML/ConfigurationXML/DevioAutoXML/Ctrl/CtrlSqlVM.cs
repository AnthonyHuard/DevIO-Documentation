using System;
using WpfUtils;
using System.Windows;
using System.Runtime.InteropServices;
using System.Text;

namespace DevioAutoXML
{
    class CtrlSqlVM : BindableObject, IViewModel
    {
        private Visibility visibility = Visibility.Collapsed;
        public Visibility Visibility
        {
            get { return visibility; }
            set
            {
                visibility = value;
                RaisePropertyChanged("Visibility");
            }
        }
        private Visibility authvisibility = Visibility.Collapsed;
        public Visibility Authvisibility
        {
            get { return authvisibility; }
            set
            {
                authvisibility = value;
                RaisePropertyChanged("Authvisibility");
            }
        }
        private Visibility myVisibility = Visibility.Collapsed;
        public Visibility MyVisibility
        {
            get
            { return myVisibility; }

            set
            {
                myVisibility = value;
                RaisePropertyChanged("MyVisibility");
            }
        }
        private Visibility siteVisibility = Visibility.Collapsed;
        public Visibility SiteVisibility
        {
            get
            { return siteVisibility; }

            set
            {
                siteVisibility = value;
                RaisePropertyChanged("SiteVisibility");
            }
        }

        private Visibility apiVisibility = Visibility.Collapsed;
        public Visibility ApiVisibility
        {
            get
            { return apiVisibility; }

            set
            {
                apiVisibility = value;
                RaisePropertyChanged("ApiVisibility");
            }
        }

        private string textIdent = "";
        public string TextIdent
        {
            get { return textIdent; }
            set
            {
                textIdent = value;
                RaisePropertyChanged("TextIdent");
            }
        }
        private bool enabledIdentification = false;
        public bool EnabledIdentification
        {
            get { return enabledIdentification; }
            set
            {
                enabledIdentification = value;
                RaisePropertyChanged("EnabledIdentification");
            }
        }
       
        private string textUser = "";
        public string TextUser
        {
            get { return textUser; }
            set
            {
                textUser = value;
                RaisePropertyChanged("TextUser");
            }
        }

        private string textPwd = "";
        public string TextPwd
        {
            get { return textPwd; }
            set
            {
                if (textPwd == value)
                    return;
                textPwd = value;
                SetPassword?.Invoke(textPwd);
                RaisePropertyChanged("TextPwd");
            }
        }

        private string tableName = "";
        public string TableName
        {
            get { return tableName; }
            set
            {
                tableName = value;
            }
        }

        private string modeName = "";
        public string ModeName
        {
            get { return modeName; }
            set
            {
                modeName = value;
            }
        }
        private string authmode = "";
        public string Authmode
        {
            get { return authmode; }
            set
            {
                authmode = value;
            }
        }
        public delegate void SetPasswordDelegate(string pwd);
        public SetPasswordDelegate SetPassword { get; set; }

        #region fonctions
        public bool PinAddressGet(ref string user, ref string password, ref string address, bool message)
        {
            if (Authmode !="Error")
            {
                if ((Authmode == "Sql" && textUser != "") || Authmode == "Win")
                {
                    if (modeName == "Kerwin" || modeName == "Topkapi" || modeName == "Total")
                    {
                        user = TextUser;
                        password = TextPwd;
                        address = TextIdent;
                        return true;
                    }
                    else
                    {
                        if (tableName != "")
                        {
                            user = TextUser;
                            password = TextPwd;
                            address = TableName;

                            if (EnabledIdentification)
                            {
                                address += "|";
                                address += TextIdent;
                            }

                            return true;
                        }
                        else
                        {
                            MessageBox.Show("Name Table missing in Model_Equipment parameters", "SQL", MessageBoxButton.OK, MessageBoxImage.Warning);
                        }
                    }
                }
                else
                {
                    if (message)
                        MessageBox.Show("User Missing", "Sql", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            }
            else 
            {
                MessageBox.Show("Authentication mode missing or incorrect", "SQL", MessageBoxButton.OK, MessageBoxImage.Warning);
            }
            return false;
        }

        private void SetAddress(string address)
        {  
            if (EnabledIdentification)
            {
                int foundT = address.IndexOf("|");

                if (foundT >= 0)
                {
                    TextIdent = address.Substring(foundT + 1);
                }
            }
            else
            {
                TextIdent = address;
            }
        }

        public void PinAddressSet(string user, string password, string address)
        {
            try
            {
                if (Authmode == "Win")
                {
                    TextUser = "";
                    TextPwd  = "";
                }
                else
                {
                    TextUser = user;
                    TextPwd  = password;
                }
                SetAddress(address);
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "SQL", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        public void SetTableName(string parameters)
        {
            try
            {
                    int foundT = parameters.IndexOf("-TABN");

                    if (foundT >= 0)
                    {
                        tableName = parameters.Substring(foundT + 5).Trim();

                        foundT = tableName.IndexOf("-ID");

                        if (foundT >= 0)
                        {
                            tableName = tableName.Substring(0, foundT);

                            foundT = tableName.IndexOf(" ");

                            if (foundT >= 0)
                            {
                                tableName = tableName.Substring(0, foundT);
                            }
                        }
                        else
                        {
                            foundT = tableName.IndexOf(" ");

                            if (foundT >= 0)
                            {
                                tableName = tableName.Substring(0, foundT);
                            }
                        }
                    }
                    else
                    {
                        MessageBox.Show("Name Table missing in Model_Equipment parameters", "SQL", MessageBoxButton.OK, MessageBoxImage.Warning);
                    }
             
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "SQL", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        public void SetMode(string arguments)
        {
            try
            {
                if (arguments.Contains("-MODE Kerwin"))
                {
                    modeName = "Kerwin";
                }
                else if (arguments.Contains("-MODE Topkapi"))
                {
                    modeName = "Topkapi";
                }
                else if (arguments.Contains("-MODE Total"))
                {
                    modeName = "Total";
                }
                else
                {
                    MessageBox.Show("Mode missing in Model_Equipment arguments", "SQL", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
                
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "SQL", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        public void SetAuthMode(string arguments)
        {
            try
            {
                if (arguments.Contains("-AUTH Win"))
                {
                    Authmode = "Win";
                    Authvisibility = Visibility.Collapsed;
                }
                else if (arguments.Contains("-AUTH Sql"))
                {
                    Authmode = "Sql";
                    Authvisibility = Visibility.Visible;
                }
                else
                {
                    Authmode = "Error";
                    Authvisibility = Visibility.Visible;
                    MessageBox.Show("Authentication mode missing or incorrect", "SQL", MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), "SQL", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
         public bool VirtualCallAddressGet(ref string callAddress)
        {
            callAddress = "";
            return true;
        }

        public void VirtualCallAddressSet(string callAddress)
        {
        }

        public string PreferedTool
        {
            get { return Translations.MainWindow.Discovery; }
        }

        public void CtrlInterface(ref string preferedTool, string user, string password, string address, 
            string virtualCallAddress, string parameters, string arguments)
        {
            Visibility = Visibility.Visible;
            if (arguments.Contains("-MODE Kerwin"))
            {
                SiteVisibility = Visibility.Visible;
                ApiVisibility = Visibility.Collapsed;
                MyVisibility = Visibility.Collapsed;
                SetMode(arguments);
            }
            else if (arguments.Contains("-MODE Topkapi"))
            {
                SiteVisibility = Visibility.Collapsed;
                ApiVisibility = Visibility.Visible;
                MyVisibility = Visibility.Collapsed;
                SetMode(arguments);
            }
            else if (arguments.Contains("-MODE Total"))
            {
                SiteVisibility = Visibility.Collapsed;
                ApiVisibility = Visibility.Collapsed;
                MyVisibility = Visibility.Collapsed;
                EnabledIdentification = true;
                SetMode(arguments);
            }
            else if (parameters.Contains("-ID"))
            {
                SiteVisibility = Visibility.Collapsed;
                ApiVisibility = Visibility.Collapsed;
                MyVisibility = Visibility.Visible;
                EnabledIdentification = true;
                SetTableName(parameters);
            }
            else
            {
                SiteVisibility = Visibility.Collapsed;
                ApiVisibility = Visibility.Collapsed;
                MyVisibility = Visibility.Collapsed;
                SetTableName(parameters);
            }
            SetAuthMode(arguments);
            PinAddressSet(user, password, address);
            VirtualCallAddressSet(virtualCallAddress);
            preferedTool = PreferedTool;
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

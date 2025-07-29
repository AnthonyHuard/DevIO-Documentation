#define TEST

using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Configuration;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Windows;
using System.Windows.Threading;
using System.Xml;
using System.Xml.XPath;
using System.Xml.Xsl;
using DevioAutoXML.Entities;
using Microsoft.Win32;
using WpfUtils;
using System.Resources;
using System.Security.Cryptography;

namespace DevioAutoXML
{
    class MainWindowVM : BindableObject, IViewModel
    {
        private const string REG_PATH_DEVIO = @"SOFTWARE\TECHNILOG\DevIOParameters\DEVIOSRV";
        private const string REG_KEY_PATHBASE = "PATH_BASE";
        private const string REG_KEY_ARGUMENTS = "ARGUMENTS";
        private const string ARG_PATHXML = "-PATH_XML";
        private const string ARG_PATHMODELS = "-PATH_MODELS";
        public const string ARG_PATHBASE = "-PATH_BASE";
        public const string ARG_UNICITY = "-UNICITY";
        private const string ARG_DEBUG = "-DEBUG";
        private const string ARG_NOTZ = "-NO_TZ";
        private const string FILE_DEVIO_ARG = "ServerStartArg.txt";
        private const string DEF_END_PATH_XML = "_XML";
        private const string EXTENSION_SDF = ".sdf";

        public const string ARG_P1 = "-p1 ";
        public const string ARG_P2 = "-p2 ";

        public const string SEPARATOR_IP_PORT = ":";
        public const string TCP_SERVER = "S";
        public const string TCP_CLIENT = "C";

        private const string xmlDefaultExt = "*" + EXTENSION_XML;
        private const string xmlFilter = "(" + EXTENSION_XML + ")|" + xmlDefaultExt;

        private const string SEPARATOR_FILEFLAG = "_";

        public bool exit = false;
        private bool designSkipAction = false;
        private bool debugUnit = false;

        private string initialDirImport = "";
        private string initialDirWriteTZ = "";
        private string initialDirManualAC = "";
        private string initialDirConversion = "";
        private string dirRequest;
        private string fileWork;

        public const string LV_VALUE_TRANSFORMATION_YES = "x";
        public const string LV_VALUE_TRANSFORMATION_NO = "";

        private DispatcherTimer timerCheckXmlEnded;
        private WorkingStatus workingTimer = WorkingStatus.NOTHING;

        enum KindCallAddress
        {
            NULL,
            PSTN,
            TCPIP,
            RAS,
            MAX,
        }

        enum WorkingStatus
        {
            NOTHING,
            DISCOVERY,
            IMPORT,
            UPDATE,
            DELETE,
            TZ_READ,
            TZ_WRITE,
            XSLT_TRANSFORMATION,
            XSLT_CONVERSION,
            XSLT_CONVERSION_MANUAL,
            ERROR_DB,
        }

        public enum ImportTools
        {
            None = -1,
            Discovery,
            SIGFOX,
            SOFTOOLS,
            PCTEXT,
            PERAX,
            VT,
            SMS_SOFREL,
            IJINUS,
            TBOX,
            SCVARSET,
            LERNE,
            CSVImport,
            S7,
            KEP_S7,
            KEP_FOCAS,
            ORANGE,
            OPCUA,
            WMC,
            LW,
            BACnet,
            MAX,
        }

        public enum FilterColumn
        {
            None = -1,
            EqName,
            EqAddress,
            Login,
            Password,
            Template,
            Transform,
            Tool,
            ImportedFile,
            Conversion,
            CallAddress,
            Base,
            MAX,
        }

        #region constructeur destructeur
        public MainWindowVM()
        {
            //traitements des arguments
            ArgumentsAnalysis();

            if (designSkipAction)
                return;

            commandExit = new RelayCommand(executeExit);
            commandPathModels = new RelayCommand(executePathModels);
            commandPathXML = new RelayCommand(executePathXML);
            commandDiscoveryImport = new RelayCommand(executeDiscoveryImport);
            commandDelete = new RelayCommand(executeDelete);
            commandPathFile = new RelayCommand(executePathFile);
            commandManualAC = new RelayCommand(executeManualAC);
            commandConversion = new RelayCommand(executeConversion);
            commandReadTZ = new RelayCommand(executeReadTZ);
            commandWriteTZ = new RelayCommand(executeWriteTZ);
            commandErase = new RelayCommand(executeErase);
            commandHistorical = new RelayCommand(executeHistorical);
            commandFilter = new RelayCommand(executeFilter);

            // Création des controles types canaux
            CtrlPSTNVM = new CtrlPSTNVM[(int)DevioConst.MAX_CALL_OUTGOING];
            CtrlTCPIPVM = new CtrlTCPIPVM[(int)DevioConst.MAX_CALL_OUTGOING];
            CtrlRASVM = new CtrlRASVM[(int)DevioConst.MAX_CALL_OUTGOING];
			CtrlNULLVM = new CtrlNULLVM[(int)DevioConst.MAX_CALL_OUTGOING];
            CtrlChannelVM = new CtrlChannelVM[(int)DevioConst.MAX_CALL_OUTGOING];

            // initialisation des controles types canaux
            for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
            {
                CtrlPSTNVM[i] = new CtrlPSTNVM(i);
                CtrlPSTNVM[i].CallBackChangePhone += ChangePhone;

                CtrlTCPIPVM[i] = new CtrlTCPIPVM(i);
                CtrlTCPIPVM[i].CallBackChangeIP += ChangeIP;
                CtrlTCPIPVM[i].CallBackChangePort += ChangePort;

                CtrlRASVM[i] = new CtrlRASVM(i);
                CtrlRASVM[i].CallBackChangeAddress += ChangeRAS;

                CtrlNULLVM[i] = new CtrlNULLVM(i);
                CtrlNULLVM[i].CallBackChangeCallAddress += ChangeCallAddress;

                CtrlChannelVM[i] = new CtrlChannelVM();
                CtrlChannelVM[i].LabelChannel = string.Format(Translations.MainWindow.ChannelPrompt, i + 1);
            }

            // liste des outils
            ToolItemsSource = new string[(int)ImportTools.MAX];
            for (ImportTools i = 0; i < ImportTools.MAX; i++)
                ToolItemsSource[(int)i] = ConvertEnumValueDescriptionImportTools(i);

            // liste des filtres
            FilterItemsSource = new string[(int)FilterColumn.MAX];
            for (FilterColumn i = 0; i < FilterColumn.MAX; i++)
                FilterItemsSource[(int)i] = ConvertEnumValueDescriptionFilterColumn(i);

            // timer pour vérification de la fin d'une opération sans démarrage
            timerCheckXmlEnded = new DispatcherTimer();
            timerCheckXmlEnded.Tick += CheckXmlEnded;
            timerCheckXmlEnded.Interval = TimeSpan.FromMilliseconds(500);

            // timer de clignotement de l'affichage du traitement en cours
            timerWorkingStatus = new Timer(new TimerCallback(WorkingStatusVisibility), null, 0, 500);

            // init des xsl de conversion
            ConversionListInit();

            // init des repertoires
            DirectoriesInit();

            // ne peut pas travailler !!!
            if (textPathBase != "")
            {
                if (textPathXML != "")
                    ChangeDirXML(textPathXML);

                if (textPathModels != "")
                    ChangeDirModels(textPathModels);

                // migration des données de l'éventuelle ancienne base
                // passage des call spécifiques à 8 call distincts
                string filename = Directory.GetCurrentDirectory() + "\\App_Data\\DevioAutoXML";
                if (File.Exists(filename + EXTENSION_SDF))
                {
                    using (DevioAutoXMLContext db = new DevioAutoXMLContext())
                    {
                        try
                        {
                            IQueryable<Historical> request = from field in db.Historicals
                                                             orderby field.Id
                                                             select field;
                            if (request.Count() > 0)
                            {
                                using (DevioAutoXML2Context db2 = new DevioAutoXML2Context())
                                {
                                    foreach (Historical record in request)
                                    {
                                        Entities.Parameter entity = new Entities.Parameter();

                                        entity.Id = Guid.NewGuid();
                                        entity.Mnemonic = record.Mnemonic;
                                        entity.Model = record.Model;
                                        entity.IEquipment = record.IEquipment;
                                        entity.User = record.User;
                                        entity.Password = record.Password;
                                        entity.Address = record.Address;
                                        entity.Tool = record.Tool;
                                        entity.PathFile = record.PathFile;
                                        entity.Transformation = record.Transformation;
                                        entity.Conversion = record.Conversion;
                                        entity.PathBase = record.PathBase;
                                        entity.PathModels = record.PathModels;
                                        entity.PathXML = record.PathXML;
                                        entity.FileUnicity = record.FileUnicity;
                                        entity.CallAddress1 = "";
                                        entity.CallAddress2 = "";
                                        entity.CallAddress3 = "";
                                        entity.CallAddress4 = "";
                                        entity.CallAddress5 = "";
                                        entity.CallAddress6 = "";
                                        entity.CallAddress7 = "";
                                        entity.CallAddress8 = "";
                                        entity.CallAddress9 = "";
                                        entity.CallAddress10 = "";
                                        entity.CallAddress11 = "";
                                        entity.CallAddress12 = "";
                                        entity.CallAddress13 = "";
                                        entity.CallAddress14 = "";
                                        entity.CallAddress15 = "";
                                        entity.CallAddress16 = "";

                                        // ne sait pas répartir correctement les anciennes call address
                                        // si uniquement telephone ou IP alors copie en 1
                                        // en cas d'utilisation, duplication sur les autres canaux du même type
                                        // si telephone + IP: recuperation du telephone uniquement
                                        if (record.CallPSTN != "")
                                            entity.CallAddress1 = record.CallPSTN;
                                        else
                                        {
                                            if (record.CallIP != "" && record.CallPort != "")
                                                entity.CallAddress1 = record.CallIP + SEPARATOR_IP_PORT + record.CallPort;
                                        }

                                        db2.Parameters.Add(entity);
                                        db2.SaveChanges();
                                    }
                                }
                            }
                        }
                        catch (Exception e)
                        {
                            MessageBox.Show(string.Format(Translations.MainWindow.ErrorMsg1, e.ToString()),
                                Translations.MainWindow.Error,
                                MessageBoxButton.OK,
                                MessageBoxImage.Error);
                        }
                    }

                    try
                    {
                        File.Move(filename + EXTENSION_SDF, filename + "1" + EXTENSION_SDF);
                    }
                    catch (Exception e)
                    {
                        MessageBox.Show(string.Format(Translations.MainWindow.ErrorMsg2, filename, EXTENSION_SDF, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                    }
                }

                // init des historiques
                HistoricalFilter();

                // tests debug
                if (debugUnit)
                {
                    string address = "address";
                    string p1 = "user";
                    string p2 = "pwd";
                    ctrlGenericVM.TextAddress = address;
                    ctrlGenericVM.TextP1 = p1;
                    ctrlGenericVM.TextP2 = p2;
                    TextMnemonic = "mnemo";

                    if (historicalVisibility == Visibility.Visible)
                    {
                        int? count = null;
                        using (DevioAutoXML2Context db = new DevioAutoXML2Context())
                        {
                            try
                            {
                                var request = from h in db.Parameters select h;
                                count = request.Count();
                            }
                            catch (Exception e)
                            {
                                MessageBox.Show(string.Format(Translations.MainWindow.ErrorMsg3, e.ToString()), Translations.MainWindow.Debug, MessageBoxButton.OK, MessageBoxImage.Error);
                            }
                        }
                    }
                }
            }
            else
            {
                EnabledWork = false;
                WorkingStatusMessage(WorkingStatus.ERROR_DB);
            }
        }

        ~MainWindowVM()
        {
            for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
            {
                CtrlPSTNVM[i].CallBackChangePhone -= ChangePhone;
                CtrlTCPIPVM[i].CallBackChangeIP -= ChangeIP;
                CtrlTCPIPVM[i].CallBackChangePort -= ChangePort;
                CtrlRASVM[i].CallBackChangeAddress -= ChangeRAS;
                CtrlNULLVM[i].CallBackChangeCallAddress -= ChangeCallAddress;
            }
        }
        #endregion

        #region propriétés
        private string textMnemonic = "";
        public string TextMnemonic
        {
            get { return textMnemonic; }
            set
            {
                textMnemonic = value;
                RaisePropertyChanged("TextMnemonic");
            }
        }

        private string textPathBase = "";
        public string TextPathBase
        {
            get { return textPathBase; }
            set
            {
                textPathBase = value;
                RaisePropertyChanged("TextPathBase");
            }
        }

        private string textPathModels = "";
        public string TextPathModels
        {
            get { return textPathModels; }
            set
            {
                textPathModels = value;
                RaisePropertyChanged("TextPathModels");
            }
        }

        private string textPathXML = "";
        public string TextPathXML
        {
            get { return textPathXML; }
            set
            {
                textPathXML = value;
                RaisePropertyChanged("TextPathXML");
            }
        }

        private Visibility visibilityPathModels = Visibility.Visible;
        public Visibility VisibilityPathModels
        {
            get { return visibilityPathModels; }
            set
            {
                visibilityPathModels = value;
                RaisePropertyChanged("VisibilityPathModels");
            }
        }

        private bool isEnabledPathModels = true;
        public bool IsEnabledPathModels
        {
            get { return isEnabledPathModels; }
            set
            {
                isEnabledPathModels = value;
                RaisePropertyChanged("IsEnabledPathModels");
            }
        }

        private Visibility visibilityPathXML = Visibility.Visible;
        public Visibility VisibilityPathXML
        {
            get { return visibilityPathXML; }
            set
            {
                visibilityPathXML = value;
                RaisePropertyChanged("VisibilityPathXML");
            }
        }

        private bool isEnabledPathXML = true;
        public bool IsEnabledPathXML
        {
            get { return isEnabledPathXML; }
            set
            {
                isEnabledPathXML = value;
                RaisePropertyChanged("IsEnabledPathXML");
            }
        }

        private string textPathFile = "";
        public string TextPathFile
        {
            get { return textPathFile; }
            set
            {
                textPathFile = value;
                RaisePropertyChanged("TextPathFile");
            }
        }

        private bool enabledPathFile = false;
        public bool EnabledPathFile
        {
            get { return enabledPathFile; }
            set
            {
                enabledPathFile = value;
                RaisePropertyChanged("EnabledPathFile");
            }
        }

        private const string BUTTON_CONTENT_DISCOVERY = "Discover";
        private const string BUTTON_CONTENT_IMPORT = "Import";

        private string contentDiscoveryImport = BUTTON_CONTENT_DISCOVERY;
        public string ContentDiscoveryImport
        {
            get
            {
                return Translations.MainWindow.ResourceManager.GetString(contentDiscoveryImport, Translations.MainWindow.Culture);
            }
            set
            {
                contentDiscoveryImport = value;
                RaisePropertyChanged("ContentDiscoveryImport");
            }
        }

        private bool isCheckedTransformation = false;
        public bool IsCheckedTransformation
        {
            get { return isCheckedTransformation; }
            set
            {
                isCheckedTransformation = value;
                RaisePropertyChanged("IsCheckedTransformation");
            }
        }

        private bool isCheckedFileUnicity = false;
        public bool IsCheckedFileUnicity
        {
            get { return isCheckedFileUnicity; }
            set
            {
                isCheckedFileUnicity = value;
                RaisePropertyChanged("IsCheckedFileUnicity");
            }
        }

        private bool isCheckedTimeZone = true;
        public bool IsCheckedTimeZone
        {
            get { return isCheckedTimeZone; }
            set
            {
                isCheckedTimeZone = value;
                RaisePropertyChanged("IsCheckedTimeZone");
            }
        }

        private Visibility visibilityTimeZone = Visibility.Visible;
        public Visibility VisibilityTimeZone
        {
            get { return visibilityTimeZone; }
            set
            {
                visibilityTimeZone = value;
                RaisePropertyChanged("VisibilityTimeZone");
            }
        }

        private string[] toolItemsSource { get; set; }
        public string[] ToolItemsSource
        {
            get { return toolItemsSource; }
            set
            {
                toolItemsSource = value;
                RaisePropertyChanged("ToolItemsSource");
            }
        }

        private int toolSelectedIndex = (int)ImportTools.Discovery;
        public int ToolSelectedIndex
        {
            get { return toolSelectedIndex; }
            set
            {
                toolSelectedIndex = value;
                
                if(toolSelectedIndex == (int)ImportTools.OPCUA || toolSelectedIndex == (int)ImportTools.BACnet)
                {
                    ContentDiscoveryImport = BUTTON_CONTENT_DISCOVERY;
                    EnabledPathFile = false;
                }
                else
                {
                    ContentDiscoveryImport = (toolSelectedIndex > (int)ImportTools.SIGFOX) ? BUTTON_CONTENT_IMPORT : BUTTON_CONTENT_DISCOVERY;
                    EnabledPathFile = (toolSelectedIndex > (int)ImportTools.Discovery) ? true : false;
                }
                    
                RaisePropertyChanged("ToolSelectedIndex");
            }
        }

        private string toolSelectedItem;
        public string ToolSelectedItem
        {
            get { return toolSelectedItem; }
            set
            {
                toolSelectedItem = value;
                RaisePropertyChanged("ToolSelectedItem");
            }
        }

        private string[] modelItemsSource;
        public string[] ModelItemsSource
        {
            get { return modelItemsSource; }
            set
            {
                modelItemsSource = value;
                RaisePropertyChanged("ModelItemsSource");
            }
        }

        private bool channelNull;
        private int modelSelectedIndex;
        public int ModelSelectedIndex
        {
            get { return modelSelectedIndex; }
            set
            {
                modelSelectedIndex = value;
                CtrlInterfaceEquipmentShow(modelSelectedIndex);
                CtrlInterfaceChannelShow(modelSelectedIndex, channelNull);
                RaisePropertyChanged("ModelSelectedIndex");
            }
        }

        private string modelSelectedItem;
        public string ModelSelectedItem
        {
            get { return modelSelectedItem; }
            set
            {
                modelSelectedItem = value;
                RaisePropertyChanged("ModelSelectedItem");
            }
        }

        private string[] conversionXslPath;

        private string[] conversionItemsSource { get; set; }
        public string[] ConversionItemsSource
        {
            get { return conversionItemsSource; }
            set
            {
                conversionItemsSource = value;
                RaisePropertyChanged("ConversionItemsSource");
            }
        }

        private int conversionSelectedIndex = -1;
        public int ConversionSelectedIndex
        {
            get { return conversionSelectedIndex; }
            set
            {
                conversionSelectedIndex = value;
                RaisePropertyChanged("ConversionSelectedIndex");
            }
        }

        private string conversionSelectedItem;
        public string ConversionSelectedItem
        {
            get { return conversionSelectedItem; }
            set
            {
                conversionSelectedItem = value;
                RaisePropertyChanged("ConversionSelectedItem");
            }
        }

        private string[] filterItemsSource { get; set; }
        public string[] FilterItemsSource
        {
            get { return filterItemsSource; }
            set
            {
                filterItemsSource = value;
                RaisePropertyChanged("FilterItemsSource");
            }
        }

        private int filterSelectedIndex = (int)FilterColumn.EqName;
        public int FilterSelectedIndex
        {
            get { return filterSelectedIndex; }
            set
            {
                filterSelectedIndex = value;
                RaisePropertyChanged("FilterSelectedIndex");
            }
        }

        private string filterSelectedItem;
        public string FilterSelectedItem
        {
            get { return filterSelectedItem; }
            set
            {
                filterSelectedItem = value;
                RaisePropertyChanged("FilterSelectedItem");
            }
        }

        private string textFilter = "";
        public string TextFilter
        {
            get { return textFilter; }
            set
            {
                textFilter = value;
                RaisePropertyChanged("TextFilter");
            }
        }

        private bool isCheckedFilterServer = false;
        public bool IsCheckedFilterServer
        {
            get { return isCheckedFilterServer; }
            set
            {
                isCheckedFilterServer = value;
                RaisePropertyChanged("IsCheckedFilterServer");
            }
        }

        private string textWorking = "";
        public string TextWorking
        {
            get { return textWorking; }
            set
            {
                textWorking = value;
                RaisePropertyChanged("TextWorking");
            }
        }

        private Visibility visibilityWorking = Visibility.Hidden;
        public Visibility VisibilityWorking
        {
            get { return visibilityWorking; }
            set
            {
                visibilityWorking = value;
                RaisePropertyChanged("VisibilityWorking");
            }
        }

        private bool enabledWork = true;
        public bool EnabledWork
        {
            get { return enabledWork; }
            set
            {
                enabledWork = value;
                RaisePropertyChanged("EnabledWork");
            }
        }

        private Visibility historicalVisibility = Visibility.Visible;
        public Visibility HistoricalVisibility
        {
            get { return historicalVisibility; }
            set
            {
                historicalVisibility = value;
                RaisePropertyChanged("HistoricalVisibility");
            }
        }

        private Visibility bindingDataVisibility = Visibility.Hidden;
        public Visibility BindingDataVisibility
        {
            get { return bindingDataVisibility; }
            set
            {
                bindingDataVisibility = value;
                RaisePropertyChanged("BindingDataVisibility");
            }
        }

        public string PHVersion { get; set; }
        #endregion

        #region propriétés contrôles
        private CtrlGenericVM ctrlGenericVM = new CtrlGenericVM();
        public CtrlGenericVM CtrlGenericVM
        {
            get { return ctrlGenericVM; }
            set
            {
                ctrlGenericVM = value;
                RaisePropertyChanged("CtrlGenericVM");
            }
        }

        private CtrlBacnetVM ctrlBacnetVM = new CtrlBacnetVM();
        public CtrlBacnetVM CtrlBacnetVM
        {
            get { return ctrlBacnetVM; }
            set
            {
                ctrlBacnetVM = value;
                RaisePropertyChanged("CtrlBacnetVM");
            }
        }

        private CtrlFocasVM ctrlFocasVM = new CtrlFocasVM();
        public CtrlFocasVM CtrlFocasVM
        {
            get { return ctrlFocasVM; }
            set
            {
                ctrlFocasVM = value;
                RaisePropertyChanged("CtrlFocasVM");
            }
        }

        private CtrlLacbusVM ctrlLacbusVM = new CtrlLacbusVM();
        public CtrlLacbusVM CtrlLacbusVM
        {
            get { return ctrlLacbusVM; }
            set
            {
                ctrlLacbusVM = value;
                RaisePropertyChanged("CtrlLacbusVM");
            }
        }

        private CtrlNapbusVM ctrlNapbusVM = new CtrlNapbusVM();
        public CtrlNapbusVM CtrlNapbusVM
        {
            get { return ctrlNapbusVM; }
            set
            {
                ctrlNapbusVM = value;
                RaisePropertyChanged("CtrlNapbusVM");
            }
        }

        private CtrlPCTextVM ctrlPCTextVM = new CtrlPCTextVM();
        public CtrlPCTextVM CtrlPCTextVM
        {
            get { return ctrlPCTextVM; }
            set
            {
                ctrlPCTextVM = value;
                RaisePropertyChanged("CtrlPCTextVM");
            }
        }

        private CtrlPeraxVM ctrlPeraxVM = new CtrlPeraxVM();
        public CtrlPeraxVM CtrlPeraxVM
        {
            get { return ctrlPeraxVM; }
            set
            {
                ctrlPeraxVM = value;
                RaisePropertyChanged("CtrlPeraxVM");
            }
        }

        private CtrlSmsSofrelVM ctrlSmsSofrelVM = new CtrlSmsSofrelVM();
        public CtrlSmsSofrelVM CtrlSmsSofrelVM
        {
            get { return ctrlSmsSofrelVM; }
            set
            {
                ctrlSmsSofrelVM = value;
                RaisePropertyChanged("CtrlSmsSofrelVM");
            }
        }

        private CtrlSincomVM ctrlSincomVM = new CtrlSincomVM();
        public CtrlSincomVM CtrlSincomVM
        {
            get { return ctrlSincomVM; }
            set
            {
                ctrlSincomVM = value;
                RaisePropertyChanged("CtrlSincomVM");
            }
        }

        private CtrlEDUVM ctrlEDUVM = new CtrlEDUVM();
        public CtrlEDUVM CtrlEDUVM
        {
            get { return ctrlEDUVM; }
            set
            {
                ctrlEDUVM = value;
                RaisePropertyChanged("CtrlEDUVM");
            }
        }

        private CtrlSqlVM ctrlSqlVM = new CtrlSqlVM();
        public CtrlSqlVM CtrlSqlVM
        {
            get { return ctrlSqlVM; }
            set
            {
                ctrlSqlVM = value;
                RaisePropertyChanged("CtrlSqlVM");
            }
        }

        private CtrlXilogVM ctrlXilogVM = new CtrlXilogVM();
        public CtrlXilogVM CtrlXilogVM
        {
            get { return ctrlXilogVM; }
            set
            {
                ctrlXilogVM = value;
                RaisePropertyChanged("CtrlXilogVM");
            }
        }
        private CtrlOpcDaVM ctrlOpcDaVM = new CtrlOpcDaVM();
        public CtrlOpcDaVM CtrlOpcDaVM
        {
            get { return ctrlOpcDaVM; }
            set
            {
                ctrlOpcDaVM = value;
                RaisePropertyChanged("CtrlOpcDaVM");
            }
        }
        private CtrlTrendVM ctrlTrendVM = new CtrlTrendVM();
        public CtrlTrendVM CtrlTrendVM
        {
            get { return ctrlTrendVM; }
            set
            {
                ctrlTrendVM = value;
                RaisePropertyChanged("CtrlTrendVM");
            }
        }

        private CtrlVTVM ctrlVTVM = new CtrlVTVM();
        public CtrlVTVM CtrlVTVM
        {
            get { return ctrlVTVM; }
            set
            {
                ctrlVTVM = value;
                RaisePropertyChanged("CtrlVTVM");
            }
        }
        private CtrlSigFoxVM ctrlSigFoxVM = new CtrlSigFoxVM();
        public CtrlSigFoxVM CtrlSigFoxVM
        {
            get { return ctrlSigFoxVM; }
            set
            {
                ctrlSigFoxVM = value;
                RaisePropertyChanged("CtrlSigFoxVM");
            }
        }

        private CtrlObjeniousVM ctrlObjeniousVM = new CtrlObjeniousVM();
        public CtrlObjeniousVM CtrlObjeniousVM
        {
            get { return ctrlObjeniousVM; }
            set
            {
                ctrlObjeniousVM = value;
                RaisePropertyChanged("CtrlObjeniousVM");
            }
        }

        private CtrlQowisioVM ctrlQowisioVM = new CtrlQowisioVM();
        public CtrlQowisioVM CtrlQowisioVM
        {
            get { return ctrlQowisioVM; }
            set
            {
                ctrlQowisioVM = value;
                RaisePropertyChanged("CtrlQowisioVM");
            }
        }

        private CtrlOrangeVM ctrlOrangeVM = new CtrlOrangeVM();
        public CtrlOrangeVM CtrlOrangeVM
        {
            get { return ctrlOrangeVM; }
            set
            {
                ctrlOrangeVM = value;
                RaisePropertyChanged("CtrlOrangeVM");
            }
        }

        private CtrlWmcVM ctrlWmcVM = new CtrlWmcVM();
        public CtrlWmcVM CtrlWmcVM
        {
            get { return ctrlWmcVM; }
            set
            {
                ctrlWmcVM = value;
                RaisePropertyChanged("CtrlWmcVM");
            }
        }

        private CtrlLWVM ctrlLWVM = new CtrlLWVM();
        public CtrlLWVM CtrlLWVM
        {
            get { return ctrlLWVM; }
            set
            {
                ctrlLWVM = value;
                RaisePropertyChanged("CtrlLWVM");
            }
        }

        private CtrlParisHabitatVM ctrlParisHabitatVM = new CtrlParisHabitatVM();
        public CtrlParisHabitatVM CtrlParisHabitatVM
        {
            get { return ctrlParisHabitatVM; }
            set
            {
                ctrlParisHabitatVM = value;
                RaisePropertyChanged("CtrlParisHabitatVM");
            }
        }

        private CtrlOpcUaVM ctrlOpcUaVM = new CtrlOpcUaVM();
        public CtrlOpcUaVM CtrlOpcUaVM
        {
            get { return ctrlOpcUaVM; }
            set
            {
                ctrlOpcUaVM = value;
                RaisePropertyChanged("CtrlOpcUaVM");
            }
        }

        private CtrlOZWx72VM ctrlOZWx72VM = new CtrlOZWx72VM();
        public CtrlOZWx72VM CtrlOZWx72VM
        {
            get { return ctrlOZWx72VM; }
            set
            {
                ctrlOZWx72VM = value;
                RaisePropertyChanged("CtrlOZWx72VM");
            }
        }

        private CtrlWitnetVM ctrlWitnetVM = new CtrlWitnetVM();
        public CtrlWitnetVM CtrlWitnetVM
        {
            get { return ctrlWitnetVM; }
            set
            {
                ctrlWitnetVM = value;
                RaisePropertyChanged("CtrlWitnetVM");
            }
        }

        private CtrlPSTNVM[] ctrlPSTNVM;
        public CtrlPSTNVM[] CtrlPSTNVM
        {
            get { return ctrlPSTNVM; }
            set
            {
                ctrlPSTNVM = value;
                RaisePropertyChanged("CtrlPSTNVM");
            }
        }

        private CtrlTCPIPVM[] ctrlTCPIPVM;
        public CtrlTCPIPVM[] CtrlTCPIPVM
        {
            get { return ctrlTCPIPVM; }
            set
            {
                ctrlTCPIPVM = value;
                RaisePropertyChanged("CtrlTCPIPVM");
            }
        }

        private CtrlRASVM[] ctrlRASVM;
        public CtrlRASVM[] CtrlRASVM
        {
            get { return ctrlRASVM; }
            set
            {
                ctrlRASVM = value;
                RaisePropertyChanged("CtrlRASVM");
            }
        }

        private CtrlNULLVM[] ctrlNULLVM;
        public CtrlNULLVM[] CtrlNULLVM
        {
            get { return ctrlNULLVM; }
            set
            {
                ctrlNULLVM = value;
                RaisePropertyChanged("CtrlNULLVM");
            }
        }

        private CtrlS7VM ctrlS7VM = new CtrlS7VM();
        public CtrlS7VM CtrlS7VM
        {
            get { return ctrlS7VM; }
            set
            {
                ctrlS7VM = value;
                RaisePropertyChanged("CtrlS7VM");
            }
        }
        private CtrlChannelVM[] ctrlChannelVM;
        public CtrlChannelVM[] CtrlChannelVM
        {
            get { return ctrlChannelVM; }
            set
            {
                ctrlChannelVM = value;
                RaisePropertyChanged("CtrlChannelVM");
            }
        }
        #endregion

        #region gestion affichage clignotant
        private Timer timerWorkingStatus;

        private void WorkingStatusVisibility(Object o)
        {
            if (visibilityWorking == Visibility.Visible)
                VisibilityWorking = Visibility.Hidden;
            else
                VisibilityWorking = Visibility.Visible;
        }

        private void WorkingStatusMessage(WorkingStatus work)
        {
            string print;

            workingTimer = work;

            switch (work)
            {
                case WorkingStatus.NOTHING:
                    print = "";
                    break;
                case WorkingStatus.DISCOVERY:
                    print = Translations.MainWindow.StatusDiscovery;
                    break;
                case WorkingStatus.IMPORT:
                    print = Translations.MainWindow.StatusImport;
                    break;
                case WorkingStatus.UPDATE:
                    print = Translations.MainWindow.StatusUpdate;
                    break;
                case WorkingStatus.DELETE:
                    print = Translations.MainWindow.StatusDelete;
                    break;
                case WorkingStatus.TZ_READ:
                    print = Translations.MainWindow.StatusTZRead;
                    break;
                case WorkingStatus.TZ_WRITE:
                    print = Translations.MainWindow.StatusTZWrite;
                    break;
                case WorkingStatus.XSLT_TRANSFORMATION:
                    print = Translations.MainWindow.StatusTransform;
                    break;
                case WorkingStatus.XSLT_CONVERSION:
                case WorkingStatus.XSLT_CONVERSION_MANUAL:
                    print = Translations.MainWindow.StatusConversion;
                    break;
                case WorkingStatus.ERROR_DB:
                    print = Translations.MainWindow.StatusDBError;
                    break;
                default:
                    print = "";
                    break;
            }

            if (print != "")
                EnabledWork = false;
            else
                EnabledWork = true;

            TextWorking = " " + print;

        }
        #endregion

        #region lecture/écriture XML
        private const string XML_START_DOC = @"xml version=""1.0"" encoding=""UTF-8"" standalone=""yes""";
        private const string XML_ELEMENT_REQUESTDISCOVERY = "DiscoveryRequest";
        private const string XML_ELEMENT_REQUESTIMPORT = "ImportRequest";

        private const string XML_ELEMENT_DEVICE = "Device";
        private const string XML_ATTRIBUT_NAME = "Name";
        private const string XML_ATTRIBUT_PIN = "Pin";
        private const string XML_ATTRIBUT_MODEL = "Model";
        private const string XML_ELEMENT_DEVICEPARAMETERS = "DeviceParameters";
        private const string XML_ATTRIBUT_ADDRESS = "Address";
        private const string XML_ELEMENT_DEVICECALL = "DeviceCall";
        private const string XML_ELEMENT_CALL = "Call";
        private const string XML_ATTRIBUT_CALLKIND = "Kind";
        private const string XML_ATTRIBUT_CALLNUMBER = "Number";
        private const string XML_ATTRIBUT_CALLADDRESS = "Address";
        private const string XML_ELEMENT_IMPORT = "Import";
        private const string XML_ATTRIBUT_TOOL = "Tool";
        private const string XML_ATTRIBUT_PATHFILE = "PathFile";


        private StringBuilder BuildRequestDI(string request, string mnemonic, string pin, string model, string address, string[] callAddress, string tool, string pathfile)
        {
            StringBuilder stringBuilder = new StringBuilder();

            try
            {
                XmlWriterSettings writerSettings = new XmlWriterSettings();
                writerSettings.Indent = true;
                writerSettings.Encoding = Encoding.UTF8; // lecture seule dans XmlWriter ?
                XmlWriter writer = XmlWriter.Create(stringBuilder, writerSettings);

                //writer.WriteStartDocument(true);
                writer.WriteProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"");
                writer.WriteStartElement(request);
                writer.WriteStartElement(XML_ELEMENT_DEVICE);
                writer.WriteAttributeString(XML_ATTRIBUT_NAME, mnemonic);
                writer.WriteAttributeString(XML_ATTRIBUT_PIN, pin);
                writer.WriteAttributeString(XML_ATTRIBUT_MODEL, model);
                writer.WriteStartElement(XML_ELEMENT_DEVICEPARAMETERS);
                writer.WriteAttributeString(XML_ATTRIBUT_ADDRESS, address);
                writer.WriteEndElement(); // DeviceParameters
                writer.WriteStartElement(XML_ELEMENT_DEVICECALL);

                //positionnement des callAddress
                for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                {
                    if (callAddress[i] != "" && callAddress[i] != null)
                    {
                        writer.WriteStartElement(XML_ELEMENT_CALL);
                        writer.WriteAttributeString(XML_ATTRIBUT_CALLNUMBER, (i + 1).ToString());

                        if (ctrlPSTNVM[i].Visibility == Visibility.Visible)
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLKIND, KindCallAddress.PSTN.ToString());
                        else if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLKIND, KindCallAddress.TCPIP.ToString());
                        else if (ctrlRASVM[i].Visibility == Visibility.Visible)
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLKIND, KindCallAddress.RAS.ToString());
                        else if (ctrlNULLVM[i].Visibility == Visibility.Visible)
                            // call address virtuelle en 0
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLKIND, KindCallAddress.NULL.ToString());

                        writer.WriteAttributeString(XML_ATTRIBUT_CALLADDRESS, callAddress[i]);
                        writer.WriteEndElement(); // Call
                    }
                    else
                    {
                        if (i == 0)
                        {
                            // aucune call address
                            writer.WriteStartElement(XML_ELEMENT_CALL);
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLKIND, KindCallAddress.NULL.ToString());
                            writer.WriteAttributeString(XML_ATTRIBUT_CALLADDRESS, callAddress[i]);
                            writer.WriteEndElement(); // Call
                        }

                        // puis plus de call address: sortie
                        break;
                    }
                }

                writer.WriteEndElement(); // DeviceCall
                writer.WriteStartElement(XML_ELEMENT_IMPORT);
                writer.WriteAttributeString(XML_ATTRIBUT_TOOL, tool);
                writer.WriteAttributeString(XML_ATTRIBUT_PATHFILE, pathfile);
                writer.WriteEndElement(); // Import
                writer.WriteEndElement(); // Device
                writer.WriteEndElement(); // Request
                //writer.WriteEndDocument();
                writer.Close();
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String24, e.ToString()), contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return stringBuilder;
        }
        private const string XML_ELEMENT_REQUESTDELETE = "DeleteRequest";

        private StringBuilder BuildRequestDelete(string mnemonic)
        {
            StringBuilder stringBuilder = new StringBuilder();

            try
            {
                XmlWriterSettings writerSettings = new XmlWriterSettings();
                writerSettings.Indent = true;
                XmlWriter writer = XmlWriter.Create(stringBuilder, writerSettings);

                writer.WriteProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"");
                writer.WriteStartElement(XML_ELEMENT_REQUESTDELETE);
                writer.WriteStartElement(XML_ELEMENT_DEVICE);
                writer.WriteAttributeString(XML_ATTRIBUT_NAME, mnemonic);
                writer.WriteEndElement();
                writer.WriteEndElement();
                writer.Close();
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String24, e.ToString()), Translations.MainWindow.Title10, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return stringBuilder;
        }

        private const string XML_ELEMENT_REQUESTTZREAD = "DevIOFileOrder";
        private const string XML_ELEMENT_REQUESTTZWRITE = XML_ELEMENT_REQUESTTZREAD;
        private const string XML_ELEMENT_FILE = "File";
        private const string XML_ATTRIBUT_FILE_NAME = "Name";
        private const string XML_ATTRIBUT_FILE_EQUIPMENT = "Equipment";
        private const string XML_ATTRIBUT_FILE_IOCONTROL = "IOControl";
        private const string XML_ATTRIBUT_FILE_STATUS = "Status";
        private const string XML_ATTRIBUT_FILE_VERSION = "Version";
        private const string TZ_FILE_MNEMONIC = "Planning";
        private const string TZ_FILE_STATUS_OK = "0";

        private StringBuilder BuildRequestPlanningRead(string mnemonic)
        {
            StringBuilder stringBuilder = new StringBuilder();

            try
            {
                XmlWriterSettings writerSettings = new XmlWriterSettings();
                writerSettings.Indent = true;
                XmlWriter writer = XmlWriter.Create(stringBuilder, writerSettings);

                writer.WriteProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"");
                writer.WriteStartElement(XML_ELEMENT_REQUESTTZREAD);
                writer.WriteStartElement(XML_ELEMENT_FILE);
                writer.WriteAttributeString(XML_ATTRIBUT_FILE_NAME, TZ_FILE_MNEMONIC);
                writer.WriteAttributeString(XML_ATTRIBUT_FILE_EQUIPMENT, mnemonic);
                int ioControl = (int)e_DEVIO_IOCTRL.DEVIO_UNLOAD;
                writer.WriteAttributeString(XML_ATTRIBUT_FILE_IOCONTROL, ioControl.ToString());
                writer.WriteAttributeString(XML_ATTRIBUT_FILE_STATUS, TZ_FILE_STATUS_OK);
                if (!string.IsNullOrEmpty(PHVersion))
                    writer.WriteAttributeString(XML_ATTRIBUT_FILE_VERSION, PHVersion);
                writer.WriteEndElement();
                writer.WriteEndElement();
                writer.Close();
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String24, e.ToString()), Translations.MainWindow.Title8, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return stringBuilder;
        }

        private StringBuilder BuildRequestDiscovery(string mnemonic, string pin, string model, string address, string[] callAddress, string tool ="")
        {
            return BuildRequestDI(XML_ELEMENT_REQUESTDISCOVERY, mnemonic, pin, model, address, callAddress, tool, "");
        }

        private StringBuilder BuildRequestImport(string mnemonic, string pin, string model, string address, string[] callAddress, string tool, string pathfile)
        {
            return BuildRequestDI(XML_ELEMENT_REQUESTIMPORT, mnemonic, pin, model, address, callAddress, tool, pathfile);
        }
        private StringBuilder BuildRequestDiscoveryWithImport(string mnemonic, string pin, string model, string address, string[] callAddress, string tool, string pathfile)
        {
            return BuildRequestDI(XML_ELEMENT_REQUESTDISCOVERY, mnemonic, pin, model, address, callAddress, tool, pathfile);
        }
        private const string XML_ELEMENT_REQUESTUPDATE = "DevioDbUpdate";
        private const string XML_ELEMENT_RESPONSEDISCOVERY = XML_ELEMENT_REQUESTUPDATE;
        private const string XML_ELEMENT_RESPONSEIMPORT = XML_ELEMENT_REQUESTUPDATE;
        private const string XML_ELEMENT_RESPONSEUPDATE = XML_ELEMENT_REQUESTUPDATE;
        private const string XML_ELEMENT_RESPONSEDELETE = XML_ELEMENT_REQUESTDELETE;
        private const string XML_ELEMENT_RESPONSETZREAD = XML_ELEMENT_FILE;
        private const string XML_ELEMENT_RESPONSETZWRITE = XML_ELEMENT_FILE;
        private const string XML_ELEMENT_PLANNINGS = "Plannings";
        private const string XML_ATTRIBUT_RESULT = "ResultatDecouverte";
        private const string XML_ATTRIBUT_RESULTDISCOVERY = XML_ATTRIBUT_RESULT;
        private const string XML_ATTRIBUT_RESULTIMPORT = XML_ATTRIBUT_RESULT;
        private const string XML_ATTRIBUT_RESULTUPDATE = XML_ATTRIBUT_RESULT;
        private const string XML_ATTRIBUT_RESULTDELETE = XML_ATTRIBUT_RESULT;
        private const string XML_ATTRIBUT_RESULTTZREAD = XML_ATTRIBUT_FILE_STATUS;
        private const string XML_ATTRIBUT_RESULTTZWRITE = XML_ATTRIBUT_FILE_STATUS;

        private string XmlAttributeGet(XmlElement xmlElement, String parent, string element, string attribute)
        {
            string result = "";

            if (xmlElement.Name == element)
            {
                if (attribute != "")
                    result = xmlElement.GetAttribute(attribute);
                else
                    // renvoi l'element lorqu'on cherche juste sa présence
                    result = element;
            }

            if (result == "")
            {
                foreach (XmlNode node in xmlElement.ChildNodes)
                {
                    if (node.NodeType == XmlNodeType.Element)
                    {
                        result = XmlAttributeGet(node as XmlElement, xmlElement.Name, element, attribute);
                        if (result != "")
                            break;
                    }
                }
            }

            return result;
        }
        private string XmlAttributeGet(XmlDocument xml, string element, string attribute = "")
        {
            string result = "";

            if (xml.InnerXml != "")
            {
                try
                {
                    foreach (XmlNode node in xml.ChildNodes)
                    {
                        if (node.NodeType == XmlNodeType.ProcessingInstruction)
                        {
                        }
                        else if (node.NodeType == XmlNodeType.Element)
                        {
                            result = XmlAttributeGet(node as XmlElement, "", element, attribute);
                            if (result != "")
                                break;
                        }
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String28, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }

            return result;
        }

        private XmlDocument XmlAttributeSet(XmlDocument xmlSource, string element, string attribute, string value)
        {
            XmlDocument xml = xmlSource;
            try
            {
                XmlElement xmlElement = xml.SelectNodes("//" + element).Item(0) as XmlElement;
                xmlElement.SetAttribute(attribute, value);
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String31, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                xml = new XmlDocument();
            }

            return xml;
        }

        private bool XmlConversionFormat(string xmlPath, string fileName)
        {
            string inputFile = xmlPath + "\\" + fileName;
            string path = textPathXML + "\\" + DIR_PREFIX_CONVERSION + conversionSelectedItem;
            Directory.CreateDirectory(path);
            return XsltTransformXml(conversionXslPath[conversionSelectedIndex], inputFile, path + "\\" + fileName);
        }

        private bool XsltTransformXml(string xslFile, string inputFile, string outputFile)
        {
            bool ok = true;

            // attention, le writer créé le fichier physiquement avant de la remplir
            // donc passer par un fichier temporaire
            string tmpFile = outputFile.Remove(outputFile.Length - EXTENSION_XML.Length) + EXTENSION_TMP;

            try
            {
                XslCompiledTransform xslt = new XslCompiledTransform(true);

                //Load the stylesheet.
                XmlUrlResolver resolver = new XmlUrlResolver();
                xslt.Load(xslFile, new XsltSettings() { EnableScript = true }, resolver);

                //Create a new XPathDocument and load the XML data to be transformed.
                using (XmlReader reader = XmlReader.Create(inputFile))
                {
                    XPathDocument document = new XPathDocument(reader);

                    XmlWriter writer = XmlWriter.Create(tmpFile, xslt.OutputSettings);
                    xslt.Transform(document, null, writer);
                    writer.Close();
                    if (xslt.OutputSettings.OutputMethod == XmlOutputMethod.Text)
                    {
                        int p = outputFile.LastIndexOf('.');
                        if (p != -1 && outputFile.Substring(p).ToLower() == ".xml")
                        {
                            if (xslFile.ToLower().Contains("lerne"))
                                outputFile = outputFile.Substring(0, p) + ".lerne";
                            else
                                outputFile = outputFile.Substring(0, p) + ".txt";
                        }
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String33, e.ToString()), Translations.MainWindow.Title11, MessageBoxButton.OK, MessageBoxImage.Error);
                ok = false;
            }

            if (ok)
                FileRename(tmpFile, outputFile, true);

            return ok;
        }
        #endregion

        #region gestion fichiers XML
        private const string EXTENSION_XML = ".xml";
        private const string EXTENSION_END = ".ended";
        private const string EXTENSION_TMP = ".tmp";
        private const string EXTENSION_TRANSFORMATION = EXTENSION_XML + "transform";

        private bool WriteFileXML(string path, string name, string request)
        {
            string tmpFile = path + "\\" + name + EXTENSION_TMP;

            try
            {
                using (FileStream xml = new FileStream(tmpFile, FileMode.CreateNew))
                {
                    xml.Write(Encoding.UTF8.GetBytes(request), 0, Encoding.UTF8.GetByteCount(request));
                }

                string xmlFile = path + "\\" + name + EXTENSION_XML;
                return FileRename(tmpFile, xmlFile, true);
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String8, tmpFile, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private XmlDocument ReadFileXML(string path, string name)
        {
            string filename = path + "\\" + name;
            return ReadFileXML(filename);
        }

        private XmlDocument ReadFileXML(string filename)
        {
            XmlDocument xml = new XmlDocument();

            try
            {
                using (StreamReader reader = new StreamReader(filename))
                {
                    string s = reader.ReadToEnd();
                    xml.InnerXml = s;
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String27, filename, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return xml;
        }

        private bool FileExists(string path, string name)
        {
            string filename = path + "\\" + name;
            return FileExists(filename);
        }

        private bool FileExists(string filename)
        {
            try
            {
                if (File.Exists(filename))
                    return true;
                else
                    return false;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String39, filename, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private bool FileDelete(string path, string name)
        {
            string filename = path + "\\" + name;
            return FileDelete(filename);
        }

        private bool FileDelete(string filename)
        {
            try
            {
                if (FileExists(filename))
                {
                    File.Delete(filename);
                    return true;
                }
                else
                    return true;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String38, filename, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private bool FileCopy(string source, string target, bool overwrite = false)
        {
            try
            {
                File.Copy(source, target, overwrite);
                return true;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String17, source, target, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private bool FileRename(string source, string target, bool overwrite = false)
        {
            try
            {
                if (File.Exists(target) == true)
                {
                    if (overwrite == false)
                        return false;
                    else
                        File.Delete(target);
                }

                File.Move(source, target);
                return true;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String34, source, target, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private bool FileMove(string source, string target)
        {
            try
            {
                File.Move(source, target);
                return true;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String19, source, target, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private const string DIR_REQUEST = "Request";
        private const string DIR_RESPONSE = "Response";
        private const string DIR_DISCOVERY = "Discovery";
        private const string DIR_IMPORT = "Import";
        private const string DIR_UPDATE = "UpDate";
        private const string DIR_DELETE = "Delete";
        private const string DIR_TIMEZONE = "TimeZone";
        private const string DIR_TRANSFORMATION = "Transforms";
        private const string DIR_PREFIX_CONVERSION = "Interface_";

        private bool WriteRequestDiscovery(string path, string file, string request)
        {
            dirRequest = path + "\\" + DIR_DISCOVERY + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
                return WriteFileXML(dirRequest, file, request);
            else
                return false;
        }
        private XmlDocument ReadResponseDiscovery(string path, string file, ref string dirResponse)
        {
            dirResponse = path + "\\" + DIR_DISCOVERY + "\\" + DIR_RESPONSE;
            XmlDocument xml = new XmlDocument();
            if (FileExists(dirResponse, file + EXTENSION_XML))
                xml = ReadFileXML(dirResponse, file + EXTENSION_XML);

            return xml;
        }

        private bool WriteRequestImport(string path, string file, string request)
        {
            dirRequest = path + "\\" + DIR_IMPORT + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
                return WriteFileXML(dirRequest, file, request);
            else
                return false;
        }
        private XmlDocument ReadResponseImport(string path, string file, ref string dirResponse)
        {
            dirResponse = path + "\\" + DIR_IMPORT + "\\" + DIR_RESPONSE;
            XmlDocument xml = ReadFileXML(dirResponse, file + EXTENSION_XML);
            return xml;
        }

        private bool WriteRequestUpdate(string path, string file, string pathSource)
        {
            bool ok = false;

            dirRequest = path + "\\" + DIR_UPDATE + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
            {
                if (FileDelete(dirRequest, file + EXTENSION_XML))
                {
                    if (FileCopy(pathSource + "\\" + file + EXTENSION_XML, dirRequest + "\\" + file + EXTENSION_XML))
                        ok = true;
                }
            }

            return ok;
        }
        private XmlDocument ReadResponseUpdate(string path, string file, ref string dirResponse)
        {
            dirResponse = path + "\\" + DIR_UPDATE + "\\" + DIR_RESPONSE;
            XmlDocument xml = ReadFileXML(dirResponse, file + EXTENSION_XML);
            return xml;
        }

        private bool WriteRequestDelete(string path, string file, string request)
        {
            dirRequest = path + "\\" + DIR_DELETE + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
                return WriteFileXML(dirRequest, file, request);
            else
                return false;
        }
        private XmlDocument ReadResponseDelete(string path, string file)
        {
            string dirResponse = path + "\\" + DIR_DELETE + "\\" + DIR_RESPONSE;
            XmlDocument xml = ReadFileXML(dirResponse, file + EXTENSION_XML);
            return xml;
        }

        private bool WriteRequestPlanningRead(string path, string file, string request)
        {
            dirRequest = path + "\\" + DIR_TIMEZONE + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
                return WriteFileXML(dirRequest, file, request);
            else
                return false;
        }
        private XmlDocument ReadResponsePlanningRead(string path, string file)
        {
            string dirResponse = path + "\\" + DIR_TIMEZONE + "\\" + DIR_RESPONSE;
            XmlDocument xml = ReadFileXML(dirResponse, file + EXTENSION_XML);
            return xml;
        }

        private bool WriteRequestPlanningWrite(string path, string file, string request)
        {
            dirRequest = path + "\\" + DIR_TIMEZONE + "\\" + DIR_REQUEST;
            if (FileDelete(dirRequest, file + EXTENSION_END))
                return WriteFileXML(dirRequest, file, request);
            else
                return false;
        }
        private XmlDocument ReadResponsePlanningWrite(string path, string file)
        {
            string dirResponse = path + "\\" + DIR_TIMEZONE + "\\" + DIR_RESPONSE;
            XmlDocument xml = ReadFileXML(dirResponse, file + EXTENSION_XML);
            return xml;
        }

        private bool DirectoriesCreate(string root)
        {
            string path = root;

            try
            {
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DISCOVERY;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DISCOVERY + "\\" + DIR_REQUEST;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DISCOVERY + "\\" + DIR_RESPONSE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DISCOVERY + "\\" + DIR_TIMEZONE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_IMPORT;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_IMPORT + "\\" + DIR_REQUEST;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_IMPORT + "\\" + DIR_RESPONSE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_UPDATE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_UPDATE + "\\" + DIR_REQUEST;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_UPDATE + "\\" + DIR_RESPONSE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DELETE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DELETE + "\\" + DIR_REQUEST;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_DELETE + "\\" + DIR_RESPONSE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_TIMEZONE;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_TIMEZONE + "\\" + DIR_REQUEST;
                Directory.CreateDirectory(path);
                path = root + "\\" + DIR_TIMEZONE + "\\" + DIR_RESPONSE;
                Directory.CreateDirectory(path);
                int conversion = conversionItemsSource.Count();
                return true;
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String18, path, e.ToString()), Translations.MainWindow.Title12, MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }

        private void DirectoriesInitialDirDialogBox(string root)
        {
            initialDirImport = root + "\\" + DIR_IMPORT + "\\" + DIR_REQUEST;
            initialDirWriteTZ = root + "\\" + DIR_TIMEZONE + "\\" + DIR_RESPONSE;
            initialDirManualAC = root + "\\" + DIR_DISCOVERY + "\\" + DIR_RESPONSE;
            initialDirConversion = root + "\\" + DIR_UPDATE + "\\" + DIR_RESPONSE;
        }

        private void ChangeDirXML(string path)
        {
            DirectoriesCreate(path);
            DirectoriesInitialDirDialogBox(path);
        }

        private void ChangeDirModels(string path)
        {
            ReadFileDvoEquipment(path);
            int count = dicoEquipment.Count();
            ModelItemsSource = new string[count];

            for (UInt16 i = 0; i < count; i++)
                ModelItemsSource[i] = dicoEquipment[i].mnemonic;

            // pas de préselection
            ModelSelectedIndex = -1;

            ReadFileDvoEquipmentInterface(path);
            ReadFileDvoChannel(path);
            ReadFileDvoChannelInterface(path);
        }

        #endregion

        #region lecture fichiers binaires
        private const string DEVIO_DB_FILE_EQUIPMENT = "Equipment.dvo";
        private const string DEVIO_DB_FILE_EQUIPMENT_INTERFACE = "EquipmentInterface.dvo";
        private const string DEVIO_DB_FILE_CHANNEL = "Canal.dvo";
        private const string DEVIO_DB_FILE_CHANNEL_INTERFACE = "CanalInterface.dvo";

        Dictionary<int, ModelEquipment> dicoEquipment = new Dictionary<int, ModelEquipment>();
        Dictionary<int, ModelEquipmentInterface> dicoEquipmentInterface = new Dictionary<int, ModelEquipmentInterface>();
        Dictionary<int, ModelChannel> dicoChannel = new Dictionary<int, ModelChannel>();
        Dictionary<int, ModelChannelInterface> dicoChannelInterface = new Dictionary<int, ModelChannelInterface>();

        private int ReadFileDvoEquipment(string path)
        {
            string file = path + "\\" + DEVIO_DB_FILE_EQUIPMENT;
            dicoEquipment.Clear();
            int count = 0;
            UInt16 model = 0;

            try
            {
                Byte[] buffer;
                buffer = File.ReadAllBytes(file);
                GCHandle Handle = GCHandle.Alloc(buffer, GCHandleType.Pinned);
                IntPtr pointer = Handle.AddrOfPinnedObject();

                unsafe
                {
                    count = buffer.Count() / sizeof(s_DEVIO_EQUIPMENT);
                }

                for (UInt16 i = 0; i < count; i++)
                {
                    s_DEVIO_EQUIPMENT dvoStruct = new s_DEVIO_EQUIPMENT();
                    unsafe
                    {
                        dvoStruct = (s_DEVIO_EQUIPMENT)Marshal.PtrToStructure(pointer + (i * sizeof(s_DEVIO_EQUIPMENT)), typeof(s_DEVIO_EQUIPMENT));

                        // ne retourne que les équipements modèles
                        string address = Marshal.PtrToStringAnsi((IntPtr)dvoStruct.aucAddress);

                        if (address.StartsWith("?"))
                        {
                            dicoEquipment.Add(model, new ModelEquipment(dvoStruct));
                            model++;
                        }
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String13, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                model = 0;
                dicoEquipment.Clear();
            }

            return model;
        }

        private int ReadFileDvoEquipmentInterface(string path)
        {
            string file = path + "\\" + DEVIO_DB_FILE_EQUIPMENT_INTERFACE;
            dicoEquipmentInterface.Clear();
            int count = 0;

            try
            {
                Byte[] buffer;
                buffer = File.ReadAllBytes(file);
                GCHandle Handle = GCHandle.Alloc(buffer, GCHandleType.Pinned);
                IntPtr pointer = Handle.AddrOfPinnedObject();

                unsafe
                {
                    count = buffer.Count() / sizeof(s_DEVIO_EQUIPMENT_INTERFACE);
                }

                for (UInt16 i = 0; i < count; i++)
                {
                    s_DEVIO_EQUIPMENT_INTERFACE dvoStruct = new s_DEVIO_EQUIPMENT_INTERFACE();
                    unsafe
                    {
                        dvoStruct = (s_DEVIO_EQUIPMENT_INTERFACE)Marshal.PtrToStructure(pointer + (i * sizeof(s_DEVIO_EQUIPMENT_INTERFACE)), typeof(s_DEVIO_EQUIPMENT_INTERFACE));
                        dicoEquipmentInterface.Add(i, new ModelEquipmentInterface(dvoStruct));
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String15, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                count = 0;
                dicoEquipmentInterface.Clear();
            }

            return count;
        }

        private int ReadFileDvoChannel(string path)
        {
            string file = path + "\\" + DEVIO_DB_FILE_CHANNEL;
            dicoChannel.Clear();
            int count = 0;

            try
            {
                Byte[] buffer;
                buffer = File.ReadAllBytes(file);
                GCHandle Handle = GCHandle.Alloc(buffer, GCHandleType.Pinned);
                IntPtr pointer = Handle.AddrOfPinnedObject();

                unsafe
                {
                    count = buffer.Count() / sizeof(s_DEVIO_CHANNEL);
                }

                for (UInt16 i = 0; i < count; i++)
                {
                    s_DEVIO_CHANNEL dvoStruct = new s_DEVIO_CHANNEL();
                    unsafe
                    {
                        dvoStruct = (s_DEVIO_CHANNEL)Marshal.PtrToStructure(pointer + (i * sizeof(s_DEVIO_CHANNEL)), typeof(s_DEVIO_CHANNEL));
                        dicoChannel.Add(i, new ModelChannel(dvoStruct));
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String14, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                count = 0;
                dicoChannel.Clear();
            }

            return count;
        }

        private int ReadFileDvoChannelInterface(string path)
        {
            string file = path + "\\" + DEVIO_DB_FILE_CHANNEL_INTERFACE;
            dicoChannelInterface.Clear();
            int count = 0;

            try
            {
                Byte[] buffer;
                buffer = File.ReadAllBytes(file);
                GCHandle Handle = GCHandle.Alloc(buffer, GCHandleType.Pinned);
                IntPtr pointer = Handle.AddrOfPinnedObject();

                unsafe
                {
                    count = buffer.Count() / sizeof(s_DEVIO_CHANNEL_INTERFACE);
                }

                for (UInt16 i = 0; i < count; i++)
                {
                    s_DEVIO_CHANNEL_INTERFACE dvoStruct = new s_DEVIO_CHANNEL_INTERFACE();
                    unsafe
                    {
                        dvoStruct = (s_DEVIO_CHANNEL_INTERFACE)Marshal.PtrToStructure(pointer + (i * sizeof(s_DEVIO_CHANNEL_INTERFACE)), typeof(s_DEVIO_CHANNEL_INTERFACE));
                        dicoChannelInterface.Add(i, new ModelChannelInterface(dvoStruct));
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String14, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                count = 0;
                dicoChannelInterface.Clear();
            }

            return count;
        }
        #endregion

        #region Historiques
        private ObservableCollection<Parameter> historicalItemsSource = new ObservableCollection<Parameter>();
        public ObservableCollection<Parameter> HistoricalItemsSource
        {
            get { return historicalItemsSource; }
            set
            {
                historicalItemsSource = value;
                RaisePropertyChanged("HistoricalItemsSource");
            }
        }

        private int historicalSelectedIndex = -1;
        public int HistoricalSelectedIndex
        {
            get { return historicalSelectedIndex; }
            set
            {
                historicalSelectedIndex = value;
                RaisePropertyChanged("HistoricalSelectedIndex");
            }
        }

        private Parameter historicalSelectedItem;
        public Parameter HistoricalSelectedItem
        {
            get { return historicalSelectedItem; }
            set
            {
                historicalSelectedItem = value;
                RaisePropertyChanged("HistoricalSelectedItem");
            }
        }

        private void HistoricalLoad()
        {
            try
            {
                if (historicalSelectedIndex >= 0)
                {
                    TextMnemonic = historicalItemsSource[historicalSelectedIndex].Mnemonic;
                    TextPathFile = historicalItemsSource[historicalSelectedIndex].PathFile;
                    IsCheckedTransformation = historicalItemsSource[historicalSelectedIndex].Transformation;

                    if (ConversionItemsSource.Contains(historicalItemsSource[historicalSelectedIndex].Conversion))
                        ConversionSelectedItem = historicalItemsSource[historicalSelectedIndex].Conversion;
                    else
                        ToolSelectedItem = ConversionItemsSource[0];

                    if (ModelItemsSource.Contains(historicalItemsSource[historicalSelectedIndex].Model))
                        ModelSelectedItem = historicalItemsSource[historicalSelectedIndex].Model;
                    else
                        ModelSelectedIndex = -1;

                    if (ToolItemsSource.Contains(historicalItemsSource[historicalSelectedIndex].Tool))
                        ToolSelectedItem = historicalItemsSource[historicalSelectedIndex].Tool;
                    else
                        ToolSelectedItem = ToolItemsSource[0];

                    // si modèle auto sélectionné (présent dans la liste)
                    if (modelSelectedIndex >= 0)
                    {
                        if (ctrlGenericVM.Visibility == Visibility.Visible)
                        {
                            ctrlGenericVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlGenericVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlBacnetVM.Visibility == Visibility.Visible)
                        {
                            ctrlBacnetVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlBacnetVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlFocasVM.Visibility == Visibility.Visible)
                        {
                            ctrlFocasVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlFocasVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlLacbusVM.Visibility == Visibility.Visible)
                        {
                            ctrlLacbusVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlLacbusVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlNapbusVM.Visibility == Visibility.Visible)
                        {
                            ctrlNapbusVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlNapbusVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlPCTextVM.Visibility == Visibility.Visible)
                        {
                            ctrlPCTextVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlPCTextVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlPeraxVM.Visibility == Visibility.Visible)
                        {
                            ctrlPeraxVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlPeraxVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlSmsSofrelVM.Visibility == Visibility.Visible)
                        {
                            ctrlSmsSofrelVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlSmsSofrelVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlSincomVM.Visibility == Visibility.Visible)
                        {
                            ctrlSincomVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlSincomVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlEDUVM.Visibility == Visibility.Visible)
                        {
                            ctrlEDUVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlEDUVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlSqlVM.Visibility == Visibility.Visible)
                        {
                            ctrlSqlVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlSqlVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlXilogVM.Visibility == Visibility.Visible)
                        {
                            ctrlXilogVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlXilogVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlOpcDaVM.Visibility == Visibility.Visible)
                        {
                            ctrlOpcDaVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlOpcDaVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlTrendVM.Visibility == Visibility.Visible)
                        {
                            ctrlTrendVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlTrendVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlVTVM.Visibility == Visibility.Visible)
                        {
                            ctrlVTVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlVTVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlObjeniousVM.Visibility == Visibility.Visible)
                        {
                            ctrlObjeniousVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlObjeniousVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlSigFoxVM.Visibility == Visibility.Visible)
                        {
                            ctrlSigFoxVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlSigFoxVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlWitnetVM.Visibility == Visibility.Visible)
                        {
                            ctrlWitnetVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlWitnetVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlS7VM.Visibility == Visibility.Visible)
                        {
                            ctrlS7VM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlS7VM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlQowisioVM.Visibility == Visibility.Visible)
                        {
                            ctrlQowisioVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlQowisioVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlOrangeVM.Visibility == Visibility.Visible)
                        {
                            ctrlOrangeVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlOrangeVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlWmcVM.Visibility == Visibility.Visible)
                        {
                            ctrlWmcVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlWmcVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlLWVM.Visibility == Visibility.Visible)
                        {
                            ctrlLWVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlLWVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlParisHabitatVM.Visibility == Visibility.Visible)
                        {
                            ctrlParisHabitatVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlParisHabitatVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlOpcUaVM.Visibility == Visibility.Visible)
                        {
                            ctrlOpcUaVM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlOpcUaVM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else if (ctrlOZWx72VM.Visibility == Visibility.Visible)
                        {
                            ctrlOZWx72VM.PinAddressSet(historicalItemsSource[historicalSelectedIndex].User, historicalItemsSource[historicalSelectedIndex].Password, historicalItemsSource[historicalSelectedIndex].Address);
                            ctrlOZWx72VM.VirtualCallAddressSet(historicalItemsSource[historicalSelectedIndex].CallAddress1);
                        }
                        else
                            MessageBox.Show(Translations.MainWindow.String7, Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                    }
                    else
                    {
                        // controle générique chargé donc on le masque !
                        ctrlGenericVM.Visibility = Visibility.Collapsed;
                        CtrlInterfaceEquipmentShow(
                            historicalItemsSource[historicalSelectedIndex].IEquipment,
                            historicalItemsSource[historicalSelectedIndex].User,
                            historicalItemsSource[historicalSelectedIndex].Password,
                            historicalItemsSource[historicalSelectedIndex].Address,
                            historicalItemsSource[historicalSelectedIndex].CallAddress1,
                            ModelSelectedItem);
                    }

                    // force les parametres de comm même si non disponibles
                    string[] CallAddress = new string[(int)DevioConst.MAX_CALL_OUTGOING];
                    CallAddress[0] = historicalItemsSource[historicalSelectedIndex].CallAddress1;
                    CallAddress[1] = historicalItemsSource[historicalSelectedIndex].CallAddress2;
                    CallAddress[2] = historicalItemsSource[historicalSelectedIndex].CallAddress3;
                    CallAddress[3] = historicalItemsSource[historicalSelectedIndex].CallAddress4;
                    CallAddress[4] = historicalItemsSource[historicalSelectedIndex].CallAddress5;
                    CallAddress[5] = historicalItemsSource[historicalSelectedIndex].CallAddress6;
                    CallAddress[6] = historicalItemsSource[historicalSelectedIndex].CallAddress7;
                    CallAddress[7] = historicalItemsSource[historicalSelectedIndex].CallAddress8;
                    CallAddress[8] = historicalItemsSource[historicalSelectedIndex]. CallAddress9;
                    CallAddress[9] = historicalItemsSource[historicalSelectedIndex]. CallAddress10;
                    CallAddress[10] = historicalItemsSource[historicalSelectedIndex].CallAddress11;
                    CallAddress[11] = historicalItemsSource[historicalSelectedIndex].CallAddress12;
                    CallAddress[12] = historicalItemsSource[historicalSelectedIndex].CallAddress13;
                    CallAddress[13] = historicalItemsSource[historicalSelectedIndex].CallAddress14;
                    CallAddress[14] = historicalItemsSource[historicalSelectedIndex].CallAddress15;
                    CallAddress[15] = historicalItemsSource[historicalSelectedIndex].CallAddress16;

                    for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlPSTNVM[i].Visibility == Visibility.Visible)
                            ctrlPSTNVM[i].CallAddressSet(CallAddress[i]);
                        else if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                            ctrlTCPIPVM[i].CallAddressSet(CallAddress[i]);
                        else if (ctrlRASVM[i].Visibility == Visibility.Visible)
                            ctrlRASVM[i].CallAddressSet(CallAddress[i]);
                        else if (ctrlNULLVM[i].Visibility == Visibility.Visible)
                            ctrlNULLVM[i].CallAddressSet(CallAddress[i]);
                    }

                    if (historicalItemsSource[historicalSelectedIndex].FileUnicity != "")
                        IsCheckedFileUnicity = true;
                    else
                        IsCheckedFileUnicity = false;

                }
                else
                {
                    MessageBox.Show(Translations.MainWindow.String2, Translations.MainWindow.Title13, MessageBoxButton.OK, MessageBoxImage.Information);
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String41, e.ToString()), Translations.MainWindow.Title13, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void HistoricalEntity(string user, string password, string address, string[] callAddress, string fileId, Entities.Parameter entity)
        {
            entity.Mnemonic = textMnemonic;

            if (modelSelectedItem != null)
            {
                entity.Model = modelSelectedItem;
                entity.IEquipment = dicoEquipmentInterface[dicoEquipment[modelSelectedIndex].interfaceNumber].exe;
            }
            else
            {
                entity.Model = "";
                entity.IEquipment = "";
            }

            entity.User = user;
            entity.Password = password;
            entity.Address = address;

            if (toolSelectedItem != null)
                entity.Tool = toolSelectedItem;
            else
                entity.Tool = ConvertEnumValueDescriptionImportTools(ImportTools.Discovery);

            if (enabledPathFile == true)
                entity.PathFile = textPathFile;
            else
                entity.PathFile = "";

            entity.CallAddress1 = callAddress[0];
            entity.CallAddress2 = callAddress[1];
            entity.CallAddress3 = callAddress[2];
            entity.CallAddress4 = callAddress[3];
            entity.CallAddress5 = callAddress[4];
            entity.CallAddress6 = callAddress[5];
            entity.CallAddress7 = callAddress[6];
            entity.CallAddress8 = callAddress[7];
            entity.CallAddress9 = callAddress[8];
            entity.CallAddress10 = callAddress[9];
            entity.CallAddress11 = callAddress[10];
            entity.CallAddress12 = callAddress[11];
            entity.CallAddress13 = callAddress[12];
            entity.CallAddress14 = callAddress[13];
            entity.CallAddress15 = callAddress[14];
            entity.CallAddress16 = callAddress[15];

            entity.Transformation = isCheckedTransformation;
            if (conversionSelectedItem != null)
                entity.Conversion = conversionSelectedItem;
            else
                entity.Conversion = "";

            entity.PathBase = textPathBase;
            entity.PathModels = textPathModels;
            entity.PathXML = textPathXML;
            entity.FileUnicity = fileId;
        }

        private void HistoricalAdd(string user, string password, string address, string[] callAddress, string fileId)
        {
            using (DevioAutoXML2Context db = new DevioAutoXML2Context())
            {
                try
                {
                    Entities.Parameter entity = new Entities.Parameter();

                    entity.Id = Guid.NewGuid();
                    HistoricalEntity(user, password, address, callAddress, fileId, entity);
                    db.Parameters.Add(entity);
                    db.SaveChanges();
                    HistoricalFilter(historicalSelectedItem);
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String9, e.ToString()), Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void HistoricalUpdate(string user, string password, string address, string[] callAddress, string fileId)
        {
            using (DevioAutoXML2Context db = new DevioAutoXML2Context())
            {
                try
                {
                    // unicité sur mnemonique + path DevIO
                    var request = from h in db.Parameters
                                  where h.Mnemonic == textMnemonic
                                  && h.PathBase == textPathBase
                                  select h;
                    int count = request.Count();

                    switch (count)
                    {
                        case 0:
                            // ajoute
                            HistoricalAdd(user, password, address, callAddress, fileId);
                            break;
                        case 1:
                            Entities.Parameter record = request.First();

                            // recupère l'indice de l'enregistrement dans la liste
                            Entities.Parameter historical = HistoricalItemsSource.Where(item => item.Id == record.Id).FirstOrDefault();
                            if (historical != null)
                            {
                                int index = HistoricalItemsSource.IndexOf(historical);
                                HistoricalEntity(user, password, address, callAddress, fileId, record);
                                db.SaveChanges();
                                //HistoricalItemsSource.RemoveAt(index);
                                //HistoricalItemsSource.Insert(index, record);
                                HistoricalFilter(historicalSelectedItem);
                            }
                            else
                                MessageBox.Show(Translations.MainWindow.String29, Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);

                            break;

                        default:
                            MessageBox.Show(Translations.MainWindow.String29, Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                            break;
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String30, e.ToString()), Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void HistoricalRemove(string mnemonic)
        {
            using (DevioAutoXML2Context db = new DevioAutoXML2Context())
            {
                try
                {
                    var request = from h in db.Parameters where h.Mnemonic == mnemonic && h.PathBase == textPathBase select h;
                    int count = request.Count();

                    foreach (Parameter record in request)
                    {
                        // recupère l'indice de l'enregistrement dans la liste
                        Entities.Parameter historical = HistoricalItemsSource.Where(item => item.Id == record.Id).FirstOrDefault();
                        if (historical != null)
                        {
                            int index = HistoricalItemsSource.IndexOf(historical);
                            db.Parameters.Remove(record);
                            db.SaveChanges();
                            //HistoricalItemsSource.RemoveAt(index);
                            HistoricalFilter(historicalSelectedItem);
                        }
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String10, e.ToString()), Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void HistoricalRemove(int index)
        {
            using (DevioAutoXML2Context db = new DevioAutoXML2Context())
            {
                try
                {
                    Guid id = historicalItemsSource[index].Id;
                    var request = from h in db.Parameters where h.Id == id select h;
                    int count = request.Count();

                    foreach (Parameter record in request)
                    {
                        db.Parameters.Remove(record);
                        db.SaveChanges();
                        HistoricalItemsSource.RemoveAt(index);
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String10, e.ToString()), Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void HistoricalErase()
        {
            try
            {
                if (historicalSelectedIndex >= 0)
                {
                    MessageBoxResult result = MessageBox.Show(string.Format(Translations.MainWindow.String5, historicalItemsSource[historicalSelectedIndex].Mnemonic), "Historique", MessageBoxButton.OKCancel, MessageBoxImage.Question);
                    if (result == MessageBoxResult.OK || result == MessageBoxResult.Yes)
                        HistoricalRemove(historicalSelectedIndex);
                }
                else
                    MessageBox.Show(Translations.MainWindow.String2, Translations.MainWindow.Title5, MessageBoxButton.OK, MessageBoxImage.Information);
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String11, e.ToString()), Translations.MainWindow.Title5, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void HistoricalFilter(Parameter historicalSelected = null)
        {
            historicalItemsSource.Clear();
            using (DevioAutoXML2Context db = new DevioAutoXML2Context())
            {
                try
                {
                    TextFilter = textFilter.Trim();
                    switch ((FilterColumn)filterSelectedIndex)
                    {
                        case FilterColumn.EqName:
                            HistoricalFilterMnemonic(db);
                            break;
                        case FilterColumn.EqAddress:
                            HistoricalFilterAddress(db);
                            break;
                        case FilterColumn.Login:
                            HistoricalFilterUser(db);
                            break;
                        case FilterColumn.Password:
                            HistoricalFilterPassword(db);
                            break;
                        case FilterColumn.Template:
                            HistoricalFilterModel(db);
                            break;
                        case FilterColumn.Transform:
                            HistoricalFilterTransformation(db);
                            break;
                        case FilterColumn.Tool:
                            HistoricalFilterTool(db);
                            break;
                        case FilterColumn.ImportedFile:
                            HistoricalFilterPathFile(db);
                            break;
                        case FilterColumn.Conversion:
                            HistoricalFilterConversion(db);
                            break;
                        case FilterColumn.CallAddress:
                            HistoricalFilterCall(db);
                            break;
                        case FilterColumn.Base:
                            HistoricalFilterPathBase(db);
                            break;
                        default:
                            HistoricalFilterMnemonic(db);
                            break;
                    }

                    // remettre une précédente sélection
                    if (historicalSelected != null)
                        HistoricalSelectedItem = historicalSelected;

                }
                catch (Exception e)
                {
                    HistoricalVisibility = Visibility.Collapsed;
                    MessageBox.Show(string.Format(Translations.MainWindow.String16, ConnectionStringsShow(), e.ToString()), Translations.MainWindow.Title7, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private void HistoricalFilterMnemonic(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Mnemonic.Contains(textFilter)
                              orderby h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Mnemonic.Contains(textFilter)
                              orderby h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterAddress(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Address.Contains(textFilter)
                              orderby h.Address, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Address.Contains(textFilter)
                              orderby h.Address, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Address, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Address, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterUser(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.User.Contains(textFilter)
                              orderby h.User, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.User.Contains(textFilter)
                              orderby h.User, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.User, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.User, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterPassword(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Password.Contains(textFilter)
                              orderby h.Password, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Password.Contains(textFilter)
                              orderby h.Password, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Password, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Password, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterModel(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Model.Contains(textFilter)
                              orderby h.Model, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Model.Contains(textFilter)
                              orderby h.Model, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Model, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Model, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterTransformation(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                TextFilter = LV_VALUE_TRANSFORMATION_YES;
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Transformation == true
                              orderby h.Transformation, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Transformation == true
                              orderby h.Transformation, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase && h.Transformation == false
                              orderby h.Transformation, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Transformation == false
                              orderby h.Transformation, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterTool(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.Tool.Contains(textFilter) && h.PathBase == textPathBase
                              orderby h.Tool, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Tool.Contains(textFilter)
                              orderby h.Tool, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Tool, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Tool, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterPathFile(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathFile.Contains(textFilter) && h.PathBase == textPathBase
                              orderby h.PathFile, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where h.PathFile.Contains(textFilter)
                              orderby h.PathFile, h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.PathFile, h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.PathFile, h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterConversion(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.Conversion.Contains(textFilter) && h.PathBase == textPathBase
                              orderby h.Conversion
                              select h;
                else
                    request = from h in db.Parameters
                              where h.Conversion.Contains(textFilter)
                              orderby h.Conversion
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.Conversion
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.Conversion
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterCall(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where (h.CallAddress1.Contains(textFilter) || h.CallAddress2.Contains(textFilter) ||
                                     h.CallAddress3.Contains(textFilter) || h.CallAddress4.Contains(textFilter) ||
                                     h.CallAddress5.Contains(textFilter) || h.CallAddress6.Contains(textFilter) ||
                                     h.CallAddress7.Contains(textFilter) || h.CallAddress8.Contains(textFilter) ||
                                     h.CallAddress9.Contains(textFilter) || h.CallAddress10.Contains(textFilter) ||
                                     h.CallAddress11.Contains(textFilter) || h.CallAddress12.Contains(textFilter) ||
                                     h.CallAddress13.Contains(textFilter) || h.CallAddress14.Contains(textFilter) ||
                                     h.CallAddress15.Contains(textFilter) || h.CallAddress16.Contains(textFilter))
                                     && h.PathBase == textPathBase
                              orderby h.CallAddress1, h.CallAddress2, h.CallAddress3, h.CallAddress4, h.CallAddress5, h.CallAddress6, h.CallAddress7, h.CallAddress8,
                                      h.CallAddress9, h.CallAddress10, h.CallAddress11, h.CallAddress12, h.CallAddress13, h.CallAddress14, h.CallAddress15, h.CallAddress16,
                                      h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              where (h.CallAddress1.Contains(textFilter) || h.CallAddress2.Contains(textFilter) ||
                                     h.CallAddress3.Contains(textFilter) || h.CallAddress4.Contains(textFilter) ||
                                     h.CallAddress5.Contains(textFilter) || h.CallAddress6.Contains(textFilter) ||
                                     h.CallAddress7.Contains(textFilter) || h.CallAddress8.Contains(textFilter) ||
                                     h.CallAddress9.Contains(textFilter) || h.CallAddress10.Contains(textFilter) ||
                                     h.CallAddress11.Contains(textFilter) || h.CallAddress12.Contains(textFilter) ||
                                     h.CallAddress13.Contains(textFilter) || h.CallAddress14.Contains(textFilter) ||
                                     h.CallAddress15.Contains(textFilter) || h.CallAddress16.Contains(textFilter))
                              orderby h.CallAddress1, h.CallAddress2, h.CallAddress3, h.CallAddress4, h.CallAddress5, h.CallAddress6, h.CallAddress7, h.CallAddress8,
                                      h.CallAddress9, h.CallAddress10, h.CallAddress11, h.CallAddress12, h.CallAddress13, h.CallAddress14, h.CallAddress15, h.CallAddress16,
                                      h.Mnemonic, h.PathBase
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.CallAddress1, h.CallAddress2, h.CallAddress3, h.CallAddress4, h.CallAddress5, h.CallAddress6, h.CallAddress7, h.CallAddress8,
                                      h.CallAddress9, h.CallAddress10, h.CallAddress11, h.CallAddress12, h.CallAddress13, h.CallAddress14, h.CallAddress15, h.CallAddress16,
                                      h.Mnemonic, h.PathBase
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.CallAddress1, h.CallAddress2, h.CallAddress3, h.CallAddress4, h.CallAddress5, h.CallAddress6, h.CallAddress7, h.CallAddress8,
                                      h.CallAddress9, h.CallAddress10, h.CallAddress11, h.CallAddress12, h.CallAddress13, h.CallAddress14, h.CallAddress15, h.CallAddress16,
                                      h.Mnemonic, h.PathBase
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }

        private void HistoricalFilterPathBase(DevioAutoXML2Context db)
        {
            IQueryable<Parameter> request;
            if (textFilter != "")
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase.Contains(textFilter) && h.PathBase == textPathBase
                              orderby h.PathBase, h.Mnemonic
                              select h;
                else
                    request = from h in db.Parameters
                              where h.PathBase.Contains(textFilter)
                              orderby h.PathBase, h.Mnemonic
                              select h;
            }
            else
            {
                if (!isCheckedFilterServer)
                    request = from h in db.Parameters
                              where h.PathBase == textPathBase
                              orderby h.PathBase, h.Mnemonic
                              select h;
                else
                    request = from h in db.Parameters
                              orderby h.PathBase, h.Mnemonic
                              select h;
            }

            foreach (Parameter record in request)
                HistoricalItemsSource.Add(record);
        }
        #endregion

        #region Fonctions
        private string RegistryKeyRead(string path, string key, bool message)
        {
            string value = "";

            try
            {
                RegistryKey keyReg = RegistryKey.OpenBaseKey(RegistryHive.LocalMachine, RegistryView.Registry64).OpenSubKey(path, false);
                value = keyReg.GetValue(key).ToString();
            }
            catch (Exception e)
            {
                if (message)
                    MessageBox.Show(string.Format(Translations.MainWindow.String12, key, path, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return value;
        }

        private string ArgumentValueRead(string arguments, string key, bool onlyCheck)
        {
            string value = "";
            arguments = arguments.Replace("\n", "").Replace("\r", "");
            char[] separator = { ' ' };
            string[] split;
            split = arguments.Split(separator);
            int count = split.Count();
            for (int i = 0; i < count; i++)
            {
                if (split[i] == key)
                {
                    if (onlyCheck)
                        value = key;
                    else
                    {
                        for (int j = i + 1; j < count; j++)
                        {
                            if (value == "")
                                value = split[j];
                            else
                                value += " " + split[j];

                            if (value.StartsWith("\""))
                            {
                                // argument avec guillemets
                                if (value.EndsWith("\""))
                                {
                                    value = value.Substring(1, value.Length - 2);
                                    break; // sortie: fin d'arguments trouvés
                                }
                                else
                                {
                                    if (j == count - 1)
                                        // dernier guillemets omis
                                        value = value.Substring(1);
                                }
                            }
                            else
                                break; // sortie: argument sans guillemets
                        }
                    }

                    break; // sortie du parcours des arguments
                }
            }

            return value;
        }

        private string ReadFileText(string file)
        {
            string value = "";

            try
            {
                value = File.ReadAllText(file);
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String27, file, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return value;
        }

        private const string EXE_CTRL_BACNET = "DevIOIEBacnet.exe";
        private const string EXE_CTRL_FOCAS = "DevIOIEFocas.exe";
        private const string EXE_CTRL_LACBUS = "DevIOIELacbus.exe";
        private const string EXE_CTRL_NAPBUS = "DevIOIENapbus.exe";
        private const string EXE_CTRL_PCTEXT = "DevioIEPcText.exe";
        private const string EXE_CTRL_PERAX = "DevIOIEPerax.exe";
        private const string EXE_CTRL_SMSSOFREL = "DevIOIESMS.exe";
        private const string EXE_CTRL_SMSXILOG = "DevIOIESMSXilog.exe";
        private const string EXE_CTRL_OPCDA = "DevIOIEOPCClient.exe";
        private const string EXE_CTRL_TREND = "DevioIETrendIQxxx.exe";
        private const string EXE_CTRL_TREND_NET = "DevioIETrendIQNet.exe";
        private const string EXE_CTRL_VT = "DevIOIEVirtualTransmitter.exe";
        private const string EXE_CTRL_WITNET = "DevioIEWitnet.exe";
        private const string EXE_CTRL_SOFBUS = "DevIOIESofbusPL.exe";
        private const string EXE_CTRL_TRSII = "DevIOIETrsII.exe";
        private const string EXE_CTRL_SINCOM = "DevIOIESincom.exe";
        private const string EXE_CTRL_EDU = "DevIOIEEDU.exe";
        private const string EXE_CTRL_SQL = "DevIOIESQL.exe";
        private const string EXE_CTRL_SIGFOX = "DevIOIESigFox.exe";
        private const string EXE_CTRL_SIGFOX_V2 = "DevIOIESigFoxV2.exe";
        private const string EXE_CTRL_OBJENIOUS = "DevIOIEObjenious.exe";
        private const string EXE_CTRL_S7 = "DevIOIES7.exe";
        private const string EXE_CTRL_QOWISIO = "DevIOIEQowisio.exe";
        private const string EXE_CTRL_ORANGE = "DevIOIEOrange.exe";
        private const string EXE_CTRL_LORAWAN = "DevIOIELoRaWan.exe";
        private const string EXE_CTRL_PARIS_HABITAT = "DevIOIEParisHabitat.exe";
        private const string EXE_CTRL_OPCUA = "DevIOIEOPCUAClient.exe";
        private const string EXE_CTRL_OZWx72 = "DevIOIEOZWx72.exe";

        private void CtrlInterfaceEquipmentShow(string executable, string user, string password, string address, string virtualCallAddress, string model)
        {
            string exe = executable.ToLower();
            int ei = -1;

            string parameters;
            try
            {
                ei = dicoEquipmentInterface.Where(p => p.Value.exe.ToLower() == exe).First().Key;
                parameters = dicoEquipment.Where(p => p.Value.mnemonic == model && p.Value.interfaceNumber == ei).First().Value.parameters;
            }
            catch (Exception)
            {
                parameters = "";
            }

            string arguments;
            try
            {
                if (ei != -1)
                    ei = dicoEquipmentInterface.Where(p => p.Value.exe.ToLower() == exe).First().Key;
                arguments = dicoEquipmentInterface[ei].arguments;
            }
            catch (Exception)
            {
                arguments = "";
            }

            CtrlInterfaceEquipmentShow(executable, user, password, address, virtualCallAddress, parameters, arguments);
        }
        private void CtrlInterfaceEquipmentShow(string executable, string user, string password, string address, string virtualCallAddress, string parameters, string arguments)
        {
            string exe = executable.ToLower();
            string preferedTool = "";
            bool chNull = false;

            if (exe == EXE_CTRL_BACNET.ToLower())
            {
                ctrlBacnetVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress,
                     parameters, arguments);
                chNull = ctrlBacnetVM.ChannelNull;
            }
            else if (exe == EXE_CTRL_FOCAS.ToLower())
            {
                ctrlFocasVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_LACBUS.ToLower() || exe == EXE_CTRL_SOFBUS.ToLower())
            {
                ctrlLacbusVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, arguments);
            }
            else if (exe == EXE_CTRL_NAPBUS.ToLower())
            {
                ctrlNapbusVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_PCTEXT.ToLower())
            {
                ctrlPCTextVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_PERAX.ToLower())
            {
                ctrlPeraxVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_SMSSOFREL.ToLower())
            {
                ctrlSmsSofrelVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_SMSXILOG.ToLower())
            {
                ctrlXilogVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_OPCDA.ToLower())
            {
                ctrlOpcDaVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_SINCOM.ToLower())
            {
                ctrlSincomVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_EDU.ToLower())
            {
                ctrlEDUVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_SQL.ToLower())
            {
                ctrlSqlVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, 
                    parameters, arguments);
            }
            else if (exe == EXE_CTRL_TREND.ToLower() || exe == EXE_CTRL_TREND_NET.ToLower())
            {
                ctrlTrendVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_VT.ToLower() && parameters.Contains("-TEQUI"))
            {
                ctrlXilogVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_VT.ToLower())
            {
                ctrlVTVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_SIGFOX.ToLower() || exe == EXE_CTRL_SIGFOX_V2.ToLower())
            {
                ctrlSigFoxVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, 
                    arguments);
            }
            else if (exe == EXE_CTRL_OBJENIOUS.ToLower())
            {
                ctrlObjeniousVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_WITNET.ToLower() || exe == EXE_CTRL_TRSII.ToLower())
            {
                ctrlWitnetVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
                if (exe == EXE_CTRL_WITNET.ToLower() && parameters.Contains("DOMINNO"))
                    ctrlWitnetVM.IdentMaxLength = 20;
                else
                    ctrlWitnetVM.IdentMaxLength = 15;
            }
            else if (exe == EXE_CTRL_S7.ToLower())
            {
                ctrlS7VM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, 
                    parameters, arguments);
            }
            else if (exe == EXE_CTRL_QOWISIO.ToLower())
            {
                ctrlQowisioVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_ORANGE.ToLower())
            {
                ctrlOrangeVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, arguments);
            }
            else if (exe == EXE_CTRL_LORAWAN.ToLower() && Regex.Match(arguments, "-ETYPE +WMC").Success)
            {
                ctrlWmcVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, arguments);
            }
            else if (exe == EXE_CTRL_LORAWAN.ToLower())
            {
                ctrlLWVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, arguments);
            }
            else if (exe == EXE_CTRL_PARIS_HABITAT.ToLower())
            {
                ctrlParisHabitatVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
            }
            else if (exe == EXE_CTRL_OPCUA.ToLower())
            {
                ctrlOpcUaVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress, arguments);
            }
            else if (exe == EXE_CTRL_OZWx72.ToLower())
            {
                ctrlOZWx72VM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);
                chNull = ctrlOZWx72VM.ChannelNull;
            }
            else
                ctrlGenericVM.CtrlInterface(ref preferedTool, user, password, address, virtualCallAddress);

            channelNull = chNull;
            if (preferedTool != null)
                ToolSelectedItem = preferedTool;
        }
        private void CtrlInterfaceEquipmentShow(int index)
        {
            string user = "";
            string password = "";
            string address = "";
            string virtualCallAddress = "";
            CtrlInterfaceEquipmnetHide(ref user, ref password, ref address, ref virtualCallAddress);

            if (index >= 0)
            {
                try
                {
                    int interfaceNumber = dicoEquipment[index].interfaceNumber;
                    if (interfaceNumber < dicoEquipmentInterface.Count())
                    {
                        string exe = dicoEquipmentInterface[interfaceNumber].exe;
                        string parameters = dicoEquipment[(UInt16)index].parameters;
                        string arguments = dicoEquipmentInterface[interfaceNumber].arguments;
                        CtrlInterfaceEquipmentShow(exe, user, password, address, virtualCallAddress, parameters, arguments);
                    }
                    else
                    {
                        ctrlGenericVM.Visibility = Visibility.Visible;
                        ctrlGenericVM.PinAddressSet(user, password, address);
                        ctrlGenericVM.VirtualCallAddressSet(virtualCallAddress);
                    }
                }
                catch (Exception e)
                {
                    ctrlGenericVM.Visibility = Visibility.Visible;
                    MessageBox.Show(string.Format(Translations.MainWindow.String22, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                    ctrlGenericVM.PinAddressSet(user, password, address);
                    ctrlGenericVM.VirtualCallAddressSet(virtualCallAddress);
                }
            }
            else
            {
                ctrlGenericVM.Visibility = Visibility.Visible;
                ctrlGenericVM.PinAddressSet(user, password, address);
                ctrlGenericVM.VirtualCallAddressSet(virtualCallAddress);
            }
        }

        private void CtrlInterfaceChannelShow(int index, bool chNull)
        {
            CtrlInterfaceChannelHide();

            if (index >= 0)
            {
                try
                {
                    for (UInt16 i = 0; i < (UInt16)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        int channelNumber = dicoEquipment[index].channels[i];
                        if (channelNumber != -1)
                        {
                            if (channelNumber < dicoChannel.Count())
                            {
                                int interfaceNumber = dicoChannel[channelNumber].interfaceNumber;
                                if (interfaceNumber < dicoChannelInterface.Count())
                                {
                                    e_DEVIO_Links type = (e_DEVIO_Links)dicoChannelInterface[interfaceNumber].type;

                                    switch (type)
                                    {
                                        case e_DEVIO_Links.DEVIO_LNK_ETHERNET:
                                            ctrlTCPIPVM[i].Visibility = Visibility.Visible;
                                            ctrlChannelVM[i].IsEnabled = true;
                                            break;
                                        case e_DEVIO_Links.DEVIO_LNK_ISDN:
                                            ctrlPSTNVM[i].Visibility = Visibility.Visible;
                                            ctrlChannelVM[i].IsEnabled = true;
                                            break;
                                        case e_DEVIO_Links.DEVIO_LNK_RTC:
                                            ctrlPSTNVM[i].Visibility = Visibility.Visible;
                                            ctrlChannelVM[i].IsEnabled = true;
                                            break;
                                        case e_DEVIO_Links.DEVIO_LNK_NO_INTERFACE:
                                            if (channelNumber != 0 || chNull)
                                            {
                                                ctrlNULLVM[i].Visibility = Visibility.Visible;
                                                ctrlChannelVM[i].IsEnabled = true;
                                            }
                                            break;
                                        default:
                                            // rien
                                            break;
                                    }
                                }
                            }
                        }
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String23, e.ToString()), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
        }

        private const string ARG_DESIGN_DEVENV = "devenv.exe";

        private void ArgumentsAnalysis()
        {
            string[] args = Environment.GetCommandLineArgs();
            int count = args.Count();
            for (int i = 0; i < count; i++)
            {
                if (args[i].EndsWith(ARG_DESIGN_DEVENV))
                {
                    designSkipAction = true;
                }
                else if (args[i] == ARG_UNICITY)
                {
                    IsCheckedFileUnicity = true;
                }
                else if (args[i] == ARG_PATHBASE)
                {
                    if ((i + 1) < count)
                        TextPathBase = args[i + 1];
                }
                else if (args[i] == ARG_PATHMODELS)
                {
                    if ((i + 1) < count)
                        TextPathModels = args[i + 1];
                }
                else if (args[i] == ARG_PATHXML)
                {
                    if ((i + 1) < count)
                        TextPathXML = args[i + 1];
                }
                else if (args[i] == ARG_DEBUG)
                {
                    debugUnit = true;
                }

            }
        }

        private void DirectoriesInit()
        {
            // PATH_BASE de la base de registres si non passé en arguments
            string registryPathBase = "";

            if (textPathBase == "")
            {
                registryPathBase = RegistryKeyRead(REG_PATH_DEVIO, REG_KEY_PATHBASE, true);
                if (textPathBase == "")
                    TextPathBase = registryPathBase;
            }

            // les arguments du fichier de la base sont prioritaires sur ceux de la base de registres
            if (TextPathBase != "")
            {
                string arguments = ReadFileText(textPathBase + "\\" + FILE_DEVIO_ARG);
                if (arguments != "")
                {
                    if (textPathModels == "")
                    {
                        TextPathModels = ArgumentValueRead(arguments, ARG_PATHMODELS, false);
                        IsEnabledPathModels = false;
                    }

                    if (textPathXML == "")
                    {
                        TextPathXML = ArgumentValueRead(arguments, ARG_PATHXML, false);
                        IsEnabledPathXML = false;
                    }

                    string tz = ArgumentValueRead(arguments, ARG_NOTZ, true);
                    if (tz == ARG_NOTZ)
                        IsCheckedTimeZone = false;
                }

                // ne lit les arguments de la registry que si le PATH_BASE vient de la registry
                if (registryPathBase != "")
                {
                    string registry = RegistryKeyRead(REG_PATH_DEVIO, REG_KEY_ARGUMENTS, false);
                    if (registry != "")
                    {
                        if (textPathModels == "")
                        {
                            TextPathModels = ArgumentValueRead(registry, ARG_PATHMODELS, false);
                            IsEnabledPathModels = false;
                        }

                        if (textPathXML == "")
                        {
                            TextPathXML = ArgumentValueRead(registry, ARG_PATHXML, false);
                            IsEnabledPathXML = false;
                        }

                        string tz = ArgumentValueRead(registry, ARG_NOTZ, true);
                        if (tz == ARG_NOTZ)
                            IsCheckedTimeZone = false;

                    }
                }
            }

            // valeurs par défaut si vide
            if (textPathModels == "")
                if (textPathBase != "")
                    TextPathModels = textPathBase;

            if (textPathXML == "")
                if (textPathBase != "")
                    TextPathXML = textPathBase + DEF_END_PATH_XML;

        }

        private const string PREFIX_FILE_CONSVERSION_XSL = "DevioAutoXML_2_";
        private const string EXTENSION_XSL = ".xsl";
        public static string ITEM_NO_CONVERSION = Translations.MainWindow.None;

        private void ConversionListInit()
        {
            string path = Environment.CurrentDirectory;
            string[] files = Directory.GetFiles(path, PREFIX_FILE_CONSVERSION_XSL + "*" + EXTENSION_XSL);
            int count = files.Count();
            if (count == 0)
            {
                files = Directory.GetFiles(path + "\\Conversion", PREFIX_FILE_CONSVERSION_XSL + "*" + EXTENSION_XSL);
                count = files.Count();
            }
            // mettre aucune conversion en 0
            ConversionItemsSource = new string[count + 1];
            conversionXslPath = new string[count + 1];
            ConversionItemsSource[0] = ITEM_NO_CONVERSION;
            conversionXslPath[0] = "";

            for (int i = 0; i < count; i++)
            {
                ConversionItemsSource[i + 1] = files[i].Replace(Environment.CurrentDirectory, "")
                                                       .Replace("Conversion\\", "")
                                                       .Replace(PREFIX_FILE_CONSVERSION_XSL, "")
                                                       .Replace(EXTENSION_XSL, "")
                                                       .Replace("\\", "");
                conversionXslPath[i + 1] = files[i];
            }
            ConversionSelectedIndex = 0;
        }

        private string MessageErrorDevio(int error)
        {
            string message;

            switch (error)
            {
                case (int)e_DEVIO_Status.DEVIO_OK:
                    message = "";
                    break;

                // codes XML
                case (int)e_TelyoDiscoveryErrors.TELYO_BAD_MODEL:
                    message = Translations.MainWindow.String45;
                    break;
                case (int)e_TelyoDiscoveryErrors.TELYO_FILE_UNCOMPLETE:
                    message = Translations.MainWindow.String46;
                    break;
                case (int)e_TelyoDiscoveryErrors.TELYO_FILE_XML_ERROR:
                    message = Translations.MainWindow.String63;
                    break;

                // codes AD
                case (int)e_DEVIO_Status.DEVIO_DISCONNECTION:
                    message = Translations.MainWindow.String64;
                    break;
                case (int)e_DEVIO_Status.DEVIO_MAX_ECHANGES:
                    message = Translations.MainWindow.String65;
                    break;
                case (int)e_DEVIO_Status.DEVIO_ACCES_DENIED:
                    message = Translations.MainWindow.String66;
                    break;
                case (int)e_DEVIO_Status.DEVIO_EQUIPMENT_DISCONNECTION:
                    message = Translations.MainWindow.String67;
                    break;

                // codes import
                case (int)e_DEVIO_Status.DEVIO_TOO_SMALL:
                    message = Translations.MainWindow.String68;
                    break;
                case (int)e_DEVIO_Status.DEVIO_BAD_PARAMETERS:
                    message = Translations.MainWindow.String69;
                    break;
                case (int)e_DEVIO_Status.DEVIO_BAD_CONFIG:
                    message = Translations.MainWindow.String70;
                    break;
                case (int)e_DEVIO_Status.DEVIO_ERROR_OPEN:
                    message = Translations.MainWindow.String71;
                    break;

                // codes AC ou suppression
                case (int)e_DEVIO_Status.DEVIO_NOT_FOUND:
                    message = Translations.MainWindow.String72;
                    break;
                case (int)e_DEVIO_Status.DEVIO_EQUIPMENT_CONNECTION:
                    message = Translations.MainWindow.String73;
                    break;

                default:
                    message = Translations.MainWindow.String74;
                    break;
            }

            return message;
        }

        private void CheckXmlEnded(Object o, EventArgs e)
        {
            if (FileExists(dirRequest, fileWork + EXTENSION_END))
            {
                // arrêt du timer
                timerCheckXmlEnded.Stop();

                XmlDocument xml;
                string rdXml = "";
                string title;
                string dirResponse = "";

                // selon le travail en cours
                switch (workingTimer)
                {
                    case WorkingStatus.DISCOVERY:
                        xml = ReadResponseDiscovery(textPathXML, fileWork, ref dirResponse);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEDISCOVERY, XML_ATTRIBUT_RESULTDISCOVERY);
                        title = Translations.MainWindow.Title14;
                        break;
                    case WorkingStatus.IMPORT:
                        xml = ReadResponseImport(textPathXML, fileWork, ref dirResponse);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEIMPORT, XML_ATTRIBUT_RESULTIMPORT);
                        title = Translations.MainWindow.Title15;
                        break;
                    case WorkingStatus.UPDATE:
                        xml = ReadResponseUpdate(textPathXML, fileWork, ref dirResponse);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEUPDATE, XML_ATTRIBUT_RESULTUPDATE);
                        title = Translations.MainWindow.Title1;
                        break;
                    case WorkingStatus.DELETE:
                        xml = ReadResponseDelete(textPathXML, fileWork);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEDELETE, XML_ATTRIBUT_RESULTDELETE);
                        title = Translations.MainWindow.Title10;
                        break;
                    case WorkingStatus.TZ_READ:
                        xml = ReadResponsePlanningRead(textPathXML, fileWork);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSETZREAD, XML_ATTRIBUT_RESULTTZREAD);
                        title = Translations.MainWindow.Title8;
                        break;
                    case WorkingStatus.TZ_WRITE:
                        xml = ReadResponsePlanningWrite(textPathXML, fileWork);
                        rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSETZWRITE, XML_ATTRIBUT_RESULTTZWRITE);
                        title = Translations.MainWindow.Title4;
                        break;
                    default:
                        title = "";
                        break;
                }

                WorkingStatus oldWorkingStatus = workingTimer;

                int rd = -1;
                if (rdXml != "")
                    rd = Convert.ToInt32(rdXml);

                WorkingStatusMessage(WorkingStatus.NOTHING);

                // selon le résultat
                switch (rd)
                {
                    case -1:
                        MessageBox.Show(this.View.OwnerWindow, Translations.MainWindow.String21, Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                        break;
                    case 0:
                        // pas d'erreur. selon l'opération, on peut poursuivre
                        switch (oldWorkingStatus)
                        {
                            case WorkingStatus.DISCOVERY:
                            case WorkingStatus.IMPORT:
                                string message = "";
                                MessageBoxImage image = MessageBoxImage.None;

                                if (isCheckedTransformation == true)
                                {
                                    string xslt = textPathXML + "\\" + DIR_TRANSFORMATION + "\\" + modelSelectedItem + EXTENSION_XSL;
                                    if (FileExists(xslt) == true)
                                    {
                                        WorkingStatusMessage(WorkingStatus.XSLT_TRANSFORMATION);
                                        string xmlFile = dirResponse + "\\" + fileWork;
                                        string tmpFile = xmlFile + "." + modelSelectedItem + EXTENSION_XSL + EXTENSION_TRANSFORMATION;
                                        xmlFile += EXTENSION_XML;
                                        if (FileRename(xmlFile, tmpFile, true) == true)
                                        {
                                            if (XsltTransformXml(xslt, tmpFile, xmlFile) == true)
                                            {
                                                message = Translations.MainWindow.String75;
                                                image = MessageBoxImage.Question;
                                            }
                                            else
                                            {

                                                if (FileRename(tmpFile, xmlFile, true) == true)
                                                {
                                                    message = Translations.MainWindow.String76;
                                                    image = MessageBoxImage.Warning;
                                                }
                                                else
                                                {
                                                    MessageBox.Show(this.View.OwnerWindow, string.Format(Translations.MainWindow.String43, rdXml, MessageErrorDevio(rd)), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Error);
                                                    image = MessageBoxImage.None;
                                                }
                                            }
                                        }
                                        else
                                        {
                                            message = Translations.MainWindow.String77;
                                            image = MessageBoxImage.Warning;
                                        }
                                        WorkingStatusMessage(WorkingStatus.NOTHING);
                                    }
                                    else
                                    {
                                        message = string.Format(Translations.MainWindow.String78, xslt);
                                        image = MessageBoxImage.Warning;
                                    }
                                }
                                else
                                {
                                    message = "";
                                    image = MessageBoxImage.Question;
                                }

                                if (image != MessageBoxImage.None)
                                {
                                    MessageBoxResult result = MessageBox.Show(this.View.OwnerWindow, string.Format(Translations.MainWindow.String58, message), title, MessageBoxButton.YesNo, image);
                                    if (result == MessageBoxResult.Yes || result == MessageBoxResult.OK)
                                    {
                                        if (WriteRequestUpdate(textPathXML, fileWork, dirResponse))
                                        {
                                            WorkingStatusMessage(WorkingStatus.UPDATE);
                                            // attente de la fin du traitement de la demande
                                            timerCheckXmlEnded.Start();
                                        }
                                    }
                                }

                                break;

                            case WorkingStatus.UPDATE:
                                if (conversionSelectedIndex >= 0 && conversionSelectedItem != ITEM_NO_CONVERSION)
                                {
                                    WorkingStatusMessage(WorkingStatus.XSLT_CONVERSION);
                                    string xmlFile = fileWork + EXTENSION_XML;
                                    bool ok = XmlConversionFormat(dirResponse, xmlFile);
                                    WorkingStatusMessage(WorkingStatus.NOTHING);
                                    if (ok)
                                        MessageBox.Show(this.View.OwnerWindow, string.Format(Translations.MainWindow.String3, conversionSelectedItem), title, MessageBoxButton.OK, MessageBoxImage.Information);
                                    else
                                        MessageBox.Show(this.View.OwnerWindow, Translations.MainWindow.String4, title, MessageBoxButton.OK, MessageBoxImage.Information);
                                }
                                else
                                    MessageBox.Show(this.View.OwnerWindow, Translations.MainWindow.String57, title, MessageBoxButton.OK, MessageBoxImage.Information);

                                break;

                            case WorkingStatus.DELETE:
                                MessageBox.Show(this.View.OwnerWindow, Translations.MainWindow.String57, title, MessageBoxButton.OK, MessageBoxImage.Information);
                                break;
                            default:
                                MessageBox.Show(this.View.OwnerWindow, Translations.MainWindow.String57, title, MessageBoxButton.OK, MessageBoxImage.Information);
                                break;
                        }
                        break;

                    default:
                        if (oldWorkingStatus == WorkingStatus.UPDATE)
                        {
                            MessageBoxResult result = MessageBox.Show(this.View.OwnerWindow, string.Format(Translations.MainWindow.String88, rdXml, MessageErrorDevio(rd)), Translations.MainWindow.Error, MessageBoxButton.YesNo, MessageBoxImage.Exclamation);
                            if (result == MessageBoxResult.Yes || result == MessageBoxResult.OK)
                            {
                                if (WriteRequestUpdate(textPathXML, fileWork, dirResponse))
                                {
                                    WorkingStatusMessage(WorkingStatus.UPDATE);
                                    // attente de la fin du traitement de la demande
                                    timerCheckXmlEnded.Start();
                                }
                            }
                        }
                        else
                            MessageBox.Show(this.View.OwnerWindow, string.Format(Translations.MainWindow.String43, rdXml, MessageErrorDevio(rd)), Translations.MainWindow.Error, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                        break;
                }
            }
        }

        private bool PinAddressGet(ref string user, ref string password, ref string address, ref string virtualCallAddress, bool message)
        {
            bool ok = false;
            virtualCallAddress = "";

            if (ctrlGenericVM.Visibility == Visibility.Visible)
                ok = ctrlGenericVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlBacnetVM.Visibility == Visibility.Visible)
            {
                ok = ctrlBacnetVM.PinAddressGet(ref user, ref password, ref address, message);
                if (ok)
                    ok = CtrlBacnetVM.VirtualCallAddressGet(ref virtualCallAddress);
            }
            else if (ctrlFocasVM.Visibility == Visibility.Visible)
                ok = ctrlFocasVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlLacbusVM.Visibility == Visibility.Visible)
                ok = ctrlLacbusVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlNapbusVM.Visibility == Visibility.Visible)
                ok = ctrlNapbusVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlPCTextVM.Visibility == Visibility.Visible)
                ok = ctrlPCTextVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlPeraxVM.Visibility == Visibility.Visible)
                ok = ctrlPeraxVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlSmsSofrelVM.Visibility == Visibility.Visible)
                ok = ctrlSmsSofrelVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlXilogVM.Visibility == Visibility.Visible)
                ok = ctrlXilogVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlOpcDaVM.Visibility == Visibility.Visible)
                ok = ctrlOpcDaVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlSincomVM.Visibility == Visibility.Visible)
                ok = ctrlSincomVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlEDUVM.Visibility == Visibility.Visible)
                ok = ctrlEDUVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlSqlVM.Visibility == Visibility.Visible)
                ok = ctrlSqlVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlTrendVM.Visibility == Visibility.Visible)
                ok = ctrlTrendVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlVTVM.Visibility == Visibility.Visible)
                ok = ctrlVTVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlSigFoxVM.Visibility == Visibility.Visible)
                ok = ctrlSigFoxVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlObjeniousVM.Visibility == Visibility.Visible)
                ok = ctrlObjeniousVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlWitnetVM.Visibility == Visibility.Visible)
                ok = ctrlWitnetVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlS7VM.Visibility == Visibility.Visible)
                ok = ctrlS7VM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlQowisioVM.Visibility == Visibility.Visible)
                ok = ctrlQowisioVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlOrangeVM.Visibility == Visibility.Visible)
                ok = ctrlOrangeVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlWmcVM.Visibility == Visibility.Visible)
                ok = ctrlWmcVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlLWVM.Visibility == Visibility.Visible)
                ok = ctrlLWVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlParisHabitatVM.Visibility == Visibility.Visible)
                ok = ctrlParisHabitatVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlOpcUaVM.Visibility == Visibility.Visible)
                ok = ctrlOpcUaVM.PinAddressGet(ref user, ref password, ref address, message);
            else if (ctrlOZWx72VM.Visibility == Visibility.Visible)
                ok = ctrlOZWx72VM.PinAddressGet(ref user, ref password, ref address, message);
            else
                if (message)
                MessageBox.Show(Translations.MainWindow.String7, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Error);

            return ok;
        }

        internal static string EncryptString_Aes(string plainText)
        {
            // Check arguments.
            if (plainText == null || plainText.Length <= 0)
                return "";
            byte[] encrypted;

            // Create an Aes object
            // with the specified key and IV.
            using (RijndaelManaged aesAlg = new RijndaelManaged())
            {
                aesAlg.Key = Encoding.UTF8.GetBytes("ZLPDFTGIHYHDLVKJ");
                aesAlg.IV = new byte[16];
                aesAlg.Mode = CipherMode.CBC;

                // Create an encryptor to perform the stream transform.
                ICryptoTransform encryptor = aesAlg.CreateEncryptor(aesAlg.Key, aesAlg.IV);

                // Create the streams used for encryption.
                using (MemoryStream msEncrypt = new MemoryStream())
                {
                    using (CryptoStream csEncrypt = new CryptoStream(msEncrypt, encryptor, CryptoStreamMode.Write))
                    {
                        using (StreamWriter swEncrypt = new StreamWriter(csEncrypt))
                        {
                            //Write all data to the stream.
                            swEncrypt.Write(plainText);
                        }
                        encrypted = msEncrypt.ToArray();
                    }
                }
            }

            // Return the encrypted bytes from the memory stream.
            return Convert.ToBase64String(encrypted, Base64FormattingOptions.None);
        }

        private void CtrlInterfaceEquipmnetHide(ref string user, ref string password, ref string address, ref string virtualCallAddress)
        {
            PinAddressGet(ref user, ref password, ref address, ref virtualCallAddress, false);

            ctrlBacnetVM.Visibility = Visibility.Collapsed;
            ctrlFocasVM.Visibility = Visibility.Collapsed;
            ctrlLacbusVM.Visibility = Visibility.Collapsed;
            ctrlNapbusVM.Visibility = Visibility.Collapsed;
            ctrlPCTextVM.Visibility = Visibility.Collapsed;
            ctrlPeraxVM.Visibility = Visibility.Collapsed;
            ctrlSincomVM.Visibility = Visibility.Collapsed;
            ctrlEDUVM.Visibility = Visibility.Collapsed;
            ctrlSqlVM.Visibility = Visibility.Collapsed;
            ctrlSmsSofrelVM.Visibility = Visibility.Collapsed;
            ctrlXilogVM.Visibility = Visibility.Collapsed;
            ctrlOpcDaVM.Visibility = Visibility.Collapsed;
            ctrlTrendVM.Visibility = Visibility.Collapsed;
            ctrlVTVM.Visibility = Visibility.Collapsed;
            ctrlSigFoxVM.Visibility = Visibility.Collapsed;
            ctrlObjeniousVM.Visibility = Visibility.Collapsed;
            ctrlWitnetVM.Visibility = Visibility.Collapsed;
            ctrlGenericVM.Visibility = Visibility.Collapsed;
            ctrlS7VM.Visibility = Visibility.Collapsed;
            ctrlQowisioVM.Visibility = Visibility.Collapsed;
            ctrlOrangeVM.Visibility = Visibility.Collapsed;
            ctrlParisHabitatVM.Visibility = Visibility.Collapsed;
            ctrlOpcUaVM.Visibility = Visibility.Collapsed;
            ctrlOZWx72VM.Visibility = Visibility.Collapsed;
        }

        private void CtrlInterfaceChannelHide()
        {
            for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
            {
                ctrlPSTNVM[i].Visibility = Visibility.Hidden;
                ctrlTCPIPVM[i].Visibility = Visibility.Hidden;
                ctrlRASVM[i].Visibility = Visibility.Hidden;
                ctrlNULLVM[i].Visibility = Visibility.Hidden;
                ctrlChannelVM[i].IsEnabled = false;
            }
        }

        private string MATCH_MNEMONIC_CHAR = "[0-9a-zA-Z_]+";
        private string TITLE_SYNTAXCHECK_EQUIPMENT = Translations.MainWindow.String79;

        private bool SyntaxCheckMnemonic(string text, bool emptyOK, string title)
        {
            bool ok = false;

            try
            {
                if (text.Length > 0)
                {
                    Match m = Regex.Match(text, MATCH_MNEMONIC_CHAR);
                    if (m.Length != text.Length)
                        MessageBox.Show(string.Format(Translations.MainWindow.String52, title), title, MessageBoxButton.OK, MessageBoxImage.Warning);
                    else
                        ok = true;
                }
                else
                {
                    ok = emptyOK;
                    if (emptyOK == false)
                        MessageBox.Show(string.Format(Translations.MainWindow.String53, title), title, MessageBoxButton.OK, MessageBoxImage.Warning);
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String40, title, e.ToString()), title, MessageBoxButton.OK, MessageBoxImage.Error);
            }

            return ok;
        }

        private string FlagUnicityDateString()
        {
            DateTime now = DateTime.Now;
            return now.Year.ToString().PadLeft(4, '0')
                + now.Month.ToString().PadLeft(2, '0')
                + now.Day.ToString().PadLeft(2, '0')
                + now.Hour.ToString().PadLeft(2, '0')
                + now.Minute.ToString().PadLeft(2, '0')
                + now.Second.ToString().PadLeft(2, '0')
                + now.Millisecond.ToString().PadLeft(3, '0');
        }

        private string GetFileWork(string mnemonic)
        {
            string Id = "";

            if (isCheckedFileUnicity)
            {
                Id = FlagUnicityDateString();
                fileWork = mnemonic + SEPARATOR_FILEFLAG + Id;
            }
            else
                fileWork = mnemonic;

            return Id;
        }

        public string ConvertEnumValueDescriptionImportTools(ImportTools value)
        {
            string enumValueString = value.ToString();
            string result = Translations.MainWindow.ResourceManager.GetString(enumValueString, Translations.MainWindow.Culture);
            if (result == null)
                result = enumValueString;
            return result;
        }

        public string ConvertEnumValueDescriptionFilterColumn(FilterColumn value)
        {
            string enumValueString = value.ToString();
            return Translations.MainWindow.ResourceManager.GetString(enumValueString, Translations.MainWindow.Culture);
        }

        public static string ConnectionStringsShow()
        {
            // Get the ConnectionStrings collection.
            ConnectionStringSettingsCollection connections = ConfigurationManager.ConnectionStrings;
            object o = AppDomain.CurrentDomain.GetData("APPBASE");
            string strings = "\nConnection strings defined: " + connections.Count + "\n'DataDirectory' = " + o.ToString() + "\n";
            // Get the collection elements.
            foreach (ConnectionStringSettings connection in connections)
                strings = strings + "\nNAME: " + connection.Name + " PROVIDER: " + connection.ProviderName + "\nCONNECTION STRING: " + connection.ConnectionString + "\n";

            return strings;
        }
        #endregion

        #region commandManualAC
        public RelayCommand CommandManualAC
        {
            get { return commandManualAC; }
        }
        private RelayCommand commandManualAC;

        private void executeManualAC(object o)
        {
            try
            {
                OpenFileDialog dialog = new OpenFileDialog();
                dialog.Title = Translations.MainWindow.String80;
                dialog.InitialDirectory = initialDirManualAC;
                dialog.DefaultExt = xmlDefaultExt;
                dialog.Filter = xmlFilter;
                bool? result = dialog.ShowDialog();
                if (result == true)
                {
                    initialDirManualAC = dialog.FileName.Remove(dialog.FileName.Length - (1 + dialog.SafeFileName.Length));
                    // verifications contenu du fichier
                    XmlDocument xml = ReadFileXML(dialog.FileName);
                    string request = XmlAttributeGet(xml, XML_ELEMENT_REQUESTUPDATE);
                    if (request == XML_ELEMENT_REQUESTUPDATE)
                    {
                        string rdXml = XmlAttributeGet(xml, XML_ELEMENT_REQUESTUPDATE, XML_ATTRIBUT_RESULTUPDATE);
                        int rd = -1;
                        if (rdXml != "")
                            rd = Convert.ToInt32(rdXml);

                        // selon le résultat
                        switch (rd)
                        {
                            case -1:
                                MessageBox.Show(Translations.MainWindow.String20, Translations.MainWindow.Title1, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                break;
                            case 0:
                                fileWork = dialog.SafeFileName.Replace(EXTENSION_XML, "");

                                if (WriteRequestUpdate(textPathXML, fileWork, initialDirManualAC))
                                {
                                    WorkingStatusMessage(WorkingStatus.UPDATE);
                                    // attente de la fin du traitement de la demande
                                    timerCheckXmlEnded.Start();
                                }
                                break;

                            default:
                                MessageBox.Show(Translations.MainWindow.String55, Translations.MainWindow.Title1, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                break;
                        }
                    }
                    else
                        MessageBox.Show(string.Format(Translations.MainWindow.String44, XML_ELEMENT_REQUESTUPDATE), Translations.MainWindow.Title1, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String25, e.ToString()), Translations.MainWindow.Title1, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandConversion
        public RelayCommand CommandConversion
        {
            get { return commandConversion; }
        }
        private RelayCommand commandConversion;

        private void executeConversion(object o)
        {
            if (conversionSelectedIndex >= 0 && conversionSelectedItem != ITEM_NO_CONVERSION)
            {
                try
                {
                    OpenFileDialog dialog = new OpenFileDialog();
                    dialog.Title = Translations.MainWindow.String81;
                    dialog.InitialDirectory = initialDirConversion;
                    dialog.DefaultExt = xmlDefaultExt;
                    dialog.Filter = xmlFilter;
                    bool? result = dialog.ShowDialog();
                    if (result == true)
                    {
                        initialDirConversion = dialog.FileName.Remove(dialog.FileName.Length - (1 + dialog.SafeFileName.Length));
                        // verifications contenu du fichier
                        XmlDocument xml = ReadFileXML(dialog.FileName);
                        string request = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEUPDATE);
                        if (request == XML_ELEMENT_RESPONSEUPDATE)
                        {
                            string rdXml = XmlAttributeGet(xml, XML_ELEMENT_RESPONSEUPDATE, XML_ATTRIBUT_RESULTUPDATE);
                            int rd = -1;
                            if (rdXml != "")
                                rd = Convert.ToInt32(rdXml);

                            // selon le résultat
                            switch (rd)
                            {
                                case -1:
                                    MessageBox.Show(Translations.MainWindow.String20, Translations.MainWindow.Title3, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                    break;
                                case 0:
                                    //WorkingStatusMessage(WorkingStatus.XSLT_CONVERSION_MANUAL);
                                    bool ok = XmlConversionFormat(initialDirConversion, dialog.SafeFileName);
                                    //WorkingStatusMessage(WorkingStatus.NOTHING);
                                    if (ok)
                                        MessageBox.Show(Translations.MainWindow.String6, Translations.MainWindow.Title3, MessageBoxButton.OK, MessageBoxImage.Information);

                                    break;

                                default:
                                    MessageBox.Show(Translations.MainWindow.String55, Translations.MainWindow.Title3, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                    break;
                            }
                        }
                        else
                            MessageBox.Show(string.Format(Translations.MainWindow.String44, XML_ELEMENT_RESPONSEUPDATE), Translations.MainWindow.Title1, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                    }
                }
                catch (Exception e)
                {
                    MessageBox.Show(string.Format(Translations.MainWindow.String25, e.ToString()), Translations.MainWindow.Title3, MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
            else
                MessageBox.Show(Translations.MainWindow.String1, Translations.MainWindow.Title3, MessageBoxButton.OK, MessageBoxImage.Exclamation);
        }
        #endregion

        #region commandReadTZ
        public RelayCommand CommandReadTZ
        {
            get { return commandReadTZ; }
        }
        private RelayCommand commandReadTZ;

        private void executeReadTZ(object o)
        {
            try
            {
                if (SyntaxCheckMnemonic(textMnemonic, false, TITLE_SYNTAXCHECK_EQUIPMENT))
                {
                    bool ok = false;
                    GetFileWork(textMnemonic);
                    StringBuilder sb = new StringBuilder();
                    sb = BuildRequestPlanningRead(textMnemonic);
                    if (sb.Length > 0)
                        ok = WriteRequestPlanningRead(textPathXML, fileWork, sb.ToString());
                    if (ok)
                    {
                        WorkingStatusMessage(WorkingStatus.TZ_READ);
                        // attente de la fin du traitement de la demande
                        timerCheckXmlEnded.Start();
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String32, e.ToString()), Translations.MainWindow.Title8, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandWriteTZ
        public RelayCommand CommandWriteTZ
        {
            get { return commandWriteTZ; }
        }
        private RelayCommand commandWriteTZ;

        private void executeWriteTZ(object o)
        {
            try
            {
                OpenFileDialog dialog = new OpenFileDialog();
                dialog.Title = Translations.MainWindow.String82;
                dialog.InitialDirectory = initialDirWriteTZ;
                dialog.DefaultExt = xmlDefaultExt;
                dialog.Filter = xmlFilter;
                bool? result = dialog.ShowDialog();
                if (result == true)
                {
                    initialDirWriteTZ = dialog.FileName.Remove(dialog.FileName.Length - (1 + dialog.SafeFileName.Length));
                    // verifications contenu du fichier
                    XmlDocument xml = ReadFileXML(dialog.FileName);
                    XmlDocument xmlWrite = new XmlDocument();
                    string request = XmlAttributeGet(xml, XML_ELEMENT_REQUESTTZWRITE);
                    if (request == XML_ELEMENT_REQUESTTZWRITE)
                    {
                        string name = XmlAttributeGet(xml, XML_ELEMENT_FILE, XML_ATTRIBUT_FILE_NAME);
                        if (name == TZ_FILE_MNEMONIC)
                        {
                            string equipment = XmlAttributeGet(xml, XML_ELEMENT_FILE, XML_ATTRIBUT_FILE_EQUIPMENT);
                            if (equipment == textMnemonic)
                            {
                                string status = XmlAttributeGet(xml, XML_ELEMENT_FILE, XML_ATTRIBUT_FILE_STATUS);
                                if (status == TZ_FILE_STATUS_OK)
                                {
                                    string ioControl = XmlAttributeGet(xml, XML_ELEMENT_FILE, XML_ATTRIBUT_FILE_IOCONTROL);
                                    UInt16 io;
                                    if (ioControl != "")
                                        io = Convert.ToUInt16(ioControl);
                                    else
                                        io = (UInt16)DevioConst.DEVIO_UNSIGNIFIANT;

                                    switch (io)
                                    {
                                        case (UInt16)e_DEVIO_IOCTRL.DEVIO_UNLOAD:
                                            // verif que c'est bien une réponse d'une lecture: présence de l'élément <Plannings>
                                            string plannings = XmlAttributeGet(xml, XML_ELEMENT_PLANNINGS);
                                            if (plannings == XML_ELEMENT_PLANNINGS)
                                            {
                                                int value = (int)e_DEVIO_IOCTRL.DEVIO_LOAD;
                                                xmlWrite = XmlAttributeSet(xml, XML_ELEMENT_FILE, XML_ATTRIBUT_FILE_IOCONTROL, value.ToString());
                                            }
                                            else
                                                MessageBox.Show(Translations.MainWindow.String54, Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);

                                            break;
                                        case (UInt16)e_DEVIO_IOCTRL.DEVIO_LOAD:
                                            xmlWrite = xml;
                                            break;
                                        case (UInt16)DevioConst.DEVIO_UNSIGNIFIANT:
                                            MessageBox.Show(string.Format(Translations.MainWindow.String49, XML_ATTRIBUT_FILE_IOCONTROL), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                            break;
                                        default:
                                            MessageBox.Show(string.Format(Translations.MainWindow.String48, XML_ATTRIBUT_FILE_IOCONTROL, io), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                                            break;
                                    }
                                }
                                else
                                    MessageBox.Show(string.Format(Translations.MainWindow.String48, XML_ATTRIBUT_FILE_STATUS, status), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                            }
                            else
                                MessageBox.Show(string.Format(Translations.MainWindow.String47, XML_ATTRIBUT_FILE_EQUIPMENT, equipment), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                        }
                        else
                            MessageBox.Show(string.Format(Translations.MainWindow.String50, XML_ATTRIBUT_FILE_NAME, TZ_FILE_MNEMONIC), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);
                    }
                    else
                        MessageBox.Show(string.Format(Translations.MainWindow.String44, XML_ELEMENT_REQUESTTZWRITE), Translations.MainWindow.Title4, MessageBoxButton.OK, MessageBoxImage.Exclamation);

                    if (xmlWrite.InnerXml != "")
                    {
                        fileWork = dialog.SafeFileName.Remove(dialog.SafeFileName.Length - EXTENSION_XML.Length);
                        bool ok = WriteRequestPlanningWrite(textPathXML, fileWork, xmlWrite.InnerXml);

                        if (ok)
                        {
                            WorkingStatusMessage(WorkingStatus.TZ_WRITE);
                            // attente de la fin du traitement de la demande
                            timerCheckXmlEnded.Start();
                        }
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String26, e.ToString()), Translations.MainWindow.Title6, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandDiscoveryImport
        public RelayCommand CommandDiscoveryImport
        {
            get { return commandDiscoveryImport; }
        }
        private RelayCommand commandDiscoveryImport;

        private void executeDiscoveryImport(object o)
        {
            try
            {
                if (modelSelectedIndex >= 0)
                {
                    if (SyntaxCheckMnemonic(textMnemonic, false, TITLE_SYNTAXCHECK_EQUIPMENT))
                    {
                        // nom du fichier d'échanges
                        string fileId = GetFileWork(textMnemonic);

                        string user = "";
                        string password = "";
                        string address = "";
                        string virtualCallAddress = "";
                        bool ok = false;

                        string[] callAddress = new string[(int)DevioConst.MAX_CALL_OUTGOING];
                        for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                            callAddress[i] = "";

                        // paramétrage spécifique
                        ok = PinAddressGet(ref user, ref password, ref address, ref virtualCallAddress, true);

                        if (ok)
                        {
                            if (virtualCallAddress == "")
                            {
                                string firstPSTN = "";
                                string firstTCPIP = "";
                                string firstRAS = "";
                                string firstNULL = "";

                                for (int i = 0; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                                {
                                    if (ctrlPSTNVM[i].Visibility == Visibility.Visible)
                                    {
                                        ok = ctrlPSTNVM[i].CallAddressGet(ref callAddress[i], firstPSTN);
                                        if (firstPSTN == "")
                                            firstPSTN = callAddress[i];
                                    }
                                    else if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                                    {
                                        ok = ctrlTCPIPVM[i].CallAddressGet(ref callAddress[i], firstTCPIP);
                                        if (firstTCPIP == "")
                                            firstTCPIP = callAddress[i];
                                    }
                                    else if (ctrlRASVM[i].Visibility == Visibility.Visible)
                                    {
                                        ok = ctrlRASVM[i].CallAddressGet(ref callAddress[i], firstRAS);
                                        if (firstRAS == "")
                                            firstRAS = callAddress[i];
                                    }
                                    else if (ctrlNULLVM[i].Visibility == Visibility.Visible)
                                    {
                                        ok = ctrlNULLVM[i].CallAddressGet(ref callAddress[i], firstNULL);
                                        if (firstNULL == "")
                                            firstNULL = callAddress[i];
                                    }
                                    else
                                        break; // plus de canaux

                                    // sortie si erreur
                                    if (!ok)
                                        break;
                                }
                            }
                            else
                                callAddress[0] = virtualCallAddress;
                        }

                        if (ok)
                        {
                            ok = false;
                            string pin = ARG_P1 + user + ARG_P2 + password;
                            if (pin.Length <= (int)DevioConst.LEN_PARAMETERS && address.Length <= (int)DevioConst.LEN_ADDRESS_EQUIPMENT)
                            {
                                StringBuilder sb = new StringBuilder();
                                switch ((ImportTools)toolSelectedIndex)
                                {
                                    case ImportTools.None: // non sélectionné
                                        MessageBox.Show(Translations.MainWindow.String59, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                            
                                   
                                    case ImportTools.Discovery: // AD
                                        sb = BuildRequestDiscovery(textMnemonic, pin, modelSelectedItem, address, callAddress);
                                        if (sb.Length > 0)
                                            ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                        if (ok)
                                            WorkingStatusMessage(WorkingStatus.DISCOVERY);

                                        break;
                                    case ImportTools.SIGFOX:
                                        if (textPathFile != "")
                                        {
                                            sb = BuildRequestDiscoveryWithImport(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem, textPathFile);
                                            if (sb.Length > 0)
                                                ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                            if (ok)
                                                WorkingStatusMessage(WorkingStatus.DISCOVERY);
                                        }
                                        else
                                            MessageBox.Show(Translations.MainWindow.String86, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                                    case ImportTools.ORANGE:
                                        if (textPathFile != "")
                                        {
                                            sb = BuildRequestDiscoveryWithImport(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem, textPathFile);
                                            if (sb.Length > 0)
                                                ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                            if (ok)
                                                WorkingStatusMessage(WorkingStatus.DISCOVERY);
                                        }
                                        else
                                            MessageBox.Show(Translations.MainWindow.String87, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                                    case ImportTools.WMC:
                                        if (textPathFile != "")
                                        {
                                            sb = BuildRequestDiscoveryWithImport(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem, textPathFile);
                                            if (sb.Length > 0)
                                                ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                            if (ok)
                                                WorkingStatusMessage(WorkingStatus.DISCOVERY);
                                        }
                                        else
                                            MessageBox.Show(Translations.MainWindow.String89, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                                    case ImportTools.LW:
                                        if (textPathFile != "")
                                        {
                                            sb = BuildRequestDiscoveryWithImport(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem, textPathFile);
                                            if (sb.Length > 0)
                                                ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                            if (ok)
                                                WorkingStatusMessage(WorkingStatus.DISCOVERY);
                                        }
                                        else
                                            MessageBox.Show(Translations.MainWindow.String90, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                                    case ImportTools.OPCUA: //AD
                                        sb = BuildRequestDiscovery(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem);
                                        if (sb.Length > 0)
                                            ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                        if (ok)
                                            WorkingStatusMessage(WorkingStatus.DISCOVERY);

                                        break;
                                    case ImportTools.BACnet: //AD
                                        sb = BuildRequestDiscovery(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem);
                                        if (sb.Length > 0)
                                            ok = WriteRequestDiscovery(textPathXML, fileWork, sb.ToString());
                                        if (ok)
                                            WorkingStatusMessage(WorkingStatus.DISCOVERY);

                                        break;
                                    default: // import
                                        if (textPathFile != "")
                                        {
                                            sb = BuildRequestImport(textMnemonic, pin, modelSelectedItem, address, callAddress, toolSelectedItem, textPathFile);
                                            if (sb.Length > 0)
                                                ok = WriteRequestImport(textPathXML, fileWork, sb.ToString());
                                            if (ok)
                                                WorkingStatusMessage(WorkingStatus.IMPORT);
                                        }
                                        else
                                            MessageBox.Show(Translations.MainWindow.String42, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);
                                        break;
                                }
                            }
                            else
                                MessageBox.Show(Translations.MainWindow.String61, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);

                        }

                        if (ok)
                        {
                            // historisation
                            if (historicalVisibility == Visibility.Visible)
                                HistoricalUpdate(user, password, address, callAddress, fileId);

                            // attente de la fin du traitement de la demande
                            timerCheckXmlEnded.Start();
                        }
                    }
                }
                else
                    MessageBox.Show(Translations.MainWindow.String56, contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Warning);

            }
            catch (Exception e)
            {
                MessageBox.Show(e.ToString(), contentDiscoveryImport, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandDelete
        public RelayCommand CommandDelete
        {
            get { return commandDelete; }
        }
        private RelayCommand commandDelete;

        private void executeDelete(object o)
        {
            try
            {
                if (SyntaxCheckMnemonic(textMnemonic, false, TITLE_SYNTAXCHECK_EQUIPMENT))
                {

                    MessageBoxResult result = MessageBox.Show(string.Format(Translations.MainWindow.String60, textMnemonic), Translations.MainWindow.Title10, MessageBoxButton.YesNoCancel, MessageBoxImage.Question);
                    if (result == MessageBoxResult.No)
                        if (historicalVisibility == Visibility.Visible)
                            HistoricalRemove(textMnemonic);

                    if (result == MessageBoxResult.Yes || result == MessageBoxResult.No)
                    {
                        bool ok = false;
                        GetFileWork(textMnemonic);
                        StringBuilder sb = new StringBuilder();
                        sb = BuildRequestDelete(textMnemonic);
                        if (sb.Length > 0)
                            ok = WriteRequestDelete(textPathXML, fileWork, sb.ToString());
                        if (ok)
                        {
                            WorkingStatusMessage(WorkingStatus.DELETE);
                            // attente de la fin du traitement de la demande
                            timerCheckXmlEnded.Start();
                        }
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String37, e.ToString()), Translations.MainWindow.Title10, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandPathModels
        public RelayCommand CommandPathModels
        {
            get { return commandPathModels; }
        }
        private RelayCommand commandPathModels;

        private void executePathModels(object o)
        {
            try
            {
                System.Windows.Forms.FolderBrowserDialog dialog = new System.Windows.Forms.FolderBrowserDialog();

                dialog.Description = Translations.MainWindow.String83;
                dialog.SelectedPath = textPathModels;
                dialog.ShowNewFolderButton = false;

                System.Windows.Forms.DialogResult result = dialog.ShowDialog();
                if (result == System.Windows.Forms.DialogResult.OK)
                {
                    if (textPathModels != dialog.SelectedPath)
                    {
                        TextPathModels = dialog.SelectedPath;
                        ChangeDirModels(textPathModels);
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String36, e.ToString()), Translations.MainWindow.Title2, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandPathXML
        public RelayCommand CommandPathXML
        {
            get { return commandPathXML; }
        }
        private RelayCommand commandPathXML;

        private void executePathXML(object o)
        {
            try
            {
                System.Windows.Forms.FolderBrowserDialog dialog = new System.Windows.Forms.FolderBrowserDialog();

                dialog.Description = Translations.MainWindow.String84;
                dialog.SelectedPath = textPathModels;
                dialog.ShowNewFolderButton = false;

                System.Windows.Forms.DialogResult result = dialog.ShowDialog();
                if (result == System.Windows.Forms.DialogResult.OK)
                {
                    if (textPathXML != dialog.SelectedPath)
                    {
                        TextPathXML = dialog.SelectedPath;
                        ChangeDirXML(textPathXML);
                    }
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String36, e.ToString()), Translations.MainWindow.Title12, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandPathFile
        public RelayCommand CommandPathFile
        {
            get { return commandPathFile; }
        }
        private RelayCommand commandPathFile;

        private void executePathFile(object o)
        {
            try
            {
                OpenFileDialog dialog = new OpenFileDialog();
                dialog.Title = Translations.MainWindow.String85;
                dialog.InitialDirectory = initialDirImport;
                dialog.DefaultExt = "*.*";
                bool? result = dialog.ShowDialog();
                if (result == true)
                {
                    TextPathFile = dialog.FileName;
                    initialDirImport = dialog.FileName.Remove(dialog.FileName.Length - (1 + dialog.SafeFileName.Length));
                }
            }
            catch (Exception e)
            {
                MessageBox.Show(string.Format(Translations.MainWindow.String35, e.ToString()), Translations.MainWindow.Title6, MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        #endregion

        #region commandErase
        public RelayCommand CommandErase
        {
            get { return commandErase; }
        }
        private RelayCommand commandErase;

        private void executeErase(object o)
        {
            if (historicalVisibility == Visibility.Visible)
                HistoricalErase();
        }
        #endregion

        #region commandHistorical
        public RelayCommand CommandHistorical
        {
            get { return commandHistorical; }
        }
        private RelayCommand commandHistorical;

        private void executeHistorical(object o)
        {
            HistoricalLoad();
        }
        #endregion

        #region commandFilter
        public RelayCommand CommandFilter
        {
            get { return commandFilter; }
        }
        private RelayCommand commandFilter;

        private void executeFilter(object o)
        {
            if (historicalVisibility == Visibility.Visible)
                HistoricalFilter();
        }
        #endregion

        #region commandExit
        public RelayCommand CommandExit
        {
            get { return commandExit; }
        }
        private RelayCommand commandExit;

        private void executeExit(object o)
        {
            if (enabledWork == false)
            {
                // opération avec ou sans timer
                switch (workingTimer)
                {
                    // opération avec Timer
                    case WorkingStatus.DISCOVERY:
                    case WorkingStatus.IMPORT:
                    case WorkingStatus.UPDATE:
                    case WorkingStatus.DELETE:
                    case WorkingStatus.TZ_READ:
                    case WorkingStatus.TZ_WRITE:
                        MessageBoxResult resultTimer = MessageBox.Show(Translations.MainWindow.String62, Translations.MainWindow.Title9, MessageBoxButton.OKCancel, MessageBoxImage.Question);
                        if (resultTimer == MessageBoxResult.Yes || resultTimer == MessageBoxResult.OK)
                        {
                            // arrêt du timer
                            timerCheckXmlEnded.Stop();

                            string file = dirRequest + "\\" + fileWork;
                            FileRename(file + EXTENSION_XML, file + ".cancel", true);
                            WorkingStatusMessage(WorkingStatus.NOTHING);
                        }
                        break;

                    // opérations sans Timer
                    case WorkingStatus.XSLT_TRANSFORMATION:
                    case WorkingStatus.XSLT_CONVERSION:
                        MessageBoxResult result = MessageBox.Show(Translations.MainWindow.String62, Translations.MainWindow.Title9, MessageBoxButton.OKCancel, MessageBoxImage.Question);
                        if (result == MessageBoxResult.Yes || result == MessageBoxResult.OK)
                            WorkingStatusMessage(WorkingStatus.NOTHING);
                        break;

                    // autres opérations
                    case WorkingStatus.XSLT_CONVERSION_MANUAL:
                        break;

                    case WorkingStatus.NOTHING:
                    default:
                        exit = true;
                        View.Close();
                        break;
                }
            }
            else
            {
                exit = true;
                View.Close();
            }

        }
        #endregion

        #region CallBack changement de call address
        public void ChangePhone(int index, string oldValue, string newValue)
        {
            if (ctrlPSTNVM[index].Visibility == Visibility.Visible)
            {
                // Est-ce le premier controle visible de ce type
                int i;
                for (i = 0; i < index; i++)
                {
                    if (ctrlPSTNVM[i].Visibility == Visibility.Visible)
                        break;
                }

                if (i == index)
                {
                    // c'est le 1er controle visible de ce type
                    // propagation de la valeur aux autres qui seraient identiques en valeur
                    for (i = index + 1; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlPSTNVM[i].Visibility == Visibility.Visible)
                        {
                            if (ctrlPSTNVM[i].TextAddress == oldValue)
                                ctrlPSTNVM[i].TextAddress = newValue;
                        }
                    }
                }
            }
        }

        public void ChangeIP(int index, string oldValue, string newValue)
        {
            if (ctrlTCPIPVM[index].Visibility == Visibility.Visible)
            {
                // Est-ce le premier controle visible de ce type
                int i;
                for (i = 0; i < index; i++)
                {
                    if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                        break;
                }

                if (i == index)
                {
                    // c'est le 1er controle visible de ce type
                    // propagation de la valeur aux autres qui seraient identiques en valeur
                    for (i = index + 1; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                        {
                            if (ctrlTCPIPVM[i].TextIP == oldValue)
                                ctrlTCPIPVM[i].TextIP = newValue;
                        }
                    }
                }
            }
        }

        public void ChangePort(int index, string oldValue, string newValue)
        {
            if (ctrlTCPIPVM[index].Visibility == Visibility.Visible)
            {
                // Est-ce le premier controle visible de ce type
                int i;
                for (i = 0; i < index; i++)
                {
                    if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                        break;
                }

                if (i == index)
                {
                    // c'est le 1er controle visible de ce type
                    // propagation de la valeur aux autres qui seraient identiques en valeur
                    for (i = index + 1; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlTCPIPVM[i].Visibility == Visibility.Visible)
                        {
                            // subtilité par rapport à l'adresse IP
                            // ne propage le port que si l'IP est identique
                            if (ctrlTCPIPVM[i].TextPort == oldValue && ctrlTCPIPVM[index].TextIP == ctrlTCPIPVM[i].TextIP)
                                ctrlTCPIPVM[i].TextPort = newValue;
                        }
                    }
                }
            }
        }
        public void ChangeRAS(int index, string oldValue, string newValue)
        {
            if (ctrlRASVM[index].Visibility == Visibility.Visible)
            {
                // Est-ce le premier controle visible de ce type
                int i;
                for (i = 0; i < index; i++)
                {
                    if (ctrlRASVM[i].Visibility == Visibility.Visible)
                        break;
                }

                if (i == index)
                {
                    // c'est le 1er controle visible de ce type
                    // propagation de la valeur aux autres qui seraient identiques en valeur
                    for (i = index + 1; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlRASVM[i].Visibility == Visibility.Visible)
                        {
                            if (ctrlRASVM[i].TextAddress == oldValue)
                                ctrlRASVM[i].TextAddress = newValue;
                        }
                    }
                }
            }
        }

        public void ChangeCallAddress(int index, string oldValue, string newValue)
        {
            if (ctrlNULLVM[index].Visibility == Visibility.Visible)
            {
                // Est-ce le premier controle visible de ce type
                int i;
                for (i = 0; i < index; i++)
                {
                    if (ctrlNULLVM[i].Visibility == Visibility.Visible)
                        break;
                }

                if (i == index)
                {
                    // c'est le 1er controle visible de ce type
                    // propagation de la valeur aux autres qui seraient identiques en valeur
                    for (i = index + 1; i < (int)DevioConst.MAX_CALL_OUTGOING; i++)
                    {
                        if (ctrlNULLVM[i].Visibility == Visibility.Visible)
                        {
                            if (ctrlNULLVM[i].TextAddress == oldValue)
                                ctrlNULLVM[i].TextAddress = newValue;
                        }
                    }
                }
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

    public class ConvertConversion : System.Windows.Data.IValueConverter
    {
        public object Convert(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            if ((string)value == MainWindowVM.ITEM_NO_CONVERSION)
                return "";
            else
                return value;
        }
        public object ConvertBack(object value, Type targetType, object parameter, System.Globalization.CultureInfo culture)
        {
            throw new NotImplementedException();
        }
    }
}

//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTInterface_h
#define DevIOIEVTInterface_h

#include "DevIOIEVTHttpFileImportApi.h"
#include "DevIOIEVTEquipments.h"

#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

#include <boost/regex.hpp>

#define ARGTYPE_VTXML		"VTXML"
#define ARGTYPE_EWON		"eWON"
#define ARGTYPE_LERNE		"LERNE"
#define ARGTYPE_IJINUS		"IJINUS"
#define ARGTYPE_PCVUE		"PCVUE"
#define ARGTYPE_XILOG		"XILOG"
#define ARGTYPE_SCHNEIDER	"SCHNEIDER"
#define ARGTYPE_TAIGA		"TAIGA"
#define ARGTYPE_PROTIGHT	"PROTIGHT"
#define ARGTYPE_PROTIGHT2	"PROTIGHT2"
#define ARGTYPE_MANG		"MANG"
#define ARGTYPE_DTU2		"DTU2"
#define ARGTYPE_NITROLOG	"NITROLOG"
#define ARGTYPE_CASIP		"CASIP"
#define MAX_SIZE_LINE_FILE_TRUE 1024

#define TICKS_PER_SECOND 10000000
#define EPOCH_DIFFERENCE 11644473600

namespace DevIO { namespace IEVT {

enum VTTYPE
{
	VTTYPE_VTXML,
	VTTYPE_EWON,
	VTTYPE_LERNE,
	VTTYPE_IJINUS,
	VTTYPE_PCVUE,
	VTTYPE_XILOG,
	VTTYPE_SCHNEIDER,
	VTTYPE_TAIGA,
	VTTYPE_PROTIGHT,
	VTTYPE_PROTIGHT2,
	VTTYPE_MANG,
	VTTYPE_DTU2,
	VTTYPE_NITROLOG,
	VTTYPE_CASIP,
	VTTYPE_MAX
	
};

/// @brief Représente l'interface VT
class DevIOIEVTInterface
{
	public:
		DevIOIEVTInterface ();

		/// @brief Fonction principale appelée par ::main
		VOID main( INT Argc, CHAR *Argv[] );

		static DevIOIEVTInterface & global()
			{ return *pVTInterface; }

		volatile DevIOMutex & mutex() volatile;

		/// Démarrer le thread fileProcessing
		VOID startFileProcessing() volatile;

		/// Arrête et attend la fin du thread fileProcessing
		VOID stopFileProcessing() volatile;

		VOID tokenize( std::vector<std::string> &Field, std::string header, std::string delim );
		
		const std::string & serverName() const
			{ return m_szServerName; }

		const std::string & dataBasePath() const
			{ return m_dataBasePath; }

		const std::string & cmd() const
			{ return m_cmd; }

		const std::string& binPath() const
			{	return m_binPath; }

		const std::string & pathXML() const
			{ return m_pathXML; }

		const std::string & pathConsigne() const
			{ return m_pathConsigne; }

		const std::string& apiKey() const
			{ return m_apiKey; }

		const std::string& listenUrl() const
			{ return m_listenUrl; }

		const std::string& fileType() const
			{ return m_fileType; }

		const std::string& fileName() const
			{ return m_fileName; }

		const std::string& fileContent() const
			{ return m_fileContent; }

		const BOOL & historicalUDCNX() const
			{ return m_historicalUDCNX; }

		const BOOL & isIHDC() const
			{ return m_bIHDC; }

		const bool& isLocalTime() const
			{ return m_isLocalTime; }

		unsigned short getDayTimer() const
			{ return m_dayTimer; }
		
		unsigned short getTimeOut() const
			{ return m_defaultTimeout; }

		unsigned short port() const
			{ return m_port; }

		unsigned short requestTimeout() const
			{ return m_requestTimeout; }

		bool http() const
			{ return m_http; }

		bool https() const
			{ return m_https; }

		bool folderMonitoring() const
			{ return m_folderMonitoring; }

		BOOL stopping() const
			{ return m_stopping; }

		bool apiCommand() const
			{ return m_apiCommand;}

		unsigned long  FileTimeToPosix(const FILETIME ft);

		void timerTimeout(const DevIOTimerEvent & event);
		void startTimer(unsigned long delay);
		void stopTimer();
		bool excludeFile(std::string const& f) { return !m_exclude.empty() && boost::regex_match(f, m_exclude); }

		VOID autoDeleteFile();

		VOID setupBinPath();

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeHandle,					///< Handle de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeIhdc,
			ParamIeLog,						///< Indicateur de journalisation
			ParamIeCmd,						///< commande pour unzip/zip des fichiers
			ParamIeLocalTime,
			ParamIeAPIKey,
			ParamIePort,
			ParamIeAPIHTTP,
			ParamIeAPIHTTPS,
			ParamIeHTTPRequestTimeout,
			ParamIeListenUrl,
			ParamIeFileType,
			ParamIeFileName,
			ParamIeFileContent,
			ParamIeFolderMonitoring,
			ParamIeAPICommand,
			ParamPath,						///< chemin de scrutation des fichiers
			ParamPathConsigne,				///< Chemin de dépôt des fichiers de consignes
			ParamType,						///< type de fichier scrutés
			ParamHUDCNX,					// deconnexion après absorption d'un fichier
			ParamEqType,					// Type Xilog
			ParamDayTimer,
			ParamMinFileAge,				///< Age mini du fichier (last modified) avant traitement
			ParamExclude,
			ParamLast
		};

		DevIOParameters parameters;					///< Liste des paramètres formels

		const VTTYPE & vtType() const
			{ return m_vtType; }

		static PCSTR m_szVersion;							///< Version de l'IE

		class InitError {};

		bool ValueLerneIsTrue(std::string value);
		void saveQueryFile(const std::string& fileName, const std::string& content, const std::string& fileExt);
		DWORD httpFileProcessing(std::map<std::string, std::string> queryMap);
		DWORD httpCommandsProcessing(const std::string& equipmentAdress, const std::string& requestId);

		std::string m_taigaFile;
		bool m_Ready;

		DevIOIEVTHttpFileImportApi::Ptr pHttpFileImportApi;

	private:
		std::string	m_szServerName;
		std::string	m_szInternalName;
		std::string	m_binPath;
		std::string	m_dataBasePath;
		std::string m_type;
		USHORT m_defaultTimeout;
		USHORT m_defaultMaxRetry;
		USHORT m_requestTimeout;
		std::string	m_pathXML;
		std::string	m_fileXML;
		std::string	m_cmd;
		std::string	m_pathConsigne;
		std::string	m_apiKey;
		std::string m_listenUrl;
		std::string m_fileType;
		std::string m_fileName;
		std::string m_fileContent;

		USHORT m_usNumber;
		unsigned short m_dayTimer; //Nmbre de jour à mettre dans le timer pour la suppression de fcihiers ".ended"
		unsigned short m_port;
		BOOL m_bLog;
		BOOL m_bIHDC;
		BOOL m_historicalUDCNX;
		BOOL m_stopping; ///< Indicateur de demande d'arret du thread fileProcessing
		bool m_apiCommand;
		bool m_isLocalTime;
		bool m_http;
		bool m_https;
		bool m_folderMonitoring;
		_DEVIO_OBJECT_HANDLE m_hHandle;
		VTTYPE m_vtType;
		DevIO::kit::Thread m_fileProcessingThread;
		volatile DevIOMutex m_fileProcessingMutex;
		std::auto_ptr<DevIOTimer> m_timer;
		std::set<std::string> m_trueValuesList; //liste des valeur à true (exemple MARCHE)
		unsigned long m_fileMinAge;
		boost::regex m_exclude;

		VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
		VOID InitTrueValue();
		bool compareTime(FILETIME const& ft, FILETIME const& now);
		DWORD fileProcessing(LPVOID unused);

		volatile DevIOIEVTEquipments m_connectedEquipments;	///< Liste des équipements connectés

		static DevIOParameterDescription m_parametersDescription[];

		static DevIOIEVTInterface * pVTInterface;		///< Objet statique principal

		class DevIOKitInitializer
		{
			public:
				DevIOKitInitializer( const std::string & szInternalName, const std::string & szServerName );
				~DevIOKitInitializer();
		};

};
typedef DevIOScopedLockPtr<DevIOIEVTInterface> DevIOIEVTInterfaceLocked; 

}}

#endif // DevIOIEVTInterface_h

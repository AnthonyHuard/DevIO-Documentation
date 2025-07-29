/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/


#ifndef _APIARCH_DLL
	#define _APIARCH_DLL

#if !defined(_APIARCH_)
	#ifdef APIARCH_DLL
		#define APIARCH
	#else
		#define APIARCH __declspec(dllimport) // Fonctions importées
	#endif
#else
    #define 	APIARCH __declspec(dllexport) // Fonctions exportées
#endif

#define PARM_DIR_CSV					"DIR_CSV="
#define PARM_DIR_MESURE					"DIR_MESURE="
#define PARM_TIMER						"DATE_TIME="
#define PARM_STATION					"SITE="

#define NAME_ARCHIVE					"DevioArchivesFluks"
#define NAME_MESURES_FILE				"mesures"
#define NAME_SITES_FILE					"site"
#define NAME_EQUIP_FILE					"equipements"
#define NAME_INSTALLATIONS_FILE			"installations"
#define NAME_SAVE_DATE_FILE				"TimeLastSent"

#define NAME_SEP						":"
#define CSV_SEP							";"

#define DELTA							15*60
#define DEVIO_LEN_ARCHIVE_VALUE_ASCII	512


BOOL G_bclose = FALSE;
CRITICAL_SECTION criticalSection;

std::fstream logFile;
std::fstream MesuresFile;
std::fstream INIFile;

std::string PathBin;
std::string PathDbBin;
std::string PathLogFile;
std::string PathMesuresFile;
std::string PathSaveLastDateFile;
std::string PathEquipmentsFile;
std::string PathStationsFile;
std::string PathINIFile;
std::string PathLogDirectory;
std::string PathCSVDirectory;
std::string PathMesuresDirectory;

bool SendNow = false;
std::vector<time_t> vUlTime;
std::set<std::string> vInstallationPending;



#define LEN_LOG_MSG 255
CHAR achLogMsg[LEN_LOG_MSG];


class Mesures
{
	public:
		Mesures() {};
		std::string EquipId;
		std::string date;
		std::string val;
};

class DataInfos
{
	public:
		DataInfos(const std::string& equipement, const std::string& block, const std::string& data) { m_equipement = equipement; m_block = block; m_data = data;};

		bool operator<(const DataInfos & rhs) const
		{
			int compare = m_data.compare( rhs.m_data );
			if ( compare < 0 ) return true;
			return false;
		}


	std::string m_equipement;
	std::string m_block;
	std::string m_data;

};

class Equip
{
public:
	Equip() {};

	bool operator<(const Equip & rhs) const
	{
		int compare = id.compare( rhs.id );
		if ( compare < 0 ) return true;
		if ( compare > 0 ) return false;

		compare = descp.compare( rhs.descp );
		if ( compare < 0 ) return true;
		if ( compare > 0 ) return false;

		compare = name.compare( rhs.name );
		if ( compare < 0 ) return true;
		return false;
	}


	std::string id;
	std::string InstallationId;
	std::string name;
	std::string descp;
	std::string type;
	std::string unit;
	std::string	valAlarm;
	std::string levelAlarm;
	std::string	numDecimal;
	std::string lowAlarm;
	std::string highAlarm;
};


class Installation
{
public:
	Installation() {};

	bool operator<(const Installation & rhs) const
	{
		int compare = id.compare( rhs.id );
		if ( compare < 0 ) return true;
		if ( compare > 0 ) return false;

		compare = name.compare( rhs.name );
		if ( compare < 0 ) return true;
		return false;
	}

	std::string id;
	std::string name;
	std::string descp;
	std::string siteName;
	std::set<Equip> vEquip;
};

class Site
{
	public:
		Site() {};


			 
		std::string id;
		std::string name;
		std::set<Installation> vInstallation;
};

std::map< std::string,  std::set<DataInfos> > mapInstallEquip;
Site site;

#endif

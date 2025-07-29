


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

#pragma warning( disable: 4786 )

#define _WIN32_WINNT 0x0400

#define _DEVIO_ARCHIVES_DB_

#define INCL_BASE


/****************************************************************************
Liste des includes
****************************************************************************/

// includes Windows
#include <WinSock2.h>
#include <windows.h>
#include <fstream>  
#include <time.h>
#include <devio.h>
#include "mongo/client/dbclient.h"
#include "DevIOKitScrambleText.h"
#include "ServError.h"


// includes des produits
#include "DevIOCreateThread.h"

extern "C" 
{
	#include "servren.h"	// APIRIC liens fonctions apiric
	#include "serv.h"		// APIRIC services
}


#include "DevIO.h"		// DEVIO
#include "DevIOArchivesMongoDb.h"
#include "DevioArchives.h"
#include <boost/format.hpp>

#define DEVIO_LEN_CRYPT_PWD			25

#define TAG_SERVER					"SERVER:"
#define TAG_BASE					"BASE:"
#define TAG_USER					"USER:"
#define TAG_PWD						"PWD:"
#define TAG_NAMESPACE_FORMAT		"NAMESPACE_FORMAT:"
#define TAG_HISTO_COLLECTION		"HISTO_COLLECTION:"
#define TAG_REAL_TIME_COLLECTION	"REAL_TIME_COLLECTION:"	
#define TAG_RT_LIVE_COLLECTION		"RT_LIVE_COLLECTION:"
#define TAG_DATE_FORMAT				"DATE_FORMAT:"	
#define TAG_INSERT_REQUEST			"INSERT_REQUEST:"
#define TAG_UPDATE_REQUEST1			"UPDATE_REQUEST1:"
#define TAG_UPDATE_REQUEST2			"UPDATE_REQUEST2:"
#define TAG_ARGUMENT				"ARGUMENT:"

std::ofstream				hFILEDevIoMongoAnalyseur;
std::ostringstream 			achRepDevIoMongoAnalyser;
BOOL						G_bclose = FALSE;
USHORT						G_usNbErrorWrite = 0;
HSYSSEM						hDevIOAccesMongo;
HSYSSEM						hDevIOAccesMultiWriteMongo;

/**
	%1%		Year
	%2%		Month
	%3%		Day
	%4%		Hours
	%5%		Minutes
	%6%		Seconds
	%7%		Millisecs
*/
std::string		G_aucDateFormat = "%1$04u-%2$02u-%3$02uT%4$02u:%5$02u:%6$02u.%7%Z";
/**
	%1%		DataBaseName
	%2%		CollectionName
*/
std::string		G_aucNamespaceFormat = "%1%.%2%";
/**
	%1%		FormattedDate
	%2%		Type
	%3%		EquipmentName
	%4%		NameSeparator
	%5%		VariableName
	%6%		Handle
	%7%		StatusText
	%8%		StatusNumber
	%9%		Value
	%10%	RecordType
	%11%	Year
	%12%	Month
	%13%	Day
	%14%	Hours
	%15%	Minutes
	%16%	Seconds
	%17%	Millisecs
	%18%	Argument
	%19%	ServerName
	%20%	ComputerName
	%21%	OriginalTypeName
	%22%	FinalTypeName
	%23%	RecordTypeName
	%24%	RecordFamilyName
*/
std::string		G_aucInsertRequestFormat = "{'szDate' : {'$date' : \"%1%\" }, 'szType' : '%2%', 'szEqName' : '%3%', 'szVarName' : '%5%', 'ulHandle' : % 6 % , 'szState' : '%7%', 'szValue' : '%9%', 'usState' : '%8%', 'usTypeRecord' : '%10%' }";

std::string		G_aucUpdateRequestFormat1 = "{'szEqName' : '%3%' , 'szVarName' : '%5%' , 'usTypeRecord' : '%10%'}";
std::string		G_aucUpdateRequestFormat2 = "{'$set' : {'szDate' : {'$date' : \"%1%\" }, 'szType' : '%2%' , 'ulHandle' : %6% , 'szState' : '%7%' , 'szValue' : '%9%' , 'usState' : '%8%'}}";

std::string		G_aucCollectionRealTime = "";
std::string		G_aucCollectionHisto = "";
std::string		G_aucCollectionRTLive = "";
std::string		G_aucArgument;
std::string		G_aucServerName;
std::string		G_aucComputerName;
std::string		G_aucNameStart = "";
std::string		G_aucNameEnd = "";
std::string		aucURI = CST_URI;
std::string		aucDSN = CST_DSN;
std::string		aucUID = CST_UID;
std::string		aucPWD = CST_PWD;

struct MONGO_ARCHIVE_RECORD {
	DEVIO_ARCHIVE_RECORD r;
	CHAR achFinalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
	CHAR achFinalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
	CHAR achOriginalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
	CHAR achOriginalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
	CHAR achTypeRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
	CHAR achFamilyRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII + 1];
};

boost::shared_ptr<mongo::DBClientConnection>	connection;

USHORT DevioGetArchiveDataBase(PSZ pszRepBin)
{
	USHORT				usError = DEVIO_OK;
	std::ifstream		hFileIni;
	std::size_t 		posTag;
	std::string			buffer;
	std::ostringstream	pszPathFileIni;
	CHAR				achPathLog[MAX_PATH + 1];
	time_t				lTime;
	
	time(&lTime);

	if (pszRepBin)
	{
		DevioSetGetPathSameLevel(pszRepBin, DEVIO_PATH_LOG, achPathLog);
		achRepDevIoMongoAnalyser << achPathLog << "\\DevioArchivesMongo" << lTime << ".log";
	}
	else
		achRepDevIoMongoAnalyser << "DevioArchivesMongo" << lTime << ".log";

	hFILEDevIoMongoAnalyseur.open(achRepDevIoMongoAnalyser.str(), std::ios::app | std::ios::unitbuf);

	if (pszRepBin)
		pszPathFileIni << pszRepBin << "\\DevioArchivesMongo.INI";
	else
		pszPathFileIni << "DevioArchivesMongo.INI";

	hFileIni.open(pszPathFileIni.str(), std::ios::in);

	if (hFileIni.is_open())
	{
		hFILEDevIoMongoAnalyseur << "The file " << pszPathFileIni.str() << " is opened : " << std::endl;

		while (std::getline(hFileIni,buffer))
		{
			if (buffer[0] == ';')
				continue;

			posTag = buffer.find(TAG_SERVER);
			if (posTag != std::string::npos)
			{
				aucURI = buffer.substr(posTag + strlen(TAG_SERVER));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_SERVER << " " << aucURI << std::endl;
			}

			posTag = buffer.find(TAG_BASE);
			if (posTag != std::string::npos)
			{
				aucDSN = buffer.substr(posTag + strlen(TAG_BASE));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_BASE << " " << aucDSN << std::endl;
			}

			posTag = buffer.find(TAG_USER);
			if (posTag != std::string::npos)
			{
				aucUID = buffer.substr(posTag + strlen(TAG_USER));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_USER << " " << aucUID << std::endl;
			}

			posTag = buffer.find(TAG_PWD);
			if (posTag != std::string::npos)
			{
				aucPWD = buffer.substr(posTag + strlen(TAG_PWD));
			}

			posTag = buffer.find(TAG_HISTO_COLLECTION);
			if (posTag != std::string::npos)
			{
				G_aucCollectionHisto = buffer.substr(posTag + strlen(TAG_HISTO_COLLECTION));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_HISTO_COLLECTION<<" "<< G_aucCollectionHisto << std::endl;
			}

			posTag = buffer.find(TAG_REAL_TIME_COLLECTION);
			if (posTag != std::string::npos)
			{
				G_aucCollectionRealTime = buffer.substr(posTag + strlen(TAG_REAL_TIME_COLLECTION));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_REAL_TIME_COLLECTION<<" "<<G_aucCollectionRealTime << std::endl;
			}

			posTag = buffer.find(TAG_RT_LIVE_COLLECTION);
			if (posTag != std::string::npos)
			{
				G_aucCollectionRTLive = buffer.substr(posTag + strlen(TAG_RT_LIVE_COLLECTION));
				hFILEDevIoMongoAnalyseur << "\t" << TAG_RT_LIVE_COLLECTION<<" "<< G_aucCollectionRTLive << std::endl;
			}

			posTag = buffer.find(TAG_DATE_FORMAT);
			if (posTag != std::string::npos)
				G_aucDateFormat = buffer.substr(posTag + strlen(TAG_DATE_FORMAT));
					
			posTag = buffer.find(TAG_INSERT_REQUEST);
			if (posTag != std::string::npos)
				G_aucInsertRequestFormat = buffer.substr(posTag + strlen(TAG_INSERT_REQUEST));
			
			posTag = buffer.find(TAG_UPDATE_REQUEST1);
			if (posTag != std::string::npos)
				G_aucUpdateRequestFormat1 = buffer.substr(posTag + strlen(TAG_UPDATE_REQUEST1));

			posTag = buffer.find(TAG_UPDATE_REQUEST2);
			if (posTag != std::string::npos)
				G_aucUpdateRequestFormat2 = buffer.substr(posTag + strlen(TAG_UPDATE_REQUEST2));

			posTag = buffer.find(TAG_NAMESPACE_FORMAT);
			if (posTag != std::string::npos)
				G_aucNamespaceFormat = buffer.substr(posTag + strlen(TAG_NAMESPACE_FORMAT));
			
			posTag = buffer.find(TAG_ARGUMENT);
			if (posTag != std::string::npos)
				G_aucArgument = buffer.substr(posTag + strlen(TAG_ARGUMENT));
		} 
		hFileIni.close();
	}
	else
	{
		hFILEDevIoMongoAnalyseur << "Opening the file " << pszPathFileIni.str() <<" failed" << std::endl;
		usError = DEVIO_NOT_FOUND;
	}

	if (hFILEDevIoMongoAnalyseur.is_open())
	{
		try {
			std::string formattedDate = (boost::format(G_aucDateFormat) %
				2012 %
				6 %
				14 %
				14 %
				54 %
				25 %
				"145").str();
		}
		catch (...) {
			hFILEDevIoMongoAnalyseur << "\t" << TAG_DATE_FORMAT << "format <" << G_aucDateFormat << "> incorrect" << std::endl;
		}

		hFILEDevIoMongoAnalyseur << "File DevioArchivesMongo" << lTime << ".log created on " << ctime(&lTime) << std::endl;
		hFILEDevIoMongoAnalyseur << "  SERVER:" << aucURI << std::endl;
		hFILEDevIoMongoAnalyseur << "  BASE:" << aucDSN << std::endl;
		hFILEDevIoMongoAnalyseur << "  USER:" << aucUID << std::endl;
		hFILEDevIoMongoAnalyseur << "  NAMESPACE_FORMAT:" << G_aucNamespaceFormat << std::endl;
		hFILEDevIoMongoAnalyseur << "  HISTO_TABLE:" << G_aucCollectionHisto << std::endl;
		hFILEDevIoMongoAnalyseur << "  REAL_TIME_TABLE:" << G_aucCollectionRealTime << std::endl;
		hFILEDevIoMongoAnalyseur << "  DATE_FORMAT:" << G_aucDateFormat << std::endl;
		hFILEDevIoMongoAnalyseur << "  NAME_START:" << G_aucNameStart << std::endl;
		hFILEDevIoMongoAnalyseur << "  NAME_END:" << G_aucNameEnd << std::endl;

		if (usError == DEVIO_NOT_FOUND)
			hFILEDevIoMongoAnalyseur.close();
	}
	return usError;
}

USHORT DevIOBaseMongoDBClose(VOID);
USHORT DevioBaseMongoreOpen(VOID);

DWORD WINAPI DevIOThreadMongo(LPVOID unused)
{
	//JR on reverifie la connection Mongo si on est en erreur
	USHORT usError;
	while (!G_bclose)
	{
		Sleep(10000); //attente 10 secondes
		if (G_usNbErrorWrite)
		{
			usError = DosSemRequest(hDevIOAccesMongo, SEM_INDEFINITE_WAIT);
			if (!usError)
			{
				hFILEDevIoMongoAnalyseur << "DevioThreadMongo reinit connection Mongo" << std::endl;
				DevIOBaseMongoDBClose();
				usError = DevioBaseMongoreOpen();
				if (!usError)
				{
					G_usNbErrorWrite = 0;
					if (G_bclose)
					{
						DevIOBaseMongoDBClose();
					}
				}
				usError = DosSemClear(hDevIOAccesMongo);
			}
		}
	}
	return 0;
}

extern "C" DEVIO_ARCHIVES_DB unsigned short DevIOArchivesDBOpen(char *pszDevIOPathFileBin, char *pszDevIOPathFileDvo, char *pcArguments)
{
	USHORT	usError = DEVIO_OK;
	DWORD	dwDevIOThreadID;	// ID du thread 
	HANDLE  hDevIOThread;		// Handle du thread
	
	usError = DevioGetArchiveDataBase(pszDevIOPathFileBin);
	if (usError != DEVIO_OK)
		return usError;

	usError = DevioBaseMongoreOpen();

	if (usError != DEVIO_OK)
		G_usNbErrorWrite += 1;

	usError = DosCreateSem(CSEM_PUBLIC, &hDevIOAccesMongo, "MONGO_REOPEN");

	// sémaphore de partage des accès multi applications clientes
	if (!usError && hDevIOAccesMongo)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesMongo);
	}
	else
		hFILEDevIoMongoAnalyseur << "DosCreateSem Error" << usError << "for MONGO_REOPEN" << std::endl;

	usError = DosCreateSem(CSEM_PUBLIC, &hDevIOAccesMultiWriteMongo, "MONGO_MULTIWRITE");

	// sémaphore de partage des accès multi applications clientes
	if (!usError && hDevIOAccesMultiWriteMongo)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesMultiWriteMongo);
	}
	else
		hFILEDevIoMongoAnalyseur << "DosCreateSem Error" << usError << "for MONGO_MULTIWRITE" << std::endl;

	// Lancement du thread de gestion des taches
	hDevIOThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
		0,
		DevIOThreadMongo,
		NULL,				// paramètres du thread
		0,
		&dwDevIOThreadID);

	return (usError);
}

USHORT DevioBaseMongoreOpen(VOID)
{
	USHORT			usError = DEVIO_OK;
	std::string		errmsg;
	char PasswordDecrypt[DEVIO_LEN_CRYPT_PWD];
	DevIOKitUnscrambleText64(aucPWD.c_str(), PasswordDecrypt, DEVIO_LEN_CRYPT_PWD);

	try {
		mongo::client::GlobalInstance instance;
		if (!instance.initialized()) 
		{
			hFILEDevIoMongoAnalyseur << "DevioBaseMongoreOpen CreateInstance Error " << instance.status() << std::endl;
			return DEVIO_SYSTEM_ERROR;
		}
		connection.reset( new mongo::DBClientConnection );
		connection->connect(aucURI, errmsg);
		if (connection->isFailed()) 
		{
			hFILEDevIoMongoAnalyseur << "DevioBaseMongoreOpen Open Error " << errmsg << std::endl;
			return DEVIO_SYSTEM_ERROR;
		}
		errmsg.clear();
		if (!connection->auth(aucDSN, aucUID, PasswordDecrypt, errmsg)) {
			hFILEDevIoMongoAnalyseur << "DevioBaseMongoreOpen Open error: " << errmsg << std::endl;
			return DEVIO_SYSTEM_ERROR;
		}

		hFILEDevIoMongoAnalyseur << "Data Base is opened " << std::endl;

	} catch (const mongo::DBException& e) {
		hFILEDevIoMongoAnalyseur << "DevioBaseMongoreOpen Open Error " << e.what() << " " << e.getCode() << std::endl;
		return DEVIO_SYSTEM_ERROR;
	}
	return (usError);
}
	
extern "C" DEVIO_ARCHIVES_DB unsigned short DevIOArchivesDBClose(void)
{
	USHORT		usError = DEVIO_OK;
	time_t		lTime;

	usError = DosSemRequest(hDevIOAccesMongo, SEM_INDEFINITE_WAIT);
	if (!usError)
	{
		G_usNbErrorWrite = 0;
		G_bclose = TRUE;

		usError = DevIOBaseMongoDBClose();

		if (hFILEDevIoMongoAnalyseur)
		{
			time(&lTime);
			hFILEDevIoMongoAnalyseur << "File closed on " << ctime(&lTime) << std::endl;
			hFILEDevIoMongoAnalyseur.close();
		}

		usError = DosSemClear(hDevIOAccesMongo);
	}
	return (usError);
}

USHORT DevIOBaseMongoDBClose(VOID)
{
	USHORT		usError = DEVIO_OK;

	connection.reset();

	return (usError);
}

std::string FormatNamespace(std::string stringDB, std::string stringCollection)
{
	std::string formattedNamespace;
	try {
		boost::format fmter(G_aucNamespaceFormat);
		fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

		formattedNamespace = (fmter %
			stringDB %
			stringCollection).str();
	}
	catch (std::exception& e) {
		formattedNamespace = (boost::format("<%1%>,<%2%>") %
			stringDB %
			stringCollection).str();

		hFILEDevIoMongoAnalyseur << "ERROR Bad date format <" << e.what() << ">" << std::endl;
	}
	return formattedNamespace;
}

std::string FormatRequest(MONGO_ARCHIVE_RECORD* psRecord, struct tm* psTime, std::string stringRequest ,BOOL& connectError)
{
	PCHAR	pchSeparator = "";
	CHAR	aucName[DEVIO_LEN_OBJECT_LONG_NAME + 1];

	strcpy(aucName, psRecord->r.aucName);

	PCHAR	p = strchr(aucName, '.');
	if (p == 0)
	{
		p = strchr(aucName, ':');
		if (p == 0)
			p = "";
		else
		{
			pchSeparator = ":";
			*p = '\0';
			p += 1;
			PCHAR p2 = strchr(p, ':');
			if (p2 != 0)
			{
				p = p2 + 1;
			}
		}
	}
	else
	{
		pchSeparator = ".";
		*p = '\0';
		p += 1;
	}

	std::string formattedDate;
	try {
		boost::format fmter(G_aucDateFormat);
		fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

		formattedDate = (fmter %
			(psTime->tm_year + 1900) %
			(psTime->tm_mon + 1) %
			psTime->tm_mday %
			psTime->tm_hour %
			psTime->tm_min %
			psTime->tm_sec %
			psRecord->r.achMilliSeconds).str();
	}
	catch (std::exception& e) {
		formattedDate = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>") %
			(psTime->tm_year + 1900) %
			(psTime->tm_mon + 1) %
			psTime->tm_mday %
			psTime->tm_hour %
			psTime->tm_min %
			psTime->tm_sec %
			psRecord->r.achMilliSeconds).str();
		hFILEDevIoMongoAnalyseur << "ERROR Bad date format <" << e.what() << ">" << std::endl;
	}

	std::string formattedRequest;
	try {
		boost::format fmter(stringRequest);
		fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

		formattedRequest = (fmter %
			formattedDate %
			psRecord->r.achObjectTypeTxt %
			aucName %
			pchSeparator %
			p %
			psRecord->r.achHandle %
			psRecord->r.achStateTxt %
			psRecord->r.achState %
			psRecord->r.achValueTxt %
			psRecord->r.achTypeRecord %
			(psTime->tm_year + 1900) %
			(psTime->tm_mon + 1) %
			psTime->tm_mday %
			psTime->tm_hour %
			psTime->tm_min %
			psTime->tm_sec %
			psRecord->r.achMilliSeconds %
			G_aucArgument %
			G_aucServerName %
			G_aucComputerName %
			psRecord->achOriginalTypeTxt %
			psRecord->achFinalTypeTxt %
			psRecord->achTypeRecordTxt %
			psRecord->achFamilyRecordTxt).str();
	}
	catch (std::exception& e) {
		hFILEDevIoMongoAnalyseur << "ERROR Bad insert request format <" << e.what() << ">" << std::endl;

		formattedRequest = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>,<%9%>,<%10%>,<%11%>,<%12%>,<%13%>,<%14%>,<%15%>,<%16%>,<%17%>,<%18%>,<%19%>,<%20%>") %
			formattedDate %
			psRecord->r.achObjectTypeTxt %
			aucName %
			pchSeparator %
			p %
			psRecord->r.achHandle %
			psRecord->r.achStateTxt %
			psRecord->r.achState %
			psRecord->r.achValueTxt %
			psRecord->r.achTypeRecord %
			(psTime->tm_year + 1900) %
			(psTime->tm_mon + 1) %
			psTime->tm_mday %
			psTime->tm_hour %
			psTime->tm_min %
			psTime->tm_sec %
			psRecord->r.achMilliSeconds %
			G_aucArgument %
			G_aucServerName %
			G_aucComputerName %
			psRecord->achOriginalTypeTxt %
			psRecord->achFinalTypeTxt %
			psRecord->achTypeRecordTxt %
			psRecord->achFamilyRecordTxt).str();
		connectError = true;
	}
	return formattedRequest;
}

USHORT DevioBaseMongoUpdate(MONGO_ARCHIVE_RECORD* psRecord, struct tm* psTime , std::string stringCollection, BOOL reconnectPending)
{
	USHORT		usError = DEVIO_OK;	
	std::string formattedRequest1;
	std::string formattedRequest2;
	std::string formattedNamespace = FormatNamespace(aucDSN, stringCollection);

	try {
		formattedRequest1 = FormatRequest(psRecord, psTime, G_aucUpdateRequestFormat1, reconnectPending);
		formattedRequest2 = FormatRequest(psRecord, psTime, G_aucUpdateRequestFormat2, reconnectPending);
		
		if (!connection->isFailed())
		{
			mongo::BSONObj up = mongo::fromjson(formattedRequest1);
			mongo::BSONObj date = mongo::fromjson(formattedRequest2);
			connection->update(formattedNamespace, up, date);
			std::string err = connection->getLastError();

			if (!err.empty()) 
			{
				formattedRequest1 = FormatRequest(psRecord, psTime, G_aucInsertRequestFormat, reconnectPending);
				mongo::BSONObj ins = mongo::fromjson(formattedRequest1);
				connection->insert(formattedNamespace, ins);
				err = connection->getLastError();
			}
		}
	}
	catch (const mongo::DBException& e) {
		hFILEDevIoMongoAnalyseur << e.what() << std::endl;
		hFILEDevIoMongoAnalyseur << "Request1 skipped:" << formattedRequest1 << " , Request2 skipped : " << formattedRequest2 << std::endl;
		usError = DEVIO_DISCONNECTION;
	}
	return (usError);
}



USHORT DevioBaseMongoWrite(MONGO_ARCHIVE_RECORD* psRecord, struct tm* psTime, std::string stringCollection, BOOL reconnectPending)
{
	USHORT		usError = DEVIO_OK;

	std::string		formattedRequest = FormatRequest(psRecord, psTime, G_aucInsertRequestFormat, reconnectPending);
	std::string		formattedNamespace = FormatNamespace(aucDSN,stringCollection);
	mongo::BSONObj	objRequest = mongo::fromjson(formattedRequest);
	if (!reconnectPending && !connection->isFailed())
	{
		try {
			connection->insert(formattedNamespace, objRequest);
		}
		catch (const mongo::DBException& e)
		{
			hFILEDevIoMongoAnalyseur << e.toStatus() << "(" << e.what() << "=" << e.getCode()<<")"<<std::endl;
			usError = DEVIO_DISCONNECTION;
		}
	}
	else
		usError = DEVIO_DISCONNECTION;

	if (usError)
		hFILEDevIoMongoAnalyseur << " Request skipped: " << formattedRequest <<std::endl;

	return (usError);
}

VOID DevIOValue2TextMongo(PSZ pszValue, ULONG ulengthbuffer, USHORT usObjectType, _DEVIO_VALUE sValue)
{
	CHAR	pszValeur[512];
	CHAR	pszValeurArray[10];
	USHORT	usCmp;
	PUSHORT pusString;
	// raz chaine ;

	memset(pszValeur, 0, 512);
	memset(pszValue, 0, ulengthbuffer);

	if (usObjectType != DEVIO_UNSIGNIFIANT_S)
	{
		if (usObjectType & DEVIO_DATA_TYPE_2_DOUBLE)
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur, "%.20g", sValue.d);
		}
		else
		{
			switch (usObjectType)
			{
			case DEVIO_SERVER:
				strcpy(pszValeur, "Server");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur, "ChannelInterface");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur, "ChannelParameters");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur, "%u", sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur, "%u", sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur, "%u", sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				// a t'on un buffer
				if ((sValue.sBuffer.pvData) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
					&& (sValue.sBuffer.usLength > 0) && (sValue.sBuffer.usLength <= 511)) // secu supplementaire a cause des memset pas faits
				{
					memset(pszValeur, 0, 255);
					memcpy(pszValeur, sValue.sBuffer.pvData, min(sValue.sBuffer.usLength, 511));
				}
				else
					sprintf(pszValeur, "%u", sValue.us);
				break;

			case DEVIO_BLOC:
				sprintf(pszValeur, "%u", sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur, "%u", sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur, "%u", sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur, "%c", sValue.c);

				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur, "%c", sValue.c);

				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur, "%hu", sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur, "%hi", sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur, "%u", sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur, "%i", sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur, "%lu", sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur, "%li", sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur, "%f", sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur, "%e", sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur, "DayTime");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur, "structure <%u><%u>	",
					sValue.sBuffer.usLengthMax, sValue.sBuffer.usLength);

				for (usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
				{
					if ((strlen(pszValeur) + sizeof(pszValeurArray)) < 512)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray, "<%02x>",
							((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
						// ajouter la valeur
						strcat(pszValeur, pszValeurArray);
					}
				}
				break;
			case DEVIO_DATA_ARRAY:
				if ((sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE) ||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR) ||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR))
				{
					memset(pszValeur, 0, 255);
					memcpy(pszValeur, sValue.sBuffer.pvData, min(sValue.sBuffer.usLength, 511));
				}
				else
				{
					sprintf(pszValeur, "ARRAY <%u><%u>",
						sValue.sBuffer.usLengthMax, sValue.sBuffer.usLength);

					for (usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					{
						if ((strlen(pszValeur) + sizeof(pszValeurArray)) < 512)
						{
							// encore de la place...creer l'affichage de l avaleur de cet octet
							sprintf(pszValeurArray, "<%02x>",
								((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
							// ajouter la valeur
							strcat(pszValeur, pszValeurArray);
						}
					}
					break;

				}
				break;
			case DEVIO_DATA_STRING:
				pusString = (PUSHORT)sValue.sBuffer.pvData;
				for (usCmp = 0; usCmp < sValue.sBuffer.usLength / 2; usCmp++)
				{
					pszValeur[usCmp] = (CHAR)pusString[usCmp];
				}
				break;

			case DEVIO_DATA_COUNTER:
				strcpy(pszValeur, "Counter");
				break;

			case DEVIO_DATA_CHRONOMETER:
				strcpy(pszValeur, "Chronometer");
				break;
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur, "?Historical");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:
				//sprintf(pszValeur,"?HistoricalRecords");
				// lorsque le type de donnee issu d'un historique n'est pas connu,
				// on se permet de recuperer la valeur passee sous forme de double
				sprintf(pszValeur, "%e", sValue.d);
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur, "?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur, "%e", sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
				sprintf(pszValeur, "%u", sValue.b);
				break;
			default:
				sprintf(pszValeur, "<?ObjectType:%u ", usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur, "?ObjectType:%u ", usObjectType);
	}

	if (pszValue)
		memcpy(pszValue, pszValeur, min(strlen(pszValeur), ulengthbuffer));
}

extern "C" DEVIO_ARCHIVES_DB unsigned short DevIOArchivesDBRecord(
	_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
	_DEVIO_TIME sDevioTime,
	unsigned long ulHandle,
	char* pszName,
	char* pszDescription,
	_DEVIO_VALUE sPhysicalValue,
	unsigned short usState,
	unsigned short usType,
	char* pszOthersParameters,
	unsigned short usTypeRecord)
{
	MONGO_ARCHIVE_RECORD		sArchiveRecord;
	std::string					stringCollection;
	USHORT						usError = DEVIO_OK;
	bool						bSkip = false;
	BOOL						reconnectPending;
	struct tm*					psTime;

	stringCollection = G_aucCollectionHisto;
	if (pszDescription && strcmp(pszDescription, "REAL_TIME") == 0)
	{
		stringCollection = G_aucCollectionRealTime;
	}
	else
	{
		if (G_aucCollectionHisto == "")
			bSkip = true;
	}
	if (!bSkip)
	{
		usError = DosSemRequest(hDevIOAccesMultiWriteMongo, SEM_INDEFINITE_WAIT);
		if (!usError)
		{

			usError = DosSemRequest(hDevIOAccesMongo, SEM_IMMEDIATE_RETURN);
			reconnectPending = (usError != DEVIO_OK);

			// preparation de la structure
			memset(&sArchiveRecord, 0, sizeof sArchiveRecord);

			// formatage de l'heure
			psTime = localtime((const time_t*)&sDevioTime.ulTimeT);
			if (!psTime)
			{
				time_t now;
				time(&now);
				psTime = localtime(&now);
			}

			if (psTime)
			{
				sprintf(sArchiveRecord.r.achMinutes, "%02u", psTime->tm_min);
				sprintf(sArchiveRecord.r.achSeconds, "%02u", psTime->tm_sec);
				sprintf(sArchiveRecord.r.achMilliSeconds, "%03u", sDevioTime.usMs);
			}

			sprintf(sArchiveRecord.r.achHandle, "%lu", ulHandle);

			strcpy(sArchiveRecord.r.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
			strcpy(sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
			strcpy(sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
			strcpy(sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(usTypeRecord));
			strcpy(sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(usTypeRecord));
			strcpy(sArchiveRecord.r.aucName, pszName);
			strcpy(sArchiveRecord.r.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));

			sprintf(sArchiveRecord.r.achState, "%u", usState);
			sprintf(sArchiveRecord.r.achTypeRecord, "%u", usTypeRecord);
			sprintf(sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
			sprintf(sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

			DevIOValue2TextMongo(sArchiveRecord.r.achValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII + 1, usType, sPhysicalValue);

			stringCollection = G_aucCollectionHisto;
			if (pszDescription)
			{
				if (strcmp(pszDescription, "REAL_TIME") == 0)
					stringCollection = G_aucCollectionRealTime;
			}
			usError = DevioBaseMongoWrite(&sArchiveRecord, psTime, stringCollection, reconnectPending);

			//JR il faut peu etre réinitialisé la connection Mongo 
			if (usError)
			{
				G_usNbErrorWrite++;
				if (G_usNbErrorWrite == 1 && !reconnectPending)
				{
					hFILEDevIoMongoAnalyseur << "FirstError Retry connect";
					DevIOBaseMongoDBClose();
					usError = DevioBaseMongoreOpen();
					if (!usError)
						G_usNbErrorWrite = 0;
				}
			}
			else
			{
				G_usNbErrorWrite = 0;
			}

			if (!reconnectPending)
			{
				DosSemClear(hDevIOAccesMongo);
			}
			else
			{
				usError = DEVIO_DISCONNECTION;
			}

			DosSemClear(hDevIOAccesMultiWriteMongo);
		}
	}
	return (usError);
}

extern "C" DEVIO_ARCHIVES_DB unsigned short DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
	unsigned long ulHandle,
	char* pszName,
	char* pszDescription,
	_DEVIO_VALUE sValue,
	unsigned short usState,
	unsigned short usType,
	char* pszOthersParameter)
{
	USHORT					usError = DEVIO_OK;
	MONGO_ARCHIVE_RECORD	sArchiveRecord;
	struct tm*				psTime;
	BOOL					reconnectPending;

	usError = DosSemRequest(hDevIOAccesMultiWriteMongo, SEM_INDEFINITE_WAIT);
	if (!usError)
	{
		usError = DosSemRequest(hDevIOAccesMongo, SEM_IMMEDIATE_RETURN);
		reconnectPending = (usError != DEVIO_OK);

		// preparation de la structure
		memset(&sArchiveRecord, 0, sizeof sArchiveRecord);

		// formatage de l'heure
		psTime = localtime((const time_t*)&sDevioTime.ulTimeT);
		if (!psTime)
		{
			time_t now;
			time(&now);
			psTime = localtime(&now);
		}

		if (psTime)
		{
			sprintf(sArchiveRecord.r.achMinutes, "%02u", psTime->tm_min);
			sprintf(sArchiveRecord.r.achSeconds, "%02u", psTime->tm_sec);
			sprintf(sArchiveRecord.r.achMilliSeconds, "%03u", sDevioTime.usMs);
		}

		sprintf(sArchiveRecord.r.achHandle, "%lu", ulHandle);

		strcpy(sArchiveRecord.r.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
		strcpy(sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
		strcpy(sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
		strcpy(sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM));
		strcpy(sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM));
		strcpy(sArchiveRecord.r.aucName, pszName);
		strcpy(sArchiveRecord.r.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));

		sprintf(sArchiveRecord.r.achState, "%u", usState);
		sprintf(sArchiveRecord.r.achTypeRecord, "%u", HISTO_RECORD_TYPE_MEASURE_STATE_ALARM);
		sprintf(sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
		sprintf(sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

		//JR modif
		DevIOValue2TextMongo(sArchiveRecord.r.achValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII + 1, usType, sValue);

		// envoie a la base
		usError = DevioBaseMongoUpdate(&sArchiveRecord, psTime, G_aucCollectionRTLive, reconnectPending);

		if (!reconnectPending)
		{
			DosSemClear(hDevIOAccesMongo);
		}
		else
		{
			usError = DEVIO_DISCONNECTION;
		}

		DosSemClear(hDevIOAccesMultiWriteMongo);
	}

	return (usError);
}

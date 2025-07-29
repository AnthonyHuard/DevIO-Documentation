#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4091)
#endif

#include <windows.h>	       

#include <direct.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>
 
#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "DevIOIdParameters.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

#include <map>
#include <list>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

extern  USHORT DevIODiscoveryObject(HANDLE psHandle, // Handle du contexte de découverte
				   PSZ    pszEquipmentInterface,
				   USHORT usStartStop, // début ou fin de découverte de l'objet (ex un bloc)
				   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   USHORT usNumberOfOthersParameters,
				   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
				   USHORT usStatus,ULONG  ulInfoFlag); // status OK ou non de la découverte..
extern USHORT  DevIODiscoveryStop(HANDLE psHandle, _DEVIO_EQUIPMENT sDevioEquipment,
								USHORT usStatus);

extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;

#ifdef __cplusplus
}
#endif


struct s_LERNE_INFO{
	std::string nom;
	bool bBool;
};
#define MAX_SIZE_LINE_FILE_IMPORT 2048
typedef std::pair <std::string,s_LERNE_INFO> nameInfo_Pair;
typedef std::pair <std::string,int> refIndex_Pair;
typedef std::pair <int,std::string> otherline_Pair;
std::list <s_LERNE_INFO>    lerneInfo;
std::map <std::string,int> refIndex;
std::map <int,std::string> otherline;
typedef std::map< std::string,int>::iterator irefIndex;
typedef std::map< int,std::string>::iterator iotherline;











USHORT GetIOLerne(CHAR achImportPathFile[])
{
	USHORT usErreur = DEVIO_OK;
	FILE *hFileImport;
	PSZ  pszLine;
	CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];

	// on ouvre le fichier à importer
	hFileImport = fopen(achImportPathFile,"rt");
	if(!hFileImport)
		return DEVIO_ERROR_OPEN;

	// on lit la ligne des références
	pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);
	if(!pszLine)
		return  DEVIO_NO_DATA;
	refIndex.clear();
	otherline.clear();
	std::string line = std::string(pszLine);
	int index = 0;
	do
	{
		size_t pos = line.find(";");
		std::string param = line.substr(0,pos);
		if(!param.empty() )
			refIndex.insert( refIndex_Pair( param, index ) );

		if(pos != std::string::npos)
			line.erase(0,pos+1);
		else
			line.erase(0,pos);
		index++;
	}while(!line.empty());

	int iName=-1;
	int iCodeFct=-1;

	irefIndex ii = refIndex.find(std::string("nom"));
	if(ii != refIndex.end())
		iName = ii->second;
	ii = refIndex.find(std::string("codeFct"));
	if(ii != refIndex.end())
		iCodeFct = ii->second;

	if(iName<0 || iCodeFct<0)
		return DEVIO_BAD_PARAMETERS;

	//on lit les autres lignes
	do{
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

		if(pszLine)
		{
			std::string line = std::string(pszLine);
			otherline.clear();
			int index = 0;
			do
			{
				size_t pos = line.find(";");
				std::string param = line.substr(0,pos);
				if(!param.empty() )
					otherline.insert( otherline_Pair( index, param ) );

				if(pos != std::string::npos)
					line.erase(0,pos+1);
				else
					line.erase(0,pos);
				index++;
			}while(!line.empty());
			
			s_LERNE_INFO lerneData;

			iotherline io = otherline.find(iName);
			if(io != otherline.end())
			{
				lerneData.nom = io->second;			
			}
			else
				usErreur = DEVIO_NOT_FOUND;
			io = otherline.find(iCodeFct) ;
			if(io != otherline.end())
			{
				std::string codeFct = io->second;
				if((codeFct == std::string("01"))||
				   (codeFct == std::string("0J"))||
				   (codeFct == std::string("AL")))
				   lerneData.bBool = true;
				else
				   lerneData.bBool = false;
			}
			else
				usErreur = DEVIO_NOT_FOUND;
			if(!usErreur)
				lerneInfo.push_back(lerneData);
		}
						
	}while(pszLine && !usErreur );


	if(hFileImport)
		fclose(hFileImport);
	return(usErreur);
}

VOID FlushIOLerne(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	USHORT	usErreur;
	s_LERNE_INFO lerneData;
	
	_DEVIO_BLOC sBloc;
	_DEVIO_DATA sData;
	_DEVIO_HISTORICAL_LINK	sHistoLink;
	std::list <_DEVIO_HISTORICAL_LINK>    HistoLinks;

	if(lerneInfo.size())
	{
		//on commence par le temps réel
		//on crée le bloc
		memset(&sBloc, 0, sizeof(sBloc));
		strcpy((PSZ) sBloc.sHeaderIO.aucAddress,"BlocAlarms");
		sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
		sBloc.sHeaderIO.ulPeriodicity = 0; //non sollicité

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   0, // pas de paramètres
										   NULL, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		if(!usErreur)
		{
			HistoLinks.clear();
			while(lerneInfo.size())
			{
				USHORT usObjectType;
				lerneData = lerneInfo.front();
				lerneInfo.pop_front();
				memset(&sData,0,sizeof(sData));
				memcpy(sData.sHeaderIO.aucAddress,(char*) lerneData.nom.c_str(),min(DEVIO_LEN_ADDRESS,lerneData.nom.length()));
				sData.sHeaderIO.usIOType = DEVIO_INPUT;
				if(lerneData.bBool)
					usObjectType = DEVIO_DATA_BOOL;
				else
					usObjectType = DEVIO_DATA_DOUBLE;
				memset(&sHistoLink,0,sizeof(sHistoLink));
				sHistoLink.bLongName = FALSE;
				sHistoLink.hData = NULL;
				strcpy((PSZ) sHistoLink.aucBlocAddress,"BlocAlarms");
				strcpy((PSZ) sHistoLink.aucDataAddress,(PSZ) sData.sHeaderIO.aucAddress);
				strcpy((PSZ) sHistoLink.aucLinkAddress,(PSZ) sData.sHeaderIO.aucAddress);
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK, DEVIO_NO_FLAG ); // status OK ou non de la découverte..
				if(!usErreur)
				{
					HistoLinks.push_back(sHistoLink);
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													0, // pas de paramètres
													NULL, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK, DEVIO_NO_FLAG ); // status OK ou non de la découverte..
				}

			}
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}
		_DEVIO_HISTORICAL_DATA	sHisto;
		memset(&sHisto,0,sizeof(sHisto));
		strcpy((PSZ)sHisto.sHeader.aucName,"HistoAlarms");
		strcpy((PSZ)sHisto.sHeaderIO.aucAddress,"HistoAlarms");
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		if(!usErreur)
		{
			while(HistoLinks.size())
			{
				sHistoLink = HistoLinks.front();
				HistoLinks.pop_front();
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

			if(!usErreur)
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   0, // pas de paramètres
												   NULL, // paramètres suplémentaire associé à l'objet.
												   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

			}
			DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		
		}
		

	}	

}


USHORT StartLerneEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
USHORT usErreur = DEVIO_OK;


	usErreur = GetIOLerne(achImportPathFile);

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   0, // pas de paramètres
							   NULL, // paramètres suplémentaire associé à l'objet.
							   usErreur,DEVIO_NO_FLAG);

	if(!usErreur)
	{
		FlushIOLerne(psDevice);
	}
	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   DEVIO_OK,
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	// fermeture final du résultat de l'import..
 	DevIODiscoveryStop(psDevice,sDevioEquipment,usErreur);




return(usErreur);
}

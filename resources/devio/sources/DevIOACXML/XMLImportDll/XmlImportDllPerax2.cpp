#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4091)
#endif


#define INCL_BASE
#include <windows.h>	       

#include <direct.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys/types.h>
#include <sys/stat.h>

#include <map>
#include <boost/shared_ptr.hpp>
 
#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "DevIOIdParameters.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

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

#include <string>



#include "TelyoXmlDiscoveryImportSetupDll.h"

static bool bNewHistoLink; //Nouvelle variable pour le lien de l'historique
static bool bUseDesc; // utilisé la description de la donnée
static bool bP16XT;

#define MAX_SIZE_NAME_REFERENCE		13		//len de "Valeur si = 0" 
#define MAX_SIZE_PARAMETERS_VALUE	256

#define MAX_SIZE_LINE_FILE_IMPORT	1024
#define PERAX_TYPE				"Type"			//1
#define PERAX_MNEMONIQUE		"Mnémonique"	//2
#define PERAX_LIBELLE			"Libellé"		//3
#define PERAX_ADRESSE			"Adresse"		//4
#define PERAX_JOURNAL			"Journal"		//5	
#define PERAX_MEMORISATION		"Mémo"			//6
#define PERAX_NO_NF				"No/Nf"			//7
#define PERAX_STATE_0			"Valeur si = 0"	//8
#define PERAX_STATE_1			"Valeur si = 1"	//9
#define PERAX_ECRITURE			"Ecriture"		//10	
#define PERAX_UNITE				"Unité"			//11
#define PERAX_MIN				"Min"			//12
#define PERAX_MAX				"Max"			//13
#define PERAX_MIN_LSB			"Min LSB"		//14
#define PERAX_MAX_LSB			"Max LSB"		//15
#define PERAX_COEFFICIENT		"Coefficient"	//16	
#define PERAX_APPEL				"Appel"			//17

#define MAX_PERAX_REFERENCES	17		// 17 paramètres gérés et extraits du fichier


struct PERAX_IO_DISCOVERY {
	CHAR			acName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR			acBlocAddress[DEVIO_LEN_ADDRESS+1];
	USHORT			usObjectType;
	_DEVIO_DATA		sData;
	ULONG ulInfoFlag;
	USHORT usNumberOfParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_PERAX_REFERENCES];
	CHAR achParametersValue[MAX_PERAX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
};
typedef boost::shared_ptr<PERAX_IO_DISCOVERY> PERAX_IO_DISCOVERY_Ptr;

typedef std::map<int, PERAX_IO_DISCOVERY_Ptr> DataMap;
DataMap TORmap, ANAmap, CPTmap, LOGmap, MEMOmap;

typedef struct _PeraxReference{
	CHAR	achReference[MAX_SIZE_NAME_REFERENCE+1];
	USHORT	usRangeNumber;
}PERAX_REFERENCE;

PERAX_REFERENCE sPeraxReferences[MAX_PERAX_REFERENCES] = {
	{PERAX_TYPE,0},		
	{PERAX_MNEMONIQUE,1},			
	{PERAX_LIBELLE,2},		
	{PERAX_ADRESSE,3},		
	{PERAX_JOURNAL,4},		
	{PERAX_MEMORISATION,5},			
	{PERAX_NO_NF,6},	
	{PERAX_STATE_0,7},	
	{PERAX_STATE_1,8}	,
	{PERAX_ECRITURE,9},	
	{PERAX_UNITE,10},		
	{PERAX_MIN,11},		
	{PERAX_MAX,12},		
	{PERAX_MIN_LSB,13},			
	{PERAX_MAX_LSB,14},
	{PERAX_COEFFICIENT,15},
	{PERAX_APPEL,16}
	};


VOID TelyoImportSetOneReferenceIndexPerax(PSZ pszReference,USHORT usIndex)
{
USHORT usCmp;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_PERAX_REFERENCES ; usCmp++)
	{
		if(_stricmp(sPeraxReferences[usCmp].achReference,pszReference) == 0 )
		{
			sPeraxReferences[usCmp].usRangeNumber = usIndex;
			break;
		}
	}
}

VOID TelyoImportSetAllReferencesIndexPerax(PSZ pszLineReferences)
{
USHORT	usIndex = 0;
PCHAR	pchTab;
PSZ		pszReference;
	
	pszReference = pszLineReferences;
	// on s'adapte à l'ordre des colonnes / références
	do{
		pchTab = strchr(pszLineReferences,'\t');

		if(pchTab)
		{
			// fin de chaine pour isoler la référence
			*pchTab = 0 ;
			TelyoImportSetOneReferenceIndexPerax(pszReference,usIndex++);

			pszReference = pszLineReferences = pchTab + 1;
		}

	}while(pchTab);
}

USHORT TelyoImportGetValuePerax(CHAR achBuffer[],PSZ pszLookFor, CHAR achValue[])
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
USHORT usIndex = DEVIO_UNSIGNIFIANT_S ;
PCHAR	pchTab;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_PERAX_REFERENCES ; usCmp++)
	{
		if(_stricmp(sPeraxReferences[usCmp].achReference,pszLookFor) == 0 )
		{
			// on trouve le numéro de colonne
			usIndex = sPeraxReferences[usCmp].usRangeNumber;
	
			while(usIndex)
			{
				pchTab = strchr(achBuffer,'\t');

				if(pchTab)
				{
					achBuffer = pchTab + 1;
				}
				
				usIndex -= 1 ;
			}

			pchTab = strchr(achBuffer,'\t');

			if(pchTab)
			{
				// fin de chaine pour isoler la valeur
				*pchTab = 0 ;
				strcpy(achValue,achBuffer);
				*pchTab = '\t';//!!! ATTENTION : caractère TAB entre les ' '
			}
			else
			{
				pchTab = strchr(achBuffer,0x0A); // retour de in de ligne EXCEL TABULE

				if(pchTab)
				{
					// fin de chaine pour isoler la valeur
					*pchTab = 0 ;
				}
				strcpy(achValue,achBuffer);
			}

			usErreur = DEVIO_OK ;
			break;
		}
	}

return(usErreur);
}
USHORT TelyoImportGetValuePeraxParameter(PSZ pszLineImport,
									PSZ pszIdSofTools,
									DEVIO_ID_DISCOVERY_PARAMETER usId,
									PUSHORT pusNumberOfParameters,
									DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[],
									CHAR achParametersValue[MAX_PERAX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur;

	// on extrait de la ligne importée
	usErreur = TelyoImportGetValuePerax(pszLineImport, pszIdSofTools,
						achParametersValue[*pusNumberOfParameters]);

	if(!usErreur)
	{
		// on crée un paramètre pour l'autodécouverte, au sens DEVIO
		asParameters[*pusNumberOfParameters].usID = usId;
		asParameters[*pusNumberOfParameters].pszValue = achParametersValue[*pusNumberOfParameters];
		*pusNumberOfParameters += 1 ;
	}
	
return(usErreur);
}

USHORT TelyoImportIOPerax(PSZ pszLineImport)
{
USHORT usErreur = DEVIO_OK;
CHAR achIOMnemo[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOType[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOEcriture[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achMinLsb[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achJournal[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achMemorisation[MAX_SIZE_PARAMETERS_VALUE+1];
PERAX_IO_DISCOVERY_Ptr pioData;
bool bVoieSupportee=false;

	pioData.reset(new PERAX_IO_DISCOVERY);
	memset(pioData.get(),0,sizeof(PERAX_IO_DISCOVERY));

	//type de l'info
	usErreur = TelyoImportGetValuePerax(pszLineImport, PERAX_TYPE,achIOType);
	if(usErreur)
		return(usErreur);
	std::string aType = std::string(achIOType);

	//numero de voie dans le Mnemo
	usErreur = TelyoImportGetValuePerax(pszLineImport, PERAX_MNEMONIQUE,achIOMnemo);
	if(usErreur)
		return(usErreur);
	std::string aMnemo = std::string(achIOMnemo);

	size_t pos;
	int iVoie = -1;
	if ((pos = aMnemo.find("_V")) != std::string::npos ||
		(pos = aMnemo.find("_T")) != std::string::npos ||
		(pos = aMnemo.find("_A")) != std::string::npos ||
		(pos = aMnemo.find("_C")) != std::string::npos)
	{
		iVoie = strtoul(aMnemo.c_str() + pos + 2, 0, 10);
	}
	else
		return(DEVIO_BAD_PARAMETERS);
	
	if(bUseDesc)
		usErreur = TelyoImportGetValuePerax(pszLineImport, PERAX_LIBELLE, pioData->acName);
	else
		usErreur = TelyoImportGetValuePerax(pszLineImport, PERAX_MNEMONIQUE, pioData->acName);

	if (!usErreur)
	{
		strcpy(pioData->achParametersValue[pioData->usNumberOfParameters], pioData->acName);
		pioData->asParameters[pioData->usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
		pioData->asParameters[pioData->usNumberOfParameters].pszValue = pioData->achParametersValue[pioData->usNumberOfParameters];
		pioData->usNumberOfParameters += 1;
	}

		
	TelyoImportGetValuePerax(pszLineImport, PERAX_ECRITURE,achIOEcriture);
	std::string aEcriture = std::string(achIOEcriture); 

	if(aType.find("TOR") != std::string::npos )
	{
		pioData->usObjectType = DEVIO_DATA_BOOL;

		if(!bP16XT && aEcriture == "Oui")
			pioData->sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		else
			pioData->sData.sHeaderIO.usIOType = DEVIO_INPUT ;

		/*B<num voie>*/
		sprintf((PSZ) pioData->sData.sHeaderIO.aucAddress,"B%d",iVoie);
		// paramètres propres à ce type
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_STATE_0, DEVIO_ID_PARAMETER_LOW_STATE,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_STATE_1, DEVIO_ID_PARAMETER_HIGHT_STATE,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		//add to map_TOR<voie,data>
		TORmap.insert(std::make_pair(iVoie, pioData));
		bVoieSupportee = true;		
	}
	else if(aType.find("ANA") != std::string::npos )
	{
		TelyoImportGetValuePerax(pszLineImport, PERAX_MIN_LSB,achMinLsb);
		if(achMinLsb[0] == '-')
			pioData->usObjectType = DEVIO_DATA_SHORT;
		else
			pioData->usObjectType = DEVIO_DATA_USHORT;

		if(!bP16XT && aEcriture == "Oui")
			pioData->sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		else
			pioData->sData.sHeaderIO.usIOType = DEVIO_INPUT ;

		/*W<num voie>*/
		sprintf((PSZ) pioData->sData.sHeaderIO.aucAddress,"W%d",iVoie);
		// paramètres propres à ce type
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_UNITE, DEVIO_ID_PARAMETER_UNIT,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);
	
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MIN_LSB, DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MAX_LSB, DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MIN, DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MAX, DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		if (bP16XT)
			iVoie += 1000;
		ANAmap.insert(std::make_pair(iVoie, pioData));
		bVoieSupportee = true;
	}
	else if((aType.find("CPT") != std::string::npos )||
			(aType.find("CHR") != std::string::npos )	)
	{
		TelyoImportGetValuePerax(pszLineImport, PERAX_MIN_LSB,achMinLsb);
		if(achMinLsb[0] == '-')
			pioData->usObjectType = DEVIO_DATA_LONG;
		else
			pioData->usObjectType = DEVIO_DATA_ULONG;

		pioData->sData.sHeaderIO.usIOType = bP16XT ? DEVIO_INPUT : DEVIO_INPUT_OUTPUT ;
	
		/*D<num voie>*/
		sprintf((PSZ) pioData->sData.sHeaderIO.aucAddress,"D%d",iVoie);
		// paramètres propres à ce type
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_UNITE, DEVIO_ID_PARAMETER_UNIT,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);
	
		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MIN_LSB, DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MAX_LSB, DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MIN, DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		TelyoImportGetValuePeraxParameter(pszLineImport, PERAX_MAX, DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&pioData->usNumberOfParameters, pioData->asParameters, pioData->achParametersValue);

		if (bP16XT)
			iVoie += 2000;
		CPTmap.insert(std::make_pair(iVoie, pioData));
		bVoieSupportee = true;
	}

	if(bVoieSupportee)
	{
		TelyoImportGetValuePerax(pszLineImport, PERAX_JOURNAL, achJournal);
		std::string aJournal = std::string(achJournal); 
		TelyoImportGetValuePerax(pszLineImport, PERAX_MEMORISATION, achMemorisation);
		std::string aMemorisation = std::string(achMemorisation);
		
		if(!aJournal.empty() && aJournal != "Non")
		{
			//add to map_LB<voie,data>	
			LOGmap.insert(std::make_pair(iVoie, pioData));
		}
		if(!aMemorisation.empty() && aMemorisation != "Non")
		{
			//add to map_MEMO<voie,data>	
			MEMOmap.insert(std::make_pair(iVoie, pioData));
		}
	}

return(usErreur);
}

VOID TelyoFlushBlocPeraxItem(PTELYO_XML_DEVICE_REQUEST psDevice, PERAX_IO_DISCOVERY* psIO, BOOL bHisto, BOOL bAlarm)
{
USHORT usErreur;
ULONG ulInfoFlag = DEVIO_NO_FLAG;

	if(bHisto)
		ulInfoFlag += DEVIO_FLAG_HISTORICAL;
	if(bAlarm)
		ulInfoFlag += DEVIO_FLAG_ALARM;

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
			   psIO->usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &psIO->sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   psIO->usNumberOfParameters, // pas de paramètres
			   psIO->asParameters, // paramètres suplémentaire associé à l'objet.
			   psIO->sData.sHeader.usStatus ,ulInfoFlag); // status OK ou non de la découverte..

	if(!usErreur)
	{
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
			   psIO->usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &psIO->sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   psIO->usNumberOfParameters, // pas de paramètres
			   psIO->asParameters, // paramètres suplémentaire associé à l'objet.
			   psIO->sData.sHeader.usStatus ,ulInfoFlag); // status OK ou non de la découverte..
	}
}

VOID TelyoFlush1BlocPerax(PTELYO_XML_DEVICE_REQUEST psDevice, DataMap& datamap, CHAR* type, int start, USHORT qty, BOOL bHisto, BOOL bAlarm)
{
USHORT	usErreur;
_DEVIO_BLOC sBloc;

	memset( &sBloc, 0, sizeof sBloc );
	if (bHisto)
	{
		sprintf((char*)sBloc.sHeader.aucName, "%s", type);
		sprintf((char*)sBloc.sHeaderIO.aucAddress, "%s", type);
		sBloc.sHeaderIO.ulPeriodicity = 0;
		sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
	}
	else
	{
		sprintf((char*)sBloc.sHeader.aucName, "%s%d", type, 
						bP16XT && start >= 2000 ? start - 2000 :
							bP16XT && start >= 1000 ? start - 1000 :
							start
			);
		sprintf((char*)sBloc.sHeaderIO.aucAddress, "%s%d/%u", type,
						bP16XT && start >= 2000 ? start - 2000 :
							bP16XT && start >= 1000 ? start - 1000 :
							start
			, qty);
		if (!bP16XT)
			strcpy((char*)sBloc.sHeaderIO.aucParameters, "-SINGLEWRITE");
		sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
		sBloc.sHeaderIO.usIOType = bP16XT ? DEVIO_INPUT : DEVIO_INPUT_OUTPUT;
	}

	// il y a des IO pour cette UI
	// on débute le bloc dans le fichier XML résultat d'import 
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
		for (DataMap::iterator ii = datamap.begin(); ii != datamap.end(); ++ii)
		{
			if (ii->first < start)
				continue;
			if (ii->first >= start + qty)
				break;

			TelyoFlushBlocPeraxItem(psDevice, ii->second.get(), bHisto, bAlarm);

			if (!bHisto)
			{
				strcpy( ii->second->acBlocAddress, (char*)sBloc.sHeaderIO.aucAddress );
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
}

VOID TelyoFlushBlocPerax(PTELYO_XML_DEVICE_REQUEST psDevice, DataMap& datamap, CHAR* type, int maxelem, BOOL bHisto, BOOL bAlarm)
{
	int start = -1;
	USHORT qty = 0;
	for (DataMap::iterator ii = datamap.begin(); ii != datamap.end(); ++ii)
	{
		int idx = ii->first;
		if (start == -1)
		{
			start = idx;
			qty = 1;
		}

		if ((idx - start) < maxelem)
			qty = idx - start + 1;
		else
		{
			TelyoFlush1BlocPerax(psDevice, datamap, type, start, qty, bHisto, bAlarm);
			start = idx;
			qty = 0;
		}
	}
	if (qty != 0)
	{
		TelyoFlush1BlocPerax(psDevice, datamap, type, start, qty, bHisto, bAlarm);
	}
}

VOID TelyoFlushHistoLinkPerax(PTELYO_XML_DEVICE_REQUEST psDevice, DataMap::iterator ii, char* address, BOOL bAlarm)
{
	_DEVIO_HISTORICAL_LINK	sHistoLink;
	memset(&sHistoLink, 0, sizeof sHistoLink);

	CHAR name[DEVIO_LEN_OBJECT_LONG_NAME+1];

	// les historiques sont associés aux données temps réels
	sHistoLink.bLongName = FALSE ; // Les noms courts ne sont pas implémentés en import 
	sHistoLink.hData = NULL;
	strcpy( name, (char*)ii->second->sData.sHeader.aucName );

	if (bNewHistoLink)
		strcpy((char*)sHistoLink.aucBlocAddress, address);
	else
		strcpy((char*)sHistoLink.aucBlocAddress, ii->second->acBlocAddress);
	strcpy((char*)sHistoLink.aucDataAddress,(char*)ii->second->sData.sHeaderIO.aucAddress);
	strcpy((char*)sHistoLink.aucLinkAddress,(char*)ii->second->sData.sHeaderIO.aucAddress);
	ULONG ulInfoFlag = DEVIO_NO_FLAG;
	if(bNewHistoLink)
		ulInfoFlag += DEVIO_FLAG_HISTORICAL;
	if(bNewHistoLink && bAlarm)
		ulInfoFlag += DEVIO_FLAG_ALARM;


	USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   ii->second->usNumberOfParameters, // pas de paramètres
			   ii->second->asParameters, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

	if(!usErreur)
	{
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   ii->second->usNumberOfParameters, // pas de paramètres
			   ii->second->asParameters, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

		strcpy( name, (char*)ii->second->sData.sHeader.aucName );
	}
}

VOID TelyoFlushLogPerax(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	if (LOGmap.empty())
		return;

	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto, 0, sizeof sHisto);

	// on crée l'historique 
	strcpy((char*)sHisto.sHeader.aucName, "Journal");
	strcpy((char*)sHisto.sHeaderIO.aucAddress, "LB");

	// ED le 13/5/2008: gestion de la lecture des historiques d'alarmes par IOCTRL
	strcpy((char*)sHisto.sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS);

	USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   0, // pas de paramètres
			   NULL, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK, DEVIO_NO_FLAG); // status OK ou non de la découverte..

	if(!usErreur)
	{
		// par défaut, on met toutes les infos dans l'histo...
		for (DataMap::iterator ii = LOGmap.begin(); ii != LOGmap.end(); ++ii)
		{
			TelyoFlushHistoLinkPerax(psDevice, ii, "LB", true);
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   0, // pas de paramètres
			   NULL, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
}

VOID TelyoFlushMemoPerax(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto, 0, sizeof sHisto);

	for (DataMap::iterator ii = MEMOmap.begin(); ii != MEMOmap.end(); ++ii)
	{
		// on crée l'historique 
		_snprintf((char*)sHisto.sHeader.aucName, DEVIO_LEN_OBJECT_NAME, "Memo_%s", ii->second->acName);
		_snprintf((char*)sHisto.sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS, "%s%d",
						ii->second->usObjectType == DEVIO_DATA_BOOL ? "B" :
							ii->second->usObjectType == DEVIO_DATA_SHORT || ii->second->usObjectType == DEVIO_DATA_USHORT ? "W" :
							"D",
						bP16XT && ii->first >= 2000 ? ii->first - 2000 :
							bP16XT && ii->first >= 1000 ? ii->first - 1000 :
							ii->first
		);

		USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
				   psDevice->achInterfaceEquipment,
				   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
				   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   0, // pas de paramètres
				   NULL, // paramètres suplémentaire associé à l'objet.
				   DEVIO_OK, DEVIO_NO_FLAG); // status OK ou non de la découverte..

		if(!usErreur)
		{
			TelyoFlushHistoLinkPerax(psDevice, ii, "MEMO", false);

			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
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



VOID TelyoFlushIOPerax(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	TelyoFlushBlocPerax(psDevice, TORmap, "B", 2000, false, false);
	TelyoFlushBlocPerax(psDevice, ANAmap, "W", 125, false, false);
	TelyoFlushBlocPerax(psDevice, CPTmap, "D", 62, false, false);
	if (bNewHistoLink)
	{
		TelyoFlushBlocPerax(psDevice, LOGmap, "LB", 1000000, true, true);
		TelyoFlushBlocPerax(psDevice, MEMOmap, "MEMO", 1000000, true, false);
	}

	TelyoFlushLogPerax(psDevice);
	TelyoFlushMemoPerax(psDevice);

	if (!bP16XT)
	{
		_DEVIO_FILE_DATA		sFile;
		memset(&sFile, 0, sizeof sFile);
		// on crée le fichier associé aux programmes horaires
		strcpy((char*)sFile.sHeader.aucName,"Planning");
		strcpy((char*)sFile.sHeaderIO.aucAddress,"PLANNING");
		sFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
				   psDevice->achInterfaceEquipment,
				   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
				   DEVIO_DATA_FILE, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   &sFile, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   0, // pas de paramètres
				   NULL, // paramètres suplémentaire associé à l'objet.
				   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

		if(!usErreur)
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
				   psDevice->achInterfaceEquipment,
				   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
				   DEVIO_DATA_FILE, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   &sFile, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   0, // pas de paramètres
				   NULL, // paramètres suplémentaire associé à l'objet.
				   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}

	TORmap.clear();
	ANAmap.clear();
	CPTmap.clear();
	LOGmap.clear();
	MEMOmap.clear();
}



extern "C" USHORT TelyoStartPeraxCSVEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
USHORT usErreur = DEVIO_OK;
FILE *hFileImport;
PSZ  pszLine;
CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
BOOL bStartEquipment = FALSE;
_DEVIO_PASSPORT sEquipmentPassport;

	// on ouvre le fichier à importer
	hFileImport = fopen(achImportPathFile,"rt");

	if(hFileImport)
	{
		// on lit la ligne des références
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

		if(pszLine)
		{
			// on vérifie que la ligne est une ligne attendue
			if(strstr(pszLine,PERAX_TYPE) && strstr(pszLine,PERAX_MNEMONIQUE) && strstr(pszLine,PERAX_LIBELLE) 
				&& strstr(pszLine,PERAX_JOURNAL) && strstr(pszLine,PERAX_MEMORISATION) && strstr(pszLine,PERAX_STATE_0)
				&& strstr(pszLine,PERAX_STATE_1) && strstr(pszLine,PERAX_ECRITURE) && strstr(pszLine,PERAX_UNITE)
				&& strstr(pszLine,PERAX_MIN) && strstr(pszLine,PERAX_MAX) && strstr(pszLine,PERAX_MIN_LSB)&& strstr(pszLine,PERAX_MAX_LSB))
			{

				// on va mémoriser les numéro des colonnes des attributs
				TelyoImportSetAllReferencesIndexPerax(pszLine);

				do{
					pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

					if(pszLine)
					{						
						if(!bStartEquipment)
						{
							// Jusque là, ça va bien.. on a trouvé un bel équipement 
							bStartEquipment = TRUE ;
							
							//Bloc histo ?
			

							// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
							usErreur = DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
																&sEquipmentPassport) ;

							if(!usErreur)
							{
								if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
									bNewHistoLink = TRUE;
								else
									bNewHistoLink = FALSE;

								if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-DESC") )
									bUseDesc = TRUE; //on utilise PERAX_LIBELLE
								else
									bUseDesc = FALSE; //on utilise PERAX_MNEMONIQUE

								if( strstr((PSZ) sDevioEquipment.aucParameters, "-TYPE") && strstr((PSZ) sDevioEquipment.aucParameters, "P16XT") )
									bP16XT = TRUE;
								else
									bP16XT = FALSE;


								// mettre à jour l'adresse qui est issue du fichier
								// strcpy(sEquipmentPassport.psEquipment->aucAddress,sDevioEquipment.aucAddress);

								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													   psDevice->achInterfaceEquipment,
													   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													   0, // pas de paramètres
													   NULL, // paramètres suplémentaire associé à l'objet.
													   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
							}
						}

						// On mémorise les E/S en les triant par blocs attendus par l'interface
						usErreur = TelyoImportIOPerax(achBuffer);
						
					}

				}while(pszLine && !usErreur );
			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS ;
			}
		}
		else
		{
			usErreur = DEVIO_NO_DATA;
		}

	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN ;
	}

	if(!bStartEquipment)
	{
		// on n'a même pas trouvé de quoi démarre.. c'est un monde !!..
		DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   0, // pas de paramètres
							   NULL, // paramètres suplémentaire associé à l'objet.
							   DEVIO_ERROR_OPEN,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
	else
	{
		TelyoFlushIOPerax(psDevice);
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

	if(hFileImport)
		fclose(hFileImport);

return(usErreur);
}
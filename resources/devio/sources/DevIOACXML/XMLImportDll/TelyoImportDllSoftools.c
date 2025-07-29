/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlImportDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'import des fichiers ASCII
//   associés à la configuration des équipements SOFTOOLS de Lacroix Sofrel,
//   pilotés par DEVIO dans le cadre du projet TELYO III 
// 	 (ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlImportDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib, XMLDiscoveryDll
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			28/09/2007

// Rq : DevIO est un produit déposé à l'Agence de Protection des Programmes.
//
/******************************************************************************/
#pragma warning(disable: 4091) 
#define INCL_BASE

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

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"

// on s'appuie sur la fonction de génération du fichier XML issu de l'autodécouvrte.
// En effet le propre de l'informaticien est d'être fainéant et donc ne pas écrire trop de code
// en demandant si possible un gros salaire..
//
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

#define MAX_SIZE_LINE_FILE_IMPORT	1024
#define MAX_SIZE_PARAMETERS_VALUE	256
#define MAX_SIZE_NAME_REFERENCE		6		// les références ont sur 4 chiffres à cette heure 

#define SOFTOOL_RTU_NAME		"1"
#define SOFTOOL_IO_NAME			"3"
#define SOFTOOL_IO_TYPE			"6"
#define SOFTOOL_IO_FORMAT		"7"
#define SOFTOOL_IO_ADDRESS		"23"
#define SOFTOOL_IO_UNIT			"26"
#define SOFTOOL_IO_MINIMUM_ELEC	"58"
#define SOFTOOL_IO_MAXIMUM_ELEC	"59"
#define SOFTOOL_IO_MINIMUM_PHYS	"60"
#define SOFTOOL_IO_MAXIMUM_PHYS	"61"
#define SOFTOOL_RTU_ADDRESS		"65"
#define SOFTOOL_IO_STATE_0		"1001"
#define SOFTOOL_IO_STATE_1		"1002"
#define SOFTOOL_RTU_ID1			"1044"
#define SOFTOOL_RTU_ID2			"1045"

#define MAX_SOFTOOL_REFERENCES	15		// 16 paramètres gérés et extraits du fichier

#define SOFTOOL_INPUT		"0" // TS, TM ou TL
#define SOFTOOL_OUTPUT		"1" // TC, TR
#define SOFTOOL_BYTE		"0" // TS, TC
#define SOFTOOL_UNSIGNED	"1" // TM, TR
#define SOFTOOL_SIGNED		"3" // TL

typedef struct _SofToolsReference{
	CHAR	achReference[MAX_SIZE_NAME_REFERENCE+1];
	USHORT	usRangeNumber;
}SOFTOOL_REFERENCE;

// cette structure mémorise le numéro des colonnes de chaque références d'attribut
// si besoin été dans le futur, les colonnes pourraient être réafectées dynamiquement suite
// à l'analyse de la première ligne du fichier.

// 65	6	7	23	1	3	26	58	59	60	61	1001	1002	1044	1045	
SOFTOOL_REFERENCE sSofToolReferences[MAX_SOFTOOL_REFERENCES] = {
	{SOFTOOL_RTU_NAME,0},		
	{SOFTOOL_IO_NAME,1},			
	{SOFTOOL_IO_TYPE,2},		
	{SOFTOOL_IO_FORMAT,3},		
	{SOFTOOL_IO_ADDRESS,4},		
	{SOFTOOL_IO_UNIT,5},			
	{SOFTOOL_IO_MINIMUM_ELEC,6},	
	{SOFTOOL_IO_MAXIMUM_ELEC,7},	
	{SOFTOOL_IO_MINIMUM_PHYS,8}	,
	{SOFTOOL_IO_MAXIMUM_PHYS,9},	
	{SOFTOOL_RTU_ADDRESS,10},		
	{SOFTOOL_IO_STATE_0,11},		
	{SOFTOOL_IO_STATE_1,12},		
	{SOFTOOL_RTU_ID1,13},			
	{SOFTOOL_RTU_ID2,14}			
	};

enum e_SOFBUSPL_BLOC_INDEX{
	SOFBUSPL_UI_TC,		// Table de contrôle
	SOFBUSPL_UI_I,		// Bloc des Instantanées (TS, TM, TL)
	SOFBUSPL_UI_C,		// Bloc des consignes    (TC)
	SOFBUSPL_UI_R,		// Bloc des reglages    (TR)
	FR1000_REALTIME,
	FR1000_HISTO,
	FR1000_DEVICE,
	//SOFBUSPL_UI_H,		// Bloc des historiques  (TC, TR), non présents car pas de 
						// d'item spéciaux pour les histo dans le cas de TELYO		
	MAX_SOFBUSPL_UI
};

#define MAX_IO_ALLOC	100 // on alloue par paquet de 100 les IO d'un bloc.

typedef struct s_IO_Discovery{
	USHORT			usObjectType;
	_DEVIO_DATA		sData;
	ULONG ulInfoFlag;
	USHORT usNumberOfParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_SOFTOOL_REFERENCES];
	CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
}IO_DISCOVERY,*PIO_DISCOVERY;

typedef struct s_UI_Discovery{
	USHORT usMaxIOAlloc;
	_DEVIO_BLOC		sBloc; 
	PIO_DISCOVERY	pIO;		
}UI_DISCOVERY,*PUI_DISCOVERY;

BOOL  bFR1000, bBlockDevicePeriodic;

UI_DISCOVERY sUI[MAX_SOFBUSPL_UI];

USHORT TelyoImportGetValueSofbusPl(CHAR achBuffer[],PSZ pszLookFor, CHAR achValue[])
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
USHORT usIndex = DEVIO_UNSIGNIFIANT_S ;
PCHAR	pchTab;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_SOFTOOL_REFERENCES ; usCmp++)
	{
		if(_stricmp(sSofToolReferences[usCmp].achReference,pszLookFor) == 0 )
		{
			// on trouve le numéro de colonne
			usIndex = sSofToolReferences[usCmp].usRangeNumber;
	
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

VOID TelyoImportSetOneReferenceIndexSofbusPl(PSZ pszReference,USHORT usIndex)
{
USHORT usCmp;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_SOFTOOL_REFERENCES ; usCmp++)
	{
		if(_stricmp(sSofToolReferences[usCmp].achReference,pszReference) == 0 )
		{
			sSofToolReferences[usCmp].usRangeNumber = usIndex;
			break;
		}
	}
}

VOID TelyoImportSetAllReferencesIndexSofbusPl(PSZ pszLineReferences)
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
			TelyoImportSetOneReferenceIndexSofbusPl(pszReference,usIndex++);

			pszReference = pszLineReferences = pchTab + 1;
		}

	}while(pchTab);
}

USHORT TelyoImportGetValueSofbusPlParameterSofbusPl(PSZ pszLineImport,
									PSZ pszIdSofTools,
									DEVIO_ID_DISCOVERY_PARAMETER usId,
									PUSHORT pusNumberOfParameters,
									DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[],
									CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur;

	// on extrait de la ligne importée
	usErreur = TelyoImportGetValueSofbusPl(pszLineImport,pszIdSofTools,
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

USHORT TelyoSetNameIOSofbusPl( PUCHAR pucName, PCHAR pchDescription )
{
	USHORT usCmp;
	size_t len1 = strlen( pucName ),
		   len2 = strlen( pchDescription );

	while ( len2 > 1 && pchDescription[ len2 - 1 ] == ' ' )
	{
		pchDescription[ len2 - 1 ] = '\0';
		len2 -= 1;
	}

	if ( len1 + len2 + 1 > DEVIO_LEN_OBJECT_NAME )
	{
		len2 = DEVIO_LEN_OBJECT_NAME - 1 - len1; // Simple truncature
	}
	memmove( pucName + len2 + 1, pucName, len1 + 1 );

	for(usCmp = 0 ; usCmp < len2; usCmp++)
	{
		CHAR c = pchDescription[usCmp];
		if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			pucName[usCmp] = 'e';
		}
		else if(c == 'à' || c == 'â' || c == 'ä')
		{
			pucName[usCmp] = 'a';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			pucName[usCmp] = 'u';
		}
		else if(c == 'ç')
		{
			pucName[usCmp] = 'c';
		}
/*		else if( c == '/' || c == '\\' )
		{
			pucName[usCmp] = '-';
		}
*/		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			pucName[usCmp] = c;
		}
		else
		{
			pucName[usCmp] = '_';
		}
	}

	pucName[ len2 ] = '_';

	return DEVIO_OK;
}

USHORT	TelyoRegisterIOSofbusPl(USHORT usUIIndex, USHORT usObjectType,	_PDEVIO_DATA psData,
						USHORT usNumberOfParameters,
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters,
						CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	if(sUI[usUIIndex].pIO == NULL)
	{
		memset(&sUI[usUIIndex].sBloc,0,sizeof(sUI[usUIIndex].sBloc));

		// première infos de cette UI, associée à un bloc de DEVIO => on enregistre le Bloc
		switch(usUIIndex)
		{
			case SOFBUSPL_UI_TC:	
				// table de contrôle du PL
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"TC");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"TC");
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
			case SOFBUSPL_UI_I:	
				// bloc des infos instantanées
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"UI_I");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"UI_I");
				sUI[usUIIndex].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
			case SOFBUSPL_UI_C:	
				// commandes en lecture/écriture UNITAIRES pour DEVIO
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"UI_C");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"UI_C");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
				sUI[usUIIndex].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				break;
			case SOFBUSPL_UI_R:	
				// reglages en lecture/écriture UNITAIRES pour DEVIO
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"UI_R");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"UI_R");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
				sUI[usUIIndex].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				break;
			case FR1000_REALTIME:
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"BLOC_REALTIME");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"BLOC_REALTIME");
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
				break;
			case FR1000_HISTO:
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"BLOC_HISTO");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"BLOC_HISTO");
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
			case FR1000_DEVICE:
				strcpy(sUI[usUIIndex].sBloc.sHeader.aucName,"BLOC_DEVICE");
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucAddress,"BLOC_DEVICE");
				sUI[usUIIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				strcpy(sUI[usUIIndex].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
				if(bBlockDevicePeriodic)
					sUI[usUIIndex].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
				break;
		}

		// on alloue  pour un ensemble d'IO
		sUI[usUIIndex].pIO = (PIO_DISCOVERY)DevIOMemAlloc(sizeof(IO_DISCOVERY) * MAX_IO_ALLOC);

		if(sUI[usUIIndex].pIO == NULL)
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
		{
			sUI[usUIIndex].usMaxIOAlloc = MAX_IO_ALLOC ;
		}
	}

	if(!usErreur)
	{
		// on associe l'IO au bloc...
		if(sUI[usUIIndex].usMaxIOAlloc <= sUI[usUIIndex].sBloc.usNumberOfObjects)
		{
			PIO_DISCOVERY pOldIO = sUI[usUIIndex].pIO;
			sUI[usUIIndex].pIO = (PIO_DISCOVERY)DevIOMemReAlloc(sUI[usUIIndex].pIO,
							sizeof(IO_DISCOVERY) * (sUI[usUIIndex].usMaxIOAlloc+MAX_IO_ALLOC));

			if(sUI[usUIIndex].pIO == NULL)
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
			else
			{
				sUI[usUIIndex].usMaxIOAlloc = sUI[usUIIndex].usMaxIOAlloc+MAX_IO_ALLOC;
				// Si le pointeur d'allocation a changé
				if ( pOldIO != sUI[usUIIndex].pIO )
				{
					INT j = 0;
					// Il faut refaire tous les liens
					for (DEVIO_OBJECT_NUMBER i = 0; i < sUI[usUIIndex].sBloc.usNumberOfObjects; ++i )
					{
						for ( j = 0; j < sUI[usUIIndex].pIO[ i ].usNumberOfParameters; ++j )
						{
							sUI[usUIIndex].pIO[ i ].asParameters[ j ].pszValue = 
									&sUI[usUIIndex].pIO[ i ].achParametersValue[ j ][0];
						}
					}
				}
			}
		}

		if(!usErreur)
		{
			// mémo de l'IO
			sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].usObjectType=  usObjectType;
			memcpy(&sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].sData,
					psData,sizeof(_DEVIO_DATA));					

			// mémo des paramètres associés
			if(usNumberOfParameters)
			{
				memcpy(&sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].asParameters,
						asParameters,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS) * usNumberOfParameters);					
				memcpy(&sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].achParametersValue,
						achParametersValue,
						usNumberOfParameters * (MAX_SIZE_PARAMETERS_VALUE+1));
				
				for(usCmp = 0 ; usCmp < usNumberOfParameters ; usCmp++)
				{
					// il faut repointer sur les valeurs
					sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].asParameters[usCmp].pszValue = 
							sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].achParametersValue[usCmp];
				}
			}
			
			sUI[usUIIndex].pIO[sUI[usUIIndex].sBloc.usNumberOfObjects].usNumberOfParameters = usNumberOfParameters;
			// un IO en plus dans ce bloc
			sUI[usUIIndex].sBloc.usNumberOfObjects += 1;
		}
	}
	
return(usErreur);
}

USHORT TelyoImportIOSofbusPl(PSZ pszLineImport)
{
USHORT usErreur = DEVIO_OK;
USHORT usUI;
CHAR achIOAddress[DEVIO_LEN_ADDRESS+1];
CHAR achIOType[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOFormat[MAX_SIZE_PARAMETERS_VALUE+1];
_DEVIO_DATA sData;
USHORT usNumberOfParameters = 0 ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_SOFTOOL_REFERENCES];
CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
USHORT usObjectType;
PCHAR pchDescription;

	memset(&sData,0,sizeof(sData));

	usUI = MAX_SOFBUSPL_UI;

	// infos communes à tous les types d'E/S
	TelyoImportGetValueSofbusPl(pszLineImport,SOFTOOL_IO_ADDRESS,achIOAddress);
	TelyoImportGetValueSofbusPl(pszLineImport,SOFTOOL_IO_TYPE,achIOType);
	TelyoImportGetValueSofbusPl(pszLineImport,SOFTOOL_IO_FORMAT,achIOFormat);
	
	// lire la description
	TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_NAME,DEVIO_ID_PARAMETER_DESCRIPTION,
			&usNumberOfParameters,asParameters,achParametersValue);
	// on crée le nom à partir du libellé lu..
	pchDescription = achParametersValue[usNumberOfParameters-1];

	// formatter l'adresse attendue par l'interface DEVIO SOFBUS PL..
	// combinatoire entre type et format
	if((_stricmp(achIOType,SOFTOOL_INPUT) == 0 ) && (_stricmp(achIOFormat,SOFTOOL_BYTE) == 0 ) )
	{
		// c'est donc une TS = télésignalisation
		usUI = SOFBUSPL_UI_I;	// bloc de Devio SOFBUS PL
		strcpy(sData.sHeaderIO.aucAddress,"TS");
		strcat(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_BOOL;
		// paramètres propres à ce type
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_STATE_0,DEVIO_ID_PARAMETER_LOW_STATE,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_STATE_1,DEVIO_ID_PARAMETER_HIGHT_STATE,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
	else if((_stricmp(achIOType,SOFTOOL_INPUT) == 0 ) && (_stricmp(achIOFormat,SOFTOOL_UNSIGNED) == 0 ) )
	{
		// c'est donc une TM = télémesure
		usUI = SOFBUSPL_UI_I;	// bloc de Devio SOFBUS PL
		strcpy(sData.sHeaderIO.aucAddress,"TM");
		strcat(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_USHORT;
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
	
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_ELEC,DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_ELEC,DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

	}
	else if((_stricmp(achIOType,SOFTOOL_INPUT) == 0 ) && (_stricmp(achIOFormat,SOFTOOL_SIGNED) == 0 ) )
	{
		// c'est donc une TL = télécomptage
		usUI = SOFBUSPL_UI_I;	// bloc de Devio SOFBUS PL
		strcpy(sData.sHeaderIO.aucAddress,"TL");
		strcat(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = (bFR1000 != FALSE) ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT;
		usObjectType = DEVIO_DATA_ULONG;
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_ELEC,DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_ELEC,DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

/* ED le  23/4/2008: en réalité, les TL peuvent être traitées commes des TM: SOFREL positionne les Min et Max de telle manière que l'on obtient un
		coefficient unique, propre au TL impulsion et TL de durée...
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_COEFFICIENT,
			&usNumberOfParameters,asParameters,achParametersValue);
*/

	}
	if((_stricmp(achIOType,SOFTOOL_OUTPUT) == 0 ) && (_stricmp(achIOFormat,SOFTOOL_BYTE) == 0 ) )
	{
		// c'est donc une TC = téléconsigne
		usUI = SOFBUSPL_UI_C;	// bloc de Devio SOFBUS PL
		strcpy(sData.sHeaderIO.aucAddress,"TC");
		strcat(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		usObjectType = DEVIO_DATA_BOOL;
	}
	else if((_stricmp(achIOType,SOFTOOL_OUTPUT) == 0 ) && (_stricmp(achIOFormat,SOFTOOL_UNSIGNED) == 0 ) )
	{
		// c'est donc une TR = télé réglage
		usUI = SOFBUSPL_UI_R;	// bloc de Devio SOFBUS PL
		strcpy(sData.sHeaderIO.aucAddress,"TR");
		strcat(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		usObjectType = DEVIO_DATA_USHORT;
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_ELEC,DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_ELEC,DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

		TelyoImportGetValueSofbusPlParameterSofbusPl(pszLineImport,SOFTOOL_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
	strcpy( sData.sHeader.aucName, sData.sHeaderIO.aucAddress );
	sData.sHeader.usStatus = TelyoSetNameIOSofbusPl(sData.sHeader.aucName,pchDescription);

	if(usUI < MAX_SOFBUSPL_UI)
	{
		if(bFR1000 != FALSE)
		{
			TelyoRegisterIOSofbusPl(FR1000_REALTIME, usObjectType, &sData, usNumberOfParameters, asParameters, achParametersValue);
			if (usUI == SOFBUSPL_UI_I)
				TelyoRegisterIOSofbusPl(FR1000_HISTO, usObjectType, &sData, usNumberOfParameters, asParameters, achParametersValue);
		}
		else
		{
			// on mémorise la données et ses paramètres en créant le bloc associé si pas déjà fait..
			TelyoRegisterIOSofbusPl(usUI,usObjectType,&sData,usNumberOfParameters,asParameters,achParametersValue);
		}

		// retourne l'erreur eventuelle sur le nom (taille)
		usErreur = sData.sHeader.usStatus;
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
	}

return(usErreur);
}

VOID TelyoImportOneDefaultIOSofbusPL(USHORT usUI,PCHAR aucName,USHORT usObjectType,USHORT usIOType,
							 PSZ pszAddress)
{
_DEVIO_DATA sData;
USHORT usNumberOfParameters = 0 ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_SOFTOOL_REFERENCES];
CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];

	memset(&sData,0,sizeof(sData));
	strcpy(sData.sHeader.aucName,aucName);
	strcpy(sData.sHeaderIO.aucAddress,pszAddress);
	sData.sHeaderIO.usIOType = usIOType;
	strcpy(achParametersValue[usNumberOfParameters],aucName);
	asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
	usNumberOfParameters += 1 ;

	TelyoRegisterIOSofbusPl(usUI,usObjectType,&sData,usNumberOfParameters,asParameters,achParametersValue);
}
VOID TelyoImportAllDefaultFR1000Device(VOID)
{
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_CNX_CMD1",DEVIO_DATA_BOOL,DEVIO_INPUT_OUTPUT,"_CNX_CMD1");	
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_CNX_CMD2",DEVIO_DATA_BOOL,DEVIO_INPUT_OUTPUT,"_CNX_CMD2");
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_CNX_TIME",DEVIO_DATA_USHORT,DEVIO_INPUT_OUTPUT,"_CNX_TIME");
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_LastCommunicationTime",DEVIO_DATA_ULONG,DEVIO_INPUT,"_LastCommunicationTime");	
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_Default",DEVIO_DATA_BOOL,DEVIO_INPUT,"_Default");	
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_PrimaryLinkFault",DEVIO_DATA_BOOL,DEVIO_INPUT,"_PrimaryLinkFault");
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_SecondaryLinkFault",DEVIO_DATA_BOOL,DEVIO_INPUT,"_SecondaryLinkFault");
	TelyoImportOneDefaultIOSofbusPL(FR1000_DEVICE,"_UnacknowledgedAlarm",DEVIO_DATA_BOOL,DEVIO_INPUT,"_UnacknowledgedAlarm");
}

VOID TelyoImportAllDefaultIOSofbusPL(VOID)
{
	// Nombre de TS de l'équipement
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"NB_TS",DEVIO_DATA_USHORT,DEVIO_INPUT,"NBTS");
	// Nombre de TM de l'équipement
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"NB_TM",DEVIO_DATA_USHORT,DEVIO_INPUT,"NBTM");
	// Nombre de TL de l'équipement
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"NB_TL",DEVIO_DATA_USHORT,DEVIO_INPUT,"NBTL");
	// Nombre de TC de l'équipement
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"NB_TC",DEVIO_DATA_USHORT,DEVIO_INPUT,"NBTC");
	// Nombre de TR de l'équipement
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"NB_TR",DEVIO_DATA_USHORT,DEVIO_INPUT,"NBTR");
	// absence de paramétrage
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Absence_Parametrage",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS0");
	// Cycle d'alarme en cours
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Cycle_Alarme",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS1");
	// Buffer d'histo plein
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Buffer_Histo_Plein",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS2");
	// Histortiques présents
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Existance_Histo",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS3");
	// Bilans présents
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Existance_Bilan",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS4");
	// Existances d'alarmes non acquittées
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Existance_Alarmes_Non_Acq",DEVIO_DATA_BOOL,DEVIO_INPUT,"IS5");
	// NUméro de PL
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Numero_PL",DEVIO_DATA_USHORT,DEVIO_INPUT,"NPL");
	// ID 1
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Ident1",DEVIO_DATA_USHORT,DEVIO_INPUT,"ID1");
	// ID 2
	TelyoImportOneDefaultIOSofbusPL(SOFBUSPL_UI_TC,"Ident2",DEVIO_DATA_USHORT,DEVIO_INPUT,"ID2");
}

VOID TelyoFlushUISofbusPLItem(PTELYO_XML_DEVICE_REQUEST psDevice, PIO_DISCOVERY psIO, BOOL bHisto, BOOL bAlarm)
{
USHORT usErreur;
CHAR address[DEVIO_LEN_ADDRESS+1];
ULONG ulInfoFlag = DEVIO_NO_FLAG;

	if(bHisto)
		ulInfoFlag += DEVIO_FLAG_HISTORICAL;
	if(bAlarm)
		ulInfoFlag += DEVIO_FLAG_ALARM;

	address[0] = '\0';

	if ( bHisto && bAlarm /*&& !bFR1000*/)
	{
		PCHAR pcTS = strstr( psIO->sData.sHeaderIO.aucAddress, "TS" );
		if(pcTS)
		{
			USHORT usNumTS = atoi(pcTS + strlen( "TS" ) );
			strcpy( address, psIO->sData.sHeaderIO.aucAddress );
			sprintf( psIO->sData.sHeaderIO.aucAddress, "TSAlarm%u", usNumTS );
		}
	}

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

	if ( address[0] )
		strcpy( psIO->sData.sHeaderIO.aucAddress, address );
}

VOID TelyoFlushUISofbusPL(PTELYO_XML_DEVICE_REQUEST psDevice, PUI_DISCOVERY psUI, BOOL bHisto)
{
USHORT	usErreur, usCmpIO;

	// il y a des IO pour cette UI
	// on débute le bloc dans le fichier XML résultat d'import 
	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
					   psDevice->achInterfaceEquipment,
					   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
					   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
					   &psUI->sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
					   0, // pas de paramètres
					   NULL, // paramètres suplémentaire associé à l'objet.
					   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	if(!usErreur)
	{
		for(usCmpIO = 0 ; usCmpIO < psUI->sBloc.usNumberOfObjects; usCmpIO++)
		{
			CHAR aucName[DEVIO_LEN_OBJECT_NAME+1];
			BOOL flag = FALSE;
			strcpy(aucName, psUI->pIO[usCmpIO].sData.sHeader.aucName );
			if (!bFR1000 && bHisto && psUI->pIO[usCmpIO].usObjectType == DEVIO_DATA_BOOL && psUI->sBloc.sHeaderIO.usIOType == DEVIO_INPUT)
			{
				TelyoFlushUISofbusPLItem(psDevice, &psUI->pIO[usCmpIO], bHisto, TRUE);
				strcpy(psUI->pIO[usCmpIO].sData.sHeader.aucName, aucName);
			}
			else if (bHisto && psUI->pIO[usCmpIO].usObjectType == DEVIO_DATA_BOOL && psUI->sBloc.sHeaderIO.usIOType == DEVIO_INPUT)
				flag = TRUE; // Déclarer la variable en alarme même si on ne crée pas une seconde donnée.

			strcpy(psUI->pIO[usCmpIO].sData.sHeader.aucName, aucName );
			TelyoFlushUISofbusPLItem(psDevice, &psUI->pIO[usCmpIO], bHisto, flag);
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
					   psDevice->achInterfaceEquipment,
					   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
					   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
					   &psUI->sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
					   0, // pas de paramètres
					   NULL, // paramètres suplémentaire associé à l'objet.
					   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
}

VOID TelyoFlushIOSofbusPL(PTELYO_XML_DEVICE_REQUEST psDevice, BOOL bIhdc)
{
USHORT	usCmpUI, usCmpIO;
USHORT	usErreur;
_DEVIO_HISTORICAL_DATA	sHisto;
_DEVIO_HISTORICAL_LINK	sHistoLink;
_DEVIO_FILE_DATA		sFile;
USHORT usNumTS;
PCHAR  pcTS;
ULONG ulInfoFlag;


	memset(&sFile,0,sizeof(sFile));
	memset(&sHisto,0,sizeof(sHisto));
	memset(&sHistoLink,0,sizeof(sHistoLink));

	for(usCmpUI = 0 ; usCmpUI < MAX_SOFBUSPL_UI; usCmpUI++)
	{
		// pour toute les UI possibles de l'équipement
		if(sUI[usCmpUI].pIO)
		{
			if(!bFR1000)
			{
				TelyoFlushUISofbusPL(psDevice, &sUI[usCmpUI], FALSE);

				if ( bIhdc && strcmp( sUI[usCmpUI].sBloc.sHeader.aucName, "UI_I" ) == 0 )
				{
					strcpy(sUI[usCmpUI].sBloc.sHeader.aucName,"UI_H");
					strcpy(sUI[usCmpUI].sBloc.sHeaderIO.aucAddress,"UI_H");
					sUI[usCmpUI].sBloc.sHeaderIO.ulPeriodicity = 0;

					TelyoFlushUISofbusPL(psDevice, &sUI[usCmpUI], TRUE);

					strcpy(sUI[usCmpUI].sBloc.sHeader.aucName,"UI_I");
					strcpy(sUI[usCmpUI].sBloc.sHeaderIO.aucAddress,"UI_I");
					sUI[usCmpUI].sBloc.sHeaderIO.ulPeriodicity = 1000; // période de 1s par défaut
				}
			}
			else
			{
				if(usCmpUI != FR1000_HISTO)
					TelyoFlushUISofbusPL(psDevice, &sUI[usCmpUI], FALSE);
				else if(bIhdc)
					TelyoFlushUISofbusPL(psDevice, &sUI[usCmpUI], TRUE);
			}
		}
	}

	// on crée l'historique 
	if(bFR1000)
	{
		strcpy(sHisto.sHeader.aucName,"HISTO_DEVICE");
		strcpy(sHisto.sHeaderIO.aucAddress,"HISTO_DEVICE");
	}
	else
	{
		strcpy(sHisto.sHeader.aucName,"Histo");
		strcpy(sHisto.sHeaderIO.aucAddress,"UI_H");
	}
	// ED le 13/5/2008: gestion de la lecture des historiques d'alarmes par IOCTRL
	strcpy(sHisto.sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS);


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
		UI_DISCOVERY* psUI = 0;
		// par défaut, on met toutes les infos dans l'histo...
		if (bFR1000 == FALSE)
		{
			psUI = &sUI[SOFBUSPL_UI_I];
		}
		else
		{
			psUI = &sUI[FR1000_HISTO];
		}
			for(usCmpIO = 0 ; usCmpIO < psUI->sBloc.usNumberOfObjects; usCmpIO++)
			{
				UCHAR name[DEVIO_LEN_OBJECT_LONG_NAME+1];

				// les historiques sont associés aux données temps réels
				sHistoLink.bLongName = FALSE ; // Les noms courts ne sont pas implémentés en import 
				sHistoLink.hData = NULL;
				strcpy( name, psUI->pIO[usCmpIO].sData.sHeader.aucName );

				if (bFR1000 != FALSE)
					strcpy(sHistoLink.aucBlocAddress, "BLOC_HISTO");
				else
					strcpy(sHistoLink.aucBlocAddress, "UI_H");
				strcpy(sHistoLink.aucDataAddress,psUI->pIO[usCmpIO].sData.sHeaderIO.aucAddress);
				strcpy(sHistoLink.aucLinkAddress,psUI->pIO[usCmpIO].sData.sHeaderIO.aucAddress);
				ulInfoFlag = DEVIO_NO_FLAG;
				if(bIhdc)
					ulInfoFlag += DEVIO_FLAG_HISTORICAL;


				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   psUI->pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
						   psUI->pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
						   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

				if(!usErreur)
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   psUI->pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
						   psUI->pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
						   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

					strcpy( name, psUI->pIO[usCmpIO].sData.sHeader.aucName );

					// ED le 13/5/2008: ajout des liens vers les historiques d'alarmes, pour les TS => TSAlarm
					pcTS = strstr(psUI->pIO[usCmpIO].sData.sHeaderIO.aucAddress,"TS");

					if(pcTS)
					{
						usNumTS = atoi(pcTS + strlen("TS"));

						// SOFBUSPL_UI_H_BLOC_B_ADR_TYPE_INFO_APPARITION = SOFBUSPL_UI_H_BLOC_B_ADR_TYPE_INFO_DISAPPARITION
						// Donc une seule ligne pour les deux....
						if( bIhdc )
							ulInfoFlag += DEVIO_FLAG_ALARM;

						sprintf(sHistoLink.aucDataAddress,"TSAlarm%u",usNumTS);

						if(bIhdc)
							sprintf(sHistoLink.aucLinkAddress,"TSAlarm%u",usNumTS);
						else
							sprintf(sHistoLink.aucLinkAddress,"%s",psUI->pIO[usCmpIO].sData.sHeaderIO.aucAddress);


						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   psUI->pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							   psUI->pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
							   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

						if(!usErreur)
						{
							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   psUI->pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
								   psUI->pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..
						}
					}
				}
			}
		//}
		//else
		//{
		//	for(usCmpIO = 0 ; usCmpIO < sUI[FR1000_HISTO].sBloc.usNumberOfObjects; usCmpIO++)
		//	{
		//		UCHAR name[DEVIO_LEN_OBJECT_LONG_NAME+1];

		//		// les historiques sont associés aux données temps réels
		//		sHistoLink.bLongName = FALSE ; // Les noms courts ne sont pas implémentés en import 
		//		sHistoLink.hData = NULL;
		//		strcpy( name, sUI[FR1000_HISTO].pIO[usCmpIO].sData.sHeader.aucName );
		//		if(bIhdc)
		//			strcpy(sHistoLink.aucBlocAddress,"BLOC_HISTO");
		//		else
		//			strcpy(sHistoLink.aucBlocAddress,"BLOC_REALTIME");
		//		strcpy(sHistoLink.aucDataAddress,sUI[FR1000_HISTO].pIO[usCmpIO].sData.sHeaderIO.aucAddress);
		//		strcpy(sHistoLink.aucLinkAddress,sUI[FR1000_HISTO].pIO[usCmpIO].sData.sHeaderIO.aucAddress);
		//		ulInfoFlag = DEVIO_NO_FLAG;
		//		if(bIhdc)
		//			ulInfoFlag += DEVIO_FLAG_HISTORICAL;


		//		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
		//				   psDevice->achInterfaceEquipment,
		//				   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
		//				   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
		//				   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
		//				   sUI[FR1000_HISTO].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
		//				   sUI[FR1000_HISTO].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
		//				   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

		//		if(!usErreur)
		//		{
		//			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
		//				   psDevice->achInterfaceEquipment,
		//				   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
		//				   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
		//				   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
		//				   sUI[FR1000_HISTO].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
		//				   sUI[FR1000_HISTO].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
		//				   DEVIO_OK,ulInfoFlag); // status OK ou non de la découverte..

		//			strcpy( name, sUI[FR1000_HISTO].pIO[usCmpIO].sData.sHeader.aucName );

		//		}
		//	}

		//}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   0, // pas de paramètres
			   NULL, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	}


	// on crée le fichier associé aux programmes horaires
	if(!bFR1000)
	{
		strcpy(sFile.sHeader.aucName,"Planning");
		strcpy(sFile.sHeaderIO.aucAddress,"PLANNING");
		sFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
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


	for(usCmpUI = 0 ; usCmpUI < MAX_SOFBUSPL_UI; usCmpUI++)
	{
		if(sUI[usCmpUI].pIO)
		{
			// libérer les IO prisonniés...
			DevIOMemFree((PCHAR)sUI[usCmpUI].pIO);
			sUI[usCmpUI].pIO = NULL;
			sUI[usCmpUI].sBloc.usNumberOfObjects = 0 ;
		}
	}
}

/* Exemple de fichier d'export SOFTOOLS
La première ligne contient les numéros de rubriques, définis comme suit :

65	adresse du site ou numéro d’esclave
6	type de référence :	0 = Entrée (TS, TM ou TL) / 
						1 = Sortie (TC et TR)
7	type de données :	0 = Octet (TS et TC) / 
						1 = Non signé (TM et TR)
						3 = Signé (TL)
23	numéro de l’information dans la transmission
1	libellé du poste local (24 caractères) 
3	libellé de l’information
26	unité de l’information (TM, TL et TR) 
58	valeur brute minimale pour les conversions : 0 (TM, TL et TR)
59	valeur brute maximale pour les conversions : 65535 (TM et TR) 1 (TL d’impulsions)
	3600 (TL de durée)
60	valeur physique minimale pour les conversions : valeur minimale saisie par l’opérateur
			pour une TM et un TR ; valeur = 0 pour un TL
61	valeur physique maximale pour les conversions :valeur maximale saisie par l’opérateur
	pour une TM et un TR ; 
	valeur = 1 pour un TL de durée ; facteur de conversion saisi par
	l’opérateur pour un TL d’impulsions
1001		suffixe d’état 0 (TS)
1002		suffixe d’état 1 (TS)
1044/1045	premier / deuxième code d’identification

65	6	7	23	1	                  3	26	                           58	59	60	61	1001	1002	1044	1045	
8	0	0	14	Sous-Station Wiesberg 1	Contact de porte						Ouverte	Fermée	0	0	
8	0	0	15	Sous-Station Wiesberg 1	Défaut Pompes						Normal	Défaut	0	0	
8	0	0	16	Sous-Station Wiesberg 1	Défaut Groupe Pression						Normal	Défaut	0	0	
8	0	0	22	Sous-Station Wiesberg 1	Prog Horaire						Nuit	Jour	0	0	
8	0	0	17	Sous-Station Wiesberg 1	Défaut Com. Compteur énergie						Normal	Défaut	0	0	
8	0	0	1	Sous-Station Wiesberg 1	Autorisation Départ						Non	Oui	0	0	
8	0	0	18	Sous-Station Wiesberg 1	Alarme Intrusion						Normal	Défaut	0	0	
8	0	0	19	Sous-Station Wiesberg 1	Présence technicien						Non	Oui	0	0	
8	0	0	20	Sous-Station Wiesberg 1	Alarme Homme Mort						Normal	Défaut	0	0	
8	0	0	21	Sous-Station Wiesberg 1	Défaut Tension						Normal	Défaut	0	0	
8	0	0	23	Sous-Station Wiesberg 1	Défaut Batterie						Normal	Défaut	0	0	
8	0	0	2	Sous-Station Wiesberg 1	Badge Non Reconnu						Non	Oui	0	0	
8	0	0	12	Sous-Station Wiesberg 1	Badge N°009						Absent	Présent	0	0	
8	0	0	11	Sous-Station Wiesberg 1	Badge N°008						Absent	Présent	0	0	
8	0	0	10	Sous-Station Wiesberg 1	Badge N°007						Absent	Présent	0	0	
8	0	0	9	Sous-Station Wiesberg 1	Badge N°006						Absent	Présent	0	0	
8	0	0	8	Sous-Station Wiesberg 1	Badge N°005						Absent	Présent	0	0	
8	0	0	7	Sous-Station Wiesberg 1	Badge N°004						Absent	Présent	0	0	
8	0	0	6	Sous-Station Wiesberg 1	Badge N°003						Absent	Présent	0	0	
8	0	0	5	Sous-Station Wiesberg 1	Badge N°002						Absent	Présent	0	0	
8	0	0	4	Sous-Station Wiesberg 1	Badge N°001						Absent	Présent	0	0	
8	0	0	3	Sous-Station Wiesberg 1	Badge Inseré Reconnu						Non	Oui	0	0	
8	0	0	13	Sous-Station Wiesberg 1	Badge N°010						Absent	Présent	0	0	
8	0	3	5	Sous-Station Wiesberg 1	Cpt Energie Durée sous tension	h	0	1	0	1			0	0	
8	0	3	4	Sous-Station Wiesberg 1	Masse Compteur Energie	Kg	0	1	0	1			0	0	
8	0	3	3	Sous-Station Wiesberg 1	Volume Cpt Energie	m3	0	1	0	1			0	0	
8	0	3	2	Sous-Station Wiesberg 1	Cpt energie (J)	J	0	1	0	1			0	0	
8	0	1	3	Sous-Station Wiesberg 1	Consigne Calculée Départ	°C	0	65535	0	100			0	0	
8	0	1	4	Sous-Station Wiesberg 1	Valeur PID Départ	%	0	65535	0	100			0	0	
8	0	1	8	Sous-Station Wiesberg 1	T° Extérieure	°C	0	65535	-100	100			0	0	
8	0	1	9	Sous-Station Wiesberg 1	T° Départ	°C	0	65535	-100	100			0	0	
8	0	3	1	Sous-Station Wiesberg 1	Compteur d'eau	m3	0	1	0	0,001			0	0	
8	0	3	7	Sous-Station Wiesberg 1	Cpt Energie: Puissance (W)	W	0	1	0	1			0	0	
8	0	3	6	Sous-Station Wiesberg 1	Cpt Energie Durée Marche	h	0	1	0	1			0	0	
8	0	1	1	Sous-Station Wiesberg 1	Etat PID Départ	%	0	65535	0	100			0	0	
8	0	1	7	Sous-Station Wiesberg 1	Compteur Energie (MWh)	MWh	0	65535	0	9999			0	0	
8	0	1	2	Sous-Station Wiesberg 1	N° Dernier Badge inseré		0	65535	0	313			0	
*/

USHORT TelyoStartSofToolsEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[],
										BOOL sms)
{
USHORT usErreur = DEVIO_OK;
FILE *hFileImport;
PSZ  pszLine;
CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
BOOL bStartEquipment = FALSE;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_SOFTOOL_REFERENCES];
CHAR achParametersValue[MAX_SOFTOOL_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achRtuAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
CHAR achRtuId1[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
CHAR achRtuId2[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
_DEVIO_PASSPORT sEquipmentPassport;
BOOL hasID1 = FALSE, hasID2 = FALSE;

	// on ouvre le fichier à importer
	hFileImport = fopen(achImportPathFile,"rt");

	if(hFileImport)
	{
		// on lit la ligne des références
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

		if(pszLine)
		{
			// on vérifie que la ligne est une ligne attendue
			if(strstr(pszLine,"65") && strstr(pszLine,"6") && strstr(pszLine,"7") 
				&& strstr(pszLine,"23") && strstr(pszLine,"26") && strstr(pszLine,"1001"))
			{
				bFR1000 = FALSE;
				bBlockDevicePeriodic = FALSE;
				hasID1 = strstr(pszLine,"1044") != 0;
				hasID2 = strstr(pszLine,"1045") != 0;

				// on va mémoriser les numéro des colonnes des attributs
				TelyoImportSetAllReferencesIndexSofbusPl(pszLine);

				do{
					pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

					if(pszLine)
					{
						if( achBuffer[0] != 0x0A )
						{
							if(!bStartEquipment)
							{
								// Jusque là, ça va bien.. on a trouvé un bel équipement 
								bStartEquipment = TRUE ;
								
								// on extrait la description de l'équipement
								asParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
								asParameters[0].pszValue = achParametersValue[0];
								TelyoImportGetValueSofbusPl(achBuffer,SOFTOOL_RTU_NAME,(PCHAR)asParameters[0].pszValue);

								// on extrait l'adresse de l'équipement et ses identifiants SOFBUS
								TelyoImportGetValueSofbusPl(achBuffer,SOFTOOL_RTU_ADDRESS,achRtuAddress);
								strcpy( achRtuId1, "0" );
								if ( hasID1 )
									TelyoImportGetValueSofbusPl(achBuffer,SOFTOOL_RTU_ID1,achRtuId1);
								strcpy( achRtuId2, "0" );
								if ( hasID2 )
									TelyoImportGetValueSofbusPl(achBuffer,SOFTOOL_RTU_ID2,achRtuId2);

								if ( sms )
									sprintf(sDevioEquipment.aucAddress,"%s", achRtuAddress);
								else
									sprintf(sDevioEquipment.aucAddress,"-MOD %s -ID1 %s -ID2 %s", achRtuAddress,achRtuId1,achRtuId2);

								// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
								usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
																	&sEquipmentPassport) ;

								if(!usErreur)
								{
									if ( strstr( sEquipmentPassport.psEquipmentInterface->aucArguments, "-FR4000") != 0 )
										bFR1000 = TRUE;
									if ( strstr( sEquipmentPassport.psEquipmentInterface->aucArguments, "-FR1000") != 0 )
										bFR1000 = TRUE;
									if ( strstr( sDevioEquipment.aucParameters, "-WEBIO") != 0 )
										bBlockDevicePeriodic = TRUE;
									// mettre à jour l'adresse qui est issue du fichier
									// strcpy(sEquipmentPassport.psEquipment->aucAddress,sDevioEquipment.aucAddress);

									usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   1, // pas de paramètres
														   asParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
										
									// on crée les Blocs et les IO définis par défaut pour 
									// un PL SOFREL, non trouvés dans le fichier mais utiles 
									// à l'interface SOFBUS PL de DevI/O
									// ED suite demande CGI-ELYO ne pas avoir d'infos système TelyoImportAllDefaultIOSofbusPL();
									if(bFR1000)
										TelyoImportAllDefaultFR1000Device();
								}
							}

							// On mémorise les E/S en les triant par blocs attendus par l'interface
							// SOFBUS de DEVIO..
							usErreur = TelyoImportIOSofbusPl(achBuffer);
						}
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
		BOOL bIhdc = FALSE;
		// on vidange les E/S découvertes, organisées par BLOCS..
		if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
			bIhdc = TRUE;

		TelyoFlushIOSofbusPL(psDevice, bIhdc);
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

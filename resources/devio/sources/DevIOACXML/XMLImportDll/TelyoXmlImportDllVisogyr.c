/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlImportDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'import des fichiers ASCII
//   associés à la configuration des équipements PCTEXT sous EXCEL,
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

#define MAX_SIZE_LINE_FILE_IMPORT	1024
#define MAX_SIZE_PARAMETERS_VALUE	256
#define MAX_SIZE_NAME_REFERENCE		50	// les références sont sur 25 max  chiffres à cette heure 

#define PCTEXT_IO_NAME			"Libellé"
#define PCTEXT_IO_TYPE			"Type de valeur"
#define PCTEXT_IO_FORMAT		"Format"
#define PCTEXT_IO_HISTO			"Indicateur d'historisation"
#define PCTEXT_IO_ADDRESS		"Numéro"
#define PCTEXT_IO_UNIT			"Unité"
//#define PCTEXT_IO_MINIMUM_ELEC	"Mini valeur brute"
//#define PCTEXT_IO_MAXIMUM_ELEC	"Maxi valeur brute"
#define PCTEXT_IO_COEFFICIENT_A	"Coefficient A"
#define PCTEXT_IO_COEFFICIENT_B	"Coefficient B"

#define PCTEXT_IO_MINIMUM_PHYS	"Mini valeur physique"
#define PCTEXT_IO_MAXIMUM_PHYS	"Maxi valeur physique"
#define PCTEXT_IO_STATE_0		"Suffixe état 0"
#define PCTEXT_IO_STATE_1		"Suffixe état 1"
#define PCTEXT_IO_NORMAL_STATE	"Valeur état normal"

#define MAX_PCTEXT_REFERENCES	13		// 13 paramètres gérés et extraits du fichier

#define PCTEXT_INPUT		"0" 
#define PCTEXT_OUTPUT		"1" 

#define PCTEXT_FORMAT_BOOL			"1" // Format des valeurs
#define PCTEXT_FORMAT_UNSIGNED		"2" // 
#define PCTEXT_FORMAT_SIGNED		"3" // 

#define PCTEXT_TYPE_ANA16		"2" // Type de donnée analogique
#define PCTEXT_TYPE_ANA32		"3" // 

#define PCTEXT_CHAR_ADDRESS_SEP	'_' // séparateur dans les adresses ANALOGIQUE
															// BOOL si pas '_' = Téléalarme ou testscyclique
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_BAS			"_1"	// FLOAT
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_NORMAL		"_2"	// FLOAT
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_HAUT			"_3"	// FLOAT
#define PCTEXT_SUFFIX_TELECOMPTAGE_TC				"_6"	// UINT	
#define PCTEXT_SUFFIX_TELEMESURE_SANS_SEUILS_TMS	"_8"	// FLOAT


typedef struct _PcTextReference{
	CHAR	achReference[MAX_SIZE_NAME_REFERENCE+1];
	USHORT	usRangeNumber;
}PCTEXT_REFERENCE;

// cette structure mémorise le numéro des colonnes de chaque références d'attribut
// si besoin été dans le futur, les colonnes pourraient être réafectées dynamiquement sUIPCTextte
// à l'analyse de la première ligne du fichier.
PCTEXT_REFERENCE sPCTextReferences[MAX_PCTEXT_REFERENCES] = {
	{PCTEXT_IO_NAME			,0},		
	{PCTEXT_IO_TYPE			,1},			
	{PCTEXT_IO_FORMAT		,2},		
	{PCTEXT_IO_HISTO		,3},		
	{PCTEXT_IO_ADDRESS		,4},		
	{PCTEXT_IO_UNIT			,5},	
	{PCTEXT_IO_COEFFICIENT_A,6},	
	{PCTEXT_IO_COEFFICIENT_B,7},	
	{PCTEXT_IO_MINIMUM_PHYS	,8},	
	{PCTEXT_IO_MAXIMUM_PHYS	,9},	
	{PCTEXT_IO_STATE_0		,10}	,
	{PCTEXT_IO_STATE_1		,11},	
	{PCTEXT_IO_NORMAL_STATE	,12},	
	};


enum e_PCTEXT_BLOC_INDEX{
	PCTEXT_TOR,		
	PCTEXT_ANA32,				
	PCTEXT_REEL,
	MAX_PCTEXT_UI
};

#define MAX_IO_ALLOC	100 // on alloue par paquet de 100 les IO d'un bloc.

typedef struct s_IO_Discovery{
	USHORT			usObjectType;
	_DEVIO_DATA		sData;
	USHORT usNumberOfParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_PCTEXT_REFERENCES];
	CHAR achParametersValue[MAX_PCTEXT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
}IO_DISCOVERY,*PIO_DISCOVERY;

typedef struct s_UI_Discovery{
	USHORT			usMaxIOAlloc;
	_DEVIO_BLOC		sBloc; 
	PIO_DISCOVERY	pIO;
}UI_DISCOVERY,*PUI_DISCOVERY;

UI_DISCOVERY sUIPCText[MAX_PCTEXT_UI];

USHORT TelyoImportGetValuePCText(CHAR achBuffer[],PSZ pszLookFor, CHAR achValue[])
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
USHORT usIndex = DEVIO_UNSIGNIFIANT_S ;
PCHAR	pchTab;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_PCTEXT_REFERENCES ; usCmp++)
	{
		if(_stricmp(sPCTextReferences[usCmp].achReference,pszLookFor) == 0 )
		{
			// on trouve le numéro de colonne
			usIndex = sPCTextReferences[usCmp].usRangeNumber;
	
			while(usIndex)
			{
				pchTab = strchr(achBuffer,'	'); //!!! ATTENTION : caractère TAB entre les ' '

				if(pchTab)
				{
					achBuffer = pchTab + 1;
				}
				
				usIndex -= 1 ;
			}

			pchTab = strchr(achBuffer,'	'); //!!! ATTENTION : caractère TAB entre les ' '

			if(pchTab)
			{
				// fin de chaine pour isoler la valeur
				*pchTab = 0 ;
				strcpy(achValue,achBuffer);
				*pchTab = '	';//!!! ATTENTION : caractère TAB entre les ' '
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

VOID TelyoImportSetOneReferenceIndexPCText(PSZ pszReference,USHORT usIndex)
{
USHORT usCmp;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_PCTEXT_REFERENCES ; usCmp++)
	{
		if(_stricmp(sPCTextReferences[usCmp].achReference,pszReference) == 0 )
		{
			sPCTextReferences[usCmp].usRangeNumber = usIndex;
			break;
		}
	}
}

VOID TelyoImportSetAllReferencesIndexPCText(PSZ pszLineReferences)
{
USHORT	usIndex = 0;
PCHAR	pchTab;
PSZ		pszReference;
	
	pszReference = pszLineReferences;
	// on s'adapte à l'ordre des colonnes / références
	do{
		pchTab = strchr(pszLineReferences,'	'); //!!! ATTENSION : caractère TAB entre les ' '

		if(pchTab)
		{
			// fin de chaine pour isoler la référence
			*pchTab = 0 ;
			TelyoImportSetOneReferenceIndexPCText(pszReference,usIndex++);

			pszReference = pszLineReferences = pchTab + 1;
		}

	}while(pchTab);
}

USHORT TelyoImportGetValueParameterPCText(PSZ pszLineImport,
									PSZ pszIdSofTools,
									DEVIO_ID_DISCOVERY_PARAMETER usId,
									PUSHORT pusNumberOfParameters,
									DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[],
									CHAR achParametersValue[MAX_PCTEXT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur;

	// on extrait de la ligne importée
	usErreur = TelyoImportGetValuePCText(pszLineImport,pszIdSofTools,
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


USHORT TelyoSetNameIOPCText(PSZ pszName,PSZ pszLibelle)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp,usFinalCmp;
CHAR   pszFinalLibelle[DEVIO_LEN_OBJECT_LONG_NAME+1];

	if( strlen( pszLibelle ) <= DEVIO_LEN_OBJECT_NAME )
	{
		strcpy(pszName,pszLibelle);

		for(usCmp = 0 ; usCmp < strlen(pszName) ; usCmp++)
		{
			if((pszName[usCmp] == 'é')||(pszName[usCmp] == 'è')||(pszName[usCmp] == 'ê')||(pszName[usCmp] == 'ë'))
			{
				pszName[usCmp] = 'e';
			}
			else if(pszName[usCmp] == 'à' || pszName[usCmp] == 'â' || pszName[usCmp] == 'ä')
			{
				pszName[usCmp] = 'a';
			}
			else if(pszName[usCmp] == 'ù' || pszName[usCmp] == 'û' || pszName[usCmp] == 'ü')
			{
				pszName[usCmp] = 'u';
			}
			else if(pszName[usCmp] == 'ç')
			{
				pszName[usCmp] = 'c';
			}
			else if((pszName[usCmp] == '/')||(pszName[usCmp] == '\\'))
			{
				pszName[usCmp] = '-';
			}
			else if(!(
					((pszName[usCmp] >= 'a') && (pszName[usCmp] <= 'z')) ||
					((pszName[usCmp] >= 'A') && (pszName[usCmp] <= 'Z')) ||
					((pszName[usCmp] >= '0') && (pszName[usCmp] <= '9'))))
			{
				pszName[usCmp] = '_' ;
			}
		}

		usFinalCmp = 0 ;

		for(usCmp = 0 ; usCmp < strlen(pszName) ; usCmp++)
		{
			if((pszName[usCmp] =='_') && (pszName[usCmp+1] == '_'))
			{
				pszFinalLibelle[usFinalCmp++] = pszName[usCmp];
				usCmp += 1 ;
			}
			else
			{
				pszFinalLibelle[usFinalCmp++] = pszName[usCmp];
			}
		}

		pszFinalLibelle[usFinalCmp] = 0 ;
		strcpy(pszName,pszFinalLibelle);
	}
	else
		usErreur = DEVIO_TOO_SMALL;

return( usErreur );
}

USHORT	TelyoRegisterIOPCText(USHORT usUIPCTextIndex, USHORT usObjectType,	_PDEVIO_DATA psData,
						USHORT usNumberOfParameters,
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters,
						CHAR achParametersValue[MAX_PCTEXT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	if(sUIPCText[usUIPCTextIndex].pIO == NULL)
	{
		memset(&sUIPCText[usUIPCTextIndex].sBloc,0,sizeof(sUIPCText[usUIPCTextIndex].sBloc));

		// première infos de cette UI, associée à un bloc "fictif" de DEVIO car il n'y a pas de BLOCS Pour VISOGYR
		// on concerve cela par analogie avec SOFTOOLS IMPORT et possibilité future de trier les infos..
		switch(usUIPCTextIndex)
		{
			case PCTEXT_TOR:	
				// table de contrôle du PL
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeader.aucName,"TOR");
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.aucAddress,"TOR");
				sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
			case PCTEXT_REEL:	
				// bloc des infos instantanées
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeader.aucName,"REEL");
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.aucAddress,"ANA16");
				sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
			case PCTEXT_ANA32:	
				// consignes en écriture UNITAIRES pour DEVIO
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeader.aucName,"ANA32");
				strcpy(sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.aucAddress,"ANA32");
				sUIPCText[usUIPCTextIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
				break;
		}

		// on alloue  pour un ensemble d'IO
		sUIPCText[usUIPCTextIndex].pIO = (PIO_DISCOVERY)DevIOMemAlloc(sizeof(IO_DISCOVERY) * MAX_IO_ALLOC);

		if(sUIPCText[usUIPCTextIndex].pIO == NULL)
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
		{
			sUIPCText[usUIPCTextIndex].usMaxIOAlloc = MAX_IO_ALLOC ;
		}
	}

	if(!usErreur)
	{
		// on associe l'IO au bloc purement interne à l'IMPORT car pas de bloc DEVIO en Visogyr...
		if(sUIPCText[usUIPCTextIndex].usMaxIOAlloc <= sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects)
		{
			PIO_DISCOVERY pOldIO = sUIPCText[usUIPCTextIndex].pIO;
			sUIPCText[usUIPCTextIndex].pIO = (PIO_DISCOVERY)DevIOMemReAlloc(sUIPCText[usUIPCTextIndex].pIO,
					sizeof(IO_DISCOVERY) * (sUIPCText[usUIPCTextIndex].usMaxIOAlloc + MAX_IO_ALLOC));

			if(sUIPCText[usUIPCTextIndex].pIO == NULL)
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
			else
			{
				sUIPCText[usUIPCTextIndex].usMaxIOAlloc = sUIPCText[usUIPCTextIndex].usMaxIOAlloc + MAX_IO_ALLOC ;
				// Si le pointeur d'allocation a changé
				if ( pOldIO != sUIPCText[usUIPCTextIndex].pIO )
				{
					INT j = 0;
					// Il faut refaire tous les liens
					for (DEVIO_OBJECT_NUMBER i = 0; i < sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects; ++i )
					{
						for ( j = 0; j < sUIPCText[usUIPCTextIndex].pIO[ i ].usNumberOfParameters; ++j )
						{
							sUIPCText[usUIPCTextIndex].pIO[ i ].asParameters[ j ].pszValue = 
									&sUIPCText[usUIPCTextIndex].pIO[ i ].achParametersValue[ j ][0];
						}
					}
				}
			}
		}

		if(!usErreur)
		{
			// mémo de l'IO
			sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].usObjectType=  usObjectType;
			memcpy(&sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].sData,
					psData,sizeof(_DEVIO_DATA));					

			// mémo des paramètres associés
			if(usNumberOfParameters)
			{
				memcpy(&sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].asParameters,
						asParameters,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS) * usNumberOfParameters);					
				memcpy(&sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].achParametersValue,
						achParametersValue,
						usNumberOfParameters * (MAX_SIZE_PARAMETERS_VALUE+1));		
				
				for(usCmp = 0 ; usCmp < usNumberOfParameters ; usCmp++)
				{
					// il faut repointer sur les valeurs
					sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].asParameters[usCmp].pszValue = 
							sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].achParametersValue[usCmp];
				}
			}
			
			sUIPCText[usUIPCTextIndex].pIO[sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects].usNumberOfParameters = usNumberOfParameters;
			// un IO en plus dans ce bloc
			sUIPCText[usUIPCTextIndex].sBloc.usNumberOfObjects += 1;
		}
	}
	
return(usErreur);
}

USHORT TelyoImportIOPCText(PSZ pszLineImport)
{
USHORT usErreur = DEVIO_OK;
USHORT usUIPCText;
CHAR achIOAddress[DEVIO_LEN_ADDRESS+1];
CHAR achIOType[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOFormat[MAX_SIZE_PARAMETERS_VALUE+1];
_DEVIO_DATA sData;
USHORT usNumberOfParameters = 0 ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_PCTEXT_REFERENCES];
CHAR achParametersValue[MAX_PCTEXT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
USHORT usObjectType;

	memset(&sData,0,sizeof(sData));

	// infos communes à tous les types d'E/S
	TelyoImportGetValuePCText(pszLineImport,PCTEXT_IO_ADDRESS,achIOAddress);
	TelyoImportGetValuePCText(pszLineImport,PCTEXT_IO_TYPE,achIOType);
	TelyoImportGetValuePCText(pszLineImport,PCTEXT_IO_FORMAT,achIOFormat);
	
	// lire la description
	TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_NAME,DEVIO_ID_PARAMETER_DESCRIPTION,
			&usNumberOfParameters,asParameters,achParametersValue);
	// on crée le nom à partir du libellé lu..
	sData.sHeader.usStatus = TelyoSetNameIOPCText(sData.sHeader.aucName,achParametersValue[usNumberOfParameters-1]);

	// formatter l'adresse attendue par l'interface DEVIO PC TEXT..
	// combinatoire entre type et format

	// en PC text, il n'y a que des entrées !!

/* Pour rappel :
#define PCTEXT_CHAR_ADDRESS_SEP	'_' // séparateur dans les adresses ANALOGIQUE
															// BOOL si pas '_' = Téléalarme ou testscyclique
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_BAS			"_1"	// FLOAT
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_NORMAL		"_2"	// FLOAT
#define PCTEXT_SUFFIX_TELEMESURE_SEUIL_HAUT			"_3"	// FLOAT
#define PCTEXT_SUFFIX_TELECOMPTAGE_TC				"_6"	// UINT	
#define PCTEXT_SUFFIX_TELEMESURE_SANS_SEUILS_TMS	"_8"	// FLOAT
*/

	if(!strchr(achIOAddress,PCTEXT_CHAR_ADDRESS_SEP))//_stricmp(achIOFormat,PCTEXT_FORMAT_BOOL) == 0  )
	{
		// c'est donc = Téléalarme ou testscyclique
		usUIPCText = PCTEXT_TOR;	//  PCTEXT tout ou rien
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_BOOL;
		// paramètres propres à ce type
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_STATE_0,DEVIO_ID_PARAMETER_LOW_STATE,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_STATE_1,DEVIO_ID_PARAMETER_HIGHT_STATE,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_NORMAL_STATE,DEVIO_ID_PARAMETER_NORMAL_STATE,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
	else if(strstr(achIOAddress,PCTEXT_SUFFIX_TELECOMPTAGE_TC)  )
	{
		// c'est donc un TELECOMPTAGE_TC
		usUIPCText = PCTEXT_ANA32;	//  PCTEXT UINT
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_UINT;
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

		// ED évolution mise à l'échelle en prévision
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_COEFFICIENT_A,DEVIO_ID_PARAMETER_COEFFICIENT,
			&usNumberOfParameters,asParameters,achParametersValue);

/*
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_ELEC,DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_ELEC,DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);
*/

	}
	else if ( strstr(achIOAddress,PCTEXT_SUFFIX_TELEMESURE_SEUIL_BAS) || strstr(achIOAddress,PCTEXT_SUFFIX_TELEMESURE_SEUIL_NORMAL) ||
				strstr(achIOAddress,PCTEXT_SUFFIX_TELEMESURE_SEUIL_HAUT) || strstr(achIOAddress,PCTEXT_SUFFIX_TELEMESURE_SANS_SEUILS_TMS) ) 
	{
		// c'est donc un FLOAT =
		usUIPCText = PCTEXT_REEL;	//  PCTEXT  FLOAT
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_FLOAT;
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);

		// ED évolution mise à l'échelle en prévision
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_COEFFICIENT_A,DEVIO_ID_PARAMETER_COEFFICIENT,
			&usNumberOfParameters,asParameters,achParametersValue);

/*
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_ELEC,DEVIO_ID_PARAMETER_MINIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_ELEC,DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
			&usNumberOfParameters,asParameters,achParametersValue);
*/
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
	}
/*
	else if((_stricmp(achIOType,PCTEXT_TYPE_ANA16) == 0 ) && (_stricmp(achIOFormat,PCTEXT_FORMAT_SIGNED) == 0 ) )
	{
		// c'est donc une TM = télémesure
		usUIPCText = PCTEXT_ANA16;	// bloc de Devio PCTEXT USHORT
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_SHORT;
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
	else if((_stricmp(achIOType,PCTEXT_TYPE_ANA32) == 0 ) && (_stricmp(achIOFormat,PCTEXT_FORMAT_UNSIGNED) == 0 ) )
	{
		// c'est donc une TM = télémesure
		usUIPCText = PCTEXT_ANA32;	// bloc de Devio PCTEXT UINT
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_UINT;
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
	else if((_stricmp(achIOType,PCTEXT_TYPE_ANA32) == 0 ) && (_stricmp(achIOFormat,PCTEXT_FORMAT_SIGNED) == 0 ) )
	{
		// c'est donc une TM = télémesure
		usUIPCText = PCTEXT_ANA32;	// bloc de Devio PCTEXT INT
		strcpy(sData.sHeaderIO.aucAddress,achIOAddress);
		sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		usObjectType = DEVIO_DATA_INT;
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_UNIT,DEVIO_ID_PARAMETER_UNIT,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MINIMUM_PHYS,DEVIO_ID_PARAMETER_MINIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
		TelyoImportGetValueParameterPCText(pszLineImport,PCTEXT_IO_MAXIMUM_PHYS,DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
			&usNumberOfParameters,asParameters,achParametersValue);
	}
*/
	// on mémorise la données et ses paramètres en créant le bloc associé si pas déjà fait..
	if(!usErreur)
	{
		// pas de bloc en VISOGYR
		sData.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

		TelyoRegisterIOPCText(usUIPCText,usObjectType,&sData,usNumberOfParameters,asParameters,achParametersValue);

		// retourne l'erreur eventuelle sur le nom (taille)
		usErreur = sData.sHeader.usStatus;
	}

return(usErreur);
}

VOID TelyoImportOneDefaultIOPCText(USHORT usUIPCText,PCHAR aucName,USHORT usObjectType,USHORT usIOType,
							 PSZ pszAddress)
{
_DEVIO_DATA sData;

	memset(&sData,0,sizeof(sData));
	strcpy(sData.sHeader.aucName,aucName);
	strcpy(sData.sHeaderIO.aucAddress,pszAddress);
	sData.sHeaderIO.usIOType = usIOType;

	TelyoRegisterIOPCText(usUIPCText,usObjectType,&sData,0,NULL,NULL);
}

VOID TelyoImportAllDefaultIOPCText(VOID)
{
	// pas d'E/S par défaut dans un équipement PC TEXT
}

VOID TelyoFlushIOPCText(PTELYO_XML_DEVICE_REQUEST psDevice)
{
USHORT	usCmpUI, usCmpIO;
USHORT	usErreur;
_DEVIO_HISTORICAL_DATA	sHisto;
_DEVIO_HISTORICAL_LINK	sHistoLink;

	memset(&sHisto,0,sizeof(sHisto));
	memset(&sHistoLink,0,sizeof(sHistoLink));

	for(usCmpUI = 0 ; usCmpUI < MAX_PCTEXT_UI; usCmpUI++)
	{
		// pour toute les UI possibles de l'équipement
		if(sUIPCText[usCmpUI].pIO)
		{
			for(usCmpIO = 0 ; usCmpIO < sUIPCText[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++)
			{
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
						   sUIPCText[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sUIPCText[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   sUIPCText[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
						   sUIPCText[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
						   sUIPCText[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus ,DEVIO_NO_FLAG); // status OK ou non de la découverte..

				if(!usErreur)
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						   sUIPCText[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sUIPCText[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   sUIPCText[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
						   sUIPCText[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
						   sUIPCText[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
				}
			}
		}
	}

	// ED le 13/5/2008: gestion de la lecture des historiques d'alarmes par IOCTRL
	// on crée l'historique 
	strcpy(sHisto.sHeader.aucName,"Histo");
	strcpy(sHisto.sHeaderIO.aucAddress,"Histo");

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
		for(usCmpUI = 0 ; usCmpUI < MAX_PCTEXT_UI; usCmpUI++)
		{
			// pour toute les UI possibles de l'équipement
			if(sUIPCText[usCmpUI].pIO)
			{
				// par défaut, on met toutes les infos dans l'histo..
				
				for(usCmpIO = 0 ; usCmpIO <  sUIPCText[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++)
				{
					// les historiques sont associés aux donnéestemps réels
					sHistoLink.bLongName = FALSE ; // on travaille en lien par NOM LONG
					sHistoLink.hData = NULL;
					strcpy(sHistoLink.aucBlocAddress,"Histo");
					sprintf(sHistoLink.aucDataAddress,"H%s",sUIPCText[usCmpUI].pIO[usCmpIO].sData.sHeaderIO.aucAddress);
					sprintf(sHistoLink.aucLinkAddress,"%s",sUIPCText[usCmpUI].pIO[usCmpIO].sData.sHeaderIO.aucAddress);

					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   sUIPCText[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							   sUIPCText[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
							   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

					if(!usErreur)
					{
						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
							   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   sUIPCText[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
						       sUIPCText[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
							   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
					}
				}
			
			
				// libérer les IO prisonniés...
				DevIOMemFree((PCHAR)sUIPCText[usCmpUI].pIO);
				sUIPCText[usCmpUI].sBloc.usNumberOfObjects = 0 ;
				sUIPCText[usCmpUI].pIO = NULL ;
			}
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

/* Exemple de fichier d'export PCTEXT

Numéro	Libellé	Type de valeur	Format	Indicateur d'historisation	Unité	Mini valeur physique	Maxi valeur physique	Suffixe état 0	Suffixe état 1	Valeur état normal
01	CHA1 BRULEUR  GAZ COMPT	2	3	1	m3					
02	CHA1 BRULEUR  GAZ DEFAUT	1	1	1				Normal	Defaut	0
03	CHA1 BRULEUR  GAZ DETECTION  GAZ	1	1	1				Normal	Defaut	0
...
*/
USHORT TelyoStartPCTextEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
USHORT usErreur = DEVIO_OK;
FILE *hFileImport;
PSZ  pszLine;
CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
BOOL bStartEquipment = FALSE;

	// on ouvre le fichier à importer
	hFileImport = fopen(achImportPathFile,"rt");

	if(hFileImport)
	{
		// on lit la ligne des références
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

		if(pszLine)
		{
			// on vérifie que la ligne est une ligne attendue
			if(strstr(pszLine,"Numéro") && strstr(pszLine,"Indicateur d'historisation") 
				&& strstr(pszLine,"Valeur état normal"))
			{
				// on va mémoriser les numéros des colonnes des attributs
				TelyoImportSetAllReferencesIndexPCText(pszLine);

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
					
								// on crée l'adresse attendue par le merveilleux produit DEVIO
								// de la sympathique société TECHNILOG
								sprintf(sDevioEquipment.aucAddress,"%s",sDevioEquipment.aucAddress);

								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													   psDevice->achInterfaceEquipment,
													   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													   0, // pas de paramètres
													   NULL, // paramètres suplémentaire associé à l'objet.
													   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
									
								// on crée les Blocs et les IO définis par défaut pour 
								// un équipement de type PC TEXTE, non trouvés dans le fichier mais utiles 
								// à l'interface PC TEXTE de DevI/O
								TelyoImportAllDefaultIOPCText();
							}

							// On mémorise les E/S en les triant par blocs attendus par l'interface
							// PC TEXT.
							usErreur = TelyoImportIOPCText(achBuffer);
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
							   usErreur, DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
	else
	{
		// on vidange les E/S découvertes, organisées par BLOCS..
		TelyoFlushIOPCText(psDevice);
	}

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   DEVIO_OK,
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur, DEVIO_NO_FLAG); // status OK ou non de la découverte..

	// fermeture final du résultat de l'import..
	DevIODiscoveryStop(psDevice,sDevioEquipment,usErreur);

	if(hFileImport)
		fclose(hFileImport);

return(usErreur);
}

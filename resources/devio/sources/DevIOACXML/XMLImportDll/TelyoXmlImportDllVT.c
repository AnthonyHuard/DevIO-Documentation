/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlImportDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'import des fichiers ASCII
//   associés à la configuration des équipements VT sous EXCEL,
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
 
#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "DevIOIdParameters.h"

#include "libxml/tree.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"
// on s'appuie sur la fonction de génération du fichier XML issu de l'autodécouvrte.
// En effet le propre de l'informaticien est d'être fainéant et donc ne pas écrire trop de code
// en demandant si possible un gros salaire..
//

extern USHORT TelyoSetNameIOPCText( PSZ pszName,PSZ pszLibelle );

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

#define VT_IO_NAME			"Libellé"
#define VT_IO_TYPE			"Type de valeur"
#define VT_IO_FORMAT		"Format"
#define VT_IO_HISTO			"Indicateur d'historisation"
#define VT_IO_ADDRESS		"Numéro"
#define VT_IO_UNIT			"Unité"
#define VT_IO_COEFFICIENT_A	"Coefficient A"
#define VT_IO_COEFFICIENT_B	"Coefficient B"

#define VT_IO_MINIMUM_PHYS	"Mini valeur physique"
#define VT_IO_MAXIMUM_PHYS	"Maxi valeur physique"
#define VT_IO_STATE_0		"Suffixe état 0"
#define VT_IO_STATE_1		"Suffixe état 1"
#define VT_IO_NORMAL_STATE	"Valeur état normal"

#define MAX_VT_REFERENCES	13		// 13 paramètres gérés et extraits du fichier

#define VT_TYPE_BOOL	"bool"
#define VT_TYPE_INT8	"int8"
#define VT_TYPE_UINT8	"uint8"
#define VT_TYPE_INT16	"int16"
#define VT_TYPE_UINT16	"uint16"
#define VT_TYPE_INT32	"int32"
#define VT_TYPE_UINT32	"uint32"
#define VT_TYPE_FLOAT32	"float32"
#define VT_TYPE_FLOAT64	"float64"
#define VT_TYPE_CHAR	"char"
#define VT_TYPE_STRING	"string"

#define VT_DEFAULT_ALARMS			"BlocAlarmes"
#define VT_DEFAULT_MEASURES			"BlocMesures"
#define VT_DEFAULT_MEASURE_ALARM	"Histo"
#define VT_HISTO_MEASURES			"HistoMesures"
#define VT_HISTO_ALARMES			"HistoAlarmes"

typedef struct _VtTextReference{
	CHAR	achReference[MAX_SIZE_NAME_REFERENCE+1];
	USHORT	usRangeNumber;
}VT_REFERENCE;

// cette structure mémorise le numéro des colonnes de chaque références d'attribut
// si besoin été dans le futur, les colonnes pourraient être réafectées dynamiquement sUIVT
// à l'analyse de la première ligne du fichier.
VT_REFERENCE sVTReferences[MAX_VT_REFERENCES] = {
	{VT_IO_NAME			,0},		
	{VT_IO_TYPE			,1},			
	{VT_IO_FORMAT		,2},		
	{VT_IO_HISTO		,3},		
	{VT_IO_ADDRESS		,4},		
	{VT_IO_UNIT			,5},	
	{VT_IO_COEFFICIENT_A,6},	
	{VT_IO_COEFFICIENT_B,7},	
	{VT_IO_MINIMUM_PHYS	,8},	
	{VT_IO_MAXIMUM_PHYS	,9},	
	{VT_IO_STATE_0		,10}	,
	{VT_IO_STATE_1		,11},	
	{VT_IO_NORMAL_STATE	,12},	
	};


enum e_VT_BLOC_INDEX{
	VT_UI_TOR,		
	VT_UI_INTEGER,				
	VT_UI_REEL,
	VT_UI_STR,
	MAX_VT_UI
};

#define MAX_IO_ALLOC	100 // on alloue par paquet de 100 les IO d'un bloc.

typedef struct s_IO_Discovery{
	USHORT			usObjectType;
	_DEVIO_DATA		sData;
	USHORT usNumberOfParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_VT_REFERENCES];
	CHAR achParametersValue[MAX_VT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
}IO_DISCOVERY,*PIO_DISCOVERY;

typedef struct s_UI_Discovery{
	USHORT			usMaxIOAlloc;
	_DEVIO_BLOC		sBloc; 
	PIO_DISCOVERY	pIO;
}UI_DISCOVERY,*PUI_DISCOVERY;

UI_DISCOVERY sUIVT[MAX_VT_UI];

BOOL bOneBloc = FALSE;

USHORT TelyoImportGetValueVT(CHAR achBuffer[],PSZ pszLookFor, CHAR achValue[])
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
USHORT usIndex = DEVIO_UNSIGNIFIANT_S ;
PCHAR	pchTab;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_VT_REFERENCES ; usCmp++)
	{
		if(_stricmp(sVTReferences[usCmp].achReference,pszLookFor) == 0 )
		{
			// on trouve le numéro de colonne
			usIndex = sVTReferences[usCmp].usRangeNumber;
	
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

VOID TelyoImportSetOneReferenceIndexVT(PSZ pszReference,USHORT usIndex)
{
USHORT usCmp;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_VT_REFERENCES ; usCmp++)
	{
		if(_stricmp(sVTReferences[usCmp].achReference,pszReference) == 0 )
		{
			sVTReferences[usCmp].usRangeNumber = usIndex;
			break;
		}
	}
}

VOID TelyoImportSetAllReferencesIndexVT(PSZ pszLineReferences)
{
USHORT	usIndex = 0;
PCHAR	pchTab;
PSZ		pszReference;
	
	pszReference = pszLineReferences;
	// on s'adapte à l'ordre des colonnes / références
	do{
		pchTab = strchr(pszLineReferences,'\x09');

		if(pchTab)
		{
			// fin de chaine pour isoler la référence
			*pchTab = 0 ;
			TelyoImportSetOneReferenceIndexVT(pszReference,usIndex++);

			pszReference = pszLineReferences = pchTab + 1;
		}

	}while(pchTab);
}

USHORT TelyoImportGetValueParameterVT(PSZ pszLineImport,
									PSZ pszIdSofTools,
									DEVIO_ID_DISCOVERY_PARAMETER usId,
									PUSHORT pusNumberOfParameters,
									DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[],
									CHAR achParametersValue[MAX_VT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur;

	// on extrait de la ligne importée
	usErreur = TelyoImportGetValueVT(pszLineImport,pszIdSofTools,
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


USHORT	TelyoRegisterIOVT(USHORT usUIVTIndex, USHORT usObjectType,	_PDEVIO_DATA psData,
						USHORT usNumberOfParameters,
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters,
						CHAR achParametersValue[MAX_VT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	if(sUIVT[usUIVTIndex].pIO == NULL)
	{
		memset(&sUIVT[usUIVTIndex].sBloc,0,sizeof(sUIVT[usUIVTIndex].sBloc));

		// première infos de cette UI, associée à un bloc "fictif" de DEVIO car il n'y a pas de BLOCS Pour VISOGYR
		// on concerve cela par analogie avec SOFTOOLS IMPORT et possibilité future de trier les infos..

		// NE PAS RASSEMBLER LES case 
		// car il y a 1 indice de bloc par type

		if( bOneBloc == TRUE )
		{
			switch(usUIVTIndex)
			{
				case VT_UI_TOR:	
				case VT_UI_INTEGER:
				case VT_UI_REEL:
				case VT_UI_STR:
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeader.aucName, VT_DEFAULT_MEASURE_ALARM );
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeaderIO.aucAddress, VT_DEFAULT_MEASURE_ALARM );
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.ulPeriodicity = 0; // période de 1s par défaut
					break;
				default:
					break;
			}
		}
		else
		{

			switch(usUIVTIndex)
			{
				case VT_UI_TOR:	
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeader.aucName, VT_DEFAULT_ALARMS );
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeaderIO.aucAddress, VT_DEFAULT_ALARMS );
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.ulPeriodicity = 0; // période de 1s par défaut
					break;

				case VT_UI_INTEGER:
				case VT_UI_REEL:
				case VT_UI_STR:
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeader.aucName, VT_DEFAULT_MEASURES );
					strcpy( sUIVT[usUIVTIndex].sBloc.sHeaderIO.aucAddress, VT_DEFAULT_MEASURES );
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
					sUIVT[usUIVTIndex].sBloc.sHeaderIO.ulPeriodicity = 0; // période de 1s par défaut
					break;
				default:
					break;
			}
		}

		// on alloue  pour un ensemble d'IO
		sUIVT[usUIVTIndex].pIO = (PIO_DISCOVERY)DevIOMemAlloc(sizeof(IO_DISCOVERY) * MAX_IO_ALLOC);

		if(sUIVT[usUIVTIndex].pIO == NULL)
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
		{
			sUIVT[usUIVTIndex].usMaxIOAlloc = MAX_IO_ALLOC ;
		}
	}

	if(!usErreur)
	{
		// on associe l'IO au bloc...
		if(sUIVT[usUIVTIndex].usMaxIOAlloc <= sUIVT[usUIVTIndex].sBloc.usNumberOfObjects)
		{
			PIO_DISCOVERY pOldIO = sUIVT[usUIVTIndex].pIO;
			sUIVT[usUIVTIndex].pIO = (PIO_DISCOVERY)DevIOMemReAlloc(sUIVT[usUIVTIndex].pIO,
					sizeof(IO_DISCOVERY) * (sUIVT[usUIVTIndex].usMaxIOAlloc + MAX_IO_ALLOC));

			if(sUIVT[usUIVTIndex].pIO == NULL)
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
			else
			{
				sUIVT[usUIVTIndex].usMaxIOAlloc = sUIVT[usUIVTIndex].usMaxIOAlloc + MAX_IO_ALLOC ;
				// Si le pointeur d'allocation a changé
				if ( pOldIO != sUIVT[usUIVTIndex].pIO )
				{
					INT j = 0;
					// Il faut refaire tous les liens
					for (DEVIO_OBJECT_NUMBER i = 0; i < sUIVT[usUIVTIndex].sBloc.usNumberOfObjects; ++i )
					{
						for ( j = 0; j < sUIVT[usUIVTIndex].pIO[ i ].usNumberOfParameters; ++j )
						{
							sUIVT[usUIVTIndex].pIO[ i ].asParameters[ j ].pszValue = 
									&sUIVT[usUIVTIndex].pIO[ i ].achParametersValue[ j ][0];
						}
					}
				}
			}
		}

		if(!usErreur)
		{
			// mémo de l'IO
			sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].usObjectType = usObjectType;
			memcpy(&sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].sData,
					psData,sizeof(_DEVIO_DATA));					

			// mémo des paramètres associés
			if(usNumberOfParameters)
			{
				memcpy(&sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].asParameters,
						asParameters,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS) * usNumberOfParameters);					
				memcpy(&sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].achParametersValue,
						achParametersValue,
						usNumberOfParameters * (MAX_SIZE_PARAMETERS_VALUE+1));		
				
				for(usCmp = 0 ; usCmp < usNumberOfParameters ; usCmp++)
				{
					// il faut repointer sur les valeurs
					sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].asParameters[usCmp].pszValue = 
							sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].achParametersValue[usCmp];
				}
			}
			
			sUIVT[usUIVTIndex].pIO[sUIVT[usUIVTIndex].sBloc.usNumberOfObjects].usNumberOfParameters = usNumberOfParameters;
			// un IO en plus dans ce bloc
			sUIVT[usUIVTIndex].sBloc.usNumberOfObjects += 1;
		}
	}
	
return(usErreur);
}

USHORT TelyoImportIOVT(PSZ pszLineImport, BOOL bNumAdr)
{
USHORT usErreur = DEVIO_OK;
USHORT usUIVT;
CHAR achIOAddress[DEVIO_LEN_ADDRESS+1];
CHAR achIOType[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOFormat[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOMinPhys[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOMaxPhys[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOCoefficient[MAX_SIZE_PARAMETERS_VALUE+1];
_DEVIO_DATA sData;
USHORT usNumberOfParameters = 0 ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_VT_REFERENCES];
CHAR achParametersValue[MAX_VT_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
USHORT usObjectType;

	memset(&sData,0,sizeof(sData));

	// infos communes à tous les types d'E/S
	TelyoImportGetValueVT(pszLineImport, VT_IO_ADDRESS, achIOAddress);
	TelyoImportGetValueVT(pszLineImport, VT_IO_TYPE, achIOType);
	TelyoImportGetValueVT(pszLineImport, VT_IO_FORMAT, achIOFormat);
	
	// lire la description
	TelyoImportGetValueParameterVT(pszLineImport, VT_IO_NAME, DEVIO_ID_PARAMETER_DESCRIPTION,
			&usNumberOfParameters, asParameters, achParametersValue);
	// on crée le nom à partir du libellé lu..
	sData.sHeader.usStatus = TelyoSetNameIOPCText( sData.sHeader.aucName, achParametersValue[usNumberOfParameters-1] );

	// formatter l'adresse attendue par l'interface DEVIO PC TEXT..
	// combinatoire entre type et format

	if (bNumAdr)
	{
		strcpy( sData.sHeaderIO.aucAddress, achIOAddress );
	}
	else
	{
		// le nom lu devient l'adresse de la donnee
		strcpy( sData.sHeaderIO.aucAddress, achParametersValue[usNumberOfParameters-1] );
		// on conserve l'adresse dans le champ parametres (ca servira peut etre)
		strcpy( sData.sHeaderIO.aucParameters, achIOAddress );
	}

	sData.sHeaderIO.usIOType = DEVIO_INPUT;

	if( strcmp( achIOFormat, VT_TYPE_BOOL ) == 0 )
		usObjectType = DEVIO_DATA_BOOL;
	else if( strcmp( achIOFormat, VT_TYPE_CHAR ) == 0 )
		usObjectType = DEVIO_DATA_CHAR;
	else if( strcmp( achIOFormat, VT_TYPE_INT8 ) == 0 )
		usObjectType = DEVIO_DATA_CHAR;
	else if( strcmp( achIOFormat, VT_TYPE_UINT8 ) == 0 )
		usObjectType = DEVIO_DATA_UCHAR;
	else if( strcmp( achIOFormat, VT_TYPE_INT16 ) == 0 )
		usObjectType = DEVIO_DATA_SHORT;
	else if( strcmp( achIOFormat, VT_TYPE_UINT16 ) == 0 )
		usObjectType = DEVIO_DATA_USHORT;
	else if( strcmp( achIOFormat, VT_TYPE_INT32 ) == 0 )
		usObjectType = DEVIO_DATA_INT;
	else if( strcmp( achIOFormat, VT_TYPE_UINT32 ) == 0 )
		usObjectType = DEVIO_DATA_UINT;
	else if( strcmp( achIOFormat, VT_TYPE_FLOAT32 ) == 0 )
		usObjectType = DEVIO_DATA_FLOAT;
	else if( strcmp( achIOFormat, VT_TYPE_FLOAT64 ) == 0 )
		usObjectType = DEVIO_DATA_DOUBLE;
	else if( strcmp( achIOFormat, VT_TYPE_STRING ) == 0 )
		usObjectType = DEVIO_DATA_STRING;
	else
		usErreur = DEVIO_BAD_CONFIG;


	if( !usErreur )
	{
		switch( usObjectType )
		{
		case DEVIO_DATA_BOOL:
			usUIVT = VT_UI_TOR;
			// paramètres propres à ce type
			TelyoImportGetValueParameterVT( pszLineImport, VT_IO_STATE_0, DEVIO_ID_PARAMETER_LOW_STATE,
				&usNumberOfParameters, asParameters, achParametersValue );
			TelyoImportGetValueParameterVT( pszLineImport, VT_IO_STATE_1, DEVIO_ID_PARAMETER_HIGHT_STATE,
				&usNumberOfParameters, asParameters, achParametersValue );
			TelyoImportGetValueParameterVT( pszLineImport, VT_IO_NORMAL_STATE, DEVIO_ID_PARAMETER_NORMAL_STATE,
				&usNumberOfParameters, asParameters, achParametersValue );
			break;

		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			if(( usObjectType == DEVIO_DATA_FLOAT ) || ( usObjectType == DEVIO_DATA_DOUBLE ))
				usUIVT = VT_UI_REEL;
			else
				usUIVT = VT_UI_INTEGER;

			TelyoImportGetValueParameterVT( pszLineImport, VT_IO_UNIT, DEVIO_ID_PARAMETER_UNIT,
				&usNumberOfParameters, asParameters, achParametersValue );

			achIOMinPhys[0] = 0;
			achIOMaxPhys[0] = 0;
			TelyoImportGetValueVT(pszLineImport, VT_IO_MINIMUM_PHYS, achIOMinPhys);
			TelyoImportGetValueVT(pszLineImport, VT_IO_MAXIMUM_PHYS, achIOMaxPhys);
			if (achIOMinPhys[0] != 0 && achIOMaxPhys[0] != 0)
			{
				TelyoImportGetValueParameterVT( pszLineImport, VT_IO_MINIMUM_PHYS, DEVIO_ID_PARAMETER_MINIMUM_PHYS,
					&usNumberOfParameters, asParameters, achParametersValue );
				TelyoImportGetValueParameterVT( pszLineImport, VT_IO_MAXIMUM_PHYS, DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
					&usNumberOfParameters, asParameters, achParametersValue );
			}

			// évolution mise à l'échelle en prévision
			achIOCoefficient[0] = 0;
			TelyoImportGetValueVT(pszLineImport, VT_IO_COEFFICIENT_A, achIOCoefficient);
			if (achIOCoefficient[0] != 0)
			{
				TelyoImportGetValueParameterVT( pszLineImport, VT_IO_COEFFICIENT_A, DEVIO_ID_PARAMETER_COEFFICIENT,
					&usNumberOfParameters, asParameters, achParametersValue );
			}
			break;

		case DEVIO_DATA_STRING:
			usUIVT = VT_UI_STR;
			sData.sElectricalValue.sBuffer.usLength = 0;
			sData.sElectricalValue.sBuffer.usLengthMax = 512;
			sData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			break;

		default:
			usErreur = DEVIO_BAD_CONFIG;
		}
	}

	// on mémorise la données et ses paramètres en créant le bloc associé si pas déjà fait..
	if(!usErreur)
	{
		TelyoRegisterIOVT(usUIVT,usObjectType,&sData,usNumberOfParameters,asParameters,achParametersValue);

		// retourne l'erreur eventuelle sur le nom (taille)
		usErreur = sData.sHeader.usStatus;
	}

return(usErreur);
}

VOID TelyoImportOneDefaultIOVT(USHORT usUIVT,PCHAR aucName,USHORT usObjectType,USHORT usIOType,
							 PSZ pszAddress)
{
_DEVIO_DATA sData;

	memset(&sData,0,sizeof(sData));
	strcpy(sData.sHeader.aucName,aucName);
	strcpy(sData.sHeaderIO.aucAddress,pszAddress);
	sData.sHeaderIO.usIOType = usIOType;

	TelyoRegisterIOVT(usUIVT,usObjectType,&sData,0,NULL,NULL);
}

VOID TelyoImportAllDefaultIOVT(VOID)
{
	// pas d'E/S par défaut dans un équipement PC TEXT
}

VOID TelyoFlushIO2HistoVT( PTELYO_XML_DEVICE_REQUEST psDevice, PSZ pszAddress, USHORT usStartUI, USHORT usStopUI )
{
USHORT usCmpUI, usCmpIO;
USHORT usErreur;
_DEVIO_HISTORICAL_DATA	sHisto;
_DEVIO_HISTORICAL_LINK	sHistoLink;

	memset( &sHisto, 0, sizeof( sHisto ));
	memset( &sHistoLink, 0, sizeof( sHistoLink ));

	// on crée l'historique 
	strcpy( sHisto.sHeaderIO.aucAddress, pszAddress );
	sprintf( sHisto.sHeader.aucName, "%s", pszAddress );

	// tous les histo ont pour parametre alarme pour etre remontes sur appel entrant
	strcpy( sHisto.sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS );

	usErreur = DevIODiscoveryObject(
				(HANDLE)(psDevice), // Handle du contexte de découverte
				psDevice->achInterfaceEquipment,
				DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
				DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				0, // pas de paramètres
				NULL, // paramètres suplémentaire associé à l'objet.
				DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	if( !usErreur )
	{
		for( usCmpUI = usStartUI ; usCmpUI < usStopUI; usCmpUI++ )
		{
			// pour toute les UI possibles de l'équipement
			if( sUIVT[usCmpUI].pIO )
			{
				// par défaut, on met toutes les infos dans l'histo..
				
				for( usCmpIO = 0 ; usCmpIO <  sUIVT[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++ )
				{
					// les historiques sont associés aux donnéestemps réels
					sHistoLink.bLongName = FALSE ; // on travaille en lien par NOM LONG
					sHistoLink.hData = NULL;
					

					strcpy( sHistoLink.aucBlocAddress,  sUIVT[usCmpUI].sBloc.sHeaderIO.aucAddress );
					// l'adresse dans l'histo, c'est le mnemo
					strcpy( sHistoLink.aucDataAddress, sUIVT[usCmpUI].pIO[usCmpIO].sData.sHeaderIO.aucAddress );
					strcpy( sHistoLink.aucLinkAddress,sHistoLink.aucDataAddress);
					usErreur = DevIODiscoveryObject(
								(HANDLE)(psDevice), // Handle du contexte de découverte
								psDevice->achInterfaceEquipment,
								DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
								DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								&sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								sUIVT[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							    sUIVT[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
								DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

					if( !usErreur )
					{
						usErreur = DevIODiscoveryObject(
									(HANDLE)(psDevice), // Handle du contexte de découverte
									psDevice->achInterfaceEquipment,
									DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									&sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									sUIVT[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							        sUIVT[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
									DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
					}
				}

				// libérer les IO prisonniés...
				DevIOMemFree( (PCHAR)sUIVT[usCmpUI].pIO );
				sUIVT[usCmpUI].sBloc.usNumberOfObjects = 0 ;
				sUIVT[usCmpUI].pIO = NULL ;
			}
		}

		usErreur = DevIODiscoveryObject(
					(HANDLE)(psDevice), // Handle du contexte de découverte
					psDevice->achInterfaceEquipment,
					DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
					DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
					&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
					0, // pas de paramètres
					NULL, // paramètres suplémentaire associé à l'objet.
					DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	}
}


VOID TelyoFlushIO2BlocVT( PTELYO_XML_DEVICE_REQUEST psDevice, USHORT usStartUI, USHORT usStopUI )
{
USHORT usCmpUI, usCmpIO;
USHORT usErreur;
BOOL bBloc = FALSE;

	for(usCmpUI = usStartUI ; usCmpUI < usStopUI; usCmpUI++)
	{
		// pour toute les UI possibles de l'équipement
		if(sUIVT[usCmpUI].pIO)
		{
			// il y a des IO pour cette UI
			// si bloc pas encore cree
			if( !bBloc )
			{
				// on débute le bloc dans le fichier XML résultat d'import 
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sUIVT[usCmpUI].sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   0, // pas de paramètres
								   NULL, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
				bBloc = TRUE;
			}

			if(!usErreur)
			{
				for(usCmpIO = 0 ; usCmpIO < sUIVT[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++)
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							   sUIVT[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sUIVT[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   sUIVT[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							   sUIVT[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
							   sUIVT[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus ,DEVIO_NO_FLAG); // status OK ou non de la découverte..

					if(!usErreur)
					{
						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							   psDevice->achInterfaceEquipment,
							   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
							   sUIVT[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   &sUIVT[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   sUIVT[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
							   sUIVT[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
							   sUIVT[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
					}
				}

			}
		}
	}

	// fermer le bloc
	if( bBloc )
	{
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
					   psDevice->achInterfaceEquipment,
					   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
					   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
					   &sUIVT[usCmpUI].sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
					   0, // pas de paramètres
					   NULL, // paramètres suplémentaire associé à l'objet.
					   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}

}

VOID TelyoFlushIOVT( PTELYO_XML_DEVICE_REQUEST psDevice )
{

	if( bOneBloc == TRUE )
	{
		TelyoFlushIO2BlocVT( psDevice, VT_UI_TOR, MAX_VT_UI );
		TelyoFlushIO2HistoVT( psDevice, VT_HISTO_MEASURES, VT_UI_TOR, MAX_VT_UI );
	}
	else
	{
		TelyoFlushIO2BlocVT( psDevice, VT_UI_TOR, VT_UI_TOR + 1 );
		TelyoFlushIO2BlocVT( psDevice, VT_UI_INTEGER, MAX_VT_UI );

		TelyoFlushIO2HistoVT( psDevice, VT_HISTO_ALARMES, VT_UI_TOR, VT_UI_TOR + 1 );
		TelyoFlushIO2HistoVT( psDevice, VT_HISTO_MEASURES, VT_UI_INTEGER, MAX_VT_UI );
	}
}

/* Exemple de fichier d'export VT

Numéro	Libellé	Type de valeur	Format	Indicateur d'historisation	Unité	Mini valeur physique	Maxi valeur physique	Suffixe état 0	Suffixe état 1	Valeur état normal
01	CHA1 BRULEUR  GAZ COMPT	2	3	1	m3					
02	CHA1 BRULEUR  GAZ DEFAUT	1	1	1				Normal	Defaut	0
03	CHA1 BRULEUR  GAZ DETECTION  GAZ	1	1	1				Normal	Defaut	0
...
*/
USHORT TelyoStartVTEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_PDEVIO_EQUIPMENT psDevioEquipment,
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
		BOOL bNumAdr = FALSE;

		// on lit la ligne des références
		pszLine = fgets(achBuffer,MAX_SIZE_LINE_FILE_IMPORT,hFileImport);

		if(pszLine)
		{
			// on vérifie que la ligne est une ligne attendue
			if(strstr(pszLine,"Numéro") && strstr(pszLine,"Indicateur d'historisation") 
				&& strstr(pszLine,"Valeur état normal"))
			{
				// on va mémoriser les numéros des colonnes des attributs
				TelyoImportSetAllReferencesIndexVT(pszLine);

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
					
								// on vidange les E/S découvertes, organisées par BLOCS..
								if( strstr((PSZ) psDevioEquipment->aucParameters, "-NUMADR") )
									bNumAdr = TRUE;


								if( strstr((PSZ) psDevioEquipment->aucParameters, "-1BLOC") )
									bOneBloc = TRUE;

								// on crée l'adresse attendue par le merveilleux produit DEVIO
								// de la sympathique société TECHNILOG
								sprintf(psDevioEquipment->aucAddress,"%s",psDevioEquipment->aucAddress);

								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													   psDevice->achInterfaceEquipment,
													   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													   psDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													   0, // pas de paramètres
													   NULL, // paramètres suplémentaire associé à l'objet.
													   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
									
								// on crée les Blocs et les IO définis par défaut pour 
								// un équipement de type PC TEXTE, non trouvés dans le fichier mais utiles 
								// à l'interface PC TEXTE de DevI/O
								TelyoImportAllDefaultIOVT();
							}

							// On mémorise les E/S en les triant par blocs attendus par l'interface
							// PC TEXT.
							usErreur = TelyoImportIOVT(achBuffer, bNumAdr);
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
							psDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							0, // pas de paramètres
							NULL, // paramètres suplémentaire associé à l'objet.
							usErreur,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
	else
	{
		// on vidange les E/S découvertes, organisées par BLOCS..
		TelyoFlushIOVT(psDevice);
	}

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						psDevice->achInterfaceEquipment,
						DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						psDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						DEVIO_OK,
						NULL, // paramètres suplémentaire associé à l'objet.
						usErreur,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	// fermeture final du résultat de l'import..
	DevIODiscoveryStop(psDevice,*psDevioEquipment,usErreur);

	if(hFileImport)
		fclose(hFileImport);

return(usErreur);
}

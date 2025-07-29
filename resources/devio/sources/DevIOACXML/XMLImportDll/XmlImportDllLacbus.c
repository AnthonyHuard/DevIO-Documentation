#pragma warning(disable: 4091) 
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

#define MAX_SIZE_LINE_FILE_IMPORT	1024

#define IO_DIGIT	"0"
#define IO_ANA		"1"

#define LACBUS_RTU_NAME			"60001"
#define LACBUS_RTU_ADDRESS		"60002"
#define LACBUS_IO_NAME			"60101"
#define LACBUS_IO_ADDRESS		"60102"
#define LACBUS_IO_TYPE1			"60103"
#define LACBUS_IO_FORMAT		"60104"
#define LACBUS_IO_TYPE2			"60105"
#define LACBUS_IO_UNIT			"60106"
#define LACBUS_IO_STATE_0		"60107"
#define LACBUS_IO_STATE_1		"60108"
#define LACBUS_IO_CONVERT		"60109"
#define LACBUS_IO_MIN_ELEC		"60110"
#define LACBUS_IO_MAX_ELEC		"60111"
#define LACBUS_IO_MIN_PHYS		"60112"
#define LACBUS_IO_MAX_PHYS		"60113"
#define LACBUS_IO_FACTEUR		"60114"
#define LACBUS_IO_HISTO			"60117"
#define LACBUS_IO_ALARM			"60118"
#define LACBUS_RTU_PROTOCOL		"60119"
#define LACBUS_RTU_TYPE_EQ		"60120"

#define MAX_LACBUS_REFERENCES	20

typedef struct _LACBUSReference{
	CHAR	achReference[MAX_SIZE_NAME_REFERENCE+1];
	USHORT	usRangeNumber;
}LACBUS_REFERENCE;

// cette structure mémorise le numéro des colonnes de chaque références d'attribut
// si besoin été dans le futur, les colonnes pourraient être réafectées dynamiquement suite
// à l'analyse de la première ligne du fichier.

LACBUS_REFERENCE sLACBUSReferences[MAX_LACBUS_REFERENCES] = {
	{LACBUS_RTU_NAME,0},		
	{LACBUS_RTU_ADDRESS,1},			
	{LACBUS_IO_NAME,2},		
	{LACBUS_IO_ADDRESS,3},		
	{LACBUS_IO_TYPE1,4},		
	{LACBUS_IO_FORMAT,5},			
	{LACBUS_IO_TYPE2,6},	
	{LACBUS_IO_UNIT,7},	
	{LACBUS_IO_STATE_0,8},
	{LACBUS_IO_STATE_1,9},	
	{LACBUS_IO_CONVERT,10},		
	{LACBUS_IO_MIN_ELEC,11},		
	{LACBUS_IO_MAX_ELEC,12},		
	{LACBUS_IO_MIN_PHYS,13},			
	{LACBUS_IO_MAX_PHYS,14},
	{LACBUS_IO_FACTEUR,15},
	{LACBUS_IO_HISTO,16},
	{LACBUS_IO_ALARM,17},
	{LACBUS_RTU_PROTOCOL,18},
	{LACBUS_RTU_TYPE_EQ,19},
	};	

#define MAX_IO_ALLOC	100 // on alloue par paquet de 100 les IO d'un bloc.

enum e_LACBUS_BLOC_INDEX{
	LACBUS_UI_I,
	LACBUS_UI_H,//Ordre important
	LACBUS_TC,
	LACBUS_INFO_PL,
	LACBUS_INFO_SMS,
	FR1000_REALTIME,
	FR1000_HISTO,
	FR1000_DEVICE,
	MAX_LACBUS_UI
};

typedef struct s_IO_Discovery{
	USHORT			usObjectType;
	_DEVIO_DATA		sData;
	ULONG ulInfoFlag;
	USHORT usNumberOfParameters;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_LACBUS_REFERENCES];
	CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
}IO_DISCOVERY,*PIO_DISCOVERY;

typedef struct s_UI_Discovery{
	USHORT usMaxIOAlloc;
	_DEVIO_BLOC		sBloc; 
	PIO_DISCOVERY	pIO;
}UI_DISCOVERY,*PUI_DISCOVERY;

UI_DISCOVERY sUI[MAX_LACBUS_UI];

BOOL bIhdc, bDiscoverTC, bSMS, bFR1000,bBlockDevicePeriodic;
#define NOM_HISTO "Histo"
#define ADR_HISTO "UI_H"
#define NOM_BILAN "Bilan"
#define ADR_BILAN "UI_B"

USHORT SetNameIOLACBUS( PUCHAR pucName, PCHAR pchDescription )
{
USHORT usCmp,i;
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

	for(i=0,usCmp=0; i<len2; ++i)
	{
		CHAR c = pchDescription[i];
		if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			pucName[usCmp++] = 'e';
		}
		else if(c == 'à' || c == 'â' || c == 'ä')
		{
			pucName[usCmp++] = 'a';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			pucName[usCmp++] = 'u';
		}
		else if(c == 'ç')
		{
			pucName[usCmp++] = 'c';
		}
		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			pucName[usCmp++] = c;
		}
		else
		{
			if(usCmp != 0)
			{
				if(pucName[usCmp-1] != '_')
					pucName[usCmp++] = '_';
			}
			else
				pucName[usCmp++] = '_';
		}
	}
	i= (USHORT)(strlen( pucName ));
	while (i>1 && pucName[i-1] == '_')
		pucName[i-1] = '\0';

return DEVIO_OK;
}

USHORT ImportGetValueLACBUS(CHAR achBuffer[],PSZ pszLookFor, CHAR achValue[])
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
USHORT usIndex = DEVIO_UNSIGNIFIANT_S;
PCHAR	pchTab;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_LACBUS_REFERENCES ; usCmp++)
	{
		if(_stricmp(sLACBUSReferences[usCmp].achReference,pszLookFor) == 0 )
		{
			// on trouve le numéro de colonne
			usIndex = sLACBUSReferences[usCmp].usRangeNumber;
	
			while(usIndex)
			{
				pchTab = strchr(achBuffer,'\t'); //!!! ATTENTION : caractère TAB entre les ' '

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
				*pchTab = '\t';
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

VOID ImportSetOneReferenceIndexLACBUS(PSZ pszReference,USHORT usIndex)
{
USHORT usCmp;

	// mettre à jour le numéro de colonne de la référence trouvée en première ligne du fichier
	for(usCmp = 0 ; usCmp < MAX_LACBUS_REFERENCES ; usCmp++)
	{
		if(_stricmp(sLACBUSReferences[usCmp].achReference,pszReference) == 0 )
		{
			sLACBUSReferences[usCmp].usRangeNumber = usIndex;
			break;
		}
	}
}

VOID ImportSetAllReferencesIndexLACBUS(PSZ pszLineReferences)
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
			ImportSetOneReferenceIndexLACBUS(pszReference,usIndex++);

			pszReference = pszLineReferences = pchTab + 1;
		}

	}while(pchTab);
}

USHORT ImportGetValueLACBUSParameter(PSZ pszLineImport,
									PSZ pszIdSofTools,
									DEVIO_ID_DISCOVERY_PARAMETER usId,
									PUSHORT pusNumberOfParameters,
									DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[],
									CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1])
{
USHORT usErreur;
	
	// on extrait de la ligne importée
	usErreur = ImportGetValueLACBUS(pszLineImport, pszIdSofTools, achParametersValue[*pusNumberOfParameters]);

	if(!usErreur)
	{/*
		if( strcmp(pszIdSofTools, LACBUS_IO_NAME)==0 )
		{
			strcpy(nomTmp,achParametersValue[*pusNumberOfParameters]);
			memset(achParametersValue[*pusNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			SetNameIOLACBUS(achParametersValue[*pusNumberOfParameters], nomTmp);
		}*/

		// on crée un paramètre pour l'autodécouverte, au sens DEVIO
		asParameters[*pusNumberOfParameters].usID = usId;
		asParameters[*pusNumberOfParameters].pszValue = achParametersValue[*pusNumberOfParameters];
		*pusNumberOfParameters += 1 ;
	}
	
return(usErreur);
}

USHORT	RegisterIOLACBUS(USHORT idUI, USHORT usObjectType, _PDEVIO_DATA psData, USHORT usNumberOfParameters,
					PDEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters,
					CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1],ULONG ulInfoFlag)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
//int idUI=0;

	//Pour tous les blocs
	if( sUI[ idUI ].pIO == NULL )
	{
		memset(&sUI[idUI].sBloc, 0, sizeof(sUI[idUI].sBloc));
		switch( idUI )
		{
		case LACBUS_UI_I:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"UI_I");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"UI_I");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			if ( !bSMS )
			{
				sUI[idUI].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
				strcpy(sUI[idUI].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			}
			break;

		case LACBUS_UI_H:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"UI_H");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"UI_H");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
			break;

		case LACBUS_TC:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"TC");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"TC");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
			break;

		case LACBUS_INFO_PL:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"Infos_PL");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"Infos_PL");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
			break;
			
		case LACBUS_INFO_SMS:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"INFO");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"INFO");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
			break;
		case FR1000_REALTIME:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"INFO");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"BLOC_REALTIME");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			break;
		case FR1000_HISTO:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"INFO");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"BLOC_HISTO");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
			break;
		case FR1000_DEVICE:
			//strcpy(sUI[idUI].sBloc.sHeader.aucName,"INFO");
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucAddress,"BLOC_DEVICE");
			sUI[idUI].sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			strcpy(sUI[idUI].sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			if(bBlockDevicePeriodic)
				sUI[idUI].sBloc.sHeaderIO.ulPeriodicity = 1000 ; // période de 1s par défaut
			break;

		default:
			break;
		}
		// on alloue  pour un ensemble d'IO
		sUI[idUI].pIO = (PIO_DISCOVERY)DevIOMemAlloc(sizeof(IO_DISCOVERY) * MAX_IO_ALLOC);
		if(sUI[idUI].pIO == NULL)
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
		{
			sUI[idUI].usMaxIOAlloc = MAX_IO_ALLOC;
		}
	}

	if(!usErreur)
	{
		//Realloc au cas où
		if(sUI[idUI].usMaxIOAlloc <= sUI[idUI].sBloc.usNumberOfObjects)
		{
			PIO_DISCOVERY pOldIO = sUI[idUI].pIO;
			sUI[idUI].pIO = (PIO_DISCOVERY) DevIOMemReAlloc( sUI[idUI].pIO, sizeof(IO_DISCOVERY) * (sUI[idUI].usMaxIOAlloc+MAX_IO_ALLOC) );

			if(sUI[idUI].pIO == NULL)
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
			else
			{
				sUI[idUI].usMaxIOAlloc = sUI[idUI].usMaxIOAlloc+MAX_IO_ALLOC;
				// Si le pointeur d'allocation a changé
				if ( pOldIO != sUI[idUI].pIO )
				{
					INT j = 0;
					// Il faut refaire tous les liens
					for (DEVIO_OBJECT_NUMBER i = 0; i < sUI[idUI].sBloc.usNumberOfObjects; ++i )
					{
						for ( j = 0; j < sUI[idUI].pIO[ i ].usNumberOfParameters; ++j )
						{
							sUI[idUI].pIO[ i ].asParameters[ j ].pszValue = &sUI[idUI].pIO[ i ].achParametersValue[ j ][0];
						}
					}
				}
			}
		}

		// on associe l'IO au bloc
		if(!usErreur)
		{
			// mémo de l'IO
			sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].usObjectType = usObjectType;
			sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].ulInfoFlag   = ulInfoFlag;
			memcpy( &sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].sData, psData,sizeof(_DEVIO_DATA) );

			// mémo des paramètres associés
			if(usNumberOfParameters)
			{
				memcpy( &sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].asParameters, 
						asParameters,
						sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS) * usNumberOfParameters);

				memcpy( &sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].achParametersValue,
						achParametersValue,
						usNumberOfParameters * (MAX_SIZE_PARAMETERS_VALUE+1));
				
				for(usCmp = 0 ; usCmp < usNumberOfParameters ; usCmp++)
				{
					// il faut repointer sur les valeurs
					sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].asParameters[usCmp].pszValue = 
							sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].achParametersValue[usCmp];
				}
			}
			
			sUI[idUI].pIO[sUI[idUI].sBloc.usNumberOfObjects].usNumberOfParameters = usNumberOfParameters;
			// un IO en plus dans ce bloc
			sUI[idUI].sBloc.usNumberOfObjects += 1;
		}
	}

return(usErreur);
}

USHORT ImportIOLACBUS(PSZ pszLineImport)
{
USHORT usErreur = DEVIO_OK;
USHORT usErreurIOType2 = DEVIO_OK;
USHORT usUI;
_DEVIO_DATA sData;

CHAR achIOAddress[DEVIO_LEN_ADDRESS+1];
CHAR achIOFormat[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOType1[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOType2[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOConvert[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achRTUProtocol[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achRTUType[MAX_SIZE_PARAMETERS_VALUE+1];
CHAR achIOAlarm[MAX_SIZE_PARAMETERS_VALUE+1];

CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
USHORT usNumberOfParameters = 0 ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[MAX_LACBUS_REFERENCES];
USHORT usObjectType;
USHORT i;
BOOL ok;
size_t len;
CHAR nomTmp[MAX_SIZE_PARAMETERS_VALUE+1];

	memset(&sData,0,sizeof(sData));

	usUI = MAX_LACBUS_UI;

	// infos communes à tous les types d'E/S
	usErreur = ImportGetValueLACBUS(pszLineImport, LACBUS_IO_ADDRESS, achIOAddress);
	if(!usErreur)
		usErreur = ImportGetValueLACBUS(pszLineImport, LACBUS_IO_FORMAT, achIOFormat);
	if(!usErreur)
		usErreur=ImportGetValueLACBUS(pszLineImport, LACBUS_IO_TYPE1, achIOType1);
	if(!usErreur)
		usErreur=ImportGetValueLACBUS(pszLineImport, LACBUS_RTU_PROTOCOL, achRTUProtocol);
	if(!usErreur)
		usErreur=ImportGetValueLACBUS(pszLineImport, LACBUS_RTU_TYPE_EQ, achRTUType);
	if(!usErreur)
		usErreur=ImportGetValueLACBUS(pszLineImport, LACBUS_IO_ALARM, achIOAlarm);

	if(!usErreur)
		usErreurIOType2=ImportGetValueLACBUS(pszLineImport,LACBUS_IO_TYPE2,achIOType2);

	if (strcmp(achRTUType, "5") == 0 || strcmp(achRTUType, "20") == 0)
		bSMS = FALSE;

	if(!usErreur)
	{
		// formatter l'adresse attendue par l'interface DEVIO LACBUS ou SMS
		// combinatoire entre type et format
		if( (_stricmp(achIOFormat, IO_DIGIT) == 0) )
		{
			sprintf(sData.sHeaderIO.aucAddress,"D%s", strcmp(achIOType1,"0") == 0 ? "I" : "O" );
			usObjectType = DEVIO_DATA_BOOL;

			ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_STATE_0, DEVIO_ID_PARAMETER_LOW_STATE,
									&usNumberOfParameters, asParameters, achParametersValue);
			ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_STATE_1, DEVIO_ID_PARAMETER_HIGHT_STATE,
									&usNumberOfParameters, asParameters, achParametersValue);
		}
		else if( (_stricmp(achIOFormat, IO_ANA) == 0) )
		{
			sprintf(sData.sHeaderIO.aucAddress,"A%s", strcmp(achIOType1,"0") == 0 ? "I" : "O" );
			usObjectType = DEVIO_DATA_DOUBLE;

			usErreur=ImportGetValueLACBUS(pszLineImport,LACBUS_IO_CONVERT,achIOConvert);
			if(!usErreur)
			{
				ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_UNIT, DEVIO_ID_PARAMETER_UNIT,
											&usNumberOfParameters, asParameters, achParametersValue);
				if( (_stricmp(achIOConvert, "1") == 0) )
				{
					usErreur=ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_MIN_ELEC, DEVIO_ID_PARAMETER_MINIMUM_ELEC,
												&usNumberOfParameters,asParameters,achParametersValue);
					if(!usErreur)
						usErreur=ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_MAX_ELEC, DEVIO_ID_PARAMETER_MAXIMUM_ELEC,
												&usNumberOfParameters,asParameters,achParametersValue);
					if(!usErreur)
						usErreur=ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_MIN_PHYS, DEVIO_ID_PARAMETER_MINIMUM_PHYS,
												&usNumberOfParameters,asParameters,achParametersValue);
					if(!usErreur)
						usErreur=ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_MAX_PHYS, DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
												&usNumberOfParameters, asParameters, achParametersValue);
					if(usErreur)
						return  DEVIO_BAD_PARAMETERS;
				}
				else if( (_stricmp(achIOConvert, "2") == 0) )
				{					
					asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_MINIMUM_ELEC;
					strcpy(achParametersValue[usNumberOfParameters], "0");
					asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
					usNumberOfParameters += 1 ;						

					asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_MAXIMUM_ELEC;
					strcpy(achParametersValue[usNumberOfParameters], "1");
					asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
					usNumberOfParameters += 1 ;
					
					asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_MINIMUM_PHYS;
					strcpy(achParametersValue[usNumberOfParameters], "0");
					asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
					usNumberOfParameters += 1 ;

					// on extrait de la ligne importée
					usErreur = ImportGetValueLACBUS(pszLineImport, LACBUS_IO_FACTEUR, achParametersValue[usNumberOfParameters]);
					if(usErreur)
					{
						return  DEVIO_BAD_PARAMETERS;
					}
					asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_MAXIMUM_PHYS;
					asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
					usNumberOfParameters += 1 ;
				}
			}
		}
		if( (_stricmp(achIOType1, "1") == 0) )  
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		else if( usErreurIOType2 == DEVIO_OK && _stricmp(achIOType2, "1") == 0 )
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		else
			sData.sHeaderIO.usIOType = DEVIO_INPUT;

		//adr
		strcat(sData.sHeaderIO.aucAddress, achIOAddress);

		// lire la description
		usErreur = ImportGetValueLACBUSParameter(pszLineImport, LACBUS_IO_NAME, DEVIO_ID_PARAMETER_DESCRIPTION,
												&usNumberOfParameters, asParameters, achParametersValue);
		// on crée le nom à partir du libellé lu..
		//Copie de l'info pour ts les blocs
		for ( i = 0; i < MAX_LACBUS_UI; ++i )
		{
			ULONG ulInfoFlag = DEVIO_NO_FLAG;
			ok=TRUE;
			memset(nomTmp,0,sizeof(nomTmp));
			switch(i)
			{
			case LACBUS_UI_I:
				strcpy(nomTmp, achParametersValue[usNumberOfParameters-1]);
				break;

			case LACBUS_UI_H:
				if( bIhdc )
				{
					sData.sHeaderIO.usIOType = DEVIO_INPUT;
					strcpy(nomTmp, achParametersValue[usNumberOfParameters-1]);
					len = strlen(nomTmp);
					if(len+2 +1>DEVIO_LEN_OBJECT_NAME)
						nomTmp[DEVIO_LEN_OBJECT_NAME-3]='0';				
					strcat(nomTmp,"_H");
					ulInfoFlag += DEVIO_FLAG_HISTORICAL;

					if (strcmp(achRTUProtocol, "3") == 0 && !bSMS && strcmp(achIOAlarm, "1") == 0)
					{
						ulInfoFlag += DEVIO_FLAG_ALARM;
					}
				}
				else
					ok = FALSE;
				break;

			default:
				ok = FALSE;
				break;
			}

			if( ok )
			{
				memset(sData.sHeader.aucName,0,sizeof(sData.sHeader.aucName));
				SetNameIOLACBUS(sData.sHeader.aucName, nomTmp);
				// on mémorise la données et ses paramètres en créant le bloc associé si pas déjà fait..
				if((bFR1000)&&(i==LACBUS_UI_I))
					i = FR1000_REALTIME;

				if((bFR1000)&&(i==LACBUS_UI_H))
					i = FR1000_HISTO;

				RegisterIOLACBUS(i,usObjectType,&sData,usNumberOfParameters,asParameters,achParametersValue,ulInfoFlag);

				if((bFR1000)&&(i==FR1000_REALTIME))
					i = LACBUS_UI_I;

				if((bFR1000)&&(i==FR1000_HISTO))
					i = LACBUS_UI_H;

			}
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

VOID FlushIOLACBUS(PTELYO_XML_DEVICE_REQUEST psDevice)
{
USHORT	usCmpUI, usCmpIO;
USHORT	usErreur;
_DEVIO_HISTORICAL_DATA	sHisto;
_DEVIO_HISTORICAL_LINK	sHistoLink;
_DEVIO_FILE_DATA		sFile;

	memset(&sFile,0,sizeof(sFile));
	memset(&sHisto,0,sizeof(sHisto));
	memset(&sHistoLink,0,sizeof(sHistoLink));

	// pour toute les UI possibles de l'équipement
	for ( usCmpUI = 0 ; usCmpUI < MAX_LACBUS_UI; usCmpUI++ )
	{
		if ( usCmpUI == LACBUS_TC && !bDiscoverTC )
			continue;
		if ( usCmpUI == LACBUS_INFO_PL )
			continue;

		if ( sUI[usCmpUI].pIO )
		{
			// il y a des IO pour cette UI
			// on débute le bloc dans le fichier XML résultat d'import 
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sUI[usCmpUI].sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   0, // pas de paramètres
										   NULL, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
			if(!usErreur)
			{
				for(usCmpIO = 0 ; usCmpIO < sUI[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++)
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
												   sUI[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sUI[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   sUI[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
												   sUI[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
												   sUI[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus, // status OK ou non de la découverte..
												   sUI[usCmpUI].pIO[usCmpIO].ulInfoFlag);

					if(!usErreur)
					{
						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   sUI[usCmpUI].pIO[usCmpIO].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sUI[usCmpUI].pIO[usCmpIO].sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   sUI[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
												   sUI[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
												   sUI[usCmpUI].pIO[usCmpIO].sData.sHeader.usStatus, // status OK ou non de la découverte..
												   sUI[usCmpUI].pIO[usCmpIO].ulInfoFlag);
					}
				}

				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sUI[usCmpUI].sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
			}
		}
	}

	if(bFR1000)
		usCmpUI = FR1000_HISTO; 
	else
		usCmpUI = LACBUS_UI_H;
	if(bFR1000)
	{
		strcpy(sHisto.sHeader.aucName,"HISTO_DEVICE");
		strcpy(sHisto.sHeaderIO.aucAddress,"HISTO_DEVICE");
	}
	else
	{
		strcpy(sHisto.sHeader.aucName,NOM_HISTO);
		strcpy(sHisto.sHeaderIO.aucAddress,ADR_HISTO);
		if ( !bSMS )
			strcpy(sHisto.sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS);
	}	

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
		if( usCmpUI == LACBUS_UI_H && !bIhdc )
			usCmpUI = LACBUS_UI_I;
		if( usCmpUI == FR1000_HISTO && !bIhdc )
			usCmpUI = FR1000_REALTIME;

		for(usCmpIO = 0 ; usCmpIO < sUI[usCmpUI].sBloc.usNumberOfObjects; usCmpIO++)
		{
			// les historiques sont associés aux donnéestemps réels
			sHistoLink.bLongName = FALSE ; // on travaille en lien par NOM LONG
			sHistoLink.hData = NULL;
			

			strcpy(sHistoLink.aucBlocAddress,sUI[usCmpUI].sBloc.sHeaderIO.aucAddress);//"?");
			strcpy(sHistoLink.aucDataAddress,sUI[usCmpUI].pIO[usCmpIO].sData.sHeaderIO.aucAddress);
			strcpy(sHistoLink.aucLinkAddress,sUI[usCmpUI].pIO[usCmpIO].sData.sHeaderIO.aucAddress);

			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   sUI[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
										   sUI[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK, // status OK ou non de la découverte..
										   sUI[usCmpUI].pIO[usCmpIO].ulInfoFlag);


			if(!usErreur)
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   sUI[usCmpUI].pIO[usCmpIO].usNumberOfParameters, // pas de paramètres
											   sUI[usCmpUI].pIO[usCmpIO].asParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   sUI[usCmpUI].pIO[usCmpIO].ulInfoFlag);
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

		if ( usCmpUI == LACBUS_UI_I )
			usCmpUI = LACBUS_UI_H;
		if ( usCmpUI == FR1000_REALTIME )
			usCmpUI = FR1000_HISTO;
	}

	for ( usCmpUI = 0; usCmpUI < MAX_LACBUS_UI; usCmpUI++ )
	{
		if(sUI[usCmpUI].pIO)
		{
			DevIOMemFree((PCHAR)sUI[usCmpUI].pIO);
			sUI[usCmpUI].pIO = NULL;
			sUI[usCmpUI].sBloc.usNumberOfObjects = 0 ;
		}
	}
}
static void setDataFR1000Device( USHORT usBloc, PCHAR pchName, PCHAR pchDesc, PCHAR pchAddress, USHORT usObjectType, USHORT usLength,USHORT usIOtype)
{
_DEVIO_DATA sData;
DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[MAX_LACBUS_REFERENCES];
CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];

	memset( &sData, 0, sizeof sData );
	strcpy( sData.sHeader.aucName, pchName );
	strcpy( sData.sHeaderIO.aucAddress, pchAddress );
	sData.sHeaderIO.usIOType = usIOtype;
	if ( usObjectType == DEVIO_DATA_STRING )
	{
		sData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		sData.sElectricalValue.sBuffer.usLengthMax = 2 * usLength;
	}

	asParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	asParameters[0].pszValue = achParametersValue[0];
	strcpy( (PCHAR)asParameters[0].pszValue, pchDesc );

	RegisterIOLACBUS( usBloc, usObjectType, &sData, 1, asParameters, achParametersValue, DEVIO_NO_FLAG );
}

static void setDataTC( USHORT usBloc, PCHAR pchName, PCHAR pchDesc, PCHAR pchAddress, USHORT usObjectType, USHORT usLength )
{
_DEVIO_DATA sData;
DEVIO_DISCOVERY_OTHERS_PARAMETERS asParameters[MAX_LACBUS_REFERENCES];
CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];

	memset( &sData, 0, sizeof sData );
	strcpy( sData.sHeader.aucName, pchName );
	strcpy( sData.sHeaderIO.aucAddress, pchAddress );
	sData.sHeaderIO.usIOType = DEVIO_INPUT;
	if ( usObjectType == DEVIO_DATA_STRING )
	{
		sData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		sData.sElectricalValue.sBuffer.usLengthMax = 2 * usLength;
	}

	asParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	asParameters[0].pszValue = achParametersValue[0];
	strcpy( (PCHAR)asParameters[0].pszValue, pchDesc );

	RegisterIOLACBUS( usBloc, usObjectType, &sData, 0, asParameters, achParametersValue, DEVIO_NO_FLAG );
}
static USHORT createFR1000DeviceBlock()
{	
	setDataFR1000Device(FR1000_DEVICE, "_CNX_CMD1", "_CNX_CMD1", "_CNX_CMD1", DEVIO_DATA_BOOL, 0,DEVIO_INPUT_OUTPUT);
	setDataFR1000Device(FR1000_DEVICE, "_CNX_CMD2", "_CNX_CMD2", "_CNX_CMD2", DEVIO_DATA_BOOL, 0,DEVIO_INPUT_OUTPUT);
	setDataFR1000Device(FR1000_DEVICE, "_CNX_TIME", "_CNX_TIME", "_CNX_TIME", DEVIO_DATA_USHORT, 0,DEVIO_INPUT_OUTPUT);
	setDataFR1000Device(FR1000_DEVICE, "_LastCommunicationTime", "_LastCommunicationTime", "_LastCommunicationTime", DEVIO_DATA_ULONG, 0,DEVIO_INPUT);
	setDataFR1000Device(FR1000_DEVICE, "_Default", "_Default", "_Default", DEVIO_DATA_BOOL, 0,DEVIO_INPUT);
	setDataFR1000Device(FR1000_DEVICE, "_PrimaryLinkFault", "_PrimaryLinkFault", "_PrimaryLinkFault", DEVIO_DATA_BOOL, 0,DEVIO_INPUT);
	setDataFR1000Device(FR1000_DEVICE, "_SecondaryLinkFault", "_SecondaryLinkFault", "_SecondaryLinkFault", DEVIO_DATA_BOOL, 0,DEVIO_INPUT);
	setDataFR1000Device(FR1000_DEVICE, "_UnacknowledgedAlarm", "_UnacknowledgedAlarm", "_UnacknowledgedAlarm", DEVIO_DATA_BOOL, 0,DEVIO_INPUT);
	return DEVIO_OK;
}
static USHORT createTCBlock()
{	
	if( bDiscoverTC )
	{
		setDataTC( LACBUS_TC, "NUM_PL", "NUM_PL", "NPL", DEVIO_DATA_USHORT, 0 );
		setDataTC( LACBUS_TC, "Code_ID1", "Code_ID1", "ID1", DEVIO_DATA_USHORT, 0 );
		setDataTC( LACBUS_TC, "Code_ID2", "Code_ID2", "ID2", DEVIO_DATA_USHORT, 0 );
		setDataTC( LACBUS_TC, "Abs_Param", "Abs_Param", "IS0", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "Cycle_Alarm", "Cycle_Alarm", "IS1", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "Buffer_Histo", "Buffer_Histo", "IS2", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "Cycle_Histo", "Cycle_Histo", "IS3", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "UI_Param_Exploit", "UI_Param_Exploit", "IS4", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "Exist_Alarm_N_Acq", "Exist_Alarm_N_Acq", "IS5", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "UI_Param_Config", "UI_Param_Config", "IS7", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "P_LACBUS", "P_LACBUS", "IS8", DEVIO_DATA_BOOL, 0 );
		setDataTC( LACBUS_TC, "N_Serie_PL", "N_Serie_PL", "SNPL", DEVIO_DATA_STRING, 12 );
		setDataTC( LACBUS_TC, "Version_Protocole", "Version_Protocole", "VPL", DEVIO_DATA_UCHAR, 0 );

		setDataTC( LACBUS_INFO_PL, "Parametre_Pile", "Parametre_Pile", "INFO0", DEVIO_DATA_USHORT, 0 );
	} 

	if( bSMS )
	{
		setDataTC( LACBUS_INFO_SMS, "Version", "Version", "VERS", DEVIO_DATA_USHORT, 0);
		setDataTC( LACBUS_INFO_SMS, "Constructeur", "Constructeur", "CONST", DEVIO_DATA_USHORT, 0);
		setDataTC( LACBUS_INFO_SMS, "Numero_sms", "Numero_sms", "N_SMS", DEVIO_DATA_USHORT, 0);
		setDataTC( LACBUS_INFO_SMS, "Type_pile", "Type_pile", "T_PILE", DEVIO_DATA_USHORT, 0);
		setDataTC( LACBUS_INFO_SMS, "Snpl", "Snpl", "SNPL", DEVIO_DATA_STRING, 12);
	}

	return DEVIO_OK;
}

USHORT StartLACBUSEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
USHORT usErreur = DEVIO_OK;
FILE *hFileImport;
PSZ  pszLine;
CHAR achBuffer[MAX_SIZE_LINE_FILE_IMPORT+1];
BOOL bStartEquipment = FALSE;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_LACBUS_REFERENCES];
CHAR achParametersValue[MAX_LACBUS_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
//CHAR achRtuAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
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
			if(strstr(pszLine,LACBUS_RTU_NAME) && strstr(pszLine,LACBUS_RTU_ADDRESS) && strstr(pszLine,LACBUS_IO_ADDRESS) 
				&& strstr(pszLine,LACBUS_IO_FORMAT)
				&& strstr(pszLine,LACBUS_IO_UNIT) && strstr(pszLine,LACBUS_IO_STATE_0) && strstr(pszLine,LACBUS_IO_STATE_1) 
				&& strstr(pszLine,LACBUS_IO_CONVERT) && strstr(pszLine,LACBUS_IO_MIN_ELEC) && strstr(pszLine,LACBUS_IO_MAX_ELEC) 
				&& strstr(pszLine,LACBUS_IO_MIN_PHYS) && strstr(pszLine,LACBUS_IO_MAX_PHYS) && strstr(pszLine,LACBUS_IO_FACTEUR) )
			{
				bIhdc = FALSE;
				bFR1000 = FALSE;
				bBlockDevicePeriodic = FALSE;
				bDiscoverTC = FALSE;

				// on va mémoriser les numéro des colonnes des attributs
				ImportSetAllReferencesIndexLACBUS(pszLine);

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
								ImportGetValueLACBUS(achBuffer,LACBUS_RTU_NAME,(PCHAR)asParameters[0].pszValue);

								sprintf(sDevioEquipment.aucAddress, "%s", psDevice->achProtocolAddress);//dans le XML

								// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
								usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName, DEVIO_NO_HANDLE, &sEquipmentPassport);

								//Bloc histo ?
								if ( strstr( sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) != 0 )
									bIhdc = TRUE;
								else if ( strstr( sDevioEquipment.aucParameters, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE ) != 0 )
									bIhdc = TRUE;

								if ( strstr( sEquipmentPassport.psEquipmentInterface->aucArguments, "-FR4000") != 0 )
									bFR1000 = TRUE;
								if ( strstr( sEquipmentPassport.psEquipmentInterface->aucArguments, "-FR1000") != 0 )
									bFR1000 = TRUE;

								if ( strstr( sDevioEquipment.aucParameters, "-WEBIO") != 0 )
									bBlockDevicePeriodic = TRUE;

								if ( strstr( sDevioEquipment.aucParameters, "-DTC" ) != 0 )
									bDiscoverTC = TRUE;
								if ( strcmp( psDevice->achImportTool, IMPORT_TOOL_SMS_SOFREL ) == 0 )
									bSMS = TRUE;


								if(!usErreur)
								{
									// mettre à jour l'adresse qui est issue du fichier
									strcpy(sEquipmentPassport.psEquipment->aucAddress,sDevioEquipment.aucAddress);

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
								}
							}
							// On mémorise les E/S en les triant par blocs attendus par l'interface
							// SOFBUS de DEVIO..

							usErreur = ImportIOLACBUS(achBuffer);
						}
					}

				}while(pszLine && !usErreur );
			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS;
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
		if(bFR1000)
			createFR1000DeviceBlock();
		else
		{
			if ( bDiscoverTC || bSMS)
				createTCBlock();
		}

		// on vidange les E/S découvertes, organisées par BLOCS..
		FlushIOLACBUS(psDevice);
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

#include "windows.h"
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIODnc.h"

#include "DevIOIENull.h"

VOID DevIOSimultorNotifyEquipmentStatus(PSZ pszNameEquipment,
									_DEVIO_OBJECT_HANDLE hObjectHandle,
									USHORT usStatus)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle	= hObjectHandle;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;

	sSrvStatus.bHeritage = FALSE ;

	strcpy(sSrvStatus.sObjectId.aucName,pszNameEquipment);
	
	sSrvStatus.sStatus.usEquipment = usStatus ;

	// dump écran de la requête
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_STATUS,&sSrvStatus);
	// acquittement du service 
	DevIOReqSend(sNull.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}

USHORT DevIONullSetObjectValueInt(INT iValue, PDEVIO_SRV_OBJECT psObject)
{
USHORT usErreur = DEVIO_OK;

	switch(psObject->usType)
	{
	case DEVIO_DATA_DOUBLE :
		psObject->sValue.d = (DOUBLE)iValue;
		break;
	case DEVIO_DATA_FLOAT :
		psObject->sValue.f = (FLOAT)iValue;
		break;
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
		usErreur = DEVIO_ILLEGAL ;
		break;
	default:
		// dans tous les autres cas, l'union fait la sauce... car on affect d'un seul coup tous les champs
		// qui suivant le type, retournerons la valeur.
		psObject->sValue.i = iValue ;
		break;
	}

return(usErreur);
}

USHORT DevIONullGetObjectValueInt(PINT piValue, PDEVIO_SRV_OBJECT psObject)
{
USHORT usErreur = DEVIO_OK;

	switch(psObject->usType)
	{
	case DEVIO_DATA_DOUBLE :
		 *piValue = (INT)psObject->sValue.d;
		break;
	case DEVIO_DATA_FLOAT :
		*piValue = (INT)psObject->sValue.f;
		break;
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
		usErreur = DEVIO_ILLEGAL ;
		break;
	default:
		// dans tous les autres cas, l'union fait la sauce... car on affect d'un seul coup tous les champs
		// qui suivant le type, retournerons la valeur.
		*piValue = psObject->sValue.i ;
		break;
	}

return(usErreur);
}


USHORT DevIONullSetObjectValueDouble(DOUBLE dValue, PDEVIO_SRV_OBJECT psObject)
{
USHORT usErreur = DEVIO_OK;

	switch(psObject->usType)
	{
	case DEVIO_DATA_DOUBLE :
		psObject->sValue.d = dValue;
		break;
	case DEVIO_DATA_FLOAT :
		psObject->sValue.f = (FLOAT)dValue;
		break;
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
		usErreur = DEVIO_ILLEGAL ;
		break;
	default:
		// dans tous les autres cas, l'union fait la sauce... car on affect d'un seul coup tous les champs
		// qui suivant le type, retournerons la valeur.
		psObject->sValue.i = (INT)dValue ;
		break;
	}

return(usErreur);
}

USHORT DevIONullSetObjectValueArray(INT iNumberOfBytes, PBYTE pbyData, PDEVIO_SRV_OBJECT psObject)
{
USHORT usErreur = DEVIO_OK;

	switch(psObject->usType)
	{
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
		if(psObject->sValue.sBuffer.usLengthMax >= (USHORT)iNumberOfBytes)
		{
			memcpy((PBYTE)psObject->sValue.sBuffer.pvData, pbyData,iNumberOfBytes);
			psObject->sValue.sBuffer.usLength = (USHORT)iNumberOfBytes;
		}
		else
		{
			usErreur = DEVIO_TOO_SMALL ;
		}
		break;
	default:
		usErreur = DEVIO_ILLEGAL ;
		break;
	}

return(usErreur);
}

PSZ DevIONullNoSpaceStart(PSZ pszString)
{
PCHAR pcStart;

	pcStart = pszString;

	while(*pcStart == ' ')
	{
		pcStart++ ;
	}

return(pcStart);
}

USHORT DevIONullSetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
							   PSZ pszAddressLookFor, INT iValue,
								USHORT usState, PUSHORT pusObjectNumber)											
									   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueInt(iValue,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}

USHORT DevIONullGetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
								PSZ pszAddressLookFor, PINT piValue,
								PUSHORT pusState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullGetObjectValueInt(piValue, &psSrvReadWrite->sObject[usCmp]);
			if(pusState)
				*pusState = psSrvReadWrite->sObject[usCmp].usState ;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}



USHORT DevIONullSetValueDoubleInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
									   PSZ pszAddressLookFor, DOUBLE  dValue,
									   USHORT usState, PUSHORT pusObjectNumber)												   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueDouble(dValue,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT DevIONullSetValueArrayInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
				   PSZ pszAddressLookFor, INT iNumberOfBytes, PBYTE pbyData,
					USHORT usState, PUSHORT pusObjectNumber)							   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueArray(iNumberOfBytes,pbyData,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT DevIONullSetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
								PSZ pszAddressLookFor, INT iValue,
								USHORT usState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueInt(iValue,&psSrvFile->sObject[usCmp]);

			psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}

USHORT DevIONullGetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
								PSZ pszAddressLookFor, PINT piValue,
								PUSHORT pusState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullGetObjectValueInt(piValue, &psSrvFile->sObject[usCmp]);
			if(pusState)
				*pusState = psSrvFile->sObject[usCmp].usState ;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}



USHORT DevIONullSetValueDoubleInBlocFile(PDEVIO_SRV_FILE psSrvFile,
									   PSZ pszAddressLookFor, DOUBLE  dValue,		
									   USHORT usState, PUSHORT pusObjectNumber)			

{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueDouble(dValue,&psSrvFile->sObject[usCmp]);
			 psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT DevIONullSetValueArrayInBlocFile(PDEVIO_SRV_FILE psSrvFile,
				   PSZ pszAddressLookFor, INT iNumberOfBytes, PBYTE pbyData,
				   USHORT usState, PUSHORT pusObjectNumber)			
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = DevIONullNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = DevIONullSetObjectValueArray(iNumberOfBytes,pbyData,&psSrvFile->sObject[usCmp]);
			psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT DevIOStringParameter2Int(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter)
{
PSZ pszParameterInt ;
CHAR  pszAllParametersSave[MAX_PATH];
USHORT usErreur = DEVIO_NOT_FOUND ;

	// pa rdéafut une valeur
	*piParameter = iDefaut;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameterInt = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		*piParameter = atoi(pszParameterInt);
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

USHORT DevIONullExtractTypeFile(UCHAR pszAllParameters[],
						  PSZ pszParameterLookfor, INT  iDefaultType, PINT piFileType)
{
USHORT usErreur = DEVIO_OK;
CHAR  pszAllParametersSave[MAX_PATH];
PSZ   pszValueWithSpace,pszValue;
PCHAR pcEspace ;

	// par défaut une valeur
	*piFileType = iDefaultType;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszValueWithSpace = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszValueWithSpace = pszValueWithSpace + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		pszValue = DevIONullNoSpaceStart(pszValueWithSpace);

		pcEspace = strchr(pszValue,' ');

		if(pcEspace)
			*pcEspace = 0 ;

		if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_AXE_CALIBRATION	)==0)
		{
			*piFileType = DEVIO_TYPE_FILE_AXE_CALIBRATION;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_MACROS		)		==0	)
		{
			*piFileType = DEVIO_TYPE_FILE_MACROS;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_MACHINE_PARAMETERS	)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_MACHINE_PARAMETERS;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_BIN_ASM			)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_BIN_ASM;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_BIN_LADDER			)	==0)
		{
			*piFileType =DEVIO_TYPE_FILE_BIN_LADDER ;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_C_LANGAGE			)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_C_LANGUAGE;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_TEXT				)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_TEXT;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_EEPROM				)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_EEPROM;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_DNC_PASS			)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_DNC_PASS;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_UTILITY			)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_UTILITY;
		}
		else if(strcmp(pszValue,DEVIO_DNC_PREFIXE_FILE_DNC_MEM			)	==0)
		{
			*piFileType = DEVIO_TYPE_FILE_DNC_MEM;
		}
		else
		{
			usErreur = DEVIO_BAD_PARAMETERS;
		}

		if(pcEspace)
			*pcEspace = ' '  ;

	}

return(usErreur);
}


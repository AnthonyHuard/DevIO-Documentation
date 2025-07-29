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

#include "DevIOIEDLLUtw.h"
#include "DevIOIEDLLUtwMasterSlave.h"
#include "DevIOIEUtwAddress.h"

#include "DevIOIEUniTe.h"

BYTE byIdRequete;


VOID UTWTypeCoding(PUSHORT pusTypeCoding, CHAR aucEquipmentParameters[], CHAR aucBlocParameters[],
					CHAR aucObjectParameters[])
{
PCHAR pcMoto;
PCHAR pcIntel;

	  /*if( pcMoto = strstr(aucEquipmentParameters, MOTO_CODING) )
			*pusTypeCoding = (USHORT)DEVIO_PDU_MOTOROLA_CODING;
		else
			*pusTypeCoding = (USHORT)DEVIO_PDU_INTEL_CODING;*/

   if( pcMoto = strstr(aucEquipmentParameters, MOTO_CODING) )
   {
	  if( (((pcIntel = strstr(aucBlocParameters, INTEL_CODING)) == NULL) &&
		 ((pcIntel = strstr(aucObjectParameters, INTEL_CODING)) == NULL)) ||
		 ((pcIntel = strstr(aucBlocParameters, INTEL_CODING)) &&
		 (pcMoto = strstr(aucObjectParameters, MOTO_CODING))) )
	  {
		 *pusTypeCoding = DEVIO_PDU_MOTOROLA_CODING;
	  }
	  else
	  {
		 *pusTypeCoding = DEVIO_PDU_INTEL_CODING;
	  }
   }
   //
   else
   {
	  if( (((pcMoto = strstr(aucBlocParameters, MOTO_CODING)) == NULL) &&
		 ((pcMoto = strstr(aucObjectParameters, MOTO_CODING)) == NULL) ) ||
		 ((pcMoto = strstr(aucBlocParameters, MOTO_CODING)) &&
		 (pcIntel = strstr(aucObjectParameters, INTEL_CODING))) )
	  {
		 *pusTypeCoding = DEVIO_PDU_INTEL_CODING;
	  }
	  else
	  {
		 *pusTypeCoding = DEVIO_PDU_MOTOROLA_CODING;
	  }	  
   }
}


VOID InvertValue(PVOID pvData, USHORT usSize)
{
BYTE b1,b2,b3,b4;
PBYTE pbByte;

   pbByte = (PBYTE)pvData;

   switch(usSize)
   {
   case 2:
      b1 = pbByte[0];
      b2 = pbByte[1];
      pbByte[0] = b2;
      pbByte[1] = b1;
      break;
   case 4:
      b1 = pbByte[0];
      b2 = pbByte[1];
      b3 = pbByte[2];
      b4 = pbByte[3];
      pbByte[0] = b4;
      pbByte[1] = b3;
      pbByte[2] = b2;
      pbByte[3] = b1;
      break;
   }
}


BYTE UTWGetIdQuestion(PSZ pszEquipmentAdress)
{
BYTE byId;
PCHAR pcStr;
	/// cette fonction retourne un nombre entre 0x11 et 0xfe pour affecter
	// les GATE des trames qui sont des références ou handle de demandes.
	// l'esclave répercute ces GATE dans les réponses, qui peuvent alors
	/// être réassocier aux demandes.

	// le GATE est précisé en conf 
    if (pcStr = strstr(pszEquipmentAdress,UTW_PREFIXE_CONF_GATE))
	{
		byId  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_GATE));
	}
	else
	{
		// le GATE n'est pas précisé => calculé
		byIdRequete += 1;

		if((byIdRequete < 0x11) || (byIdRequete > 0xfe))	
			byIdRequete = 0x11 ;

		byId = byIdRequete ;
	}

return(byId);
}

VOID UTWNotifyEquipmentStatus(PSZ pszNameEquipment,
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
	DevIOReqSend(sUTW.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}

USHORT UTWSetObjectValueInt(INT iValue, PDEVIO_SRV_OBJECT psObject)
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

USHORT UTWGetObjectValueInt(PINT piValue, PDEVIO_SRV_OBJECT psObject)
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


USHORT UTWSetObjectValueDouble(DOUBLE dValue, PDEVIO_SRV_OBJECT psObject)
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

USHORT UTWSetObjectValueArray(INT iNumberOfBytes, PBYTE pbyData, PDEVIO_SRV_OBJECT psObject)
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

PSZ UTWNoSpaceStart(PSZ pszString)
{
PCHAR pcStart;

	pcStart = pszString;

	while(*pcStart == ' ')
	{
		pcStart++ ;
	}

return(pcStart);
}

USHORT UTWSetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
							   PSZ pszAddressLookFor, INT iValue,
								USHORT usState, PUSHORT pusObjectNumber)											
									   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueInt(iValue,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}

USHORT UTWGetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
								PSZ pszAddressLookFor, PINT piValue,
								PUSHORT pusState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWGetObjectValueInt(piValue, &psSrvReadWrite->sObject[usCmp]);
			if(pusState)
				*pusState = psSrvReadWrite->sObject[usCmp].usState ;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}



USHORT UTWSetValueDoubleInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
									   PSZ pszAddressLookFor, DOUBLE  dValue,
									   USHORT usState, PUSHORT pusObjectNumber)												   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueDouble(dValue,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT UTWSetValueArrayInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
				   PSZ pszAddressLookFor, INT iNumberOfBytes, PBYTE pbyData,
					USHORT usState, PUSHORT pusObjectNumber)							   
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvReadWrite->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueArray(iNumberOfBytes,pbyData,&psSrvReadWrite->sObject[usCmp]);
			psSrvReadWrite->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT UTWSetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
								PSZ pszAddressLookFor, INT iValue,
								USHORT usState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueInt(iValue,&psSrvFile->sObject[usCmp]);

			psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}

USHORT UTWGetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
								PSZ pszAddressLookFor, PINT piValue,
								PUSHORT pusState, PUSHORT pusObjectNumber)											
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWGetObjectValueInt(piValue, &psSrvFile->sObject[usCmp]);
			if(pusState)
				*pusState = psSrvFile->sObject[usCmp].usState ;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}

return(usErreur);
}



USHORT UTWSetValueDoubleInBlocFile(PDEVIO_SRV_FILE psSrvFile,
									   PSZ pszAddressLookFor, DOUBLE  dValue,		
									   USHORT usState, PUSHORT pusObjectNumber)			

{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueDouble(dValue,&psSrvFile->sObject[usCmp]);
			 psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}

USHORT UTWSetValueArrayInBlocFile(PDEVIO_SRV_FILE psSrvFile,
				   PSZ pszAddressLookFor, INT iNumberOfBytes, PBYTE pbyData,
				   USHORT usState, PUSHORT pusObjectNumber)			
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmp;
PSZ pcAddress;

	for(usCmp = 0 ; usCmp < psSrvFile->usNumberOfData ;usCmp++)
	{
		// on parcourt les infos du BLOC associé pour trouver l'adresse recherchée
		pcAddress = UTWNoSpaceStart(psSrvFile->sObject[usCmp].aucAddress);

		if(strcmp(pcAddress,pszAddressLookFor)==0)
		{
			// c'est l'adresse recherchée
			usErreur = UTWSetObjectValueArray(iNumberOfBytes,pbyData,&psSrvFile->sObject[usCmp]);
			psSrvFile->sObject[usCmp].usState = usState;

			if(pusObjectNumber)
				*pusObjectNumber = usCmp;
			break;
		}
	}
return(usErreur);
}


static struct {
	char *address;
	int segment;
} sObjetsNum[] = {
	{ "%V", 160 },
	{ "%M", 161 },
	{ "%S", 162 },
	{ "%R", 164 },
	{ "%W", 165 },
	{ "%I", 168 },
	{ "%Q", 169 },
	{ 0, 0 }
};

static struct {
	char *suffix;
	int type;
} sTypesNum[] = {
	{ "0", 0 },
	{ "1", 1 },
	{ "2", 2 },
	{ "3", 3 },
	{ "4", 4 },
	{ "5", 5 },
	{ "6", 6 },
	{ "7", 7 },
	{ "B", 64 },
	{ "W", 65 },
	{ "D", 66 },
	{ 0, 0 }
};

USHORT DevIOStringNumAddress(PSZ pszAddress, PINT piSegment, PINT piObject, PINT piType )
{
INT i = 0;
USHORT usErreur = DEVIO_NOT_FOUND;

	*piType = -1;

	while (sObjetsNum[i].address != 0 && usErreur != DEVIO_OK)
	{
		*piSegment = sObjetsNum[i].segment;
		usErreur = DevIOStringParameter2IntBase( pszAddress, sObjetsNum[i].address, 0, piObject, 16 );
	}

	if (usErreur == DEVIO_OK)
	{
		CHAR* p = strchr(pszAddress, '.');
		if (p != 0)
		{
			i = 0;
			while (sTypesNum[i].suffix != 0 && p[1] != sTypesNum[i].suffix[0]) ++i;
			if (sTypesNum[i].suffix != 0)
			{
				*piType = sTypesNum[i].type;
			}
		}
	}

return usErreur;
}


USHORT DevIOStringParameter2Int(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter)
{
	return DevIOStringParameter2IntBase(pszAllParameters, pszParameterLookfor, iDefaut, piParameter, 10);
}

USHORT DevIOStringParameter2IntBase(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter, INT iBase)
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
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor);

		while ((*pszParameterInt) == ' ' && (*pszParameterInt) != '\0')
			++pszParameterInt;

		// extraire la valeur INT
		*piParameter = strtol(pszParameterInt, 0, iBase);
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

USHORT DevIOStringParameterSlash2Int(PSZ pszAllParameters,USHORT usParameterLookfor,INT iDefaut, PINT piParameter)
{
PSZ pszParameterInt ;
CHAR  pszAllParametersSave[MAX_PATH];
USHORT usErreur = DEVIO_NOT_FOUND ;
PSZ  pszSlash;

	// par défaut une valeur
	*piParameter = iDefaut;

	strcpy(pszAllParametersSave,pszAllParameters);

	pszSlash = pszParameterInt = pszAllParametersSave;

	do
	{
		pszSlash = strchr(pszParameterInt,'/');

		if(--usParameterLookfor)
		{
			pszParameterInt = pszSlash+1 ;
		}
	
	}while(usParameterLookfor);

	if((pszParameterInt) && strlen(pszParameterInt)) 
	{
		*piParameter = atoi(pszParameterInt);
		usErreur = DEVIO_OK;
	}


return(usErreur);
}

USHORT UTWExtractTypeFile(UCHAR pszAllParameters[],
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
		pszValue = UTWNoSpaceStart(pszValueWithSpace);

		pcEspace = strchr(pszValue,' ');

		if(pcEspace)
			*pcEspace = 0 ;

		if(strcmp(pszValue,UTW_PREFIXE_FILE_AXE_CALIBRATION	)==0)
		{
			*piFileType = UTW_FILE_AXE_CALIBRATION;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_MACROS		)		==0	)
		{
			*piFileType = UTW_FILE_MACROS;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_MACHINE_PARAMETERS	)	==0)
		{
			*piFileType = UTW_FILE_MACHINE_PARAMETERS;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_BIN_ASM			)	==0)
		{
			*piFileType = UTW_FILE_BIN_ASM;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_BIN_LADDER			)	==0)
		{
			*piFileType =UTW_FILE_BIN_LADDER ;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_C_LANGAGE			)	==0)
		{
			*piFileType = UTW_FILE_C_LANGAGE;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_TEXT				)	==0)
		{
			*piFileType = UTW_FILE_TEXT;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_EEPROM				)	==0)
		{
			*piFileType = UTW_FILE_EEPROM;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_DNC_PASS			)	==0)
		{
			*piFileType = UTW_FILE_DNC_PASS;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_UTILITY			)	==0)
		{
			*piFileType = UTW_FILE_UTILITY;
		}
		else if(strcmp(pszValue,UTW_PREFIXE_FILE_DNC_MEM			)	==0)
		{
			*piFileType = UTW_FILE_DNC_MEM;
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

USHORT UTWModuleNumFile(PINT piModuleType, PINT piModuleNumber)
{
USHORT usErreur =DEVIO_OK;
	


return(usErreur);
}

USHORT UTWConvertTypeFile(PINT piTypeFile)
{
USHORT usErreur =DEVIO_OK;
	
	switch(*piTypeFile)
	{
	case DEVIO_TYPE_FILE_AXE_CALIBRATION:
		*piTypeFile = UTW_FILE_AXE_CALIBRATION;
		break;
	case DEVIO_TYPE_FILE_MACROS:
		*piTypeFile = UTW_FILE_MACROS;
		break;
	case DEVIO_TYPE_FILE_MACHINE_PARAMETERS:	
		*piTypeFile = UTW_FILE_MACHINE_PARAMETERS;
		break;
	case DEVIO_TYPE_FILE_BIN_ASM:
		*piTypeFile = UTW_FILE_BIN_ASM	;	
		break;
	case DEVIO_TYPE_FILE_BIN_LADDER:			
		*piTypeFile = UTW_FILE_BIN_LADDER;
		break;
	case DEVIO_TYPE_FILE_C_LANGUAGE:			
		*piTypeFile = UTW_FILE_C_LANGAGE;
		break;
	case DEVIO_TYPE_FILE_TEXT:	
		*piTypeFile = UTW_FILE_TEXT	;	
		break;
	case DEVIO_TYPE_FILE_EEPROM:
		*piTypeFile = UTW_FILE_EEPROM	;	
		break;
	case DEVIO_TYPE_FILE_DNC_PASS:			
		*piTypeFile = UTW_FILE_DNC_PASS;
		break;
	case DEVIO_TYPE_FILE_UTILITY:
		*piTypeFile = UTW_FILE_UTILITY;		
		break;
	case DEVIO_TYPE_FILE_DNC_MEM:
		*piTypeFile = UTW_FILE_DNC_MEM;
		break;
	default:
		usErreur = DEVIO_BAD_PARAMETERS ;
		break;
	}


return(usErreur);
}

BOOL  UTWFileTypeOk(INT iFileType)
{
BOOL bErreur = DEVIO_OK;

return(bErreur);
}

USHORT UTWExtractObjectFileIdentity(PDEVIO_SRV_FILE psSrvFile,
									PINT	piModuleType, PINT piModuleNumber)
{
USHORT usErreur = DEVIO_NOT_FOUND;

	usErreur = UTWGetValueIntInBlocFile(psSrvFile,
										UTW_PREFIXE_PARAM_TYPE_MODULE,
										piModuleType,NULL,NULL)	;		
	
	if(!usErreur)
	{
		usErreur = UTWGetValueIntInBlocFile(psSrvFile,
										UTW_PREFIXE_PARAM_MODULE_NUMBER,
										piModuleNumber,NULL,NULL)	;		

		if(!usErreur)
		{
			// Convertion ds codes type fichier DEVIO en code NUM et vérification des numéros
			// de programmes en bonne adéquation..
			usErreur  = UTWModuleNumFile(piModuleType,piModuleNumber );
		}
	}

return(usErreur);
}

USHORT UTWExtractParamFileIdentity(CHAR pszAllParameters[],
										PSZ pszParameterLookfor,
										PINT piModuleType, PINT piModuleNumber)
{
USHORT usErreur = DEVIO_OK;
PSZ pszParameter ;
CHAR  pszAllParametersSave[MAX_PATH];

	// pa rdéafut une valeur
	*piModuleType   = UTW_FILE_TYPE_MODULE_TS;
	*piModuleNumber = 0;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameter = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameter = pszParameter + strlen(pszParameterLookfor) + 1 ;

		// extraire les espaces
		pszParameter = UTWNoSpaceStart(pszParameter);

		// extraire la valeur INT
		if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_TS))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_TS;
			// se placer derrière le type module
			pszParameter = pszParameter + strlen(UTW_PREFIXE_TYPE_MODULE_TS) ;
			*piModuleNumber = atoi(pszParameter);

			if((*piModuleNumber < 0 ) || (*piModuleNumber > 4 ) )
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_TF))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_TF;
			// se placer derrière le type module
			pszParameter = pszParameter + strlen(UTW_PREFIXE_TYPE_MODULE_TF) ;
			*piModuleNumber = atoi(pszParameter);

			if((*piModuleNumber < 0 ) || (*piModuleNumber > 15 ) )
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_SP))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_SP;
			// se placer derrière le type module
			pszParameter = pszParameter + strlen(UTW_PREFIXE_TYPE_MODULE_SP) ;
			*piModuleNumber = atoi(pszParameter);

			if((*piModuleNumber < 0 ) || (*piModuleNumber > 255 ) )
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_TH))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_TH;
			// se placer derrière le type module
			pszParameter = pszParameter + strlen(UTW_PREFIXE_TYPE_MODULE_TH) ;
			*piModuleNumber = atoi(pszParameter);

			if((*piModuleNumber < 0 ) || (*piModuleNumber > 15 ) )
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
			
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_INI))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_INI;
			*piModuleNumber = 0;
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_C))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_C;
			*piModuleNumber = 0;
		}
		else if(strstr(pszParameter,	UTW_PREFIXE_TYPE_MODULE_LADDER))
		{
			*piModuleType = UTW_FILE_TYPE_MODULE_LADDER;
			*piModuleNumber = 0;
		}
	}

return(usErreur);
}

#define UTW_MAX_BYTE_PDU_SIMUL	127
BYTE abyDefaultPDU[UTW_MAX_BYTE_PDU_SIMUL+1];

USHORT UTWPDUSimul(PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	// on demande une simulation de PDU
	srand( (unsigned)time( NULL ));

	DevIOScreenMsg(DEVIO_SCR_RED,"\n:PDU Simulation !!");

	// longeur de la réponse
	*pusLenPDU  = rand() % UTW_MAX_BYTE_PDU_SIMUL ;

	for(usCmp = 0 ; usCmp < *pusLenPDU	; usCmp++)
	{
		abyDefaultPDU[usCmp] = (BYTE) rand();
		DevIOScreenMsg(DEVIO_SCR_BLACK,"%u[%x] ",usCmp,(USHORT)abyDefaultPDU[usCmp]);
	}
	
	memcpy(abyPdu,abyDefaultPDU,*pusLenPDU);

	
return(usErreur);
}

USHORT UTWPDUDump(PBYTE abyPdu, USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	for(usCmp = 0 ; usCmp < usLenPDU	; usCmp++)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"%u[%x] ",usCmp,(USHORT)abyPdu[usCmp]);
	}
	
return(usErreur);
}

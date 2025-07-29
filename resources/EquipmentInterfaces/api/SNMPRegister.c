/******************************************************************************/
//
// NOM DU FICHIER: init.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation de DEVIO
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    J.RITOU			xx/xx/2005
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>


#include <snmp.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"
#include "DevioManagerSNMP.h"


//JR pour la chargement dynamique
HMODULE			hmoduleSNMPMangerDLL;
//APIENTRY
//APIENTRY
typedef BOOL (*PSNMPWRITEVAR)(AsnAny,PSZ);

typedef BOOL (*PINITAPIDDLSNMP) ( SNMPINIT );

PSNMPWRITEVAR		pSNMPWriteVar;
PINITAPIDDLSNMP		pInitAPIDLLSnmp;


CHAR	pszRepMibFiles[MAX_PATH];

SNMPINIT G_strINIT;	//structure d'initialisation de la dll SNMP


/*********************************************************************/
//
//   FONCTION: DevioTypeObject2SNMPType	
//
//   COMMENTAIRES: fonction reçoit la valeur et le type de donnée devio
//				   et la change en format ASN  
//			   				   
//
//   PARAMETRES: reçoit la desvription et la valeur de la variable DEVIO
//		
//
//   CODE DE RETOUR: non utiliser
//
//*********************************************************************/
USHORT DevioTypeObject2SNMPType(enum e_DEVIO_IOType usDevioObjectType,
								AsnAny  *str_SnmpValue,
							   _DEVIO_VALUE sDefaultValue,
							   PSZ * ppszBuftoFree   )
{
USHORT usErreur = DEVIO_OK;
CHAR   aucJustePourAvoirLaLongueur[MAX_PATH];
INT    iSizeBuf;

*ppszBuftoFree = NULL;

	switch(usDevioObjectType)
	{
	case DEVIO_SERVER:
	case DEVIO_CHANNEL_INTERFACE :
	case DEVIO_CHANNEL_PARAMETERS :
	case DEVIO_BOARD :
	case DEVIO_CHANNEL :
	case DEVIO_EQUIPMENT_INTERFACE :
	case DEVIO_EQUIPMENT :
	case DEVIO_BLOC :
	case DEVIO_DATA_HISTORICAL :
	case DEVIO_DATA_FILE :
		// ce sont les statuts de ces informations (statuts ou état) qui sont remontés
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.us;
		break;
	case DEVIO_DATA_BOOL :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.b;
		break;
	case DEVIO_DATA_BYTE :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.by ;
		break;
	case DEVIO_DATA_UCHAR :
		//@@ question bruno
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.c ;
		break;
	case DEVIO_DATA_CHAR :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.c ;
		break;
	case DEVIO_DATA_USHORT : 
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.us ;
		break;
	case DEVIO_DATA_SHORT :       
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.s ;
		break;
	case DEVIO_DATA_UINT :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.ui ;
		break;
	case DEVIO_DATA_INT :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.i ;
		break;
	case DEVIO_DATA_ULONG :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.ul ;
		break;
	case DEVIO_DATA_LONG :
		str_SnmpValue->asnType = ASN_INTEGER ;
		str_SnmpValue->asnValue.number = (INT) sDefaultValue.l ;
		break;
	case DEVIO_DATA_FLOAT :
		str_SnmpValue->asnType = ASN_OCTETSTRING ;
		iSizeBuf = sprintf(aucJustePourAvoirLaLongueur,"%f",sDefaultValue.f);
		str_SnmpValue->asnValue.string.length = iSizeBuf;
		*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*(str_SnmpValue->asnValue.string.length)+1);
		str_SnmpValue->asnValue.string.stream = *ppszBuftoFree;
		sprintf(str_SnmpValue->asnValue.string.stream ,"%f",sDefaultValue.f);
		break;
	case DEVIO_DATA_DOUBLE :	
		str_SnmpValue->asnType = ASN_OCTETSTRING ;
		iSizeBuf = sprintf(aucJustePourAvoirLaLongueur,"%f",sDefaultValue.d);
		str_SnmpValue->asnValue.string.length = iSizeBuf;
		*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*(str_SnmpValue->asnValue.string.length)+1);
		str_SnmpValue->asnValue.string.stream = *ppszBuftoFree;
		sprintf(str_SnmpValue->asnValue.string.stream ,"%f",sDefaultValue.d);
		break;
	case DEVIO_DATA_ARRAY :
		if((sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
		   (sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
		   (sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_BYTE))
		{
			str_SnmpValue->asnType = ASN_OCTETSTRING;
			str_SnmpValue->asnValue.string.length = sDefaultValue.sBuffer.usLengthMax;
			*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*(str_SnmpValue->asnValue.string.length));
			str_SnmpValue->asnValue.string.stream = *ppszBuftoFree;
			memset(*ppszBuftoFree,0,str_SnmpValue->asnValue.string.length);
			memcpy(*ppszBuftoFree,sDefaultValue.sBuffer.pvData,sDefaultValue.sBuffer.usLength);
		}
		else
		{
			usErreur = DEVIO_BAD_OBJECT ;
		}
		break;
	case DEVIO_DATA_STRUCTURE :		
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_PHYSICAL:
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
	case DEVIO_DATA_COUNTER:
	case DEVIO_DATA_CHRONOMETER:
	case DEVIO_DATA_DAY_TIME:
	default:
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}
/*********************************************************************/
//
//   FONCTION: CallbackSNMP	
//
//   COMMENTAIRES: fonction reçoit les trap de l'agent DEVIO SNMP 
//			   				   
//
//   PARAMETRES: reçoit la desvription et la valeur de la variable SNMP
//				 qui vient d'être modifier dans l'agent DEVIO SNMP
//
//   CODE DE RETOUR: non utiliser
//
//*********************************************************************/
USHORT    CallbackSNMP(PSNMPINFOVAR pInfoVar)
{
	USHORT			usErreur=DEVIO_OK;
	_DEVIO_ID		sDevIOId,sDevIOId2;
	_DEVIO_STATUS	sDevIOStatus;
	_DEVIO_TIME		sDevIOTime;
	USHORT			usObjectType;
	DEVIO_OBJECT_NUMBER	usObjectNumber;
	USHORT			usDevIOAcces;
	PVOID			pvSart;
	_DEVIO_VALUE	sDevIOValue;
	USHORT			usDevIOState=DEVIO_OK;
	_DEVIO_PASSPORT sPassport;

	usErreur  = DevIoDBLock("CallbackSNMP");

	if(!usErreur)
	{

		usErreur = DevIOGetIdentity(pInfoVar->aucName,DEVIO_NO_HANDLE,&sDevIOId);
			
		if(!usErreur)
		{
			usObjectType	= sDevIOId.usObjectType;
			pvSart			= sDevIODb[usObjectType].sMem.pVoid;
			usObjectNumber	= sDevIOId.ulObjectNumber;

			// identité (Handle, type, num...
			usErreur = DevIOGetPassport(DEVIO_NO_NAME,sDevIOId.hObjectHandle,&sPassport) ;

			if(DevIOIsConvertedData(&sPassport) )
			{
				// type de l'objet = DOUBLE
	//			usObjectType = psDevIODico[psDevioOPCServerData->ulHandle].usObjectType | DEVIO_DATA_TYPE_2_DOUBLE ;

				sDevIOValue.d = (DOUBLE) atof(pInfoVar->SnmpValue.asnValue.string.stream);

				usDevIOAcces = 
					(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
					DEVIO_SYNCHRONE : DEVIO_MEMORY ;
			}
			else
			{

				switch(usObjectType)
				{
					case DEVIO_BLOC :
						// mode synchrone équipement : les données sont supposées être en mémoire
						usDevIOAcces = DEVIO_SYNCHRONE ;
						// pas de valeur
					break;
				case DEVIO_DATA_BOOL :
					if(pInfoVar->SnmpValue.asnValue.number == 0)
						sDevIOValue.b = pInfoVar->SnmpValue.asnValue.number ;
					else
						sDevIOValue.b = 1 ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_BYTE :
					sDevIOValue.by = (BYTE) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_UCHAR :
					sDevIOValue.uc = (UCHAR) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_CHAR :
					sDevIOValue.c = (CHAR) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_USHORT : 
					sDevIOValue.us = (USHORT) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_SHORT :       
					sDevIOValue.s = (SHORT) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_UINT :
					sDevIOValue.ui = (UINT) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_INT :
					sDevIOValue.i = (INT) pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_ULONG :
					sDevIOValue.ul = (ULONG) pInfoVar->SnmpValue.asnValue.number;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_LONG :
					sDevIOValue.l = (ULONG)	pInfoVar->SnmpValue.asnValue.number;
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_FLOAT :
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					sDevIOValue.f = (FLOAT) atof(pInfoVar->SnmpValue.asnValue.string.stream);
					break;
				case DEVIO_DATA_DOUBLE :	
					sDevIOValue.d = (DOUBLE) atof(pInfoVar->SnmpValue.asnValue.string.stream);
					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_STRING :
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				case DEVIO_DATA_ARRAY :
					if((sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)||
					   (sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
					   (sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR) ) 
					{
						sDevIOValue.sBuffer.usObjectType = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usObjectType;
						sDevIOValue.sBuffer.usLength = pInfoVar->SnmpValue.asnValue.string.length;
						sDevIOValue.sBuffer.pvData  = pInfoVar->SnmpValue.asnValue.string.stream ;

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_SYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usErreur = DEVIO_NOT_SUPPORTED ;
					}
					break;
				case DEVIO_DATA_STRUCTURE :
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				case DEVIO_DATA_PHYSICAL:
					sDevIOValue.b = pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_LOGICAL:
				case DEVIO_DATA_ALARM:
					sDevIOValue.b = pInfoVar->SnmpValue.asnValue.number ;
					usDevIOAcces = DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_COUNTER:
				case DEVIO_DATA_CHRONOMETER:
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				default:
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				}
			}

			if(!usErreur)
			{

				// L'horodatage est initialisée à l'heure courante
				DevIOGetTime(&sDevIOTime);

				// écriture d'un bloc : il est émis en synchrone équipement : les données
				// sont supposée être mise en mémoire au préalable
				usErreur = DevIOWrite2(pInfoVar->aucName,DEVIO_NO_HANDLE,
										usDevIOAcces,&sDevIOValue,
										&sDevIOStatus,&usDevIOState,&sDevIOTime,
										&sDevIOId2);
			}
		}
	
		DevIoDBUnLock("CallbackSNMP");
	}	
	
	return usErreur;
}
/*---------------------------------------------------|
| JR 14/09/2004 |                                    |
|----------------------------------------------------|   
|                                                    |
| description: recherche d'argument ds la registry   |
|                                                    |
|                                                    |
|                                                    |
|---------------------------------------------------*/
BOOL DevioSearchInRegistrySNMP(PSZ pszCle,PSZ pszResult)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam;	
	LONG    lRet;
	CHAR	szNomService[MAX_PATH];

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   "SOFTWARE\\TECHNILOG\\SNMPAGENT",
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szNomService);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szNomService,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszResult, szNomService);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
	return bParam;
}

/*********************************************************************/
//
//   FONCTION: DevIOInitSNMP	
//
//   COMMENTAIRES: Initialisation du manager snmp integrer ds devio, 
//				   dedié à l'interfaçage avec l'agent DEVIO				   				   
//
//   PARAMETRES:
//
//   CODE DE RETOUR: init ok : DEVIO_OK init foirée: DEVIO_NO_OK
//
//*********************************************************************/
HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile);

DEVIO_API USHORT DevIOInitSNMP(VOID)
{
USHORT usErreur = DEVIO_OK;

	hmoduleSNMPMangerDLL = DevIOLoadLibrary("DevIOInitSNMP",
							"DevioManagerSNMP.dll"   // file name of module
							);
	if (hmoduleSNMPMangerDLL)
	{
		pSNMPWriteVar  = (PSNMPWRITEVAR) GetProcAddress(hmoduleSNMPMangerDLL, "SNMPWriteVar");
		pInitAPIDLLSnmp   = (PINITAPIDDLSNMP) GetProcAddress(hmoduleSNMPMangerDLL, "InitAPIDLLSnmp");

		if (DevioSearchInRegistrySNMP("PATH_DEVIOMIB",pszRepMibFiles))
		{
			sprintf(G_strINIT.aucRepBase,"%s",pszRepMibFiles);
			G_strINIT.pFctEcrSNMP = CallbackSNMP;

			if (pInitAPIDLLSnmp == 0 || pInitAPIDLLSnmp(G_strINIT) == 0)
				usErreur = DEVIO_NO_OK;
		}
		else
			usErreur = DEVIO_NO_OK;
	}
	else
		usErreur = DEVIO_NO_OK;

	return usErreur;	
}

/*********************************************************************/
//
//   FONCTION: DevIOSetDataServerOPC	
//
//   COMMENTAIRES: mise à jour des donner ds l'agent SNMP DEVIO, 
//				   				   				   
//
//   PARAMETRES: information sur le type,valeur,etat de la variable
//
//   CODE DE RETOUR: init ok : DEVIO_OK init foirée: DEVIO_NO_OK
//
//*********************************************************************/
DEVIO_API USHORT DevIOSetDataServerSNMP(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
//									DOUBLE adTotalisateur[],
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime)
{
USHORT usErreur = DEVIO_OK;
AsnAny  str_SnmpValue;
PSZ	   pszBuftoFree;


	if(!sDevIOInitialisation.bSNMPInhibe)
	{
		// OPC non inhibé cf fonction devIOArgument -NO_OPC
		usErreur  = DevioTypeObject2SNMPType(usDevioObjectType,
											 &str_SnmpValue,
											 sValue,
											 &pszBuftoFree
			 								);
		if(!usErreur)
		{
			//structure norme ASNy renseignée
			if(pSNMPWriteVar)
			{
				if(pSNMPWriteVar(str_SnmpValue, pszName))
					usErreur = DEVIO_OK;	// ecriture OK
				else
					usErreur = DEVIO_NOT_FOUND; // ecriture NO_OK
			}
			else
				usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
			usErreur = DEVIO_NOT_SUPPORTED;

		if(pszBuftoFree)
			MemFree(pszBuftoFree);
	}
	else
	{
		// SNMP inhibé cf fonction DevIOArgument -NO_OPC
		// SNMP inhibé !!
		usErreur = DEVIO_OK;
	}

return(usErreur);	
}

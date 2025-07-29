/******************************************************************************/
//
// NOM DU FICHIER: DevIOSimulEI.C			
//								
//   COMMENTAIRES:				
//
//   Fichier de simulation d'une interface Equipement. Fonctionne avec le DBSimul.exe 
//   (base Small  ou Big ou spécifique= et le Sample API.
//	//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

// Version de l'IE SIMUL
PSZ pszSimulEIVersion = "V2.01";

extern USHORT DevIoSimulEIState(PSZ pszNameObject,_DEVIO_OBJECT_HANDLE	hHandle);//simulation de l'état des E/S
extern VOID	DevIoEISimulMenu(VOID);


// struture d'informations globales
typedef struct _DevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usInterfaceNumber;					// indexe dans la base
	USHORT usCmpSend;							// nombre d'émission
	BOOL  bScreen;
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

DEVIO_CONTEXT DevIoContext;						// context de la simulation.

typedef struct _DevIoUnollicitedDat{
	USHORT          usLength;
	PDEVIO_SRV_READ pReadData; // simulation de données non sollicitées.
}DEVIO_UNSOLLICITED_DATA, *PDEVIO_UNSOLLICITED_DATA ;

DEVIO_UNSOLLICITED_DATA DevioUnsollicitedData;

USHORT	DevIOSimulInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

/*	printf("\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	printf("\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	printf("\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);
*/
	DevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;
	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Initialisation en 5 secondes....");

	Sleep(5000);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Initialisation OK pour le serveur");

return(usErreur);
}

VOID DevIoSimulValue(USHORT usDevIOObjectType, _PDEVIO_VALUE psValue)
{
USHORT usCmp;

	// c'est une union : on incrément le float, cela va changer les autres valeurs.
	switch(usDevIOObjectType)
	{
	case DEVIO_DATA_BOOL :
		psValue->b = ! psValue->b ;
		break;
	case DEVIO_DATA_BYTE :
		++psValue->by   ;
		break;
	case DEVIO_DATA_UCHAR :
		++psValue->uc ;
		break;
	case DEVIO_DATA_CHAR :
		++psValue->c ;
		break;
	case DEVIO_DATA_USHORT : 
		++psValue->us ;
		break;
	case DEVIO_DATA_SHORT :       
		++psValue->s ;
		break;
	case DEVIO_DATA_UINT :
		++psValue->c ;
		break;
	case DEVIO_DATA_INT :
		++psValue->i ;
		break;
	case DEVIO_DATA_ULONG :
		++psValue->ul ;
		break;
	case DEVIO_DATA_LONG :
		++psValue->l ;
		break;
	case DEVIO_DATA_FLOAT :
		++psValue->f ;
		break;
	case DEVIO_DATA_DOUBLE :	
		++psValue->d ;
		break;
	case DEVIO_DATA_ARRAY :	
	case DEVIO_DATA_STRING :	
		/// simulation des tableaux
		// longueur rélle qui varie..pour simulation
		if(psValue->sBuffer.usLength == psValue->sBuffer.usLengthMax)
		{
			psValue->sBuffer.usLength = 0 ;
		}
		else if(psValue->sBuffer.usLength == 0  )
		{
			psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax / 2 ;
		}
		else
		{
			psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax  ;
		}

		for(usCmp = 0 ; usCmp < DevIOMaxNumberOfValueInBuffer(psValue) ; usCmp++ )
		{
			switch(psValue->sBuffer.usObjectType)
			{
			case DEVIO_DATA_BOOL :
				*((PBOOL)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								!(*((PBOOL)DevIOAddressOfValueInBuffer(psValue,usCmp)));
				break;
			case DEVIO_DATA_BYTE :
				*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UCHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_CHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_USHORT : 
				*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_SHORT :       
				*((PSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UINT :
				*((PUINT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUINT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_INT :
				*((PINT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PINT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_ULONG :
				*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_LONG :
				*((PULONG)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PULONG)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_FLOAT :
				*((PFLOAT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PFLOAT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+(FLOAT)1.01;
				break;
			case DEVIO_DATA_DOUBLE :	
				*((PDOUBLE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PDOUBLE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1.01;
				break;
			}
		}
		break;
	}
}

USHORT DevIOSimulUnsollicitedData(PDEVIO_SRV_READ pReadData,USHORT usLength)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR;
USHORT usCmp,usRid;

	if(DevioUnsollicitedData.pReadData)
	{
		// on avait mémoriser une requête, on la libère
		free(DevioUnsollicitedData.pReadData);
	}

	DevioUnsollicitedData.pReadData = malloc(usLength);

	if(DevioUnsollicitedData.pReadData)
	{
		usErreur = DEVIO_OK;
		DevioUnsollicitedData.usLength = usLength ;

		// initialisation des données avec un contexte correctes et existant pour simulation.
		memcpy(DevioUnsollicitedData.pReadData,pReadData,usLength);
		// champs non pertinents en non sollicité
		DevioUnsollicitedData.pReadData->sHeader.usAcces  = 0 ;
		DevioUnsollicitedData.pReadData->sHeader.usClientRid = 0 ;
		// conserver le type d'I/O
		DevioUnsollicitedData.pReadData->usBlocTypeIO = pReadData->usBlocTypeIO ;

		memset(&DevioUnsollicitedData.pReadData->sHeader.sPassport.sId,0,
			sizeof(pReadData->sHeader.sPassport.sId) );

		// on simule le non sollicité => pas de HANDLE connus.
		for(usCmp = 0 ; usCmp < DevioUnsollicitedData.pReadData->usNumberOfData ; usCmp++)
		{
			DevioUnsollicitedData.pReadData->sObject[usCmp].hHandle = 0 ;
			// onconserve le même type d'I/O^pour identification
			DevioUnsollicitedData.pReadData->sObject[usCmp].usTypeIO = pReadData->sObject[usCmp].usTypeIO ;
						
			// initialiser les pointeurs de tableaux dans la requête nouvelle
			usRid = DEVIO_RID_READ; // requête de lecture
			DevIOReqSetPointers(usRid,DevioUnsollicitedData.pReadData);
			// on simule d'autres valeurs..
			DevIoSimulValue(DevioUnsollicitedData.pReadData->sObject[usCmp].usType,
							&DevioUnsollicitedData.pReadData->sObject[usCmp].sValue);
		}
	}
	
return(usErreur);
}


USHORT DevIOSimulReadWriteDateTime(USHORT usRid,PDEVIO_SRV_TIME pReadWriteTime)
{
USHORT usErreur = DEVIO_OK;
struct tm*  pstTime;

	
	switch(usRid)
	{
	case  DEVIO_RID_READ_DAYTIME :
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n READ DAYTIME <%s>",DevIoContext.aucInternalName);	
		break;
	case DEVIO_RID_WRITE_DAYTIME :
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n WRITE DAYTIME <%s>",DevIoContext.aucInternalName);	
		break;
	}
	

	switch(usRid)
	{
	case  DEVIO_RID_READ_DAYTIME :
		{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Last DayTime %lu (sec) %u (ms)",
			pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;

		// simuler l'horloge équipement avec la lecture du PC
		time(&pReadWriteTime->sDayTime.sTime.ulTimeT);
		// simuler les MilliSecondes.
		pReadWriteTime->sDayTime.sTime.usMs = (++pReadWriteTime->sDayTime.sTime.usMs  % 999);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n New DayTime %lu (sec) %u (ms)",
			pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;

		pstTime = localtime(&pReadWriteTime->sDayTime.sTime.ulTimeT);

		pReadWriteTime->sDayTime.usDay			= pstTime->tm_mday ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Day : %u",pReadWriteTime->sDayTime.usDay);
		pReadWriteTime->sDayTime.usMonth			= pstTime->tm_mon ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Month : %u",pReadWriteTime->sDayTime.usMonth);
		pReadWriteTime->sDayTime.usYear			= pstTime->tm_year ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Year : %u",pReadWriteTime->sDayTime.usYear);
		pReadWriteTime->sDayTime.usHour			= pstTime->tm_hour ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Hour : %u",pReadWriteTime->sDayTime.usHour);
		pReadWriteTime->sDayTime.usMinute			= pstTime->tm_min ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Minute : %u",pReadWriteTime->sDayTime.usMinute);
		pReadWriteTime->sDayTime.usSecond		= pstTime->tm_sec ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Second : %u",pReadWriteTime->sDayTime.usSecond);
		pReadWriteTime->sDayTime.usNumDayInWeek  = pstTime->tm_wday ;
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n NumDayInWeek : %u",pReadWriteTime->sDayTime.usNumDayInWeek);
		pReadWriteTime->sDayTime.usNumWeekInYear = 0 ; // non simulé !! 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n NumWeekInYear : %u",pReadWriteTime->sDayTime.usNumWeekInYear);
		break;
		}
	case DEVIO_RID_WRITE_DAYTIME :
		{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n New DayTime %lu (sec) %u (ms)",
			pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Day : %u",pReadWriteTime->sDayTime.usDay);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Month : %u",pReadWriteTime->sDayTime.usMonth);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Year : %u",pReadWriteTime->sDayTime.usYear);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Hour : %u",pReadWriteTime->sDayTime.usHour);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Minute : %u",pReadWriteTime->sDayTime.usMinute);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Second : %u",pReadWriteTime->sDayTime.usSecond);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n NumDayInWeek : %u",pReadWriteTime->sDayTime.usNumDayInWeek);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n NumWeekInYear : %u",pReadWriteTime->sDayTime.usNumWeekInYear);

		break;
		}
	}

	// on simule une réussite de lecture
	pReadWriteTime->usState = DEVIO_OK;
	// datation de la lecture de l'horloge équipement : seconde depuis le 1/1/1980
	time(&pReadWriteTime->sTime.ulTimeT);
	// milliseconde dans la seconde (simulée)
	pReadWriteTime->sTime.usMs = (pReadWriteTime->sTime.usMs + 1) % 1000 ;
	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n      Time %lu (sec) %u (ms)",pReadWriteTime->sTime.ulTimeT,
											 pReadWriteTime->sTime.usMs) ;

	// initialisation des statuts en retour
	pReadWriteTime->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadWriteTime->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;



return(usErreur);
}

USHORT usCmpRead;

USHORT DevIOSimulReadData(USHORT usRid,PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
UCHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];

	
	for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
	{
		// on simule une réussite de lecture
		pReadData->sObject[usCmp].usState = DevIoSimulEIState(NULL,pReadData->sObject[usCmp].hHandle);

		DevIOGetDescription(NULL,pReadData->sObject[usCmp].hHandle, 
											pszDescription);

		DevIoSimulValue(pReadData->sObject[usCmp].usType,
											&pReadData->sObject[usCmp].sValue);
		// mise à l'heure : seconde depuis le 1/1/1980
		time(&pReadData->sObject[usCmp].sTime.ulTimeT);
		// milliseconde dans la seconde (simulée)
		pReadData->sObject[usCmp].sTime.usMs = 
								(pReadData->sObject[usCmp].sTime.usMs + 1) % 1000 ;
		
	}

	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	
return(usErreur);
}

USHORT DevIOSimulWriteData(USHORT usRid,PDEVIO_SRV_WRITE pWriteData, USHORT usLengthReq)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
UCHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
//USHORT usNbOctets;
ULONG ulSize;

PDEVIO_SRV_SEND psTrame;

	for(usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
	{

		DevIOGetDescription(NULL,pWriteData->sObject[usCmp].hHandle, 
											pszDescription);

		// on simule une réusite d'écriture
		pWriteData->sObject[usCmp].usState = DEVIO_OK;
		// mise à l'heure : seconde depuis le 1/1/1980
		time(&pWriteData->sObject[usCmp].sTime.ulTimeT);
		// milliseconde dans la seconde (simulée)
		pWriteData->sObject[usCmp].sTime.usMs = 
								(pWriteData->sObject[usCmp].sTime.usMs + 1) % 1000 ;
		
	}

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pWriteData->sHeader.aucChannelInterface,NULL);
	
	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		
		// simuler un identifiant propre à l'interface équipement pour association du ACK sur 
		// le SEND

		// on crée une requête d'émission pour le canal. La requête est de type DEVIO_SRV_SEND
		// suivie de la trame qui est constituée comme suit :
			// 0x55
			// usLengthReq (sur deux octet)
			// 0x55
			// la requête complète DEVIO_SRV_WRITE
			// le checksum

		// soit une longueur de sizeof(DEVIO_SRV_SEND) + 1 + sizeof(usLengthReq) + 1 + usLengthReq + 2
		ulSize = /*sizeof(DEVIO_SRV_SEND) + 4 + sizeof(pWriteData->sObject[0].sValue.sBuffer.usLength) +*/ pWriteData->sObject[0].sValue.sBuffer.usLength ;

		psTrame = (PDEVIO_SRV_SEND) DevIOMemAlloc(ulSize);

		if(psTrame)
		{
			/*psTrame->abyFrame[0] = 0x55 ; // fanion de tête
			*((PUSHORT)(&(psTrame->abyFrame[1]))) = pWriteData->sObject[0].sValue.sBuffer.usLength ; // longueur de la requête
			psTrame->abyFrame[3] = 0x55 ; // fanion de fin de header longueur*/
			//memcpy(&(psTrame->abyFrame[4]),pWriteData->sObject[0].sValue.sBuffer.pvData,pWriteData->sObject[0].sValue.sBuffer.usLength);
			//psTrame->abyFrame[2+sizeof(pWriteData->sObject[0].sValue.sBuffer.usLength)+ pWriteData->sObject[0].sValue.sBuffer.usLength] = (USHORT)0 ; //checksum
			
			strcpy(psTrame->abyFrame, pWriteData->sObject[0].sValue.sBuffer.pvData);

			// adresse du canal sur lequel l'interface canal doit émettre
			strcpy(psTrame->aucChannelAddress,pWriteData->sHeader.aucChannelAddress);

			// nombre d'octets à émettre : fanions + longeurs des données + données + CK
			psTrame->ulNumberOfByte = /*4 + sizeof(pWriteData->sObject[0].sValue.sBuffer.usLength) +*/ pWriteData->sObject[0].sValue.sBuffer.usLength ;

			// nombre réel émis, en retour si ACK demandé
			psTrame->ulNumberOfByteSend = 0 ;

			// dump écran de la requête Ajout CF 02/02/05
			DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_SEND_WITH_ACK,psTrame);

			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSend(pWriteData->sHeader.aucChannelInterface,
									DEVIO_RID_SEND_WITH_ACK,
									psTrame,usLengthReq,DEVIO_PRIORITY_HIGHT );

			DevIOMemFree( (PCHAR) psTrame );

			pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nErreur d'allocation...");
			pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
		}

	}

	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.usBoard = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

return(usErreur);
}



USHORT DevIoSimulReadWriteFile(USHORT usRid,PDEVIO_SRV_FILE pReqFile)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
USHORT usNbOctets;
struct sTrameEmise{				// définition d'un trame émise
	DEVIO_SRV_SEND sInfos;
	CHAR		   abyData[MAX_PATH];	// réservation des octets utiles à la trame
	}sTrame;

	memset(&sTrame,0,sizeof(sTrame));

	// on change la date pour simuler un changement d'opération fichier
	time(&pReqFile->sFile.ulLastAccessTime);
	// on change la taille pour simuler un changement d'opération fichier
	pReqFile->sFile.ulSize +=1024;
	
	
	for(usCmp = 0 ; usCmp < pReqFile->usNumberOfData ; usCmp++)
	{
		// on simule une réusite d'écriture
		pReqFile->sObject[usCmp].usState = DEVIO_OK;
		// mise à l'heure : seconde depuis le 1/1/1980
		time(&pReqFile->sObject[usCmp].sTime.ulTimeT);
		// milliseconde dans la seconde (simulée)
		pReqFile->sObject[usCmp].sTime.usMs = 
								(pReqFile->sObject[usCmp].sTime.usMs + 1) % 1000 ;
		
	}

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pReqFile->sHeader.aucChannelInterface,NULL);
	
	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		
		// simuler un identifiant propre à l'interface équipement pour association du ACK sur 
		// le SEND
		//sTrame.sInfos.sHeader.usClientRid = DevIoContext.usCmpSend++ ;

		strcpy(sTrame.sInfos.aucChannelAddress,pReqFile->sHeader.aucChannelAddress);
		// pour simulation, une trame textuelle
		usNbOctets = sprintf(sTrame.sInfos.abyFrame,
							"Fichier <%s><%s>  Eq %s Bloc %s Object0 %s NbData %u", 
							pReqFile->sFile.aucDirFileSource,
							pReqFile->sFile.aucDirFileEquipment,
							pReqFile->aucEquipmentAddress,pReqFile->aucBlocAddress,
							pReqFile->sObject[0].aucAddress,pReqFile->usNumberOfData);
		// nombre d'octets à émettre
		sTrame.sInfos.ulNumberOfByte = usNbOctets;
		sTrame.sInfos.ulNumberOfByteSend = 0 ;

		// dump écran de la requête Ajout CF 02/02/05
		DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_SEND_WITH_ACK,&sTrame);

		// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
		usErreur = DevIOReqSend(pReqFile->sHeader.aucChannelInterface,
								DEVIO_RID_SEND_WITH_ACK,
								&sTrame,sizeof(sTrame),DEVIO_PRIORITY_HIGHT );
	}

	// initialisation des statuts en retour
	pReqFile->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqFile->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

return(usErreur);
}

VOID DevIoSimulIOControlUnsollicited(USHORT usRid,PDEVIO_SRV_IOCTRL pReqIoCtrl,USHORT usLength)
{
	//  on simul un IO CLass DEVIO_RID
	//  fonction DEVIO_RID_UNSOLLICITED_FILE

	pReqIoCtrl->sIoCtrl.usClass = DEVIO_RID ;
	pReqIoCtrl->sIoCtrl.usFunction = DEVIO_RID_UNSOLLICITED_FILE;

	// dump écran de la requête Ajout CF 02/02/05
	DevIOScreenReq(DEVIO_UNSOLLICITED, usRid,pReqIoCtrl);

	DevIOReqSend(DevIoContext.aucServerName,
				usRid,pReqIoCtrl,usLength,DEVIO_PRIORITY_HIGHT);

}


USHORT DevIoSimulIOControl(USHORT usRid,PDEVIO_SRV_IOCTRL pReqIoCtrl)
{
USHORT usErreur=DEVIO_OK;
USHORT usCmp;
PCHAR pcOctet;
USHORT usNbOctets;
struct sTrameEmise{				// définition d'un trame émise
	DEVIO_SRV_SEND sInfos;
	CHAR		   abyData[MAX_PATH];	// réservation des octets utiles à la trame
	}sTrame;

	memset(&sTrame,0,sizeof(sTrame));

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Données en entrée\n");
	// pour le test, données sous forme d'octets
	pcOctet = pReqIoCtrl->sIoCtrl.pvInput ;

	for(usCmp = 0 ; usCmp < pReqIoCtrl->sIoCtrl.usInputLength ; usCmp++)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"[%x]",pcOctet[usCmp]) ;
	}

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Données en sortie\n");
	// pour le test, données de sortie en octets
	pcOctet = pReqIoCtrl->sIoCtrl.pvOutput ;

	for(usCmp = 0 ; usCmp < pReqIoCtrl->sIoCtrl.usOutputLength ; usCmp++)
	{
		// simulation de valeurs
		pcOctet[usCmp] += (CHAR)GetTickCount(); 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"[%x]",pcOctet[usCmp]) ;	
	}


	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pReqIoCtrl->sHeader.aucChannelInterface,NULL);
	
	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		
		// simuler un identifiant propre à l'interface équipement pour association du ACK sur 
		// le SEND
		//sTrame.sInfos.sHeader.usClientRid = DevIoContext.usCmpSend++ ;

		strcpy(sTrame.sInfos.aucChannelAddress,pReqIoCtrl->sHeader.aucChannelAddress);
		// pour simulation, une trame textuelle
		usNbOctets = sprintf(sTrame.sInfos.abyFrame,
							"IO CTRL <%u><%u>  Eq <%s>", 
							pReqIoCtrl->sIoCtrl.usClass,
							pReqIoCtrl->sIoCtrl.usFunction,pReqIoCtrl->aucEquipmentAddress);

		// nombre d'octets à émettre
		sTrame.sInfos.ulNumberOfByte = usNbOctets;
		sTrame.sInfos.ulNumberOfByteSend = 0 ;

		// dump écran de la requête Ajout CF 02/02/05
		DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_SEND_WITH_ACK,&sTrame);

		// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
		usErreur = DevIOReqSend(pReqIoCtrl->sHeader.aucChannelInterface,
								DEVIO_RID_SEND_WITH_ACK,
								&sTrame,sizeof(sTrame),DEVIO_PRIORITY_HIGHT );
	}

return(usErreur);
}


USHORT DevIoSimulReadWriteHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
	for(usCmp = 0 ; usCmp < pReqHisto->usNumberOfData ; usCmp++)
	{
		pReqHisto->sObject[usCmp].usState = DEVIO_OK;
		// mise à l'heure : seconde depuis le 1/1/1980
		time(&pReqHisto->sObject[usCmp].sTime.ulTimeT);
		// milliseconde dans la seconde (simulée)
		pReqHisto->sObject[usCmp].sTime.usMs = 
								(pReqHisto->sObject[usCmp].sTime.usMs + 1) % 1000 ;
		
	}

		// initialisation des statuts en retour
	pReqHisto->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqHisto->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

return(usErreur);
}


VOID DevIOSimulUnsollocited(VOID)
{
CHAR cTouche;
	// simulation a la demande, par appui touche
	if(kbhit())
	{
		cTouche = getch();

		switch(cTouche)
		{
		case 'r':
		case 'R':
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n !!! Emission de données non sollicitées...\n");
			
			// dump écran de la requête Ajout CF 02/02/05
			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,DevioUnsollicitedData.pReadData);

			// on simule des données non sollicitées, derrière l'écriture
			DevIOReqSend(DevIoContext.aucServerName,
										DEVIO_RID_UNSOLLICITED_READ,
										DevioUnsollicitedData.pReadData,
										DevioUnsollicitedData.usLength,
										DEVIO_PRIORITY_MIDLE_HIGHT);
			break;
		}
	}
}


VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

		DevIOScreenSet(TRUE); // à l'init on force l'affichage
		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		//Beep(500,10000);
		while(usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucServerName,Argv[usCmp+1]);
				

				usCmp += 1 ;
				//Beep(200,1000);
			}

			if(stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(DevIoContext.aucInternalName,DevIoContext.aucServerName);
				
				usCmp += 1 ;
				//Beep(200,1000);
			}

			if(stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				DevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
				//Beep(200,1000);
			}

			if(stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				DevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
				//Beep(200,1000);
			}
		usCmp += 1 ;	
		}

 		//  version 
		DevIOScreenMsg(DEVIO_SCR_RED,"\n(c) TECHNILOG 1999-2005 - Simulation Equipement %s",pszSimulEIVersion);

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Interface Equipement <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
					DevIoContext.aucInternalName,
					DevIoContext.hHandle,DevIoContext.usInterfaceNumber,
					DevIOStatus2Text(usError));


		if(!usError)
		{

			do{

				if(kbhit())
				{
					DevIoEISimulMenu();
				}
				
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(DevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(DevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST,usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOSimulInterfaceEquipmentInitialisation(pRequest);
								
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non
								DevIOScreenSet(DevIoContext.bScreen);

								break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								break;
							case DEVIO_RID_READ :
								DevIOSimulReadData(usRid,pRequest);
								// la requête est mémoriser ppour être émise par suite en 
								// non sollicité, pour simulation.
								DevIOSimulUnsollicitedData(pRequest,usLength);
								break ;
							case DEVIO_RID_WRITE :
								DevIOSimulWriteData(usRid,pRequest, usLength);
								DevIOSimulUnsollocited();
								break ;
							case DEVIO_RID_READ_DAYTIME:		
							case DEVIO_RID_WRITE_DAYTIME:		
								DevIOSimulReadWriteDateTime(usRid,pRequest);
								break ;
							case DEVIO_RID_FILE:			
								DevIoSimulReadWriteFile(usRid,pRequest);
								break ;
							case DEVIO_RID_HISTORICAL:		
								DevIoSimulReadWriteHistoricalData(usRid,pRequest);
								break ;

							case DEVIO_RID_IOCTRL :
								DevIoSimulIOControl(usRid,pRequest);						

								// simulation d'un non sollicité
								//DevIoSimulIOControlUnsollicited(usRid,pRequest,usLength);													
								break ;
							
							case DEVIO_RID_STOP :
								// arret de DevIO
								DevIOScreenMsg(DEVIO_SCR_RED,"\n\n Arret dans 3 secondes............");
								Sleep(3000);
								usError = DEVIO_NO_OK; 
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut

								break;
							}

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
													
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);


						}
						
						DevIOMemFree(pRequest);
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


			// on se désenregistre de DEVIO.
			DevIOClose();

		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

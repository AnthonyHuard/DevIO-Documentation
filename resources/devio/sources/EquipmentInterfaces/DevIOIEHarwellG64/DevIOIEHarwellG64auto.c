/////////////////////////////////////////////////////////////////////////////////
// NOM DU FICHIER: DevIOIEHarwellG64.c
//								
//   COMMENTAIRES:				
//
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) LabsElectronic
//
/////////////////////////////////////////////////////////////////////////////////
#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEHarwellG64.h"


// Action Automates
extern INT  ActEmetCmdRead(PVOID);
extern INT	ActEmetCmdWrite(PVOID);
extern INT  ActIllegal(PVOID);
extern INT	ActEmpileReq(PVOID);
extern INT	ActReponseRead(PVOID);
extern INT	ActReEmetCmdRead(PVOID);
extern INT  ActErrorReponseRead(PVOID);
extern INT  ActReponseWrite(PVOID);
extern INT  ActReEmetCmdWrite(PVOID);
extern INT  ActErrorReponseWrite(PVOID);

extern USHORT GetCrc(PUCHAR pszBuffer,INT count);

extern DEVIO_CONTEXT DevIoContext;
extern PDEVIO_CHANNEL_G64 pCtxChannelG64;  //contexte des voix de communication
extern USHORT		G_NumberOfChannelG64;	//nombre de contexte par voix


// automate d'état de la lecture
DEVIO_STATEMACHINE_TRANSITIONS Transitions[MAX_ETATS * MAX_EVTS] =
	{

	//Etat de départ : ATT_NEUTRE							
	{ATT_REPONSE_READ	,	 ActEmetCmdRead	},		//EVT_CMD_READ
	{ATT_REPONSE_WRITE	,	 ActEmetCmdWrite},		//EVT_CMD_WRITE
	{ATT_NEUTRE			,	 ActIllegal},			//EVT_REPONSE
	{ATT_NEUTRE			,    ActIllegal},           //EVT_TIMEOUT_RESPONSE
	{ATT_NEUTRE			,    ActIllegal},           //EVT_MAX_REPRISE,

	//Etat de départ : ATT_REPONSE_READ							
	{ATT_REPONSE_READ	,	 ActEmpileReq},			//EVT_CMD_READ
	{ATT_REPONSE_READ	,	 ActEmpileReq},			//EVT_CMD_WRITE
	{ATT_NEUTRE			,	 ActReponseRead},		//EVT_RESPONSE
	{ATT_REPONSE_READ	,    ActReEmetCmdRead},		//EVT_TIMEOUT_RESPONSE
	{ATT_NEUTRE			,    ActErrorReponseRead},  //EVT_MAX_REPRISE,

	//Etat de départ : ATT_REPONSE_WRITE							
	{ATT_REPONSE_WRITE	,	 ActEmpileReq},			//EVT_CMD_READ
	{ATT_REPONSE_WRITE	,	 ActEmpileReq},			//EVT_CMD_WRITE
	{ATT_NEUTRE			,	 ActReponseWrite},		//EVT_RESPONSE
	{ATT_REPONSE_WRITE	,    ActReEmetCmdWrite},		//EVT_TIMEOUT_RESPONSE
	{ATT_NEUTRE			,    ActErrorReponseWrite},  //EVT_MAX_REPRISE,

};

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole TBOX							*
 *	 Nom Fonction			: InitAutomates									*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:  Initialisation des automates lecture et ecriture     *
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *		-INT	AUTOM_OK													*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
VOID	InitAutomates(USHORT	usCmp )
{
	// initialisation de l'automate
	/*AutoInit(	&CtxProto.DescAuto,
				Transitions,
				MAX_ETATS,
				MAX_EVTS,
				NULL,ATT_NEUTRE,NULL);*/

	DevIOStateMachineSetup(	&(pCtxChannelG64[usCmp].hStateMachine),
                			Transitions,
							MAX_ETATS,
                			MAX_EVTS,
							NULL,
                			ATT_NEUTRE,
							(PVOID) usCmp);
                			//&pCtxChannelG64[usCmp]);

}

/***F0***********************************************************************
  *	 Nom Module/Sous Module : Protocole RECITEL								*
 *	 Nom Module/Sous Module : 												*
 *	 Nom Fonction			: DepileReq										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:  Dépilement des requêtes								*
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
BOOL	DepileReq (PDEVIO_CHANNEL_G64       pCtxChG64,P_DEVIO_SRV_REQUEST_BIG pDepileRequest)
{
	BOOL			bRet=FALSE;
	USHORT			usError;
	ULONG			ulenght;
	USHORT			usPriority;


	ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);

//	printf("\n*********************** DEBUT DepileReq %d ***********************************\n",++usCpt);
	usError = DevIOListGet(pCtxChG64->ulPile,&usPriority,&ulenght,(PVOID) pDepileRequest);

	if(!usError)
		bRet = TRUE;


	

//	printf("\n*********************** FIN DepileReq %d ***********************************\n",usCpt);

	return bRet;
}
/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIORecitel_fonction							*
*	 Nom Fonction			: DevIORecitelDepileRequest								*
*																			*
*****************************************************************************
*																			*
*	 Description  :		Fonction qui dépile la liste de requetes d'un		*
*						abonné par Priorité de requete et renvoi à la		*
*						boîte à lettres du protocole la requetes retirée	*
*															                *
*	 Valeurs de retour : STATUS DEVIO										*
*																			*
*	 paramètres d'appel :                                                   *
*	- usPort : Numéro du port.												*
*   - pucBuffer: Buffer de reception										*
*   - usLong : Longueur de la trame.										*
*	- usStatut : Statut de la reception										*
*																			*
*	Technilog - Gif Sur Yvette -    J.RITOU	      11/12/2002				*
*																			*
*****F1**********************************************************************
*																			*
*	 Pseudo code de la fonction :											*
*																			*
*****F2*********************************************************************/
VOID DevIOG64DepileAllRequest(PDEVIO_CHANNEL_G64       pCtxChG64)
{


	DEVIO_SRV_REQUEST_BIG strRequest;
	PDEVIO_SRV_WRITE pReadWriteData;
	USHORT usCmp;



	while(DepileReq(pCtxChG64,&strRequest))
	{
		
		switch(strRequest.usRid)
		{
			
			case DEVIO_RID_READ:
			case DEVIO_RID_WRITE:

				pReadWriteData = (PDEVIO_SRV_WRITE) strRequest.pvRequest;
	
				//pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
				{
					pReadWriteData->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
					// Datation courante			
					
				}

				DevIOReqSend(DevIoContext.aucServerName, //nom de l'éxécutable
									strRequest.usRid,
									strRequest.pvRequest,
									strRequest.usLength,
									DEVIO_PRIORITY_HIGHT);
			break;
			default:
			break;		
		}
		DevIOMemFree((PCHAR) strRequest.pvRequest);
	}

}
/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIORecitel_fonction							*
*	 Nom Fonction			: DevIORecitelDepileRequest								*
*																			*
*****************************************************************************
*																			*
*	 Description  :		Fonction qui dépile la liste de requetes d'un		*
*						abonné par Priorité de requete et renvoi à la		*
*						boîte à lettres du protocole la requetes retirée	*
*															                *
*	 Valeurs de retour : STATUS DEVIO										*
*																			*
*	 paramètres d'appel :                                                   *
*	- usPort : Numéro du port.												*
*   - pucBuffer: Buffer de reception										*
*   - usLong : Longueur de la trame.										*
*	- usStatut : Statut de la reception										*
*																			*
*	Technilog - Gif Sur Yvette -    J.RITOU	      11/12/2002				*
*																			*
*****F1**********************************************************************
*																			*
*	 Pseudo code de la fonction :											*
*																			*
*****F2*********************************************************************/
VOID DevIOG64DepileRequest(PDEVIO_CHANNEL_G64       pCtxChG64)
{


	DEVIO_SRV_REQUEST_BIG strRequest;
	



	if(DepileReq(pCtxChG64,&strRequest))
	{

		DevIOScreenMsg(DEVIO_SCR_GREEN,"\n-> Depile request for channel : <%s> (calladdress : <%s>)",
								pCtxChG64->aucChannelAddress,
								pCtxChG64->aucEquipmentCallAddress);	

		DevIOReqSend(DevIoContext.aucInternalName, //nom de l'éxécutable
						 strRequest.usRid,
						 strRequest.pvRequest,
						 strRequest.usLength,
						 DEVIO_PRIORITY_HIGHT);

		DevIOMemFree((PCHAR) strRequest.pvRequest);

	}

}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIORecitel_fonction							*
*	 Nom Fonction			: EmpileReq								*
*																			*
*****************************************************************************
*																			*
*	 Description  :		Empile les reequetes du serveur qui ne peuvent être *
*						traitées dans l'état de l'automate					*
*															                *
*	 Valeurs de retour : STATUS DEVIO										*
*																			*
*	 paramètres d'appel :                                                   *
*	- usPort : Numéro du port.												*
*   - pucBuffer: Buffer de reception										*
*   - usLong : Longueur de la trame.										*
*	- usStatut : Statut de la reception										*
*																			*
*	Technilog - Gif Sur Yvette -    J.RITOU	      11/12/2002				*
*																			*
*****F1**********************************************************************
*																			*
*	 Pseudo code de la fonction :											*
*																			*
*****F2*********************************************************************/
BOOL EmpileReq (PDEVIO_CHANNEL_G64       pCtxChG64)
{
	BOOL			bRet=FALSE;
	USHORT			usError;
	DEVIO_SRV_REQUEST_BIG strRequest;
	ULONG ulLenght;


	strRequest.pvRequest	=	pCtxChG64->pTempRequest;
	strRequest.usLength		=   pCtxChG64->usTempLength; 
	strRequest.usPriority	=	pCtxChG64->usTempPriority; 
	strRequest.usRid		=	pCtxChG64->usTempRid; 
	
	ulLenght = sizeof(DEVIO_SRV_REQUEST_BIG);
	//printf("\n*********************** DEBUT EmpileReq %d ***********************************\n",++usCpt);

	usError = DevIOListSet(pCtxChG64->ulPile,0,ulLenght,&strRequest);

	if(!usError)
		bRet = TRUE;

	

	


//	printf("\n*********************** FIN EmpileReq %d ***********************************\n",usCpt);

	return bRet;
}


INT	ActIllegal(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_INHIBIT;

	DevIOScreenMsg(DEVIO_SCR_RED,"ActIllegal");
	Beep(500,500);

	return(iEvt);
}

INT	ActEmpileReq(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	//	PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;
	
	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	//on empile la requete
	if(EmpileReq( &pCtxChannelG64[usCmpChannel]))
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\n-> empile request channel : <%s> (calladdress : <%s>)",
								pCtxChannelG64[usCmpChannel].aucChannelAddress,
								pCtxChannelG64[usCmpChannel].aucEquipmentCallAddress);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nERREUR empile request channel: <%s> (calladdress : <%s>)",
								pCtxChannelG64[usCmpChannel].aucChannelAddress,
								pCtxChannelG64[usCmpChannel].aucEquipmentCallAddress);		
	}

	return(iEvt);
}
USHORT G64foundAddress(PDEVIO_SRV_WRITE pReadWriteData,PSZ pszSource, PSZ pszDestin)
{
USHORT usErreur=DEVIO_OK;
PSZ pszString;
	if(strlen(pReadWriteData->aucEquipmentAddress) == 4)
	{
		memcpy(pszDestin,pReadWriteData->aucEquipmentAddress,4);
	}
	else
	{
		memcpy(pszDestin,ADD_DEFAULT,4);
	}
	pszString = strstr(pReadWriteData->aucEquipmentParameters,PARAM_SOURCE);
	if(pszString)
	{
		memcpy(pszSource,&pszString[strlen(PARAM_SOURCE)],4);
	}
	else
	{
		memcpy(pszSource,ADD_SOURCE,4);
	}
	return(usErreur);
}
USHORT G64foundCmdType(PDEVIO_SRV_WRITE pReadWriteData,USHORT usRid,PBYTE pbyCmd,PBYTE pbyParam, CHAR cSondeType)
{
USHORT usErreur = DEVIO_OK;//DEVIO_BAD_OBJECT;

	switch(usRid)
	{
		case DEVIO_RID_READ :
			if(strcmp(pReadWriteData->aucBlocAddress,ADR_G64_SUMMARY_REPORT)==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x15;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x15;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if( (strcmp(pReadWriteData->aucBlocAddress,ADR_G64_GET_INSTRUMENT_ID)==0)||
					 (strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_GET_INSTRUMENT_ID,strlen(ADR_G64_GET_INSTRUMENT_ID))==0) )
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x10;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x10;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_PARAMETER_XX,strlen(ADR_G64_PARAMETER_XX))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = (BYTE) atoi(&pReadWriteData->sObject[0].aucAddress[strlen(ADR_G64_PARAMETER_XX)]);
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = (BYTE) atoi(&pReadWriteData->sObject[0].aucAddress[strlen(ADR_G64_PARAMETER_XX)]);
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOW_ALARM,strlen(ADR_G64_P_LOW_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x00;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x00;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_ALERT_ALARM,strlen(ADR_G64_P_ALERT_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x01;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x01;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_ALARM_DELAY,strlen(ADR_G64_P_HIGH_ALARM_DELAY))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0A;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x0A;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_ALARM,strlen(ADR_G64_P_HIGH_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x02;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x02;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DETECTION_FACTOR,strlen(ADR_G64_P_DETECTION_FACTOR))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x03;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x03;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DETECOR_FAULT_DELAY,strlen(ADR_G64_P_DETECOR_FAULT_DELAY))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0B;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x35;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CHART_RECORDER_DECADES,strlen(ADR_G64_P_CHART_RECORDER_DECADES))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0C;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x0C;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_SERIAL_NUMBER,strlen(ADR_G64_P_SERIAL_NUMBER))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0D;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x0D;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_NODE_NAME,strlen(ADR_G64_P_NODE_NAME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0E;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x0E;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MONITOR_MODE,strlen(ADR_G64_P_MONITOR_MODE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x0F;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x0F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOW_RESPONSE,strlen(ADR_G64_P_LOW_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x1E;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x1E;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_ALERT_RESPONSE,strlen(ADR_G64_P_ALERT_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x1F;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x1F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_RESPONSE,strlen(ADR_G64_P_HIGH_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x20;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x20;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MAINS_FAIL_RESPONSE,strlen(ADR_G64_P_MAINS_FAIL_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x21;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x21;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_FAULT_RESPONSE,strlen(ADR_G64_P_FAULT_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x22;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x22;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CALIBRATION_FACTOR,strlen(ADR_G64_P_CALIBRATION_FACTOR))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x08;
					*pbyParam = 0x62;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x62;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}

			// version B
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOCAL_BAUD_RATE,strlen(ADR_G64_P_LOCAL_BAUD_RATE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x23;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_NETWORK_BAUD_RATE,strlen(ADR_G64_P_NETWORK_BAUD_RATE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x24;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_INSTRUMENT_TYPE,strlen(ADR_G64_P_INSTRUMENT_TYPE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x25;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MEASUREMENT_UNITS,strlen(ADR_G64_P_MEASUREMENT_UNITS))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x26;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DEAD_TIME,strlen(ADR_G64_P_DEAD_TIME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x27;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_OFFSET,strlen(ADR_G64_P_OFFSET))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x28;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_AVERAGING_TIME,strlen(ADR_G64_P_AVERAGING_TIME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x29;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_EEPROM_VERSION,strlen(ADR_G64_P_EEPROM_VERSION))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x2A;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_INITIALISE_EEPROM,strlen(ADR_G64_P_INITIALISE_EEPROM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x2B;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MESSAGE_PREAMBLE,strlen(ADR_G64_P_MESSAGE_PREAMBLE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x2F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CHART_RECORDER_START_DECADE,strlen(ADR_G64_P_CHART_RECORDER_START_DECADE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x32;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_BATTERY_ON_OFF,strlen(ADR_G64_P_BATTERY_ON_OFF))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x08;
					*pbyParam = 0x34;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}

			else
			{
				usErreur = DEVIO_BAD_OBJECT;
			}
			
			break ;

		case DEVIO_RID_WRITE :
			if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_RESET_INSTRUMENT,strlen(ADR_G64_RESET_INSTRUMENT))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x01;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x01;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}

			//version B
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_ENTER_CONFIG_MODE,strlen(ADR_G64_ENTER_CONFIG_MODE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x02;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_EXIT_CONFIG_MODE,strlen(ADR_G64_EXIT_CONFIG_MODE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x03;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}

			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_PARAMETER_XX,strlen(ADR_G64_PARAMETER_XX))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = (BYTE) atoi(&pReadWriteData->sObject[0].aucAddress[strlen(ADR_G64_PARAMETER_XX)]);
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = (BYTE) atoi(&pReadWriteData->sObject[0].aucAddress[strlen(ADR_G64_PARAMETER_XX)]);
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOW_ALARM,strlen(ADR_G64_P_LOW_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x00;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x00;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_ALERT_ALARM,strlen(ADR_G64_P_ALERT_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x01;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x01;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_ALARM_DELAY,strlen(ADR_G64_P_HIGH_ALARM_DELAY))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0A;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x0A;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_ALARM,strlen(ADR_G64_P_HIGH_ALARM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x02;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x02;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DETECTION_FACTOR,strlen(ADR_G64_P_DETECTION_FACTOR))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x03;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x03;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DETECOR_FAULT_DELAY,strlen(ADR_G64_P_DETECOR_FAULT_DELAY))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0B;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x35;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CHART_RECORDER_DECADES,strlen(ADR_G64_P_CHART_RECORDER_DECADES))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0C;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x0C;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_SERIAL_NUMBER,strlen(ADR_G64_P_SERIAL_NUMBER))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0D;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x0D;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_NODE_NAME,strlen(ADR_G64_P_NODE_NAME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0E;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x0E;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MONITOR_MODE,strlen(ADR_G64_P_MONITOR_MODE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x0F;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x0F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOW_RESPONSE,strlen(ADR_G64_P_LOW_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x1E;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x1E;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}	
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_ALERT_RESPONSE,strlen(ADR_G64_P_ALERT_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x1F;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x1F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_HIGH_RESPONSE,strlen(ADR_G64_P_HIGH_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x20;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x20;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MAINS_FAIL_RESPONSE,strlen(ADR_G64_P_MAINS_FAIL_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x21;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x21;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_FAULT_RESPONSE,strlen(ADR_G64_P_FAULT_RESPONSE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					*pbyCmd = 0x09;
					*pbyParam = 0x22;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x22;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}

			// version B
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CALIBRATION_FACTOR,strlen(ADR_G64_P_CALIBRATION_FACTOR))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x62;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_LOCAL_BAUD_RATE,strlen(ADR_G64_P_LOCAL_BAUD_RATE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x23;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_NETWORK_BAUD_RATE,strlen(ADR_G64_P_NETWORK_BAUD_RATE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x24;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_INSTRUMENT_TYPE,strlen(ADR_G64_P_INSTRUMENT_TYPE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x25;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MEASUREMENT_UNITS,strlen(ADR_G64_P_MEASUREMENT_UNITS))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x26;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DEAD_TIME,strlen(ADR_G64_P_DEAD_TIME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x27;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_OFFSET,strlen(ADR_G64_P_OFFSET))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x28;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_AVERAGING_TIME,strlen(ADR_G64_P_AVERAGING_TIME))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x29;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_EEPROM_VERSION,strlen(ADR_G64_P_EEPROM_VERSION))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x2A;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_INITIALISE_EEPROM,strlen(ADR_G64_P_INITIALISE_EEPROM))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x2B;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_MESSAGE_PREAMBLE,strlen(ADR_G64_P_MESSAGE_PREAMBLE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x2F;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_CHART_RECORDER_START_DECADE,strlen(ADR_G64_P_CHART_RECORDER_START_DECADE))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x32;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else if(strncmp(pReadWriteData->sObject[0].aucAddress,ADR_G64_P_BATTERY_ON_OFF,strlen(ADR_G64_P_BATTERY_ON_OFF))==0)
			{
				switch (cSondeType)
				{
				case PROBE_TYPE_A:
					usErreur = DEVIO_NOT_SUPPORTED;
					break;

				case PROBE_TYPE_B:
					*pbyCmd = 0x09;
					*pbyParam = 0x34;
					break;

				default:
					usErreur = DEVIO_BAD_OBJECT;
					break;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_OBJECT;
			}
			
			break ;
	}
	return(usErreur);
}

INT ActEmetCmdRead(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_INHIBIT;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT usErreur;
	BYTE   byCommandeCode;
	BYTE   byParammeterCode;
	BYTE   byCount;
	USHORT usIndice;
	USHORT  usCRC;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	pCtxChannelG64[usCmpChannel].pReadWriteData = (PDEVIO_SRV_WRITE) pCtxChannelG64[usCmpChannel].pTempRequest;
	pCtxChannelG64[usCmpChannel].usRid = pCtxChannelG64[usCmpChannel].usTempRid;
	pCtxChannelG64[usCmpChannel].usPriority = pCtxChannelG64[usCmpChannel].usTempPriority;
	pCtxChannelG64[usCmpChannel].usLength = pCtxChannelG64[usCmpChannel].usTempLength;

	DevIOScreenReq(DEVIO_REQUEST,pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);

	G64foundAddress(pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].aucSource,pCtxChannelG64[usCmpChannel].aucDestin);
	
	usErreur = G64foundCmdType(pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usRid,&byCommandeCode,&byParammeterCode, pCtxChannelG64[usCmpChannel].cSondeType);

	if(!pCtxChannelG64[usCmpChannel].bLogon)
	{
		//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		usErreur = DEVIO_NO_BD_REFRESH;
	}

	if(!usErreur)
	{
		memset(pCtxChannelG64[usCmpChannel].aucTrameSend,0,MAX_CAR_TRAME);
		pCtxChannelG64[usCmpChannel].aucTrameSend[0] = ST;
		memcpy(&pCtxChannelG64[usCmpChannel].aucTrameSend[1],pCtxChannelG64[usCmpChannel].aucSource,4);
		memcpy(&pCtxChannelG64[usCmpChannel].aucTrameSend[5],pCtxChannelG64[usCmpChannel].aucDestin,4);
		pCtxChannelG64[usCmpChannel].byMNo++;
		pCtxChannelG64[usCmpChannel].aucTrameSend[9] = pCtxChannelG64[usCmpChannel].byMNo;

		
		usIndice = 10;

		if((byCommandeCode == 0x15)||
		   (byCommandeCode == 0x10)	)	
		{
			byCount = 0;
			pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCount;
			pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCommandeCode;
		}
		else if(byCommandeCode == 0x08)
		{
			byCount = 1;
			pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCount;
			pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCommandeCode;
			pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byParammeterCode;	
		}
		usCRC = GetCrc(pCtxChannelG64[usCmpChannel].aucTrameSend,usIndice);
		pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = usCRC/256;
		pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = usCRC%256;
		pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = END;

		pCtxChannelG64[usCmpChannel].usLenTrameSend = usIndice;
		pCtxChannelG64[usCmpChannel].usLenTrameReceive = 0;

		pCtxChannelG64[usCmpChannel].usRetry=0;

		Sleep(pCtxChannelG64[usCmpChannel].iInterSend);

		usErreur = DevIOLnkSend(pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelInterface, 
						   pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelAddress,
						   pCtxChannelG64[usCmpChannel].pReadWriteData->aucEquipmentCallAddress,
						   DEVIO_RID_SEND_WITH_NO_ACK, pCtxChannelG64[usCmpChannel].usLenTrameSend,
						   pCtxChannelG64[usCmpChannel].aucTrameSend,0L);


	}
	if(usErreur)
	{
		_ftime( &sTimePtr );
		for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
		{
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
			// Datation courante			
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
		usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
		// dump de la réponse
		DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);
		DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	}
	else
	{
		iEvt = DEVIO_STATEMACHINE_OK;
		DevIOTimerStart(pCtxChannelG64[usCmpChannel].usIdxTimer,
						FALSE, // non périodique
						pCtxChannelG64[usCmpChannel].ulTimeOut);
	}

	return(iEvt);
}

INT ActReEmetCmdRead(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	//	PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	pCtxChannelG64[usCmpChannel].usLenTrameReceive = 0;

	Sleep(pCtxChannelG64[usCmpChannel].iInterSend);

	DevIOLnkSend(pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelInterface, 
						   pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelAddress,
						   pCtxChannelG64[usCmpChannel].pReadWriteData->aucEquipmentCallAddress,
						   DEVIO_RID_SEND_WITH_NO_ACK, pCtxChannelG64[usCmpChannel].usLenTrameSend,
						   pCtxChannelG64[usCmpChannel].aucTrameSend,0L);

	DevIOTimerStart(pCtxChannelG64[usCmpChannel].usIdxTimer,
						FALSE, // non périodique
						pCtxChannelG64[usCmpChannel].ulTimeOut);

	return(iEvt);
}
INT ActErrorReponseRead(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	USHORT usErreur;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;
	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	_ftime( &sTimePtr );

	usErreur = pCtxChannelG64[usCmpChannel].usErrorReceive;

	pCtxChannelG64[usCmpChannel].usErreurCom = usErreur;
	pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = usErreur;
	if(!pCtxChannelG64[usCmpChannel].bLogon)
	{
		//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		usErreur = DEVIO_NO_BD_REFRESH;
	}

	for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
	{
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
		// Datation courante			
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}
	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);


	usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
	
	DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	DevIOG64DepileRequest(&pCtxChannelG64[usCmpChannel]);

	
	return(iEvt);
}
INT ActReponseRead(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	USHORT usErreur;
	USHORT usLenData;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	if(pCtxChannelG64[usCmpChannel].aucTrameReceive[OFFSET_DATA] == 0x7E)
	{
		usErreur = DEVIO_OK;
	}
	/*else if((strncmp(pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[0].aucAddress,ADR_G64_P_DETECOR_FAULT_DELAY,strlen(ADR_G64_P_DETECOR_FAULT_DELAY))==0)&&
			(pCtxChannelG64[usCmpChannel].cSondeType == PROBE_TYPE_B))
	{
		// pb dans la sonde G64 type B
		// ACQ non renseigné, donc on l'ignore
		usErreur = DEVIO_OK;
	}*/
	else
	{
		usErreur =	DEVIO_ILLEGAL;
	}


	
	if(!usErreur)
	{
		usLenData = (USHORT) pCtxChannelG64[usCmpChannel].aucTrameReceive[OFFSET_COUNT];
		usErreur = DevIOPDUCommonDecoding(DEVIO_PDU_INTEL_CODING, 
											 DEVIO_MAX_IOTYPE,
											 usLenData,
											 &pCtxChannelG64[usCmpChannel].aucTrameReceive[OFFSET_DATA+1],
											 pCtxChannelG64[usCmpChannel].pReadWriteData);
	}
	
	_ftime( &sTimePtr );
	
	pCtxChannelG64[usCmpChannel].usErreurCom = DEVIO_OK;

	if(!pCtxChannelG64[usCmpChannel].bLogon)
	{
		//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		usErreur = DEVIO_NO_BD_REFRESH;
	}

	for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
	{
		if(usErreur)
		{
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
		}
		// Datation courante			
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}
	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);


	usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
	
	DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	DevIOG64DepileRequest(&pCtxChannelG64[usCmpChannel]);
	
	return(iEvt);
}

INT ActEmetCmdWrite(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_INHIBIT;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT usErreur;
	BYTE   byCommandeCode;
	BYTE   byParammeterCode;
	BYTE   byCount;
	USHORT usIndice;
	USHORT  usCRC;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	UCHAR   aucPDU[MAX_CAR_PDU];
	BOOL	bNotsend = FALSE;
	USHORT  usPDUSizeNeed;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	pCtxChannelG64[usCmpChannel].pReadWriteData = (PDEVIO_SRV_WRITE) pCtxChannelG64[usCmpChannel].pTempRequest;
	pCtxChannelG64[usCmpChannel].usRid = pCtxChannelG64[usCmpChannel].usTempRid;
	pCtxChannelG64[usCmpChannel].usPriority = pCtxChannelG64[usCmpChannel].usTempPriority;
	pCtxChannelG64[usCmpChannel].usLength = pCtxChannelG64[usCmpChannel].usTempLength;

	

	if(pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.usAcces != DEVIO_PERIODIC)
	{
		G64foundAddress(pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].aucSource,pCtxChannelG64[usCmpChannel].aucDestin);
		
		usErreur = G64foundCmdType(pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usRid,&byCommandeCode,&byParammeterCode, pCtxChannelG64[usCmpChannel].cSondeType);

		if(!pCtxChannelG64[usCmpChannel].bLogon)
		{
			//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			usErreur = DEVIO_NO_BD_REFRESH;
		}

		if(!usErreur)
		{
			memset(pCtxChannelG64[usCmpChannel].aucTrameSend,0,MAX_CAR_TRAME);
			memset(aucPDU,0,MAX_CAR_PDU);
			pCtxChannelG64[usCmpChannel].aucTrameSend[0] = ST;
			memcpy(&pCtxChannelG64[usCmpChannel].aucTrameSend[1],pCtxChannelG64[usCmpChannel].aucSource,4);
			memcpy(&pCtxChannelG64[usCmpChannel].aucTrameSend[5],pCtxChannelG64[usCmpChannel].aucDestin,4);
			pCtxChannelG64[usCmpChannel].byMNo++;
			pCtxChannelG64[usCmpChannel].aucTrameSend[9] = pCtxChannelG64[usCmpChannel].byMNo;

			
			usIndice = 10;

			if(byCommandeCode == 0x01)
			{
				if(pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[0].sValue.b != FALSE)
				{
					byCount = 0;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCount;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCommandeCode;
				}
				else
				{
					
					//on envoi pas la commande de reset
					bNotsend = TRUE;
					//ce n'est pas une erreur !
					usErreur = DEVIO_OK;
				}
			}
			else if(byCommandeCode == 0x09)
			{
				usErreur = DevIOPDUCommonEncoding(DEVIO_PDU_INTEL_CODING, DEVIO_INPUT_OUTPUT, 
												  pCtxChannelG64[usCmpChannel].pReadWriteData,
												  MAX_CAR_PDU,
												  aucPDU,
												  &usPDUSizeNeed );

				if(!usErreur)
				{
				
					byCount = (BYTE) (usPDUSizeNeed+1);
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCount;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCommandeCode;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byParammeterCode;
					memcpy(&pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice],aucPDU,usPDUSizeNeed);

					usIndice = usIndice + usPDUSizeNeed;
				}

			}
			
			// version B: mode configuration
			else if ((byCommandeCode == 0x02) || (byCommandeCode == 0x03))
			{
				if(pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[0].sValue.b != FALSE)
				{
					byCount = 0;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCount;
					pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = byCommandeCode;
				}
				else
				{
					
					//on envoi pas la commande
					bNotsend = TRUE;
					//ce n'est pas une erreur !
					usErreur = DEVIO_OK;
				}
			}

			if((!bNotsend)&&(!usErreur))
			{
				usCRC = GetCrc(pCtxChannelG64[usCmpChannel].aucTrameSend,usIndice);
				pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = usCRC/256;
				pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = usCRC%256;
				pCtxChannelG64[usCmpChannel].aucTrameSend[usIndice++] = END;
				
				pCtxChannelG64[usCmpChannel].usLenTrameSend = usIndice;
				pCtxChannelG64[usCmpChannel].usLenTrameReceive = 0;
				pCtxChannelG64[usCmpChannel].usRetry=0;

				Sleep(pCtxChannelG64[usCmpChannel].iInterSend);
				
				usErreur = DevIOLnkSend(pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelInterface, 
							   pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelAddress,
							   pCtxChannelG64[usCmpChannel].pReadWriteData->aucEquipmentCallAddress,
							   DEVIO_RID_SEND_WITH_NO_ACK, usIndice,
							   pCtxChannelG64[usCmpChannel].aucTrameSend,0L);
			}
		}
	}
	else
	{	// C'est un accés périodique en ecriture on ne fait rien
		// on acquitte la requete
		usErreur = DEVIO_NO_BD_REFRESH;

	}
	if((usErreur)||(bNotsend))
	{
		_ftime( &sTimePtr );
		for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
		{
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
			// Datation courante			
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
		usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
		// dump de la réponse
		DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);
		DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	}
	else
	{
		iEvt = DEVIO_STATEMACHINE_OK;
		DevIOTimerStart(pCtxChannelG64[usCmpChannel].usIdxTimer,
						FALSE, // non périodique
						pCtxChannelG64[usCmpChannel].ulTimeOut);
	}

	return(iEvt);
}

INT ActReEmetCmdWrite(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	pCtxChannelG64[usCmpChannel].usLenTrameReceive = 0;

	Sleep(pCtxChannelG64[usCmpChannel].iInterSend);

	DevIOLnkSend(pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelInterface, 
						   pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.aucChannelAddress,
						   pCtxChannelG64[usCmpChannel].pReadWriteData->aucEquipmentCallAddress,
						   DEVIO_RID_SEND_WITH_NO_ACK, pCtxChannelG64[usCmpChannel].usLenTrameSend,
						   pCtxChannelG64[usCmpChannel].aucTrameSend,0L);

	DevIOTimerStart(pCtxChannelG64[usCmpChannel].usIdxTimer,
						FALSE, // non périodique
						pCtxChannelG64[usCmpChannel].ulTimeOut);



	return(iEvt);
}
INT ActErrorReponseWrite(PVOID pvData)
{	
INT iEvt = DEVIO_STATEMACHINE_OK;
	//PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	USHORT usErreur;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

	//pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	_ftime( &sTimePtr );

	usErreur = pCtxChannelG64[usCmpChannel].usErrorReceive;

	pCtxChannelG64[usCmpChannel].usErreurCom = usErreur;

	pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = usErreur;

	if(!pCtxChannelG64[usCmpChannel].bLogon)
	{
		//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		usErreur = DEVIO_NO_BD_REFRESH;
	}

	for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
	{
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
		// Datation courante			
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}
	usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);
	DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	DevIOG64DepileRequest(&pCtxChannelG64[usCmpChannel]);

	
	return(iEvt);
}

INT ActReponseWrite(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
//	PDEVIO_CHANNEL_G64       pCtxChG64;
	USHORT  usCmp;
	struct _timeb sTimePtr ;
	USHORT usErreur;
//	USHORT usLenData;
	USHORT usCmpChannel;

	usCmpChannel = (USHORT) pvData;

//	pCtxChG64 = (PDEVIO_CHANNEL_G64)	pvData;

	DevIOTimerStop(pCtxChannelG64[usCmpChannel].usIdxTimer);

	if(pCtxChannelG64[usCmpChannel].aucTrameReceive[OFFSET_DATA] == 0x7E)
	{
		usErreur = DEVIO_OK;
	}
	else
	{
		usErreur =	DEVIO_ILLEGAL;
	}

	
	_ftime( &sTimePtr );

	pCtxChannelG64[usCmpChannel].usErreurCom = DEVIO_OK;

	if(!pCtxChannelG64[usCmpChannel].bLogon)
	{
		//pCtxChannelG64[usCmpChannel].pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		usErreur = DEVIO_NO_BD_REFRESH;
	}
	
	for(usCmp = 0; usCmp < pCtxChannelG64[usCmpChannel].pReadWriteData->usNumberOfData;usCmp++ )
	{
		if(usErreur)
		{
			pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].usState = usErreur;
		}
		// Datation courante			
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pCtxChannelG64[usCmpChannel].pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}
	usErreur = DevIOReqSend(DevIoContext.aucServerName ,pCtxChannelG64[usCmpChannel].usRid,
								pCtxChannelG64[usCmpChannel].pReadWriteData,pCtxChannelG64[usCmpChannel].usLength,pCtxChannelG64[usCmpChannel].usPriority);
	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, pCtxChannelG64[usCmpChannel].usRid,pCtxChannelG64[usCmpChannel].pReadWriteData);
	DevIOMemFree((PCHAR) pCtxChannelG64[usCmpChannel].pReadWriteData);

	DevIOG64DepileRequest(&pCtxChannelG64[usCmpChannel]);
	
	return(iEvt);
}
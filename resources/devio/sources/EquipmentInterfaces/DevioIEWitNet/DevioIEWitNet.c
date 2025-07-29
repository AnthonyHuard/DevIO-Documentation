/***E0***********************************************************************
 *																			*
 *		Affaire : DEVIO														*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Wit-Net						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevioIEWitNet.C       					*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 21/11/2006								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier contient le squelette d'interface entre le	*
 *				   proto Wit-Net et le serveur DEVIO.						*
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine								*
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/2005	  |   0.00	|	JR	 | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************
 * | Date		  | Ver.Rev | Verificateur du pseudo-code				  | *
 * |--------------|---------|---------------------------------------------| *
 * | AA/MM/JJ	  |  V.00	|  NNN										  | *
 * |			  | 		|											  | *
 ****E5**********************************************************************
 *																			*
 * Liste des fonctions du fichier : 										*
 *																			*
 *																			*
 ****E6**********************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitXmlTimeZone.h"

#include "DevioIEWitNet.h"

extern VOID MyAutomateRun(PDEVIO_EQUIP_WIT pCtxEquip, INT iEvt);


//GLOBAUX
// Version de l'IE 
PSZ pszWITVersion = "Technilog - DEVIOIEWITNET V6.02";

DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;		  // context global de fonctionnement
PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements
USHORT		G_NumberOfEquipment=0;		   //nombre d'équipements

CHAR pszRepBin[MAX_PATH];
CHAR pszRepDataBase[MAX_PATH];

BOOL bScreenMSG = TRUE;

FILE  *hDevIoRequestAnalyser;

// Protection réentrance pour chagt contexte automate.
BOOL				bSectionCritique;
CRITICAL_SECTION	sTraceSection;
CRITICAL_SECTION	sChannelSection;




//EXTERN 
extern BOOL DevioSearchInRegistryDevIOServer(PSZ pszServerName,PSZ pszCle,PSZ pszValue);
extern VOID MyAutomateAMoi(USHORT usIndiceEq, INT iEvt);
extern VOID	InitAutomates(USHORT	usCmp );
extern USHORT DevioWITSetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID pRequest,USHORT usRid,ULONG ulLength,USHORT usPriority);
extern USHORT DevioWITSetRequestPrioInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID pRequest,USHORT usRid,ULONG ulLength,USHORT usPriority);
extern VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usError);
extern DWORD WINAPI WITHandlerEventChannel(LPVOID unused);

extern VOID MyAutomateRun(PDEVIO_EQUIP_WIT pCtxEquip, INT iEvt);

extern DEVIO_STATEMACHINE_TRANSITIONS Transitions[];

extern USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame);

extern USHORT DevioWitFoundEqWithHandle(PSZ pszEquipmentAddress,PUSHORT pusIndiceEq);



USHORT DevIOTraiteFile(USHORT usRid, ULONG ulLength, USHORT usPriority,PVOID pRequest)
{
USHORT usErreur = DEVIO_OK ;
BOOL bFound;
USHORT usCmp;
PDEVIO_SRV_FILE		psFileEquipment;


	if(pCtxEquip)
	{
		
		switch(usRid)
		{
			case DEVIO_RID_FILE:
				psFileEquipment = (PDEVIO_SRV_FILE) pRequest;
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress, psFileEquipment->aucEquipmentAddress)==0)
					{	
						bFound=TRUE;
						break;
					}
				}
			break;

		}
	}
	if(bFound)
	{
		// Protection réentrance.
		//EnterCriticalSection(&sTraceSection);
		DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);

		MyAutomateRun(&pCtxEquip[usCmp], EVT_FILE_START); //pusIndiceEq
		// Protection réentrance.
	
		//LeaveCriticalSection(&sTraceSection);
		
	}
	else
	{
		AckRequestWithState(pRequest,usRid,DEVIO_SYSTEM_ERROR);		

		DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
							 ulLength,usPriority);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pRequest);
	}
	

return(usErreur);
}

USHORT DevIOTraiteDiscovery(USHORT usRid, ULONG ulLength, USHORT usPriority,PVOID pRequest)
{
USHORT usErreur = DEVIO_OK ;
BOOL bFound;
USHORT usCmp;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		psDiscoveryEquipment;

	if(pCtxEquip)
	{
		
		switch(usRid)
		{
			case DEVIO_RID_DISCOVERY:
				psDiscoveryEquipment = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pRequest;
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress,psDiscoveryEquipment->aucEquipmentAddress)==0)
					{	
						bFound=TRUE;
						break;
					}
				}
			break;

		}
	}
	if(bFound)
	{
		// Protection réentrance.
		//EnterCriticalSection(&sTraceSection);
		DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);
		MyAutomateRun(&pCtxEquip[usCmp], EVT_DIS_START); //pusIndiceEq

		// Protection réentrance.
		//LeaveCriticalSection(&sTraceSection);		
		
	}
	else
	{
		AckRequestWithState(pRequest,usRid,DEVIO_SYSTEM_ERROR);		

		DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
							 ulLength,usPriority);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pRequest);
	}
	

return(usErreur);
}

USHORT DevIOTraiteRequest(USHORT usRid, ULONG ulLength, USHORT usPriority,PVOID pRequest)
{
USHORT usErreur = DEVIO_OK ;
BOOL bFound;
USHORT usCmp,usCmp2;
PDEVIO_SRV_READ pWriteData;
PDEVIO_SRV_HISTORICAL pHisto;
PDEVIO_SRV_TIME			psSrvTime;
USHORT usTypeRequest;
CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];

	if(pCtxEquip)
	{
		
		switch(usRid)
		{
			case DEVIO_RID_READ_DAYTIME:
			case DEVIO_RID_WRITE_DAYTIME:
				psSrvTime = (PDEVIO_SRV_TIME) pRequest;
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress, psSrvTime->aucEquipmentAddress)==0)
					{	
						bFound=TRUE;
						break;
					}
				}
			break;

			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pHisto = (PDEVIO_SRV_HISTORICAL) pRequest;
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress,pHisto->aucEquipmentAddress)==0)
					{	
						bFound=TRUE;
						break;
					}
				}
			break;

			default:
				pWriteData = (PDEVIO_SRV_READ) pRequest;
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress,pWriteData->aucEquipmentAddress)==0)
					{	
						bFound=TRUE;
						break;
					}
				}
			break;
		}
	}
	if(bFound)
	{

		if(usRid == DEVIO_RID_HISTORICAL)
		{
			// on détermine le type d'échanges fait : lecture , historique...
			usErreur = WITGetTypeRequest(pRequest, usRid, &usTypeRequest, pszCodeRequest);

			if((usErreur == DEVIO_OK)&&(usTypeRequest ==  WIT_REQ_H_T)) 
			{
				// Protection réentrance.
				//EnterCriticalSection(&sTraceSection);
				DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);

				MyAutomateRun(&pCtxEquip[usCmp], EVT_QUERY_TYPE_T); //pusIndiceEq

				// Protection réentrance.
				//LeaveCriticalSection(&sTraceSection);
			}
			else
			{
				// Protection réentrance.
				//EnterCriticalSection(&sTraceSection);
				DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);

				MyAutomateRun(&pCtxEquip[usCmp], EVT_FIRST_HISTO); //pusIndiceEq

				// Protection réentrance.
				//LeaveCriticalSection(&sTraceSection);		
			}
			
		}
		else if(usRid != DEVIO_RID_WRITE)
		{
			
				// Protection réentrance.
			//EnterCriticalSection(&sTraceSection);
			DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);

			MyAutomateRun(&pCtxEquip[usCmp], EVT_CMD_REQUEST); //pusIndiceEq

			// Protection réentrance.
			//LeaveCriticalSection(&sTraceSection);	
			
		}
		else
		{
			pWriteData = (PDEVIO_SRV_READ) pRequest;

			if(pWriteData->sHeader.usAcces != DEVIO_PERIODIC)
			{
						// Protection réentrance.
				//EnterCriticalSection(&sTraceSection);
				DevioWITSetRequestInQueue(&pCtxEquip[usCmp],pRequest,usRid,ulLength,usPriority);
				MyAutomateRun(&pCtxEquip[usCmp], EVT_CMD_REQUEST); //pusIndiceEq
				// Protection réentrance.
				//LeaveCriticalSection(&sTraceSection);	
			
			}
			else
			{
				for(usCmp2 = 0; usCmp2 < pWriteData->usNumberOfData;usCmp2++ )
				{
					pWriteData->sObject[usCmp2].usState = DEVIO_NO_BD_REFRESH;
				}

				pCtxEquip[usCmp].uiNbRequestReturn++;
				DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
							 ulLength,usPriority);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pRequest);
			}
		}
		
	}
	else
	{
		AckRequestWithState(pRequest,usRid,DEVIO_SYSTEM_ERROR);		

		DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
							 ulLength,usPriority);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pRequest);
	}
	

return(usErreur);
}

//
// Deconnexion WIT
//
USHORT DevIOWITDisLogon(USHORT usRid, ULONG ulLength, USHORT usPriority,PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK ;
BOOL bFound;
USHORT usCmp;


	if(pCtxEquip)
	{
		for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
		{
			if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress,psReqEquipment->sEquipment[0].aucAddress)==0)
			{	
				bFound=TRUE;
				break;
			}
		}
	}
	if(bFound)
	{
		// Protection réentrance.		EnterCriticalSection(&sTraceSection);		// Protection réentrance.
		//EnterCriticalSection(&sTraceSection);
		DevioWITSetRequestPrioInQueue(&pCtxEquip[usCmp],psReqEquipment,usRid,ulLength,usPriority);

		MyAutomateRun(&pCtxEquip[usCmp], EVT_CMD_DCNX); //pusIndiceEq
		// Protection réentrance.
		//LeaveCriticalSection(&sTraceSection);
		
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_BLUE,"Equipment <%s> not found",psReqEquipment->sEquipment[usCmp].aucAddress);
		psReqEquipment->sHeader.sStatus.usBoard = DEVIO_OK ;
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK ;
			
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqEquipment);

	

		DevIOReqSendL(sDevioIEWit.aucServerName,usRid,psReqEquipment,
					 ulLength,usPriority);
			// on libère le service puisqu'il est acquitté
		DevIOMemFree((PCHAR) psReqEquipment);
	}
	

return(usErreur);
}

USHORT DevIOWITLogon(USHORT usRid, ULONG ulLength, USHORT usPriority,PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp, usCmp2;

BOOL   bFound=FALSE;

	
	DevIOScreenMsg(DEVIO_SCR_BLUE,"CONNECTION LOGIQUE <%s>",psReqEquipment->sEquipment[0].aucAddress);

	if(G_NumberOfEquipment>0)
	{
		if(pCtxEquip)
		{
			for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
			{
				if(strcmp(pCtxEquip[usCmp].aucEquipmentAddress,psReqEquipment->sEquipment[0].aucAddress)==0)
				{	
					bFound=TRUE;
					break;
				}
			}
		}
	}
		
	if(!bFound)
	{			
		if(pCtxEquip==NULL)
		{
			pCtxEquip = (PDEVIO_EQUIP_WIT) DevIOMemAlloc(sizeof(DEVIO_EQUIP_WIT));
		}
		else
		{
			// Protection réentrance. s'assurer que les automates ne tournent pas !!
			//EnterCriticalSection(&sTraceSection);
			pCtxEquip = (PDEVIO_EQUIP_WIT) DevIOMemReAlloc(pCtxEquip,(G_NumberOfEquipment+1)*sizeof(DEVIO_EQUIP_WIT));

			//chgt de contexte 
			for(usCmp2=0;usCmp2<G_NumberOfEquipment;usCmp2++)
			{

				DevIOStateMachineCtx(&(pCtxEquip[usCmp2].hStateMachine), 
					                Transitions,
									pCtxEquip[usCmp2].achNameStateMachine,
									&pCtxEquip[usCmp2]); 
			}
			
			// Protection réentrance.
			//LeaveCriticalSection(&sTraceSection);

		}
		usCmp=G_NumberOfEquipment;
		// c'est un équipement géré par l'IE
		memset(&pCtxEquip[usCmp],0,sizeof(DEVIO_EQUIP_WIT));
		sprintf(pCtxEquip[usCmp].aucEquipmentAddress,"%s",
			psReqEquipment->sEquipment[0].aucAddress);
		sprintf(pCtxEquip[usCmp].aucEquipmentParameters,"%s",
			psReqEquipment->sEquipment[0].aucParameters);


		DevIOListAlloc(&(pCtxEquip[usCmp].ulPilePRIO),DEVIO_LIST_FIFO);
		DevIOListAlloc(&(pCtxEquip[usCmp].ulPile),DEVIO_LIST_FIFO);

		InitAutomates(usCmp);

		bFound=TRUE;
		G_NumberOfEquipment++;
	}


	

	if(bFound)
	{	
		// Protection réentrance.
		//EnterCriticalSection(&sTraceSection);

		if((pCtxEquip[usCmp].hStateMachine.iCurrentState != ATT_REP_IDENT)&&
			(pCtxEquip[usCmp].hStateMachine.iCurrentState != ATT_REP_ACCES)&&
			(pCtxEquip[usCmp].hStateMachine.iCurrentState != ATT_REP_DATE)	)
		{
			//on a pas de connexion en cours sur cet equipement

			DevioWITSetRequestPrioInQueue(&pCtxEquip[usCmp],psReqEquipment,usRid,ulLength,usPriority);

			MyAutomateRun(&pCtxEquip[usCmp], EVT_CMD_CNX); //pusIndiceEq
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLUE,"CONNECTION LOGIQUE DEJA EN COURS<%s>",psReqEquipment->sEquipment[0].aucAddress);
			DevIOScreenReq(DEVIO_DROPPED, usRid ,psReqEquipment);
			DevIOMemFree((PCHAR) psReqEquipment);

		}

		// Protection réentrance.
		//LeaveCriticalSection(&sTraceSection);
		
	}
	else
	{

		// ne devrait jamais arrivé
		
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		if(bScreenMSG)
			DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqEquipment);

		DevIOReqSendL(sDevioIEWit.aucServerName,usRid,psReqEquipment,
					 ulLength,usPriority);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree((PCHAR) psReqEquipment);
	}


return(usErreur);
}
//
// Fonction de connexion/deconnection des equipements
//
USHORT DevIOReqCnxDcnx(USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur ;

	// transmettre la demande de connexion / déconnexion à la couche inféreure
	//
	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		usErreur = DevIOWITLogon(usRid,ulLength,usPriority,psReqEquipment);
		break;
	case DEVIO_DISCNX:
		usErreur = DevIOWITDisLogon(usRid,ulLength,usPriority,psReqEquipment);
		break;
	}

return(usErreur);
}
//
// Fonction d'initialisation de l'interface
//
USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
USHORT usErreur = DEVIO_OK;
DWORD  dwThreadID;	// ID du thread .
HANDLE hThread;
_DEVIO_EQUIPMENT sEq;
CHAR achPathFile[255];	
FILE  *hFileV;
USHORT usCmp=0;
USHORT usNbCar;
PSZ pszGroupeEvt;
PSZ pszDebGroupeEvt;
PSZ pszFinGroupeEvt;


	
	

	sDevioIEWit.bScreen = psSetup->sEquipmentInterface.bScreen ; // debug ecran ?

	// initialisation des statuts en retour
	memset(&psSetup->sHeader.sStatus,DEVIO_OK,sizeof(psSetup->sHeader.sStatus));
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(psSetup->pszDataBase);
	DevIOScreenMsgLog(sDevioIEWit.bLog,sDevioIEWit.aucInternalName,DEVIO_DEFAULT_LOG_SIZE);

	pszGroupeEvt = strstr(psSetup->sEquipmentInterface.aucArguments,"-GROUPE_EVT ");
	if(pszGroupeEvt)
	{
		pszDebGroupeEvt = &pszGroupeEvt[strlen("-GROUPE_EVT ")];
		pszFinGroupeEvt = strchr(pszDebGroupeEvt,' ');
		if(pszFinGroupeEvt)
			pszFinGroupeEvt[0] = 0;

		strcpy(sDevioIEWit.aucAckJ,pszDebGroupeEvt);

		if(pszFinGroupeEvt)
			pszFinGroupeEvt[0] = ' ';
			
	}

	// démarrer le THREAD d'écoute des recéptions canaux 	
	hThread = DevIOCreateThread(NULL,
							0, 
							WITHandlerEventChannel,
							NULL,	// paramètres du thread
							0,	
							&dwThreadID);

	if(!hThread)
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR WITHandlerEventChannel hThread");
	}
	else
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_OK ;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nWITHandlerEventChannel hThread OK");
	}

	G_NumberOfEquipment =0;

	if(!bSectionCritique)
	{
		bSectionCritique = TRUE ;
		// Initialisation de la section critique
		InitializeCriticalSection(&sTraceSection);
		InitializeCriticalSection(&sChannelSection);
	}

	sprintf(pszRepDataBase,psSetup->pszDataBase);
	// on charge au démarrage la base
	sprintf(achPathFile,"%s\\%s",psSetup->pszDataBase,DEVIO_DB_FILE_EQUIPMENT);
	
	hFileV = fopen(achPathFile,"r+b");

	if(hFileV)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nBASE <%s> open",achPathFile);
		do{
			usNbCar = (USHORT)fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileV);

			if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
			{
				if(sEq.ulEquipmentInterfaceNumber == psSetup->usInterfaceNumber)
				{
					// c'est un équipement géré par l'IE
			
					G_NumberOfEquipment++;
				}

				
			}

		}while(usNbCar);

		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNumber of equipments = %d",G_NumberOfEquipment);

		pCtxEquip = (PDEVIO_EQUIP_WIT) DevIOMemAlloc(sizeof(DEVIO_EQUIP_WIT)*G_NumberOfEquipment);

		if((!fseek(hFileV,0,SEEK_SET))&&
			(pCtxEquip)	)
		{
			do{
				usNbCar = (USHORT)fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileV);

				if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
				{
					if(sEq.ulEquipmentInterfaceNumber == psSetup->usInterfaceNumber)
					{
						// c'est un équipement géré par l'IE
						memset(&pCtxEquip[usCmp],0,sizeof(DEVIO_EQUIP_WIT));

						sprintf(pCtxEquip[usCmp].aucEquipmentAddress,"%s",
								sEq.aucAddress);
						sprintf(pCtxEquip[usCmp].aucEquipmentParameters,"%s",
								sEq.aucParameters);
						//CreateDirectory(pCtxEquip[usCmp].pszRepHistorical,NULL);

						DevIOListAlloc(&(pCtxEquip[usCmp].ulPilePRIO),DEVIO_LIST_FIFO);
						DevIOListAlloc(&(pCtxEquip[usCmp].ulPile),DEVIO_LIST_FIFO);

						InitAutomates(usCmp);

						usCmp++;
					}		
				}

			}while(usNbCar);
		}
		else
		{
			psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
		}

		fclose(hFileV);
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"BASE <%s> not open",achPathFile);
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


void DevIOWitResponse(PDEVIO_WIT_RESPONSE pReponse)
{
	USHORT usIndEq;
	USHORT usError;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLUE,"\nDevIOWitResponse <%s>",pReponse->aucEquipmentAddress);

	usError = DevioWitFoundEqWithHandle(pReponse->aucEquipmentAddress,&usIndEq);
								
	if(!usError)
	{				
		pCtxEquip[usIndEq].usLenLPDUReceive = pReponse->usLenLPDUReceive;	
		pCtxEquip[usIndEq].pszLPDUReceive = pReponse->pszLPDUReceive;

		MyAutomateAMoi(usIndEq,EVT_REPONSE);		
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nDevIOWitResponse fct DevioWitFoundEqWithHandle return(%d,%s)",
							usError,
							DevIOStatus2Text(usError));
		

	}

}
void DevIOWitTrameError(PDEVIO_WIT_RESPONSE pReponse)
{
	USHORT usIndEq;
	USHORT usError;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLUE,"\nDevIOWitTimeout <%s>",pReponse->aucEquipmentAddress);
	
	usError = DevioWitFoundEqWithHandle(pReponse->aucEquipmentAddress,&usIndEq);
							
	if(!usError)
	{
		if(pCtxEquip[usIndEq].usCurrentRetry < pCtxEquip[usIndEq].usMaxRetry)
		{
			//on claque un evenemnt Erreur de trame dans l'automate Eq
			pCtxEquip[usIndEq].usCurrentRetry++;
				// on claque un evenemnt timeout dans l'automate channel
			MyAutomateAMoi(usIndEq,EVT_TRAME_ERROR);
		}
		else
		{
			// on claque un evenemnt timeout dans l'automate channel
			//on a atteint le maximum de reprise sur cet equipement
			MyAutomateAMoi(usIndEq,EVT_MAX_RETRY);
		}
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nDevIOWitTrameError fct DevioWitFoundEqWithHandle return(%d,%s)",
							usError,
							DevIOStatus2Text(usError));
		

	}

}
void DevIOWitTimeout(PDEVIO_WIT_RESPONSE pReponse)
{
	USHORT usIndiceEq;
	USHORT usError;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_BLUE,"\nDevIOWitTimeout <%s>",pReponse->aucEquipmentAddress);
	
	usError = DevioWitFoundEqWithHandle(pReponse->aucEquipmentAddress,&usIndiceEq);
		
	if(!usError)
	{
		if(pCtxEquip[usIndiceEq].usCurrentRetry < pCtxEquip[usIndiceEq].usMaxRetry)
		{
			//on claque un evenemnt timeout dans l'automate Eq
			pCtxEquip[usIndiceEq].usCurrentRetry++;
			MyAutomateAMoi(usIndiceEq,EVT_TIMEOUT);
		}
		else
		{
		
			//on a atteint le maximum de reprise sur cet equipement
			MyAutomateAMoi(usIndiceEq,EVT_MAX_RETRY);
		}
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nDevIOWitTimeout fct DevioWitFoundEqWithHandle return(%d,%s)",
							usError,
							DevIOStatus2Text(usError));
	}

}




//
// point d'entree du programme
//

VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		ULONG ulLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		PDEVIO_WIT_RESPONSE pReponse;			// pointeur de reponse du channel

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		DevIOScreenSet(TRUE); // à l'init on force l'affichage mode DEBUG...

		// par def checksum sur chaque req
		sDevioIEWit.bChecksum = TRUE;
		// par def le caractere de fin est ETX
		sDevioIEWit.byEndCar = CAR_ETX;
		// par def le caractere Tabulation (0x09) est separation de champs
		sDevioIEWit.bySeparator = CAR_TAB;

		memset(sDevioIEWit.aucAckJ,0,DEVIO_NAME_LAYER+1 );

		
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(sDevioIEWit.aucServerName,Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevioIEWit.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevioIEWit.aucInternalName,sDevioIEWit.aucServerName);

				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],"-GROUPE_EVT")==0)
			{
				strcpy(sDevioIEWit.aucAckJ,Argv[usCmp+1]);
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],"-NOCHECKSUM")==0)
			{
				// pas de checksum
				sDevioIEWit.bChecksum  = FALSE;
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],"-SEPARATOR")==0)
			{
				// securite
				if(usCmp+1<Argc) 
				{
					// Caractere separateur
					sDevioIEWit.bySeparator  = atoi(Argv[usCmp+1]);
					if((sDevioIEWit.bySeparator!= CAR_TAB) && 
						(sDevioIEWit.bySeparator != CAR_SPACE))
					{
						usError = DEVIO_BAD_PARAMETERS;
					}
					usCmp += 1 ;
				}
				else
				{
					usError = DEVIO_BAD_PARAMETERS;
				}
			}
			if(_stricmp(Argv[usCmp],"-ENDREQ")==0)
			{
				// securite
				if(usCmp+1<Argc) 
				{
					// Caractere fin de requete
					sDevioIEWit.byEndCar = atoi(Argv[usCmp+1]);
					if((sDevioIEWit.byEndCar!= CAR_ETX) && 
						(sDevioIEWit.byEndCar != CAR_CR))
					{
						usError = DEVIO_BAD_PARAMETERS;
					}
					usCmp += 1 ;
				}
				else
				{
					usError = DEVIO_BAD_PARAMETERS;
				}
			}
			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevioIEWit.hIEHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],DEVIO_PREFIXE_LOG)==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevioIEWit.bLog = TRUE;
			}

		usCmp += 1 ;	
		}
		


		DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2004-2005 DevioIEWITNET %s",pszWITVersion);
		
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
								sDevioIEWit.aucInternalName,
								sDevioIEWit.hIEHandle,DevIOStatus2Text(usError));
		if(!usError)
		{
			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWaitL(sDevioIEWit.aucInternalName,
										pszSource,&usRid,&ulLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)ulLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveIdL(sDevioIEWit.aucInternalName,
															pszSource,&usRid,pRequest,
															&ulLength,&usPriority,ulId);
					
						if(!usError)
						{
							// dump de la demande du serveur
						
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOSetup(usRid,pRequest);
								// l'initialisation est séquentielle : on émet le compte rendu
								DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
												ulLength,usPriority);
								// dump de la réponse
								if(sDevioIEWit.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non

								//DevIOScreenSet(sDevioIEWit.bScreen); // à l'init on force l'affichage
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								DevIOReqCnxDcnx(usRid,ulLength,usPriority,pRequest);
								// On émet le compte rendu en retournant la requête complète							
								// les connexion et déconnexions sont "synchrones"
								// dump de la réponse
								
								break;
							case DEVIO_RID_READ :
							case DEVIO_RID_WRITE :
							case DEVIO_RID_READ_DAYTIME:
							case DEVIO_RID_WRITE_DAYTIME:
							case DEVIO_RID_HISTORICAL:
								// les lectures sont asynchrones, la réponse viendra plus tard
								DevIOTraiteRequest(usRid,ulLength,usPriority,pRequest);	
								
								break ;
							
							case DEVIO_RID_DISCOVERY:
								// les lectures sont asynchrones, la réponse viendra plus tard
								//Sleep(2000);
								DevIOTraiteDiscovery(usRid,ulLength,usPriority,pRequest);

								break ;
							
							case DEVIO_RID_FILE:
								// lecture/écriture de fichier
								DevIOTraiteFile(usRid,ulLength,usPriority,pRequest);

								break ;
							
							case DEVIO_RID_STOP :
								// arret de l'interface
								usError = DEVIO_WAIT_INIT; 
								// dump de la réponse
								if(sDevioIEWit.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								DevIOReqSendL(sDevioIEWit.aucServerName,usRid,pRequest,
												ulLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								// le temps de lire à l'écran !!
								Sleep(2000);
								break;

							case DEVIO_RID_WIT_REPONSE :
								pReponse = (PDEVIO_WIT_RESPONSE) pRequest;
								DevIOWitResponse((PDEVIO_WIT_RESPONSE)pRequest);
								if(pReponse->pszLPDUReceive)
									DevIOMemFree(pReponse->pszLPDUReceive);
								DevIOMemFree(pRequest);
							break;
							case DEVIO_RID_WIT_TRAME_ERROR :
								DevIOWitTrameError((PDEVIO_WIT_RESPONSE)pRequest);
								DevIOMemFree(pRequest);
							break;
							case DEVIO_RID_WIT_TIMEOUT :
								DevIOWitTimeout((PDEVIO_WIT_RESPONSE)pRequest);
								DevIOMemFree(pRequest);
							break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								break;
							}
						}
					}
				}
			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			if(usError != DEVIO_WAIT_INIT)
				DevIOScreenMsg(DEVIO_SCR_RED,"DevIOReqWaitL return %s",DevIOStatus2Text(usError));
			// on se désenregistre de DEVIO.
			DevIOClose();

			// Rideau !!
			if(hDevIoRequestAnalyser)
			{
				fclose(hDevIoRequestAnalyser);
			}
		}
		else
		{
			// en erreur de lancement !!
			Sleep(5000);
			Beep(1000,1000);
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

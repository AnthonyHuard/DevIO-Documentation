/***E0***********************************************************************
 *																			*
 *		Affaire : DEVIO														*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Wit-Net						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevioIEWitNetHelpers.C       					*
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

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitXmlTimeZone.h"

#include "DevioIEWitNet.h"

extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;

extern PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements
extern USHORT		G_NumberOfEquipment;		   //nombre d'équipements
// Protection réentrance pour chagt contexte automate.
extern BOOL				bSectionCritique;
extern CRITICAL_SECTION	sTraceSection;

extern USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame);



// PURGE cette pile retourne les requetes au serveur
VOID DevIOWITDepileAllSimpleRequest(PDEVIO_EQUIP_WIT       pCtxEquip)
{

DEVIO_SRV_REQUEST_BIG strRequestBig;
USHORT	usCmp;
PDEVIO_SRV_READ pReadWriteData;
PDEVIO_SRV_HISTORICAL pReqHisto;
PDEVIO_SRV_TIME			psSrvTime;
PDEVIO_SRV_FILE			psSrvFile;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		psSrvDiscovery;
ULONG			ulenght;
USHORT			usPriority;

	ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);

	while(DevIOListGet(pCtxEquip->ulPile,&usPriority,&ulenght,(PVOID) &strRequestBig) == DEVIO_OK)
	{	
		//
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\n-> Depile request equip: <%s>",pCtxEquip->aucEquipmentAddress);
		switch(strRequestBig.usRid)
		{

			case DEVIO_RID_READ :
			case DEVIO_RID_WRITE : 
				pReadWriteData = strRequestBig.pvRequest;
				for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
				{
					pReadWriteData->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
				}
			break;
			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pReqHisto = strRequestBig.pvRequest;
				pReqHisto->usState = DEVIO_NO_BD_REFRESH;
				// on force
				strRequestBig.usRid = DEVIO_RID_HISTORICAL;
			break;
			case DEVIO_RID_READ_DAYTIME:
			case DEVIO_RID_WRITE_DAYTIME:
				psSrvTime = strRequestBig.pvRequest;
				psSrvTime->usState = DEVIO_NO_BD_REFRESH;
			break;				

			case DEVIO_RID_DISCOVERY :
				psSrvDiscovery = strRequestBig.pvRequest;
//				psSrvDiscovery->usState = DEVIO_NO_BD_REFRESH;

			break;				

			case DEVIO_RID_FILE :
				psSrvFile = strRequestBig.pvRequest;
				psSrvFile->usState = DEVIO_NO_BD_REFRESH;
			break;	
			
			default:
			break;
		}	
		pCtxEquip->uiNbRequestReturn++;
		DevIOReqSendL(sDevioIEWit.aucServerName,strRequestBig.usRid,strRequestBig.pvRequest,
											strRequestBig.ulLength,strRequestBig.usPriority);

		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, strRequestBig.usRid,strRequestBig.pvRequest);
							// on libère le service puisqu'il est acquitté
		DevIOMemFree(strRequestBig.pvRequest);
	}

}
// RETOURNE l'evenement correspondant à la requette empilée
// sinon retourne DEVIO_STATEMACHINE_OK
INT  DevioWITReturnTypeOfNextRequestIn2Queue(PDEVIO_EQUIP_WIT pCtxEquip)
{
USHORT usError;
DEVIO_SRV_REQUEST_BIG strRequestBig;
ULONG			ulenght;
USHORT			usPriority;
INT iEvt = DEVIO_STATEMACHINE_OK; // retour par default
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	
USHORT usTypeRequest;
CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];

	ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);

	//on regarde dans la file prioritaire
	usError = DevIOListGetButNotExtract(pCtxEquip->ulPilePRIO,&usPriority,&ulenght,(PVOID) &strRequestBig);
	if(!usError)
	{
		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) strRequestBig.pvRequest;
		switch(psReqEquipment->sIoCtrl.usClass)
		{
			case DEVIO_CNX:
				iEvt = EVT_CMD_CNX;
				break;
			case DEVIO_DISCNX:
				iEvt = EVT_CMD_DCNX;
				break;
		}
	}
	else
	{
		ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);
		
		//on regarde dans la file normale
		usError = DevIOListGetButNotExtract(pCtxEquip->ulPile,&usPriority,&ulenght,(PVOID) &strRequestBig);
		if(!usError)
		{
			switch(strRequestBig.usRid)
			{

				case DEVIO_RID_READ :
				case DEVIO_RID_WRITE : 
				case DEVIO_RID_READ_DAYTIME:
				case DEVIO_RID_WRITE_DAYTIME:
					iEvt = EVT_CMD_REQUEST;
				break;				
				case DEVIO_RID_DISCOVERY :
					iEvt = EVT_DIS_START;
				break;
				case DEVIO_RID_HISTORICAL:
					// on détermine le type d'échanges fait : lecture , historique...
					usError = WITGetTypeRequest(strRequestBig.pvRequest, strRequestBig.usRid, &usTypeRequest, pszCodeRequest);

					if((usError == DEVIO_OK)&&(usTypeRequest ==  WIT_REQ_H_T)) 
					{
						iEvt = EVT_QUERY_TYPE_T;
					}
					else
					{
						iEvt = EVT_FIRST_HISTO;
					}
				break;

				case DEVIO_RID_FILE :
					//JR pourquoi le commentaire?
//					iEvt = EVT_FILE_START;
					iEvt = EVT_FILE_START;
				break;				
			}	

		}
	}
	return(iEvt);
}

// retourne le premier element de la file normale
USHORT DevioWITGetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID *ppRequest,PUSHORT pusRid,PULONG pulLength,PUSHORT pusPriority)
{
USHORT usError;
DEVIO_SRV_REQUEST_BIG strRequestBig;
ULONG			ulenght;
USHORT			usPriority;

	ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);
	
	//on extrait de le file
	usError = DevIOListGet(pCtxEquip->ulPile,&usPriority,&ulenght,(PVOID) &strRequestBig);
	if(!usError)
	{
		*ppRequest = strRequestBig.pvRequest;
		*pusRid = strRequestBig.usRid;
		*pulLength = strRequestBig.ulLength;
		*pusPriority = strRequestBig.usPriority;
	}



return(usError);
}

// Empile dans la file normale
USHORT DevioWITSetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID pRequest,USHORT usRid,ULONG ulLength,USHORT usPriority)
{
USHORT usError;
DEVIO_SRV_REQUEST_BIG strRequestBig;

	strRequestBig.pvRequest = pRequest;
	strRequestBig.ulLength = ulLength;
	strRequestBig.usPriority = usPriority;
	strRequestBig.usRid = usRid;

	//on met dans la file
	usError = DevIOListSet(pCtxEquip->ulPile,0,(ULONG) sizeof(DEVIO_SRV_REQUEST_BIG),&strRequestBig);

	if(!usError)
	{
		pCtxEquip->uiNbElementInPile++;
		pCtxEquip->uiNbRequestEmpile++;
	}	
return(usError);
}

// retourne le premier element de la file Prioritaire
USHORT DevioWITGetRequestPrioInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID *ppRequest,PUSHORT pusRid,PULONG pulLength,PUSHORT pusPriority)
{
USHORT usError;
DEVIO_SRV_REQUEST_BIG strRequestBig;
ULONG			ulenght;
USHORT			usPriority;

	ulenght = sizeof(DEVIO_SRV_REQUEST_BIG);

	//on extrait de le file
	usError = DevIOListGet(pCtxEquip->ulPilePRIO,&usPriority,&ulenght,(PVOID) &strRequestBig);
	if(!usError)
	{
		*ppRequest = strRequestBig.pvRequest;
		*pusRid = strRequestBig.usRid;
		*pulLength = strRequestBig.ulLength;
		*pusPriority = strRequestBig.usPriority;
	}



return(usError);
}

// Empile dans la file prioritaire
USHORT DevioWITSetRequestPrioInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID pRequest,USHORT usRid,ULONG ulLength,USHORT usPriority)
{
USHORT usError;
DEVIO_SRV_REQUEST_BIG strRequestBig;

	strRequestBig.pvRequest = pRequest;
	strRequestBig.ulLength = ulLength;
	strRequestBig.usPriority = usPriority;
	strRequestBig.usRid = usRid;

	//on met dans la file
	usError = DevIOListSet(pCtxEquip->ulPilePRIO,0,(ULONG) sizeof(DEVIO_SRV_REQUEST_BIG),&strRequestBig);

	if(!usError)
	{
		pCtxEquip->uiNbElementInPile++;
		pCtxEquip->uiNbRequestEmpile++;
	}	
return(usError);
}

// protection de l'automate 
VOID MyAutomateRun(PDEVIO_EQUIP_WIT pCtxEquip, INT iEvt) //PUSHORT pusIndiceEq
{
CHAR	szNomMutexAutomate[MAX_PATH];

		
	// Creation d'un Mutex de protection si pas déjà fait;
	if(pCtxEquip->hMutexAutomate==0)	//pCtxEquip[*pusIndiceEq].
	{ 
		sprintf(szNomMutexAutomate,"MUTEX_AUTOMATE_%s",pCtxEquip->aucEquipmentAddress);


		DevIOMutexCreate(szNomMutexAutomate, TRUE,&(pCtxEquip->hMutexAutomate));

		//pCtxEquip->hMutexAutomate = CreateMutex(NULL,FALSE,szNomMutexAutomate);
	}
	else
	{
		// synchroniser les accès à la file
		DevIOMutexRequest(pCtxEquip->hMutexAutomate,DEVIO_WAIT_MUTEX);
	}
	// Attente bloquante du MUTEX
	//WaitForSingleObject(pCtxEquip->hMutexAutomate,INFINITE );


	// Appel de l'automate
	DevIOStateMachineRun(&(pCtxEquip->hStateMachine),iEvt);


	// Relache du MUTEX
	DevIOMutexRelease(pCtxEquip->hMutexAutomate);
}

// protection de l'automate 
VOID MyAutomateAMoi(USHORT usIndiceEq, INT iEvt) //PDEVIO_EQUIP_WIT pCtxEquip
{
	// Protection réentrance.
	//EnterCriticalSection(&sTraceSection);

	MyAutomateRun(&pCtxEquip[usIndiceEq], iEvt); //pusIndiceEq

	// Protection réentrance.
	//LeaveCriticalSection(&sTraceSection);
}

BOOL DevioSearchInRegistryDevIOServer(PSZ pszServerName,PSZ pszCle,PSZ pszValue)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam=FALSE;	
	LONG    lRet;
	CHAR	szPath[MAX_PATH+1];
	CHAR	szData[MAX_PATH+1];

	// on recherche une clé derrière la clé DEVIO\"serveurX"
	sprintf(szPath,"SOFTWARE\\TECHNILOG\\DEVIOParameters\\%s",pszServerName);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   szPath,
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szData);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szData,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszValue, szData);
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

USHORT DevioWitFoundEqWithHandle(PSZ pszEquipmentAddress,PUSHORT pusIndiceEq)
{
USHORT usError = DEVIO_NOT_FOUND;
USHORT usCmp;
	for(usCmp = 0; usCmp < G_NumberOfEquipment;usCmp++)
	{
		if(strcmp(pszEquipmentAddress,pCtxEquip[usCmp].aucEquipmentAddress)==0)
		{
			usError = DEVIO_OK;
			*pusIndiceEq = usCmp;
			break;
		}
	}

return usError;
}

// pour ne pas utiliser' l'automate du kit qui fait les transition avant de rentrer dans les action



/****************************************************************************
 *							 Liste des Declarations globales				*
 ****************************************************************************/

/****************************************************************************
 *							 Code des fonctions 							*
 ****************************************************************************/

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: Automate										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Moteur d'automate.                                      *
 *					Les fonctions d'action doivent retourner :              *
 *					  DEVIO_STATEMACHINE_OK		: Pour sortir normallement du moteur.	*
 *					  DEVIO_STATEMACHINE_INHIBIT : Pour inhiber la transition et rester	*
 *									  dans l'état courant   .               *
 *																			*
 *					Lorsqu'une transition (couple état/événement) est       *
 *					interdite, la table de transitions doit faire appel a	*
 *					l'action predefinie AutoErr() qui retourne DEVIO_STATEMACHINE_ERROR    *              .
 *					Lorsqu'un événement ne génére qu'une transition de      *
 *					l'automate sans traitement particulier, la table de     *
 *					transitions doit faire appel a l'action predefinie      *
 *					AutoNull() qui retourne DEVIO_STATEMACHINE_OK.						*
 *					Une fonction d'action peut enfin retourner un événement *
 *					interne de l'automate provoquant l'enchainement des     *
 *					actions.												*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *		DEVIO_STATEMACHINE_ERRORTRANS	: Transition erronée.								*
 *		DEVIO_STATEMACHINE_OK		: Retour normal.									*
 *		DEVIO_STATEMACHINE_ERROR		: Transition interdite. 							*
 *		DEVIO_STATEMACHINE_INHIBIT	: Transition inhibée.								*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pdescDesc : Descripteur d'automate. (in)                              *
 *	  iEvt		: événement a déclencher. (in)								*
 *																			*
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
 INT DevIOStateMachineRun2WIT(
					PDEVIO_STATEMACHINE_HANDLE pdescDesc,INT iEvt)
	{
	PDEVIO_STATEMACHINE_TRANSITIONS	ptransTmp;
	int 	iRc;
	CHAR	achCascade[256];

	//Si la transition est possible.
	if(    (pdescDesc->iCurrentState < pdescDesc->iNbStates)
		&& (iEvt					 < pdescDesc->iNbEvts  ))
		{
		//Tant que les événements s'enchainent.
		while(iEvt >= 0)
			{
            if(pdescDesc->pfnDbgEvt != NULL)
                {// Affichage de l'événement traité
                pdescDesc->pfnDbgEvt(pdescDesc->pcName,   
									(PCHAR)pdescDesc->ppszEtat[pdescDesc->iCurrentState],
									(PCHAR)pdescDesc->ppszEvt[iEvt],
									pdescDesc->pvCtx);
                }

			// Memoriser l'état courant pour un retour éventuel.
			pdescDesc->iOldState = pdescDesc->iCurrentState;


			ptransTmp  =  pdescDesc->pTransTab;
			ptransTmp += (pdescDesc->iNbEvts*pdescDesc->iCurrentState);
            ptransTmp += iEvt;


			iEvt = ptransTmp->pactAction(pdescDesc->pvCtx);

			// Mémoriser le nouvel état et appeler l'action associée
			pdescDesc->iCurrentState = ptransTmp->iNextState;

			//Si transition interdite ou inhibée.
			if(iEvt == DEVIO_STATEMACHINE_ERROR)
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_ERROR");
                }
			else if(iEvt == DEVIO_STATEMACHINE_INHIBIT) 
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_INHIBIT");
                }
			else if(iEvt == DEVIO_STATEMACHINE_TRANSITION) 
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_TRANSITION_ERROR");
                }
			else if((iEvt == DEVIO_STATEMACHINE_OK) )
				{
					strcpy(achCascade,"<>");
				}
			else if(pdescDesc->pfnDbgEtat != NULL)
				{
					strcpy(achCascade,pdescDesc->ppszEvt[iEvt]);
				}

            if(pdescDesc->pfnDbgEtat != NULL)
                {// Affichage de l'état final:
                    pdescDesc->pfnDbgEtat(pdescDesc->pcName,   
                        (PCHAR)pdescDesc->ppszEtat[pdescDesc->iCurrentState],
						achCascade,
                        pdescDesc->pvCtx);
                }
            }


		//Retourner le code retour de la fonction d'action.
		iRc = iEvt;
		}
	else
		{
            if(pdescDesc->pfnDbgEvt != NULL)
                {// Affichage de l'événement traité
                pdescDesc->pfnDbgEvt(pdescDesc->pcName,   
									"State Error ??",
									"Event Error ??",
									pdescDesc->pvCtx);
                }

		//Signaler événement illicite.
		iRc = DEVIO_STATEMACHINE_TRANSITION;
		}

	return	iRc;
	}

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoErr										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Action prédéfinie permettant la signalisation des		*
 *					transitions erronées.									*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_ERROR															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx : Contexte de l'automate (peut valoir NULL).(in)                *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
INT DevIOActionError2WIT(PVOID pvCtx)
	{
	//Retourner DEVIO_STATEMACHINE_ERROR.
    pvCtx = pvCtx;
	return(DEVIO_STATEMACHINE_ERROR);
	}



/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoNull										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Action predefinie permettant de simples transitions 	*
 *					sans traitement.										*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx : Contexte de l'automate (peut valoir NULL).(in)                *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DevIOActionNull2WIT(PVOID pvCtx)
	{
	//Retourner DEVIO_STATEMACHINE_OK.
    pvCtx = pvCtx;
	return(DEVIO_STATEMACHINE_OK);
	}


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: Ctx											*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Fonction d'initalisation d'un descripteur d'automate.  *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx 	 : Adresse contexte automate  (in) 							*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
VOID DevIOStateMachineCtx2WIT(PDEVIO_STATEMACHINE_HANDLE pdescDesc,
                	  PDEVIO_STATEMACHINE_TRANSITIONS	pTransTab,
		              PCHAR     pcName,
                	  PVOID     pvCtx)
    {
    // Mettre a jour le descripteur de l'automate                            
    pdescDesc->pcName		  = pcName;
    pdescDesc->pvCtx 	      = pvCtx;
    pdescDesc->pTransTab 	  = pTransTab;
    }


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoInit										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Fonction d'initalisation d'un descripteur d'automate.  *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pTransTab  : Adresse table de transitions.(in)						*
 *	  iNbStates  : Nombre d'états.(in)                                      *
 *	  iNbEvts	 : Nombre d'événements. (in)                                *
 *	  pcName	 : Nom automate. (in)										*
 *	  iInitState : état initial. (in)										*
 *	  pvCtx 	 : Adresse contexte automate (peut être NULL). (in) 		*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
VOID DevIOStateMachineSetup2WIT(PDEVIO_STATEMACHINE_HANDLE pdescDesc,
                	  PDEVIO_STATEMACHINE_TRANSITIONS	pTransTab,
		              int	    iNbStates,
                	  int	    iNbEvts,
		              PCHAR     pcName,
                	  int	    iInitState,
                	  PVOID     pvCtx)
    {
    // Mettre a jour le descripteur de l'automate                            
    pdescDesc->iCurrentState  = iInitState;
    pdescDesc->iOldState 	  = iInitState;
    pdescDesc->iNbStates 	  = iNbStates;
    pdescDesc->iNbEvts		  = iNbEvts;
    pdescDesc->pcName		  = pcName;
    pdescDesc->pvCtx 	      = pvCtx;
    pdescDesc->pTransTab 	  = pTransTab;
    pdescDesc->pfnDbgEvt      = NULL;
    pdescDesc->pfnDbgEtat     = NULL;
    }

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoDbgOn                                     *
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Initialisation du mode debug de l'automate             *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   VOID : cette fonction ne retourne pas de valeur                      *
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *     pdescDesc   : Descripteur de l'automate  (in)                        *
 *     ppszEtat    : Tableau de chaine d'affichage  (in)                    *
 *     ppszEvt     : Tableau de chaine d'affichage  (in)                    *
 *     pfnDbgEvt   : Fonction de débug des événements (in)                  *
 *     pfnDbgEtat  : Fonction de débug des états (in)                       *
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
VOID DevIOStateMachineDebugOn2WIT(PDEVIO_STATEMACHINE_HANDLE    pdescDesc,
                           PSZ          *ppszEtat,  
                           PSZ          *ppszEvt,  
                           DEVIOCALLBACKSTATEMACHINEBEGINDBG   pfnDbgEvt,
                           DEVIOCALLBACKSTATEMACHINEENDDBG   pfnDbgEtat)

    {
    pdescDesc->ppszEtat  = ppszEtat; 
    pdescDesc->ppszEvt   = ppszEvt;  
    pdescDesc->pfnDbgEvt = pfnDbgEvt ;
    pdescDesc->pfnDbgEtat= pfnDbgEtat;
    }
                          

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoDbgOff                                    *
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Arrêt du mode debug de l'automate                      *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   VOID : cette fonction ne retourne pas de valeur                      *
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *     pdescDesc   : Descripteur de l'automate  (in)                        *
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
void DevIOStateMachineDebugOff2WIT(PDEVIO_STATEMACHINE_HANDLE pdescDesc)
    {
    pdescDesc->pfnDbgEvt = NULL;
    pdescDesc->pfnDbgEtat= NULL;
    }
                          


















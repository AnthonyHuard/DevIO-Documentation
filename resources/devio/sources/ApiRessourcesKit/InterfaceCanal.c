/******************************************************************************/
//
// NOM DU FICHIER: InterfaceCanal.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions utiles à la création des interfaces canaux
//	//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE		04/02/2003
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIoKit.h"

//#include "DevIO_srv.h"

#include "DevIOKitInternal.h"

#include "servren.h"
#include "serv.h"
#include "lnk.h"


typedef struct _DevIoCnxContext{
	BOOL			bBusy;							// libre FALSE  ou non TRUE
	BOOL			bUnsollicited;					// non sollicitée  = TRUE
	USHORT			usSessionTimer;					// indice du timer de session
	USHORT			usInactivityTimer;				// indice du timer d'inctivité
	DEVIO_SRV_CNX	sCnx;							// informations sur la CONNECTION
}_DEVIO_CNX_CONTEXT,*_PDEVIO_CNX_CONTEXT;

USHORT usDevIOMaxCnxContext;
_PDEVIO_CNX_CONTEXT psDevIoCnxContext ;

// pour gestion des numéros temporisés par l'interface logicielle, afin d'éviter
// les "numéros brulés qui nécessitent des reset manuels des modems !!! (pour un système
// automatique, c'est très mal vu !!

#define MAX_APPEL_TEMPORISE	16 // 16 numéros temporisés maxi... après on refuse les appels..

#define LEN_MAX_NAME_TEMPORIZE 50	// longueur maxi d'une adresse d'appel temporisée

typedef struct _sDevIOCIAPITemporize{
		CHAR	pszEntryName[LEN_MAX_NAME_TEMPORIZE+1];	// nom du système distant en cours de numéro temporisé.
		ULONG	ulTimeStart;	// seconde au moment de mise en liste
}_DEVIO_CIAPI_TEMPORISE;


typedef struct _sDevIOCIAPIContext{
	ULONG	ulTempsAppelTemporise;	// pour les appels temporisés (numéros brulés)
	USHORT	usLastErrorStatus;		// pour la simulation d'erreurs canal
	_DEVIO_CIAPI_TEMPORISE sTemporise[MAX_APPEL_TEMPORISE];
}_DEVIO_CIAPI_CONTEXT,*_PDEVIO_CIAPI_CONTEXT;

_DEVIO_CIAPI_CONTEXT sDevIOCIAPIContext;


// fonction de simulation des erreurs pouvant être définies pour un CANAL
DEVIO_KIT USHORT DevioCISimulError(VOID)
{
USHORT usStatus;
	
	// les erreurs pouvant être retournées lors d'une CONNECTION sont entre EDVIO_ERROR_OPEN et
	// DEVIO_NO_DIAL_TONE
	if((sDevIOCIAPIContext.usLastErrorStatus <= DEVIO_FIRST_ERROR_CNX) ||
	   (sDevIOCIAPIContext.usLastErrorStatus > DEVIO_LAST_ERROR_CNX))
	{
		sDevIOCIAPIContext.usLastErrorStatus = DEVIO_FIRST_ERROR_CNX +1;
	}

	// simul une erreur modem
	usStatus = sDevIOCIAPIContext.usLastErrorStatus++;


return(usStatus);
}

VOID   DevioFctHdlWarningTimerSession(USHORT   usIdxTimer,
					           PVOID    pvContext)
{
_PDEVIO_CNX_CONTEXT	psDevIoCnxContext;
DEVIO_SRV_STATUS srvStatus;

	psDevIoCnxContext = (_PDEVIO_CNX_CONTEXT)pvContext ;

	memset( &srvStatus, 0, sizeof(srvStatus) );
	srvStatus.sObjectId.usObjectType = DEVIO_CHANNEL;
	srvStatus.sObjectId.hObjectHandle = psDevIoCnxContext->sCnx.sChannel.sHeader.hHandle;
	srvStatus.sStatus.usChannel = DEVIO_WARNING_SESSION_TIME;
	strcpy(srvStatus.aucEquipmentCallAddress,psDevIoCnxContext->sCnx.aucEquipmentCallAddress);
	DevIOReqSend(
				(PSTR) aucDevIOInternalName,
				DEVIO_RID_STATUS,
				&srvStatus,
				sizeof(srvStatus),
				DEVIO_PRIORITY_HIGHT
				);
}


VOID   DevioFctHdlTimerSession(USHORT   usIdxTimer,
					           PVOID    pvContext)
{
_PDEVIO_CNX_CONTEXT	psDevIoCnxContext;

	psDevIoCnxContext = (_PDEVIO_CNX_CONTEXT)pvContext ;

	// envoyer une demnde de déconnexion au module
	// en indicant la cause d'erreur
	psDevIoCnxContext->sCnx.sHeader.sStatus.usChannel = DEVIO_TIMEOUT_SESSION;

	// ED le 10/4/2007 pour être sur que se soit mis...
	strcpy(psDevIoCnxContext->sCnx.sChannelInterface.sHeader.aucName,aucDevIOInternalName);

	DevIOReqSend(aucDevIOInternalName,
					DEVIO_RID_UNSOLLICITED_DISCONNECTION,
					&(psDevIoCnxContext->sCnx) ,
					sizeof(psDevIoCnxContext->sCnx),
					DEVIO_PRIORITY_HIGHT);

}

VOID   DevioFctHdlWarningTimerInactivity(USHORT   usIdxTimer,
					           PVOID    pvContext)
{
_PDEVIO_CNX_CONTEXT	psDevIoCnxContext;
DEVIO_SRV_STATUS srvStatus;

	psDevIoCnxContext = (_PDEVIO_CNX_CONTEXT)pvContext ;

	memset( &srvStatus, 0, sizeof(srvStatus) );
	srvStatus.sObjectId.usObjectType = DEVIO_CHANNEL;
	srvStatus.sObjectId.hObjectHandle = psDevIoCnxContext->sCnx.sChannel.sHeader.hHandle;
	srvStatus.sStatus.usChannel = DEVIO_WARNING_INACTIVITY_TIME;
	strcpy(srvStatus.aucEquipmentCallAddress,psDevIoCnxContext->sCnx.aucEquipmentCallAddress);

	DevIOReqSend(
				(PSTR) aucDevIOInternalName,
				DEVIO_RID_STATUS,
				&srvStatus,
				sizeof(srvStatus),
				DEVIO_PRIORITY_HIGHT
				);
}

VOID   DevioFctHdlTimerInactivity(USHORT   usIdxTimer,
									PVOID    pvContext)
{
_PDEVIO_CNX_CONTEXT	psDevIoCnxContext;

	psDevIoCnxContext = (_PDEVIO_CNX_CONTEXT)pvContext ;

	// envoyer une demnde de déconnexion au module
	// en indicant la cause d'erreur
	psDevIoCnxContext->sCnx.sHeader.sStatus.usChannel = DEVIO_TIMEOUT_ACTIVITY;

	// ED le 10/4/2007 pour être sur que se soit mis...
	strcpy(psDevIoCnxContext->sCnx.sChannelInterface.sHeader.aucName,aucDevIOInternalName);

	DevIOReqSend(aucDevIOInternalName,
					DEVIO_RID_UNSOLLICITED_DISCONNECTION,
					&(psDevIoCnxContext->sCnx) ,
					sizeof(psDevIoCnxContext->sCnx),
					DEVIO_PRIORITY_HIGHT);

}

DEVIO_KIT BOOL DevIOCnxIsTemporize(PSZ pszEntryName)
{
BOOL bTemporise = FALSE ;
USHORT usCmp;
time_t ulCourantTime;

	// on vérifie si l'entrée n'a pas était placée en liste de numéros temporisés
	// pour éviter les numéros brulés.
	for(usCmp = 0 ; usCmp < MAX_APPEL_TEMPORISE ; usCmp++)
	{
		if(_stricmp(pszEntryName,sDevIOCIAPIContext.sTemporise[usCmp].pszEntryName) == 0 )
		{
			// le système est présent : depuis quand ?
			time_t ullTime = 0;
			ulCourantTime = time(&ullTime);
			
			if((ulCourantTime - sDevIOCIAPIContext.sTemporise[usCmp].ulTimeStart) < 
												sDevIOCIAPIContext.ulTempsAppelTemporise )
			{
				bTemporise = TRUE ;
			}
			else
			{
				// le numéro n'est plus temporisé.. on enlève
				strcpy(sDevIOCIAPIContext.sTemporise[usCmp].pszEntryName,"");
			}
		}
	}

return(bTemporise);
}


DEVIO_KIT BOOL DevIOCnxSetTemporize(PSZ pszEntryName)
{
BOOL bEnregistre = FALSE ;
USHORT usCmp;

	// le numéro est temporisé suite à une erreur d'appel qui pourrait
	// conduire à un numéro brulé
	for(usCmp = 0 ; usCmp < MAX_APPEL_TEMPORISE ; usCmp++)
	{
		if(_stricmp("",sDevIOCIAPIContext.sTemporise[usCmp].pszEntryName) == 0 )
		{
			// une place vide : on stocke l'heure de début de tamporisation
			time_t ullTime = sDevIOCIAPIContext.sTemporise[usCmp].ulTimeStart;
			time(&ullTime);

			//on mémorise le nom de l'équipement ou le numéro d'appel
			strcpy(sDevIOCIAPIContext.sTemporise[usCmp].pszEntryName,pszEntryName);
			
			// le numéro a pu être temporisé
			bEnregistre = TRUE ;
			break;
		}
	}


	if(!bEnregistre)
	{
		// on est saturé : un moyen simple est de retarder les appels..
		Sleep(sDevIOCIAPIContext.ulTempsAppelTemporise );
		// la prochaine fois le numéro et les autres auront leur chance
	}

return(bEnregistre);
}

DEVIO_KIT VOID DevIOCnxSetTimeTemporize(ULONG ulTempsAppelTemporise)
{
	// temps d'attente dans la liste des numéros brulés , interne à l'API
	// pour éviter d'aller en numéros brulé modem et éviter les reset manuels
	sDevIOCIAPIContext.ulTempsAppelTemporise = ulTempsAppelTemporise;
}


// enregistrement d'une CONNECTION 
DEVIO_KIT BOOL DevIOCnxAlloc(PDEVIO_SRV_CNX pCnx,PUSHORT pusIdCnx)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
BOOL  bAllocated = FALSE;

	if(pCnx)
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext && !bAllocated; usCmp++)
		{
			// recherche d'une place libre...
			if(!psDevIoCnxContext[usCmp].bBusy )
			{
				psDevIoCnxContext[usCmp].bBusy = TRUE ; // conexion en traitement.
				psDevIoCnxContext[usCmp].bUnsollicited = FALSE ; // connexion non sollicitée

				if(pusIdCnx)
				{
					// retourner l'indice dans la structure des contextes de connexion allouées
					pCnx->sHeader.usIdCnx = *pusIdCnx = usCmp;

				}

				psDevIoCnxContext[usCmp].sCnx = *pCnx ; // mémoriser les infos de CONNECTION
				// on a pu allouer
				bAllocated = TRUE ;

				// CONNECTION en cours ; 
			}
		}
	}

return(bAllocated);
}

DEVIO_KIT BOOL DevIOUnsollicitedCnxAlloc(PDEVIO_SRV_CNX pCnx,PUSHORT pusIdCnx)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
BOOL  bAllocated = FALSE;

	if(pCnx)
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext && !bAllocated; usCmp++)
		{
			// recherche d'une place libre...
			if(!psDevIoCnxContext[usCmp].bBusy )
			{
				psDevIoCnxContext[usCmp].bBusy = TRUE ; // conexion en traitement.
				psDevIoCnxContext[usCmp].bUnsollicited = TRUE ; // connexion  sollicitée

				if(pusIdCnx)
				{
					// retourner l'indice dans la structure des contextes de connexion allouées
					pCnx->sHeader.usIdCnx = *pusIdCnx = usCmp;

				}

				psDevIoCnxContext[usCmp].sCnx = *pCnx ; // mémoriser les infos de CONNECTION
				// on a pu allouer
				bAllocated = TRUE ;

				// CONNECTION en cours ; 
			}
		}
	}

return(bAllocated);
}


DEVIO_KIT BOOL DevIOCnxGetHandle(PDEVIO_SRV_CNX pCnx,USHORT usIdCnx, PHANDLE pHandleCnx)
{
BOOL bTrouve = FALSE;
USHORT usCmp;
	// mémoriser et retourner le handle pour le serveur qui le communiquera aux interfaces
	// équipement lors des demandes de de services en liens avec l'interface canal
	// exemple : un HANDLE de port COM, un HANDLE RAS... Ce HANDLE est utilisé en émission
	// par exemple

	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (pCnx) )
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche d'une place libre...
			if(psDevIoCnxContext[usCmp].bBusy  && 
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentName,pCnx->aucEquipmentName) == 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentAddress, pCnx->aucEquipmentAddress)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentParameters, pCnx->aucEquipmentParameters)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress)== 0 )
				)
			{
				// c'est le même équipement
				bTrouve = TRUE;
				break;
			}
		}
		
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		// retourner le handle pour le serveur qui le communiquera aux interfaces
		// équipement lors des demandes de devices en liens avec l'interface canal
		// exemple : un HANDLE de port COM, un HANDLE RAS...
		*pHandleCnx  = psDevIoCnxContext[usCmp].sCnx.sHeader.hHandleCnx ;
	}

return(bTrouve);
}

// désenregistrement d'une CONNECTION 
DEVIO_KIT BOOL DevIOCnxFree(PDEVIO_SRV_CNX pCnx,USHORT usIdCnx)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
BOOL  bFree = FALSE;
BOOL bTrouve = FALSE;

	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (pCnx) )
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche de la connexion...
			/*
			if(psDevIoCnxContext[usCmp].bBusy  && 
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentName,pCnx->aucEquipmentName) == 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentAddress, pCnx->aucEquipmentAddress)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentParameters, pCnx->aucEquipmentParameters)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress)== 0 )
				)
				*/
			if(psDevIoCnxContext[usCmp].bBusy  && 
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentCallAddress, 
													pCnx->aucEquipmentCallAddress)== 0 )
				)
			{
				// c'est le même équipement d'après son numéro d'appel
				bTrouve = TRUE;
				break;
			}
		}
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		// arrêt du timer de surveillance session
		DevIOTimerStop( psDevIoCnxContext[usCmp].usSessionTimer);
		// arrêt du timer de surveillance d'activité
		DevIOTimerStop(psDevIoCnxContext[usCmp].usInactivityTimer );
		
		// conexion hors traitement.
		psDevIoCnxContext[usCmp].bBusy = FALSE ; 
		 // RAZ les infos de CONNECTION
		memset(&(psDevIoCnxContext[usCmp].sCnx),0,sizeof(psDevIoCnxContext[usCmp].sCnx));
		// on a pu allouer
		bFree = TRUE ;
	}

return(bFree);
}
DEVIO_KIT ULONG DevIOFindTimeOutRatio(PSZ pszArguments,PSZ pszArgToFind,ULONG ulTimeOut )
{
	ULONG ratio;
	ULONG ulWarningTimeOUT = 0;
	PSZ pszFind=0;
	if(!ulTimeOut) //on a même pas de timeout
		return 0;

	pszFind = strstr(pszArguments,pszArgToFind);
	if(!pszFind)
		return 0; //on a même pas d'argument
	if(strlen(pszFind) <  (strlen(pszArgToFind)+2) )
		return 0; //on a même pas d'argument valide
	
	ratio = atoi(&pszFind[strlen(pszArgToFind)+1]);

	if((ratio<=0)||(ratio >= 100))
		return 0;

	ulWarningTimeOUT = ((ulTimeOut*1000)/100)*ratio;
	
	return ulWarningTimeOUT;	
}

// désenregistrement d'une CONNECTION 
DEVIO_KIT BOOL DevIOCnxSuccess(PDEVIO_SRV_CNX pCnx, USHORT usIdCnx, HANDLE HandleCnx)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
BOOL  bSuccess = FALSE;
BOOL bTrouve = FALSE;

	
	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (pCnx) )
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche de la CONNECTION...
			if(psDevIoCnxContext[usCmp].bBusy  && 
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentName,pCnx->aucEquipmentName) == 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentAddress, pCnx->aucEquipmentAddress)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentParameters, pCnx->aucEquipmentParameters)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress)== 0 )
				)
			{
				bTrouve =  TRUE ;
				break;
			}
		}
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		// lancement du timer de surveillance de session si non NULL (= infini)
		if(pCnx->sChannelParameters.ulTimeOutSession) // non périodique, de N secondes 
		{
			ULONG ulPresqueTimeout = DevIOFindTimeOutRatio(pCnx->sChannelParameters.aucParameters,
															DEVIO_ARGUMENT_WARNING_SESSION,
															pCnx->sChannelParameters.ulTimeOutSession);

			DevIOTimerSetWarningCallBack(psDevIoCnxContext[usCmp].usSessionTimer,NULL,0); //pour le remettre à zero dans le cas d'une réutilisation
			
			if(ulPresqueTimeout)
				DevIOTimerSetWarningCallBack(psDevIoCnxContext[usCmp].usSessionTimer,DevioFctHdlWarningTimerSession,ulPresqueTimeout);
			
			usErreur = DevIOTimerStart(psDevIoCnxContext[usCmp].usSessionTimer,
						FALSE,pCnx->sChannelParameters.ulTimeOutSession * 1000L); // en ms
		}
		if(!usErreur)
		{
			// lancement du timer de surveillance d'activité si non NULL (= infini)
			if(pCnx->sChannelParameters.ulInactivityDetectionDelay)  // non périodique, de P secondes 
			{
				ULONG ulPresqueTimeout = DevIOFindTimeOutRatio(pCnx->sChannelParameters.aucParameters,
															DEVIO_ARGUMENT_WARNING_INACTIVITY,
															pCnx->sChannelParameters.ulInactivityDetectionDelay);

				DevIOTimerSetWarningCallBack(psDevIoCnxContext[usCmp].usInactivityTimer,NULL,0); //pour le remettre à zero dans le cas d'une réutilisation
				
				if(ulPresqueTimeout)
					DevIOTimerSetWarningCallBack(psDevIoCnxContext[usCmp].usInactivityTimer,DevioFctHdlWarningTimerInactivity,ulPresqueTimeout);

				usErreur= DevIOTimerStart(psDevIoCnxContext[usCmp].usInactivityTimer,
							FALSE,pCnx->sChannelParameters.ulInactivityDetectionDelay * 1000L); // en ms

				if(usErreur)
				{	
					// Arreter le timer session
					DevIOTimerStop(psDevIoCnxContext[usCmp].usSessionTimer);
				}
			}
		}
	
		if(!usErreur)
		{
			// on a pu activer les timer
			bSuccess = TRUE ;
			
			// mémoriser le HANDLE du canal sur lequel a lieu la connexion
			// 
			psDevIoCnxContext[usCmp].sCnx.sHeader.hHandleCnx = HandleCnx;
			

			if(pCnx)
			{
				// retourner dans la requete le HANDLE du canal connecté (exemple HANDLE
				// d'un port COM ou Handle RAS...
				pCnx->sHeader.hHandleCnx = HandleCnx;	
			}
		}

	}

return(bSuccess);
}

DEVIO_KIT USHORT DevIOCnxExtendSession(PDEVIO_SRV_CNX pCnx, USHORT usIdCnx)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
USHORT usCmp;
BOOL  bSuccess = FALSE;
BOOL bTrouve = FALSE;

	
	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (pCnx) )
	{
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche de la CONNECTION...
			if(psDevIoCnxContext[usCmp].bBusy  && 
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentName,pCnx->aucEquipmentName) == 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentAddress, pCnx->aucEquipmentAddress)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentParameters, pCnx->aucEquipmentParameters)== 0 ) &&
				(_stricmp(psDevIoCnxContext[usCmp].sCnx.aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress)== 0 )
				)
			{
				bTrouve =  TRUE ;
				break;
			}
		}
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		usErreur = DEVIO_BAD_OBJECT;
		if(DevIOTimerIsRunning(psDevIoCnxContext[usCmp].usSessionTimer))
			usErreur = DevIOTimerRestart(psDevIoCnxContext[usCmp].usSessionTimer); 
		
	}

return(usErreur);
}

DEVIO_KIT VOID	DevIOCnxFreeContext(VOID)
{
	if(psDevIoCnxContext)
		MemFree(psDevIoCnxContext);
}

DEVIO_KIT USHORT DevIOCnxAllocContext(USHORT usMaxContext)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;

	usDevIOMaxCnxContext = usMaxContext;

	/// réserver les contextes de CONNECTION ;
	psDevIoCnxContext = MemAlloc(usDevIOMaxCnxContext * sizeof(_DEVIO_CNX_CONTEXT));

	if(psDevIoCnxContext)
	{
		for(usCmp = 0 ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// allocation d'un TIMER par CONNECTION simultanée possible
			usErreur = DevIOTimerAlloc(DevioFctHdlTimerSession,
						 &(psDevIoCnxContext[usCmp].usSessionTimer),  
						 1000,				// la résolution d'une seconde
						 (PVOID)&(psDevIoCnxContext[usCmp]));        
			
			if(!usErreur)
			{
				// allocation d'un TIMER par CONNECTION simultanée possible
				usErreur = DevIOTimerAlloc(DevioFctHdlTimerInactivity,
						 &(psDevIoCnxContext[usCmp].usInactivityTimer),  
						 1000,				// la résolution d'une seconde
						 (PVOID)&(psDevIoCnxContext[usCmp]));        
				
				if(usErreur)
				{
					// erreur allocation Timer
					usErreur = DEVIO_SYSTEM_ERROR;
					break;
				}
			}
			else
			{
				// erreur allocation Timer
				usErreur = DEVIO_SYSTEM_ERROR;
				break;
			}
		}
	}
	else
	{
		// erreur allocation contexte
		usErreur = DEVIO_SYSTEM_ERROR;
	}

return(usErreur);
}

DEVIO_KIT BOOL DevIOChannelActivitySuccess(PCHAR paucChannelAddress, USHORT usIdCnx)
{
USHORT	usCmp;
BOOL bTrouve = FALSE;

	// l'interface canal indique qu'il y a de l'activité sur le canal
	// on relance le timout de surveillance activité.

	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (paucChannelAddress) )
	{
		// on recherche le canal, précisé de par son adresse
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche des connexions...et du canal
			// !!! attention il peut y avoir plusieur connexion sur un même canal (exemple réseau point
			// à point : donc balayer toutes les connexions ouvertes..

			if(psDevIoCnxContext[usCmp].bBusy  && 
			(_stricmp(psDevIoCnxContext[usCmp].sCnx.sChannel.aucAddress,paucChannelAddress) == 0 ) )
			{
				bTrouve = TRUE;
				break;
			}
		}
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		// !!! attention il peut y avoir plusieur connexion sur un même canal (exemple réseau point
		// à point : donc balayer toutes les connexions ouvertes..
		// Arréter et relancer le timer d'activité
		if(psDevIoCnxContext[usCmp].sCnx.sChannelParameters.ulInactivityDetectionDelay)  // non périodique, de P secondes 
		{
			DevIOTimerStop(psDevIoCnxContext[usCmp].usInactivityTimer);
			// relance du timer
			DevIOTimerStart(psDevIoCnxContext[usCmp].usInactivityTimer,
			FALSE,psDevIoCnxContext[usCmp].sCnx.sChannelParameters.ulInactivityDetectionDelay 
																			* 1000L); // en ms
		}
	}

return(bTrouve);
}

DEVIO_KIT BOOL DevIOChannelGetValueTimer(PCHAR paucChannelAddress, USHORT usIdCnx,
										 PULONG pulTimeSession, PULONG pulTimeInactivity)
{
USHORT	usCmp;
BOOL bTrouve = FALSE;

	*pulTimeInactivity = 0L ;
	*pulTimeSession = 0L;

	// l'interface canal indique qu'il y a de lactivité sur le canal
	// on relance le timout de surveillance activité.

	if((usIdCnx == DEVIO_UNSIGNIFIANT_S) && (paucChannelAddress) )
	{
		// on recherche le canal, précisé de par son adresse
		for(usCmp = 0  ; usCmp < usDevIOMaxCnxContext ; usCmp++)
		{
			// recherche des connexions...et du canal
			// !!! attention il peut y avoir plusieur connexion sur un même canal (exemple réseau point
			// à point : donc balayer toutes les connexions ouvertes..

			if(psDevIoCnxContext[usCmp].bBusy  && 
			(_stricmp(psDevIoCnxContext[usCmp].sCnx.sChannel.aucAddress,paucChannelAddress) == 0 ) )
			{
				bTrouve = TRUE;
				break;
			}
		}
	}
	else if(usIdCnx < usDevIOMaxCnxContext )
	{
		bTrouve = TRUE;
		usCmp = usIdCnx ;
	}

	if(bTrouve)
	{
		// !!! attention il peut y avoir plusieur connexion sur un même canal (exemple réseau point
		// à point : donc balayer toutes les connexions ouvertes..
		// Arréter et relancer le timer d'activité
		if(psDevIoCnxContext[usCmp].sCnx.sChannelParameters.ulInactivityDetectionDelay)  // non périodique, de P secondes 
		{
			*pulTimeInactivity = DevIOTimerValue(psDevIoCnxContext[usCmp].usInactivityTimer);
		}
		if(psDevIoCnxContext[usCmp].sCnx.sChannelParameters.ulTimeOutSession)  // non périodique, de P secondes 
		{
			*pulTimeSession = DevIOTimerValue(psDevIoCnxContext[usCmp].usSessionTimer);
		}
	}

return(bTrouve);
}

DEVIO_KIT USHORT DevIOGetICCallAddress (E_DEVIO_IC_TYPE eICType, PSZ pszCallAddress)
{
USHORT	usError = DEVIO_OK;
PCHAR	pszToken;
CHAR	szCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];
INT		iSocket;
CHAR	szIP[DEVIO_LEN_CALL_ADDRESS + 1];
CHAR	szBuffer[6];

	strcpy (szCallAddress, pszCallAddress);

	switch (eICType)
	{
	case DEVIO_IC_TCPIP:
		// recherche un formatage d'adresse IP
		pszToken = strstr (szCallAddress, "-TCP");
		if (pszToken)
		{
			pszToken = strstr (pszToken, " ");
			if (pszToken[1] == 'C')
			{
				// recupere au moins 1 parametre
				if (sscanf (&pszToken[3], "%d", &iSocket) >= 1)
				{
					// reformate et renvoi l'adresse dans la convention précédente
					memset (pszCallAddress,0, DEVIO_LEN_CALL_ADDRESS);
					sprintf (pszCallAddress, "-C %d",  iSocket);
				}
				else
				{
					usError = DEVIO_BAD_CONFIG;
				}
			}
			else if (pszToken[1] == 'S')
			{
				// recupere au moins 2 parametres
				if (sscanf (&pszToken[3], "%s%d", szIP, &iSocket) >= 2)
				{
					// reformate et renvoi l'adresse dans la convention précédente
					memset (pszCallAddress,0, DEVIO_LEN_CALL_ADDRESS);
					sprintf (pszCallAddress, "-S %s %d", szIP, iSocket);
				}
				else
				{
					usError = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				usError = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			usError = DEVIO_BAD_CONFIG;
		}

		break;

	case DEVIO_IC_TAPI:
		// recherche un formatage d'adresse RTC
		pszToken = strstr (szCallAddress, "-PSTN");
		if (pszToken)
		{
			// reformate et renvoi l'adresse dans la convention précédente
			memset (pszCallAddress,0, DEVIO_LEN_CALL_ADDRESS);

			if (sscanf (pszToken, "%s%s", szBuffer ,pszCallAddress) < 2)
			{
				usError = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			usError = DEVIO_BAD_CONFIG;
		}

		break;

	case DEVIO_IC_RAS:
		// recherche un formatage d'adresse RAS
		pszToken = strstr (szCallAddress, "-RAS ");
		if (pszToken)
		{
			// reformate et renvoi l'adresse dans la convention précédente
			memset (pszCallAddress,0, DEVIO_LEN_CALL_ADDRESS);

			if (sscanf (pszToken, "%s%s", szBuffer ,pszCallAddress) < 2)
			{
				usError = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			usError = DEVIO_BAD_CONFIG;
		}

		break;

	default:
		break;
	}

	return (usError);
}

DEVIO_KIT PDEVIO_SRV_CNX DevIOCnxGetData( USHORT usIdCnx )
{
	PDEVIO_SRV_CNX pCnx = 0;
	if ( usIdCnx < usDevIOMaxCnxContext && psDevIoCnxContext[usIdCnx].bBusy )
		pCnx = &psDevIoCnxContext[usIdCnx].sCnx;
	return pCnx;
}

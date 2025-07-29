//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLUTWmasterUtil.c			V1.0					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Petites fonctions utilitaires...

/**   Fichier couches Liaison / réseau UNITELWAY Maître)					 **/
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLUtwMaster.dll 
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwMaster (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"
#include "time.h"


#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEDLLUTW.h"	// include propre aux interfaces DLL UTW maître - esclave
#include "DevioIEDLLUTWMasterSlave.h"	// include propre à la DLL UTW Maître

#include "DevioIEUTWAddress.h"	// include propre aux interfaces DLL UTW maître - esclave

ULONG ulMaxTimeInFifo; // temps de présence maximal d'un sélecting dans la fifo après émission
					  // correcte vers l'équipement

extern  UTW_CONTEXT_CHANNEL sChannelContext[UTW_MAX_CHANNEL];

VOID UTWFillAddrAndGATE(UCHAR *pucFrame, UCHAR* pucAddrStation, UCHAR ucGate)
{
PCHAR pcStr;

	// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_ADR))
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_ADR));
    else
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON] = 0x64;

    pucFrame[UTW_NPDU_OFFSET_TYPE] = UTW_ADRESSAGE_STANDARD;

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_NET))
        pucFrame[UTW_NPDU_OFFSET_NET]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_NET) );
    else
        pucFrame[UTW_NPDU_OFFSET_NET]  = 0;

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_STAT))
        pucFrame[UTW_NPDU_OFFSET_STAT]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_STAT));
    else
        pucFrame[UTW_NPDU_OFFSET_STAT] = 0xFE;

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_GATE))
        pucFrame[UTW_NPDU_OFFSET_GATE]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_GATE));
    else
        pucFrame[UTW_NPDU_OFFSET_GATE] = ucGate;

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_MODULE))
        pucFrame[UTW_NPDU_OFFSET_MOD]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_MODULE));
    else
        pucFrame[UTW_NPDU_OFFSET_MOD]  = 0xFE;

    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_CHANNEL))
	{
		//Si val de Gate = 5 => Coupleur. Communication avec un esclave donc ajout de 100 a la val de voie
		//Sinon la val de la voie doit etre inchangée
		if( pucFrame[UTW_NPDU_OFFSET_GATE] == 0x05 )
			pucFrame[UTW_NPDU_OFFSET_VOIE]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_CHANNEL)) + 0x64;
		else
			pucFrame[UTW_NPDU_OFFSET_VOIE]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_CHANNEL));
	}
    else
        pucFrame[UTW_NPDU_OFFSET_VOIE] = 0x00;//pucFrame[UTW_NPDU_OFFSET_VOIE] = 0x64;
}

// Fonction permettant l'émission d'un Statut de com propre à un équipement, vers le serveur.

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

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_STATUS,&sSrvStatus);
	// et faire suivre au serveur
	DevIOReqSend(aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}


INT UTWExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut)
{
USHORT usWaitAfterEchange = 1 ; // par défaut, une milli pour le retournement.
PSZ pszParameterInt ;
CHAR  pszAllParametersSave[MAX_PATH];
INT iParameter  ;

	// pa rdéafut une valeur
	iParameter = iDefaut;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameterInt = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		iParameter = atoi(pszParameterInt);
	}

return(iParameter);
}
//JR
USHORT UTWGetIndexEq(USHORT usCanal,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW)
{
USHORT usIndiceEq ; // indice de l'equipement logique 
USHORT usIndice;

	usIndiceEq = UTW_MAX_EQUIPEMENT_LOGIQUE ; //par defaut

	for(usIndice = 0; usIndice < UTW_MAX_EQUIPEMENT_LOGIQUE ;usIndice++)
	{
		if(	(sChannelContext[usCanal].asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)&&
			(sChannelContext[usCanal].asEquipmentContext[usIndice].usModuleUTW	== usModuleUTW)&&
			(sChannelContext[usCanal].asEquipmentContext[usIndice].usChannelUTW	== usChannelUTW)	)
		{
			usIndiceEq = usIndice;
			break;
		}	
	}
	if(usIndiceEq == UTW_MAX_EQUIPEMENT_LOGIQUE )
	{
		//pas trouver
		usIndiceEq = sChannelContext[usCanal].usIndiceEqLogic;
		sChannelContext[usCanal].usIndiceEqLogic++;
	}

return(usIndiceEq);
}

USHORT UTWFoundOneRequetWithAdrLiason(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usStartIndice)
{
USHORT usIndiceEq ; // indice de l'equipement logique 
USHORT usIndice;
BOOL   bFind = FALSE;

	usIndiceEq = UTW_MAX_EQUIPEMENT_LOGIQUE ; //par defaut

	for(usIndice = usStartIndice; usIndice < UTW_MAX_EQUIPEMENT_LOGIQUE ;usIndice++)
	{
		if(	psContextChannel->asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)
		{
			
			// si des sélecting à faire sur cet équipement, on les fait un à un, sous réserve d'une
			// régulation du nombre de sélecting en attente à un instant donné.
			psContextChannel->psCurrentSelecting = 
				                  UTWSelectingPermission(
									psContextChannel->asEquipmentContext[usIndice].psQueueSelecting,
									psContextChannel->asEquipmentContext[usIndice].usMaxSelecting);
			if(psContextChannel->psCurrentSelecting)
			{
				usIndiceEq = usIndice;
				bFind = TRUE;
				break;
			}
		}	
	}
	if(!bFind)
	{
		for(usIndice = 0; usIndice < usStartIndice ;usIndice++)
		{
			if(	psContextChannel->asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)
			{
				
				// si des sélecting à faire sur cet équipement, on les fait un à un, sous réserve d'une
				// régulation du nombre de sélecting en attente à un instant donné.
				psContextChannel->psCurrentSelecting = 
									  UTWSelectingPermission(
										psContextChannel->asEquipmentContext[usIndice].psQueueSelecting,
										psContextChannel->asEquipmentContext[usIndice].usMaxSelecting);
				if(psContextChannel->psCurrentSelecting)
				{
					usIndiceEq = usIndice;
					bFind = TRUE;
					break;
				}
			}	
		}

	}



return(usIndiceEq);
}



USHORT UTWFoundOneIndexEqWithAdrLiason(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usStartIndice)
{
USHORT usIndiceEq ; // indice de l'equipement logique 
USHORT usIndice;

	usIndiceEq = UTW_MAX_EQUIPEMENT_LOGIQUE ; //par defaut

	for(usIndice = usStartIndice; usIndice < UTW_MAX_EQUIPEMENT_LOGIQUE ;usIndice++)
	{
		if(	psContextChannel->asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)
		{
			usIndiceEq = usIndice;
			break;
		}	
	}



return(usIndiceEq);
}

//JR
USHORT UTWRetrieveIndexEq(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW)
{
USHORT usIndiceEq ; // indice de l'equipement logique 
USHORT usIndice;

	usIndiceEq = UTW_MAX_EQUIPEMENT_LOGIQUE ; //par defaut

	for(usIndice = 0; usIndice < UTW_MAX_EQUIPEMENT_LOGIQUE ;usIndice++)
	{
		if(	(psContextChannel->asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)&&
			(psContextChannel->asEquipmentContext[usIndice].usModuleUTW	== usModuleUTW)&&
			(psContextChannel->asEquipmentContext[usIndice].usChannelUTW	== usChannelUTW)	)
		{
			usIndiceEq = usIndice;
			break;
		}	
	}

return(usIndiceEq);
}
//JR 
USHORT UTWExtractIndexEq(USHORT usCanal,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW)
{
USHORT usIndiceEq ; // indice de l'equipement logique 
USHORT usIndice;

	usIndiceEq = UTW_MAX_EQUIPEMENT_LOGIQUE ; //par defaut

	for(usIndice = 0; usIndice < UTW_MAX_EQUIPEMENT_LOGIQUE ;usIndice++)
	{
		if(	(sChannelContext[usCanal].asEquipmentContext[usIndice].usAdrLiasonUTW == usAdrLiasonUTW)&&
			(sChannelContext[usCanal].asEquipmentContext[usIndice].usModuleUTW	== usModuleUTW)&&
			(sChannelContext[usCanal].asEquipmentContext[usIndice].usChannelUTW	== usChannelUTW)	)
		{
			usIndiceEq = usIndice;
			break;
		}	
	}

return(usIndiceEq);
}
//JR
VOID UTWExtractAdrUTW(PSZ pszEquipmentAddress,PUSHORT pusAdrLiasonUTW,PUSHORT pusModuleUTW, PUSHORT pusChannelUTW)
{
PSZ pszPrefixe;



	*pusAdrLiasonUTW = UTW_MAX_EQUIPEMENT_LOGIQUE  ; // adresse fausse par défaut
	*pusModuleUTW	 = 0;	// réseau maitre esclave par default
	*pusChannelUTW = 0;		// adresse maitre par défault;

	pszPrefixe = strstr(pszEquipmentAddress,UTW_PREFIXE_CONF_ADR);

	if(pszPrefixe)
	{
		// extraire l'adresse liaison
		*pusAdrLiasonUTW = atoi(pszPrefixe+strlen(UTW_PREFIXE_CONF_ADR));
	}

	pszPrefixe = strstr(pszEquipmentAddress,UTW_PREFIXE_CONF_MODULE);

	if(pszPrefixe)
	{
		// extraire l'adresse liaison
		*pusModuleUTW = atoi(pszPrefixe+strlen(UTW_PREFIXE_CONF_MODULE));
	}
	else
	{
		*pusModuleUTW = 0xFE;
	}
	pszPrefixe = strstr(pszEquipmentAddress,UTW_PREFIXE_CONF_CHANNEL);

	if(pszPrefixe)
	{
		// extraire l'adresse liaison
		*pusChannelUTW = atoi(pszPrefixe+strlen(UTW_PREFIXE_CONF_CHANNEL));
	}
	else
	{
		*pusChannelUTW = UTW_OFFSET_CHANNEL_UTW;
	}
	
}




USHORT UTWExtractAdrLiaison(PSZ pszEquipmentAddress)
{
PSZ pszUTWPrefixe;
USHORT usAdrLiaison;

	usAdrLiaison = UTW_MAX_ADR_LIAISON + 1 ; // adresse fausse par défaut

	pszUTWPrefixe = strstr(pszEquipmentAddress,UTW_PREFIXE_CONF_ADR);

	if(pszUTWPrefixe)
	{
		// extraire l'adresse liaison
		usAdrLiaison = atoi(pszUTWPrefixe+strlen(UTW_PREFIXE_CONF_ADR));
	}
	

return(usAdrLiaison);
}

// Insertion des DLE de transparence et du BCC
// 
UINT UTWDLEAndBCC(UCHAR  acPdu[], UCHAR  acPduDleBcc[])
{
UCHAR ucBcc;
UINT uiCmpBytePdu,uiCmpBytePduDleBcc,uiLongData;

   ucBcc = 0;
   uiCmpBytePduDleBcc = 0;

   // on ne touche pas les trois premiers caractères DLE, STX, ADR_Liaison
	for (uiCmpBytePdu=0;uiCmpBytePdu < UTW_LPDU_OFFSET_LEN_DATA;uiCmpBytePdu++)
	{
		acPduDleBcc[uiCmpBytePduDleBcc++]=acPdu[uiCmpBytePdu];
		ucBcc += acPdu[uiCmpBytePdu];
     }

	// on extrait la longeur des DATA native (longeur du champs data_liaison
	uiLongData =acPdu[UTW_LPDU_OFFSET_LEN_DATA];

	// Le BCC est calculé de l'octet de LONGUEUR inclu jusqu'à la fin des DATA
	// l'octet LONGEUR est soumis 

	for (uiCmpBytePdu = UTW_LPDU_OFFSET_LEN_DATA;
		 uiCmpBytePdu < UTW_LPDU_OFFSET_LEN_DATA + 1 + uiLongData;
		 uiCmpBytePdu++)
    {
		ucBcc += acPdu[uiCmpBytePdu];

		if ((acPduDleBcc[uiCmpBytePduDleBcc++]=acPdu[uiCmpBytePdu])==DLE)
		{
			acPduDleBcc[uiCmpBytePduDleBcc++] = DLE;
			ucBcc += DLE;
		}
     }
   
	acPduDleBcc[uiCmpBytePduDleBcc++] = ucBcc;
   
	// retourne la longeur réélle de la trame finalisée
return(uiCmpBytePduDleBcc);
}

USHORT	UTWAddApplicationRequest(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								 PDEVIOIEDLLSENDRECEIVE	psSend)
{
USHORT usErreur = DEVIO_OK ;
PDEVIOIEDLLSENDRECEIVE pLast,pSelecting;
time_t ulTimeT = 0;
	// ne pas prendre le sémaphore d'exclusion FIFO : il est réservé par la fonction appelante
	// UTWApplicationReponseRequest via la fonction de réception APPLICATION (UNI-TE)
	// Cette fonction est également protégé entre les émission DEVIO et les émissions suite
	// à une réception réseau (SERVER) : un sémaphore arbite ces deux cas..
	
	// se placer au début de la file
	pLast = pSelecting = *ppsQueueSelecting ;

	while(pSelecting)
	{
		// mémoriser le dernier élément;
		pLast = pSelecting;
		// passer au suivant
		pSelecting = pSelecting->pNext ;
	}

	pSelecting = (PDEVIOIEDLLSENDRECEIVE)DevIOMemAlloc(sizeof(DEVIOIEDLLSENDRECEIVE) );

	if(pSelecting)
	{
		// on mémorise la demande
		*pSelecting = *psSend ;
		pSelecting->pNext = NULL ;		// dernière demande
		pSelecting->bProcess = FALSE ; // pas encore traitée

		// heure de mise en pile
		time(&ulTimeT);
		pSelecting->ulTimePutInFifo = (ULONG)ulTimeT;

		if(pLast)
		{
			// à la fin de la liste
			pLast->pNext = pSelecting;
		}
		else
		{
			// premier élément de la file
			*ppsQueueSelecting = pSelecting;
		}
	}
	else
	{
		// PB mémoire
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT	UTWFreeApplicationRequest(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								  PDEVIOIEDLLSENDRECEIVE	psSend)
{
USHORT usErreur = DEVIO_OK;
PDEVIOIEDLLSENDRECEIVE pPrevious,pSelecting;

	//UTWFreeFifo(ppsQueueSelecting,FALSE);

	usErreur = DEVIO_NO_OK ;

	// se placer au début de la file
	pPrevious = pSelecting = *ppsQueueSelecting ;

	while(pSelecting)
	{
//@@EDND		if(pSelecting->byIdQuestionReponse == psSend->byIdQuestionReponse)
		if(pSelecting == psSend)		
		{
			// c'est notre demande
			if(pSelecting == *ppsQueueSelecting)
			{
				// c'est le premier élément de la file
				// on rechaine
				*ppsQueueSelecting = pSelecting->pNext ;
			}
			else
			{
				// on rechaine  le suivant avec le précédent
				pPrevious->pNext = pSelecting->pNext ;  
			}

			// on libère
			DevIOMemFree((PCHAR)pSelecting);

			usErreur = DEVIO_OK;
			break;
		}
		else
		{	
			// on mémorise le précédent
			pPrevious = pSelecting ;
			// suivant
			pSelecting = pSelecting->pNext;
		}
	}


return(usErreur);
}


USHORT	UTWFreeFifo(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								  BOOL bForce)
{
USHORT usErreur = DEVIO_OK;
PDEVIOIEDLLSENDRECEIVE pPrevious,pSelecting;
ULONG ulCourantTime;
PVOID pNext;
time_t ulTimeT = 0;

	usErreur = DEVIO_NO_OK ;

	// se placer au début de la file
	pPrevious = pSelecting = *ppsQueueSelecting ;

	time(&ulTimeT);
	ulCourantTime = (ULONG)ulTimeT;

	while(pSelecting)
	{
		if(((pSelecting->bProcess) &&
			(ulCourantTime - pSelecting->ulTimePutInFifo) > ulMaxTimeInFifo) || bForce)
		{
			pNext = pSelecting->pNext;

			// cette demande a été faite depuis trop longtemps , sans retour de réponse
			// ou on purge tout !!
			if(pSelecting == *ppsQueueSelecting)
			{
				// c'est le premier élément de la file
				// on rechaine
				*ppsQueueSelecting = pSelecting->pNext ;
			}
			else
			{
				// on rechaine  le suivant avec le précédent
				pPrevious->pNext = pSelecting->pNext ;  
			}

			if(pSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ)
			{
				// on acquitte négativement l'application
				// erreur de communication : tous les status

				memset(&pSelecting->psServerDevIORequest->sStatus,0,
					sizeof(pSelecting->psServerDevIORequest->sStatus));

				pSelecting->psServerDevIORequest->sStatus.usEquipment = DEVIO_NO_ANSWER  ;

				DevIOScreenMsg(DEVIO_SCR_RED,"\nPurge on time selecting request code 0x%x  for <%s>",
								pSelecting->byCodeRequete,pSelecting->aucEquipmentAddress) ;			
				

				// appel à la couche supérieure
				pUTWApplicationReceive(pSelecting);
			}

			// on libère
			DevIOMemFree((PCHAR)pSelecting);

			pSelecting = pNext ;

			usErreur = DEVIO_OK;
		}
		else
		{	
			// on mémorise le précédent
			pPrevious = pSelecting ;
			// suivant
			pSelecting = pSelecting->pNext;
		}
	}


return(usErreur);
}

PDEVIOIEDLLSENDRECEIVE UTWSelectingPermission(PDEVIOIEDLLSENDRECEIVE psQueueSelecting,
											  USHORT usMaxSelecting)
{
PDEVIOIEDLLSENDRECEIVE pSelecting, pSelectingPermission;
USHORT usNbEnCours = 0;
USHORT usErreur = DEVIO_OK;

	pSelectingPermission = NULL ;	// pas de sélecting à traité par défaut;

	// se placer au début de la file
	pSelecting = psQueueSelecting ;

	while(pSelecting)
	{
		// trouver le premier élément non traité
		if(!(pSelecting->bProcess) ) 
		{
			// un élément non traité
			if(!pSelectingPermission) 
			{
				// c'est le premier trouvé
				pSelectingPermission = pSelecting ;
			}
		}
		else
		{
			// un sélecting traité, en attente de réponse
			usNbEnCours += 1 ;
		}

		// passer au suivant de ces messieurs dames.
		pSelecting = pSelecting->pNext;
	}

	// tenir compte de la régulation des sélecting en cours en attente de réponse
	if(usNbEnCours >= usMaxSelecting)
	{
		pSelectingPermission = NULL;
	}
	else if(pSelectingPermission)
	{
		// ce sélecting par en traitement.
		pSelectingPermission->bProcess = TRUE ;
	}

return(pSelectingPermission);
}


VOID UTWApplicationFreeAllNok(PUTW_CONTEXT_CHANNEL psContextChannel,
													_DEVIO_STATUS sStatus)
{
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
USHORT usErreur = DEVIO_OK ;
PVOID pNext;

	psRequestSelecting = NULL ;

	// on se place sur la queue des sélecting en attente
	psRequestSelecting = psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting;

	while(psRequestSelecting)
	{
		pNext = psRequestSelecting->pNext;

		if(psRequestSelecting->bProcess)
		{
			// erreur d'émission du PDU : aquittement négatif de la demande
			psRequestSelecting->usPDULen = 0 ;

			if(psRequestSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ)
			{
				// erreur de communication : tous les status
				psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

				// appel à la couche supérieure
				pUTWApplicationReceive(psRequestSelecting);
			}

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting,
					psRequestSelecting);

		}

		// parcourt de la file des "request" UNI-TE en attente pour cet équipement
		psRequestSelecting = pNext ;
	}
}

// associe la réponse à la question, et si la question est trouvée, acquitte l'application
// UNI-TE supérieure. la Question est libérée

PDEVIOIEDLLSENDRECEIVE UTWApplicationReponseRequest(PUTW_CONTEXT_CHANNEL psContextChannel,
													_DEVIO_STATUS sStatus, BOOL bReceivedMode)
{
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
USHORT usErreur = DEVIO_OK ;

	psRequestSelecting = NULL ;

	// on se place sur la queue des sélecting en attente
	psRequestSelecting = psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting;

	while(psRequestSelecting)
	{
		// test pour association question (selecting) - réponse (par polling asynchrone)
		if( bReceivedMode
			&& (psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_GATE ])
			&& (psRequestSelecting->bProcess) && (psContextChannel->usLenLPDUReceive > UTW_NPDU_OFFSET_REQ)
			&& (psRequestSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ ) )
		{
			// ok c'est la réponse à ce sélecting : on transmet le NPDU à la couche supérieure
			// UNI-TE.
			// Faire suivre les données à la couche APPLICATION (UNITELWAY) supérieure
			// la longueur dans le LPDU (calculée avant bourrage) est à communiquer, ainsi que les DATA
	
			// on copie le PDU reçu : on ne communique que le code requête, la catégorie et les données
			memcpy(psRequestSelecting->aucPDU,
					&psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_REQ],    // DATA application
					psContextChannel->usLenLPDUReceive-UTW_NPDU_OFFSET_REQ); // longueur des DATA application					

			psRequestSelecting->usPDULen = psContextChannel->usLenLPDUReceive-UTW_NPDU_OFFSET_REQ ;

			// erreur de communication : tous les status
			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReponse OK à un sélecting UNI-TE Eq<%s> CodeReq <%x> IndiceLogEq <%u>!! ",
								psRequestSelecting->aucEquipmentAddress,
								psRequestSelecting->byCodeRequete,			
								psContextChannel->usIndiceEq) ;									

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting,
					psRequestSelecting);

			break;
		}
		else if ( !bReceivedMode
			&& (psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ])
			&& (psRequestSelecting->bProcess) && (sStatus.usEquipment != DEVIO_OK)
			&& (psRequestSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ ) )
		{
			// erreur d'émission du PDU : aquittement négatif de la demande
			psRequestSelecting->usPDULen = psContextChannel->usLenLPDUSend-UTW_NPDU_OFFSET_REQ ;

			// on copie le PDU reçu : on ne communique que le code requête, la catégorie et les données
			memcpy(psRequestSelecting->aucPDU,
					&psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_REQ],    // DATA application
					psContextChannel->usLenLPDUSend-UTW_NPDU_OFFSET_REQ); // longueur des DATA application					
			
			// erreur de communication : tous les status
			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReponse NON OK à un sélecting UNI-TE Eq<%s> CodeReq <%x> IndiceLogEq <%u>!! ",
								psRequestSelecting->aucEquipmentAddress,
								psRequestSelecting->byCodeRequete,			
								psContextChannel->usIndiceEq) ;									

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting,
					psRequestSelecting);
			break;

		}
		else if ( !bReceivedMode
			&& (psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ])
			&& (psRequestSelecting->bProcess) && (psRequestSelecting->usRid == DEVIO_RID_UNSOLLICITED_READ ) )
		{
			// c'était une réponse à une demande (qui était dans la file)
			// on libère la demande ,sans acquitter la couche supérieure..

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReponse à un NON SOLLICITE Eq<%s> CodeReq <%x> IndiceLogEq <%u>!! ",
								psRequestSelecting->aucEquipmentAddress,
								psRequestSelecting->byCodeRequete,psContextChannel->usIndiceEq) ;			

			UTWFreeApplicationRequest(
				&psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting,
				psRequestSelecting);
			break;
		}
		else if ( !bReceivedMode
			&& (psRequestSelecting->bDNS) && (psRequestSelecting->bProcess)
			&& (psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ]) )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DNS UNI-TE Eq<%s> CodeReq <%x> !! IndiceLogEq <%u>!! ",
								psRequestSelecting->aucEquipmentAddress,
								psRequestSelecting->byCodeRequete,
								psContextChannel->usIndiceEq) ;									

			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].psQueueSelecting,
					psRequestSelecting);
			break;
		}
		else
		{
			// parcourt de la file des "request" UNI-TE en attente pour cet équipement
			psRequestSelecting = psRequestSelecting->pNext ;
		}
	}


return(psRequestSelecting);
}


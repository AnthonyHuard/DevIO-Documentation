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
/** FILE NAME: DEVIOIEDLLXIPUtil.c			V1.0							 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Petites fonctions utilitaires...

/**   Fichier couches Liaison / réseau XIP)									 **/
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLXIP.dll 
/**		-------------------------------
/**		IC DevIO :
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLXIP (.lib)	(.DLL)						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2005		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**																	 		 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"
#include "time.h"


#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "servren.h"	// include propre au fonction système pour portage
#include "serv.h"		// include propre au fonction système pour portage

#include "os2like.h"	// include propre au fonction système pour portage

#include "DevIOIEDLLUtw.h"
#include "DevIODLLXIP.h"
#include "DevIODLLXIPAddress.h"


ULONG ulMaxTimeInFifo; // temps de présence maximal d'un sélecting dans la fifo après émission
					  // correcte vers l'équipement

//
VOID XIPRetirerAdr(PBYTE pbyLPDUReceive, UCHAR *pucEquiparam, PUSHORT pusTaille)
{
USHORT i=XIP_LPDU_LEN+1;
PCHAR pcStr;   

// Chercher 0xF9 et plus 2 pour obtenir les datas uniquement
//Si pas F9 ..?
/*
  while( pbyLPDUReceive[i] != 0xf9 && i < 12 )
  {
	  i++;
   }

  if( pbyLPDUReceive[i] == 0xf9 )
	 {
		 *pusTaille = i;	 
	 }
  else
	 {
		 *pusTaille = 15;
	 }
*/

   *pusTaille = UTW_NPDU_OFFSET_REQ;

   //
  if( pcStr = strstr(pucEquiparam,UTW_PREFIXE_CONF_V2) )
 {
	 *pusTaille += 2;
  }
   
  //
  if( pcStr = strstr(pucEquiparam,UTE_LVL_ADDR_5) )
    {
	  *pusTaille += 4;
   }
}


//
VOID UTWFillNPDUType(UCHAR *pucFrame,UCHAR* pucEquipParam)
{
PCHAR pcStr;

   //Involked
   pucFrame[XIP_LPDU_OFFSET_INVOLKED] = 0x00;
   pucFrame[XIP_LPDU_OFFSET_INVOLKED+1] = 0x00;

   //Protocol ID
	  //01 UNITE ; 02 MODBUS
   pucFrame[XIP_LPDU_OFFSET_PROTOCOL_ID] = 0x00;
   pucFrame[XIP_LPDU_OFFSET_PROTOCOL_ID+1] = PROTOCOL_UNITE;

   //Dst IDX
   pucFrame[XIP_LPDU_OFFSET_DST_IDX] = 0x00;
   pucFrame[XIP_LPDU_OFFSET_DST_IDX+1] = 0x00;

   //Type : 0-14 reservé. 15 NPDU DATA
   pucFrame[XIP_LPDU_OFFSET_NPDU_TYPE] = 0xf0;

   if( pcStr = strstr(pucEquipParam,UTE_LVL_ADDR_5) )
	  {
   //Level of service
	  //Level 5
   pucFrame[XIP_LPDU_OFFSET_NPDU_TYPE] += 0x01;
   }
   else
	  {
		 pucFrame[XIP_LPDU_OFFSET_NPDU_TYPE] += 0x00;
	  }
}


VOID UTWFillAddrStatNetGate(UCHAR *pucFrame, PUSHORT pusLenOffSetReq,
							UCHAR* pucAddrStation, UCHAR* pucEquipParam,UCHAR ucGate)
{
PCHAR	 pcStr;
USHORT	 usBytExt = 0;

	// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)
	//	  Sender Adr (2 bytes)			  Destination Adr (2 bytes)
	//	 Station Number(1 byte)		Network number(4 bits) Gate number(4 bits)
/*
   //Adr liaison
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_ADR))
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_ADR));
    else
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON] = 0x64;

*/
	 //* ADDR SENDER

	//Adr station sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_STAT))
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_STAT));
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR] = 0xFE;

	//Adr Network sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_NET))
	{
	   //Val network sup a 15, complement adr
	   if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_NET)) > VAL_MAX_NETWORK_GATE )
	   {
		 pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]   = 0;//VAL_MAX_NETWORK_GATE;
		 
		 //Pour le rajout de l'extension
		 usBytExt += 2;

		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2] = 0x01+0x20;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_NET)) ;
		 pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] << 4;
	   }
	}
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = 0;

	//Adr Gate sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_GATE))
	{
	   //Val gate sup a 15, complement adr
	   if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_GATE)) > VAL_MAX_NETWORK_GATE )
	   {
		 pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] & 0xf0;//VAL_MAX_NETWORK_GATE;
		 
		  pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01;

	  	 //Pour le rajout de l'extension
		 usBytExt += 2;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE));		 
	   }
	}
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = ucGate;

	//* ADDR DESTI

		//Adr station sender
	if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_STAT))
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_STAT));
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR] = 0xFE;

	//Adr Network desti
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_NET))
	{
	   //Val network sup a 15, complement adr
	   if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_NET)) > VAL_MAX_NETWORK_GATE )
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = 0;//VAL_MAX_NETWORK_GATE;

		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01 + 0x3;
		 
		 //Pour le rajout de l'extension
		 usBytExt += 2;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_NET));
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] = pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] << 4;
	   }
	}
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = 0;

	//Adr Gate desti
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_GATE))
	{
	   //Val gate sup a 15, complement adr
	   if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE)) > VAL_MAX_NETWORK_GATE )
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] & 0xf0;//VAL_MAX_NETWORK_GATE;
		 
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01 + 0x1;

		 //Pour le rajout de l'extension
		 usBytExt += 2;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE));
	   }
	}
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] = ucGate;

	//Niveau d'adressage 3 OU 5
	if( pcStr = strstr(pucEquipParam,UTE_LVL_ADDR_5) )
	{
	   //MODULE & CHANNEL SENDER
	  if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_MODULE))
	  {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_MODULE));
		 usBytExt+=1;
	  }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
		 usBytExt+=1;
	   }
	   if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_CHANNEL))
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_CHANNEL));
		 usBytExt+=1;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
		 usBytExt+=1;
	   }
	   //MODULE & CHANNEL DESTI
	  if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_MODULE))
	  {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_MODULE));
		 usBytExt+=1;
	  }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
		 usBytExt+=1;
	   }
	   if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_CHANNEL))
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_CHANNEL));
		 usBytExt+=1;
	   }
	   else
	   {
		 pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
		 usBytExt+=1;
	   }
	}

	//Bit signalant la derniere adresse d'extension
	//pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x08;

	*pusLenOffSetReq = usBytExt;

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

/*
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
*/
// Insertion des DLE de transparence
// 
UINT UTWDLEAndBCC(UCHAR  acPdu[], UCHAR  acPduDle[])
{
//UCHAR ucBcc;
UINT uiCmpBytePduDle;
//UINT uiCmpBytePdu;
//UINT uiLongData;
   
	// on extrait la longeur des DATA native (longeur du champs data_liaison
	uiCmpBytePduDle =acPdu[XIP_LPDU_OFFSET_LEN_DATA+1];
	uiCmpBytePduDle = uiCmpBytePduDle+XIP_LPD_OFFSET_TYPE;
	memcpy(acPduDle, acPdu, uiCmpBytePduDle);

	// retourne la longeur réélle de la trame finalisée
return(uiCmpBytePduDle);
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
	if(usNbEnCours > usMaxSelecting)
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
	psRequestSelecting = psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting;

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

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
					psRequestSelecting);

		}

		// parcourt de la file des "request" UNI-TE en attente pour cet équipement
		psRequestSelecting = pNext ;
	}
}

// associe la réponse à la question, et si la question est trouvée, acquitte l'application
// UNI-TE supérieure. la Question est libérée

PDEVIOIEDLLSENDRECEIVE UTWApplicationReponseRequest(PUTW_CONTEXT_CHANNEL psContextChannel,
													_DEVIO_STATUS sStatus)
{
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
USHORT usErreur = DEVIO_OK ;
USHORT usOffsetReq=0;

	psRequestSelecting = NULL ;

	XIPRetirerAdr(psContextChannel->abyLPDUReceive, 
				  psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentParam, 
				  &usOffsetReq);

	// on se place sur la queue des sélecting en attente
	psRequestSelecting = psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting;

	while(psRequestSelecting)
	{
		// test pour association question (selecting) - réponse (par polling asynchrone)
		if( (psRequestSelecting->byIdQuestionReponse == (psContextChannel->abyLPDUReceive[XIP_LPDU_OFFSET_DESTI_ADDR + 1 ]&0x0f) )//(psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_GATE ]) 
			&&	(psRequestSelecting->bProcess) && (psContextChannel->usLenLPDUReceive > UTW_NPDU_OFFSET_REQ)
			&& (psRequestSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ ) )
		{
			// ok c'est la réponse à ce sélecting : on transmet le NPDU à la couche supérieure
			// UNI-TE.
			// Faire suivre les données à la couche APPLICATION (UNITELWAY) supérieure
			// la longueur dans le LPDU (calculée avant bourrage) est à communiquer, ainsi que les DATA
	
			// on copie le PDU reçu : on ne communique que le code requête, la catégorie et les données
			memcpy(psRequestSelecting->aucPDU,
					&psContextChannel->abyLPDUReceive[usOffsetReq],    // DATA application
					psContextChannel->usLenLPDUReceive-usOffsetReq); // longueur des DATA application					

			psRequestSelecting->usPDULen = psContextChannel->usLenLPDUReceive-usOffsetReq ;

			// erreur de communication : tous les status
			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
					psRequestSelecting);
			break;
		}
		else if( (psRequestSelecting->byIdQuestionReponse == (psContextChannel->abyLPDUSend[XIP_LPDU_OFFSET_SENDER_ADDR + 1 ]&0x0f) )//(psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ]) 
			&&	(psRequestSelecting->bProcess) && (sStatus.usEquipment != DEVIO_OK)
			&& (psRequestSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ ) )	
		{
/*			// erreur d'émission du PDU : aquittement négatif de la demande
			psRequestSelecting->usPDULen = psContextChannel->usLenLPDUSend-UTW_NPDU_OFFSET_REQ ;

			// on copie le PDU reçu : on ne communique que le code requête, la catégorie et les données
			memcpy(psRequestSelecting->aucPDU,
					&psContextChannel->abyLPDUSend[usOffsetReq],    // DATA application
					psContextChannel->usLenLPDUSend-usOffsetReq); // longueur des DATA application					
			*/
			// erreur de communication : tous les status
			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);
			
			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
					psRequestSelecting);
			break;

		}
		else if( (psRequestSelecting->byIdQuestionReponse == (psContextChannel->abyLPDUSend[XIP_LPDU_OFFSET_SENDER_ADDR ] & 0x0f) )//(psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ]) 
			&&	(psRequestSelecting->bProcess) 	&& (psRequestSelecting->usRid == DEVIO_RID_UNSOLLICITED_READ ) )	
		{
			// c'était une réponse à une demande (qui était dans la file)
			// on libère la demande ,sans acquitter la couche supérieure..

			UTWFreeApplicationRequest(
				&psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
				psRequestSelecting);
			break;
		}
		else if( (psRequestSelecting->bDNS) &&	(psRequestSelecting->bProcess) 
			&& (psRequestSelecting->byIdQuestionReponse == (psContextChannel->abyLPDUSend[XIP_LPDU_OFFSET_SENDER_ADDR ]&0x0f)) )//(psRequestSelecting->byIdQuestionReponse == psContextChannel->abyLPDUSend[UTW_NPDU_OFFSET_GATE ]) )
		{
			// erreur de communication : tous les status
			psRequestSelecting->psServerDevIORequest->sStatus = sStatus ;

			// appel à la couche supérieure
			pUTWApplicationReceive(psRequestSelecting);

			UTWFreeApplicationRequest(&psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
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


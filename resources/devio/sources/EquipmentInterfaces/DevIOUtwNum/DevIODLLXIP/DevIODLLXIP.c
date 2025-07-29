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
/** FILE NAME: DEVIOIEDLLXIP.c				V1.0							 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau XIP)				 					 **/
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
/**																			 **/
/******************************************************************************/

// Description brève de la couche liaison-réseau UNITELWAY 

// Protocole de type Maître / esclave : le mâitre interroge les esclaves...
// 253 Esclaves supportés (adresse liaison  = 1 à 253)
// l'adresse  255 correspond à une diffusion. (254 réservée)

// Un message est une suite de caractère commençant par <DLE><STX> 
// La transparence est assurée par l'insertion / retrait de caractères <DLE> 
// (Le caractère DLE est dupliqué dans le champs data_liaison)/ Si le champ longeur vaut DLE,
// il est double. Les champs <ADR> et <BCC> ne sont jamais doubles.
// les caractères <ENQ>, <STX> sont précédés d'un <DLE>. 

// L'intégrité est assuré par le bit de parité par caractère 
//	(géré par les couches "canaux" de DevIO : Rs232, tapi...) et un octet de 
// checksum. Le Checksum se fait après bourrage des DLE (DLE inclus dans le checksum)
// le calcul de longueur se fait avant bourrage des DLE (donc or DLE)
// BCC = somme modulo 256 des octets du LPDU, du DLE d'entete au dernier octet de <data_liaison>

// Format "préconisé" des caractères (pour les couches canaux de DevIO : 
// 1 bit Start, 8 bits de données, un Bit parité IMPAIRE, 1 Bit de stop, 9600 bauds.

// Le maître alterne les sélecting (message du maître vers esclave) et polling 
// (scrutation de l'esclave par le maître)
// Tout équipement doit respecter un délai minimum avant de commencer à émettre un message
// ou une réponse, pour permettre le retournement de l'équipement distant.

// une station est jugée défectueuse après deux défauts de transmision consécutifs
// (silence ou réponse indéterminée). Une station défectueuse est scrutée 
// périodiquement (exemple tout les dix cycles de scrutation du réseau) 
// et est remise en service si elle est capable de répondre à un polling;

// sélecting : 
//	maître:	
//		<DLE><STX><ADR liaison><long><data_liaison><BCC>
//	esclave
//		<ACK>   ou
//		<NACK>  ou
//		silence ou
//		indefini

// polling :
//	 maître:
//		<DLE><ENQ><ADR liaison>
//   esclave
//		<EOT> ou 	
//		silence ou
//		indefini ou
//		<DLE><STX><ADR liaison><long><data_liaison><BCC>
//	maître
//		<ACK>   ou
//		<NACK>  ou
//		silence ou
//		indefini

// DLE=0x10 STX=0x02 EOT=0x04 ACK=0x06 NACK=0x15 ENQ=0x05
// <LONG> :			1 à 134 inclus, longeur en octets du champ <data_liaison>
// <ADR liaison> :	1 à 255 inclus, adresse station esclave.
// <BCC>:			0 à 255 inclus, somme modulo 256 des octets du LPDU sauf BCC, 
//					de <DLE> d'entete au dernier octet de <data_liaison>, 
//					calcul après bourrage par DLE.

///***************************************
//  au niveau réseau :
// (chaque champs <> est codé sur un octet)
//		format d'adresse simple		: <N_CODE> <128 octets max>
//		format d'adressage standard	: <N_CODE> <RESEAU><STATIO><PORTE><MODULE><VOIE>		

//  <N_CODE> : 0x00 = datagramme simplifié UNITELWAY
//  <N_CODE> : 0x20 = datagramme standard UNITELWAY

//					<RESEAU>	: 0 à 254 inclus (mon réseau = 0)
//					<STATION>	: 0 à 254 inclus (ma station = 254)
//					<PORTE>		: 0 à 254 inclus
//					<MODULE>	: (mon module = 254)
//					<VOIE>		: 0 à 254 inclus
//					le champ module est codé comme suit :
//													7 6 5 4 3 2 1 0
//												   | rack| module  |
///***************************************


/*
   <Data_liaison>

		 <NPDU type> <Addresses> <addressing 3 and 5 level> <Six level addressing extension> <Data(message system)>
		 ---

		 <NPDU type>
							   ----
			4 bits	 2 bits				1 bit	1 bit
			Type	 Level of service  Refusal	 Ext
							  -------
			-Type			  :	 0-14 Reser; 15 NPDU data
			-Level of service :	 0 Standard; 1 Telegram; 2 to 3 Reserved
			-Refusal		  :	 0 Message accepted; 1Message refused
			-Ext			  :	 0 if one of the devices (sender or destination) uses addressing on three or six levels for the exchange concerned.
							  :	 1 if one of the devices (sender or destination) uses addressing on five levels for the exchange concerned.

		 <Addresses >			 :
							  ----
			   2 bytes				  2 bytes
			Sender address		 Destination address
			   1 byte				4 bits	4 bits
			Station	number		Network number Gate number
							 ------- 
			-Station number	 :	 Corresponds to the station number (of the sender or the destination)
								 The station number must be between 0 and 63 (the value 255 is reserved for broadcasting)
			-Network number	 :	 Corresponds to the network number (of the sender or the destination)
								 The network number must be between 0 and 127.
								 When the value is greater than 15, an address extension is required
			-Gate number	 :	 Corresponds to the gate number targeted in the destination entity of the exchange
								 Corresponds to the gate number targeted in the destination entity of the exchange.
								 It takes one of the following values:
								 . 0 access to the system of the device,
								 . 1, 2, 3 access to the terminal port of a PLC,
								 . 5 access to a communication module (addressing structured on five levels),
								 . 8 access to a communication module (addressing structured on six levels),
								 . 11, 12, 13 access to the terminal connected at connection point 63 on FIPIO,
								 . 16 to 239 access to the application (text function block, communication function
		 							 block, etc),
								 . the other values are reserved,
								 . when the value is greater than 15, an address extension is required.

		 <addressing 3 and 5 level>
		 							  ----
			Parameter Code 1-Parametre Value 1 ; Param C 2-Param Val 2 ; Param C n-Param V n

						   1 byte				    1 to 7 bytes 
						Parameter code			  Parameter value

							    7 6 5   4   3 2 1 0
	  								      | Length (in bytes) of the value
									  | 1 if last parameter
							  Identifier
				  				   	-------- 
			  -Parameter	: Sending gate n° if >15			  Id : 0; Len : 1
							  Destination gate n° if >15		  Id : 1; Len : 1
							  Sending network n° if >15			  Id : 2; Len : 1
							  Destination network n° if >15		  Id : 3; Len : 1
							  Sending module n° and channel n°	  Id : 4; Len : 2
							  Destination module n° and channel	  Id : 5; Len : 2
										  8 bits Module ; 8 bits Chanel
			   -Value		 :
						
		 <Six level addressing extension>	 :	
		 							  ----
			Parameter Code 1-Parametre Value 1 ; Param C 2-Param Val 2 ; Param C n-Param V n

						   1 byte				    1 to 7 bytes 
						Parameter code			  Parameter value

							    7 6 5   4   3 2 1 0
	  								      | Length (in bytes) of the value
									  | 1 if last parameter
							  Identifier
				  				   	-------- 
			-Parameter	   :  Compacted physical sender address		 Id : 6;  Len : 2
							  Compacted physical destination address Id : 7;  Len : 2
								  4 bits		4 bits		 8bits
								 Selector	  Reference Connection points
							  Extended physical sender address		 Id : 6;  Len : 3
							  Extended physical destination address	 Id : 7;  Len : 3
								  8 bits		8 bits			8bits
								 Selector	  Reference	  Connection points

		 <Data(message system)>				 :

*/

// remarques sur 'implémentation :
//	1) une interface mâitre ne peut gérer q'une station de même adresse toute voies (redondante) confondue
//		
//		interdit en configuration :
//			------ Canal X --- EQ1(@p)   EQ1 et EQ2 de même adresse sur deux voies => 2 IE UTW, une
//		IE								 par EQ.	
//			------ Canal Y --- EQ2(@p) 

//		Faisable :
//			------ Canal X --- EQ1(@p) (redondance voies X et Y pour l'eq(@p)
//		IE					   |
//			------ Canal Y -----
#define _DEVIO_UTWDLL_

// Les esclaves d'un même canal peuvent discuter entre eux
// Une même interface UTW Escale peut simuler plusieurs ESCLAVES simultanément ! Et oui, c'est fort..

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"

#include "DevIOCreateThread.h"
#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels

#include "os2like.h"	// include propre au fonction système pour portage

#include "DevIOIEDLLUtw.h"
#include "DevIODLLXIP.h"
#include "DevIODLLXIPAddress.h"

#define UTW_DEFAULT_TIME_POLLING_MASTER	10000	// toute les 10 secondes

//************************ Données globales
UCHAR aucServerName[DEVIO_LEN_OBJECT_NAME+1];	// nom du serveur DevIO
UCHAR aucInternalName[DEVIO_LEN_OBJECT_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)
ULONG ulTimeMasterPolling;						// périodicité de réception d'un polling sur un canal

DEVIO_STATEMACHINE_HANDLE sEqStateMachine ; // automate associé à la communication courrante avec un
											// équipement maitre

// context de paramétrage des esclaves par canal (attention deux esclaves peuvent avoir
// la même adresse sur deux canaux différents 

// Les escalves d'un même canal peuvent discuter entre eux

// ce context est mis à jour en fonction des connexions et déconnexion issus de DevI/O
UTW_CONTEXT_CHANNEL sChannelContext[UTW_MAX_CHANNEL];

USHORT usUTWNumberOfCycleOnComError = 10 ; // pour réguler les cycles de scrutation des équipements en erreur

CALLBACKDEVIOIERECEIVE pUTWApplicationReceive; // callback de réception de la couche supérieure

//*****************************************************************************************
//
// Fonctions appelées sur initiatice de l'interface d'échange UTW
//
//
//*****************************************************************************************

// Fonction d'initialisation de l'interface UTW
//
USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest)
{
USHORT usErreur =DEVIO_OK;
DWORD  dwThreadID;	// ID du thread .
HANDLE hThread;
	// on mémorise le mnémonique de l'interface d'échange 
	strcpy(aucInternalName,psRequest->aucInternalName);
	// on mémorise le nom du Serveur DevIO pour pourvoir lui transmettre des 
	// changement de status propre à la communication liaison-réseau.
	strcpy(aucServerName,psRequest->aucServerName);

	// mémoriser la call back de réception de la couche UNI-TE
	pUTWApplicationReceive = psRequest->CallBackReceive ;

	// démarrer le THREAD d'écoute des recéptions canaux 	
	hThread = DevIOCreateThread(NULL,
							0, 
							UTWHandlerEventChannel,
							NULL,	// paramètres du thread
							0,	
							&dwThreadID);
	if(!hThread)
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		ulMaxTimeInFifo =
			UTWExtractParameterInt(psRequest->psInitialisation->sEquipmentInterface.aucArguments,
								PARAMETER_TIME_IN_FIFO,DEFAULT_PARAMETER_TIME_IN_FIFO);

		// pour la surveillance du polling régulier du maître
		ulTimeMasterPolling = psRequest->psInitialisation->sEquipmentInterface.ulTimeOut ;

		if(ulTimeMasterPolling == 0L)
		{
			ulTimeMasterPolling = UTW_DEFAULT_TIME_POLLING_MASTER;
		}
	}


return(usErreur);
}

DWORD WINAPI UTWThreadChannel(PUTW_CONTEXT_CHANNEL psContextChannel)
{
USHORT usAdrLiaisonUTW = UTW_MIN_ADR_LIAISON_POLLING;
USHORT usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;

	while(psContextChannel->usNumberOfEquipments)
	{
		Sleep(1);
		// recherche UTW x
		usAdrLiaisonUTW = UTWExtractAdrLiaison(psContextChannel->asEquipmentContext[usIndiceEq].aucEquipmentAddress);

		if(usAdrLiaisonUTW < (UTW_MAX_ADR_LIAISON + 1) )
		{
			// des équipements sont déclarés sur ce canal
			//	il faut faire le polling et les éventuels sélecting dans l'ordre des adresses croissantes
			if((psContextChannel->asEquipmentContext[usAdrLiaisonUTW].bCnx))
			{	
				// vérifier si des sélecting émis ne sont pas en attente depuis trop longtemps
				// d'une réponse
				UTWFreeFifo(&psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting, 
						FALSE); // purge sur temps max

				// si des sélecting à faire sur cet équipement, on les fait un à un, sous réserve d'une
				// régulation du nombre de sélecting en attente à un instant donné.
				psContextChannel->psCurrentSelecting = UTWSelectingPermission(
					psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting,
					psContextChannel->asEquipmentContext[usIndiceEq].usMaxSelecting);
				
				if(psContextChannel->psCurrentSelecting)
				{
					// démarrer le cycle unitaire de sélecting.
				//	UTWCycleCom(usAdrLiaisonUTW,usIndiceEq,psContextChannel,EVTM_SELECTING);
					DevIOStateMachineRun(&psContextChannel->hStateMachine,EVTS_POLLING);

						while(psContextChannel->psCurrentSelecting)
						{
							Sleep(100);
						}

					}
				} 
		/*	else
			{
				// si en attente de tour car en défaut, gérer les cycles d'attente
				if(psContextChannel->asEquipmentContext[usAdrLiaisonUTW].usWaitCycle)
				{
					psContextChannel->asEquipmentContext[usAdrLiaisonUTW].usWaitCycle -= 1 ;
			}

				
			}*/ 
			// passer au suivant
			usIndiceEq += 1 ;
			if(usIndiceEq > UTW_MAX_EQUIPEMENT_LOGIQUE)//psContextChannel->usNumberOfEquipments)//
				usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;
		}
		else	
		{
			// incrémenter usIndiceEq 
			// passer au suivant
			usIndiceEq += 1 ;

			if(usIndiceEq > UTW_MAX_EQUIPEMENT_LOGIQUE)//
				usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;
		}
	}

	return 0;
}
/*
// Fonction de gestion d'un polling ou d'un sélecting complet (qestion/réponse) sur un équipement
// la fonction est bloquante sur sémaphore tant que la trasaction n'est pas terminée
// bien sûr, les activités de communication sont parallélisées sur les différentes voies;
// la fonction est débloquée dans les actions automates, dans les actions de fin de transactions

VOID	UTWCycleCom(USHORT usAdrLiaisonUTW, USHORT usIndiceEq,
					PUTW_CONTEXT_CHANNEL psContextChannel, INT iPollingOrSelecting)
{
USHORT usErreur;

	// on demande un polliing ou un sélecting de l'équipement sur le canal
	// nombre de reprises en cours pour cet équipement
	psContextChannel->usRetryCounter = 0 ;
	psContextChannel->usLastError = DEVIO_OK ; // pas d'erreur par défaut

	// RAZ des buffer de PDU
	psContextChannel->usLenLPDUReceive = 0 ;
	memset(psContextChannel->abyLPDUReceive,0,sizeof(psContextChannel->abyLPDUReceive));
	psContextChannel->usLenLPDUSend = 0 ;
	memset(psContextChannel->abyLPDUSend,0,sizeof(psContextChannel->abyLPDUSend));

	// on passe cet équipement dans le context de communication courante du canal
	// équipement en cours de polling
	psContextChannel->byUTWCurrentAdrLiaison = (BYTE)usAdrLiaisonUTW;
	psContextChannel->usIndiceEq = usIndiceEq ;


	if(iPollingOrSelecting == EVTM_SELECTING)
	{
		if(psContextChannel->psCurrentSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n Selecting for %u on <%s><%s> ",usAdrLiaisonUTW,
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n Response for %u on <%s><%s> ",usAdrLiaisonUTW,
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			
		}
	}
	
	// on initialise le sémaphore de synchro sur la fin d'attente polling/sélecting
	usErreur = DosSemSet(psContextChannel->hSemSynchro);

	if(!usErreur)
	{
		// c'est parti pour une session de polling  ou sélecting
		usErreur = DevIOStateMachineRun(&psContextChannel->hStateMachine,iPollingOrSelecting);

		// On attend la fin du cycle de polling de l'équipement : 
		// la dernière action associée au polling ou sélecting
		// débloque le sémaphore. Le polling ou le sélecting est traité de manière événementiel..

		// On se place en attente de fin de polling.
		usErreur = DosSemRequest(psContextChannel->hSemSynchro,WAIT_MUTEX_INFINI);


	}
}
*/
// retourne l'adresse d'une structure de contexte de communication d'un canal en fonction
// de son nom d'interface et de son adresse
PUTW_CONTEXT_CHANNEL UTWGetContextChannel(PSZ pszChannelInterfaceName,PSZ pszChannelAddress)
{
PUTW_CONTEXT_CHANNEL psContextChannel= NULL ;
USHORT usCmpCanal;

	for(usCmpCanal = 0 ; usCmpCanal < UTW_MAX_CHANNEL ; usCmpCanal++)
	{
		if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
					   pszChannelInterfaceName) == 0 ) &&
				(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
					   pszChannelAddress) == 0 ) )
			{
				psContextChannel = &sChannelContext[usCmpCanal];
				break;
			}
	}

return(psContextChannel);
}


USHORT UTWStartEquipementOnChannel(PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpCanal;
USHORT usIndiceLibre  = UTW_MAX_CHANNEL;
USHORT usAdrLiaisonUTW;
USHORT  usCmp;
UCHAR   aucSemUTW[MAX_PATH+1];
DWORD  dwDevIOThreadID;	// ID du thread .

	// un équipement connecté sur un canal : on le mémorise à l'indice ordonné en fonction de son
	// adresse UTW (le polling est préconiser dans l'ordre des adresses des esclaves sur le réseau.
	
	for(usCmp = 0 ; usCmp < psRequest->usNumberOfEquipment ; usCmp++)
	{
		memset(&psRequest->sEquipment[usCmp].sStatus,0,sizeof(psRequest->sEquipment[usCmp].sStatus) ) ;

		// un équipement ESCLAVE déclaré d'intérêt puplic sur un canal : 
		// on le mémorise à l'indice ordonné en fonction de son
		// adresse UTW de liaison. Si le maître interroge cette adresse, l'IE UTW Esclave répond...
		
		// on positionne à actif ce nouvel esclave
		usAdrLiaisonUTW = UTWExtractAdrLiaison(psRequest->sEquipment[usCmp].aucAddress);

		if((usAdrLiaisonUTW >= UTW_MIN_ADR_LIAISON) && (usAdrLiaisonUTW <= UTW_MAX_ADR_LIAISON) )
		{
			// il faut retrouver le canal dans la structure de contexte
			for(usCmpCanal = 0 ; usCmpCanal < UTW_MAX_CHANNEL ; usCmpCanal++)
			{
				if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
						   psRequest->sHeader.aucChannelInterface) == 0 ) &&
					(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
						   psRequest->sHeader.aucChannelAddress) == 0 ) )
				{
					break;
				}
				else if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,"") == 0 ) &&
						(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,  "") == 0 ) && 
						(usIndiceLibre == UTW_MAX_CHANNEL) )

				{
					// une place de libre dans le contexte : on l'utilisera si le canal n'a pas
					// encore était déclaré
					usIndiceLibre = usCmpCanal ;
				}
			}

			if(usCmpCanal == UTW_MAX_CHANNEL)
			{
				// le canal n'a pas été encore utilisé.
				// on utilise si existante une place libre
				if(usIndiceLibre != UTW_MAX_CHANNEL)
				{
					usCmpCanal = usIndiceLibre;		
				}
				else
				{
					// plus de place
					usErreur = DEVIO_TOO_SMALL ;
				}
			}

			if(usCmpCanal != UTW_MAX_CHANNEL)
			{
				// l'esclaves est enregistrés sur ce canal.
				// interface pour le dialogue
				strcpy(sChannelContext[usCmpCanal].aucChannelInterface,
					psRequest->sHeader.aucChannelInterface);

				// canal pour le dialogue pour le dialogue
				strcpy(sChannelContext[usCmpCanal].aucChannelAddress,
					psRequest->sHeader.aucChannelAddress);

				// l'équipement est considéré connecté.
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].bCnx = TRUE ;

				// on mémorise ces paramêtres de fonctionnement.
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].usMaxRetry = 
								psRequest->sEquipment[usCmp].usMaxRetry;
				
				// mémoriser le HANDLE pour les émissions de status lié à la com équipement.
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].hObjectHandle =
								psRequest->sEquipment[usCmp].hHandle ;
				
				// nom de l'équipement pour DEBUG et émission des status de com
				strcpy(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].aucName, 
							"");

				// adresse de l'équipement
				strcpy(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].aucEquipmentAddress, 
							psRequest->sEquipment[usCmp].aucAddress);

				// parametre de l'equipement
				strcpy(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].aucEquipmentParam, 
							psRequest->sEquipment[usCmp].aucParameters);

				// Timeout de réponse.
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].ulTimeout = 
					psRequest->sEquipment[usCmp].ulTimeOut;

				// temps d'attente de retournement pour l'équipement.
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].ulWaitTimeAfterEchange =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_WAIT,DEFAULT_PARAMETER_WAIT);

				// gestion des cycles d'attente sur perte de l'équipement pour ne pas pénaliser le réseau
				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].usNumberOfCycle =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_CYCLE,DEFAULT_PARAMETER_CYCLE);

				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].usMaxSelecting =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_FIFO,DEFAULT_PARAMETER_FIFO);

				sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].usWaitCycle = 0 ;

				if(usAdrLiaisonUTW != UTW_ADR_LIAISON_DIFFUSION)
				{
					// un équipement en plus sur le canal
					sChannelContext[usCmpCanal].usNumberOfEquipments += 1 ;

					if(sChannelContext[usCmpCanal].usNumberOfEquipments == 1)
					{
						// il faut démarrer le thread de gestion d'UTW sur ce canal
						sChannelContext[usCmpCanal].hThread = DevIOCreateThread(NULL,
													0, 
													UTWThreadChannel,
													&sChannelContext[usCmpCanal],	// paramètres du thread
													0,	
													&dwDevIOThreadID);
					}

					if(!sChannelContext[usCmpCanal].hSemSynchroSendReceive)
					{
						// premire utilisation du canal = ressources

						// réinit de l'au tomate et des poireaux pour faire propre
						UTWSlaveStateMachineSetup(&sChannelContext[usCmpCanal]);

						// sémaphore entre thread reception, fonction send et handler timer
						sprintf(aucSemUTW,"_%s%02u",_SEM_UTWS,usCmpCanal);
						usErreur = DosCreateSem(CSEM_PRIVATE,
										&sChannelContext[usCmpCanal].hSemSynchroSendReceive,
										aucSemUTW); 

						if(!usErreur)
						{
								DosSemClear(sChannelContext[usCmpCanal].hSemSynchroSendReceive);

								// créer un timer utile à la gestion des sessions de polling et
								// sélecting, sur le canal
								usErreur = DevIOTimerAlloc(UTWHandlerTimer, // fonction appelée sur expiration
												&sChannelContext[usCmpCanal].usIdxTimer, // numéro de timer alloué
												UTW_RESOLUTION_TIMER,
												&sChannelContext[usCmpCanal]); // context rappelé lors de l'appel à UTWHandlerTimer

							if(!usErreur)
							{
								// créer un TIMER utile au controle de flux de la réception des trames
/*								usErreur = DevIOTimerAlloc(UTWHandlerTimerFluxRecept, // fonction appelée sur expiration
										&sChannelContext[usCmpCanal].usIdxTimerFluxRecept, // numéro de timer alloué
										UTW_RESOLUTION_TIMER,
										&sChannelContext[usCmpCanal]); // context rappelé lors de l'appel à UTWHandlerTimer
*/
								if(!usErreur)
								{/*
									// time out de surveillance du maitre 
									usErreur = DevIOTimerAlloc(UTWHandlerTimerPollingMaster, // fonction appelée sur expiration
										&sChannelContext[usCmpCanal].usIdxTimerPollingMaster, // numéro de timer alloué
										UTW_RESOLUTION_TIMER,
										&sChannelContext[usCmpCanal]); // context rappelé lors de l'appel à UTWHandlerTimer

									if(!usErreur)
									{
										usErreur = DevIOTimerStart(sChannelContext[usCmpCanal].usIdxTimerPollingMaster,
																	FALSE, // non périodique
																	ulTimeMasterPolling);
									}*/
							}
						}
					}
					}
				}
			}
		}
		else
		{
			// adresse invalide
			usErreur = DEVIO_BAD_CONFIG ;
		}
	
		// mettre à jour le status
		psRequest->sEquipment[usCmp].sStatus.iFreeCodification = (INT)usErreur;

		if(!usErreur)
		{
			psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION ;
		}
		else
		{
			psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;
		}
	}

return(usErreur);
}


USHORT UTWStopEquipementOnChannel(PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpEq;
USHORT usCmpCanal,usAdrLiaisonUTW;

	for(usCmpEq = 0 ; usCmpEq < psRequest->usNumberOfEquipment ; usCmpEq++)
	{
		memset(&psRequest->sEquipment[usCmpEq].sStatus,0,sizeof(psRequest->sEquipment[usCmpEq].sStatus) ) ;

		// un équipement est déconnecté au sens de l'application.. On l'extrait de la communication sur
		// le canal.
		// Adresse UTW ?
		usAdrLiaisonUTW = UTWExtractAdrLiaison(psRequest->sEquipment[usCmpEq].aucAddress);

		if((usAdrLiaisonUTW >= UTW_MIN_ADR_LIAISON) && (usAdrLiaisonUTW <= UTW_MAX_ADR_LIAISON) )
		{
			// un équipement connecté sur un canal : on le mémorise à l'indice ordonné en fonction de son
			// adresse UTW de liaison
			
			// il faut retrouver le canal dans la structure de contexte
			for(usCmpCanal = 0 ; usCmpCanal < UTW_MAX_CHANNEL ; usCmpCanal++)
			{
				if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
						   psRequest->sHeader.aucChannelInterface) == 0 ) &&
					(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
						   psRequest->sHeader.aucChannelAddress) == 0 ) )
				{
					if(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].bCnx== TRUE)
					{
						// l'équipement n'est plus connecté applicativement
						sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].bCnx= FALSE ;

						// si ce n'est pas l'adresse de diffusion, il faut peut-être arréter la gestion
						// de la liaison UTW sur ce canal (les polling)
						if(usAdrLiaisonUTW != UTW_ADR_LIAISON_DIFFUSION)
						{
							// un équipement en moins sur le canal
							sChannelContext[usCmpCanal].usNumberOfEquipments -= 1 ;

							if(sChannelContext[usCmpCanal].usNumberOfEquipments <= 0)
							{
								// plus d'équipement connectés applicativement => plus de réponse au polling.
								sChannelContext[usCmpCanal].usNumberOfEquipments = 0 ;

								if(sChannelContext[usCmpCanal].usNumberOfEquipments == 0)
								{
										DevIOTimerStop(sChannelContext[usCmpCanal].usIdxTimer);
									//DevIOTimerStop(sChannelContext[usCmpCanal].usIdxTimerPollingMaster);
								}
							}
						}
					}
					break;
				}
			}

			if(usCmpCanal == UTW_MAX_CHANNEL)
			{
				usErreur = DEVIO_NOT_FOUND ;
				break;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
		}
	
		// mettre à jour le status
		psRequest->sEquipment[usCmpEq].sStatus.iFreeCodification = (INT)usErreur;

		psRequest->sEquipment[usCmpEq].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;
	}

return(usErreur);
}

// Connexion / déconnexion d'un esclave. Les esclaves peuvent être sur RS485 ou sur Modem !
// les équipements sont donc "connectables"
// Attention, DevIO supporte les voies redondées. Un même esclave peut donc être vu 
// au travers de canaux différents. Néanmoins, deux esclaves de même adresse UTW ne peuvent
// être gérés par une même interface (unicité de l'adresse IE-EQ).
//
USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,
												PDEVIOIEDLLCNX psRequest)
{
USHORT usErreur  =DEVIO_OK;

	// un equipement vient d'être connecté  ou déconnecté au niveau d'u canal (ou et
	// en connexion physique "implicite" de par sa configuration dans DevIo Studio.
	
	switch(usAction)
	{
	case DEVIO_CNX:

		// on mémorise dans le contexte du canal cet équipement pour qu'il soit soumis au "polling"
		usErreur = UTWStartEquipementOnChannel(psRequest->psEqCnx);
		break;

	case DEVIO_DISCNX:
		// on démémorise dans le contexte du canal cet équipement pour qu'il ne soit plus 
		// soumis au "polling"
		usErreur = UTWStopEquipementOnChannel(psRequest->psEqCnx);
		break;
	
	default :
		usErreur = DEVIO_BAD_PARAMETERS;
		break;
	}

return(usErreur);
}


USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
USHORT usErreur  =DEVIO_OK;
USHORT usCmpCanal,usAdrLiaisonUTW;

	// on recopit une demande de "selecting". On mémorise la demande dans la file des selecting
	// en attente pour l'équipement. Elle sera transmise lors d'un POLLING du maître.

	// cette file est dimensionnée en configuration DEVIO STUDIO (parametre -FIFO sur l'équipement)
	// la couche supérieure à positionné un Identifiant pour les association question-réponses.
	// cet identifiant est compris entre 0x11 et 0xfe, car il sera recopié dans le champs GATE
	// de la trame NPDU (niveau réseau)
	
	//@@EDND if(((psSend->byIdQuestionReponse < 0x11) || (psSend->byIdQuestionReponse > 0xfe)) )
	
	// les PORTE vont de 0 à 254 
	if(psSend->byIdQuestionReponse == 0xff )
	{
		// refusé car l'ID n'est pas compatible avec les GATE préconisées...
		usErreur = DEVIO_BAD_PARAMETERS ;
	}
	else
	{
		// localisé le canal et l'équipement.
		usAdrLiaisonUTW = UTWExtractAdrLiaison(psSend->aucEquipmentAddress);

		if(((usAdrLiaisonUTW >= UTW_MIN_ADR_LIAISON) && (usAdrLiaisonUTW <= UTW_MAX_ADR_LIAISON) ) ||
			(usAdrLiaisonUTW) == UTW_ADR_LIAISON_DIFFUSION)
		{
			// il faut retrouver le canal dans la structure de contexte
			for(usCmpCanal = 0 ; usCmpCanal < UTW_MAX_CHANNEL ; usCmpCanal++)
			{
				if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
						   psSend->aucChannelInterface) == 0 ) &&
					(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
						   psSend->aucChannelAddress) == 0 ) )
				{
					break;
				}
			}

			if(usCmpCanal < UTW_MAX_CHANNEL )
			{
				// on a le canal
				// l'équipement est-il connecté (donc en polling régulier)
				if(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].bCnx)
				{
					// s'il s'agit d'une réponse issue de UNI-TE suite à la réception d'une trame
					// (fonction SERVER UNI-TE), cette émission est faite sous couverture du
					// thread de réception et l'accès à la file est retenu : il ne faut pas
					// prendre le sémaphore d'accès

					if(!psSend->bResponse)
					{
						// C'est une question de DEVIO : il faut protéger l'acès à la pile car durant ce 
						// temps, le THREAD de reception et les TIMER peuvent peut être
						// manipuler cette dernière.
						usErreur = DosSemRequest(sChannelContext[usCmpCanal].hSemSynchroSendReceive,
														WAIT_MUTEX_INFINI);

					}
					else
					{
						usErreur = DEVIO_OK;
					}

					if(!usErreur)
					{
						// ok... on insère le selecting dans la file en attente 
						UTWAddApplicationRequest(
							&(sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].psQueueSelecting),
							psSend);

						if(!psSend->bResponse)
						{
							DosSemClear(sChannelContext[usCmpCanal].hSemSynchroSendReceive);
						}
					sChannelContext[usCmpCanal].byUTWCurrentAdrLiaison = (BYTE)usAdrLiaisonUTW;
					//%%MODIF			 
					 //DevIOStateMachineRun(&(sChannelContext[usCmpCanal].hStateMachine),EVTS_POLLING);
					}
				}
				else
				{
					// équipement déconnecté au niveau protocole : il ne répond plus au POLLING
					usErreur = DEVIO_EQUIPMENT_DISCONNECTION ;
				}

			}
			else
			{
				// canal inconnu
				usErreur = DEVIO_ILLEGAL ;
			}
		}
		else
		{
			// adresse liaison invalide
			usErreur = DEVIO_BAD_CONFIG ;
		}
	}

return(usErreur);
}

USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL psRequest)
{
USHORT usErreur  =DEVIO_OK;

return(usErreur);
}
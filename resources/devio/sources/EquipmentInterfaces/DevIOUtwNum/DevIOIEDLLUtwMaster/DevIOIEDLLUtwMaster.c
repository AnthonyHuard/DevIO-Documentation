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
/** FILE NAME: DEVIOIEDLLUTWmaster.c			V1.0						 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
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

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"

#include "DevIOCreateThread.h"
#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels

#include "os2like.h"	// include propre au fonction système pour portage

#include "DevioIEDLLUTW.h"	// include propre aux interfaces DLL UTW maître - esclave
#include "DevioIEDLLUTWMasterSlave.h"	// include propre à la DLL UTW Maître

#include "DevioIEUTWAddress.h"	// include propre aux interfaces DLL UTW maître - esclave

//************************ Données globales
UCHAR aucServerName[DEVIO_LEN_OBJECT_NAME+1];	// nom du serveur DevIO
UCHAR aucInternalName[DEVIO_LEN_OBJECT_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)

DEVIO_STATEMACHINE_HANDLE sEqStateMachine ; // automate associé à la communication courrante avec un
											// équipement esclave

// context de paramétrage des esclaves par canal (attention deux esclaves peuvent avoir
// la même adresse sur deux canaux différents 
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
DEVIO_UTWDLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest)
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
		usErreur = DEVIO_SYSTEM_ERROR ;
	}
	else
	{
		ulMaxTimeInFifo =
			UTWExtractParameterInt(psRequest->psInitialisation->sEquipmentInterface.aucArguments,
								PARAMETER_TIME_IN_FIFO,DEFAULT_PARAMETER_TIME_IN_FIFO);

	}
	
return(usErreur);
}



// Tread de gestion de la communication sur un canal donné
// La communication constiste à emettre séquentiellement un polling vers tous les équipements connectés
// au sens de l'application cliente du serveur devIO et à emettre les sélecting en attente.
// Les équipements qui présentent des défauts de communication sont placés dans un cycle de scrutation
// plus important, afin de ne pas pénaliser la communication de manière générale.

DWORD WINAPI UTWThreadChannel(PUTW_CONTEXT_CHANNEL psContextChannel)
{
USHORT usAdrLiaisonUTW = UTW_MIN_ADR_LIAISON_POLLING;
USHORT usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;

	// initialisation de l'automate de communication
	UTWSetStateMachine(psContextChannel);

	while(psContextChannel->usNumberOfEquipments)
	{
		// recherche UTW x
		usAdrLiaisonUTW = UTWExtractAdrLiaison(psContextChannel->asEquipmentContext[usIndiceEq].aucEquipmentAddress);


		if(usAdrLiaisonUTW < (UTW_MAX_ADR_LIAISON + 1) )
		{
			// des équipements sont déclarés sur ce canal
			//	il faut faire le polling et les éventuels sélecting dans l'ordre des adresses croissantes
			if((psContextChannel->asEquipmentContextCnx[usAdrLiaisonUTW].bCnx) && 
				(! psContextChannel->asEquipmentContextCnx[usAdrLiaisonUTW].usWaitCycle ) )
			{	
				// un polling de cet équipement sur ce canal : 
				// le thread est bloqué durant la réalisation du polling complet
				UTWCycleCom(usAdrLiaisonUTW,usIndiceEq,psContextChannel,EVTM_POLLING);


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
					UTWCycleCom(usAdrLiaisonUTW,usIndiceEq,psContextChannel,EVTM_SELECTING);
					// le thread est bloqué durant la réalisation du selecting complet		
	/*				while(psContextChannel->psCurrentSelecting)
					{
						Sleep(1000);
					}*/
				}
			}
			else
			{
				// si en attente de tour car en défaut, gérer les cycles d'attente
				if(psContextChannel->asEquipmentContextCnx[usAdrLiaisonUTW].usWaitCycle)
				{
					psContextChannel->asEquipmentContextCnx[usAdrLiaisonUTW].usWaitCycle -= 1 ;
				}

				
			}
			// passer au suivant
			usIndiceEq += 1 ;

			if(usIndiceEq > UTW_MAX_EQUIPEMENT_LOGIQUE)
				usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;
		}
		else
		{
			// incrémenter usIndiceEq
			// passer au suivant
			usIndiceEq += 1 ;

			if(usIndiceEq > UTW_MAX_EQUIPEMENT_LOGIQUE)
				usIndiceEq = UTW_MIN_EQUIPEMENT_LOGIQUE;
		}
	}

	return 0;
}


// retourne l'adresse d'une structure de contexte de communication d'un canal en fonction
// de son nom d'interface et de sons adresse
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
USHORT usAdrLiaisonUTW,usModuleUTW,usChannelUTW,usIndiceEq;
DWORD  dwDevIOThreadID;	// ID du thread .
UCHAR  aucSemUTW[LEN_NAME_SEM+1];
USHORT  usCmp;

	// un équipement connecté sur un canal : on le mémorise à l'indice ordonné en fonction de son
	// adresse UTW (le polling est préconiser dans l'ordre des adresses des esclaves sur le réseau.
	
	for(usCmp = 0 ; usCmp < psRequest->usNumberOfEquipment ; usCmp++)
	{
		memset(&psRequest->sEquipment[usCmp].sStatus,0,sizeof(psRequest->sEquipment[usCmp].sStatus) ) ;

		// on positionne à actif ce nouvel esclave
//JR
		UTWExtractAdrUTW(psRequest->sEquipment[usCmp].aucAddress,&usAdrLiaisonUTW,&usModuleUTW,&usChannelUTW);
		//usAdrLiaisonUTW = UTWExtractAdrLiaison(psRequest->sEquipment[usCmp].aucAddress);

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
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Too many channels IE for %u on <%s><%s> ",usAdrLiaisonUTW,
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			

				}
			}

			if(usCmpCanal != UTW_MAX_CHANNEL)
			{
				// l'esclaves est enregistrés sur ce canal.
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start polling for %u on <%s><%s> ",usAdrLiaisonUTW,
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			
			
				usIndiceEq = UTWGetIndexEq(usCmpCanal,usAdrLiaisonUTW,usModuleUTW,usChannelUTW);
				// l'équipement est considéré connecté.
				//sChannelContext[usCmpCanal].asEquipmentContext[usAdrLiaisonUTW].bCnx = TRUE ;
				
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usAdrLiasonUTW = usAdrLiaisonUTW;
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usModuleUTW = usModuleUTW;
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usChannelUTW = usChannelUTW;
				// on mémorise ces paramêtres de fonctionnement.
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usMaxRetry = 
								psRequest->sEquipment[usCmp].usMaxRetry;
				
				// mémoriser le HANDLE pour les émissions de status lié à la com équipement.
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].hObjectHandle =
								psRequest->sEquipment[usCmp].hHandle ;
				
				// interface pour le dialogue
				strcpy(sChannelContext[usCmpCanal].aucChannelInterface,
					psRequest->sHeader.aucChannelInterface);

				// canal pour le dialogue pour le dialogue
				strcpy(sChannelContext[usCmpCanal].aucChannelAddress,
					psRequest->sHeader.aucChannelAddress);


				// nom de l'équipement pour DEBUG et émission des status de com
				strcpy(sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].aucName, 
							"");

				// adresse de l'équipement
				strcpy(sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].aucEquipmentAddress, 
							psRequest->sEquipment[usCmp].aucAddress);

				// Timeout de réponse.
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].ulTimeout = 
					psRequest->sEquipment[usCmp].ulTimeOut;

				// temps d'attente de retournement pour l'équipement.
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].ulWaitTimeAfterEchange =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_WAIT,DEFAULT_PARAMETER_WAIT);

				// gestion des cycles d'attente sur perte de l'équipement pour ne pas pénaliser le réseau
				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usNumberOfCycle =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_CYCLE,DEFAULT_PARAMETER_CYCLE);

				sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].usMaxSelecting =
					UTWExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
								PARAMETER_FIFO,DEFAULT_PARAMETER_FIFO);

				sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].usWaitCycle = 0 ;
//JR
				//aucune connection logique sur cette equipement physique
				if(sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].bCnx == FALSE)
				{
					sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].bCnx = TRUE;
					sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].usNbCnx++;
					if(usAdrLiaisonUTW != UTW_ADR_LIAISON_DIFFUSION)
					{
						// un équipement en plus sur le canal
						sChannelContext[usCmpCanal].usNumberOfEquipments += 1 ;

						if(sChannelContext[usCmpCanal].usNumberOfEquipments == 1)
						{
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start polling on <%s><%s> ",
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			

							// il faut démarrer le thread de gestion d'UTW sur ce canal
							sChannelContext[usCmpCanal].hThread = DevIOCreateThread(NULL,
														0, 
														UTWThreadChannel,
														&sChannelContext[usCmpCanal],	// paramètres du thread
														0,	
														&dwDevIOThreadID);

							if(!sChannelContext[usCmpCanal].hSemSynchro)
							{
								sprintf(aucSemUTW,"%s%02u",_SEM_UTWM,usCmpCanal);
								// première communication sur ce canal => créer le sémaphore de
								// synchro de fin de communication polling / sélecting
								usErreur = DosCreateSem(CSEM_PRIVATE,
												&sChannelContext[usCmpCanal].hSemSynchro,
												aucSemUTW); 

								if(!usErreur)
								{
									// sémaphore entre thread reception, fonction send et handler timer
									sprintf(aucSemUTW,"_%s%02u",_SEM_UTWM,usCmpCanal);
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
											usErreur = DevIOTimerAlloc(UTWHandlerTimerFluxRecept, // fonction appelée sur expiration
													&sChannelContext[usCmpCanal].usIdxTimerFluxRecept, // numéro de timer alloué
													UTW_RESOLUTION_TIMER,
													&sChannelContext[usCmpCanal]); // context rappelé lors de l'appel à UTWHandlerTimer
										}
									}
								}
							}
						}
					}
				}
				else	//JR déja une connection logique sur cet equipement physique
				{
					//on incrémente le nombre 
					sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].usNbCnx++;				
				}
			}
		}
		else
		{
			// adresse invalide
			usErreur = DEVIO_BAD_CONFIG ;
			DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Bad address %u on <%s><%s> ",usAdrLiaisonUTW,
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			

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
USHORT usCmpCanal,usAdrLiaisonUTW,usModuleUTW,usChannelUTW,usIndiceEq;
BOOL bSuccess;
DWORD dwExitCode;
USHORT usCmpEq;

	for(usCmpEq = 0 ; usCmpEq < psRequest->usNumberOfEquipment ; usCmpEq++)
	{
		memset(&psRequest->sEquipment[usCmpEq].sStatus,0,sizeof(psRequest->sEquipment[usCmpEq].sStatus) ) ;

		// un équipement est déconnecté au sens de l'application.. On l'extrait de la communication sur
		// le canal.
		// Adresse UTW ?
		UTWExtractAdrUTW(psRequest->sEquipment[usCmpEq].aucAddress,&usAdrLiaisonUTW,&usModuleUTW,&usChannelUTW);
		//usAdrLiaisonUTW = UTWExtractAdrLiaison(psRequest->sEquipment[usCmpEq].aucAddress);

		if((usAdrLiaisonUTW >= UTW_MIN_ADR_LIAISON) && (usAdrLiaisonUTW <= UTW_MAX_ADR_LIAISON) )
		{
			// un équipement connecté sur un canal : on le mémorise à l'indice ordonné en fonction de son
			// adresse UTW (le polling est préconiser dans l'ordre des adresses des esclaves sur le réseau.
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n <%u> Disconnexion ",usAdrLiaisonUTW) ;			

			// il faut retrouver le canal dans la structure de contexte
			for(usCmpCanal = 0 ; usCmpCanal < UTW_MAX_CHANNEL ; usCmpCanal++)
			{
				if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
						   psRequest->sHeader.aucChannelInterface) == 0 ) &&
					(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
						   psRequest->sHeader.aucChannelAddress) == 0 ) )
				{
					usIndiceEq = UTWExtractIndexEq(usCmpCanal,usAdrLiaisonUTW,usModuleUTW,usChannelUTW);

					if(sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].bCnx == TRUE)
					{
						sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].usNbCnx--;
						
						if(sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].usNbCnx == 0)
						{
							// l'équipement n'est plus connecté applictivement
							sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].bCnx = FALSE ;

							// si ce n'est pas l'adresse de diffusion, il faut peut-être arréter la gestion
							// de la liaison UTW sur ce canal (les polling)
							if(usAdrLiaisonUTW != UTW_ADR_LIAISON_DIFFUSION)
							{
								// un équipement en moins sur le canal
								sChannelContext[usCmpCanal].usNumberOfEquipments -= 1 ;

								if(sChannelContext[usCmpCanal].usNumberOfEquipments <= 0)
								{
									DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Stop polling on <%s><%s> ",
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			

									// plus d'équipement connectés applicativement => plus de polling.
									sChannelContext[usCmpCanal].usNumberOfEquipments = 0 ;

									if(sChannelContext[usCmpCanal].usNumberOfEquipments == 0)
									{
										do{
											// il faut attendre l'arrêt du thread de gestion d'UTW sur ce canal
											// Le thread voit qu'il n'y a pplus d'équipements...
											bSuccess = GetExitCodeThread(sChannelContext[usCmpCanal].hThread,// handle to the thread
																		&dwExitCode)	;				 // termination status
											if(bSuccess)
											{
												// 	le thread est-il arrété ?
												if(dwExitCode != STILL_ACTIVE )
												{
													// le thread est arrété
													// on libère le handle
													CloseHandle(sChannelContext[usCmpCanal].hThread);
												}
											}

										}while(dwExitCode == STILL_ACTIVE);
									}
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
			usErreur = DEVIO_BAD_CONFIG ;
			DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Bad address %u on <%s><%s> ",usAdrLiaisonUTW,
													sChannelContext[usCmpCanal].aucChannelInterface,
													sChannelContext[usCmpCanal].aucChannelAddress) ;			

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
DEVIO_UTWDLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,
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


DEVIO_UTWDLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
USHORT usErreur  =DEVIO_OK;
USHORT usCmpCanal,usAdrLiaisonUTW,usModuleUTW,usChannelUTW,usIndiceEq;
	// on recopit une demande de "selecting". On mémorise la demande dans la file des selecting
	// en attente pour l'équipement.

	// cette file est dimensionnée en configuration DEVIO STUDIO (parametre -FIFO sur l'équipement)
	// la couche supérieure à positionné un Identifiant pour les association question-réponses.
	// cet identifiant est compris entre 0x11 et 0xfe, car il sera recopié dans le champs GATE
	// de la trame NPDU (niveau réseau)
	
	//@@EDND if(((psSend->byIdQuestionReponse < 0x11) || (psSend->byIdQuestionReponse > 0xfe)) )
	
	// le GATE évolue entre 0 et 254
	if(psSend->byIdQuestionReponse == 0x0ff)
	{
		// refusé car l'ID n'est pas compatible avec les GATE préconisées...
		usErreur = DEVIO_BAD_PARAMETERS ;
		DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : bad ID Question !! ");

	}
	else
	{
		// localisé le canal et l'équipement.
		//usAdrLiaisonUTW = UTWExtractAdrLiaison(psSend->aucEquipmentAddress);
//JR
		UTWExtractAdrUTW(psSend->aucEquipmentAddress,&usAdrLiaisonUTW,&usModuleUTW,&usChannelUTW);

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
				if(sChannelContext[usCmpCanal].asEquipmentContextCnx[usAdrLiaisonUTW].bCnx)
				{
					// s'il sa'git d'une réponse issue de UNI-TE suite à la réception d'une trame
					// (fonction SERVER UNI-TE), cette émission est faite sous couverture du
					// thread de réception et l'accès à la file est retenu : il ne faut pas
					// prendre le sémaphore d'accès

					if(!psSend->bResponse)
					{
						// C'est une question de DEVIO : il faut protéger l'acès à la pile car durant ce 
						// temps, le THREAD de reception et les TIMER peuvent peut être
						// manipuler cette dernière.
						DevIOScreenMsg(DEVIO_SCR_RED,"Sem request");

						usErreur = DosSemRequest(sChannelContext[usCmpCanal].hSemSynchroSendReceive,
														WAIT_MUTEX_INFINI);

					}
					else
					{
						usErreur = DEVIO_OK;
					}

					if(!usErreur)
					{
						usIndiceEq = UTWExtractIndexEq(usCmpCanal,usAdrLiaisonUTW,usModuleUTW,usChannelUTW);
						// ok... on insère le selecting dans la file en attente 

						// le sélection n'est pas de l'inter esclave...
						psSend->bSlave2Slave = FALSE ;

						UTWAddApplicationRequest(
							&(sChannelContext[usCmpCanal].asEquipmentContext[usIndiceEq].psQueueSelecting),
							psSend);

						if(!psSend->bResponse)
						{
							DosSemClear(sChannelContext[usCmpCanal].hSemSynchroSendReceive);
						}
					}
			
				}
				else
				{
					// équipement déconnecté au niveau protocole
					DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : equipement %u disconnected !; ",
									usAdrLiaisonUTW);
					usErreur = DEVIO_EQUIPMENT_DISCONNECTION ;
				}

			}
			else
			{
				// canal inconnu
				DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : unknowed channel for equipment %u ; ",
									usAdrLiaisonUTW);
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

DEVIO_UTWDLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL psRequest)
{
USHORT usErreur  =DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_RED,": IOCTRL Not supported !! " );

return(usErreur);
}





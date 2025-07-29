/******************************************************************************/
//
// NOM DU FICHIER: ioctrlr.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de traitement des IO contrôles libres pouvant être
//  transmis aux interfaces équipements ou cannaux.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			25/01/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	    
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

PDEVIO_SRV_IOCTRL DevioAllocReqIOCtrl(_PDEVIO_PASSPORT psPassport,_PDEVIO_IOCTRL psIoCtrl,
												PULONG pulTailleRequete)
{
PDEVIO_SRV_IOCTRL psReqIOCtrl=NULL ; // requête de lecture vers les interfaces équipements ;
ULONG ulTailleRequeteIOCtrl=0;

	// on aloue la requète de demande dont la taille dépend des données en In et out associées
	// à l'IO
	// tenir compte de toute les données du bloc qui peuvent être des tableaux ou
		// structures...
		// déja, la requête contient le header DEVIO_READ et une structure DEVIO_SRV_OBJECT
		// par objet (dont une incluse dans DEVIO_READ.
		ulTailleRequeteIOCtrl = sizeof(DEVIO_SRV_IOCTRL)  + 
									psIoCtrl->usInputLength + // donnée en entrée
									psIoCtrl->usOutputLength ;	  // zone de donnée de sortie	

		// on alloue
		psReqIOCtrl = MemAlloc(ulTailleRequeteIOCtrl);

		if(psReqIOCtrl)
		{
			// on positionne les pointeurs sur les données d'entrée et sortie
			/// on positionne les informations caractérisant l'IO
			psReqIOCtrl->sIoCtrl = *psIoCtrl ;
			// donnée d'entrée derrière l'entete
			psReqIOCtrl->sIoCtrl.pvInput  = (PVOID)(psReqIOCtrl + 1 );
			memcpy(psReqIOCtrl->sIoCtrl.pvInput,psIoCtrl->pvInput,
													psIoCtrl->usInputLength);
			// donnée en retour derrière les données d'entrées.
			psReqIOCtrl->sIoCtrl.pvOutput = (PVOID)(((PCHAR)(psReqIOCtrl + 1 )) +
																psIoCtrl->usInputLength) ;
			memcpy(psReqIOCtrl->sIoCtrl.pvOutput,psIoCtrl->pvOutput,
													psIoCtrl->usOutputLength);

		}

	// les requêtes ont une taille en us POur MbxSend..
	*pulTailleRequete = ulTailleRequeteIOCtrl ;

return(psReqIOCtrl);
}


/*********************************************************************/
//
//   FONCTION: DevIOReadWriteFileEquipment	
//
//   COMMENTAIRES: Lecture écriture d'un object en équipement synchrone ou asynchrone.
//   Les objects peuvent être des fichiers aux sens large : programmes, paramétrage, données
//		... 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIOIOControl(_PDEVIO_PASSPORT psPassport,_PDEVIO_IOCTRL psIoCtrl,
						_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime, enum e_DEVIO_Access usAcces,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_SRV_IOCTRL psReqIOCtl ; // requête émise vers les interfaces équipements
ULONG  ulTimeAttenteReponse;
ULONG  ulTailleRequete;

	// on demande une lecture mémoire de l'horloge interne à l'équipement.
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusObjectState,psTime);

	if(psIoCtrl)
	{
		usErreur = DEVIO_OK ;
		// allouer la requete DEVIO_READ à émettre vers les interfaces équipements
		psReqIOCtl = DevioAllocReqIOCtrl(psPassport,psIoCtrl,&ulTailleRequete);

		if(psReqIOCtl)
		{
			// on teste si l'interface est opérationnelle
			// IOCTRL sur un canal
			// ou sur une INTERFACE d'ECHANGE
			// ou sur un équipement, donc via une interface d'ECHANGE
			if(
				((psPassport->sId.usObjectType == DEVIO_CHANNEL_INTERFACE) &&
				(psPassport->psChannelInterface->sHeader.usStatus == DEVIO_OK ))
				||
				((psPassport->sId.usObjectType == DEVIO_EQUIPMENT_INTERFACE) && 
				(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK ))
				||
				((psPassport->sId.usObjectType == DEVIO_EQUIPMENT) && 
				(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )) 
				)
			{
				// on teste si l'équipement est connecté ou si c'est une interface
				if( (psPassport->sId.usObjectType != DEVIO_EQUIPMENT) ||
					(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION))
				{
					// identité de l'interface ou de l'équipement pour le retour
					psReqIOCtl->sHeader.sPassport = *psPassport;
					// initialisation des statuts aux dernières valeurs connues
					psReqIOCtl->sHeader.sStatus.usBoard			= 
						psPassport->psBoard->sHeader.usStatus ;
					
					if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
					{
						psReqIOCtl->sHeader.sStatus.usChannel		= 	DEVIO_OK; 
						// nom de la couche de gestion du canal (nom de la boite APIRIC)
						sprintf(psReqIOCtl->sHeader.aucChannelInterface,"%s%s",
							pszDevIONameServeur,psPassport->psChannel->sHeader.aucName);
						// adresse du canal ex COM1
						strcpy(psReqIOCtl->sHeader.aucChannelAddress,"");
					}
					else
					{
						//pas de canal
						psReqIOCtl->sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
						strcpy(psReqIOCtl->sHeader.aucChannelAddress,"");
						strcpy(psReqIOCtl->sHeader.aucChannelInterface,"");
					}

					if(psPassport->psEquipment)
					{
						// IO sur un équipement
						// attention ne pas recpier le statut de l'équipement qui peut
						// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
						// mais si l'interface equipement oublie la mise à jour
						// on reconnecte !!!

						psReqIOCtl->sHeader.sStatus.usEquipment		= DEVIO_OK;						
						//
						strcpy(psReqIOCtl->aucEquipmentAddress,
								psPassport->psEquipment->aucAddress );
						strcpy(psReqIOCtl->aucEquipmentParameters,
								psPassport->psEquipment->aucParameters);

						//ED le 12/4/2007 on remplace la ligne si dessus par le if else:
						// possibilité d'appel entrant sur un canal qui n'est pas
						// réservé en sortant pour l'équipement..
						if((psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
							(psPassport->psEquipment->ausChannelNumber[psPassport->psEquipment->usEquipmentChannelOffset] 
								== psPassport->psEquipment->usChannelNumberInUse))
						{
							strcpy(psReqIOCtl->aucEquipmentCallAddress,
								psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						}
						else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
								psPassport->psEquipment->ausChannelNumber[0] == 0 &&
								psPassport->psEquipment->aucCallAddress[0][0] != '\0')
						{
							strcpy(psReqIOCtl->aucEquipmentCallAddress, psPassport->psEquipment->aucCallAddress[0]);
						}
						else
						{
							// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
							// on ne connait pas la CALL adresse..
							strcpy(psReqIOCtl->aucEquipmentCallAddress,"");
						}
					}
					else
					{
						// IO sur une interface d'échanges ou une interface canal
						psReqIOCtl->sHeader.sStatus.usEquipment	= DEVIO_NO_DATA ;
					}

					if(psPassport->psEquipmentInterface)
					{
						// IO sur un équipement ou une interface d'échanges
						psReqIOCtl->sHeader.sStatus.usEquipmentInterface =
							psPassport->psEquipmentInterface->sHeader.usStatus;
					}
					else
					{
						// pas d'interface équipement : IO sur une interface canal
						psReqIOCtl->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_DATA ;
					}

					// on se placera en attente de la réponse qui doit durée au maximum
					// un temps supérieure à la durée de reprise fois le nombre de
					// services dans la pile du protocole fois 2 par sécurité....
					if(psPassport->psEquipment)
					{
						if(psPassport->psEquipment->ulTimeOut == 0)
							ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;
						else
							ulTimeAttenteReponse = 
							psPassport->psEquipment->ulTimeOut *
							psPassport->psEquipment->usMaxRetry *
							psPassport->psEquipmentInterface->usNbMaxServices * 2;
					}
					else
					{
						ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;
					}

					// premier ou acces suivant. dans le cas d'un IO.on ne sait pas.
					psReqIOCtl->sHeader.usFirstLastAcces = DEVIO_ACCES_N ;

					// heure de rafraichissement courante 
					DevIOGetTime(&psReqIOCtl->sTime);

					psReqIOCtl->hHandle = psPassport->sId.hObjectHandle ;
				}
				else
				{
					usErreur = DEVIO_DISCONNECTION ;
					// équipement non connecté : il faut connecté d'abord...
					if(psStatut)
						psStatut->usEquipment = DEVIO_DISCONNECTION ;
					if(pusObjectState)
						*pusObjectState		  = DEVIO_DISCONNECTION ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS ;

				if(pusObjectState)
					*pusObjectState	= DEVIO_BAD_PARAMETERS ;
			}


			if(!usErreur)
			{
				// émission et traitement de l'accès
				usErreur = DevIOProcessReqInterfaceEq(psPassport,
									psPassport->psEquipmentInterface->sHeader.aucName,
									usRid,
									(PDEVIO_SRV_HEADER)psReqIOCtl, 
									ulTailleRequete,usAcces,
									pusObjectState,psStatut,ulTimeAttenteReponse);

				if(usErreur)
				{
					if(pusObjectState)
						*pusObjectState				= DEVIO_SYSTEM_ERROR;
				}
			}

		// libérer le message
		MemFree(psReqIOCtl);
		}
		else
		{
			// on n'a pa pu allouer la requète de lecture
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}// si psValue == NULL => DEVIO_BAD_PARAMETERS

return(usErreur);
}

//
// fonction de l'API : lecture de l'horodatage équipement
//

USHORT DevIOIoControl2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_IOCTRL psIoCtrl,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId;  
			}

			switch(usAccess)
			{
			case 	DEVIO_SYNCHRONE:
			case 	DEVIO_ASYNCHRONE:
				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					// l'entité est active..
					usErreur=DevIOIOControl(&sPassport, psIoCtrl,
						pusStatus,pusObjectState,psTime,usAccess,DEVIO_RID_IOCTRL);
				}
				else
				{
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						usErreur = *pusObjectState = DEVIO_INHIBITION;
				}
				break ;
			default :
				// donnée inconnue.. comme le soldat a part que lui est devenu
				// célèbre
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;

			}
		}
		else
		{
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}

//
// retour de traitement d'un IOCTL spécifique
//
USHORT DevIOServerEventIOCtrl(UCHAR aucName[],PDEVIO_SRV_IOCTRL psReqIOCtl)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	// on a recu la réponse d'une interface éuipement ou d'une interface canal:
	// beau boulot..on a fini;
	// on émet un événement si ASYNCHRONE

	if(psReqIOCtl->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqIOCtl->sHeader.hClientHandle);
	}
	else if(psReqIOCtl->sHeader.usAcces == DEVIO_ASYNCHRONE)
	{
		DevIODbSetIOCtrlAllAttributs(psReqIOCtl->sHeader.hClientHandle,
									&psReqIOCtl->sHeader.sPassport,psReqIOCtl->sIoCtrl,
									psReqIOCtl->sHeader.sStatus,
									psReqIOCtl->usState,
									psReqIOCtl->sTime);
		
	}
return(usErreur);
}

DEVIO_API USHORT DevIOIoControl(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_IOCTRL psIoCtrl,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur;

	usErreur = DevIoDBLock("DevIOIoControl");

	if(!usErreur)
	{
		usErreur = DevIOIoControl2(pszName, hDevIOHandle,
								  usAccess, psIoCtrl,
								   pusStatus, pusObjectState,
								   psTime, psDevIOId);

		DevIoDBUnLock("DevIOIoControl");
	}

return(usErreur);
}

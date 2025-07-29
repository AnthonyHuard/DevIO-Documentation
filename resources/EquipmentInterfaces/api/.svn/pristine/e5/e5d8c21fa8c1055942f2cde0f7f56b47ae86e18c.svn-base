/******************************************************************************/
//
// NOM DU FICHIER: readwritedaytime.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de lecture écriture de l'heure équipement mémoire ou non,
//   synchrones ou asynchrones.
//	
//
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

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "indexes.h"

USHORT	DevIOResetPeriodicPending(_PDEVIO_PASSPORT psPassport);

USHORT DevIOWriteDayTimeMemory(_PDEVIO_PASSPORT psPassport,_PDEVIO_DAY_TIME_VALUE psDayTime)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// l'écriture peut être demandée avec la dernière valeur connue en mémoire..
	// exemple : écriture périodique ou routage..
	if(psDayTime)
	{
		// suivant le type d'objet
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_DAY_TIME:
			psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;
			psPassport->sMem.psDayTime->sDayTime = *psDayTime ;
			usErreur = DEVIO_OK ;
			break;
		default :
			break;
		}
	}

return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIOReadTimeMemory	
//
//   COMMENTAIRES: Lecture de l'heure en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT	DevIOReadWriteTimeMemory(_PDEVIO_PASSPORT	psPassport,_PDEVIO_DAY_TIME_VALUE psValue,
						  _PDEVIO_STATUS psStatut,_PDEVIO_STATE pusState,
						  _PDEVIO_TIME psTime,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// on demande une lecture mémoire de la valeur, de l'état et des statuts
	// carte, cannal, équipement..
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusState,psTime);

	switch(psPassport->sId.usObjectType)
	{
	case DEVIO_DATA_DAY_TIME :
		if(psStatut)
		{
			// Statut de la carte
			psStatut->usBoard = psPassport->sMem.psBoard->sHeader.usStatus;
			// Statut du canal
			psStatut->usChannel = psPassport->sMem.psChannel->sHeader.usStatus ;
			// Statut de l'interface de l'équipement
			psStatut->usEquipmentInterface = psPassport->sMem.psEquipmentInterface->sHeader.usStatus ;
			psStatut->usEquipment = psPassport->sMem.psEquipment->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			*psValue = psPassport->sMem.psDayTime->sDayTime ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psData->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}

		if(psTime)
		{
			*psTime = psPassport->sMem.psHeader->sTime ;
		}

		break;
	default :
		// on  ne peut pas lire ce type d'object..
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}


//
//	Analyse des requète de réponse au demande de lecture de données de type CHAR, SHORT...
//	de BLOC de données, de TABLEAUX et STRUCTURE...
//  Req : En verion 1.0, les blocs ne peuvent pas contenir de TABLEAUX ou STRUCTURE.

USHORT DevIOReadWriteTimeResponse(_PDEVIO_PASSPORT psPassport,
							 PDEVIO_SRV_TIME psReqReadTime,
							 _PDEVIO_DAY_TIME_VALUE psValue,
							_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusState,
							_PDEVIO_TIME psTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	if(psReqReadTime->sHeader.usAcces == DEVIO_PERIODIC || psReqReadTime->sHeader.usAcces == DEVIO_EVENT)
	{
		DevIOResetPeriodicPending(psPassport);

		// ED le 12/05/2006 : régule possible par équipement
		if(sDevIOInitialisation.bControlFluxInterfaceEquipment)
		{
			// c'est une requête périodique, issue du serveur : on gère le flux de saturation 
			// de l'interface équipment.
			if(psPassport->psEquipmentInterface->usNbCurrentServices > 0 ) // ED le 14/12/2007 par sécurité
				psPassport->psEquipmentInterface->usNbCurrentServices -= 1 ;
		}
		else
		{
			if(psPassport->psEquipment->usNbCurrentServices > 0 ) // ED le 14/12/2007 par sécurité
				psPassport->psEquipment->usNbCurrentServices -= 1 ;
		}
	}

	// on a recu la réponse d'une interface éuipement :
	// on extrait la valeur, l'état l'horotatade et les statuts de la requête
	// pour les indiquer à l'application.
	// c'est la donnée attendue par l'application.
	if(psPassport->ulNumBloc == DEVIO_UNSIGNIFIANT)
	{
		// l'E/S est unitaire
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_DAY_TIME :	
			{
				// on retoure les informations de l'E/S
				// datation
				if(psTime)
					*psTime = psReqReadTime->sTime;
				// valeur actuelle de tout les champs d'horodatage 
				if(psValue)
					*psValue = psReqReadTime->sDayTime ;
				// dernier état connu actuel
				if(pusState)
					*pusState = psReqReadTime->usState   ;
				// statut liaison, interface eq, equipement....
				if(psStatut)
					*psStatut = psReqReadTime->sHeader.sStatus ;
			
				// beau boulot..on a fini;
				// on met à jour la base avec les valeurs et les statuts et états
				DevIODbSetIOTimeAllAttributs( psPassport,
											  psReqReadTime->sDayTime,
											  psReqReadTime->sHeader.sStatus,
											  &psReqReadTime->usState,
											  psReqReadTime->sTime );

				usErreur = DEVIO_OK ;
			}
			break ;

		default:
			// on  ne peut pas lire ce type d'object..
			usErreur = DEVIO_BAD_OBJECT ;
			break ;
		}
	}
	else // l'E/S est en bloc
	{
		// non supporté dans cette version 
	}


	if(psReqReadTime->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqReadTime->sHeader.hClientHandle);
	}


return(usErreur);
}



/*********************************************************************/
//
//   FONCTION: DevIOReadTimeEquipment	
//
//   COMMENTAIRES: Lecture d'un object en équipement synchrone ou asynchrone.
//   Les objects peuvent être : des E/S unitaires, ou des E/S en bloc ou
//   des tableaux ou structures.
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIOReadWriteTimeEquipment(_PDEVIO_PASSPORT psPassport,_PDEVIO_DAY_TIME_VALUE psValue,
						_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime, enum e_DEVIO_Access usAcces,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_SRV_TIME psReqTime ; // requête émise vers les interfaces équipements
ULONG ulTimeAttenteReponse;

	// on demande une lecture mémoire de l'horloge interne à l'équipement.
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusObjectState,psTime);

	if(psValue  || (usRid == DEVIO_RID_WRITE_DAYTIME) )
	{
		if((((psPassport->sMem.psDayTime->sHeaderIO.usIOType == DEVIO_INPUT) || 
			(psPassport->sMem.psDayTime->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_READ_DAYTIME)) ||
			(((psPassport->sMem.psDayTime->sHeaderIO.usIOType == DEVIO_OUTPUT) || 
			(psPassport->sMem.psDayTime->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_WRITE_DAYTIME)) 
			|| sDevIOInitialisation.bSimulation)
		{
			usErreur = DEVIO_OK ;
			// allouer la requete DEVIO_SRV_READWRITE à émettre vers les interfaces équipements
			psReqTime = MemAlloc(sizeof(DEVIO_SRV_TIME));
		
			if(psReqTime)
			{
				// on teste si l'interface équipment est opérationnel
				if(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
				{
					// on teste si l'équipement est connecté
					if(psPassport->psEquipment->usStateConnection 
															== DEVIO_EQUIPMENT_CONNECTION)
					{
						// on crée la requête de lecture à émettre vers l'interface protocole
						// adresse de l'équipement
						strcpy(psReqTime->aucEquipmentAddress,
							psPassport->psEquipment->aucAddress);

						strcpy(psReqTime->aucEquipmentParameters,
							psPassport->psEquipment->aucParameters);

						//ED le 12/4/2007 on remplace la ligne si dessus par le if else:
						// possibilité d'appel entrant sur un canal qui n'est pas
						// réservé en sortant pour l'équipement..
						if((psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
							(psPassport->psEquipment->ausChannelNumber[psPassport->psEquipment->usEquipmentChannelOffset] 
								== psPassport->psEquipment->usChannelNumberInUse))
						{
							strcpy(psReqTime->aucEquipmentCallAddress,
								psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						}
						else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
								psPassport->psEquipment->ausChannelNumber[0] == 0 &&
								psPassport->psEquipment->aucCallAddress[0][0] != '\0')
						{
							strcpy(psReqTime->aucEquipmentCallAddress, psPassport->psEquipment->aucCallAddress[0]);
						}
						else
						{
							// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
							// on ne connait pas la CALL adresse..
							strcpy(psReqTime->aucEquipmentCallAddress,"");
						}

						// handle de l'équipement
						psReqTime->hEquipmentHandle = 
									psPassport->psEquipment->sHeader.hHandle;


						// identité de la variable pour une mise à jour en retour interface
						psReqTime->sHeader.sPassport = *psPassport;
						// initialisation des statuts aux dernières valeurs connues
						psReqTime->sHeader.sStatus.usBoard			= 
							psPassport->psBoard->sHeader.usStatus ;
						
						if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
						{
							psReqTime->sHeader.sStatus.usChannel = DEVIO_OK; 
							// nom de la couche de gestion du canal (nom de la boite APIRIC)
							sprintf(psReqTime->sHeader.aucChannelInterface,"%s%s",
								pszDevIONameServeur,
								psPassport->psChannel->sHeader.aucName);
							// adresse du canal ex COM1
							strcpy(psReqTime->sHeader.aucChannelAddress,
											psPassport->psChannel->aucAddress);
							
							psReqTime->sHeader.ulInactivityDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulInactivityDetectionDelay;

							psReqTime->sHeader.ulSessionDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulTimeOutSession;

						}
						else
						{
							//pas de canal !! pourtant l'équipement est connecté !!!)
							psReqTime->sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
							strcpy(psReqTime->sHeader.aucChannelAddress,"");
							strcpy(psReqTime->sHeader.aucChannelInterface,"");
							psReqTime->sHeader.ulInactivityDelay =0; 
							psReqTime->sHeader.ulSessionDelay = 0;
						}

						// attention ne pas recpier le statut de l'équipement qui peut
						// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
						// mais si l'interface equipement oublie la mise à jour
						// on reconnecte !!!
						psReqTime->sHeader.sStatus.usEquipment		= DEVIO_OK ;

						psReqTime->sHeader.sStatus.usEquipmentInterface =
							psPassport->psEquipmentInterface->sHeader.usStatus;

						// on se placera en attente de la réponse 
						ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;


						// positionner le mutex pour attente
						if(psPassport->sMem.psDayTime->sHeader.ulClients & DEVIO_FIRST_ACCESS)
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqTime->sHeader.usFirstLastAcces = DEVIO_ACCES_FIRST ;
							psPassport->sMem.psDayTime->sHeader.ulClients &= ~DEVIO_FIRST_ACCESS;
						}
						else
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqTime->sHeader.usFirstLastAcces = DEVIO_ACCES_N ;
						}


						switch(psPassport->sId.usObjectType)
						{
						case DEVIO_DATA_DAY_TIME :
							{
							// on complète les informations de l'E/S

							// la variable est donc en premier élément du tableau OBJECT
							// adresse de la variable
							strcpy(psReqTime->aucAddress,
										psPassport->sMem.psDayTime->sHeaderIO.aucAddress);
							strcpy(psReqTime->aucDayAddress,psPassport->sMem.psDayTime->aucDayAddress);
							strcpy(psReqTime->aucMonthAddress,psPassport->sMem.psDayTime->aucMonthAddress);
							strcpy(psReqTime->aucYearAddress,psPassport->sMem.psDayTime->aucYearAddress);
							strcpy(psReqTime->aucHourAddress,psPassport->sMem.psDayTime->aucHourAddress);
							strcpy(psReqTime->aucMinuteAddress,psPassport->sMem.psDayTime->aucMinuteAddress);
							strcpy(psReqTime->aucSecondAddress,psPassport->sMem.psDayTime->aucSecondAddress);
							strcpy(psReqTime->aucNumDayInWeek,psPassport->sMem.psDayTime->aucNumDayInWeek);
							strcpy(psReqTime->aucNumWeekAddress,psPassport->sMem.psDayTime->aucNumWeekAddress);

							strcpy(psReqTime->aucParameters,
										psPassport->sMem.psDayTime->sHeaderIO.aucParameters);
							
							// type d'I/O
							psReqTime->usTypeIO = psPassport->sMem.psDayTime->sHeaderIO.usIOType;
														
							// heure de rafraichissement courante arrondie au seconde
							DevIOGetTime(&psReqTime->sTime) ;

							// dernière valeur connue actuelle
							psReqTime->sDayTime = psPassport->sMem.psDayTime->sDayTime;
							// dernier état connu actuel
							psReqTime->usState = 
										psPassport->sMem.psDayTime->sHeader.usStatus ;
							psReqTime->hHandle = psPassport->sId.hObjectHandle ;
		
							usErreur = DEVIO_OK ;
							}
							break ;

						default:
							// on  ne peut pas lire ce type d'object..
							usErreur = DEVIO_BAD_OBJECT ;
							break ;
						}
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
					usErreur = DEVIO_NOT_FOUND ;

					// l'interface équipement n'est pas chargée..
					if(psStatut)
					{
						psStatut->usEquipment = DEVIO_SYSTEM_ERROR ;
						psStatut->usEquipmentInterface	= 
								psPassport->psEquipmentInterface->sHeader.usStatus;
					}
					if(pusObjectState)
						*pusObjectState	= DEVIO_SYSTEM_ERROR ;
				}


				if(!usErreur)
				{
					// émission et traitement de l'accès
					usErreur = DevIOProcessReqInterfaceEq(psPassport,
									psPassport->psEquipmentInterface->sHeader.aucName,
										usRid,
										(PDEVIO_SRV_HEADER)psReqTime, 
										sizeof(DEVIO_SRV_TIME),usAcces,
										pusObjectState,psStatut,ulTimeAttenteReponse);

					if(usErreur)
					{
						// on n'a pas trouvé l'interface..
						psStatut->usEquipment			= DEVIO_SYSTEM_ERROR ;
						if(pusObjectState)
							*pusObjectState				= DEVIO_SYSTEM_ERROR;
						
						DevIODbSetInterfaceEqStatut("",
								psPassport->ulNumEquipmentInterface,
								DEVIO_NOT_FOUND);
						if(psStatut)
							psStatut->usEquipmentInterface = DEVIO_NOT_FOUND ;
					}
					else	
					{
						// on retourne les dernières valeurs connues ou les valeurs rafraichies lors de 
						// l'accès synchrone
						usErreur = DevIOReadWriteTimeMemory(psPassport,psValue,
											psStatut,pusObjectState,psTime,usRid);
					}
				}

			// libérer le message
			MemFree(psReqTime);
			}
			else
			{
				// on n'a pa pu allouer la requète de lecture
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		} 
		else // c'est une sortie pure !!!
		{
			usErreur = DEVIO_ILLEGAL ;
		}
	}// si psValue == NULL => DEVIO_BAD_PARAMETERS

return(usErreur);
}

//
// fonction de l'API : lecture de l'horodatage équipement
//

USHORT DevIOReadDayTime2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psValue,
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

			// y a t-il une interface equipement??
			if((!sPassport.psEquipmentInterface) || 
				_stricmp(sPassport.psEquipmentInterface->sHeader.aucName,INTERFEQ_NULL) ==0 )  
			{				
				// non donc c'est une donnée interne :l'acces nepeut-ête que mémoire
				usAccess = DEVIO_MEMORY;
			}

			switch(usAccess)
			{
			case 	DEVIO_SYNCHRONE:
			case 	DEVIO_ASYNCHRONE:
			case 	DEVIO_PERIODIC :
			case 	DEVIO_EVENT:
			case 	DEVIO_INTERNAL :
				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					// l'entité est active..
					DevIOReadWriteTimeEquipment(&sPassport, psValue,
									pusStatus,pusObjectState,psTime,usAccess,DEVIO_RID_READ_DAYTIME);
				}
				else
				{
					// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
					DevIOReadWriteTimeMemory(&sPassport, psValue,
										pusStatus,pusObjectState,psTime,DEVIO_RID_READ_DAYTIME);
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						*pusObjectState = DEVIO_INHIBITION;
				}
				break ;
			case 	DEVIO_MEMORY:
				//usErreur = DosSemRequest(hDevIOAcces,SEM_INDEFINITE_WAIT);
				if(!usErreur)
				{
					DevIOReadWriteTimeMemory(&sPassport, psValue,
										pusStatus,pusObjectState,psTime,DEVIO_RID_READ_DAYTIME);
					//DosSemClear(hDevIOAcces);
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

USHORT DevIOWriteDayTime2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psValue,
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

			// y a t-il une interface equipement??
			if((!sPassport.psEquipmentInterface) || 
				_stricmp(sPassport.psEquipmentInterface->sHeader.aucName,INTERFEQ_NULL) ==0 )  
			{
				// non donc c'est une donnée interne :l'acces nepeut-ête que mémoire
				usAccess = DEVIO_MEMORY;
			}

			switch(usAccess)
			{
			case 	DEVIO_SYNCHRONE:
			case 	DEVIO_ASYNCHRONE:
				// dans ce cas la demande est issues de l'application :
				// il faut au préalable positionner la valeur demandée dans la mémoire avec l'état
				// DEVIO_BUSY
				usErreur = DevIOWriteDayTimeMemory(&sPassport,psValue);

				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					// l'entité est active..
					DevIOReadWriteTimeEquipment(&sPassport, psValue,
									pusStatus,pusObjectState,psTime,usAccess,DEVIO_RID_WRITE_DAYTIME);
				}
				else
				{
					// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
					DevIOReadWriteTimeMemory(&sPassport, psValue,
										pusStatus,pusObjectState,psTime,DEVIO_RID_WRITE_DAYTIME);
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						*pusObjectState = DEVIO_INHIBITION;
				}
				break ;
			
			case 	DEVIO_PERIODIC:
			case 	DEVIO_EVENT:
			case 	DEVIO_INTERNAL:
				// l'écriture sera faite avec la valeur en mémoure
				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					// l'entité est active..
					usErreur = DevIOReadWriteTimeEquipment(&sPassport,psValue,
									pusStatus,pusObjectState,psTime,usAccess,DEVIO_RID_WRITE_DAYTIME);
				}
				else
				{
					// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
					usErreur = DevIOReadWriteTimeMemory(&sPassport,psValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_WRITE_DAYTIME);
					
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						*pusObjectState = DEVIO_INHIBITION;
				}

				break;

			case 	DEVIO_MEMORY:
				//usErreur = DosSemRequest(hDevIOAcces,SEM_INDEFINITE_WAIT);
				if(!usErreur)
				{
					DevIOReadWriteTimeMemory(&sPassport, psValue,
										pusStatus,pusObjectState,psTime,DEVIO_RID_READ_DAYTIME);
					//DosSemClear(hDevIOAcces);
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
// retour d'une demande de lecture périodique
//
USHORT DevIOServerEventReadWriteDateTime(UCHAR aucName[],PDEVIO_SRV_READ_TIME psReqReadTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	// on traite la requète pour mise à jour de la base et des changements de valeurs =>
	// evénements rafraichissement des clients, OPC, DDE, EXCEL..
	//
	usErreur = DevIOReadWriteTimeResponse(&psReqReadTime->sHeader.sPassport,
								psReqReadTime,
								NULL,NULL,NULL,NULL);


return(usErreur);
}


DEVIO_API USHORT DevIOWriteDayTime(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version

	usErreur = DevIoDBLock("DevIOWriteDayTime");

	if(!usErreur)
	{
		usErreur = DevIOWriteDayTime2(pszName,hDevIOHandle,usAccess,psValue, pusStatus,pusObjectState,psTime,psDevIOId);
		
		DevIoDBUnLock("DevIOWriteDayTime");
	}

return(usErreur);
}

DEVIO_API USHORT DevIOReadDayTime(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version



	usErreur = DevIoDBLock("DevIOReadDayTime");

	if(!usErreur)
	{
		usErreur = DevIOReadDayTime2(pszName, 	hDevIOHandle,  usAccess, psValue, pusStatus, pusObjectState,
									psTime, psDevIOId);
		

		DevIoDBUnLock("DevIOReadDayTime");
	}

return(usErreur);
}

USHORT SetCurrentTime(_DEVIO_OBJECT_HANDLE hHandle)
{
	_DEVIO_DAY_TIME_VALUE sValue;
	struct tm* ts;
	struct timeb now;

	ftime(&now);

	ts = localtime(&now.time);

	sValue.sTime.ulTimeT = now.time;
	sValue.sTime.usMs = now.millitm;
	sValue.usDay = ts->tm_mday;
	sValue.usMonth = ts->tm_mon + 1;
	sValue.usYear = ts->tm_year + 1900;
	sValue.usHour = ts->tm_hour;
	sValue.usMinute = ts->tm_min;
	sValue.usSecond = ts->tm_sec;
	sValue.usNumDayInWeek = ts->tm_wday;
	sValue.usNumWeekInYear = 0;

	return DevIOWriteDayTime2(DEVIO_NO_NAME, hHandle, DEVIO_ASYNCHRONE, &sValue, NULL, NULL, NULL, NULL);
}

BOOL SetCurrentTime_ScanCb(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	_PDEVIO_DAY_TIME_DATA psDayTime = &sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber];
	if (psDayTime->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psDayTime->sHeaderIO.usIOType == DEVIO_OUTPUT)
		return SetCurrentTime(hHandle) == DEVIO_OK;

	return FALSE;
}

USHORT DevIOSetCurrentTimeIndex(USHORT usEquipmentNumber)
{
USHORT usErreur = DEVIO_NOT_FOUND;

	usErreur = DevIOIndexScanAllData(usEquipmentNumber, DEVIO_DATA_DAY_TIME, &SetCurrentTime_ScanCb, NULL);

return(usErreur);
}

USHORT DevIOSetCurrentTime(_PDEVIO_PASSPORT psPassport)
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmp;
_DEVIO_ID	sIdEquipment;

	DevIOGetIdentity(DEVIO_NO_NAME, psPassport->psEquipment->sHeader.hHandle, &sIdEquipment);

	if (sDevIOInitialisation.bUseIndexes)
		return DevIOSetCurrentTimeIndex(sIdEquipment.ulObjectNumber);

	for( usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber; usCmp++ )
	{
		_PDEVIO_DAY_TIME_DATA psDayTime = &sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCmp];

		if (psDayTime->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber &&
			(psDayTime->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psDayTime->sHeaderIO.usIOType == DEVIO_OUTPUT))
		{
			if (SetCurrentTime(psDayTime->sHeader.hHandle) == DEVIO_OK)
				break;
		}
	}

	return usErreur;
}

/******************************************************************************/
//
// NOM DU FICHIER: redawritefile.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de lecture écriture de fichiers équipement, périodique
//   synchrones ou asynchrones.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			22/08/2002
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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

USHORT DevIOResetPeriodicPending(_PDEVIO_PASSPORT psPassport);
USHORT DevIOReqSetPointers2(PCHAR pchSource, USHORT usRid, PVOID pRequest, ULONG ulRequestSize);

/*********************************************************************/
//
//   FONCTION: DevIOWriteFileMemory	
//
//   COMMENTAIRES: Ecriture des attributs fichiers en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIOWriteFileMemory(_PDEVIO_PASSPORT psPassport,_PDEVIO_FILE_ATTRIBUTS psFileValue)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// l'écriture peut être demandée avec la dernière valeur connue en mémoire..
	// exemple : écriture périodique ou routage..
	if(psFileValue)
	{
		// suivant le type d'objet
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_FILE:
			psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;
			psPassport->sMem.psFile->sFileAttributs = *psFileValue ;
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
//   FONCTION: DevIOReadWriteFileMemory	
//
//   COMMENTAIRES: Lecture des attributs fichiers en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT	DevIOReadWriteFileMemory(_PDEVIO_PASSPORT	psPassport,_PDEVIO_FILE_ATTRIBUTS psFileValue,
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
	case DEVIO_DATA_FILE :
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
		if(psFileValue)
		{
			// Extraire la valeur de l'object : les attributs fichiers..
			*psFileValue = psPassport->sMem.psFile->sFileAttributs ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psData->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		// horodatage de l'entité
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

/*********************************************************************/
//
//   FONCTION: DevIOReadWriteFileResponse	
//
//   COMMENTAIRES: Lecture des attributs fichiers en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIOReadWriteFileResponse(_PDEVIO_PASSPORT psPassport,
							 PDEVIO_SRV_FILE psReqFile,
							 _PDEVIO_FILE_ATTRIBUTS psFileValue,
							_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusState,
							_PDEVIO_TIME psTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
PBYTE pbyDataArray ;
_DEVIO_PASSPORT sPassportObject;
USHORT usCmp;

	if (psReqFile->sHeader.usAcces == DEVIO_PERIODIC || psReqFile->sHeader.usAcces == DEVIO_EVENT)
	{
		DevIOResetPeriodicPending(psPassport);

		// ED le 12/05/2006 : régule possible par équipement
		if(sDevIOInitialisation.bControlFluxInterfaceEquipment)
		{
			// c'est une requête périodique, issue du serveur : on gère le flux de saturation 
			// de l'interface équipment.
			if(psPassport->psEquipmentInterface->usNbCurrentServices > 0) // ED le 14/12/2007, par sécurité..
				psPassport->psEquipmentInterface->usNbCurrentServices -= 1 ;
		}
		else
		{
			if(psPassport->psEquipment->usNbCurrentServices > 0) // ED le 14/12/2007, par sécurité..
				psPassport->psEquipment->usNbCurrentServices -= 1 ;
		}
	}

	// on a recu la réponse d'une interface éuipement :
	// on extrait la valeur, l'état l'horodatade et les statuts de la requête
	// pour les indiquer à l'application.
	switch(psPassport->sId.usObjectType)
	{
	case DEVIO_DATA_FILE :	
		{
			// on retoure les informations de l'E/S
			// valeur actuelle de tout les champs d'horodatage 
			if(psFileValue)
				*psFileValue = psReqFile->sFile;
			// datation
			if(psTime)
				*psTime = psReqFile->sTime; 
			// dernier état connu actuel
			if(pusState)
				*pusState = psReqFile->usState   ;
			// statut liaison, interface eq, equipement....
			if(psStatut)
				*psStatut = psReqFile->sHeader.sStatus ;
		
			// beau boulot..on a fini;
			// on met à jour la base avec les valeurs et les statuts et états
			DevIODbSetIOFileAllAttributs(psPassport,
								psReqFile->sFile,
								psReqFile->sHeader.sStatus,
								psReqFile->usState,
								psReqFile->sTime);

			usErreur = DEVIO_OK ;
		}
		break ;

	default:
		// on  ne peut pas lire ce type d'object..
		usErreur = DEVIO_BAD_OBJECT ;
		break ;
	}
	
	// les fichiers peuvent être accompagnés d'un bloc de données (identiques aux bloc d'E/S)
	if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT)
	{
		// un bloc de données est associé au fichier..
		// il s'agit d'un bloc de plusieurs entrées / sorties unitaires
		// ( pas de tableaux en version 1.00)
		// on complète recherche la donnée demandée par l'application
		// Parourir le bloc
		pbyDataArray = (PBYTE)psReqFile+1 ; // les données des taleaux sont derrières ...

		for(usCmp = 0 ; usCmp < psReqFile->usNumberOfData ; usCmp++)
		{
			// important de noter que les données dans la ReqFile sont forcément dans
			// le même ordre que celles déclarée dans le bloc, dans la DB puisque
			// la requête Read est créée en suivant cet ordre...
			// récupérer le passport pour chaque objet.
			usErreur = DevIOGetPassport(NULL,psReqFile->sObject[usCmp].hHandle,&sPassportObject);

			if(!usErreur)
			{
				// on met à jour les autres données du bloc 
				DevIODbSetIo( &sPassportObject,psReqFile->sObject[usCmp].sValue,
							  &psReqFile->sObject[usCmp].usState,
							  psReqFile->sObject[usCmp].sTime );
			}
		}
	}

	if(psReqFile->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqFile->sHeader.hClientHandle);
	}


return(usErreur);
}


PDEVIO_SRV_FILE DevioAllocReqReadWriteFile(_PDEVIO_PASSPORT psPassport,
												PLONG pulTailleRequeteReadWrite)
{
PDEVIO_SRV_FILE psReqReadWrite=NULL ; // requête de lecture vers les interfaces équipements ;
DEVIO_OBJECT_NUMBER usCmp;
PUCHAR pucDataBuffer;
ULONG ulTailleRequeteReadWrite=0;
ULONG ulTailleDescriptionBloc ; // pour calcul sur la requètes

	// c'est un fichier unitaire ou Associer à un bloc de données
	// on aloue la requète de demande dont la taille dépend de l'assciation ou non
	if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT )
	{
		// tenir compte de toute les données du bloc qui peuvent être des tableaux ou
		// structures...
		// déja, la requête contient le header DEVIO_READ et une structure DEVIO_SRV_OBJECT
		// par objet (dont une incluse dans DEVIO_READ.
		ulTailleDescriptionBloc = ulTailleRequeteReadWrite = sizeof(DEVIO_SRV_FILE)  + (
		 (psPassport->psBloc->usNumberOfObjects - 1 ) * sizeof(DEVIO_SRV_OBJECT));

		for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
		{
			if(((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_ARRAY) ||  
				(psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRING) ||  
				((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRUCTURE))))
			{
				// attention la requête devra contenir les données des tableaux et structures
				// placées derrières l'entete DRV_READ et derrière la description du bloc
				// DEVIO_BLOC avec tout ses éléments
				ulTailleRequeteReadWrite += 
					psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax;
			}
		}

		// on alloue
		psReqReadWrite = MemAlloc(ulTailleRequeteReadWrite);

		if(psReqReadWrite)
		{
			// pour l'émission
			*pulTailleRequeteReadWrite = ulTailleRequeteReadWrite ;
			// on positionne les pointeurs sur les données tableaux et structures
			// attention la requête devra contenir les données des tableaux et structures
			// placées derrières l'entete DRV_READ et derrière la description du bloc
			// DEVIO_BLOC avec tout ses éléments
			// => le premier :
			pucDataBuffer = (PCHAR)((PUCHAR)(psReqReadWrite) + ulTailleDescriptionBloc) ;

			for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
			{
				if(((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_ARRAY) ||
					(psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRING) ||
					((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRUCTURE))))
				{
					// adresse des données dans la réquete READ
					psReqReadWrite->sObject[usCmp].sValue.sBuffer.pvData = pucDataBuffer ;
					// taille du buffer de données
					psReqReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax = 
								psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
					// buffer suivant dans la requête READ
					pucDataBuffer += psReqReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax ;
				}
			}
		}
	}
	else // on alloue la mémoire pour des objets unitaires de type FILE
	{
		// variable unitaire: facile...
		ulTailleRequeteReadWrite = sizeof(DEVIO_SRV_FILE);
		psReqReadWrite = MemAlloc(ulTailleRequeteReadWrite);
	}

	// les requêtes ont une taille en us POur MbxSend..
	*pulTailleRequeteReadWrite = ulTailleRequeteReadWrite ;

return(psReqReadWrite);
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

USHORT DevIOReadWriteFileEquipment(_PDEVIO_PASSPORT psPassport,_PDEVIO_FILE_ATTRIBUTS psFileValue,
						_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime, enum e_DEVIO_Access usAcces,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_SRV_FILE psReqFile ; // requête émise vers les interfaces équipements
ULONG  ulTimeAttenteReponse;
ULONG  ulTailleRequete;
DEVIO_OBJECT_NUMBER usCmp;
	// on demande une lecture mémoire de l'horloge interne à l'équipement.
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusObjectState,psTime);

	if(psFileValue  || (usRid == DEVIO_RID_FILE) )
	{
		if(((psPassport->sMem.psFile->sHeaderIO.usIOType == DEVIO_INPUT || psPassport->sMem.psFile->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ) 
					&& usRid == DEVIO_RID_FILE) ||
			((psPassport->sMem.psFile->sHeaderIO.usIOType == DEVIO_OUTPUT || psPassport->sMem.psFile->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ) 
					&& usRid == DEVIO_RID_FILE) 
			|| sDevIOInitialisation.bSimulation)
		{
			usErreur = DEVIO_OK ;
			// allouer la requete DEVIO_READ à émettre vers les interfaces équipements
			psReqFile = DevioAllocReqReadWriteFile(psPassport,&ulTailleRequete);

			if(psReqFile)
			{
				// on teste si l'interface équipment est opérationnel
				if(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
				{
					// on teste si l'équipement est connecté
					if(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
					{
						// on crée la requête de lecture à émettre vers l'interface protocole
						// adresse de l'équipement
						strcpy(psReqFile->aucEquipmentAddress,
												psPassport->psEquipment->aucAddress);

						strcpy(psReqFile->aucEquipmentParameters,
											psPassport->psEquipment->aucParameters);

						//ED le 12/4/2007 on remplace la ligne si dessus par le if else:
						// possibilité d'appel entrant sur un canal qui n'est pas
						// réservé en sortant pour l'équipement..
						if((psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
							(psPassport->psEquipment->ausChannelNumber[psPassport->psEquipment->usEquipmentChannelOffset] 
								== psPassport->psEquipment->usChannelNumberInUse))
						{
							strcpy(psReqFile->aucEquipmentCallAddress,
								psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						}
						else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
								psPassport->psEquipment->ausChannelNumber[0] == 0 &&
								psPassport->psEquipment->aucCallAddress[0][0] != '\0')
						{
							strcpy(psReqFile->aucEquipmentCallAddress, psPassport->psEquipment->aucCallAddress[0]);
						}
						else
						{
							// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
							// on ne connait pas la CALL adresse..
							strcpy(psReqFile->aucEquipmentCallAddress,"");
						}

						// handle de l'équipement
						psReqFile->hEquipmentHandle = 
									psPassport->psEquipment->sHeader.hHandle;

						// identité de la variable pour une mise à jour en retour interface
						psReqFile->sHeader.sPassport = *psPassport;
						// initialisation des statuts aux dernières valeurs connues
						psReqFile->sHeader.sStatus.usBoard			= 
							psPassport->psBoard->sHeader.usStatus ;
						
						if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
						{
							psReqFile->sHeader.sStatus.usChannel		= DEVIO_OK ; 
							// nom de la couche de gestion du canal (nom de la boite APIRIC)
							sprintf(psReqFile->sHeader.aucChannelInterface,"%s%s",
								pszDevIONameServeur,
								psPassport->psChannel->sHeader.aucName);
							// adresse du canal ex COM1
							strcpy(psReqFile->sHeader.aucChannelAddress,
											psPassport->psChannel->aucAddress);

							psReqFile->sHeader.ulInactivityDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulInactivityDetectionDelay;

							psReqFile->sHeader.ulSessionDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulTimeOutSession;

						}
						else
						{
							//pas de canal !! pourtant l'équipement est connecté !!!)
							psReqFile->sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
							strcpy(psReqFile->sHeader.aucChannelAddress,"");
							strcpy(psReqFile->sHeader.aucChannelInterface,"");
							psReqFile->sHeader.ulInactivityDelay = 0;
							psReqFile->sHeader.ulSessionDelay = 0;

						}

						// attention ne pas recpier le statut de l'équipement qui peut
						// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
						// mais si l'interface equipement oublie la mise à jour
						// on reconnecte !!!
					
						psReqFile->sHeader.sStatus.usEquipment = DEVIO_OK;

						psReqFile->sHeader.sStatus.usEquipmentInterface =
							psPassport->psEquipmentInterface->sHeader.usStatus;

						// on se placera en attente infini de la réponse 
						ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;

						// positionner le mutex pour attente
						if(psPassport->sMem.psFile->sHeader.ulClients & DEVIO_FIRST_ACCESS)
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqFile->sHeader.usFirstLastAcces = DEVIO_ACCES_FIRST ;
							psPassport->sMem.psFile->sHeader.ulClients &= ~DEVIO_FIRST_ACCESS;
						}
						else
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqFile->sHeader.usFirstLastAcces = DEVIO_ACCES_N ;
						}


						// type d'I/O
						psReqFile->usTypeIO = psPassport->sMem.psFile->sHeaderIO.usIOType;
													
						// heure de rafraichissement courante arrondie au seconde
						DevIOGetTime(&psReqFile->sTime) ;
						
						if(!psFileValue)
						{
							// derniers attributs du fichier connus actuels
							psReqFile->sFile = psPassport->sMem.psFile->sFileAttributs;
						}
						else
						{
							// attributs du fichier connus actuels
							psReqFile->sFile = *psFileValue;
							psPassport->sMem.psFile->sFileAttributs =  *psFileValue;
						}

						// paramètres du fichier saisie en conf
						strcpy(psReqFile->aucFileParameters,
								psPassport->sMem.psFile->sHeaderIO.aucParameters);
						
						strcpy(psReqFile->aucFileAddress,
								psPassport->sMem.psFile->sHeaderIO.aucAddress);


						// dernier état connu actuel
						psReqFile->usState = 
									psPassport->sMem.psFile->sHeader.usStatus ;
						psReqFile->hHandle = psPassport->sId.hObjectHandle ;
	

						if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT)
						{
							// bloc associé
							// on complète les informations de l'E/S unitaire 
							strcpy(psReqFile->aucBlocAddress,
													psPassport->psBloc->sHeaderIO.aucAddress);

							// parametres
							strcpy(psReqFile->aucBlocParameters,
										psPassport->psBloc->sHeaderIO.aucParameters);

							psReqFile->usBlocTypeIO = psPassport->psBloc->sHeaderIO.usIOType ;

							// N données
							psReqFile->usNumberOfData = psPassport->psBloc->usNumberOfObjects  ;

							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARAY et STRUCTURE. (idem pour READ ou WRITE
							DevIOReqSetPointers2(pszDevIONameServeur, DEVIO_RID_FILE, psReqFile, ulTailleRequete);	

							// initialiser les infos sur les éléments
							for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
								{
								// adresse de la variable
								strcpy(psReqFile->sObject[usCmp].aucAddress,
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucAddress);

								strcpy(psReqFile->sObject[usCmp].aucParameters,
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucParameters);

								// type d'I/O
								psReqFile->sObject[usCmp].usTypeIO = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.usIOType;

								// heure courante arrondie au seconde
								DevIOGetTime(&psReqFile->sObject[usCmp].sTime) ;

								// type de l'objet
								psReqFile->sObject[usCmp].usType = 
										psPassport->psBloc->psIdElt[usCmp].usObjectType ;

								// dernière valeur connue actuelle
								switch(psPassport->psBloc->psIdElt[usCmp].usObjectType)
									{
									case DEVIO_DATA_ARRAY :
									case DEVIO_DATA_STRING :
									case DEVIO_DATA_STRUCTURE :
									// taille
										psReqFile->sObject[usCmp].sValue.sBuffer.usLength =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength ;
										psReqFile->sObject[usCmp].sValue.sBuffer.usLengthMax =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
										// données
										if(psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength!= 0)
										{
											memcpy(psReqFile->sObject[usCmp].sValue.sBuffer.pvData,
													psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.pvData,
													psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength);
										}
										// type 
										psReqFile->sObject[usCmp].sValue.sBuffer.usObjectType =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usObjectType;
										break;
									default:
										psReqFile->sObject[usCmp].sValue =
											psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue;
										break;
									}
									
									// dernier état connu actuel
									psReqFile->sObject[usCmp].usState = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.usStatus ;
									psReqFile->sObject[usCmp].hHandle = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.hHandle ;
								}
								
							usErreur = DEVIO_OK ;		
						}
						else
						{
							// pas de bloc associé
							strcpy(psReqFile->aucBlocAddress,"");
							// une seule donnée
							psReqFile->usNumberOfData = 0 ;
							usErreur = DEVIO_OK ;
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
										(PDEVIO_SRV_HEADER)psReqFile, 
										ulTailleRequete, usAcces,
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
						usErreur = DevIOReadWriteFileMemory(psPassport,psFileValue,
												psStatut,pusObjectState,psTime,usRid);
					}
				}

			// libérer le message
			MemFree(psReqFile);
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
USHORT DevIOFile2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_FILE_ATTRIBUTS psFileValue,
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

			if(sPassport.sId.usObjectType == DEVIO_DATA_FILE)
			{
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
						if (psFileValue != 0)
							DevIOLogMsg("DevIOFile2", "<%s> <%lu> <%s> <%s> <%s> <%s>", pszName, hDevIOHandle, DevIOAcces2Text(usAccess), DevIOIoCtrl2Text(psFileValue->usIoCtrl), psFileValue->aucDirFileSource, psFileValue->aucDirFileEquipment);
						else
							DevIOLogMsg("DevIOFile2", "<%s> <%lu> <%s>", pszName, hDevIOHandle, DevIOAcces2Text(usAccess));

						// l'entité est active..
						DevIOReadWriteFileEquipment(&sPassport, psFileValue,
							pusStatus,pusObjectState,psTime,usAccess,DEVIO_RID_FILE);
					}
					else
					{
						// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
						DevIOReadWriteFileMemory(&sPassport, psFileValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_FILE);
						// l'état inhibition prédomine par rapport à l'état réél.
						if(pusObjectState)
							*pusObjectState = DEVIO_INHIBITION;
					}
					break ;
				case 	DEVIO_MEMORY:
						DevIOReadWriteFileMemory(&sPassport, psFileValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_FILE);
				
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
				usErreur = DEVIO_BAD_OBJECT ;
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
USHORT DevIOServerEventReadWriteFile(UCHAR aucName[],PDEVIO_SRV_FILE psReqReadFile,USHORT usRid)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
//_DEVIO_STATE State;
	// on traite la requète pour mise à jour de la base et des changements de valeurs =>
	// evénements rafraichissement des clients, OPC, DDE, EXCEL..
	//
	usErreur = DevIOReadWriteFileResponse(&psReqReadFile->sHeader.sPassport,
								psReqReadFile,
								NULL,NULL,NULL,NULL);

	//On va voir si c'est un planning!
	DevIOServerEventPlanning(aucName,psReqReadFile);

	if(usRid == DEVIO_RID_FILE)
		//On va voir si c'est un fichier DNC!
		DevIOServerEventDnc(aucName,psReqReadFile);

return(usErreur);
}

DEVIO_API USHORT DevIOFile(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_FILE_ATTRIBUTS psFileValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	usErreur = DevIOFile2(pszName, 	hDevIOHandle,
					    usAccess, psFileValue,
					   pusStatus, pusObjectState,
					   psTime, psDevIOId);

return(usErreur);

}

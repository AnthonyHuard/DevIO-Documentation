/******************************************************************************/
//
// NOM DU FICHIER: routeur.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de routage des entrées et vriables vers les sorties.
//   Les entrées peuvent être de tout type (BOOL..DOUBLE..ARRAY...FICHIERS..
//	 Les variables sont les physiques et logiques
//   Les sorties sont de tout type.
//   Les valeurs des entrés sont éventuellement "castées".
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			17/07/2002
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


typedef struct s_DevIOIOlinkQueue  _DEVIO_IO_LINK_QUEUE, *_PDEVIO_IO_LINK_QUEUE ;

struct s_DevIOIOlinkQueue{
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	_DEVIO_OBJECT_HANDLE	asOutputHandle[1];
};


// Initialisation des routages entre Entrées			-> sorties
//									 variables logiques -> sorties
//									 variables physique -> sorties
USHORT DevIOInitOutpLink(VOID)
{
USHORT usErreur=DEVIO_OK;
USHORT usOutType, usInType;
DEVIO_OBJECT_NUMBER usOutNum, usInNum, usNumLink;
ULONG ulCmp;
_PDEVIO_OBJECT_HEADER psHeaderIn,psHeaderOut;

	for(ulCmp = 0 ; ulCmp < sDevIOOutpLink.ulNumber ; ulCmp++)
	{
		// on parcourt la table des couples de routages
		// ces routages permettent la recpie automatique, sur changement de valeur :
		// d'une entrée dans une sortie
		// d'une variable logique dans une sortie
		// d'une variable physique dans une sortie.
		// L atable n'est pas exploitée comme telle, elle est utilisée pour initialiser chaque
		// entrées ou variables avec ces liens de routage (dimensionné à maximum)
		
		// la table contient le couple Type,NUmDansType
		usInType = sDevIOOutpLink.psOutpLinks[ulCmp].usOriginObjectType;		
		usInNum  = sDevIOOutpLink.psOutpLinks[ulCmp].ulOriginObjectNumber;	
		
		usOutType = sDevIOOutpLink.psOutpLinks[ulCmp].usDestinationObjectType;		
		usOutNum  = sDevIOOutpLink.psOutpLinks[ulCmp].ulDestinationObjectNumber;

		if (usInType == DEVIO_UNSIGNIFIANT_S || usInNum == DEVIO_UNSIGNIFIANT || usOutType == DEVIO_UNSIGNIFIANT_S || usOutNum == DEVIO_UNSIGNIFIANT)
			continue;

		psHeaderIn = 0;
											
		// header de l'info source ENTREE ou VARIABLE LOGIQUE ou PHYSIQUE
		switch(usInType)
		{
		case DEVIO_DATA_LOGICAL :
			if (usInNum < sDevIODb[usInType].ulNumber)
				psHeaderIn = &(sDevIODb[usInType].sMem.psLogical[usInNum].sHeader);
			break;
		case DEVIO_DATA_ALARM :
			if (usInNum < sDevIODb[usInType].ulNumber)
				psHeaderIn = &(sDevIODb[usInType].sMem.psAlarm[usInNum].sLogical.sHeader);
			break;
		case DEVIO_DATA_PHYSICAL:
			if (usInNum < sDevIODb[usInType].ulNumber)
				psHeaderIn = &(sDevIODb[usInType].sMem.psPhysical[usInNum].sHeader);
			break;
		default:
			if (usInType >= DEVIO_DATA_BOOL && usInType <= DEVIO_DATA_STRING && usInNum < sDevIODb[usInType].ulNumber)
				psHeaderIn = &(sDevIODb[usInType].sMem.psData[usInNum].sHeader);
			break;
		}

		if (psHeaderIn == 0)
			continue;

		// header de l'info destination
		if (usOutType < DEVIO_DATA_BOOL || usOutType > DEVIO_DATA_STRING || usOutNum >= sDevIODb[usOutType].ulNumber)
			continue;
		
		psHeaderOut = 	&(sDevIODb[usOutType].sMem.psData[usOutNum].sHeader);

		// l'entité en entrée (E ou VL ou VP) a t-elle déja des sorties liées ?
		if( !psHeaderIn->psOutputLink)
		{
			// non : il faut allouer la réservation pour les HANDLE des sorties associées.
			psHeaderIn->psOutputLink = 	MemAlloc(sizeof(_DEVIO_IO_LINK));

			if(psHeaderIn->psOutputLink )
			{
				// pas de redirections ... 
				psHeaderIn->psOutputLink->usNumberOfOutput = 0 ;
			}
		}
		if(psHeaderIn->psOutputLink)
		{
			usNumLink = psHeaderIn->psOutputLink->usNumberOfOutput;
			// ok des liens existent : tester le max au cas ou
			if(usNumLink < DEVIO_MAX_IO_LINK)
			{
				// ok pas de PB..sinon on pert les liens sur PB conception entre
				// DevIO Studio et le SERVEUR !!
				// initialiser le HNADLE de la sortie ciblée
				psHeaderIn->psOutputLink->asOutputLink[usNumLink].hHandleOutput =
																	psHeaderOut->hHandle ;
				// un routage de plus 
				psHeaderIn->psOutputLink->usNumberOfOutput += 1;
			}
		}
	}
return(usErreur);
}


// file des données en attente de routage. Peut être vide...
_PDEVIO_IO_LINK_QUEUE pDevIOLinkQueue;
// nombre d'éléments par allocation, pour la file
#define DEVIO_MAX_LINK_ALLOC	128

_PDEVIO_IO_LINK_QUEUE DevIOGetLinkQueue(VOID)
{
	if(pDevIOLinkQueue)
	{
		// on vérifie si le nombre de routage déclarés n'est pas égal à la taille de la table
		if(pDevIOLinkQueue->usNumberOfElements == pDevIOLinkQueue->usMaxElements)
		{
			// on réalloue, en réalité avec un élément de plus ...
			pDevIOLinkQueue = MemRealloc(pDevIOLinkQueue,sizeof(_DEVIO_IO_LINK_QUEUE) + 
									(sizeof(_DEVIO_OBJECT_HANDLE) *
									(DEVIO_MAX_LINK_ALLOC + pDevIOLinkQueue->usMaxElements) ) );

			if(pDevIOLinkQueue)
			{
				// on a jouter DEVIO_MAX_LINK_ALLOC possibles
				pDevIOLinkQueue->usMaxElements += DEVIO_MAX_LINK_ALLOC ;
			}
		}
	}
	else
	{
		// première déclaration, on alloue avec un nombre maximum de DEVIO_MAX_LINK_ALLOC
		pDevIOLinkQueue = MemAlloc(sizeof(_DEVIO_IO_LINK_QUEUE) + 
									(sizeof(_DEVIO_OBJECT_HANDLE) * DEVIO_MAX_LINK_ALLOC ) );
		// pas de cycles déclarés
		if(pDevIOLinkQueue)
		{
			pDevIOLinkQueue->usNumberOfElements = 0 ;
			pDevIOLinkQueue->usMaxElements = DEVIO_MAX_LINK_ALLOC ;
		}
	}

return(pDevIOLinkQueue);
}


VOID DevIOSendOutputLink(VOID)
{
USHORT usCmp;

	// on émet toutes les sorties soumises à une affectation par routage
	if(pDevIOLinkQueue)
	{
		for(usCmp = 0 ; usCmp < pDevIOLinkQueue->usNumberOfElements ; usCmp++)
		{
			// on met à jour la valeur de cette sortie, en mémoire.
			DevIOWrite2("",pDevIOLinkQueue->asOutputHandle[usCmp],
							DEVIO_ASYNCHRONE,
							NULL, // émettre la dernière valeur en mémoire
							NULL,NULL,NULL, // pas besoin du statut, de l'état, de l'heure
							NULL);			// de l'identité.
		}		

		// on libère la file, jusquau prochain tour.;
		MemFree(pDevIOLinkQueue);
		pDevIOLinkQueue = NULL ;
	}
}


VOID CastValue(USHORT usTypeIn, _DEVIO_VALUE sValueIn,
				USHORT usTypeOut, _PDEVIO_VALUE psValueOut)
{
	switch(usTypeIn)
	{
	case DEVIO_DATA_FLOAT :
		{
			switch(usTypeOut)
			{
			case DEVIO_DATA_DOUBLE :
			case DEVIO_DATA_PHYSICAL :
				// pas de problème
				psValueOut->d = (DOUBLE)sValueIn.f ;
				break;
			case DEVIO_DATA_FLOAT :
				psValueOut->f = sValueIn.f ;
				break;

			default:
				// convertion d'un "IN" réel en un OUT "non réel" => on affecte le ULONG et 
				// l'union fera le reste : l'union permet les cast implicites
				// (ex : si on a affecté un value.us et que l'on utilise le value.c, on retrouve bien le
				// poids faible du us dans le c...
				psValueOut->l = (LONG)sValueIn.f ;
				break;
			}
		}
		break;

	case DEVIO_DATA_DOUBLE :
	case DEVIO_DATA_PHYSICAL :
		{
			switch(usTypeOut)
			{
			case DEVIO_DATA_DOUBLE :
			case DEVIO_DATA_PHYSICAL :
					// pas de problème
				*psValueOut = sValueIn ;
					break;
			case DEVIO_DATA_FLOAT :
					psValueOut->f = (FLOAT)sValueIn.d ;
					break;

			default:
				// convertion d'un "IN" réel en un OUT "non réel" => on affecte le ULONG et 
				// l'union fera le reste : l'union permet les cast implicites
				// (ex : si on a affecté un value.us et que l'on utilise le value.c, on retrouve bien le
				// poids faible du us dans le c...
				psValueOut->l = (LONG)sValueIn.d ;
				break;
			}
		}
		break;
	default:
		// par défaut, même affectation de la structure : l'union permet les cast implicites
		// (ex : si on a affecté un value.us et que l'on utilise le value.c, on retrouve bien le
		// poids faible du us dans le c...
		*psValueOut = sValueIn ;
		break;
	}
}
/*********************************************************************/
//
//   FONCTION: DevIO	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
DEVIO_API USHORT DevIOSetOutputLink(_PDEVIO_PASSPORT psPassport,
					 PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					enum e_DEVIO_IOType usDevioObjectType,_DEVIO_VALUE sValue,
//					DOUBLE adTotalisateur[],
					_DEVIO_STATE usObjectState,
					_DEVIO_TIME  sTime)
{
USHORT usErreur;
_PDEVIO_IO_LINK_QUEUE pLinkQueue;	// file des données en attente de routage
_PDEVIO_PASSPORT psPassportLink;
_DEVIO_PASSPORT  sPassportBloc,sPassportOutput;
USHORT usCmpOutPut, usCmp;
BOOL bFind;

	// pour chaque sortie affectée à cette information, en routage
	for(usCmpOutPut = 0 ; 
		 usCmpOutPut < psPassport->sMem.psHeader->psOutputLink->usNumberOfOutput; 
		 usCmpOutPut++)
	{
		// on place cette informtion en file.
		// on mémorise le handle des informations de sortie vers lesquelles il faut router,
		// s'ils ne sont pas déja dans la file des routages à effectuer.
		pLinkQueue = DevIOGetLinkQueue();

		if(pLinkQueue)
		{
			// obtenir le passport de la sortie associée pour le routage
			usErreur = 
				DevIOGetPassport("",
					psPassport->sMem.psHeader->psOutputLink->asOutputLink[usCmpOutPut].hHandleOutput,
					&sPassportOutput) ;
	
			// on vérifie si la donnée de sortie (vers laquelle on route), est en bloc
			if(sPassportOutput.sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
			{
				// donnée en bloc, c'est donc le bloc qui est délaré en scrutation.
				// on réupère les information sur le bloc

				usErreur = DevIOGetPassport("",sPassportOutput.psBloc->sHeader.hHandle,
																&sPassportBloc) ;

				if(!usErreur)
				{
					// en réalité c'est le bloc qu'on positionne, 
					psPassportLink= &sPassportBloc ;
				}
			}
			else
			{
				// donnée unitaire, c'est elle seule qu'on scrute
				psPassportLink = &sPassportOutput ;
				usErreur = DEVIO_OK;
			}

			if(!usErreur)
			{
				// on met à jour la valeur de cette sortie, en mémoire.

				// on route :
				// des Entrées booléennes vers des Sorties Booléénnes => Value.b vers Value.b
				// des variables logiques vers des Sorties Booléénnes => Value.b vers Value.b
				// des entrées d'un type donné, vers des sorties d'un type donné (éventuellement différents)
				// des variables physiques vers des Sorties UCHAR...ULONG => Value.d vers Value.????
				//					 pour les variables physiques, il faut adapter le type..
				// => on convertit la valeur pour ajuster entre les types..
				CastValue(psPassport->sId.usObjectType,sValue,psPassportLink->sId.usObjectType,&sValue);
				
				usErreur = DevIOWrite2("",
					  psPassport->sMem.psHeader->psOutputLink->asOutputLink[usCmpOutPut].hHandleOutput,
								DEVIO_MEMORY,&sValue,
								NULL,NULL,NULL, // pas besoin du statut, de l'état, de l'heure
								NULL);			// de l'identité.


				if(!usErreur)
				{
					// on place dans la file le handle de la sortie à transmettre ou du bloc associé
					// s'il n'est pas déja dans la file
					bFind = FALSE ;

					for(usCmp = 0 ; usCmp < pLinkQueue->usNumberOfElements ; usCmp++)
					{
						if(pLinkQueue->asOutputHandle[usCmp] == psPassportLink->sId.hObjectHandle)
						{
							// déja prévu pour le routage..c'est un bloc..
							bFind = TRUE ;
						}
					}

					if(!bFind)
					{
						// on le place dans la file pour le prochain routage.
						pLinkQueue->asOutputHandle[pLinkQueue->usNumberOfElements] 
													= psPassportLink->sId.hObjectHandle;
						// un élément de plus
						pLinkQueue->usNumberOfElements++ ;
					}
				}
			}
		}
		else
		{
			// plus de mémoire !!
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIOOutputLinkInhibit(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle, BOOL bInhibit)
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
			if(bInhibit)
				sPassport.sMem.psHeader->ulClients |= DEVIO_LINK_OUTPUT_INHIBIT ;
			else
				sPassport.sMem.psHeader->ulClients &= ~DEVIO_LINK_OUTPUT_INHIBIT ;
		}
	}

return(usErreur);
}





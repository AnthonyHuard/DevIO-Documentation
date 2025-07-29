/******************************************************************************/
//
// NOM DU FICHIER: Queue.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion de queues (ou files)
//	
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    F.DECOUDU			03/02/2003
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <io.h>
#include <dos.h>
#include <stddef.h>
#include <Windows.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"


// Elément d'une liste
typedef	 struct s_DEVIO_LIST_ELT{
	ULONG					ulLength;     // Taille des données en octets
	PVOID					pvData;
	USHORT					usPriority;
	struct s_DEVIO_LIST_ELT	*psNextElt;
	struct s_DEVIO_LIST_ELT	*psPreviousElt;
}_DEVIO_LIST_ELT, *_PDEVIO_LIST_ELT ;

// Liste d'éléments
typedef	 struct s_DEVIO_LIST{
	ULONG				ulHandle;
	_DEVIO_LIST_TYPE	eType;
	USHORT				ulCounter;
	_PDEVIO_LIST_ELT	psFirstElt;
	_PDEVIO_LIST_ELT	psLastElt;
	struct s_DEVIO_LIST	*psNextList;
	struct s_DEVIO_LIST	*psPreviousList;
}_DEVIO_LIST, *_PDEVIO_LIST ;

// Liste de listes
typedef	 struct	  s_DEVIO_LIST_OF_LIST{			
	ULONG			ulCounter;    
    _PDEVIO_LIST	psFirstList;
	_PDEVIO_LIST	psLastList;
}_DEVIO_LIST_OF_LIST, *_PDEVIO_LIST_OF_LIST ;


_DEVIO_LIST_OF_LIST		G_sListOfList;
HANDLE					G_hListMutex;




 // Purge d'une liste (suppression de tous les éléments de la liste sans supprimer la liste)
USHORT DevIOListClear(_PDEVIO_LIST	psList)
{
	USHORT				usError = DEVIO_OK;
	_PDEVIO_LIST_ELT	psListElt;

	// Si la liste existe
	if (psList)
	{
		// Si laliste n'est pas vide
		if (psList->ulCounter)
		{
			// Il faut libérer tous les élément de la liste
			while (psList->psFirstElt)
			{
				psListElt = psList->psFirstElt;

				// Libération de la zone data de l'élément de liste
				DevIOMemFree((PCHAR)psListElt->pvData);

				// Rechaînage du premier élément (que dans un sens, ç'est suffisant)
				psList->psFirstElt = psListElt->psNextElt;

				// Libération de l'élément de liste
				DevIOMemFree((PCHAR)psListElt);
			}
			psList->psLastElt = NULL;
		}
		// La liste est maintenant vide
		psList->ulCounter = 0;
	}

	return(usError);
}


// Recherche d'une liste avec son handle
USHORT DevIOListSearch(ULONG	ulHandle, _PDEVIO_LIST	*ppsList)
{
	USHORT			usError = DEVIO_OK;
	_PDEVIO_LIST	psList;

	*ppsList = NULL;

	// S'il y a au moins une liste
	if (G_sListOfList.ulCounter)
	{
		// Recherche de la liste
		psList = G_sListOfList.psFirstList;
		while(psList->ulHandle != ulHandle)
		{
			psList = psList->psNextList;
			if(!psList)
			{
				break;
			}
		}

		// Si la liste est trouvée, on retourne sont adresse
		if(psList)
		{
			*ppsList = psList;
		}
		else
		{
			usError = DEVIO_NOT_FOUND;
		}

	} 
	else
	{
		usError = DEVIO_NOT_FOUND;
	}

	return(usError);
}

// Création d'une nouvelle liste
DEVIO_KIT USHORT DevIOListAlloc(PULONG	pulHandle, _DEVIO_LIST_TYPE eType)
{
	USHORT			usError = DEVIO_OK;
	_PDEVIO_LIST	psNewList;
	_PDEVIO_LIST	psList;

	*pulHandle = 0;

	// Si le mutex de protection n'est pas créé, on le fait
	if(!G_hListMutex)
	{
		/* creation du semaphore de protection de la table de configuration */
		G_hListMutex = CreateMutex(NULL, FALSE,"DEVIO_LIST_MUTEX");
	}

	if(G_hListMutex)
	{
		/* reservation du semaphore de protection */
		if (WaitForSingleObject(G_hListMutex,INFINITE) != WAIT_FAILED)
		{
			// Le type demandé doit être connu
			if ((eType > 0) && (eType < DEVIO_MAX_LIST_TYPE))
			{
				// Allocation pour une nouvelle liste
				psNewList = (_PDEVIO_LIST)DevIOMemAlloc(sizeof(_DEVIO_LIST));

				if (psNewList)
				{
					// Init de la nouvelle liste (elle est encore vide)
					memset(psNewList, 0, sizeof(_DEVIO_LIST));
					psNewList->eType   = eType;

					// S'il n'y a pas encore de liste
					if(G_sListOfList.ulCounter == 0)
					{
						// La nouvelle liste a le premier handle
						psNewList->ulHandle = 1;

						// Mise à jour des pointeurs sur les listes
						G_sListOfList.psFirstList = psNewList;
						G_sListOfList.psLastList  = psNewList;
					}
					else // Il exite au moins une liste
					{
						// Si la première liste a un handle supérieur à 1
						if (G_sListOfList.psFirstList->ulHandle > 1)
						{
							// La nouvelle liste a le premier handle
							psNewList->ulHandle = 1;

							// La nouvelle liste est insérée en tête
							psNewList->psNextList = G_sListOfList.psFirstList;
							G_sListOfList.psFirstList->psPreviousList = psNewList;
							G_sListOfList.psFirstList = psNewList;
						}
						else
						{
							// Recherche de l'emplacement pour insérer la nouvelle liste
							// (les listes sont chaînées par handle croissant)
							psList = G_sListOfList.psFirstList;
							while (psList->psNextList) 
							{
								// S'il y a un emplacement de libre (saut du handle)
								if ((psList->ulHandle + 1) < psList->psNextList->ulHandle)
								{
									// On a fini la recherche
									break;
								}
								else
								{
									// On passe à la liste suivante
									psList = psList->psNextList;
								}
							}

							// La nouvelle liste a le handle qui suit
							psNewList->ulHandle       = psList->ulHandle + 1;

							// La nouvelle liste est insérée juste après la liste trouvée
							psNewList->psPreviousList = psList;
							psNewList->psNextList     = psList->psNextList;
							psList->psNextList        = psNewList;
							if(psNewList->psNextList)
							{
								psNewList->psNextList->psPreviousList = psNewList;
							}
							else
							{
								G_sListOfList.psLastList = psNewList;
							}

						}
					}

					// Mise à jour du compteur de liste
					G_sListOfList.ulCounter++;

					*pulHandle = psNewList->ulHandle;
				}
				else // Erreur d'allocation pour la liste à créer
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
			}
			else  // Type de liste inconnu
			{
				usError = DEVIO_BAD_PARAMETERS;
			}

			// Relache du MUTEX
			ReleaseMutex(G_hListMutex);
		}
		else // Problème à la prise du MUTEX
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else // Erreur de création du MUTEX
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

	return(usError);
}



// Libération d'une liste
DEVIO_KIT USHORT DevIOListFree(ULONG	ulHandle)
{
	USHORT				usError;
	_PDEVIO_LIST		psList;

	// Si le mutex de protection n'est pas créé, on le fait
	if(!G_hListMutex)
	{
		/* creation du semaphore de protection de la table de configuration */
		G_hListMutex = CreateMutex(NULL, FALSE,"DEVIO_LIST_MUTEX");
	}

	if(G_hListMutex)
	{
		/* reservation du semaphore de protection */
		if (WaitForSingleObject(G_hListMutex,INFINITE) != WAIT_FAILED)
		{
			// Recherche de la liste
			usError = DevIOListSearch (ulHandle, &psList);

			// Si la liste est trouvée
			if (usError == DEVIO_OK)
			{
				// Il faut purger la liste (libérer tous les élément de la liste)
				DevIOListClear (psList);

				//
				// Rechaînage des listes
				//

				// Si la liste est la première
				if(psList == G_sListOfList.psFirstList)
				{
					// La liste suivante devient le première
					G_sListOfList.psFirstList = psList->psNextList;
					if(G_sListOfList.psFirstList)
						G_sListOfList.psFirstList->psPreviousList = NULL;
				}
				else // la liste n'est pas le première
				{
					// Rechaînage de la précédante (pour sa suivante)
					psList->psPreviousList->psNextList = psList->psNextList;
				}

				// Si la liste est la dernière
				if(psList == G_sListOfList.psLastList)
				{
					// La liste précédante devient le dernière
					G_sListOfList.psLastList = psList->psPreviousList;
					if(G_sListOfList.psLastList)
						G_sListOfList.psLastList->psNextList = NULL;
				}
				else // la liste n'est pas le dernière
				{
					// Rechaînage de la suivante (pour sa précédante)
					psList->psNextList->psPreviousList = psList->psPreviousList;
				}

				// Libération de la liste
				DevIOMemFree((PCHAR)psList);

				// Une liste en moins
				G_sListOfList.ulCounter--;
			}
			// Relache du MUTEX
			ReleaseMutex(G_hListMutex);
		}
		else // Problème à la prise du MUTEX
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else // Erreur de création du MUTEX
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

	return(usError);
}


// Insertion d'un élément dans une liste
DEVIO_KIT USHORT DevIOListSet(ULONG ulHandle, USHORT usPriority, ULONG ulLength, PVOID pvData)
{
	USHORT				usError = DEVIO_OK;
	_PDEVIO_LIST		psList;
	_PDEVIO_LIST_ELT	psListElt;

	// Si le mutex de protection n'est pas créé, on le fait
	if(!G_hListMutex)
	{
		/* creation du semaphore de protection de la table de configuration */
		G_hListMutex = CreateMutex(NULL, FALSE,"DEVIO_LIST_MUTEX");
	}

	if(G_hListMutex)
	{
		/* reservation du semaphore de protection */
		if (WaitForSingleObject(G_hListMutex,INFINITE) != WAIT_FAILED)
		{
			// Recherche de la liste qui doit avoir été créée par DevIOListAlloc()
			usError = DevIOListSearch (ulHandle, &psList);

			// Si la liste est trouvée
			if (usError == DEVIO_OK)
			{
				// Allocation d'un nouvel élément de liste
				psListElt = (_PDEVIO_LIST_ELT)DevIOMemAlloc(sizeof(_DEVIO_LIST_ELT));

				if (psListElt)
				{
					// Allocation de la zone des données
					psListElt->pvData = (PVOID)DevIOMemAlloc(ulLength);

					if(psListElt->pvData)
					{
						// Mémorisation des données, de la longueur et de la priorité
						memcpy(psListElt->pvData, pvData, ulLength);
						psListElt->ulLength = ulLength;
						psListElt->usPriority = usPriority;

						// On insère l'élément en fin de liste (quelque soit le type)
						psListElt->psNextElt		 = NULL;
						if(psList->ulCounter)
						{
							// La liste n'est pas vide (il y a un dernier élément)

							// Mise à jour du chaînage
							psListElt->psPreviousElt     = psList->psLastElt;
							psList->psLastElt->psNextElt = psListElt;
							psList->psLastElt            = psListElt;
						}
						else // La liste est vide
						{
							psListElt->psPreviousElt     = NULL;
							psList->psFirstElt           = psListElt;
							psList->psLastElt            = psListElt;

						}

						// La liste comporte un élément en plus
						psList->ulCounter++;
					}
					else // Erreur d'allocation de la zone des données
					{
						usError = DEVIO_SYSTEM_ERROR;

						// Libération de l'élément de liste
						DevIOMemFree((PCHAR)psListElt);
					}
				}
				else // Erreur d'allocation de l'élément de liste
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
			}
			// Relache du MUTEX
			ReleaseMutex(G_hListMutex);
		}
		else // Problème à la prise du MUTEX
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else // Erreur de création du MUTEX
	{
		usError = DEVIO_SYSTEM_ERROR;
	}


	return(usError);
}
//ajout JR VISU d'un élément dans une liste
DEVIO_KIT USHORT DevIOListGetButNotExtract(ULONG ulHandle, PUSHORT pusPriority, PULONG pulLength, PVOID pvData)
{
	USHORT				usError = DEVIO_OK;
	_PDEVIO_LIST		psList;
	_PDEVIO_LIST_ELT	psListElt, psListEltPrio;

	// Si le mutex de protection n'est pas créé, on le fait
	if(!G_hListMutex)
	{
		/* creation du semaphore de protection de la table de configuration */
		G_hListMutex = CreateMutex(NULL, FALSE,"DEVIO_LIST_MUTEX");
	}

	if(G_hListMutex)
	{
		/* reservation du semaphore de protection */
		if (WaitForSingleObject(G_hListMutex,INFINITE) != WAIT_FAILED)
		{
			// Recherche de la liste qui doit avoir été créée par DevIOListAlloc()
			usError = DevIOListSearch (ulHandle, &psList);

			// Si la liste est trouvée
			if (usError == DEVIO_OK)
			{
				// Si la liste n'est pas vide
				if(psList->ulCounter)
				{
					// Suivant le type de liste
					switch(psList->eType)
					{
						case DEVIO_LIST_FIFO:
							// Dans le cas d'une FIFO, on dépile en tête de liste
							psListElt = psList->psFirstElt;
							break;
						case DEVIO_LIST_LIFO:
							// Dans le cas d'une FIFO, on dépile en fin de liste
							psListElt = psList->psLastElt;
							break;
						case DEVIO_LIST_PRIO:
							// Dans le cas d'une PRIO, on dépile la première requête 
							// de plus haute priorité (en commençant par la tête de liste)
							psListEltPrio = psList->psFirstElt;
							psListElt     = psList->psFirstElt;
							while(psListElt->psNextElt)
							{
								if(psListElt->psNextElt->usPriority > psListEltPrio->usPriority)
								{
									psListEltPrio = psListElt->psNextElt;
								}
								psListElt = psListElt->psNextElt;
							}
							psListElt = psListEltPrio;
							break;
					}

					// On retourne la priorité
					*pusPriority = psListElt->usPriority;

					// On retourne le maximum de données possible
					memcpy(pvData, psListElt->pvData, min(*pulLength, psListElt->ulLength));

					// On regarde si la taille du buffer passée en paramètre est suffisante
					if(*pulLength >= psListElt->ulLength)
					{
						// Le buffer est assez grand pour recevoir les données empilées

						// On retourne la taille prise par les données
						*pulLength = psListElt->ulLength;

						//
						//JR: Pas de mise à jour de la liste on laisse
						//    l'élément dans la liste
					}
					else // Le buffer est trop petit
					{
						// On retourne la taille minimum que doit avoir le buffer
						*pulLength = psListElt->ulLength;

						usError = DEVIO_TOO_SMALL;
					}
				}
				else // La liste est vide
				{
					usError = DEVIO_NO_DATA;
				}
			}
			// Relache du MUTEX
			ReleaseMutex(G_hListMutex);
		}
		else // Problème à la prise du MUTEX
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else // Erreur de création du MUTEX
	{
		usError = DEVIO_SYSTEM_ERROR;
	}


	return(usError);
}

// Retrait d'un élément dans une liste
DEVIO_KIT USHORT DevIOListGet(ULONG ulHandle, PUSHORT pusPriority, PULONG pulLength, PVOID pvData)
{
	USHORT				usError = DEVIO_OK;
	_PDEVIO_LIST		psList;
	_PDEVIO_LIST_ELT	psListElt, psListEltPrio;

	// Si le mutex de protection n'est pas créé, on le fait
	if(!G_hListMutex)
	{
		/* creation du semaphore de protection de la table de configuration */
		G_hListMutex = CreateMutex(NULL, FALSE,"DEVIO_LIST_MUTEX");
	}

	if(G_hListMutex)
	{
		/* reservation du semaphore de protection */
		if (WaitForSingleObject(G_hListMutex,INFINITE) != WAIT_FAILED)
		{
			// Recherche de la liste qui doit avoir été créée par DevIOListAlloc()
			usError = DevIOListSearch (ulHandle, &psList);

			// Si la liste est trouvée
			if (usError == DEVIO_OK)
			{
				// Si la liste n'est pas vide
				if(psList->ulCounter)
				{
					// Suivant le type de liste
					switch(psList->eType)
					{
						case DEVIO_LIST_FIFO:
							// Dans le cas d'une FIFO, on dépile en tête de liste
							psListElt = psList->psFirstElt;
							break;
						case DEVIO_LIST_LIFO:
							// Dans le cas d'une FIFO, on dépile en fin de liste
							psListElt = psList->psLastElt;
							break;
						case DEVIO_LIST_PRIO:
							// Dans le cas d'une PRIO, on dépile la première requête 
							// de plus haute priorité (en commençant par la tête de liste)
							psListEltPrio = psList->psFirstElt;
							psListElt     = psList->psFirstElt;
							while(psListElt->psNextElt)
							{
								if(psListElt->psNextElt->usPriority > psListEltPrio->usPriority)
								{
									psListEltPrio = psListElt->psNextElt;
								}
								psListElt = psListElt->psNextElt;
							}
							psListElt = psListEltPrio;
							break;
					}

					// On retourne la priorité
					*pusPriority = psListElt->usPriority;

					// On retourne le maximum de données possible
					memcpy(pvData, psListElt->pvData, min(*pulLength, psListElt->ulLength));

					// On regarde si la taille du buffer passée en paramètre est suffisante
					if(*pulLength >= psListElt->ulLength)
					{
						// Le buffer est assez grand pour recevoir les données empilées

						// On retourne la taille prise par les données
						*pulLength = psListElt->ulLength;

						//
						// Mise à jour de la liste
						//

						// Libération de la zone des données
						DevIOMemFree((PCHAR)psListElt->pvData);

						// Si l'élément de liste est le premier
						if(psListElt == psList->psFirstElt)
						{
							// L'élément suivant devient le premier
							psList->psFirstElt = psListElt->psNextElt;
							if(psList->psFirstElt)
								psList->psFirstElt->psPreviousElt = NULL;
						}
						else // l'élément n'est pas le premier
						{
							// Rechaînage du précédant (pour son suivant)
							psListElt->psPreviousElt->psNextElt = psListElt->psNextElt;
						}

						// Si l'élément de liste est le dernier
						if(psListElt == psList->psLastElt)
						{
							// L'élément précédant devient le dernier
							psList->psLastElt = psListElt->psPreviousElt;
							if(psList->psLastElt)
								psList->psLastElt->psNextElt = NULL;
						}
						else // l'élément n'est pas le dernier
						{
							// Rechaînage du suivant (pour son précédant)
							psListElt->psNextElt->psPreviousElt = psListElt->psPreviousElt;
						}

						// Libération de l'élément de liste
						DevIOMemFree((PCHAR)psListElt);

						// La liste comprend un élément de moins
						psList->ulCounter--;
					}
					else // Le buffer est trop petit
					{
						// On retourne la taille minimum que doit avoir le buffer
						*pulLength = psListElt->ulLength;

						usError = DEVIO_TOO_SMALL;
					}
				}
				else // La liste est vide
				{
					usError = DEVIO_NO_DATA;
				}
			}
			// Relache du MUTEX
			ReleaseMutex(G_hListMutex);
		}
		else // Problème à la prise du MUTEX
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}
	else // Erreur de création du MUTEX
	{
		usError = DEVIO_SYSTEM_ERROR;
	}


	return(usError);
}


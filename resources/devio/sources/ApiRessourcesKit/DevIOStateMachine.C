/***E0***********************************************************************
 *																			*
 *  TECHNILOG                                                               *
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du fichier 			   : DevIoStatemachine.C					*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 02/09/2004								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description :	Moteur d'automate.                                      *
 *																			*
 *																			*
 ****E3**********************************************************************
 /****************************************************************************
 *							 Liste des Includes 							*
 ****************************************************************************/
#define _DEVIO_KIT_

#include <Windows.h>

#include <stdio.h>
#include <string.h>

#include "DevIO.h"
#include "DevIOKit.h"


/****************************************************************************
 *							 Liste des Declarations globales				*
 ****************************************************************************/

/****************************************************************************
 *							 Code des fonctions 							*
 ****************************************************************************/

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: Automate										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Moteur d'automate.                                      *
 *					Les fonctions d'action doivent retourner :              *
 *					  DEVIO_STATEMACHINE_OK		: Pour sortir normallement du moteur.	*
 *					  DEVIO_STATEMACHINE_INHIBIT : Pour inhiber la transition et rester	*
 *									  dans l'état courant   .               *
 *																			*
 *					Lorsqu'une transition (couple état/événement) est       *
 *					interdite, la table de transitions doit faire appel a	*
 *					l'action predefinie AutoErr() qui retourne DEVIO_STATEMACHINE_ERROR    *              .
 *					Lorsqu'un événement ne génére qu'une transition de      *
 *					l'automate sans traitement particulier, la table de     *
 *					transitions doit faire appel a l'action predefinie      *
 *					AutoNull() qui retourne DEVIO_STATEMACHINE_OK.						*
 *					Une fonction d'action peut enfin retourner un événement *
 *					interne de l'automate provoquant l'enchainement des     *
 *					actions.												*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *		DEVIO_STATEMACHINE_ERRORTRANS	: Transition erronée.								*
 *		DEVIO_STATEMACHINE_OK		: Retour normal.									*
 *		DEVIO_STATEMACHINE_ERROR		: Transition interdite. 							*
 *		DEVIO_STATEMACHINE_INHIBIT	: Transition inhibée.								*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pdescDesc : Descripteur d'automate. (in)                              *
 *	  iEvt		: événement a déclencher. (in)								*
 *																			*
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT  INT DevIOStateMachineRun(
					PDEVIO_STATEMACHINE_HANDLE pdescDesc,INT iEvt)
	{
	PDEVIO_STATEMACHINE_TRANSITIONS	ptransTmp;
	int 	iRc;
	CHAR	achCascade[256];

	//Si la transition est possible.
	if(    (pdescDesc->iCurrentState < pdescDesc->iNbStates)
		&& (iEvt					 < pdescDesc->iNbEvts  ))
		{
		//Tant que les événements s'enchainent.
		while(iEvt >= 0)
			{
            if(pdescDesc->pfnDbgEvt != NULL)
                {// Affichage de l'événement traité
                pdescDesc->pfnDbgEvt(pdescDesc->pcName,   
									(PCHAR)pdescDesc->ppszEtat[pdescDesc->iCurrentState],
									(PCHAR)pdescDesc->ppszEvt[iEvt],
									pdescDesc->pvCtx);
                }

			// Memoriser l'état courant pour un retour éventuel.
			pdescDesc->iOldState = pdescDesc->iCurrentState;


			ptransTmp  =  pdescDesc->pTransTab;
			ptransTmp += (pdescDesc->iNbEvts*pdescDesc->iCurrentState);
            ptransTmp += iEvt;

			// Mémoriser le nouvel état et appeler l'action associée
			pdescDesc->iCurrentState = ptransTmp->iNextState;

			iEvt = ptransTmp->pactAction(pdescDesc->pvCtx);

			//Si transition interdite ou inhibée.
			if(iEvt == DEVIO_STATEMACHINE_ERROR)
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_ERROR");
                }
			else if(iEvt == DEVIO_STATEMACHINE_INHIBIT) 
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_INHIBIT");
                }
			else if(iEvt == DEVIO_STATEMACHINE_TRANSITION) 
				{
				//Restaurer l'ancien état.
				pdescDesc->iCurrentState = pdescDesc->iOldState;
				strcpy(achCascade,"EVT_TRANSITION_ERROR");
                }
			else if((iEvt == DEVIO_STATEMACHINE_OK) )
				{
					strcpy(achCascade,"<>");
				}
			else if(pdescDesc->pfnDbgEtat != NULL)
				{
					strcpy(achCascade,pdescDesc->ppszEvt[iEvt]);
				}

            if(pdescDesc->pfnDbgEtat != NULL)
                {// Affichage de l'état final:
                    pdescDesc->pfnDbgEtat(pdescDesc->pcName,   
                        (PCHAR)pdescDesc->ppszEtat[pdescDesc->iCurrentState],
						achCascade,
                        pdescDesc->pvCtx);
                }
            }


		//Retourner le code retour de la fonction d'action.
		iRc = iEvt;
		}
	else
		{
            if(pdescDesc->pfnDbgEvt != NULL)
                {// Affichage de l'événement traité
                pdescDesc->pfnDbgEvt(pdescDesc->pcName,   
									"State Error ??",
									"Event Error ??",
									pdescDesc->pvCtx);
                }

		//Signaler événement illicite.
		iRc = DEVIO_STATEMACHINE_TRANSITION;
		}

	return	iRc;
	}

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoErr										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Action prédéfinie permettant la signalisation des		*
 *					transitions erronées.									*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_ERROR															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx : Contexte de l'automate (peut valoir NULL).(in)                *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT INT DevIOActionError(PVOID pvCtx)
	{
	//Retourner DEVIO_STATEMACHINE_ERROR.
    pvCtx = pvCtx;
	return(DEVIO_STATEMACHINE_ERROR);
	}



/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoNull										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Action predefinie permettant de simples transitions 	*
 *					sans traitement.										*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx : Contexte de l'automate (peut valoir NULL).(in)                *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT DevIOActionNull(PVOID pvCtx)
	{
	//Retourner DEVIO_STATEMACHINE_OK.
    pvCtx = pvCtx;
	return(DEVIO_STATEMACHINE_OK);
	}


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: Ctx											*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Fonction d'initalisation d'un descripteur d'automate.  *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pvCtx 	 : Adresse contexte automate  (in) 							*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT	VOID DevIOStateMachineCtx(PDEVIO_STATEMACHINE_HANDLE pdescDesc,
                	  PDEVIO_STATEMACHINE_TRANSITIONS	pTransTab,
		              PCHAR     pcName,
                	  PVOID     pvCtx)
    {
    // Mettre a jour le descripteur de l'automate                            
    pdescDesc->pcName		  = pcName;
    pdescDesc->pvCtx 	      = pvCtx;
    pdescDesc->pTransTab 	  = pTransTab;
    }


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoInit										*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Fonction d'initalisation d'un descripteur d'automate.  *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   DEVIO_STATEMACHINE_OK 															*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *	  pTransTab  : Adresse table de transitions.(in)						*
 *	  iNbStates  : Nombre d'états.(in)                                      *
 *	  iNbEvts	 : Nombre d'événements. (in)                                *
 *	  pcName	 : Nom automate. (in)										*
 *	  iInitState : état initial. (in)										*
 *	  pvCtx 	 : Adresse contexte automate (peut être NULL). (in) 		*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT	VOID DevIOStateMachineSetup(PDEVIO_STATEMACHINE_HANDLE pdescDesc,
                	  PDEVIO_STATEMACHINE_TRANSITIONS	pTransTab,
		              int	    iNbStates,
                	  int	    iNbEvts,
		              PCHAR     pcName,
                	  int	    iInitState,
                	  PVOID     pvCtx)
    {
    // Mettre a jour le descripteur de l'automate                            
    pdescDesc->iCurrentState  = iInitState;
    pdescDesc->iOldState 	  = iInitState;
    pdescDesc->iNbStates 	  = iNbStates;
    pdescDesc->iNbEvts		  = iNbEvts;
    pdescDesc->pcName		  = pcName;
    pdescDesc->pvCtx 	      = pvCtx;
    pdescDesc->pTransTab 	  = pTransTab;
    pdescDesc->pfnDbgEvt      = NULL;
    pdescDesc->pfnDbgEtat     = NULL;
    }

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoDbgOn                                     *
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Initialisation du mode debug de l'automate             *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   VOID : cette fonction ne retourne pas de valeur                      *
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *     pdescDesc   : Descripteur de l'automate  (in)                        *
 *     ppszEtat    : Tableau de chaine d'affichage  (in)                    *
 *     ppszEvt     : Tableau de chaine d'affichage  (in)                    *
 *     pfnDbgEvt   : Fonction de débug des événements (in)                  *
 *     pfnDbgEtat  : Fonction de débug des états (in)                       *
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT	VOID DevIOStateMachineDebugOn(PDEVIO_STATEMACHINE_HANDLE    pdescDesc,
                           PSZ          *ppszEtat,  
                           PSZ          *ppszEvt,  
                           DEVIOCALLBACKSTATEMACHINEBEGINDBG   pfnDbgEvt,
                           DEVIOCALLBACKSTATEMACHINEENDDBG   pfnDbgEtat)

    {
    pdescDesc->ppszEtat  = ppszEtat; 
    pdescDesc->ppszEvt   = ppszEvt;  
    pdescDesc->pfnDbgEvt = pfnDbgEvt ;
    pdescDesc->pfnDbgEtat= pfnDbgEtat;
    }
                          

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APILNK / LNK									*
 *	 Nom Fonction			: AutoDbgOff                                    *
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  :  Arrêt du mode debug de l'automate                      *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	   VOID : cette fonction ne retourne pas de valeur                      *
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *     pdescDesc   : Descripteur de l'automate  (in)                        *
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT	void DevIOStateMachineDebugOff(PDEVIO_STATEMACHINE_HANDLE pdescDesc)
    {
    pdescDesc->pfnDbgEvt = NULL;
    pdescDesc->pfnDbgEtat= NULL;
    }
                          


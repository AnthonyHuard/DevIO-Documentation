/***E0***********************************************************************
 *																			*
 *  TECHNILOG                                                               *
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du fichier 			   : DEVIOTIMER.C 							*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 02/09/2004								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description :	Gestion des timers sous Windows                   *
 *																			*
 *																			*
 ****E5**********************************************************************

/****************************************************************************
 *							 Liste des Includes 							*
 ****************************************************************************/
#define _DEVIO_KIT_

#include <Windows.h>

#include <stdio.h>
#include <string.h>
// pour ftime()
#include <sys/types.h>
#include <sys/timeb.h>

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOCreateThread.h"

#define MAX_TIMER	4096

/****************************************************************************
 *							 Liste des Declarations globales				*
 ****************************************************************************/
struct s_Timer
    {
    BOOL                bUsed;					// Timer lancé.(pour pallier bug NT).
    BOOL                bStarted;				// Timer lancé.(pour pallier bug NT).
    BOOL                bPeriodique;			// Time périodique si TRUE.
	ULONG				ulDelai;				// Délai.
	ULONG				ulWarningDelai;			// Delai d'avertissement expiration
	ULONG				ulCount;				// Temps passé.
    PDEVIOCALLBACKTIMER	pHandler;				// Fonction "allouée".
	PDEVIOCALLBACKTIMER pWarningHandler;		// Fonction "allouée" d'avertissement d'expiration
    PVOID				pvCtxt;					// Contexte du timer.   
	ULONG				ulStartId;				// Id du start
	BOOL				useCallback2;			// Utiliser la 2ème call                 //
	BOOL				useWarningCallBack;		 
	BOOL				WarningAllReadyDo;

    }TabTimer[MAX_TIMER];						// Ensemble des timers gérés:

BOOL				bTimerInit = FALSE;			// Timer système initialisé
USHORT				usNbreTimers = 0;			// Nombre de timers alloués
CRITICAL_SECTION    csTimer;					// Proctection contre les accès multiples
UINT				uTimerID;					// ID système du timer
BOOL				protectedCallback = FALSE;	// Indique que les callbacks sont appelées avec csTimer locké
BOOL				bAllowNullDelay = FALSE;	// Indique que les timers peuvent démarrer avec un délai = 0

/****************************************************************************
 *							 Code des fonctions 							*
 ****************************************************************************/
/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APIRIC                                        *
 *	 Nom Fonction			: HandlerTimer           		    	    	*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description  : Handler appelé sur expiration du délai.                 *
 *                                                                          *
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *      UINT : Prototype Windows NT                                         *
 *																			*
 *	 paramètres d'appel :                                                   *
 *																			*
 *	    prototype imposé par Windows NT                                     *
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
DWORD dwTick1, dwTick2;

VOID    CALLBACK    HandlerTimer(UINT    idTimer,
                                 UINT    uiReserved,
                                 DWORD   dwUnused,
                                 DWORD   dwReserved1,
                                 DWORD   dwReserved2)
{
	__try
	{
		USHORT  usIdxTimer;
		ULONG	ulDelta;

		// Mesure du temps passé depuis le dernier passage
		dwTick2 = GetTickCount();
		ulDelta = (ULONG)(dwTick2 - dwTick1); // C'est un temps en millisecondes

		EnterCriticalSection( &csTimer );

		// Pour chacun des timers
		for ( usIdxTimer = 0; usIdxTimer < MAX_TIMER; usIdxTimer++ )
		{
			if ( TabTimer[usIdxTimer].bUsed )
			{
				if ( TabTimer[usIdxTimer].bStarted && (TabTimer[usIdxTimer].ulDelai != 0L || bAllowNullDelay) )
				{
					// Incrémentation du temps passé pour le timer depuis son démarrage
					TabTimer[usIdxTimer].ulCount += ulDelta;
					// Si le timer doit presque "claquer" 	
					if(	(TabTimer[usIdxTimer].ulCount >= TabTimer[usIdxTimer].ulWarningDelai) && 
						TabTimer[usIdxTimer].useWarningCallBack  &&
						!TabTimer[usIdxTimer].WarningAllReadyDo	)
					{
							// Appel de la fonction allouée par l'utilisateur:
						if(TabTimer[usIdxTimer].pWarningHandler != NULL)
						{
							PDEVIOCALLBACKTIMER	pHandler		= TabTimer[usIdxTimer].pWarningHandler;
							PVOID				pvCtxt			= TabTimer[usIdxTimer].pvCtxt;
							ULONG				ulStartId		= TabTimer[usIdxTimer].ulStartId;
							BOOL				useCallback2	= TabTimer[usIdxTimer].useCallback2;

							if ( !protectedCallback ) LeaveCriticalSection( &csTimer );

							if ( useCallback2 )
							{
								PDEVIOCALLBACKTIMER2 pHandler2 = (PDEVIOCALLBACKTIMER2) pHandler;
								pHandler2(usIdxTimer, pvCtxt, ulStartId);
							}
							else
							{
								pHandler(usIdxTimer, pvCtxt);
							}
							TabTimer[usIdxTimer].WarningAllReadyDo = TRUE;
							if ( !protectedCallback ) EnterCriticalSection( &csTimer );
						}
						
					}
					// Si le timer doit "claquer" 	
					if(TabTimer[usIdxTimer].ulCount >= TabTimer[usIdxTimer].ulDelai)
					{
						// S'il n'est pas périodique
						if(TabTimer[usIdxTimer].bPeriodique == FALSE)   
						{
							// On l'arrête
							TabTimer[usIdxTimer].bStarted = FALSE;
							TabTimer[usIdxTimer].ulDelai = 0L;
							TabTimer[usIdxTimer].ulWarningDelai = 0L;
						}

						// Le compteur est remis à 0
						TabTimer[usIdxTimer].ulCount = 0L;
						TabTimer[usIdxTimer].WarningAllReadyDo = FALSE;

						// Appel de la fonction allouée par l'utilisateur:
						if(TabTimer[usIdxTimer].pHandler != NULL)
						{
							PDEVIOCALLBACKTIMER	pHandler		= TabTimer[usIdxTimer].pHandler;
							PVOID				pvCtxt			= TabTimer[usIdxTimer].pvCtxt;
							ULONG				ulStartId		= TabTimer[usIdxTimer].ulStartId;
							BOOL				useCallback2	= TabTimer[usIdxTimer].useCallback2;

							if ( !protectedCallback ) LeaveCriticalSection( &csTimer );

							if ( useCallback2 )
							{
								PDEVIOCALLBACKTIMER2 pHandler2 = (PDEVIOCALLBACKTIMER2) pHandler;
								pHandler2(usIdxTimer, pvCtxt, ulStartId);
							}
							else
							{
								pHandler(usIdxTimer, pvCtxt);
							}

							if ( !protectedCallback ) EnterCriticalSection( &csTimer );
						}
					}
					
				}
			
			}
		}

		LeaveCriticalSection( &csTimer );

		dwTick1 = dwTick2;
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : DevIOTimerInit                                *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction initialise le timer système              *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerInit(BOOL bProtectedCallback)
    {
	bTimerInit = TRUE;
	bAllowNullDelay = TRUE;

	protectedCallback = bProtectedCallback;

	InitializeCriticalSection( &csTimer );

	// Définition de la résolution la plus petite pour les timer WINDOWS qui seront utilisés
	// (on en utilisera qu'un)
	timeBeginPeriod(10L); 

	// On lance le timer WINDOWS (un seul)
	dwTick1 = GetTickCount();
    uTimerID = timeSetEvent(100L, /* delai */
							10L,  /* résolution */
							(LPTIMECALLBACK)HandlerTimer,
							0,    /* non utilisé */
							TIME_PERIODIC | TIME_KILL_SYNCHRONOUS);

	return DEVIO_OK;
	}


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : DevIOTimerUninit                              *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction desinitialise le timer système           *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerUninit()
    {
	bTimerInit = FALSE;

	timeKillEvent( uTimerID );

	DeleteCriticalSection( &csTimer );

	return DEVIO_OK;
	}


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : AllocTimer                                    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction effectue l'allocation d'un timer logiciel*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *    DEVIO_BAD_PARAMETERS     : Le timer n'a pu être alloué                 *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    pHdlTimer   : Adresse du handler  (in)                                *
 *    pusIdxTimer : Index du timer alloué (in)                              *
 *    usResolution: Résolution du timer (in)                                *
 *    pvCtxt      : Contexte du timer (in)                                  *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerAllocImpl(	PDEVIOCALLBACKTIMER	pHdlTimer,
										PUSHORT				pusIdxTimer, 
										PVOID				pvCtxt,
										BOOL				useCallback2 )
    {
    USHORT		usErreur = DEVIO_BAD_PARAMETERS;

 	if ( !bTimerInit )
	{
		// Cas des anciennes appli qui n'appellent pas DevIOTimerInit explicitement.
		// Attention, dans ce cas, DevIOTimerAlloc ne doit pas être appelé
		// simultanement par plusieurs threads.
		DevIOTimerInit(FALSE);
	}

    EnterCriticalSection( &csTimer );

    if ( usNbreTimers < MAX_TIMER )
        {
        usErreur = DEVIO_OK;
            
		usNbreTimers++;

		// Référence du timer alloué:
		for ( *pusIdxTimer = 0; *pusIdxTimer < MAX_TIMER; (*pusIdxTimer)++ )
			{
			if ( !TabTimer[*pusIdxTimer].bUsed ) break;
			}

        // Mémorisation de l'adresse du handler:
        TabTimer[*pusIdxTimer].bUsed		= TRUE;
		TabTimer[*pusIdxTimer].bStarted		= FALSE;
        TabTimer[*pusIdxTimer].pHandler		= pHdlTimer;
        TabTimer[*pusIdxTimer].pvCtxt		= pvCtxt;
		TabTimer[*pusIdxTimer].ulStartId	= 0;
		TabTimer[*pusIdxTimer].useCallback2	= useCallback2;
		TabTimer[*pusIdxTimer].useWarningCallBack = FALSE;
		TabTimer[*pusIdxTimer].WarningAllReadyDo = FALSE;
        }

	LeaveCriticalSection( &csTimer );

    return usErreur;
    }                   

DEVIO_KIT USHORT DevIOTimerAlloc(	PDEVIOCALLBACKTIMER	pHdlTimer,
									PUSHORT				pusIdxTimer, 
									USHORT				usUnused,
									PVOID				pvCtxt )
    {
	return DevIOTimerAllocImpl(pHdlTimer, pusIdxTimer, pvCtxt, FALSE);
	}

DEVIO_KIT USHORT DevIOTimerAlloc2(	PDEVIOCALLBACKTIMER2	pHdlTimer,
									PUSHORT					pusIdxTimer, 
									PVOID					pvCtxt )
    {
	return DevIOTimerAllocImpl( (PDEVIOCALLBACKTIMER) pHdlTimer, pusIdxTimer, pvCtxt, TRUE);
	}


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : DevIOTimerDesalloc                            *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction effectue l'allocation d'un timer logiciel*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *    DEVIO_BAD_PARAMETERS     : Le timer n'a pu être alloué                 *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    pusIdxTimer : Index du timer alloué (in)                              *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerDesalloc(USHORT	usIdxTimer) 
	{
    USHORT  usErreur = DEVIO_BAD_PARAMETERS;

    EnterCriticalSection( &csTimer );

    if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
        {
        usErreur = DEVIO_OK;

        usNbreTimers--;

        TabTimer[usIdxTimer].bUsed = FALSE;
        }

	LeaveCriticalSection( &csTimer );

    return usErreur;
    }                   



/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : StartTimer                                    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction effectue le lancement d'un timer logiciel*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *    DEVIO_BAD_PARAMETERS     : Le timer n'a pu être lancé                  *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer à lancer (in)                          *
 *    bPeriodique   : Timer périodique ou apériodique (in)                  *  
 *    usDelai       : Délai du timer    (in)                                *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerStart(	USHORT	usIdxTimer, 
									BOOL	bPeriodique,
									ULONG	ulDelai) 
	{
	USHORT usErreur = DEVIO_BAD_PARAMETERS;

	EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
		{
		// Définition de la résolution du timer:
		TabTimer[usIdxTimer].bPeriodique = bPeriodique;
		TabTimer[usIdxTimer].ulDelai     = ulDelai;
		TabTimer[usIdxTimer].ulCount	 = 0L;
		TabTimer[usIdxTimer].ulStartId++;
		TabTimer[usIdxTimer].bStarted    = TRUE;
		TabTimer[usIdxTimer].WarningAllReadyDo = FALSE;

		usErreur = DEVIO_OK;
		}

	LeaveCriticalSection( &csTimer );

	return usErreur ;
	}

/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : StartTimer                                    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction relancement d'un timer logiciel			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *    DEVIO_BAD_PARAMETERS     : Le timer n'a pu être lancé                 *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer à lancer (in)                          *
 *    bPeriodique   : Timer périodique ou apériodique (in)                  *  
 *    usDelai       : Délai du timer    (in)                                *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOTimerRestart(USHORT usIdxTimer) 
{
	USHORT usErreur = DEVIO_BAD_PARAMETERS;

	EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
		{
		TabTimer[usIdxTimer].ulCount	 = 0L;
		TabTimer[usIdxTimer].ulStartId++;
		TabTimer[usIdxTimer].bStarted    = TRUE;
		TabTimer[usIdxTimer].WarningAllReadyDo = FALSE;

		usErreur = DEVIO_OK;
		}

	LeaveCriticalSection( &csTimer );

	return usErreur ;
}


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : StopTimer                                     *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction effectue l'arrêt d'un timer              *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *    DEVIO_BAD_PARAMETERS     : Le timer n'a pu être lancé                  *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer à arrêter(in)                          *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT  USHORT DevIOTimerStop(USHORT   usIdxTimer) 
    {
    USHORT usErreur = DEVIO_BAD_PARAMETERS;

    EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
        {
        if(TabTimer[usIdxTimer].bStarted == TRUE)
            {
            TabTimer[usIdxTimer].ulStartId++;
			TabTimer[usIdxTimer].bStarted = FALSE;
            }

		usErreur = DEVIO_OK ;
        }

	LeaveCriticalSection( &csTimer );

    return usErreur ;
    }

/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : TimerRunning                                  *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction indique qu'un timer est ou non lancé     *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    TRUE : Le timer est lancé                                             *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer (in)                                   *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT BOOL DevIOTimerIsRunning(USHORT           usIdxTimer) 
    {
	BOOL result;

	EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
		{
		result = TabTimer[usIdxTimer].bStarted;
		}
	else
		{
		result = FALSE;
		}

    LeaveCriticalSection( &csTimer );

	return result;
    }

	                         
/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : TimerVal                                      *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Indique la valeur courant du timer                      *
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    TRUE : Le timer est lancé                                             *
 *                                                                          *    
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer (in)                                   *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT ULONG  DevIOTimerValue(USHORT           usIdxTimer) 
    {
    ULONG   ulVal=0;

	EnterCriticalSection( &csTimer );

	if (usIdxTimer < MAX_TIMER &&
		TabTimer[usIdxTimer].bUsed &&
		TabTimer[usIdxTimer].bStarted )
        {
        // Le timer est lancé
        ulVal = TabTimer[usIdxTimer].ulCount;
        }
    
    LeaveCriticalSection( &csTimer );

	return  ulVal;
    }


/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : APIRIC                                        *
 *   Nom Fonction           : DevIOTimerStartId                             *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Indique l'id du start courant du timer                  *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    usIdxTimer    : Index du timer (in)                                   *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT ULONG DevIOTimerStartId(USHORT usIdxTimer)
    {
    ULONG ulStartId = 0;

	EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed )
        {
        ulStartId = TabTimer[usIdxTimer].ulStartId;
        }
    
    LeaveCriticalSection( &csTimer );

	return ulStartId;
    }


/*---------------------------------------------------------------------------
 *						SetHdlTimer()										*
 *																			*
 * Commentaire: Cette fonction permet de changer dynamiquement la routine   *
 *				de traitement du timer.										*
 *																			*
 * Entree: usIdxTimer  No timer												*
 *			pHdlTimer  Adresse du hdl timer									*
 *--------------------------------------------------------------------------*/
DEVIO_KIT USHORT DevIOTimerSetCallBack(USHORT  usIdxTimer,PDEVIOCALLBACKTIMER  pHdlTimer)
	{
	USHORT usErreur = DEVIO_BAD_PARAMETERS;

	EnterCriticalSection( &csTimer );


	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed && pHdlTimer != NULL )
		{
		if(!TabTimer[usIdxTimer].bStarted)
			{
			TabTimer[usIdxTimer].pHandler =  pHdlTimer;
			usErreur = DEVIO_OK;
			}
		else
			usErreur = DEVIO_BUSY;
		}

	LeaveCriticalSection( &csTimer );

	return usErreur ;
	}



DEVIO_KIT USHORT DevIOTimerSetWarningCallBack(USHORT  usIdxTimer,PDEVIOCALLBACKTIMER  pHdlTimer,ULONG ulWarningDelai)
	{
	USHORT usErreur = DEVIO_BAD_PARAMETERS;

	EnterCriticalSection( &csTimer );

	if ( usIdxTimer < MAX_TIMER && TabTimer[usIdxTimer].bUsed  )
		{
		if(!TabTimer[usIdxTimer].bStarted)
			{
			TabTimer[usIdxTimer].useWarningCallBack = pHdlTimer != 0;
			TabTimer[usIdxTimer].ulWarningDelai =  ulWarningDelai;
			TabTimer[usIdxTimer].pWarningHandler =  pHdlTimer;		
			usErreur = DEVIO_OK;
			}
		else
			usErreur = DEVIO_BUSY;
		}

	LeaveCriticalSection( &csTimer );

	return usErreur ;
	}

DEVIO_KIT USHORT DevIOTimerSetWarningCallBack2(USHORT  usIdxTimer,PDEVIOCALLBACKTIMER2  pHdlTimer,ULONG ulWarningDelai)
	{
	return DevIOTimerSetWarningCallBack(usIdxTimer,(PDEVIOCALLBACKTIMER) pHdlTimer,ulWarningDelai);
	}

DEVIO_KIT USHORT DevIOGetTime(_PDEVIO_TIME psDevioTime)
{
USHORT usErreur = DEVIO_OK;
struct timeb sFTime;
	
	ftime(&sFTime);
	psDevioTime->ulTimeT = sFTime.time ;
	psDevioTime->usMs	= sFTime.millitm ;
	
return(usErreur);
}

DEVIO_KIT USHORT DevIOGetTimeDelta(_PDEVIO_TIME psDevioTime1, _PDEVIO_TIME psDevioTime2, _PDEVIO_TIME psDevioTimeDelta)
{
	psDevioTimeDelta->ulTimeT = 0;
	psDevioTimeDelta->usMs = 0;

	if (psDevioTime1->ulTimeT == 0 && psDevioTime1->usMs == 0)
		return DEVIO_NO_OK;

	if (psDevioTime2->ulTimeT < psDevioTime1->ulTimeT || (psDevioTime2->ulTimeT == psDevioTime1->ulTimeT && psDevioTime2->usMs < psDevioTime1->usMs))
		return DEVIO_NO_OK;

	if (psDevioTime2->usMs < psDevioTime1->usMs)
	{
		psDevioTime2->usMs += 1000;
		psDevioTime2->ulTimeT -= 1;
	}
	psDevioTimeDelta->ulTimeT = psDevioTime2->ulTimeT - psDevioTime1->ulTimeT;
	psDevioTimeDelta->usMs = psDevioTime2->usMs - psDevioTime1->usMs;
	if (psDevioTime2->usMs >= 1000)
	{
		psDevioTime2->usMs -= 1000;
		psDevioTime2->ulTimeT += 1;
	}
	return DEVIO_OK;
}


/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIOEXP		                        *
 *   Nom du Sous Module            :										*
 *   Nom du fichier                :										*
 *   Numero de version             : 0.00                                   *
 *   Date de derniere modification : 29/09/04                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *   Ce fichier contient les fonctions permettant d'exploiter une			*
 *	 configuration															*		
 *																			*
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 29/09/04     |   0.00  |	BG	 | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 * | Date         | Ver.Rev | Verificateur du pseudo-code                 | *
 * |--------------|---------|---------------------------------------------| *
 * | AA/MM/JJ     |   V.00  |  NNN                                        | *
 * |              |         |                                             | *
 ****E5**********************************************************************
 *                                                                          *
 * Liste des fonctions du fichier :                                         *
 *                                                                          *
 ****E6**********************************************************************/

// pour setting i:\deploy\bin\geneconf.dll ou c:\WINNT\system32\geneconf.dll

#define _DEVIOEXP_

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <winbase.h> 
#include <time.h>

#include <sys/timeb.h>

// includes propres a GCOM
#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"			// Déclaration des fonctions APIRIC.

// includes de l'application
#include "devioexp.h"

// Dynazip
#include "dzipdll.h"	// Fonction de compression d'un fichier
#include "dunzdll.h"	// Fonction de décompression d'un fichier


// var globales
CHAR G_szRepBin[MAX_PATH];
INT	 G_iModeServer;
_DEVIO_CLIENT_HANDLE  G_hDevIOClient ; // handle du client créer
_DEVIO_VALUE G_sDevIOValue;
_DEVIO_TIME G_sDevIOTime;
HANDLE  G_hDevIOThreadEvenements;		// Handle du thread d'événements..
BOOL G_bStart = FALSE;
CHAR G_szNomBAL[9];

BOOL G_bFiltreActive;
BOOL G_bAffEvt;
BOOL G_bDebutFiltreActive;
PDEVIOEXPFILTREENTITE G_pstFiltreEntite=NULL;
ULONG G_ulNbFiltreEntite;
HANDLE g_hsem = NULL;	// semaphore

BOOL G_bPremierPassage;

USHORT ConvertValeurEnChaineBinaire(USHORT NbOctet, 
									PULONG pulValeur, 
									PCHAR pszValeurBinaire)
{
	USHORT usErreur = DEVIO_OK;
	USHORT IndOctet,IndBit,i,y,IndX,IndY ;
	BYTE  abBufferTmp[MAX_PATH];
	BYTE  abBuffer[MAX_PATH];
	CHAR  pszValeurBinaireTmp[MAX_PATH];
	BYTE  ResTmp,byTmp;

	memset(abBuffer,0,MAX_PATH);

	// si plus d'un octet
	if(NbOctet>1)
	{
		memcpy((PVOID)(abBufferTmp),pulValeur, NbOctet);

		switch(NbOctet)
		{
		case 2:
			abBuffer[0] = abBufferTmp[1]; 
			abBuffer[1] = abBufferTmp[0]; 
			break;
		case 4:
			abBuffer[0] = abBufferTmp[3]; 
			abBuffer[1] = abBufferTmp[2]; 
			abBuffer[2] = abBufferTmp[1]; 
			abBuffer[3] = abBufferTmp[0]; 
			break;
		default:
			break;
		}
	}
	else
	{
		memcpy((PVOID)(abBuffer),pulValeur, NbOctet);
	}

	IndBit=0;

	// pour tous les octets
	for (IndOctet= 0; IndOctet<NbOctet; IndOctet++)
	{
		// pour tous les bits d'un octet
		for (ResTmp=0; ResTmp<8; ResTmp++)
		{
			// on fait le masque du n bit demandé
			byTmp = 0x01 << ResTmp;

			if( (*((PBYTE)(&abBuffer[IndOctet]))) & byTmp) 
			{
				// l'octet masqué est différent de 0 => le bit est à 1
				pszValeurBinaireTmp[IndBit] = '1';
			}
			else
			{
				// l'octet masquer est 0 => le bit est à 0
				pszValeurBinaireTmp[IndBit] = '0' ;
			}
			IndBit++;
		}
	}
	pszValeurBinaireTmp[IndBit] = 0;

	// on place les bit dans le bon sens par tranche de huit
	for (i=0 ; i< NbOctet; i++)
	{
		for(y=0; y<8; y++)
		{
			IndX = y+(i*8);
			IndY = ((8*(i+1))-1)-y;
			pszValeurBinaire[IndX] = pszValeurBinaireTmp[IndY];
		}
	}
	pszValeurBinaire[IndBit] = 0;

	return (usErreur);
}

BOOL RechercheFiltreEntite(PCHAR pszMnemo)
{
	BOOL bRetour = FALSE;
	LONG	i;
	USHORT  usErreur;
	DWORD	 dwEvent;
	BOOL	bSucces ;

	// attente du sema
    dwEvent = WaitForSingleObject(g_hsem,0);

    switch(dwEvent)
        {
    case    WAIT_FAILED:
        usErreur = (USHORT)GetLastError();
        break;
    case    WAIT_OBJECT_0:
        usErreur = NO_ERROR;
        break;
    case    WAIT_TIMEOUT:
        usErreur = NO_ERROR;
        break;
    default:
        usErreur = (USHORT)GetLastError();
        break;    
        }
	if (usErreur == NO_ERROR)
	{

		// si ce n'est pas en cours de maj 
		if (G_bDebutFiltreActive == FALSE)
		{
			// on recherche si l'entite a afficher est dans le tableau filtre
			for(i=0; i<(LONG)G_ulNbFiltreEntite; i++)
			{
				if (strcmp(pszMnemo, G_pstFiltreEntite[i].szMnemo )==0)
				{
					bRetour = TRUE;
					break;
				}
			}
		}
		else
		{
			// sinon on ne filtre pas
			bRetour = TRUE;
		}
		//libère le sémaphore
		bSucces = ReleaseSemaphore(g_hsem,1,NULL);
	}
	return bRetour;
}

DWORD WINAPI DevIOThreadFctEventClient2(LPVOID unused)
{
USHORT usErreur = DEVIO_OK;
USHORT usNbEventFamilly;
PUSHORT ausFamilly;
USHORT  usCmpFamilly,usCmpEvent,usNumberOfEvent;
_PDEVIO_EVENT *ppsEvent;
PVOID   pIdEvent;
ULONG	ulTotalNumberOfEvent;
ULONG	ulFirstStartTickCount;
ULONG	ulStartTickCount; 
DEVIOEXPMESSAGE stMessage;
DEVIOEXPTABEVT stTableauEvt;
struct tm *psDatetime;

	ulStartTickCount = GetTickCount();
	ulFirstStartTickCount = ulStartTickCount;
	ulTotalNumberOfEvent = 0;

	while(1)
	{
		// si start termine
		if(G_bStart == TRUE)
		{

		// Attendre de manière blocante les déclenchements de familles d'événements
		usNbEventFamilly = 0;
		usErreur = DevIOWaitEvent(&usNbEventFamilly,&ausFamilly);

		if(!usErreur)
			{
				for(usCmpFamilly = 0 ; usCmpFamilly < usNbEventFamilly ; usCmpFamilly++)
				{
					// des événements reçus les lire par familles
					usErreur = DevIOGetEvent(ausFamilly[usCmpFamilly],&usNumberOfEvent,&ppsEvent,
											 &pIdEvent);
					if(!usErreur)
					{
						ulTotalNumberOfEvent += usNumberOfEvent;

						for(usCmpEvent = 0 ; usCmpEvent < usNumberOfEvent ; usCmpEvent++)
						{
							// remise a zero du tab evt
							stTableauEvt.pszEtat[0] =0;
							stTableauEvt.pszHorodatage[0] =0; 
							stTableauEvt.pszMnemo[0] =0;
							stTableauEvt.pszType[0] =0; 
							stTableauEvt.pszValeur[0] =0;  

							// sauvegarde de la famille 
							stTableauEvt.usFamille = ausFamilly[usCmpFamilly];

							// sauvegarde du nom 
							strcpy(stTableauEvt.pszMnemo,ppsEvent[usCmpEvent]->sId.aucName);

							// sauvegarde du type
							strcpy(stTableauEvt.pszType ,DevIOObjectType2Text(ppsEvent[usCmpEvent]->sId.usObjectType));
							stTableauEvt.usType = ppsEvent[usCmpEvent]->sId.usObjectType;

							// sauvegarde du handle
							stTableauEvt.ulHandle = ppsEvent[usCmpEvent]->sId.hObjectHandle;

							psDatetime = localtime (&ppsEvent[usCmpEvent]->sTime.ulTimeT);
							
							if(psDatetime )
							{
							sprintf (stTableauEvt.pszHorodatage ,
								"%2.2d/%2.2d/%d %2.2d:%2.2d:%2.2d:%3.3d",
										psDatetime->tm_mday,
										psDatetime->tm_mon + 1,
										psDatetime->tm_year + 1900,
										psDatetime->tm_hour,
										psDatetime->tm_min,
										psDatetime->tm_sec,
										ppsEvent[usCmpEvent]->sTime.usMs);

							}
							else
							{
							strcpy (stTableauEvt.pszHorodatage , "Date Error");
							}

							// sauvegarde de l'etat
							strcpy(stTableauEvt.pszEtat, DevIOState2Text(ppsEvent[usCmpEvent]->usState));

							switch(ppsEvent[usCmpEvent]->usEventType)
							{
								case DEVIO_EVENT_DATA:		// files echange with equipments
								{
									switch(ppsEvent[usCmpEvent]->sId.usObjectType)
									{
										case DEVIO_SERVER:			// server it self
										case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
										case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
										case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
										case DEVIO_CHANNEL:			// hardware : CHANNEL (COMx...)
										case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
										case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
										case DEVIO_BLOC:				// blocs of I/O 
										case DEVIO_DATA_BOOL:		
										case DEVIO_DATA_BYTE:
										case DEVIO_DATA_UCHAR:
										case DEVIO_DATA_CHAR:
										case DEVIO_DATA_USHORT:
										case DEVIO_DATA_SHORT:       
										case DEVIO_DATA_UINT:
										case DEVIO_DATA_INT:
										case DEVIO_DATA_ULONG:
										case DEVIO_DATA_LONG:
										case DEVIO_DATA_FLOAT:
										case DEVIO_DATA_DOUBLE:	
										case DEVIO_DATA_BOOL_2_DOUBLE:		
										case DEVIO_DATA_BYTE_2_DOUBLE:
										case DEVIO_DATA_UCHAR_2_DOUBLE:
										case DEVIO_DATA_CHAR_2_DOUBLE:
										case DEVIO_DATA_USHORT_2_DOUBLE:
										case DEVIO_DATA_SHORT_2_DOUBLE:       
										case DEVIO_DATA_UINT_2_DOUBLE:
										case DEVIO_DATA_INT_2_DOUBLE:
										case DEVIO_DATA_ULONG_2_DOUBLE:
										case DEVIO_DATA_LONG_2_DOUBLE:
										case DEVIO_DATA_FLOAT_2_DOUBLE:
										case DEVIO_DATA_DOUBLE_2_DOUBLE:	
										case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
										case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
										case DEVIO_DATA_ALARM:
										case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
										case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 
										case DEVIO_DATA_ARRAY:		// array of I/O with same type
										case DEVIO_DATA_STRUCTURE:	// structures
										case DEVIO_DATA_STRING:	// structures

											// sauvegarde de la valeur
											memset(stTableauEvt.pszValeur,0,sizeof(stTableauEvt.pszValeur));

											strncpy(stTableauEvt.pszValeur ,
												DevIOValue2Text(ppsEvent[usCmpEvent]->sId.usObjectType,
															ppsEvent[usCmpEvent]->uValue.sData),sizeof(stTableauEvt.pszValeur) - 1);

											break;

										case DEVIO_DATA_DAY_TIME:	// equipment time and day

											// sauvegarde valeur 
											sprintf (stTableauEvt.pszValeur ,
												"%2.2d/%2.2d/%d %2.2d:%2.2d:%2.2d NumDayInWeek : %u NumWeekInYear : %u",
														ppsEvent[usCmpEvent]->uValue.sDayTime.usDay,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usMonth,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usYear,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usHour,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usMinute,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usSecond,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usNumDayInWeek,
														ppsEvent[usCmpEvent]->uValue.sDayTime.usNumWeekInYear
														);

											break;
										}
									}
									break;

								case DEVIO_EVENT_HISTORICAL:	// equipments historicals datas
									// rien dans valeur
									stTableauEvt.pszValeur[0] = 0;
									break;

								case DEVIO_EVENT_FILE:		// files echange with equipments
									//
									// rien dans valeur
									stTableauEvt.pszValeur[0] = 0;
									break;
								
								case DEVIO_EVENT_IOCTRL:
									// sauvegarde valeur 
									sprintf (stTableauEvt.pszValeur ,
										"IO classe    <%hu> IO fonction  <%hu>",
												ppsEvent[usCmpEvent]->uValue.sIoCtrl.usClass,
												ppsEvent[usCmpEvent]->uValue.sIoCtrl.usFunction
												);
									break;
							}
							// si on doit afficher les Evts
							if(G_bAffEvt )
							{
								// envoi du message
								sprintf(stMessage.achMessage, "%s|%u|%s|%lu|%s|%s|%s",
										stTableauEvt.pszHorodatage,
										stTableauEvt.usFamille,
										stTableauEvt.pszMnemo,
										stTableauEvt.ulHandle,
										stTableauEvt.pszType,
										stTableauEvt.pszEtat,
										stTableauEvt.pszValeur );
								// si le filtre est active
								if(G_bFiltreActive)
								{
									//si le message doit etre affiche
									if(RechercheFiltreEntite(stTableauEvt.pszMnemo))
									{
										MbxSend(G_szNomBAL,DEVIOEXP_RID_EVT_CLIENT,&stMessage,sizeof(DEVIOEXPMESSAGE),1);
									}
								}
								else
								{
									MbxSend(G_szNomBAL,DEVIOEXP_RID_EVT_CLIENT,&stMessage,sizeof(DEVIOEXPMESSAGE),1);
								}
							}

						}

						// libérer les événements..
						usErreur = DevIOFreeEvent(usNumberOfEvent,ppsEvent,pIdEvent);			
					}
				}
			}
		}	
		else
		{
			Sleep(1);
		}
	}

	return 0;
}
/*
BOOL EnvoiArguments(PCHAR pszChaine)
{
	BOOL bRetour = TRUE;
	CHAR		*pszToken;		// Adresse de la donnee extraite
	PCHAR	    pacArgument[MAX_NB_ARG];
	USHORT		usNbArg = 0;

	// Recherche du premier caractère  ' ' de la chaine arg
	pszToken = strtok( pszChaine, CH_ESPACE);

	while (pszToken != NULL)
	{
		if(usNbArg < MAX_NB_ARG)
		{
			// alloc
			pacArgument[usNbArg] = malloc(strlen(pszToken) +1);
			
			// si alloc OK
			if(pacArgument[usNbArg])
			{
				// On extrait l'arg
				strcpy (pacArgument[usNbArg],  pszToken );
			}
			else
			{
				bRetour = FALSE;
			}
			// Arg suivant
			pszToken = strtok(NULL , CH_ESPACE);
			usNbArg++;
		}
		else
		{
			bRetour = FALSE;
		}
	}
	DevIOArgument(usNbArg,pacArgument);
	return bRetour;
}
*/

BOOL EnvoiArguments(PSZ pszArguments)
{
BOOL bRetour = TRUE;
PCHAR	    pacArgument[MAX_NB_ARG];
USHORT		usNbArg = 0;
INT iLen = 0 ;
INT iLenTotale = 0 ;
PCHAR pcArg,pcGuillemet;
USHORT usCmp;

	iLenTotale = strlen(pszArguments);

	pcArg = pszArguments;

	if(!strchr(pszArguments,' '))
	{
		// un seul argument dans la chaîne car pas de séparateur espace..
		if(strlen(pcArg))
		{
			pacArgument[usNbArg++] =pcArg;
		}
	}
	else
	{
		for(usCmp = 0 ; usCmp < iLenTotale ; usCmp++)
		{
			if(pszArguments[usCmp]== '"')
			{
				pcArg = &pszArguments[usCmp+1];
				// début de chaîne entre guillemet
				pcGuillemet = strchr(&pszArguments[usCmp+1],'"');

				if(pcGuillemet)
				{
					// fin de chaîne
					*pcGuillemet= 0 ;

					if(strlen(pcArg))
					{
						pacArgument[usNbArg++] =pcArg;
						usCmp += strlen(pcArg)+1;
					}
					
					// potentiellement un début d'argument suivant
					pcArg = pcGuillemet + 1;
				}

			}
			else if(pszArguments[usCmp]== ' ')
			{
				pszArguments[usCmp]= 0 ;
				// prendre l'argument suivant
				if(strlen(pcArg))
					pacArgument[usNbArg++] =pcArg;
				
				// potentiellement un début d'argument suivant
				pcArg = &pszArguments[usCmp+1];
			}
		}
	}

	// ED le 20/11/2007 : le dernier argument n'est pas vu...
	// CT 05/02/2008: attention quand le dernier argument est compose d'1 seul caractere !!!
	//if(pcArg < &(pszArguments[iLenTotale-1]))
	if(pcArg <= &(pszArguments[iLenTotale-1]))
		pacArgument[usNbArg++] =pcArg;


	DevIOArgument(usNbArg,pacArgument);
	return (bRetour);

}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPInit									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Initialisation de l'exploitation						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stStart :  structure des param d'init			    *
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBInit(DEVIOEXPINIT *stInit)
{
	__try
	{
		return(DevIOEXPInit(stInit));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCInit(DEVIOEXPINIT *stInit)
{
	return(DevIOEXPInit(stInit));
}
USHORT DevIOEXPInit(DEVIOEXPINIT *stInit)
{
	USHORT usErreur = DEVIO_OK;

	G_bPremierPassage = TRUE;
	// sauvegarde du rep bin
	strcpy(G_szRepBin,(PCHAR)stInit->pszRebBin );					

	// sauvegarde du mode de seveur (LOCAL,DISTANT ........etc)
	G_iModeServer = stInit->iModeServer ;

	// initdes var globals
	G_bFiltreActive = FALSE;
	G_bDebutFiltreActive =FALSE;
	G_bAffEvt = TRUE;

	if(g_hsem == NULL)
	{
		// creation du semaphore
		g_hsem = CreateSemaphore(  NULL,       // Pas d'attributs de sécurité
								   0,          // sémaphore créé libre. 
								   1,          // 1 utilisateur max
								   SEM_DEVIO_EXP_FILTRE);// Name of the semaphore.
	}


return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPStart									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Lancement du server ou accrochage						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stStart :  structure des param de start		    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBStart(DEVIOEXPSTART *stStart)
{
	__try
	{
		return(DevIOEXPStart(stStart));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCStart(DEVIOEXPSTART *stStart)
{
	return(DevIOEXPStart(stStart));
}
USHORT DevIOEXPStart(DEVIOEXPSTART *stStart)
{
	USHORT usErreur = DEVIO_OK;
	DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
	CHAR	achArg[MAX_PATH];
	CHAR	achNomServeur[MAX_PATH];

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(achNomServeur, (PCHAR)stStart->pszNomServeur);
		if(achNomServeur[0] == 0)
		{
			strcpy(achArg, (PCHAR)stStart->pszArg );
		}
		else
		{
			strcpy(achArg, OPTION_SERVER);
			strcat(achArg, CH_ESPACE);
			strcat(achArg, achNomServeur);
			strcat(achArg, CH_ESPACE);
			strcat(achArg, (PCHAR)stStart->pszArg );
		}
		EnvoiArguments(achArg);

		// démarrer le thread d'écoute événements pour le client.
		// Ecoute des événements protocoles et liaisons

		G_hDevIOThreadEvenements = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
							0, 
							DevIOThreadFctEventClient2,
							NULL,		// paramètres du thread
							0,	
							&dwDevIOThreadEvenementID);

		if(G_hDevIOThreadEvenements)
		{
			DevIOSetIdentityLongName( TRUE );

			// lancement du serveur DEVIO
			usErreur = DevIOStart(G_szRepBin,(USHORT)stStart->iInitialisationType ,&G_hDevIOClient);				
			
			// si pas d'erreur
			if(usErreur == DEVIO_OK)
			{
				if(achNomServeur[0] == 0)
				{
					// nom de BAL par defaut
					strcpy(G_szNomBAL,DEVIOEXP_BAL);
				}
				else
				{
					// nom de BAL = nomserveur + 2
					strcpy(G_szNomBAL,achNomServeur);
					strcat(G_szNomBAL, CH_DEUX);
				}
				// les événements sont chronologiques donc FIFO
				usErreur = MbxCreate(G_szNomBAL,MBX_FIFO);
				if (usErreur == DEVIO_OK)
				{
					G_bStart = TRUE;
				}

			}
		}

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPStop									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Arret du server											*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel :												    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBStop()
{
	__try
	{
		return(DevIOEXPStop());
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCStop()
{
	return(DevIOEXPStop());
}
USHORT DevIOEXPStop()
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		usErreur = DevIOStop(G_hDevIOClient);
		if(TerminateThread(G_hDevIOThreadEvenements ,0))
		{
			usErreur = DEVIO_OK;
		}
		else
		{
			usErreur = DEVIO_NO_OK;
		}
		//ApiricProcEnd();
		//ExitProcess(0);
		//ProcEnd();
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPRead									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande de lecture	d'une variable 						*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stRead :  structure des param du read				*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBRead(DEVIOEXPREAD *stRead)
{
	__try
	{
		return(DevIOEXPRead(stRead));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCRead(DEVIOEXPREAD *stRead)
{
	return(DevIOEXPRead(stRead));
}
USHORT DevIOEXPRead(DEVIOEXPREAD *stRead)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	USHORT usDevIOState;
	ULONG  ulStartTickCount,ulStopTickCount; 

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stRead->pszMnemo );

		// si plus d'un elt alors c'est un tableau
		if(stRead->iNbElt > 1)
		{
			// @@ BG il faut allouer le pointeur de donnees pour les type tableaux
			G_sDevIOValue.sBuffer.usLength = 0 ;

			// suivant le type DEVIO
			switch(stRead->iType )
			{
			case DEVIO_DATA_BOOL:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(BOOL)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(BOOL)*stRead->iNbElt;
				break;
			case DEVIO_DATA_BYTE:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(BYTE)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(BYTE)*stRead->iNbElt;
				break;
			case DEVIO_DATA_CHAR:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(CHAR)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(CHAR)*stRead->iNbElt;
				break;
			case DEVIO_DATA_UCHAR:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(UCHAR)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(UCHAR)*stRead->iNbElt;
				break;
			case DEVIO_DATA_SHORT:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(SHORT)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(SHORT)*stRead->iNbElt;
				break;
			case DEVIO_DATA_USHORT:
			case DEVIO_DATA_STRING:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(USHORT)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(USHORT)*stRead->iNbElt;
				break;
			case DEVIO_DATA_INT:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(INT)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(INT)*stRead->iNbElt;
				break;
			case DEVIO_DATA_UINT:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(UINT)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(UINT)*stRead->iNbElt;
				break;
			case DEVIO_DATA_LONG:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(LONG)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(LONG)*stRead->iNbElt;
				break;
			case DEVIO_DATA_ULONG:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(ULONG)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(ULONG)*stRead->iNbElt;
				break;
			case DEVIO_DATA_FLOAT:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(FLOAT)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(FLOAT)*stRead->iNbElt;
				break;
			case DEVIO_DATA_DOUBLE:
			case DEVIO_DATA_CHRONOMETER:
			case DEVIO_DATA_COUNTER:
				G_sDevIOValue.sBuffer.pvData = malloc(sizeof(DOUBLE)*stRead->iNbElt);
				G_sDevIOValue.sBuffer.usLengthMax = sizeof(DOUBLE)*stRead->iNbElt;
				break;
			default:
				usErreur = DEVIO_BAD_PARAMETERS;
				break;
			}
		}

		// si pas d'erreur
		if (usErreur == DEVIO_OK)
		{
			ulStartTickCount =0;
			ulStopTickCount =0;

			ulStartTickCount = GetTickCount();

			usErreur = DevIORead(szMnemo,DEVIO_NO_HANDLE,
								stRead->iTypeAcces ,&G_sDevIOValue,
								&sDevIOStatus,&usDevIOState,&G_sDevIOTime,
								&sDevIOId);

			ulStopTickCount = GetTickCount();

			// etat de l'entite
			stRead->pszEtat = SysAllocStringByteLen(
								DevIOState2Text(usDevIOState), 
								strlen(DevIOState2Text(usDevIOState)));

			// Etat carte
			stRead->pszEtatCarte = SysAllocStringByteLen(
									DevIOStatus2Text(sDevIOStatus.usBoard), 
									strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

			// Etat interf canal
			stRead->pszEtatInterfCanal = SysAllocStringByteLen(
										DevIOStatus2Text(sDevIOStatus.usChannelInterface), 
										strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

			// Etat canal
			stRead->pszEtatCanal = SysAllocStringByteLen(
									DevIOStatus2Text(sDevIOStatus.usChannel),
									strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

			// Etat interf eq
			stRead->pszEtatInterfEq = SysAllocStringByteLen(
									DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
									strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

			// Etat eq
			stRead->pszEtatEq = SysAllocStringByteLen(
									DevIOStatus2Text(sDevIOStatus.usEquipment),
									strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

			// tps de traitement
			stRead->lTpsTraitement = ulStopTickCount -ulStartTickCount;
		}
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPReadValeur							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : recupere la valeur 	d'une variable 						*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stReadValeur :  structure des param du readValeur	*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBReadValeur(DEVIOEXPREADVALEUR *stReadValeur)
{
	__try
	{
		return(DevIOEXPReadValeur(stReadValeur));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCReadValeur(DEVIOEXPREADVALEUR *stReadValeur)
{
	return(DevIOEXPReadValeur(stReadValeur));
}
USHORT DevIOEXPReadValeur(DEVIOEXPREADVALEUR *stReadValeur)
{
USHORT  usErreur = DEVIO_OK;
CHAR	pszValeurText[MAX_CH_VAL_AFF+1];
PVOID   pvAddress = NULL;
struct tm *psDatetime;
CHAR	pszLigneDateHeure[MAX_PATH+1];
PUCHAR	pucMemory;
CHAR	chMemory[8];
UCHAR	ucIndex;
ULONG	ulValue;
PULONG	pulValue;

	pszValeurText[0] = 0;
	pszLigneDateHeure[0] = 0;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:

		// si nbelt > 1 -> Tableau 
		if(stReadValeur->iNbElt > 1) 
		{
			if(stReadValeur->iTypeAffTableau)
			{
				if(stReadValeur->iIndElt < (INT)DevIONumberOfValueInBuffer(&G_sDevIOValue))
				{
					// suivant type DEVIO
					switch(stReadValeur->iType )
					{
					case DEVIO_DATA_BOOL :
						pvAddress = &(((PBOOL)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PBOOL)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(BOOL); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							pvAddress = &(((PBOOL)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							sprintf(pszValeurText,"%x",*((PBOOL)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(BOOL), (PULONG)pvAddress, pszValeurText);
							break;

						case DEVIOEXP_CARACT:
							if(*((PBOOL)pvAddress))
								strcpy(pszValeurText,"TRUE");
							else
								strcpy(pszValeurText,"FALSE");

							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_CHAR :
						pvAddress = &(((PCHAR)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PCHAR)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(CHAR); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PCHAR)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(CHAR), (PULONG)pvAddress, pszValeurText);
							break;

						case DEVIOEXP_CARACT:
							sprintf(pszValeurText,"%c",*((PCHAR)pvAddress));
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;
					case DEVIO_DATA_UCHAR :
						pvAddress = &(((PUCHAR)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PUCHAR)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(UCHAR); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PUCHAR)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(UCHAR), (PULONG)pvAddress, pszValeurText);
							break;

						case DEVIOEXP_CARACT:
							sprintf(pszValeurText,"%c",*((PUCHAR)pvAddress));
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_BYTE :
						pvAddress = &(((PBYTE)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PBYTE)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(BYTE); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PBYTE)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(BYTE), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_SHORT :
						pvAddress = &(((PSHORT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%hi",*((PSHORT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(SHORT); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PSHORT)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(SHORT), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_USHORT :
						pvAddress = &(((PUSHORT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PUSHORT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(USHORT); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PUSHORT)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(USHORT), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_INT :
						pvAddress = &(((PINT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%i",*((PINT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(INT); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PINT)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(INT), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_UINT :
						pvAddress = &(((PUINT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PUINT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(UINT); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PUINT)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(UINT), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_LONG :
						pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%li",*((PLONG)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(LONG); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%lx",*((PLONG)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(LONG), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_ULONG :
						pvAddress = &(((PULONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%lu",*((PULONG)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(ULONG); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%lx",*((PULONG)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(ULONG), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_FLOAT :
						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							pvAddress = &(((PFLOAT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							sprintf(pszValeurText,"%f",*((PFLOAT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(LONG); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							sprintf(pszValeurText,"%lx",*((PLONG)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							usErreur = ConvertValeurEnChaineBinaire(sizeof(ULONG), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_DOUBLE :
					case DEVIO_DATA_CHRONOMETER:
					case DEVIO_DATA_COUNTER:

						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							pvAddress = &(((PDOUBLE)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							sprintf(pszValeurText,"%e",*((PDOUBLE)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(LONG); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;


						case DEVIOEXP_HEXA:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							sprintf(pszValeurText,"%lx",*((PLONG)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							pvAddress = &(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
							usErreur = ConvertValeurEnChaineBinaire(sizeof(ULONG), (PULONG)pvAddress, pszValeurText);
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					case DEVIO_DATA_STRING :
						pvAddress = &(((PUSHORT)(G_sDevIOValue.sBuffer.pvData))[stReadValeur->iIndElt]);
						
						// suivant le type d'affichage
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							sprintf(pszValeurText,"%u",*((PUSHORT)pvAddress));
							break;

						case DEVIOEXP_MEMORY:
							pucMemory = (PUCHAR) pvAddress;
							for (ucIndex = 0; ucIndex < sizeof(USHORT); ucIndex++)
							{
								sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
								strcat (pszValeurText, chMemory);
							}
							break;

						case DEVIOEXP_HEXA:
							sprintf(pszValeurText,"%x",*((PUSHORT)pvAddress));
							break;

						case DEVIOEXP_BINAIRE:
							usErreur = ConvertValeurEnChaineBinaire(sizeof(USHORT), (PULONG)pvAddress, pszValeurText);
							break;

						case DEVIOEXP_CARACT:
							sprintf(pszValeurText,"%c",*((PUSHORT)pvAddress));
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;

					default:
						switch(stReadValeur->iTypeAff)
						{
						case DEVIOEXP_DECIMAL:
							pszValeurText[0] = 0;
							break;

						case DEVIOEXP_MEMORY:
							pszValeurText[0] = 0;
							break;

						case DEVIOEXP_HEXA:
							pszValeurText[0] = 0;
							break;

						case DEVIOEXP_BINAIRE:
							pszValeurText[0] = 0;
							break;

						case DEVIOEXP_CARACT:
							pszValeurText[0] = 0;
							break;

						default:
							pszValeurText[0] = 0;
							break;
						}
						break;
					}
				}
			}
			else
			{
				// suivant le type d'affichage
				/* on affiche toujours la meme chose !!
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					sprintf(pszValeurText,"%u/%u",
							G_sDevIOValue.sBuffer.usLength,
							G_sDevIOValue.sBuffer.usLengthMax);
					break;
				case DEVIOEXP_HEXA:
					sprintf(pszValeurText,"%x/%x",
							G_sDevIOValue.sBuffer.usLength,
							G_sDevIOValue.sBuffer.usLengthMax);
					break;
				default:
					sprintf(pszValeurText,"%u/%u",
							G_sDevIOValue.sBuffer.usLength,
							G_sDevIOValue.sBuffer.usLengthMax);
					break;
				}
				*/
				sprintf(pszValeurText,"%u/%u",
						G_sDevIOValue.sBuffer.usLength,
						G_sDevIOValue.sBuffer.usLengthMax);
			}
		}
		else
		{
			// suivant le type de données
			switch(stReadValeur->iType)
			{
			case DEVIO_DATA_BOOL:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%u",G_sDevIOValue.b);
					else
						sprintf(pszValeurText,"%.0f",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.b;
						for (ucIndex = 0; ucIndex < sizeof(BOOL); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.b);
					else
						sprintf(pszValeurText,"%x",(BOOL)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(BOOL), (PULONG)&G_sDevIOValue.b, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(BOOL), pulValue, pszValeurText);
					}

					break;

				case DEVIOEXP_CARACT:
					if (stReadValeur->bEquation == FALSE)
					{
						if(G_sDevIOValue.b)
							strcpy(pszValeurText,"TRUE");
						else
							strcpy(pszValeurText,"FALSE");
					}
					else
					{
						if ((BOOL)G_sDevIOValue.d)
							strcpy(pszValeurText,"TRUE");
						else
							strcpy(pszValeurText,"FALSE");
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_UCHAR:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%u",G_sDevIOValue.uc);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.uc;
						for (ucIndex = 0; ucIndex < sizeof(UCHAR); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.uc);
					else
						sprintf(pszValeurText,"%x",(UCHAR)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(UCHAR), (PULONG)&G_sDevIOValue.uc, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(UCHAR), pulValue, pszValeurText);
					}

					break;

				case DEVIOEXP_CARACT:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%c",G_sDevIOValue.uc);
					else
						sprintf(pszValeurText,"%c", (UCHAR)G_sDevIOValue.d);

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_CHAR:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%u",G_sDevIOValue.c);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.c;
						for (ucIndex = 0; ucIndex < sizeof(CHAR); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.c);
					else
						sprintf(pszValeurText,"%x",(CHAR)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(CHAR), (PULONG)&G_sDevIOValue.c, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(CHAR), pulValue, pszValeurText);
					}

					break;

				case DEVIOEXP_CARACT:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%c",G_sDevIOValue.c);
					else
						sprintf(pszValeurText,"%c", (CHAR)G_sDevIOValue.d);

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_BYTE:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%u",G_sDevIOValue.by);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.by;
						for (ucIndex = 0; ucIndex < sizeof(BYTE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.by);
					else
						sprintf(pszValeurText,"%x",(BYTE)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(BYTE), (PULONG)&G_sDevIOValue.by, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(BYTE), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_USHORT:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%hu",G_sDevIOValue.us);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.us;
						for (ucIndex = 0; ucIndex < sizeof(USHORT); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.us);
					else
						sprintf(pszValeurText,"%x",(USHORT)G_sDevIOValue.d);
						
					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(USHORT), (PULONG)&G_sDevIOValue.us, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(USHORT), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_SHORT:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%hi",G_sDevIOValue.s);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.s;
						for (ucIndex = 0; ucIndex < sizeof(SHORT); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.s);
					else
						sprintf(pszValeurText,"%x",(SHORT)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(SHORT), (PULONG)&G_sDevIOValue.s, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(SHORT), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_UINT:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%u",G_sDevIOValue.ui);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.ui;
						for (ucIndex = 0; ucIndex < sizeof(UINT); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.ui);
					else
						sprintf(pszValeurText,"%x",(UINT)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(UINT), (PULONG)&G_sDevIOValue.ui, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(UINT), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_INT:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%i",G_sDevIOValue.i);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.i;
						for (ucIndex = 0; ucIndex < sizeof(INT); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%x",G_sDevIOValue.i);
					else
						sprintf(pszValeurText,"%x",(INT)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(INT), (PULONG)&G_sDevIOValue.i, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(INT), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_ULONG:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%lu",G_sDevIOValue.ul);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.ul;
						for (ucIndex = 0; ucIndex < sizeof(ULONG); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%lx",G_sDevIOValue.ul);
					else
						sprintf(pszValeurText,"%lx",(ULONG)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire(sizeof(ULONG), &G_sDevIOValue.ul, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(ULONG), pulValue, pszValeurText);
					}

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_LONG:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%li",G_sDevIOValue.l);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);
					
					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.l;
						for (ucIndex = 0; ucIndex < sizeof(LONG); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%lx",G_sDevIOValue.l);
					else
						sprintf(pszValeurText,"%lx",(LONG)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						usErreur = ConvertValeurEnChaineBinaire (sizeof(LONG), (PULONG)&G_sDevIOValue.l, pszValeurText);
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(LONG), pulValue, pszValeurText);
					}

					break;
				
				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_FLOAT:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%f",G_sDevIOValue.f);
					else
						sprintf(pszValeurText,"%e",G_sDevIOValue.d);

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.f;
						for (ucIndex = 0; ucIndex < sizeof(LONG); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					else
					{
						pucMemory = (PUCHAR) &G_sDevIOValue.d;
						for (ucIndex = 0; ucIndex < sizeof(FLOAT); ucIndex++)
						{
							sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
							strcat (pszValeurText, chMemory);
						}
					}
					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						sprintf(pszValeurText,"%lx",(LONG)G_sDevIOValue.f);
					else
						sprintf(pszValeurText,"%lx",(LONG)G_sDevIOValue.d);

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
					{
						ulValue = (ULONG)G_sDevIOValue.f;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(ULONG), pulValue, pszValeurText);
					}
					else
					{
						ulValue = (ULONG)G_sDevIOValue.d;
						pulValue = &ulValue;
						usErreur = ConvertValeurEnChaineBinaire (sizeof(ULONG), pulValue, pszValeurText);
					}

					break;
				
				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_DOUBLE:
			case DEVIO_DATA_PHYSICAL:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					sprintf(pszValeurText,"%e",G_sDevIOValue.d);
					break;

				case DEVIOEXP_MEMORY:
					pucMemory = (PUCHAR) &G_sDevIOValue.d;
					for (ucIndex = 0; ucIndex < sizeof(DOUBLE); ucIndex++)
					{
						sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
						strcat (pszValeurText, chMemory);
					}
					break;

				case DEVIOEXP_HEXA:
					sprintf(pszValeurText,"%lx",(LONG)G_sDevIOValue.d);
					break;

				case DEVIOEXP_BINAIRE:
					ulValue = (ULONG)G_sDevIOValue.d;
					pulValue = &ulValue;
					usErreur = ConvertValeurEnChaineBinaire (sizeof(ULONG), pulValue, pszValeurText);
					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					sprintf(pszValeurText,"%u",G_sDevIOValue.b);
					break;

				case DEVIOEXP_MEMORY:
					pucMemory = (PUCHAR) &G_sDevIOValue.b;
					for (ucIndex = 0; ucIndex < sizeof(BOOL); ucIndex++)
					{
						sprintf (chMemory,"%02x ",pucMemory[ucIndex]);
						strcat (pszValeurText, chMemory);
					}
					break;

				case DEVIOEXP_HEXA:
					sprintf(pszValeurText,"%x",G_sDevIOValue.b);
					break;

				case DEVIOEXP_BINAIRE:
					usErreur = ConvertValeurEnChaineBinaire(sizeof(BOOL), (PULONG)&G_sDevIOValue.b, pszValeurText);
					break;

				case DEVIOEXP_CARACT:
					if(G_sDevIOValue.b)
						strcpy(pszValeurText,"TRUE");
					else
						strcpy(pszValeurText,"FALSE");

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;

			default:
				switch(stReadValeur->iTypeAff)
				{
				case DEVIOEXP_DECIMAL:
					if (stReadValeur->bEquation == FALSE)
						pszValeurText[0] = 0;
					else
						pszValeurText[0] = 0;

					break;

				case DEVIOEXP_MEMORY:
					if (stReadValeur->bEquation == FALSE)
						pszValeurText[0] = 0;
					else
						pszValeurText[0] = 0;

					break;

				case DEVIOEXP_HEXA:
					if (stReadValeur->bEquation == FALSE)
						pszValeurText[0] = 0;
					else
						pszValeurText[0] = 0;

					break;

				case DEVIOEXP_BINAIRE:
					if (stReadValeur->bEquation == FALSE)
						pszValeurText[0] = 0;
					else
						pszValeurText[0] = 0;

					break;

				case DEVIOEXP_CARACT:
					if (stReadValeur->bEquation == FALSE)
						pszValeurText[0] = 0;
					else
						pszValeurText[0] = 0;

					break;

				default:
					pszValeurText[0] = 0;
					break;
				}
				break;
			}
		}
		// on renseigne l'horodatage

			psDatetime = localtime (&G_sDevIOTime.ulTimeT);

			if(psDatetime )
			{

			// noter l'erreur dans la fenetre résultat
			sprintf (pszLigneDateHeure,
				"%2.2d/%2.2d/%d %2.2d:%2.2d:%2.2d:%3.3d",
						psDatetime->tm_mday,
						psDatetime->tm_mon + 1,
						psDatetime->tm_year + 1900,
						psDatetime->tm_hour,
						psDatetime->tm_min,
						psDatetime->tm_sec,
						G_sDevIOTime.usMs);
			}
			else
			{
				pszLigneDateHeure[0] = 0;
			}

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

	stReadValeur->pszValeur = SysAllocStringByteLen (pszValeurText, strlen(pszValeurText));
	stReadValeur->pszHoroData = SysAllocStringByteLen (pszLigneDateHeure, strlen(pszLigneDateHeure));

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPWrite									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande d'ecriture	d'une variable 						*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stWrite :  structure des param du write			*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBWrite(DEVIOEXPWRITE *stWrite)
{
	__try
	{
		return(DevIOEXPWrite(stWrite));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCWrite(DEVIOEXPWRITE *stWrite)
{
	return(DevIOEXPWrite(stWrite));
}
USHORT DevIOEXPWrite(DEVIOEXPWRITE *stWrite)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	CHAR	szValeur[MAX_CH_VAL_AFF+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	_DEVIO_TIME sDevIOTime;
	USHORT usDevIOState;
	ULONG  ulStartTickCount,ulStopTickCount; 
	DOUBLE dValue;


	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		// securite
		if (stWrite->iNbElt <MAX_CH_VAL_AFF)
		{
			strcpy(szMnemo, (PCHAR)stWrite->pszMnemo );

			// sauvegarde du buffer valeur
			strcpy(szValeur, (PCHAR)stWrite->pszValeur);

			// si plus d'un elt alors c'est un tableau
			if(stWrite->iNbMaxElt > 1)
			{
				// si premier elt
				if(stWrite->iIndElt == 0)
				{
					// @@ BG il faut allouer le pointeur de donnees pour les type tableaux
					// @@ BG modif du 28 06 2005 pour prendre en compte 
					// tous les type de tableau
					// G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt;
					// G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt;

					// suivant le type DEVIO
					switch(stWrite->iType )
					{
					case DEVIO_DATA_BOOL:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(BOOL)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(BOOL) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(BOOL);
						break;
					case DEVIO_DATA_BYTE:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(BYTE)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(BYTE) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(BYTE);
						break;
					case DEVIO_DATA_CHAR:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(CHAR)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(CHAR) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(CHAR);
						break;
					case DEVIO_DATA_UCHAR:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(UCHAR)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(UCHAR) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(UCHAR);
						break;
					case DEVIO_DATA_SHORT:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(SHORT)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(SHORT) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(SHORT);
						break;
					case DEVIO_DATA_USHORT:
					case DEVIO_DATA_STRING:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(USHORT)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(USHORT) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(USHORT);
						break;
					case DEVIO_DATA_INT:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(INT)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(INT) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(INT);
						break;
					case DEVIO_DATA_UINT:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(UINT)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(UINT) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(UINT);
						break;
					case DEVIO_DATA_LONG:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(LONG)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(LONG) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(LONG);
						break;
					case DEVIO_DATA_ULONG:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(ULONG)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(ULONG) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(ULONG);
						break;
					case DEVIO_DATA_FLOAT:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(FLOAT)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(FLOAT) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(FLOAT);
						break;
					case DEVIO_DATA_DOUBLE:
						G_sDevIOValue.sBuffer.pvData = malloc(sizeof(DOUBLE)*stWrite->iNbElt);
						G_sDevIOValue.sBuffer.usLength = stWrite->iNbElt * sizeof(DOUBLE) ;
						G_sDevIOValue.sBuffer.usLengthMax =stWrite->iNbMaxElt* sizeof(DOUBLE);
						break;
					default:
						usErreur = DEVIO_BAD_PARAMETERS;
						break;
					}
				}
				// affectation de la valeur
				switch(stWrite->iType )
				{
				case DEVIO_DATA_BOOL :
					// @@ BG a voir 
					sscanf(szValeur, "%u",&(((PBOOL)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_BYTE :
					sscanf(szValeur, "%hu",&(((PBYTE)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_UCHAR :
					sscanf(szValeur, "%hu",&(((PUCHAR)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_CHAR :
					sscanf(szValeur, "%hu",&(((PCHAR)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_USHORT : 
				case DEVIO_DATA_STRING:
					sscanf(szValeur, "%hu",&(((PUSHORT)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_SHORT :       
					sscanf(szValeur, "%hu",&(((PSHORT)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_UINT :
					sscanf(szValeur, "%u",&(((PUINT)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_INT :
					sscanf(szValeur, "%u",&(((PINT)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_ULONG :
					sscanf(szValeur, "%lu",&(((PULONG)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_LONG :
					sscanf(szValeur, "%lu",&(((PLONG)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					sscanf(szValeur,"%lu",&G_sDevIOValue.l);
					break;
				case DEVIO_DATA_FLOAT :
					sscanf(szValeur, "%e",&(((PFLOAT)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				case DEVIO_DATA_DOUBLE :	
					sscanf(szValeur, "%e",&(((PDOUBLE)(G_sDevIOValue.sBuffer.pvData))[stWrite->iIndElt]));
					break;
				}

			}
			else
			{

				///////////////////////////////////////////////////
				// affecter la valeur dans la struct G_sDevIOValue
				//////////////////////////////////////////////////
				
				if (stWrite->bEquation == FALSE)
				{
					switch(stWrite->iType )
					{
					case DEVIO_DATA_BOOL :
						sscanf(szValeur, "%u",&G_sDevIOValue.b);
						break;

					case DEVIO_DATA_BYTE :
						sscanf(szValeur, "%hu",&G_sDevIOValue.by);
						break;

					case DEVIO_DATA_UCHAR :
						sscanf(szValeur,"%hu",&G_sDevIOValue.uc);
						break;

					case DEVIO_DATA_CHAR :
						sscanf(szValeur,"%hu",&G_sDevIOValue.uc);
						break;

					case DEVIO_DATA_USHORT : 
						sscanf(szValeur,"%hu",&G_sDevIOValue.us);
						break;

					case DEVIO_DATA_SHORT :       
						sscanf(szValeur,"%hu",&G_sDevIOValue.us);
						break;

					case DEVIO_DATA_UINT :
						sscanf(szValeur,"%u",&G_sDevIOValue.ui);
						break;

					case DEVIO_DATA_INT :
						sscanf(szValeur,"%u",&G_sDevIOValue.i);
						break;

					case DEVIO_DATA_ULONG :
						sscanf(szValeur,"%lu",&G_sDevIOValue.ul);
						break;

					case DEVIO_DATA_LONG :
						sscanf(szValeur,"%lu",&G_sDevIOValue.l);
						break;

					case DEVIO_DATA_FLOAT :
						sscanf(szValeur,"%e",&G_sDevIOValue.f);
						break;

					case DEVIO_DATA_DOUBLE :	
						dValue = atof(szValeur);
						G_sDevIOValue.d = dValue;
						break;

					case DEVIO_DATA_ARRAY :
						break;

					case DEVIO_DATA_STRING :
						// @@ BG a voir 
						break;

					default :
						usErreur = DEVIO_BAD_OBJECT ;
						break;
					}
				}
				else
				{
					switch(stWrite->iType )
					{
					case DEVIO_DATA_BOOL :
					case DEVIO_DATA_BYTE :
					case DEVIO_DATA_UCHAR :
					case DEVIO_DATA_CHAR :
					case DEVIO_DATA_USHORT : 
					case DEVIO_DATA_SHORT :       
					case DEVIO_DATA_UINT :
					case DEVIO_DATA_INT :
					case DEVIO_DATA_ULONG :
					case DEVIO_DATA_LONG :
					case DEVIO_DATA_FLOAT :
					case DEVIO_DATA_DOUBLE :	
						dValue = atof(szValeur);
						G_sDevIOValue.d = dValue;

						break;

					case DEVIO_DATA_ARRAY :
						break;

					case DEVIO_DATA_STRING :
						// @@ BG a voir 
						break;

					default :
						usErreur = DEVIO_BAD_OBJECT ;
						break;
					}
				}
			}
			// si il faut faire la demande d'ecriture a DEVIO
			if(stWrite->iIndElt == stWrite->iNbElt -1)
			{
				// si pas d'erreur
				if (usErreur == DEVIO_OK)
				{
					ulStartTickCount =0;
					ulStopTickCount =0;

					ulStartTickCount = GetTickCount();

					usErreur = DevIOWrite(szMnemo,DEVIO_NO_HANDLE,
										stWrite->iTypeAcces ,&G_sDevIOValue,
										&sDevIOStatus,&usDevIOState,&sDevIOTime,
										&sDevIOId);

					ulStopTickCount = GetTickCount();

					// etat de l'entite
					stWrite->pszEtat = SysAllocStringByteLen(DevIOState2Text(usDevIOState),
												strlen(DevIOState2Text(usDevIOState)));

					// Etat carte
					stWrite->pszEtatCarte  = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
													strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

					// Etat interf canal
					stWrite->pszEtatInterfCanal = SysAllocStringByteLen(
														DevIOStatus2Text(sDevIOStatus.usChannelInterface),
														strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

					// Etat canal
					stWrite->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
													strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

					// Etat interf eq
					stWrite->pszEtatInterfEq = SysAllocStringByteLen(
														DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
														strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

					// Etat eq
					stWrite->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
															strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

					// tps de traitement
					stWrite->lTpsTraitement = ulStopTickCount -ulStartTickCount;

				}
			}

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
		}
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPReadPeriodic							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande de lecture	cyclique d'une variable 			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stReadPeriodic : structure des param du read perio*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBReadPeriodic(DEVIOEXPREADPERIODIC *stReadPeriodic)
{
	__try
	{
		return(DevIOEXPReadPeriodic(stReadPeriodic));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCReadPeriodic(DEVIOEXPREADPERIODIC *stReadPeriodic)
{
	return(DevIOEXPReadPeriodic(stReadPeriodic));
}
USHORT DevIOEXPReadPeriodic(DEVIOEXPREADPERIODIC *stReadPeriodic)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	ULONG ulPeriodicity;
	USHORT usIoCrtl;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stReadPeriodic->pszMnemo );

		if(stReadPeriodic->iIoCrtl == 1)
		{
			usIoCrtl = DEVIO_START;
		}
		else
		{
			usIoCrtl = DEVIO_STOP;
		}
		ulPeriodicity = (ULONG)stReadPeriodic->lPeriode;

		usErreur= DevIOReadPeriodic(szMnemo,DEVIO_NO_HANDLE,usIoCrtl,
									ulPeriodicity,&sDevIOId);

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPConnect								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande de connexion a un equipement					*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stConnect :  structure des param de la connexion	*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBConnect(DEVIOEXPCONNECT *stConnect)
{
	__try
	{
		return(DevIOEXPConnect(stConnect));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCConnect(DEVIOEXPCONNECT *stConnect)
{
	return(DevIOEXPConnect(stConnect));
}
USHORT DevIOEXPConnect(DEVIOEXPCONNECT *stConnect)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	_DEVIO_TIME sDevIOTime;
	USHORT usDevIOState;
	CHAR   pszConnectionName[ DEVIO_LEN_OBJECT_NAME+1];

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stConnect->pszMnemo );

		usErreur = DevIOConnect(szMnemo,DEVIO_NO_HANDLE,
							  stConnect->iTypeAcces ,
							 (USHORT)stConnect->iDevIORetryNumber,
							 (ULONG)stConnect->lDevIOSessionTime,
							 (ULONG)stConnect->lDevIOInactivityDelay,
							 &sDevIOStatus,&usDevIOState,&sDevIOTime,
							 &sDevIOId,pszConnectionName);

		// Etat carte
		stConnect->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
										strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stConnect->pszEtatInterfCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannelInterface),
												strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stConnect->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
											strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stConnect->pszEtatInterfEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
											strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stConnect->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
										strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPDisconnect							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande de déconnexion a un equipement					*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stDisconnect :  structure des param de deconnexion*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBDisconnect(DEVIOEXPDISCONNECT *stDisconnect)
{
	__try
	{
		return(DevIOEXPDisconnect(stDisconnect));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCDisconnect(DEVIOEXPDISCONNECT *stDisconnect)
{
	return(DevIOEXPDisconnect(stDisconnect));
}
USHORT DevIOEXPDisconnect(DEVIOEXPDISCONNECT *stDisconnect)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	_DEVIO_TIME sDevIOTime;
	USHORT usDevIOState;
	CHAR   pszConnectionName[ DEVIO_LEN_OBJECT_NAME+1];

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stDisconnect->pszMnemo );

		usErreur = DevIODisconnect(szMnemo,DEVIO_NO_HANDLE,
							  stDisconnect->iTypeAcces ,
							 &sDevIOStatus,&usDevIOState,&sDevIOTime,
							 &sDevIOId,
							 pszConnectionName);

		// Etat carte
		stDisconnect->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
											strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stDisconnect->pszEtatInterfCanal = SysAllocStringByteLen(
													DevIOStatus2Text(sDevIOStatus.usChannelInterface),
													strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stDisconnect->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
											strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stDisconnect->pszEtatInterfEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
												strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stDisconnect->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
										strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPFile									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Traitement fichier										*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stFile :  structure des param de fichier			*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBFile(DEVIOEXPFILE *stFile)
{
	__try
	{
		return(DevIOEXPFile(stFile));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCFile(DEVIOEXPFILE *stFile)
{
	return(DevIOEXPFile(stFile));
}
USHORT DevIOEXPFile(DEVIOEXPFILE *stFile)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	_DEVIO_TIME sDevIOTime;
	USHORT usDevIOState;
	_DEVIO_FILE_ATTRIBUTS sFileAttributs;
	_PDEVIO_FILE_ATTRIBUTS psFileAttributs;
	ULONG  ulStartTickCount,ulStopTickCount; 

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stFile->pszMnemo );

		// si ref memoire
		if(stFile->iRefMem == 0 )
		{
			psFileAttributs = NULL;
		}
		else
		{
			// sinon ref saisie
			strcpy(sFileAttributs.aucDirFileSource, (PCHAR)stFile->pszRepLocal);
			strcpy(sFileAttributs.aucDirFileEquipment, (PCHAR)stFile->pszRepEq);
			sFileAttributs.usIoCtrl = stFile->iOperation ;
			psFileAttributs = &sFileAttributs;
		}

		ulStartTickCount =0;
		ulStopTickCount =0;

		ulStartTickCount = GetTickCount();
		
		usErreur = DevIOFile(szMnemo,DEVIO_NO_HANDLE,
							stFile->iTypeAcces,psFileAttributs,
							&sDevIOStatus,&usDevIOState,&sDevIOTime,
							&sDevIOId);

		ulStopTickCount = GetTickCount();

		// etat de l'entite
		stFile->pszEtat = SysAllocStringByteLen(DevIOState2Text(usDevIOState),
							strlen(DevIOState2Text(usDevIOState)));

		// Etat carte
		stFile->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
										strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stFile->pszEtatInterfCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannelInterface),
											strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stFile->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
										strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stFile->pszEtatInterfEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
											strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stFile->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
									strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		// tps de traitement
		stFile->lTpsTraitement = ulStopTickCount -ulStartTickCount;

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPHisto									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Traitement histo										*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stHisto :  structure des param d'histo			*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBHisto(DEVIOEXPHISTO *stHisto)
{
	__try
	{
		return(DevIOEXPHisto(stHisto));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCHisto(DEVIOEXPHISTO *stHisto)
{
	return(DevIOEXPHisto(stHisto));
}
USHORT DevIOEXPHisto(DEVIOEXPHISTO *stHisto)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	_DEVIO_TIME sDevIOTime;
	USHORT usDevIOState;
	_DEVIO_HISTORICAL_ATTRIBUTS sHistoAttributs;
	_PDEVIO_HISTORICAL_ATTRIBUTS psHistoAttributs;
	ULONG  ulStartTickCount,ulStopTickCount; 

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stHisto->pszMnemo );

		// si ref memoire
		if(stHisto->iRefMem == 0 )
		{
			psHistoAttributs = NULL;
		}
		else
		{
			// sinon ref saisie
			strcpy(sHistoAttributs.aucDirFileSource, (PCHAR)stHisto->pszRepLocal);
			strcpy(sHistoAttributs.aucDirFileEquipment, (PCHAR)stHisto->pszRepEq);
			sHistoAttributs.usIoCtrl = stHisto->iOperation ;
			psHistoAttributs = &sHistoAttributs;
		}

		ulStartTickCount =0;
		ulStopTickCount =0;

		ulStartTickCount = GetTickCount();
		
		usErreur = DevIOHistorical(szMnemo,DEVIO_NO_HANDLE,
							stHisto->iTypeAcces,psHistoAttributs,
							&sDevIOStatus,&usDevIOState,&sDevIOTime,
							&sDevIOId);

		ulStopTickCount = GetTickCount();

		// etat de l'entite
		stHisto->pszEtat = SysAllocStringByteLen(DevIOState2Text(usDevIOState),
									strlen(DevIOState2Text(usDevIOState)));

		// Etat carte
		stHisto->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
										strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stHisto->pszEtatInterfCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannelInterface),
												strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stHisto->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
										strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stHisto->pszEtatInterfEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
											strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stHisto->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
									strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		// tps de traitement
		stHisto->lTpsTraitement = ulStopTickCount -ulStartTickCount;

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPScruteMsgInfo							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Lecture d'un message									*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszMsgInfo :  structure msg						*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
BOOL __stdcall DevIOEXPVBScruteMsgInfo(DEVIOEXPMESSAGEVB *stMsgInfo)
{
	__try
	{
		return(DevIOEXPScruteMsgInfo(stMsgInfo));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP BOOL DevIOEXPCScruteMsgInfo(DEVIOEXPMESSAGEVB *stMsgInfo)
{
	return(DevIOEXPScruteMsgInfo(stMsgInfo));
}
BOOL DevIOEXPScruteMsgInfo(DEVIOEXPMESSAGEVB *stMsgInfo)
{
	BOOL	bTrouve = FALSE;
	CHAR   pszSource[LENMNEMO+1];
	USHORT usRid,usTaille,usPriorite ;
	ULONG  ulId;
	USHORT usErreur, usCmpMsg, usRangMsg ;
	PVOID pReqData;
	PDEVIOEXPMESSAGE pstSaveMessage; 

	usCmpMsg=0;
	usErreur = 	MbxQuery(G_szNomBAL,&usCmpMsg);

	// y a t il au moins un message
	if(usCmpMsg >0)
	{
		usRangMsg =1;
		// on va regarder chaque message éventuellement présent pour voir si c'est un message de type
		// information serveur

		usErreur = MbxPeekInfo(G_szNomBAL,
								pszSource,
								&usRid,
								&usTaille,
								&usPriorite,
								&ulId,
								usRangMsg);

		if(!usErreur)
		{
			//on a bien le message, ce qui est préférable...
				
			// est-ce un message d'info (puisqu'on est dans la fonction qui dépile ce type de message !						switch(usRid)

			switch(usRid)
				{	
				case DEVIOEXP_RID_EVT_CLIENT :
				// c'est un message client, le pied on le cherche..
				pReqData = MemAlloc(usTaille);
					

				if(pReqData )
				{
					// Prendre la requête précisée par son ulID unique dans la file
					usErreur = MbxGetId(G_szNomBAL,
										pszSource,
										&usRid,
										pReqData,
										&usTaille,
										&usPriorite,
										ulId);
					
					if(!usErreur)
					{
						// on a notre requête message client issue du MbsSend
						// fournir les infos à VB
						pstSaveMessage = (PDEVIOEXPMESSAGE)pReqData;

						SysFreeString(stMsgInfo->pszMessage);  
						stMsgInfo->pszMessage  = SysAllocStringByteLen(pstSaveMessage->achMessage ,
												strlen(pstSaveMessage->achMessage)+1);


						bTrouve = TRUE;

					}
					MemFree(pReqData);
				}
				break;
			}
		}	
	}
	return bTrouve;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPLibereChaine							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Libere la mem alloue lors d'un SysAllocStringByteLen 	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszMsgInfo :  structure msg						*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
void __stdcall DevIOEXPVBLibereChaine(BSTR ChaineALiberer)
{
	__try
	{
		DevIOEXPLibereChaine(ChaineALiberer);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
// Appel C
DEVIOEXP void DevIOEXPCLibereChaine(BSTR ChaineALiberer)
{
	DevIOEXPLibereChaine(ChaineALiberer);
}
void DevIOEXPLibereChaine(BSTR ChaineALiberer)
{
	// y a t il un pointeur corrrect
	if(ChaineALiberer)
	{
		SysFreeString(ChaineALiberer);
	}
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPOemToChar								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Converti en caract ansi									*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : //		LPSTR : pszChaineOri					*
 *									LPSTR : pszChaineAnsi					*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
BOOL __stdcall DevIOEXPVBOemToChar(LPSTR pszChaineOri, LPSTR pszChaineAnsi)
{
	__try
	{
		return(DevIOEXPOemToChar(pszChaineOri, pszChaineAnsi));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP BOOL DevIOEXPCOemToChar(LPSTR pszChaineOri, LPSTR pszChaineAnsi)
{
	return(DevIOEXPOemToChar(pszChaineOri, pszChaineAnsi));
}
BOOL DevIOEXPOemToChar(LPSTR pszChaineOri, LPSTR pszChaineAnsi)
{
	CHAR	 achChaineOri[MAX_PATH];
	CHAR	 achChaineAnsi[MAX_PATH];
	BOOL	 bRetour = FALSE;

	strcpy(achChaineOri, (PCHAR)pszChaineOri);

	bRetour = OemToChar( (LPCSTR) achChaineOri,(LPTSTR)achChaineAnsi);

	strcpy(pszChaineAnsi, achChaineAnsi);

	return(bRetour);
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPStartEvent							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Lancement d'une famille d'evt							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : iFamillyNumber :  integer							*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBStartEvent(int iFamillyNumber)
{
	__try
	{
		return(DevIOEXPStartEvent(iFamillyNumber));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCStartEvent(int iFamillyNumber)
{
	return(DevIOEXPStartEvent(iFamillyNumber));
}
USHORT DevIOEXPStartEvent(int iFamillyNumber)
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		DevIOStartEvent((USHORT)iFamillyNumber);
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPStopEvent								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Arret d'une famille d'evt								*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : iFamillyNumber :  integer							*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBStopEvent(int iFamillyNumber)
{
	__try
	{
		return(DevIOEXPStopEvent(iFamillyNumber));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCStopEvent(int iFamillyNumber)
{
	return(DevIOEXPStopEvent(iFamillyNumber));
}
USHORT DevIOEXPStopEvent(int iFamillyNumber)
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		DevIOStopEvent((USHORT)iFamillyNumber);
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPDebutMajFiltreEntite					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Debut de la maj du filtre entité						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : BOOL : bFiltreActive								*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBDebutMajFiltreEntite(BOOL bFiltreActive)
{
	__try
	{
		return(DevIOEXPDebutMajFiltreEntite(bFiltreActive));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCDebutMajFiltreEntite(BOOL bFiltreActive)
{
	return(DevIOEXPDebutMajFiltreEntite(bFiltreActive));
}
USHORT DevIOEXPDebutMajFiltreEntite(BOOL bFiltreActive)
{
	USHORT usErreur = DEVIO_OK;
	DWORD	 dwEvent;
	BOOL	bSucces ;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:

		//@@ BG il faut atendre que le sema du traitement des filtres entite soit libre

		// attente du sema
		dwEvent = WaitForSingleObject(g_hsem,0);

		switch(dwEvent)
			{
		case    WAIT_FAILED:
			usErreur = (USHORT)GetLastError();
			break;
		case    WAIT_OBJECT_0:
			usErreur = NO_ERROR;
			break;
		case    WAIT_TIMEOUT:
			usErreur = NO_ERROR;
			break;
		default:
			usErreur = (USHORT)GetLastError();
			break;    
			}
		if (usErreur == NO_ERROR)
		{
			G_bDebutFiltreActive = TRUE;
			G_bFiltreActive = bFiltreActive;

			// si buffer d'entite precedement alloue
			if(G_pstFiltreEntite)
			{
				MemFree(G_pstFiltreEntite);
				G_ulNbFiltreEntite=0;
			}

			//si filtre entite
			if(G_bFiltreActive ) 
			{
				// faire une alloc de 10 entite
				G_pstFiltreEntite = MemAlloc(sizeof(DEVIOEXPFILTREENTITE) * 10);

				if(!G_pstFiltreEntite )
				{
					// Erreur systeme
					usErreur = DEVIO_SYSTEM_ERROR;
				}

			}
			//libère le sémaphore
			bSucces = ReleaseSemaphore(g_hsem,1,NULL);
		}
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPFinMajFiltreEntite					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Fin de la maj du filtre entité							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel :													*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBFinMajFiltreEntite()
{
	__try
	{
		return(DevIOEXPFinMajFiltreEntite());
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCFinMajFiltreEntite()
{
	return(DevIOEXPFinMajFiltreEntite());
}
USHORT DevIOEXPFinMajFiltreEntite()
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:

		G_bDebutFiltreActive = FALSE;
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPMajFiltreEntite						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : maj de la liste filtre entité							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : LONG  : lNbFiltreEntite							*
 *						  LPSTR : Mnemo Entite								*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBMajFiltreEntite(LPSTR szMnemo, long lNbEntite)
{
	__try
	{
		return(DevIOEXPMajFiltreEntite(szMnemo,lNbEntite));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCMajFiltreEntite(LPSTR szMnemo, long lNbEntite)
{
	return(DevIOEXPMajFiltreEntite(szMnemo, lNbEntite));
}
USHORT DevIOEXPMajFiltreEntite(LPSTR szMnemo, long lNbEntite)
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:

		//si le nb d'entite alloue a été atteind
		if(((lNbEntite %10) ==0) && (lNbEntite> 0))
		{
			// Réallouer de la memoire
			G_pstFiltreEntite = MemRealloc(G_pstFiltreEntite , 
				(lNbEntite+10)*sizeof(DEVIOEXPFILTREENTITE));

		}
		// si buffer bien alloue
		if(G_pstFiltreEntite)
		{
			// sauvegarde du mnemo
			strcpy(G_pstFiltreEntite[lNbEntite].szMnemo, (PCHAR)szMnemo);

			G_ulNbFiltreEntite = lNbEntite+1;
		}
		else
		{
			// erreur systeme
			usErreur = DEVIO_SYSTEM_ERROR;
		}

		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}
return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPUnzip									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : dezip fichier 											*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stUnzip :  structure unzip						*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBUnzip(DEVIOEXPUNZIP *stUnzip)
{
	__try
	{
		return(DevIOEXPUnzip(stUnzip));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCUnzip(DEVIOEXPUNZIP *stUnzip)
{
	return(DevIOEXPUnzip(stUnzip));
}
USHORT DevIOEXPUnzip(DEVIOEXPUNZIP *stUnzip)
{
	USHORT usErreur = DEVIO_OK;
	UNZIPCMDSTRUCT  ucs;
	INT				intResultat;
	USHORT			usIdx;
    CHAR            szNomFichierUnzip[MAX_PATH+1];
    CHAR            szCorpsFichierUnzip[MAX_PATH+1];
    CHAR            szExtensionFichierUnzip[MAX_PATH+1];
    CHAR            szFichierUnzipSource[MAX_PATH+1];
    CHAR            szFichierUnzipDesti[MAX_PATH+1];
	CHAR			achFicCible[MAX_PATH+1];
	CHAR			pszFicCible[MAX_PATH+1];
	CHAR			pszRepCible[MAX_PATH+1];
	CHAR			pszRepFicZip[MAX_PATH+1];

	sprintf(achFicCible, "\"%s\"", (PCHAR)stUnzip->pszFicCible );
	strcpy(pszRepCible,(PCHAR)stUnzip->pszRepCible);
	strcpy(pszRepFicZip,(PCHAR)stUnzip->pszRepFicZip);
	strcpy(pszFicCible,(PCHAR)stUnzip->pszFicCible);
	ucs.unzipStructSize = sizeof(UNZIPCMDSTRUCT);
	ucs.function = UNZIP_EXTRACT;
	ucs.lpszZIPFile = (LPSTR)pszRepFicZip ;
	ucs.zInfo = (ZIPINFO FAR *)NULL;
	ucs.lpszFilespec = (LPSTR)achFicCible ;
	ucs.index = -1;
	ucs.lpszDestination = (LPSTR)pszRepCible;
	ucs.freshenFlag = (BOOL)FALSE;
	ucs.updateFlag = (BOOL)FALSE;
	ucs.overWriteFlag = (BOOL)TRUE;
	ucs.quietFlag = (BOOL)FALSE;
	ucs.testFlag = (BOOL)FALSE;
	//ucs.noDirectoryNamesFlag = (BOOL)TRUE;
	ucs.noDirectoryNamesFlag = (BOOL)FALSE;
	ucs.recurseFlag = (BOOL)TRUE;
	//ucs.noDirectoryItemsFlag = (BOOL)TRUE;
	ucs.noDirectoryItemsFlag = (BOOL)FALSE;
	ucs.lpMinorStatus = (FARPROC)NULL;
	ucs.lpMinorUserData = (void FAR *)NULL;
	ucs.lpMajorStatus = (FARPROC)NULL;
	ucs.lpMajorUserData = (void FAR *)NULL;
	ucs.returnCount = 0;
	ucs.lpszReturnString = (LPSTR)NULL;
	ucs.bDiagnostic = (BOOL)TRUE;
	ucs.bLF2CRLFFlag = (BOOL)FALSE;
	ucs.decryptFlag = (BOOL)FALSE;
	ucs.lpszDecryptCode = (LPSTR)NULL;
	ucs.lpMessageDisplay = (FARPROC)NULL;
	ucs.lpMessageDisplayData = (void FAR *)NULL;
	ucs.wUnzipSubOptions = 0;
	ucs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;
	ucs.lResv2 = 0;
	ucs.lpRenameProc = (FARPROC)NULL;
	ucs.lpRenameUserData = (void FAR *)NULL;
	ucs.lpszExtProgTitle = (LPSTR)NULL;
	ucs.lpMemBlock = (void FAR *)NULL;
	ucs.lMemBlockSize = 0;
	ucs.lStartingOffset = 0;

	///////////////////////////////////////////////////////
	// Extraction du fichier :
	intResultat = dunzip((UNZIPCMDSTRUCT FAR *)&ucs);      

    if(intResultat == UE_OK)
    {
        // On renomme le fichier car unzip n'accepte pas les noms de plus de 13 
        // Carctères:

        // Nom du fichier de destination
        sprintf(szFichierUnzipDesti ,"%s\\%s",pszRepCible,pszFicCible);

        // Définition du nom du fichier créé par UnZip
        // Remplacement du '.' par un espace ' '
        strcpy(szNomFichierUnzip,pszFicCible);
        for(usIdx=0;usIdx < MAX_PATH ;usIdx++)
        {
            if(szNomFichierUnzip[usIdx] == '.')
            {
                szNomFichierUnzip[usIdx] = ' ';
            }
        }
        // Soit le coprs du nom du fichier et son extension:
        sscanf(szNomFichierUnzip,"%s%s",szCorpsFichierUnzip,szExtensionFichierUnzip);
        // Le nom du corps est limité à 8 caractères:
        szCorpsFichierUnzip[8] = '\0';
		// L'extension est limitée à 3;
		szExtensionFichierUnzip[3] = '\0';

        // Soit le fichier créé par UnZip:
        sprintf(szFichierUnzipSource,"%s\\%s.%s",
			    pszRepCible,szCorpsFichierUnzip,szExtensionFichierUnzip);

        // On peut alors Renommer le fichier
		rename(szFichierUnzipSource, szFichierUnzipDesti);
    }
	else
	{
		usErreur = DEVIO_NO_OK;
	}
return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPZip									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : zip fichier 											*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stZip :  structure Zip							*	
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBZip(DEVIOEXPZIP *stZip)
{
	__try
	{
		return(DevIOEXPZip(stZip));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCZip(DEVIOEXPZIP *stZip)
{
	return(DevIOEXPZip(stZip));
}
USHORT DevIOEXPZip(DEVIOEXPZIP *stZip)
{
	USHORT usErreur = DEVIO_OK;
	ZIPCMDSTRUCT zcs;
	INT				intResultat;
	CHAR			achRepFicSource[MAX_PATH+1];
	CHAR			pszRepTmp[MAX_PATH+1];
	CHAR			pszRepFicZip[MAX_PATH+1];

	sprintf(achRepFicSource, "\"%s\"", (PCHAR)stZip->pszRepFicSource  );
	strcpy(pszRepFicZip,(PCHAR)stZip->pszRepFicZip);
	strcpy(pszRepTmp,(PCHAR)stZip->pszRepTmp);
	zcs.zipStructSize = sizeof(ZIPCMDSTRUCT);
	zcs.function = ZIP_ADD; 
	zcs.lpszZIPFile = (LPSTR)pszRepFicZip;
	zcs.lpszItemList = (LPSTR)achRepFicSource;
	zcs.lpMajorStatus = (FARPROC)NULL;
	zcs.lpMajorUserData = (void FAR *)NULL;
	zcs.lpMinorStatus = (FARPROC)NULL;
	zcs.lpMinorUserData = (void FAR *)NULL;
	zcs.dosifyFlag = (BOOL)FALSE;
	zcs.recurseFlag = (BOOL)TRUE;
	zcs.compFactor = 5;
	zcs.quietFlag = (BOOL)FALSE;
	//zcs.pathForTempFlag = (BOOL)FALSE;
	zcs.pathForTempFlag = (BOOL)TRUE;
	//zcs.lpszTempPath = (LPSTR)pszRepTmp;
	zcs.lpszTempPath = (LPSTR)NULL;
	zcs.fixFlag = (BOOL)FALSE;
	zcs.fixHarderFlag = (BOOL)FALSE;
	zcs.includeVolumeFlag = (BOOL)FALSE;
	zcs.deleteOriginalFlag = (BOOL)FALSE;
	zcs.growExistingFlag = (BOOL)FALSE;
	zcs.noDirectoryNamesFlag = (BOOL)FALSE;
	zcs.convertLFtoCRLFFlag = (BOOL)FALSE;
	zcs.addCommentFlag = (BOOL)FALSE;
	zcs.lpszComment = (LPSTR)NULL;
	zcs.afterDateFlag = (BOOL)FALSE;
	zcs.lpszDate = (LPSTR)NULL;
	zcs.oldAsLatestFlag = (BOOL)FALSE;
	zcs.includeOnlyFollowingFlag = (BOOL)FALSE;
	zcs.lpszIncludeFollowing = (LPSTR)NULL;
	zcs.excludeFollowingFlag = (BOOL)FALSE;
	zcs.lpszExcludeFollowing = (LPSTR)NULL;
	zcs.noDirectoryEntriesFlag = (BOOL)FALSE;
	zcs.includeSysHiddenFlag = (BOOL)FALSE;
	zcs.dontCompressTheseSuffixesFlag = (BOOL)FALSE;
	zcs.lpszStoreSuffixes = (LPSTR)NULL;
	zcs.bDiagnostic = (BOOL)FALSE;
	zcs.encryptFlag = (BOOL)FALSE;
	zcs.lpszEncryptCode = (LPSTR)NULL;
	zcs.lpMessageDisplay = (FARPROC)NULL;
	zcs.lpMessageDisplayData = (void FAR *)NULL;
	zcs.wMultiVolControl = (WORD)NULL;
	zcs.wZipSubOptions = 1;
	zcs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;
	zcs.lResv2 = 0;
	zcs.lpRenameProc = (FARPROC)NULL;
	zcs.lpRenameUserData = (void FAR *)NULL;
	zcs.lpszExtProgTitle = (LPSTR)NULL;
	zcs.lpMemBlock = (void FAR *)NULL;
	zcs.lMemBlockSize = 0;

	intResultat = dzip((ZIPCMDSTRUCT FAR *)&zcs);

    if(intResultat != UE_OK)
    {
		usErreur = DEVIO_NO_OK;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPAffEvt							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Gestion de l'affichage des evts							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel :	BOOL : TRUE si Affichage sinon FALSE		    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBAffEvt(int iAffEvt)
{
	__try
	{
		return(DevIOEXPAffEvt(iAffEvt));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCAffEvt(int iAffEvt)
{
	return(DevIOEXPAffEvt(iAffEvt));
}
USHORT DevIOEXPAffEvt(int iAffEvt)
{
	USHORT usErreur = DEVIO_OK;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		if(iAffEvt)
		{
			G_bAffEvt = TRUE;
		}
		else
		{
			G_bAffEvt = FALSE;
		}
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPReadDatation							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande de lecture	d'une datation 						*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stReadDatation :  structure des param du readData	*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBReadDatation(DEVIOEXPDATATION *stReadDatation)
{
	__try
	{
		return(DevIOEXPReadDatation(stReadDatation));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCReadDatation(DEVIOEXPDATATION *stReadDatation)
{
	return(DevIOEXPReadDatation(stReadDatation));
}
USHORT DevIOEXPReadDatation(DEVIOEXPDATATION *stReadDatation)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	USHORT usDevIOState;
	ULONG  ulStartTickCount,ulStopTickCount;
	_DEVIO_DAY_TIME_VALUE sDevIODayTime;
	_DEVIO_TIME sDevIOTime;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stReadDatation->pszMnemo );

		memset(&sDevIODayTime,0,sizeof(sDevIODayTime));

		ulStartTickCount =0;
		ulStopTickCount =0;

		ulStartTickCount = GetTickCount();

		usErreur = DevIOReadDayTime(szMnemo,DEVIO_NO_HANDLE,
							stReadDatation->iTypeAcces ,&sDevIODayTime,
							&sDevIOStatus,&usDevIOState,&sDevIOTime,
							&sDevIOId);

		ulStopTickCount = GetTickCount();

		if(usErreur == DEVIO_OK)
		{
			// renseigne la datation
			stReadDatation->iJour = sDevIODayTime.usDay;
			stReadDatation->iMois = sDevIODayTime.usMonth;
			stReadDatation->iAnnee = sDevIODayTime.usYear;
			stReadDatation->iHeure = sDevIODayTime.usHour;
			stReadDatation->iMinute = sDevIODayTime.usMinute;
			stReadDatation->iSeconde = sDevIODayTime.usSecond;

			stReadDatation->iNumJour = sDevIODayTime.usNumDayInWeek;
			stReadDatation->iNumSemaine = sDevIODayTime.usNumWeekInYear;
		}

		// etat de l'entite
		stReadDatation->pszEtat = SysAllocStringByteLen(DevIOState2Text(usDevIOState),
											strlen(DevIOState2Text(usDevIOState)));

		// Etat carte
		stReadDatation->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
												strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stReadDatation->pszEtatInterfCanal = SysAllocStringByteLen(
													DevIOStatus2Text(sDevIOStatus.usChannelInterface),
													strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stReadDatation->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
												strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stReadDatation->pszEtatInterfEq = SysAllocStringByteLen(
													DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
													strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stReadDatation->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
											strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		// tps de traitement
		stReadDatation->lTpsTraitement = ulStopTickCount -ulStartTickCount;
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPWriteDatation							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Demande d'ecriture	d'une datation 						*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stWriteDatation :  structure des param du WriteDat*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBWriteDatation(DEVIOEXPDATATION *stWriteDatation)
{
	__try
	{
		return(DevIOEXPWriteDatation(stWriteDatation));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCWriteDatation(DEVIOEXPDATATION *stWriteDatation)
{
	return(DevIOEXPWriteDatation(stWriteDatation));
}
USHORT DevIOEXPWriteDatation(DEVIOEXPDATATION *stWriteDatation)
{
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];
	_DEVIO_ID sDevIOId;
	_DEVIO_STATUS sDevIOStatus;
	USHORT usDevIOState;
	ULONG  ulStartTickCount,ulStopTickCount;
	_DEVIO_DAY_TIME_VALUE sDevIODayTime;
	_DEVIO_TIME sDevIOTime;

	// suivant le mode de serveur
	switch(G_iModeServer)
	{
	case MODE_LOCAL:
		strcpy(szMnemo, (PCHAR)stWriteDatation->pszMnemo );

		// renseigne la datation
		sDevIODayTime.usDay = stWriteDatation->iJour;
		sDevIODayTime.usMonth =stWriteDatation->iMois;
		sDevIODayTime.usYear = stWriteDatation->iAnnee ;
		sDevIODayTime.usHour = stWriteDatation->iHeure;
		sDevIODayTime.usMinute = stWriteDatation->iMinute;
		sDevIODayTime.usSecond = stWriteDatation->iSeconde;

		sDevIODayTime.usNumDayInWeek = stWriteDatation->iNumJour;
		sDevIODayTime.usNumWeekInYear = stWriteDatation->iNumSemaine;

		ulStartTickCount =0;
		ulStopTickCount =0;

		ulStartTickCount = GetTickCount();

		usErreur = DevIOWriteDayTime(szMnemo,DEVIO_NO_HANDLE,
							stWriteDatation->iTypeAcces ,&sDevIODayTime,
							&sDevIOStatus,&usDevIOState,&sDevIOTime,
							&sDevIOId);

		ulStopTickCount = GetTickCount();

		// etat de l'entite
		stWriteDatation->pszEtat = SysAllocStringByteLen(DevIOState2Text(usDevIOState),
											strlen(DevIOState2Text(usDevIOState)));

		// Etat carte
		stWriteDatation->pszEtatCarte = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usBoard),
													strlen(DevIOStatus2Text(sDevIOStatus.usBoard)));

		// Etat interf canal
		stWriteDatation->pszEtatInterfCanal = SysAllocStringByteLen(
													DevIOStatus2Text(sDevIOStatus.usChannelInterface),
													strlen(DevIOStatus2Text(sDevIOStatus.usChannelInterface)));

		// Etat canal
		stWriteDatation->pszEtatCanal = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usChannel),
												strlen(DevIOStatus2Text(sDevIOStatus.usChannel)));

		// Etat interf eq
		stWriteDatation->pszEtatInterfEq = SysAllocStringByteLen(
													DevIOStatus2Text(sDevIOStatus.usEquipmentInterface),
													strlen(DevIOStatus2Text(sDevIOStatus.usEquipmentInterface)));

		// Etat eq
		stWriteDatation->pszEtatEq = SysAllocStringByteLen(DevIOStatus2Text(sDevIOStatus.usEquipment),
											strlen(DevIOStatus2Text(sDevIOStatus.usEquipment)));

		// tps de traitement
		stWriteDatation->lTpsTraitement = ulStopTickCount -ulStartTickCount;
		break;

	default:
		// pas traiter
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPGetEtatActivite						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Obtient l'etat de l'activite (Inhibe ou pas inhibe)	 	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : structure ActiviteEntite							*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBGetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	__try
	{
		return(DevIOEXPGetEtatActivite(stActiviteEntite));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCGetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	return(DevIOEXPGetEtatActivite(stActiviteEntite));
}
USHORT DevIOEXPGetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	_DEVIO_ID sDevIOId;
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];

	// récupérer tous les adress DB liées à cette données et son
	// identité (Handle, type, num...
	strcpy(szMnemo, (PCHAR)stActiviteEntite->pszMnemo);
	usErreur = DevIOStateInhibit(szMnemo,DEVIO_NO_HANDLE,&sDevIOId) ;
/*
	if(usErreur != DEVIO_NOT_FOUND)
	{
		if(!(sPassport.sMem.psHeader->ulClients & DEVIO_SUSPEND))
		{
			// suspendu
			stActiviteEntite->iEtatActivite = 1;
		}
		else
		{
			// pas suspendu
			stActiviteEntite->iEtatActivite = 0;
		}
	}
*/
	return (usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOEXP										*
 *   Nom Fonction           : DevIOEXPSetEtatActivite						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : place l'etat de l'activite (Inhibe ou pas inhibe)	 	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_OK		: tout s'est bien passe									*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : structure ActiviteEntite							*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOEXPVBSetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	__try
	{
		return(DevIOEXPSetEtatActivite(stActiviteEntite));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOEXP USHORT DevIOEXPCSetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	return(DevIOEXPSetEtatActivite(stActiviteEntite));
}
USHORT DevIOEXPSetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite)
{
	_DEVIO_ID sDevIOId;
	USHORT usErreur = DEVIO_OK;
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];

	// récupérer tous les adress DB liées à cette données et son
	// identité (Handle, type, num...
	strcpy(szMnemo, (PCHAR)stActiviteEntite->pszMnemo);
	if(stActiviteEntite->iEtatActivite )
	{
		//suspend
		usErreur = DevIOSuspend(szMnemo,DEVIO_NO_HANDLE,&sDevIOId);
	}
	else
	{
		// reprise
		usErreur = DevIOResume(szMnemo,DEVIO_NO_HANDLE,&sDevIOId);
	}
	return (usErreur);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPGetAlarmsList( long* pNbAlarms, long* pAdresse )
{
long error;
USHORT usNbAlarms;
PDEVIO_ALARM pAlarm;

	error = DevIOGetAlarmsList( &usNbAlarms, &pAlarm );
	*pNbAlarms = usNbAlarms;
	*pAdresse = (long)pAlarm;

return( error );
}

long __stdcall DevIOEXPVBGetAlarmsList( long* pNbAlarms, long* pAdresse )
{
	__try
	{
		return( DevIOEXPGetAlarmsList( pNbAlarms, pAdresse ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPFreeAlarmsList( long NbAlarms, long address )
{
long error;
PDEVIO_ALARM pAlarm;

	pAlarm = (PDEVIO_ALARM)address;
	error = DevIOFreeAlarmsList( (USHORT)NbAlarms, pAlarm );

return( error );
}

long __stdcall DevIOEXPVBFreeAlarmsList( long NbAlarms, long address )
{
	__try
	{
		return( DevIOEXPFreeAlarmsList( NbAlarms, address ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPSetAlarm( long NumAlarm, long NumInstance, long state, double value  )
{
long error;
DEVIO_ALARM_INSTANCE sInstance;
struct timeb sFTime;

	memset( &sInstance, 0, sizeof( DEVIO_ALARM_INSTANCE ));

	sInstance.num = (USHORT)NumInstance;
	sInstance.sourceValue = value;
	sInstance.state = (USHORT)state;
	ftime( &sFTime );
	sInstance.lastStateChangeTime.ulTimeT = sFTime.time;
	sInstance.lastStateChangeTime.usMs = sFTime.millitm;
	
	error = DevIOSetAlarm( (USHORT)NumAlarm, sInstance );

return( error );
}

long __stdcall DevIOEXPVBSetAlarm( long NumAlarm, long NumInstance, long state, double value )
{
	__try
	{
		return( DevIOEXPSetAlarm( NumAlarm, NumInstance, state, value ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPDeleteAlarmInstance( long NumAlarm, long NumInstance )
{
long error;

	error = DevIODeleteAlarmInstance( (USHORT)NumAlarm, (USHORT)NumInstance );

return( error );
}

long __stdcall DevIOEXPVBDeleteAlarmInstance( long NumAlarm, long NumInstance )
{
	__try
	{
		return( DevIOEXPDeleteAlarmInstance( NumAlarm, NumInstance ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPGetAlarmInstance( long index, long address, long instance, long *pNum, long *pState, double *pValue )
{
long error = DEVIO_OK;
PDEVIO_ALARM pAlarm;

	pAlarm = (PDEVIO_ALARM)address;

	*pNum = pAlarm[index].instances[instance].num;
	*pState = pAlarm[index].instances[instance].state;
	*pValue = pAlarm[index].instances[instance].sourceValue;

return( error );
}

long __stdcall DevIOEXPVBGetAlarmInstance( long index, long address, long instance, long *pNum, long *pState, double *pValue )
{
	__try
	{
		return( DevIOEXPGetAlarmInstance( index, address, instance, pNum, pState, pValue ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module :												*
*	Nom Fonction           :												*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
long __stdcall DevIOEXPGetAlarmDetail( long index, long address, long *pID, long *pNbInstance, 
									   LPSTR name, LPSTR description, LPSTR equipment,
									   long *pSource, long *pCycle, long *pPulse, long *pMask,
									   long *pInf, double *pVInf, long *pSup, double *pVSup, long *pLink )
{
long error = DEVIO_OK;
PDEVIO_ALARM pAlarm;

	pAlarm = (PDEVIO_ALARM)address;

	*pID = pAlarm[index].number;
	*pNbInstance = pAlarm[index].numberOfInstances;
	strcpy( name, pAlarm[index].name );
	strcpy( description, pAlarm[index].description );
	strcpy( equipment, pAlarm[index].equipment );
	*pSource = pAlarm[index].sourceHandle;
	*pCycle = pAlarm[index].cycleType;
	*pPulse = pAlarm[index].pulseType;
	*pMask = pAlarm[index].maskHandle;
	*pInf = pAlarm[index].operator1;
	*pVInf = pAlarm[index].threshold1;
	*pSup = pAlarm[index].operator2;
	*pVSup = pAlarm[index].threshold2;
	*pLink = pAlarm[index].linkOperator;

return( error );
}

long __stdcall DevIOEXPVBGetAlarmDetail( long index, long address, long *pID, long *pNbInstance, 
										 LPSTR name, LPSTR description, LPSTR equipment,
										 long *pSource, long *pCycle, long *pPulse, long *pMask,
										 long *pInf, double *pVInf, long *pSup, double *pVSup, long *pLink )
{
	__try
	{
		return( DevIOEXPGetAlarmDetail( index, address, pID, pNbInstance,
										name, description, equipment,
										pSource, pCycle, pPulse, pMask,
										pInf, pVInf, pSup, pVSup, pLink ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

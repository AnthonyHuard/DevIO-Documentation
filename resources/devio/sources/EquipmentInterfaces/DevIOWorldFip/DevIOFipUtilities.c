/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG - Gif Sur Yvette - Produit déposé APP						    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *	Nom du Module                 : DevIOWorldFip	                        *
 *	Nom du fichier                : DevIOFipUtilities.c						*
 *	Numero de version             : 0.00							        *
 *	Date de derniere modification : 04/02/2003                              *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *	Description :														    *
 *                                                                          *
 *	contient les fonctions utilitaires pour le protocole FIP				*
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 01/06/2002   |   0.00  |  CT    | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 *                                                                          *
 *	Liste des fonctions du fichier :										*
 *                                                                          *
 *                                                                          *
 *                                                                          *
 ****E5**********************************************************************/

#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIOWorldFip.h"

/// pour tests et simulations
ULONG	ulLastTC = 0;

static BOOL bScreenRead = FALSE;
static BOOL bScreenWrite = FALSE;


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOTypeLength								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de calcul de la taille du type d'un objet de la trame			*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOTypeLength(USHORT usType)
{
USHORT	usTaille;

	switch (usType)
	{
	case DEVIO_DATA_BOOL:
		usTaille = sizeof (BOOL);
		break;
	case DEVIO_DATA_BYTE:
		usTaille = sizeof (BYTE);
		break;
	case DEVIO_DATA_UCHAR:
		usTaille = sizeof (UCHAR);
		break;
	case DEVIO_DATA_CHAR:
		usTaille = sizeof (CHAR);
		break;
	case DEVIO_DATA_USHORT:
		usTaille = sizeof (USHORT);
		break;
	case DEVIO_DATA_SHORT:
		usTaille = sizeof (SHORT);
		break;
	case DEVIO_DATA_UINT:
		usTaille = sizeof (UINT);
		break;
	case DEVIO_DATA_INT:
		usTaille = sizeof (INT);
		break;
	case DEVIO_DATA_ULONG:
		usTaille = sizeof (ULONG);
		break;
	case DEVIO_DATA_LONG:
		usTaille = sizeof (LONG);
		break;
	case DEVIO_DATA_FLOAT:
		usTaille = sizeof (FLOAT);
		break;
	case DEVIO_DATA_DOUBLE:
		usTaille = sizeof (DOUBLE);
		break;
	case DEVIO_DATA_ARRAY:
		usTaille = 0;
		break;
	case DEVIO_DATA_STRING:
		usTaille = sizeof (CHAR);
		break;
	default :
		usTaille = 0;
		break;
	}

	return (usTaille);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOThreadFipReception						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de création du thread de réception des variables périodiques	*
*																			*
*																			*
*****************************************************************************/
DWORD WINAPI DevIOThreadFipReception (LPVOID unused)
{
USHORT	usErreur = DEVIO_OK;
DWORD	ExitCode = 0x10;
USHORT	usAdrCarte;


	while (1)
	{
		if (WaitForSingleObject (DevIoContext.hExitInterfaceFIP, 100) == WAIT_OBJECT_0)
			break; // si Exit


		for(usAdrCarte = 0; usAdrCarte <= DevIoContext.usNbMaxContexte; usAdrCarte++)
		{
			if (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip != NULL)
			{
				usErreur = DevIOFipReception (usAdrCarte);
			}
		}

		// ce Sleep conditionne le rafraichissement des sorties: il faut une petite valeur
		Sleep (DevIoContext.usPeriodeMPS);
	
	}

	// un thread en moins
	DevIoContext.usNbThread -= 1 ;
	ExitThread (ExitCode); 	

	return (TRUE);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipReception								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de réception des variables périodiques							*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipReception (USHORT usAdrCarte)
{
USHORT					usErreur = DEVIO_OK;
USHORT					usIdx;
K_FDM_MPS_VAR_DATA_LOC	k_fdm_mps_var_data_loc;	// Trame lecture
USHORT  usCmp,usCmpCycle;
ULONG   ulLastTickCount;	// valeur des ms au cycle précédent
ULONG   ulCurrentTickCount; // idem au cycle courant

	usCmpCycle = 0;

	ulLastTickCount = GetTickCount();

	//pour chaque identifiant périodique, voir si on a reçu qqch (rank débute à 1)
	for (usIdx = N_RANG_MINI; usIdx < DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio; usIdx++)
	{
		if(usIdx == 0 )
		{
			// mesure du cycle, toute variable confondue
			ulCurrentTickCount = GetTickCount();
			
			if(DevIoContext.bScreen)
				printf ("\n Cycle = %lu ms", ulCurrentTickCount - ulLastTickCount);
	
			// pour mesure du cycle suivant à venir : instant de départ..
			ulLastTickCount = ulCurrentTickCount ;
		}

		if (DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Type.RQa != MPS_RQA)
		{
			// on est en variable à lire
			memset (&k_fdm_mps_var_data_loc, 0, sizeof(K_FDM_MPS_VAR_DATA_LOC));

			if (kfdm_mps_var_read_loc ( DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
										DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
										DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank,
										&k_fdm_mps_var_data_loc
										) == FALSE)
			{
				usErreur = DEVIO_NO_OK; // erreur appel primitive FIP
				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_mps_var_read_loc CARTE:%u AELE:%u ID:%x RANK:%u \n",
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank
							);
				}

				if (bScreenRead == TRUE)
				{
					printf ("\nErreur lecture: Identifiant %x, AE/LE %u, Taille %u,  ",
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length);
				}
				
			}
			else
			{
				if (DevIoContext.bScreen)
				{
					printf ("\n %u kfdm_mps_var_read_loc CARTE:%u AELE:%u ID:%x RANK:%u  Report:%u \n",
							usCmpCycle++,
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank,
							k_fdm_mps_var_data_loc.Status.Report
							);

					if (!k_fdm_mps_var_data_loc.Status.Report)
					{
						printf ("\n Donnees: ");
						for(usCmp = 0 ; usCmp < k_fdm_mps_var_data_loc.Datas.Pdu_Length;usCmp++)
						{
							printf ("%u[%x] ",
									usCmp,
									k_fdm_mps_var_data_loc.Datas.FBuffer[usCmp]
									);
						}
					}
					else
					{
						printf ("\n %u Report:%u Non_Significant:%u Promptness_false:%u Refresment_false:%u Signifiance_status_false:%u",						
								usCmpCycle++,
								(INT)k_fdm_mps_var_data_loc.Status.Report,
								(INT)k_fdm_mps_var_data_loc.Status.Non_Significant,
								(INT)k_fdm_mps_var_data_loc.Status.Promptness_false,
								(INT)k_fdm_mps_var_data_loc.Status.Refresment_false, 
								(INT)k_fdm_mps_var_data_loc.Status.Signifiance_status_false
								);
					}
				}

				if (bScreenRead == TRUE)
				{
					printf ("\nLECTURE: Identifiant %x, AE/LE %u, Taille %u,  ",
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length);

					for(usCmp = 0 ; usCmp < DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length; usCmp++)
					{
						printf ("%u[%x] ", usCmp, k_fdm_mps_var_data_loc.Datas.FBuffer[usCmp]);
					}

				}
			}
		}
		else
		{
			// on est en variable à écrire
			if (kfdm_mps_var_write_loc (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
										DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
										DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank,
										DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length,
										&DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].achTrameEcriture
										) == FALSE)
			{
				usErreur = DEVIO_NO_OK; // erreur appel primitive FIP
				if (DevIoContext.bScreen)
				{
					printf ("\n %u Erreur kfdm_mps_var_write_loc CARTE:%u AELE:%u ID:%x RANK:%u",
							usCmpCycle,
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank
							);
				}

				if (bScreenWrite == TRUE)
				{
					printf ("\nErreur ecriture: Identifiant %x, AE/LE %u, taille %u,  ",
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length);
				}

				
			}
			else
			{
				if (DevIoContext.bScreen)
				{
					printf("\n %u kfdm_mps_var_write_loc CARTE:%u AELE:%u ID:%x RANK:%u",
							usCmpCycle++,
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank
							);

					printf ("\n Donnees: ");
					for(usCmp = 0; usCmp < DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length; usCmp++)
					{
						printf ("%u[%x] ",
								usCmp,
								DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].achTrameEcriture[usCmp]
								);
					}
				}

				if (bScreenWrite == TRUE)
				{
					printf ("\nECRITURE: Identifiant %x, AE/LE %u, taille %u,  ",
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length);

					for(usCmp = 0 ; usCmp < DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Var_Length; usCmp++)
					{
						printf ("%u[%x] ", usCmp, DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].achTrameEcriture[usCmp]);
					}

				}
			}
		}
	}

	// debug
	if (bScreenWrite == TRUE)
	{
		bScreenWrite = FALSE;
		printf ("\n");
	}

	if (bScreenRead == TRUE)
	{
		bScreenRead = FALSE;
		printf ("\n");
	}


	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOThreadVarFipSynchro						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de création du thread de la variable de synchro				*
*																			*
*																			*
*****************************************************************************/
DWORD WINAPI DevIOThreadVarFipSynchro (LPVOID unused)
{
DWORD						ExitCode = 0xFD;
BOOL						bSucces;
KFDM_ABSTRACT_SYNCHRO_TYPE	sInternalInfos;		// struct Internal Infos
USHORT						usIdxCarte;	// index carte FIP
DWORD						dwIoComplete;


	// on lance a l'init ce thread: on réserve le sémaphore createthread qui sera utile à la fct "CallBack"
	// DevIoFipCompletionRoutineSynchro de kfdm_mps_var_synchronize

	for (;;) // boucle infinie
	{
		// le thread est déclanché toute les 100 ms. On se place en attente du signal 
		// indiquant la demande d'arrêt de l'interface DEVIO FIP cf main()
		if (WaitForSingleObject (DevIoContext.hExitInterfaceFIP, 100) == WAIT_OBJECT_0)
			// si on interromp le thread
			break;		//  si hExitInterfaceFIP a été positionné, on sort du For infini.

		for (usIdxCarte = NBMIN_CONTEXTE; usIdxCarte <= DevIoContext.usNbMaxContexte; usIdxCarte++)
		{
		   if (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip != INVALID_HANDLE_VALUE)
		   {
				bSucces = kfdm_mps_var_synchronize (
							DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip,
							&sInternalInfos,					// must be residant during wait
							DevIOFipCompletionRoutineSynchro	// adr completion routine 
							);

				if (!bSucces)
				{
					// erreur : on ne peut recevoir la variable synchro
					// positionner une variable interne, liée à la carte.

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_mps_var_synchronize Carte:%u", usIdxCarte);
				}
				else
				{
					dwIoComplete = SleepEx (TIME_OUT_MAX,	// time-out interval in milliseconds  
											TRUE 	// early completion flag 
											);
					  
					if (dwIoComplete  == WAIT_IO_COMPLETION )
					{
						// la variable synchro a été lue et cela a entrainer l'appel de
						//  DevIoFipCompletionRoutineSynchro qui a fait sortir du SleepEx
					}
					else 
					{
						// time out sur SleepEx sans détection de la variable Synchro
						// positionner une variable interne, liée à la carte.

						if (DevIoContext.bScreen)
							printf ("\n Variable de synchro non détectée Carte:%u", usIdxCarte);

					}
				}
			}
		}
	}

	// un thread en moins
	DevIoContext.usNbThread -= 1 ;
	ExitThread (ExitCode); 	

return (TRUE) ; 
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipCompletionRoutineSynchro				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Thread de reception de la variable de synchro							*
*																			*
*																			*
*****************************************************************************/
VOID WINAPI DevIOFipCompletionRoutineSynchro ( 
	DWORD			dwErrorCode,	// completion code 
	DWORD			dwCompteRendu,	// number of bytes transferred 
	LPOVERLAPPED	lpOverlapped 	// pointer to structure with I/O information  
	)
{
USHORT	usErreur = DEVIO_OK;
ULONG	ulCurrentTC = 0;

	switch (dwCompteRendu)
	{
	case FIP_VAR_SYNCHRO_CORRECT:
		// recu variable de SYNCHRO 
		break;

	case FIP_VAR_SYNCHRO_INVALID:
		// variable de synchro invalide
		usErreur = DEVIO_TIMEOUT_RESPONSE;
		break;

	case FIP_VAR_SYNCHRO_LOST:
		// variable de synchro perdue
		usErreur = DEVIO_SYSTEM_ERROR;
		break;

	default:
		usErreur = DEVIO_NO_OK;
		break;
	}


	if (DevIoContext.bScreen)
	{
		ulCurrentTC = GetTickCount();
		printf ("\n Conpte Rendu synchro: %u  Cycle: %lu ms",
				dwCompteRendu,
				ulCurrentTC - ulLastTC );
		ulLastTC = ulCurrentTC;
	}


	PulseEvent (DevIoContext.hEventVarSynchro);

}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipContext								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de création du handle de la carte								*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipContext (USHORT usAdrEqpt)
{
USHORT usErreur = DEVIO_OK;

	DevIoContext.pCarteFip[usAdrEqpt].hHandleCarteFip = 0;

	// Adresse de l'équipement au sens DevIO devient un Handle de la carte
	DevIoContext.pCarteFip[usAdrEqpt].hHandleCarteFip = kfdm_create_contexte (usAdrEqpt);

	if (DevIoContext.pCarteFip[usAdrEqpt].hHandleCarteFip == INVALID_HANDLE_VALUE)
	{
		DevIoContext.pCarteFip[usAdrEqpt].hHandleCarteFip = NULL;
		usErreur = DEVIO_NO_OK;
		
		if (DevIoContext.bScreen)
			printf ("\n Erreur kfdm_create_context Carte:%u", usAdrEqpt);

	}
	else
	{
		if (DevIoContext.bScreen)
			printf ("\n Handle de la carte %u ok: %lu",
					usAdrEqpt,
					DevIoContext.pCarteFip[usAdrEqpt].hHandleCarteFip );

	}
	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipModeList								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	cherche les incompatibilite entre mode de fonctionnement du reseau		*
*	et unite de temps
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipModeList (USHORT usMode, USHORT *usTimeTSlot)
{
USHORT usFipMode;


	switch (usMode)
	{
	case 1:
		*usTimeTSlot = TIME_T_SLOT_100;
		usFipMode = WORLD_FIP_31;
		
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_31 TIME_T_SLOT_100");
		break;

	case 2:
		*usTimeTSlot = TIME_T_SLOT_100;
		usFipMode = FIP_31;
		if(DevIoContext.bScreen)
			printf("\n FIP_31 TIME_T_SLOT_100");
		break;

	case 3:
		*usTimeTSlot = TIME_T_SLOT_400;
		usFipMode = WORLD_FIP_31;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_31 TIME_T_SLOT_400");
		break;

	case 4:
		*usTimeTSlot = TIME_T_SLOT_400;
		usFipMode = FIP_31;
		if(DevIoContext.bScreen)
			printf("\n FIP_31 TIME_T_SLOT_400");
		break;

	case 5:
		*usTimeTSlot = TIME_T_SLOT_1000;
		usFipMode = WORLD_FIP_31;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_31 TIME_T_SLOT_1000");
		break;

	case 6:
		*usTimeTSlot = TIME_T_SLOT_1000;
		usFipMode = FIP_31;
		if(DevIoContext.bScreen)
			printf("\n FIP_31 TIME_T_SLOT_1000");
		break;

	case 7:
		*usTimeTSlot = TIME_T_SLOT_4000;
		usFipMode = WORLD_FIP_31;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_31 TIME_T_SLOT_100");
		break;

	case 8:
		*usTimeTSlot = TIME_T_SLOT_4000;
		usFipMode = FIP_31;
		if(DevIoContext.bScreen)
			printf("\n FIP_31 TIME_T_SLOT_4000");
		break;

	case 9:
		*usTimeTSlot = TIME_T_SLOT_62;
		usFipMode = FAST_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n FAST_FIP_1000 TIME_T_SLOT_62");
		break;

	case 10:
		*usTimeTSlot = TIME_T_SLOT_62;
		usFipMode = SLOW_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n SLOW_FIP_1000 TIME_T_SLOT_62");
		break;

	case 11:
		*usTimeTSlot = TIME_T_SLOT_62;
		usFipMode = WORLD_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_1000 TIME_T_SLOT_62");
		break;

	case 12:
		*usTimeTSlot = TIME_T_SLOT_250;
		usFipMode = FAST_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n FAST_FIP_1000 TIME_T_SLOT_250");
		break;

	case 13:
		*usTimeTSlot = TIME_T_SLOT_250;
		usFipMode = SLOW_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n SLOW_FIP_1000 TIME_T_SLOT_250");
		break;

	case 14:
		*usTimeTSlot = TIME_T_SLOT_250;
		usFipMode = WORLD_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_1000 TIME_T_SLOT_250");
		break;

	case 15:
		*usTimeTSlot = TIME_T_SLOT_625;
		usFipMode = FAST_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n FAST_FIP_1000 TIME_T_SLOT_625");
		break;

	case 16:
		*usTimeTSlot = TIME_T_SLOT_625;
		usFipMode = SLOW_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n SLOW_FIP_1000 TIME_T_SLOT_625");
		break;

	case 17:
		*usTimeTSlot = TIME_T_SLOT_625;
		usFipMode = WORLD_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_1000 TIME_T_SLOT_625");
		break;

	case 18:
		*usTimeTSlot = TIME_T_SLOT_2500;
		usFipMode = FAST_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n FAST_FIP_1000 TIME_T_SLOT_2500");
		break;

	case 19:
		*usTimeTSlot = TIME_T_SLOT_2500;
		usFipMode = SLOW_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n SLOW_FIP_1000 TIME_T_SLOT_2500");
		break;

	case 20:
		*usTimeTSlot = TIME_T_SLOT_2500;
		usFipMode = WORLD_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_1000 TIME_T_SLOT_2500");
		break;

	case 21:
		*usTimeTSlot = TIME_T_SLOT_50;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_50");
		break;

	case 22:
		*usTimeTSlot = TIME_T_SLOT_50;
		usFipMode = WORLD_FIP_5000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_5000 TIME_T_SLOT_50");
		break;

	case 23:
		*usTimeTSlot = TIME_T_SLOT_50;
		usFipMode = FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n FIP_2500 TIME_T_SLOT_50;");
		break;

	case 24:
		*usTimeTSlot = TIME_T_SLOT_50;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_50");
		break;

	case 25:
		*usTimeTSlot = TIME_T_SLOT_200;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_200");
		break;

	case 26:
		*usTimeTSlot = TIME_T_SLOT_200;
		usFipMode = WORLD_FIP_5000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_5000 TIME_T_SLOT_200");
		break;

	case 27:
		*usTimeTSlot = TIME_T_SLOT_200;
		usFipMode = FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n FIP_2500 TIME_T_SLOT_200");
		break;

	case 28:
		*usTimeTSlot = TIME_T_SLOT_200;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_200");
		break;

	case 29:
		*usTimeTSlot = TIME_T_SLOT_500;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_500");
		break;

	case 30:
		*usTimeTSlot = TIME_T_SLOT_500;
		usFipMode = WORLD_FIP_5000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_5000 TIME_T_SLOT_500");
		break;

	case 31:
		*usTimeTSlot = TIME_T_SLOT_500;
		usFipMode = FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n FIP_2500 TIME_T_SLOT_500");
		break;

	case 32:
		*usTimeTSlot = TIME_T_SLOT_500;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_500");
		break;

	case 33:
		*usTimeTSlot = TIME_T_SLOT_2000;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_2000");
		break;

	case 34:
		*usTimeTSlot = TIME_T_SLOT_2000;
		usFipMode = WORLD_FIP_5000;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_5000 TIME_T_SLOT_2000");
		break;

	case 35:
		*usTimeTSlot = TIME_T_SLOT_2000;
		usFipMode = FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n FIP_2500 TIME_T_SLOT_2000");
		break;

	case 36:
		*usTimeTSlot = TIME_T_SLOT_2000;
		usFipMode = WORLD_FIP_2500;
		if(DevIoContext.bScreen)
			printf("\n WORLD_FIP_2500 TIME_T_SLOT_2000");
		break;

	default :
		// reprend les valeurs par defaut
		*usTimeTSlot = TIME_T_SLOT_250;
		usFipMode = SLOW_FIP_1000;
		if(DevIoContext.bScreen)
			printf("\n SLOW_FIP_1000 TIME_T_SLOT_250");
		break;
	}

	return (usFipMode);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipAffichage								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction retournant le code de la dernière erreur survenue du thread	*
*																			*
*																			*
*****************************************************************************/
VOID DevIOFipAffichage (VOID)
{
CHAR	cTouche;


	cTouche = getch ();

	switch (cTouche)
	{
	case 68: // D
	case 100: // d
		// reactivation de l'affichage si desactive
		if (DevIoContext.bScreen == FALSE)
		{
			DevIoContext.bScreen = TRUE;
		}
		else
		{
			// desactivation si actif
			DevIoContext.bScreen = FALSE;
		}
		break;

	case 82: // R
	case 114: // r
		// on ne veut plus que les lectures
		if (DevIoContext.bScreen == FALSE)
		{
			bScreenRead = TRUE;
		}

		break;

	case 87: // W
	case 119: // w
		// on ne veut plus que les ecritures
		if (DevIoContext.bScreen == FALSE)
		{
			bScreenWrite = TRUE;
		}
		break;

	case 27: // Esc

	default:
		break;
	}
	
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipUtilities								*
*	Nom Fonction			: DevIOFipGetLastError							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction retournant le code de la dernière erreur survenue du thread	*
*																			*
*																			*
*****************************************************************************/
DWORD DevIOFipGetLastError()
{
	return GetLastError();
}




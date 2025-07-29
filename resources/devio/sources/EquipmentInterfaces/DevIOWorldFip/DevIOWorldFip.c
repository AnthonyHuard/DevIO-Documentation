/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG - Gif Sur Yvette - Produit déposé APP						    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *	Nom du Module                 : DevIOWorldFip	                        *
 *	Nom du fichier                : DevIOWorldFip.c							*
 *	Numero de version             : 0.00							        *
 *	Date de derniere modification : 04/02/2003                              *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *	Description :														    *
 *                                                                          *
 *	Protocole interface équipement pour les cartes FIP						*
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

#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      
#include <stdlib.H>			// fonction utilitaire
#include <stdio.H>			// les entrées sorties
#include <string.H>			// traitement des chaînes
#include <io.h>
#include <time.h>			// traitement de la date et de l'heure
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "nsecure.h"		// pour la licence

#include "DevIOCreateThread.h"
#include "DevIOWorldFip.h"	// entete du protocole


DWORD	dwParametre[NBMAX_THREAD] = {0L, 0L}; // 2 threads: synchro, réception

DEVIO_CONTEXT DevIoContext;


/****************************************************************************
/*	TESTS BA
/****************************************************************************/

const LIST_ELEMENT L0[] = {DEF_ID_SYNCHRO, ID_DAT};
const LIST_ELEMENT L2[] = {0, ID_MSG};

const LIST_ELEMENT L1[] = {1303, ID_DAT, 1559, ID_DAT};

PTR_LISTS Listes_BA[] =
{ 
	(Ushort) sizeof(L0), (LIST_ELEMENT*) L0,
	(Ushort) sizeof(L1), (LIST_ELEMENT*) L1,
	(Ushort) sizeof(L2), (LIST_ELEMENT*) L2
};


/****************************************************************************
/*	DEFINITIONS POUR BUS ARBITREUR
/****************************************************************************/

LIST_ELEMENT psListID[NBMAX_ID_BA] = {DEF_ID_SYNCHRO, ID_DAT};

const PTR_INSTRUCTIONS Prg_BA[] =
{ 
	SEND_LIST   , 0 ,
	SEND_LIST   , 1 ,
	SEND_LIST   , 2 ,
 	TEST_P		, 0 ,
	SEND_APER	, 100 MILLISECONDES,
	SEND_MSG	, 100 MILLISECONDES,
	BA_WAIT		, 100 MILLISECONDES,
	NEXT_MACRO	, 0 
};


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOWorldFip									*
*	Nom Fonction			: DevIOFipInterfaceEqptInitialisation			*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Initialisation de l'interface équipement du protocole WorldFIP			*
*																			*
*																			*
*****************************************************************************/
USHORT	DevIOFipInterfaceEqptInitialisation (PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT						usErreur = DEVIO_OK;
USHORT						usIdx, usIdxAELE;
BOOL						bInitializeNetwork = FALSE;
CHAR						chVersion;
K_BA_INF_STATUS				k_ba_inf_status;
FDM_GENERIC_TIME_DEFINITION fdm_generic_time_definition;
USHORT						usTimeTSlot = 0;

FDM_XAE	Var_Synchro = { 
						{ 0, IMAGE_NR_POSITION, VAR_SYNCHRO, 0, 0, 0, 0, 0, 0, 0},
						DEF_ID_SYNCHRO, 0, 0, 0, 0,
						{NULL, NULL, NULL, NULL, NULL} };


	// demande de visu ou non des traces
	DevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;

	if (DevIoContext.bScreen)
	{
		printf("\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
		printf("\n Data Base :  <%s> ", pInit->pszDataBase);
		printf("\n Board     :  <%s> ", pInit->sBoard.sHeader.aucName);
		printf("\n			 :  <%s> ", pInit->sBoard.aucParameters);				
		printf("\n			 :  <%s> ", pInit->sBoard.aucAddress);	
		printf("\n			 :  <%s> ", DevIOBoardType2Text(pInit->sBoard.usType));	
		printf("\n Interface :  <%s> - H(%lu) - N(%u) ", 
					pInit->sEquipmentInterface.sHeader.aucName,
					pInit->sEquipmentInterface.sHeader.hHandle,
					pInit->usInterfaceNumber);
		printf("\n           :  <%s> ", pInit->sEquipmentInterface.aucDirFile);
		printf("\n			 :  <%u> ", pInit->sEquipmentInterface.usNbMaxServices);
		printf("\n			 :  <%s> ", pInit->sEquipmentInterface.aucSlaves);
		printf("\n			 :  <%lu> ", pInit->sEquipmentInterface.ulTimeOut);
		printf("\n			 :  <%u> ", pInit->sEquipmentInterface.usMaxRetry);
		printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);
	}


	// initialisation des statuts en retour
	pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipment = DEVIO_OK;


	// init des handle exit, event et nb de thread
	DevIoContext.hEventVarSynchro = 0;
	DevIoContext.hExitInterfaceFIP = 0;
	DevIoContext.usNbThread = 0;
	DevIoContext.hEventVarSynchro = CreateEvent (NULL, TRUE, FALSE, NULL);
	DevIoContext.hExitInterfaceFIP = CreateEvent (NULL, TRUE, FALSE, NULL);

	// init de identifiants de thread
	for (usIdx = 0; usIdx < NBMAX_THREAD; usIdx++)
	{
		ThreadId[usIdx] = 0;
	}

	// renseignement de la struct de config pour le reseau
	sConfig.U_soft.Mode = DevIOFipModeList (DevIoContext.usFipMode, &usTimeTSlot);
	sConfig.U_soft.TSlot = usTimeTSlot;
	sConfig.U_hard.MySegment = 0;
	sConfig.U_ident.Vendor_Name = VENDOR_NAME;
	sConfig.U_ident.Model_Name = MODEL_NAME;
	chVersion = REVISION;
	sConfig.U_ident.Revision = &chVersion;
	sConfig.U_ident.Vendor_Field = VENDOR_FIELD;

	// init struct FIP si Bus Arbitreur à configurer
	if (DevIoContext.bBusArbitreur == TRUE)
	{
		memset ((FDM_GENERIC_TIME_DEFINITION*) &fdm_generic_time_definition, 0, sizeof (fdm_generic_time_definition));

		// init de la gestion de l'horloge					
		fdm_generic_time_definition.With_Choice_Producer = fdm_true;
		fdm_generic_time_definition.With_MPS_Var_Produced = fdm_true;
		fdm_generic_time_definition.Channel_Nr = CHANNEL_NR;
	}


	// init de la config des cartes [1,20] et du protocole
	for (usIdx = NBMIN_CONTEXTE; usIdx <= DevIoContext.usNbMaxContexte; usIdx++)
	{
		// init du handle de la carte
		usErreur = DevIOFipContext (usIdx);

		if (!usErreur)
		{
			// init du réseau FIP de la carte
			sConfig.U_hard.K_PHYADR = (UCHAR) DevIoContext.usSubscriber; // n° abonné

			if (kfdm_initialize_network (	DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
											&sConfig.U_soft,
											&sConfig.U_hard,
											&sConfig.U_ident
										) == FALSE)
			{
				// erreur appel primitive FIP ou réseau déjà initialisé
				bInitializeNetwork = TRUE;

				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_initialize_network Carte:%u", usIdx);
				}

				//CT 7/4/03
				// ajout pour eviter arret et redemarrage du driver FIP,
				// necessaire lorsque l'interface n'a pas ete quittee proprement

				// on tente l'arret du reseau du precedent lancement de l'interface
				if (kfdm_stop_network (DevIoContext.pCarteFip[usIdx].hHandleCarteFip)
					== TRUE)
				{
					if (DevIoContext.bScreen)
					{
						printf ("\n Arret du reseau du precedent lancement !", usIdx);
					}

					// plus d'erreur
					bInitializeNetwork = TRUE;

					// maintenant, on peut intialiser de nouveau le reseau
					if (kfdm_initialize_network (	DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
													&sConfig.U_soft,
													&sConfig.U_hard,
													&sConfig.U_ident
												) == FALSE)
					{
						// cette fois ci, c'est vraiment une erreur !
						bInitializeNetwork = TRUE;

						if (DevIoContext.bScreen)
						{
							printf ("\n Erreur kfdm_initialize_network Carte:%u", usIdx);
						}
					}
					else
					{
						// plus d'erreur
						bInitializeNetwork = FALSE;

						if (DevIoContext.bScreen)
						{
							printf ("\n reseau carte %u finalement cree", usIdx);
						}
					}
				}
				else
				{
					// il s'agit effectivement d'une erreur
					bInitializeNetwork = TRUE;
				}
				
				if (bInitializeNetwork == TRUE)
				{
					// ne renvoie pas l'erreur: sera renvoyée par les pb de lancement du BA
					usErreur = DEVIO_OK;

					pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_26;
				}
				//CT 7/4/03 fin correctif

			}
			else
			{
				if (DevIoContext.bScreen)
				{
					printf ("\n reseau carte %u ok", usIdx);
				}

			}

			// init du Bus Arbitreur si demandé
			if (DevIoContext.bBusArbitreur == TRUE)
			{

				psListID[0].ID = 1303;
				psListID[0].Frame_Code = ID_DAT;
				psListID[1].ID = 1559;
				psListID[1].Frame_Code = ID_DAT;
				Listes_BA[1].List_Size = 2 * sizeof (LIST_ELEMENT);
				Listes_BA[1].Ptr_List_Element = psListID;


				// paramétrage du BA 
				if ((kfdm_ba_set_parameters (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
											OPTIMIZE_2,
											MAX_VALUE_SUBSCRIBER,
											MAX_VALUE_PRIORITY
											) ) == FALSE)
				{
					// erreur appel primitive FIP (pas de pb avec Initialize Network)
					usErreur = DEVIO_DISCONNECTION;
					pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_27;
					pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_DISCONNECTION;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_ba_set_parameters Carte:%u", usIdx);

				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Parametres BA OK Carte:%u", usIdx);

				}


				// création BA
				if (Bus_Arbitrator__CREATE (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
											RANG_BA,
											LABEL_BA,
											Listes_BA,
											Prg_BA
											) == FALSE)
				{
					// erreur appel primitive FIP ou Initialize Network a renvoyé FALSE
					if (bInitializeNetwork == TRUE)
					{
						usErreur = DEVIO_OK; //pas d'erreur

						if (DevIoContext.bScreen)
							printf ("\n Creation BA OK Carte:%u Rang:%u", usIdx, RANG_BA);

					}
					else
					{	
						usErreur = DEVIO_DISCONNECTION; // erreur appel primitive FIP
						pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_28;

						// c'est une vraie erreur
						pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_DISCONNECTION;
						

						if (DevIoContext.bScreen)
							printf ("\n Erreur Bus_Arbitrator__CREATE Carte:%u Rang:%u", usIdx, RANG_BA);

					}

				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Creation BA OK Carte:%u Rang:%u", usIdx, RANG_BA);

				}

				// démarrage BA
				if ((kfdm_ba_start (DevIoContext.pCarteFip[usIdx].hHandleCarteFip, RANG_BA)) == FALSE)
				{
					// erreur appel primitive FIP (pas de pb avec Initialize Network)
					usErreur = DEVIO_DISCONNECTION;
					pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_29;
					pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_DISCONNECTION;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_ba_start Carte:%u Rang:%u", usIdx, RANG_BA);

				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n demarrage BA OK Carte:%u Rang:%u", usIdx, RANG_BA);

				}

				// lecture de l'état du BA de la station
				if (kfdm_ba_status (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
									&k_ba_inf_status) == FALSE )
				{
					// erreur appel primitive FIP (pas de pb avec Initialize Network)
					usErreur = DEVIO_DISCONNECTION;
					pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_16;
					pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_DISCONNECTION;
				}


				if (kfdm_generic_time_initialize (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
													&fdm_generic_time_definition) == FALSE)
				{
					// erreur appel primitive FIP ou Initialize Network a renvoyé FALSE
					if (bInitializeNetwork == TRUE)
					{
						usErreur = DEVIO_OK; // pas d'erreur
						if (DevIoContext.bScreen)
							printf ("\n Initialisation generic time BA OK Carte:%u", usIdx);
					}
						
					else
					{
						usErreur = DEVIO_DISCONNECTION; // erreur appel primitive FIP
						pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_21;

						// c'est une vraie erreur
						pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_DISCONNECTION;


						if (DevIoContext.bScreen)
							printf ("\n Erreur kfdm_generic_time_initialize Carte:%u", usIdx);

					}
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Initialisation generic time BA OK Carte:%u", usIdx);

				}
			}
		}
		else
		{
			usErreur = DEVIO_ERROR_LOAD;
			// erreur creation contexte (handle de carte)
			pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_1;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		}

		// création des services AE/LE
		if (!usErreur)
		{
			for (usIdxAELE = 0; usIdxAELE < DevIoContext.usNbMaxAELE; usIdxAELE++)
			{
				if (kfdm_ae_le_create (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
										usIdxAELE,
										NBMAX_ID_FIP_AELE) == FALSE)
				{
					usErreur = DEVIO_NO_DATA; // erreur appel primitive FIP
					pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_2;
					pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_DATA;

					if (DevIoContext.bScreen)
							printf ("\n Erreur kfdm_ae_le_create Carte:%u AE/LE:%u", usIdx, usIdxAELE);

					// service non créé donc non démarré
					DevIoContext.pCarteFip[usIdx].bServiceAELE[usIdxAELE] = FALSE;
				}
				else
				{
					if (DevIoContext.bScreen)
							printf ("\n Creation service AELE %u Carte:%u ", usIdxAELE, usIdx);
				
					// service ae/le créé mais on ne le démarre pas
					DevIoContext.pCarteFip[usIdx].bServiceAELE[usIdxAELE] = FALSE;

					// on créé les variables de synchro dans les services ae/le
					Var_Synchro.ID = DevIoContext.usIdSynchro;

					if (kfdm_mps_var_create (DevIoContext.pCarteFip[usIdx].hHandleCarteFip,
											usIdxAELE,
											&Var_Synchro) == FALSE)
					{
						usErreur = DEVIO_BAD_CONFIG; // erreur appel primitive FIP
						pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_8;
						pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;


						if (DevIoContext.bScreen)
							printf ("\n Erreur kfdm_mps_var_create IdSynchro %u Carte:%u AE/LE:%u",
									DevIoContext.usIdSynchro,
									usIdx,
									usIdxAELE );
					}
					else
					{
						if (DevIoContext.bScreen)
							printf ("\n Creation variable synchro OK Carte:%u AE/LE:%u IdSynchro:%u",
									usIdx,
									usIdxAELE,
									DevIoContext.usIdSynchro );
					}

				}
			}
		}


		// init des compteurs de variables pour chaque carte
		DevIoContext.pCarteFip[usIdx].usCptVarConso = 0;
		DevIoContext.pCarteFip[usIdx].usCptVarProd = 0;
		DevIoContext.pCarteFip[usIdx].usCptVarPerio = 1;

	}


	if (!usErreur)
	{
		// on lance les threads: en lecture des variables SYNCHRO : un thread pour toutes les cartes

		ThreadId[DevIoContext.usNbThread] = DevIOCreateThread(
														NULL,
														0,
														DevIOThreadVarFipSynchro,
														&dwParametre[DevIoContext.usNbThread],
														0,
														&dwThreadId[DevIoContext.usNbThread]
														);

		if (ThreadId[DevIoContext.usNbThread] == NULL)
		{
			usErreur = DEVIO_BAD_OBJECT; // problème création thread var synchro
			pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_22;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_OBJECT;

			if (DevIoContext.bScreen)
				printf ("\n Erreur creation thread variable synchro Id:%u", DevIoContext.usNbThread);

		}
		else
		{
			if (DevIoContext.bScreen)
				printf ("\n Creation thread variable synchro OK Id:%u", DevIoContext.usNbThread);
			
			DevIoContext.usNbThread += 1; // un thread en plus
		}


		// creation du thread de reception des variables périodiques pour le refresh
		ThreadId[DevIoContext.usNbThread] = DevIOCreateThread(
														NULL,
														0,
														DevIOThreadFipReception,
														&dwParametre[DevIoContext.usNbThread],
														0,
														&dwThreadId[DevIoContext.usNbThread]
														);

		if (ThreadId[DevIoContext.usNbThread] == NULL)
		{
			
			usErreur = DEVIO_BAD_OBJECT; // problème création thread réception variables périodiques
			pInit->sHeader.sStatus.iFreeCodification = ERR_FIP_25;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_OBJECT;

			if (DevIoContext.bScreen)
				printf ("\n Erreur creation thread reception variables periodiques Id:%u", DevIoContext.usNbThread);
		}
		else
		{
			if (DevIoContext.bScreen)
				printf ("\n Creation thread reception variables periodiques OK Id:%u", DevIoContext.usNbThread);
			
			DevIoContext.usNbThread += 1; // un thread en plus
		}
	}


	if (usErreur == DEVIO_OK)
	{
		Beep (500, 50);
	}


	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOWorldFip									*
*	Nom Fonction			: DevIOFipStop									*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fermeture de l'interface équipement du protocole WorldFIP				*
*																			*
*																			*
*****************************************************************************/
USHORT	DevIOFipStop (PDEVIO_SRV_INIT_INTERFACE_EQ pStop)
{
USHORT		usErreur = DEVIO_OK;
USHORT		usCount;
USHORT		usIdxCarte, usIdx;
USHORT		usError = DEVIO_OK;
OVERLAPPED	gOverLapped;


	// signale prise en compte de l'ordre d'arret
	Beep (500, 50);


	// initialisation des statuts en retour
	pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pStop->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pStop->sHeader.sStatus.usEquipment = DEVIO_OK;

	// fermeture des threads
	if (DevIoContext.hExitInterfaceFIP != 0)
	{
		SetEvent (DevIoContext.hExitInterfaceFIP); // pour arreter les threads

		usError = (USHORT) WaitForMultipleObjects (DevIoContext.usNbThread, // nb de thread
													ThreadId,
													TRUE,
													(DWORD) TIME_OUT_MAX); // Attend 6s (Valeur arbitraire)

		if (usError == WAIT_FAILED)
		{
			usErreur = DEVIO_NO_OK; // erreur sur la fonction
			pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_33;
			pStop->sHeader.sStatus.usEquipment = DEVIO_NO_OK;

			if (DevIoContext.bScreen)
				printf ("\n Erreur WaitForMultipleObjects");
		}

		// attends que tous les threads soient libérés
		while(1)
		{
			if (DevIoContext.usNbThread <= 0)
			{
				if (DevIoContext.bScreen)
					printf ("\n Plus de thread");

				break;
			}

			Sleep (TIME_SLEEP);
		}

		ResetEvent (DevIoContext.hExitInterfaceFIP);		

	}

	// fermeture de la config des cartes
	for (usIdxCarte = NBMIN_CONTEXTE; usIdxCarte <= DevIoContext.usNbMaxContexte; usIdxCarte++)
	{
		if (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip != INVALID_HANDLE_VALUE)
		{	
			// désallocation messages en lecture
			for (usIdx = 0; usIdx < DevIoContext.pCarteFip[usIdxCarte].usCptVarConso; usIdx++)
			{
				usCount=0;
				while (++usCount < NBMAX_ID_APERIODIQUES)
				{
					if (kfdm_messaging_delete (
							DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].hDevice,
							DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].iNoContextMsgFipConso
						) == TRUE)
					{
						if (DevIoContext.bScreen)
							printf ("\n kfdm_messaging_delete (conso AP) OK Carte:%u Handle:%lu N° %d %u",
									usIdxCarte,
									DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].hDevice,
									DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].iNoContextMsgFipConso,
									usIdx
									);
						break;
					}
					else
					{
						if (kfdm_received_message (
								DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].hDevice,
								DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].iNoContextMsgFipConso,
								&DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].k_fdm_msg_received,
								&gOverLapped,
								DevIOFipCompletionRoutineReadAperiodique
								) == FALSE)
						{
							// erreur appel primitive FIP
							// mais n' empeche pas l'arret correct de l'interface
							usErreur = DEVIO_OK;
							pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_20;
							pStop->sHeader.sStatus.usEquipment = DEVIO_NO_OK;

							if (DevIoContext.bScreen)
								printf ("\n Erreur kfdm_received_message AP Carte:%u Handle:%lu N° %d %u",
										usIdxCarte,
										DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].hDevice,
										DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].iNoContextMsgFipConso,
										usIdx
										);

						}
					}
					Sleep (TIME_SLEEP);
				}

				// fin handle du message consommé
				CloseHandle (DevIoContext.pCarteFip[usIdxCarte].sConso[usIdx].hDevice);

				if (usCount>=30)
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_35;
					pStop->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
				}

			}

			// désallocation messages en écriture
			for (usIdx = 0; usIdx < DevIoContext.pCarteFip[usIdxCarte].usCptVarProd; usIdx++)
			{
				if (kfdm_messaging_delete (
						DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].hDevice,
						DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].iNoContextMsgFipProd
					) == FALSE)
				{
					// erreur appel primitive FIP
					// mais n' empeche pas l'arret correct de l'interface
					usErreur = DEVIO_OK;
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_19;
					pStop->sHeader.sStatus.usEquipment = DEVIO_NO_OK;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_messaging_delete (prod AP) Carte:%u Handle:%lu N° %d %u",
								usIdxCarte,
								DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].hDevice,
								DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].iNoContextMsgFipProd,
								usIdx
								);
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n kfdm_messaging_delete (prod AP) OK Carte:%u Handle:%lu N° %d %u",
								usIdxCarte,
								DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].hDevice,
								DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].iNoContextMsgFipProd,
								usIdx
								);
				}
				
				// fin handle du message produit
				CloseHandle (DevIoContext.pCarteFip[usIdxCarte].sProd[usIdx].hDevice);
			}

			// arrêt et désallocation des services AE/LE meme si n existe pas
			for (usIdx = 0; usIdx < DevIoContext.usNbMaxAELE; usIdx++)
			{
				// si service AE/LE démarré, on l'arrête
				if (DevIoContext.pCarteFip[usIdxCarte].bServiceAELE[usIdx] == TRUE)
				{
					if (kfdm_ae_le_stop (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip, usIdx)
						== FALSE)
					{
						usErreur = DEVIO_ERROR_LOAD;
						pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_3;
						pStop->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

						if (DevIoContext.bScreen)
							printf ("\n Erreur kfdm_ae_le_stop Carte:%u AE/LE:%u", usIdxCarte, usIdx);
					}
					else
					{
						if (DevIoContext.bScreen)
							printf ("\n Arret service AE/LE %u Carte:%u", usIdx, usIdxCarte);
					}
				}

				// services AE/LE toujours créés donc on les supprime
				if (kfdm_ae_le_delete (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip, usIdx)
					== FALSE)
				{
					usErreur = DEVIO_ERROR_LOAD;
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_4;
					pStop->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_ae_le_delete Carte:%u AE/LE:%u", usIdxCarte, usIdx);
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Effacement service AE/LE %u Carte:%u", usIdx, usIdxCarte);
				}
			}

			// arrêt du BA si installés
			if (DevIoContext.bBusArbitreur == TRUE)
			{
				if (kfdm_ba_stop (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip) == FALSE)
				{
					usErreur = DEVIO_CONNECTION; // erreur appel primitive FIP
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_15;
					pStop->sHeader.sStatus.usEquipmentInterface = DEVIO_CONNECTION;

					
					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_ba_stop Carte:%u", usIdxCarte);
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Arret bus arbitrator OK Carte:%u", usIdxCarte);
				}

				Sleep (TIME_SLEEP);
				
				if (kfdm_ba_delete_macrocycle (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip, RANG_BA) == FALSE)
				{
					usErreur = DEVIO_CONNECTION; // erreur appel primitive FIP
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_21;
					pStop->sHeader.sStatus.usEquipmentInterface = DEVIO_CONNECTION;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_ba_delete_macrocycle Carte:%u Rang:%u", usIdxCarte, RANG_BA);
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Effacement macrocycle OK Carte:%u Rang:%u", usIdxCarte, RANG_BA);
				}

				if (kfdm_generic_time_delete (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip) == FALSE)
				{
					usErreur = DEVIO_CONNECTION; // erreur appel primitive FIP
					pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_21;
					pStop->sHeader.sStatus.usEquipmentInterface = DEVIO_CONNECTION;

					if (DevIoContext.bScreen)
						printf ("\n Erreur kfdm_generic_time_delete Carte:%u", usIdxCarte);
				}
				else
				{
					if (DevIoContext.bScreen)
						printf ("\n Effacement generic time OK Carte:%u", usIdxCarte);
				}

			}

			// arrêt du network
			if (kfdm_stop_network (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip) == FALSE)
			{
				usErreur = DEVIO_CONNECTION; // erreur appel primitive FIP
				pStop->sHeader.sStatus.iFreeCodification = ERR_FIP_23;
				pStop->sHeader.sStatus.usEquipmentInterface = DEVIO_CONNECTION;

				if (DevIoContext.bScreen)
					printf ("\n Erreur kfdm_ba_stop Carte:%u", usIdxCarte);
			}
			else
			{
				if (DevIoContext.bScreen)
					printf ("\n Arret network OK Carte:%u", usIdxCarte);
			}

			// fin handle de la carte
			CloseHandle (DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip);

		}

		// RAZ du contexte de la carte
		DevIoContext.pCarteFip[usIdxCarte].hHandleCarteFip = INVALID_HANDLE_VALUE;

	}


	if (usErreur == DEVIO_OK)
	{
		Beep (500, 50);
	}


	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOWorldFip									*
*	Nom Fonction			: main											*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction MAIN du protocole WorldFIP										*
*																			*
*																			*
*****************************************************************************/
VOID	main (INT Argc,CHAR *Argv[])
{
	__try
	{
		USHORT usCmp = 0;
		USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER + 1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PDEVIO_SRV_HEADER  pRequest;			// pointeur sur les requêtes reçues.
		CHAR	cTouche;


		// renseignement de la struct contexte par défaut
		DevIoContext.usNbMaxContexte = NBMAX_CONTEXTE; // nb maxi de cartes FIP
		DevIoContext.usNbMaxAELE = NBMAX_AELE; // nb maxi de services AE/LE par carte
		DevIoContext.usIdSynchro = DEF_ID_SYNCHRO; // identifiant de synchronisation
		DevIoContext.usPeriodeMPS = DEF_PERIOD_MPS_MINI; // période de scrutation variables périodiques
		DevIoContext.usSubscriber = DEF_SUBSCRIBER;	// n° abonné
		DevIoContext.usFipMode = 13; // SLOW_FIP_1000, TimeTSlot=250
		DevIoContext.bBusArbitreur = FALSE; // par défaut, pas de Bus Arbitreur
		DevIoContext.bAscii = FALSE; // par défaut, les trames sont en binaires


		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier client
		// (qui est généralement le serveur OPC/DDE)
		while (usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucSeverName,Argv[usCmp+1]);

				usCmp += 1 ;
			}

			if (stricmp (Argv[usCmp], "-NAME") == 0)
			{
				// les interfaces reçoivent en argument leur nom 
				// (spécifié dans la DB en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy (DevIoContext.aucInternalName, Argv[usCmp + 1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen (DevIoContext.aucInternalName, DevIoContext.aucSeverName);

				printf("\n DevIOOpen %s",	DevIOStatus2Text(usError) );

				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], "-HANDLE") == 0)
			{
				// les interfaces reçoivent en argument leur handle, pour info (Mémo facultative)
				DevIoContext.hHandle = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], "-NUMBER") == 0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				DevIoContext.usCanalNumber = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], NB_CARTES) == 0)
			{
				// les interfaces recoivent en arg le nombre max de contextes possibles (nb de cartes)
				DevIoContext.usNbMaxContexte = atoi (Argv[usCmp + 1]);

				// 20 cartes maxi
				if (DevIoContext.usNbMaxContexte > NBMAX_CONTEXTE)
				{
					printf("\n NB_CARTES");
					usError = DEVIO_BAD_PARAMETERS;
				}
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], NB_AELE) == 0)
			{
				// les interfaces recoivent en arg le nombre max de service AE/LE par carte
				DevIoContext.usNbMaxAELE = atoi (Argv[usCmp + 1]);

				// 10 services AE/LE maxi
				if (DevIoContext.usNbMaxAELE > NBMAX_AELE)
				{
					usError = DEVIO_BAD_PARAMETERS;
					printf("\n NB_AELE");
				}
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], ID_SYNCHRO) == 0)
			{
				// les interfaces recoivent en arg l'identifiant de synchro
				sscanf (Argv[usCmp + 1], "%x", &DevIoContext.usIdSynchro);
				
				// FFFF: plus grand id synchro
				if (DevIoContext.usIdSynchro > ADDRESS_ID_MAX)
				{
					usError = DEVIO_BAD_PARAMETERS;
					printf("\n ID_SYNCHRO");
				}
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], PERIODE_MPS) == 0)
			{
				// les interfaces recoivent en arg la période de scrutation périodique des variables
				DevIoContext.usPeriodeMPS = atoi (Argv[usCmp + 1]);

				// 50ms: + petite periode de scrutation possible
				if (DevIoContext.usPeriodeMPS < DEF_PERIOD_MPS_MINI)
				{
					usError = DEVIO_BAD_PARAMETERS;
					printf("\n PERIODE_MPS");
				}
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], SUBSCRIBER) == 0)
			{
				// les interfaces recoivent en arg leur n° d'abonné sur le réseau
				DevIoContext.usSubscriber = atoi (Argv[usCmp + 1]);

				// 255: + grand n° d'abonné possible 
				if (DevIoContext.usSubscriber > MAX_VALUE_SUBSCRIBER)
				{
					usError = DEVIO_BAD_PARAMETERS;
					printf("\n SUBSCRIBER");

				}
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], FIP_MODE) == 0)
			{
				// les interfaces recoivent en arg le mode de fonctionnement du reseau
				DevIoContext.usFipMode = atoi (Argv[usCmp + 1]);

				// compris entre 1 et 36
				if ((DevIoContext.usFipMode <1 ) || (DevIoContext.usFipMode > 36))
				{
					usError = DEVIO_BAD_PARAMETERS;
					printf("\n FIP_MODE");
				}
			}

			if (stricmp (Argv[usCmp], BA) == 0)
			{
				// les interfaces recoivent en arg si elles utilisent un Bus Arbitreur ou non
				// (pas de BA par défaut, voir au dessus)
				DevIoContext.bBusArbitreur = TRUE;
			}

			if (stricmp (Argv[usCmp], ASCII) == 0)
			{
				// les interfaces recoivent en arg si les trames sont codées en ASCII ou non
				// (trames codées en binaire par défaut, voir au dessus)
				DevIoContext.bAscii = TRUE;
			}

		usCmp += 1;	
		}

		printf (COPYRIGHT, VERSION);

 		printf ("\n Interface Equipement <%s> - H(%lu) - N(%u) Erreur %s \n",
				DevIoContext.aucInternalName,
				DevIoContext.hHandle,
				DevIoContext.usCanalNumber,
				DevIOStatus2Text(usError) );

		printf ("\n Cards:%u Services:%u IdSynchro:%u Subscriber:%u BusArbitrator:%hu \n",
				DevIoContext.usNbMaxContexte,
				DevIoContext.usNbMaxAELE,
				DevIoContext.usIdSynchro,
				DevIoContext.usSubscriber,
				DevIoContext.bBusArbitreur );


		if (!usError)
		{
			// on crée le tableau des correspondances CONTEXTE CARTE - HANDLE (cf Kfdm_contexte).
			// allocation du nb de cartes + 1 car pCarteFip[0] ne peut pas être utilisé !
			DevIoContext.pCarteFip = (PCARTE_FIP) DevIOMemAlloc ((ULONG)((DevIoContext.usNbMaxContexte + 1) * sizeof(CARTE_FIP)));

			do {
				// on est déclaré dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait (DevIoContext.aucInternalName,
										pszSource,
										&usRid,
										&usLength,
										&usPriority,
										&ulId,
										DEVIO_REQUEST_WAIT );

				if (usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = (PDEVIO_SRV_HEADER)DevIOMemAlloc ((ULONG)usLength);

					if (pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId (DevIoContext.aucInternalName,
													 pszSource,
													 &usRid,
													 pRequest,
													 &usLength,
													 &usPriority,
													 ulId );
					
						if (!usError)
						{
							// on traite la demande.
							switch (usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
								// initialisation de l'interface equipement
								DevIOFipInterfaceEqptInitialisation ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
								break;

							case DEVIO_RID_READ:
								// demande de lecture
								DevIOReadData ((PDEVIO_SRV_READ)pRequest);
								break;

							case DEVIO_RID_WRITE:
								// demande d'écriture
								DevIOWriteData ((PDEVIO_SRV_WRITE)pRequest);
								break;

							case DEVIO_RID_STOP :
								// arret de DevIO
								// positionner le signal d'arrêt des threads hExitInterfaceFIP
								// attendre que tous les thread lancés soient arrétés: le compteur
								// DevIOContext.usNbThread est décrémenter au fur et à mesure des 
								// arrêt, par chaque thread.
								DevIOFipStop ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);

								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								pRequest->sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
								break;
							}

							
							if(DevIoContext.bScreen)
							{
								printf ("\n Statut Interface %u Equipement %u ",
										pRequest->sStatus.usEquipmentInterface,
										pRequest->sStatus.usEquipment);
								// état de FIP
								printf (" FIP:%d", pRequest->sStatus.iFreeCodification);
							}

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend (pszSource, usRid, (PVOID)pRequest, usLength, usPriority);
						}
						
						DevIOMemFree ((PVOID)pRequest);
					}
					else
					{
						usError = DEVIO_SYSTEM_ERROR; // erreur allocation memoire
						pRequest->sStatus.iFreeCodification = ERR_FIP_17;
						pRequest->sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
					}
				}

				// gestion affichage pour debug
				if (kbhit())
				{
					cTouche = getch();

					// si touche echap
					if (cTouche == 27)
					{
						DevIOFipAffichage ();
					}
				}


			} while ((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


			// on se désenregistre de DEVIO.
			DevIOClose();

		}
		else
		{
			// pour lire..
			Sleep(10000);
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

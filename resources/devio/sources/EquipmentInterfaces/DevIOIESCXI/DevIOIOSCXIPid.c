//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIESCXIPid.c					V1.O						 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange SCXI. Cette interface permet le dialogue avec des  **/
/**	  modules SCXI de National Instruments.									 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------									     **/
/**		IE DevIO : DevIOIESCXI.exe + SCXI_DLL_C.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICNull.exe											 **/
/**																			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	25/03/2006	Création													 **/
/******************************************************************************/
#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESCXIGlobal.h"



VOID DevIOSCXIPidThread(PSCXI_CHAN psChanOut)
{
	DOUBLE					dSetpoint; // Consigne en en %
	DOUBLE					dPBand;
	DOUBLE					dITime;
	DOUBLE					dDTime;
	PSCXI_CHAN				psChanIn;
	CHAR					szChanNameIn[SCXI_MAX_CHANNEL_NAME+1];
	CHAR					szChanNameOut[SCXI_MAX_CHANNEL_NAME+1];
	DOUBLE					dInValue, dInValuePercent;
	DOUBLE					dOutValue, dOutValuePercent;
	struct _timeb			sTimePtr ;
	UCHAR					ucValue=0;
	USHORT					usState;
	DEVIO_SRV_READWRITE		sReadData;


//@@@@@@@@
DevIOScreenMsg(DEVIO_SCR_RED,"\n *** Entree du THREAD PID *** \n");

	// La PID est démarrée
	psChanOut->sCtxPID.bStarted = TRUE;

	// Canal de l'entrée (Process Variable)
	psChanIn = &(G_sCtx.psEqList[psChanOut->usIndEq].psSC[psChanOut->sParamPID.usInputIndSC].psMod[psChanOut->sParamPID.usInputIndMod].psChan[psChanOut->sParamPID.usInputIndChan]);

	// Création du nom du canal de sortie
	DevIOSCXICreateFullChanName(szChanNameOut, 
								psChanOut->usIOType, 
								G_sCtx.psEqList[psChanOut->usIndEq].psSC[psChanOut->usIndSC].usNum,
								G_sCtx.psEqList[psChanOut->usIndEq].psSC[psChanOut->usIndSC].psMod[psChanOut->usIndMod].usNum,
								psChanOut->usNum);

	// Création du nom du canal d'entrée
	DevIOSCXICreateFullChanName(szChanNameIn, 
								psChanIn->usIOType, 
								G_sCtx.psEqList[psChanIn->usIndEq].psSC[psChanIn->usIndSC].usNum,
								G_sCtx.psEqList[psChanIn->usIndEq].psSC[psChanIn->usIndSC].psMod[psChanIn->usIndMod].usNum,
								psChanIn->usNum);


	// Mémorisation de la consigne (en %)
	dSetpoint = psChanOut->sCtxPID.dSetpoint;

	// Mémorisation des paramètres
	dPBand = psChanOut->sParamPID.dPBand; // (en %)
	dITime = psChanOut->sParamPID.dITime; // (en ms)
	dDTime = psChanOut->sParamPID.dDTime; // (en ms)

	// Configuration du PID
	//@@@@ Debut modif du 4/04/2006 : on commence en manuel pour positionner la sortie
	SCXIConfigPID(psChanOut->sCtxPID.usNum, 
				  0, // On commence en manuel
				  dPBand,
				  dITime/1000, // Reset Time en s
				  dDTime/1000, // Rate Time en s
				  dSetpoint, 
				  0);
	// Init de la sortie
	dOutValuePercent = DevIOSCXIValueInPercent(psChanOut->dValue, 
											   psChanOut->sParameters.dValMax, 
											   psChanOut->sParameters.dValMin);
	SCXIManualSetPID (psChanOut->sCtxPID.usNum, dOutValuePercent);
	Sleep(SCXI_PID_STEP);

	// lecture de l'entrée
	// On prend la valeur qui est en mémoire
	dInValue = psChanIn->dValue;

	// On exprime la valeur en %
	dInValuePercent = DevIOSCXIValueInPercent(dInValue, 
											  psChanIn->sParameters.dValMax, 
											  psChanIn->sParameters.dValMin);
	// Premier cycle
	dOutValuePercent = SCXICyclePID(psChanOut->sCtxPID.usNum, dInValuePercent);
	
	// On passe en mode auto
	SCXIModePID (psChanOut->sCtxPID.usNum, 1);
	Sleep(SCXI_PID_STEP);
	//@@@@ Fin modif du 4/04/2006

	// Il faut configurer
	while(psChanOut->sCtxPID.bRun)
	{
		// Si la consigne a été modifiée
		if(dSetpoint != psChanOut->sCtxPID.dSetpoint)
		{
			// Mémorisation de la nouvelle valeur (en %)
			dSetpoint = psChanOut->sCtxPID.dSetpoint;

			SCXISetpointPID(psChanOut->sCtxPID.usNum, dSetpoint);
 
		}

		// Si les paramètres ont été modifiés
		if(dPBand != psChanOut->sParamPID.dPBand ||
		   dITime != psChanOut->sParamPID.dITime ||
		   dDTime != psChanOut->sParamPID.dDTime)
		{
			// Mémorisation des nouveaux paramètres
			dPBand = psChanOut->sParamPID.dPBand; // (en %)
			dITime = psChanOut->sParamPID.dITime; // (en ms)
			dDTime = psChanOut->sParamPID.dDTime; // (en ms)

			SCXITunePID(psChanOut->sCtxPID.usNum, dPBand, dITime, dDTime);
		}

		// Lecture de l'entrée (Process Variable)
		// On prend la valeur qui est en mémoire
		dInValue = psChanIn->dValue;

		// On exprime la valeur en %
		dInValuePercent = DevIOSCXIValueInPercent(dInValue, 
												  psChanIn->sParameters.dValMax, 
												  psChanIn->sParameters.dValMin);

		// Calcul de la valeur à appliquer sur la sortie
		dOutValuePercent = SCXICyclePID(psChanOut->sCtxPID.usNum, dInValuePercent);

		// On écrit la sortie exprimée en unité
		dOutValue = DevIOSCXIValueInUnit(dOutValuePercent, 
										 psChanOut->sParameters.dValMax, 
										 psChanOut->sParameters.dValMin);

//@@@@@@@@
DevIOScreenMsg(DEVIO_SCR_RED,"\n *** THREAD PID : Consigne <%f%%>*** \n", dSetpoint);
DevIOScreenMsg(DEVIO_SCR_RED,"\n *** THREAD PID : Entree <%f>*** \n", dInValue);
DevIOScreenMsg(DEVIO_SCR_RED,"\n *** THREAD PID : Nouvelle sortie <%f>*** \n", dOutValue);

		if(!DevIOSCXIWriteSANA(szChanNameOut, 
							   psChanOut->sParameters, 
							   &dOutValue))
		{
			usState = DEVIO_OK;
		}
		else
		{
			usState = DEVIO_NO_OK;
		}

		if(DevIOSCXICtrlChangeForChan(*psChanOut,
					                  ucValue, dOutValue, usState))
		{
			// Mise à jour de la base locale avec la valeur courante de la sortie
			psChanOut->dValue = dOutValue;
			psChanOut->usState = usState;

			// Mise à jour de la datation
			_ftime( &sTimePtr );
			psChanOut->sTime.ulTimeT = sTimePtr.time ;
			psChanOut->sTime.usMs = sTimePtr.millitm;

			//
			// Remontée non de la sollicitée de la valeur de sortie
			//
			memset(&sReadData,0,sizeof(sReadData));

			// Concernant l'interface équipement
			// Son numéro
			sReadData.sHeader.sPassport.usNumEquipmentInterface = G_sCtx.usID;

			// Concernant l'équipement
			// Son adresse (inconnu)
			strcpy(sReadData.aucEquipmentAddress,  G_sCtx.psEqList[psChanOut->usIndEq].aucAddress);
			// son "call" adresse
			strcpy(sReadData.aucEquipmentCallAddress, G_sCtx.psEqList[psChanOut->usIndEq].aucAddress);
			// ses paramètres
			strcpy(sReadData.aucEquipmentParameters, "");
			// Son handle
			sReadData.hEquipmentHandle = G_sCtx.psEqList[psChanOut->usIndEq].hHandle;
			// Status
			sReadData.sHeader.sStatus.usEquipment = G_sCtx.psEqList[psChanOut->usIndEq].usStatus;
			sReadData.sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			// Concernant le bloc (pas de bloc)
			strcpy(sReadData.aucBlocAddress, ""); 
			// Son handle
			sReadData.hBlocHandle = DEVIO_NO_HANDLE;
			// Ses paramètres
			strcpy(sReadData.aucBlocParameters, ""); 

			// Le nombre d'objet
			sReadData.usNumberOfData = (USHORT) 1;
			
			// Concernant la data
			// Son adresse
			strcpy(sReadData.sObject[0].aucAddress,
				   psChanOut->aucAddress);
			// Son Handle
			sReadData.sObject[0].hHandle = 
				   psChanOut->hHandle;
			// Son type I/O
			sReadData.sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
			// Son type DevI/O
			sReadData.sObject[0].usType = 
				   psChanOut->usType;
			// Sa valeur
			switch(psChanOut->usType)
			{
				case DEVIO_DATA_BOOL: 
					sReadData.sObject[0].sValue.b = (BOOL)psChanOut->dValue;
					break;
				case DEVIO_DATA_BYTE: 
					sReadData.sObject[0].sValue.by = (BYTE)psChanOut->dValue;
					break;
				case DEVIO_DATA_UCHAR: 
					sReadData.sObject[0].sValue.uc = (UCHAR)psChanOut->dValue;
					break;
				case DEVIO_DATA_CHAR: 
					sReadData.sObject[0].sValue.c = (CHAR)psChanOut->dValue;
					break;
				case DEVIO_DATA_USHORT: 
					sReadData.sObject[0].sValue.us = (USHORT)psChanOut->dValue;
					break;
				case DEVIO_DATA_SHORT: 
					sReadData.sObject[0].sValue.s = (SHORT)psChanOut->dValue;
					break;
				case DEVIO_DATA_UINT: 
					sReadData.sObject[0].sValue.ui = (UINT)psChanOut->dValue;
					break;
				case DEVIO_DATA_INT: 
					sReadData.sObject[0].sValue.i = (INT)psChanOut->dValue;
					break;
				case DEVIO_DATA_ULONG: 
					sReadData.sObject[0].sValue.ul = (ULONG)psChanOut->dValue;
					break;
				case DEVIO_DATA_LONG: 
					sReadData.sObject[0].sValue.l = (LONG)psChanOut->dValue;
					break;
				case DEVIO_DATA_FLOAT: 
					sReadData.sObject[0].sValue.f = (FLOAT)psChanOut->dValue;
					break;
				case DEVIO_DATA_DOUBLE: 
					sReadData.sObject[0].sValue.d = (DOUBLE)psChanOut->dValue;
					break;
				default:
					psChanOut->usState = DEVIO_BAD_CONFIG;
					break;
			}
			// Son Etat 
			sReadData.sObject[0].usState = 
				   psChanOut->usState;

			// Son Horodatage (pris dans le contexte)
			sReadData.sObject[0].sTime = 
				   psChanOut->sTime;

			// Envoi au serveur devIO
			DevIOReqSend(G_sCtx.aucServerName,
						 DEVIO_RID_UNSOLLICITED_READ,
						 &sReadData,
						 sizeof(sReadData),
						 DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,&sReadData);
		}

		// On marque le pas !!!
		Sleep(SCXI_PID_STEP);
	}

	// Le PID n'est plus en cours
	psChanOut->sCtxPID.bStarted = FALSE;
	G_sCtx.ausPID[psChanOut->sCtxPID.usNum] = SCXI_PID_FREE;

//@@@@@@@@
DevIOScreenMsg(DEVIO_SCR_RED,"\n *** Sortie du THREAD PID *** \n");

	CloseHandle(psChanOut->sCtxPID.hThreaHdl);
}

USHORT DevIOSCXIStartPID(USHORT usIndEq, 
						 USHORT usIndSC, 
						 USHORT usIndMod, 
						 USHORT usIndChan, 
						 DOUBLE dValue)
{
	USHORT		usError = DEVIO_OK;
	PSCXI_CHAN	psChan;
	PSCXI_CHAN	psChanInput;
	DWORD		dwThreadID;

	psChan = &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]);
	psChanInput = &(G_sCtx.psEqList[usIndEq].psSC[psChan->sParamPID.usInputIndSC].psMod[psChan->sParamPID.usInputIndMod].psChan[psChan->sParamPID.usInputIndChan]);

	// La consigne exprimée en % est placée dans la base de donnée locale
	psChan->sCtxPID.dSetpoint = DevIOSCXIValueInPercent(dValue, 
			                                            psChanInput->sParameters.dValMax,
														psChanInput->sParameters.dValMin);
	// pour ce canal, un PID est-il déjà en cours ?
	// Si oui, il n'y a rien à faire (la nouvelle consigne sera prise automatiquement)
	if(!(psChan->sCtxPID.bStarted))
	{
		// La PID n'est pas encore lancé

		// On lance le Thread
		psChan->sCtxPID.hThreaHdl = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
												  0, 
												  (LPTHREAD_START_ROUTINE)DevIOSCXIPidThread,
												  (PVOID)psChan, // paramètres du thread
												  0,
												  &dwThreadID );
		if(!(psChan->sCtxPID.hThreaHdl))
		{
			usError = DEVIO_NO_OK;
		}
	}
		
	return(usError);
}


USHORT DevIOSCXIWriteParamPID(BOOL				bRun,	
							  SCXI_PARAMPID		sParam,
							  USHORT			usIndEq,
							  USHORT			usIndSC,
							  USHORT			usIndMod,
							  USHORT			usIndChan)
{
	USHORT		usError = DEVIO_OK;
	PSCXI_CHAN	psChan;
	USHORT		i;
	BOOL		bFound;

	psChan = &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]);

	if(bRun)
	{
		// La pid doit être actif.

		// Si le PID est déjà actif, un numéro de PID lui est déjà affecté.
		// Sinon, il faut trouver un PID de libre
		if(psChan->sCtxPID.bRun)
		{
			bFound = TRUE;
		}
		else
		{
			bFound = FALSE;
			for(i=0; i<SCXI_MAX_PID && !bFound; i++)
			{
				if(G_sCtx.ausPID[i] == SCXI_PID_FREE)
				{
					psChan->sCtxPID.usNum = i;
					G_sCtx.ausPID[i] = SCXI_PID_BUSY;
					bFound = TRUE;
				}
			}
		}

		if(bFound)
		{
			// SI une rampe est en cours (démarrée), on refuse le PID
			if(!psChan->sCtxRamp.bStarted)
			{
				// Si une rampe n'est pas en cours, elle est peut être activée (en attente de consigne)
				if(psChan->sCtxRamp.bRun)
				{
					// Dans ce cas, il faut désactiver la rampe 
					psChan->sCtxRamp.bRun = FALSE;
				}

				// On recopie les paramètres du PID pour la sortie ana.
				// Soit le PID est déjà démarré : les nouveaux paramètres 
				// seront pris à la volet.
				// Soit le PID n'est pas encore démarrée : les nouveaux paramètres
				// seront pris en compte lors de la première demande de consigne.
				memcpy(&psChan->sParamPID, &sParam, sizeof(sParam));

				// Le PID est actif
				psChan->sCtxPID.bRun = TRUE;
			}
			else
			{
				// PID refusée
				usError = DEVIO_NO_OK;
				G_sCtx.ausPID[psChan->sCtxPID.usNum] = SCXI_PID_FREE;
			}
		}
		else
		{
			// Tous les PID sont pris : impossible d'en lancer un nouveau
			usError = DEVIO_BUSY;
		}
	}
	else
	{
		// Le PID doit être désactivé

		// Soit il est déjà en cours : la boucle s'arrêtera d'elle même
		// en constatant la désactivation.
		// Soit il n'est pas en cours (en attente de consigne) : il ne démarrera
		// pas.
		if(psChan->sCtxPID.bRun)
		{
			if(!(psChan->sCtxPID.bStarted))
			{
				G_sCtx.ausPID[psChan->sCtxPID.usNum] = SCXI_PID_FREE;
			}
			psChan->sCtxPID.bRun = FALSE;
		}
	}

	return(usError);
}

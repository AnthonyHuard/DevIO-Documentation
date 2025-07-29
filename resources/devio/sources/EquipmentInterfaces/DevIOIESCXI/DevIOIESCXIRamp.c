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
/** FILE NAME: DEVIOIESCXIRamp.c					V1.O					 **/	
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
/**	24/03/2006	Création													 **/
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

VOID DevIOSCXIRampThread(PSCXI_CHAN psChan)
{
	DOUBLE					dCurrentValuePercent;
	DOUBLE					dSetpointPercent;
	DOUBLE					dDelay;
	DOUBLE					dRate;
	DOUBLE					dMsTime;
	DOUBLE					dOutputPercent;
	DOUBLE					dOutputUnit;
	CHAR					szChanName[SCXI_MAX_CHANNEL_NAME+1];
	struct _timeb			sTimePtr ;
	DOUBLE					dRateCalculTime;
	DOUBLE					dCurrentTime;
	DOUBLE					dElapseTime;
	UCHAR					ucValue=0;
	USHORT					usState;
	DEVIO_SRV_READWRITE		sReadData;

	
	// La rampe est démarrée
	psChan->sCtxRamp.bStarted = TRUE;

	// Création du nom du canal
	DevIOSCXICreateFullChanName(szChanName, 
								psChan->usIOType, 
								G_sCtx.psEqList[psChan->usIndEq].psSC[psChan->usIndSC].usNum,
								G_sCtx.psEqList[psChan->usIndEq].psSC[psChan->usIndSC].psMod[psChan->usIndMod].usNum,
								psChan->usNum);

	// Init de la valeur courante en %
	dCurrentValuePercent = DevIOSCXIValueInPercent(psChan->dValue, 
												   psChan->sParameters.dValMax, 
												   psChan->sParameters.dValMin);

	// Mémo du délai exprimé en ms
	dDelay = psChan->sParamRamp.dDelay;

	// Mémo de la consigne en %
	dSetpointPercent = psChan->sCtxRamp.dSetpoint;

	// Calcul de la vitesse (en %/s)
	dRate = (dSetpointPercent - dCurrentValuePercent)/dDelay * 1000;
	dRateCalculTime = GetTickCount();

	// Init du temps
	dMsTime = 0;

	DevIOScreenMsg(DEVIO_SCR_BLUE," RAMPE : Consigne=%f %% (%f mA) - Duree=%f s - Valeur courante=%f %% (%f mA)\n",
		           dSetpointPercent, 
				   DevIOSCXIValueInUnit(dSetpointPercent,
										psChan->sParameters.dValMax, 
										psChan->sParameters.dValMin),
				   psChan->sParamRamp.dDelay/1000, 
				   dCurrentValuePercent, 
				   psChan->dValue);

	while(psChan->sCtxRamp.bRun)
	{
		// Si la consigne a été modifiée
		if(dSetpointPercent != psChan->sCtxRamp.dSetpoint)
		{
			// Remémo de la consigne
			dSetpointPercent = psChan->sCtxRamp.dSetpoint;

			// Recalcul de la vitesse en tenant compte du temps écoulé
			// depuis le calcul précédent (en %/s)
			dCurrentTime = GetTickCount();
			dElapseTime = dCurrentTime - dRateCalculTime;
			dRate = (dSetpointPercent - dCurrentValuePercent)/(dDelay-dElapseTime) * 1000;
			dRateCalculTime = dCurrentTime;
		}

		// Si modification du délai
		if(psChan->sParamRamp.dDelay != dDelay)
		{
			// On repart à 0
			dMsTime = 0;

			// On remémorise le délai (en ms)
			dDelay = psChan->sParamRamp.dDelay;

			// Calcul de la nouvelle vitesse (en %/s)
			dRate = (dSetpointPercent - dCurrentValuePercent)/dDelay * 1000;
			dRateCalculTime = GetTickCount();

		}

		// Calcul de la sortie à appliquer (en %)
		dOutputPercent = SCXINextPointInRamp(dSetpointPercent, 
	                                  dRate,  // en %/s
									  dCurrentValuePercent, // Valeur de départ en %
									  &dMsTime);

		// On écrit la sortie exprimée en unité
		dOutputUnit = DevIOSCXIValueInUnit(dOutputPercent, 
									       psChan->sParameters.dValMax, 
									       psChan->sParameters.dValMin);

		if(!DevIOSCXIWriteSANA(szChanName, 
							   psChan->sParameters, 
							   &dOutputUnit))
		{
			usState = DEVIO_OK;

			// La valeur courante devient la valeur de départ (en %)
			dCurrentValuePercent = dOutputPercent;

		}
		else
		{
			usState = DEVIO_NO_OK;
		}

		if(DevIOSCXICtrlChangeForChan(*psChan,
					                  ucValue, dOutputUnit, usState))
		{
			// Mise à jour de la base locale avec la valeur courante de la sortie
			psChan->dValue = dOutputUnit;
			psChan->usState = usState;

			// Mise à jour de la datation
			_ftime( &sTimePtr );
			psChan->sTime.ulTimeT = sTimePtr.time ;
			psChan->sTime.usMs = sTimePtr.millitm;

			//
			// Remontée non de la sollicitée de la valeur de sortie
			//
			memset(&sReadData,0,sizeof(sReadData));

			// Concernant l'interface équipement
			// Son numéro
			sReadData.sHeader.sPassport.usNumEquipmentInterface = G_sCtx.usID;

			// Concernant l'équipement
			// Son adresse (inconnu)
			strcpy(sReadData.aucEquipmentAddress,  G_sCtx.psEqList[psChan->usIndEq].aucAddress);
			// son "call" adresse
			strcpy(sReadData.aucEquipmentCallAddress, G_sCtx.psEqList[psChan->usIndEq].aucAddress);
			// ses paramètres
			strcpy(sReadData.aucEquipmentParameters, "");
			// Son handle
			sReadData.hEquipmentHandle = G_sCtx.psEqList[psChan->usIndEq].hHandle;
			// Status
			sReadData.sHeader.sStatus.usEquipment = G_sCtx.psEqList[psChan->usIndEq].usStatus;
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
				   psChan->aucAddress);
			// Son Handle
			sReadData.sObject[0].hHandle = 
				   psChan->hHandle;
			// Son type I/O
			sReadData.sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
			// Son type DevI/O
			sReadData.sObject[0].usType = 
				   psChan->usType;
			// Sa valeur
			switch(psChan->usType)
			{
				case DEVIO_DATA_BOOL: 
					sReadData.sObject[0].sValue.b = (BOOL)psChan->dValue;
					break;
				case DEVIO_DATA_BYTE: 
					sReadData.sObject[0].sValue.by = (BYTE)psChan->dValue;
					break;
				case DEVIO_DATA_UCHAR: 
					sReadData.sObject[0].sValue.uc = (UCHAR)psChan->dValue;
					break;
				case DEVIO_DATA_CHAR: 
					sReadData.sObject[0].sValue.c = (CHAR)psChan->dValue;
					break;
				case DEVIO_DATA_USHORT: 
					sReadData.sObject[0].sValue.us = (USHORT)psChan->dValue;
					break;
				case DEVIO_DATA_SHORT: 
					sReadData.sObject[0].sValue.s = (SHORT)psChan->dValue;
					break;
				case DEVIO_DATA_UINT: 
					sReadData.sObject[0].sValue.ui = (UINT)psChan->dValue;
					break;
				case DEVIO_DATA_INT: 
					sReadData.sObject[0].sValue.i = (INT)psChan->dValue;
					break;
				case DEVIO_DATA_ULONG: 
					sReadData.sObject[0].sValue.ul = (ULONG)psChan->dValue;
					break;
				case DEVIO_DATA_LONG: 
					sReadData.sObject[0].sValue.l = (LONG)psChan->dValue;
					break;
				case DEVIO_DATA_FLOAT: 
					sReadData.sObject[0].sValue.f = (FLOAT)psChan->dValue;
					break;
				case DEVIO_DATA_DOUBLE: 
					sReadData.sObject[0].sValue.d = (DOUBLE)psChan->dValue;
					break;
				default:
					psChan->usState = DEVIO_BAD_CONFIG;
					break;
			}
			// Son Etat 
			sReadData.sObject[0].usState = 
				   psChan->usState;

			// Son Horodatage (pris dans le contexte)
			sReadData.sObject[0].sTime = 
				   psChan->sTime;

			// Envoi au serveur devIO
			DevIOReqSend(G_sCtx.aucServerName,
						 DEVIO_RID_UNSOLLICITED_READ,
						 &sReadData,
						 sizeof(sReadData),
						 DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,&sReadData);
		}

		// Si objectif atteint, on arrête
		if(dCurrentValuePercent == psChan->sCtxRamp.dSetpoint)
		{
			psChan->sCtxRamp.bRun = FALSE;
		}
		else
		{
			// On marque le pas !!!
			Sleep(SCXI_RAMP_STEP);
		}
	}

	// La rampe n'est plus en cours
	psChan->sCtxRamp.bStarted = FALSE;

	CloseHandle(psChan->sCtxRamp.hThreaHdl);
}


USHORT DevIOSCXIStartRamp(USHORT usIndEq, 
						  USHORT usIndSC, 
						  USHORT usIndMod, 
						  USHORT usIndChan, 
						  DOUBLE dValue)
{
	USHORT		usError = DEVIO_OK;
	PSCXI_CHAN	psChan;
	DWORD		dwThreadID;

	psChan = &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]);

	// La consigne exprimée en % est placée dans la base de donnée locale
	psChan->sCtxRamp.dSetpoint = DevIOSCXIValueInPercent(dValue, 
			                                             psChan->sParameters.dValMax,
														 psChan->sParameters.dValMin);
	// pour ce canal, une rampe est-elle déjà en cours ?
	// Si oui, il n'y a rien à faire (la nouvelle consigne sera prise automatiquement)
	if(!(psChan->sCtxRamp.bStarted))
	{
		// La rampe n'est pas encore lancée

		// On lance le Thread
		psChan->sCtxRamp.hThreaHdl = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
												  0, 
												  (LPTHREAD_START_ROUTINE)DevIOSCXIRampThread,
												  (PVOID)psChan, // paramètres du thread
												  0,
												  &dwThreadID );
		if(!(psChan->sCtxRamp.hThreaHdl))
		{
			usError = DEVIO_NO_OK;
		}
	}
		
	return(usError);
}


USHORT DevIOSCXIWriteParamRamp(BOOL			   bRun,
							   SCXI_PARAMRAMP  sParam,
							   USHORT		   usIndEq,
							   USHORT		   usIndSC,
							   USHORT		   usIndMod,
							   USHORT		   usIndChan)
{
	USHORT		usError = DEVIO_OK;
	PSCXI_CHAN	psChan;

	psChan = &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]);

	if(bRun)
	{
		// La rampe doitêtre active.

		// SI un PID est en cours (démarré), on refuse la rampe
		if(!psChan->sCtxPID.bStarted)
		{
			// Si un PID n'est pas en cours, il est peut être activé (en attente de consigne)
			if(psChan->sCtxPID.bRun)
			{
				// Dans ce cas, il faut désactiver le PID
				psChan->sCtxPID.bRun = FALSE;
				G_sCtx.ausPID[psChan->sCtxPID.usNum] = SCXI_PID_FREE;
			}

			// On recopie les paramètres de rampe pour la sortie ana.
			// Soit la rampe est déjà démarrée : les nouveaux paramètres 
			// seront pris à la volet.
			// Soit la rampe n'est pas encore démarrée : les nouveaux paramètres
			// seront pris en compte lors de la première demande de consigne.
			memcpy(&psChan->sParamRamp, &sParam, sizeof(sParam));

			// La rampe est active
			psChan->sCtxRamp.bRun = TRUE;
		}
		else
		{
			// Rampe refusée
			usError = DEVIO_NO_OK;
		}
	}
	else
	{
		// La rampe doit être désactivée

		// Soit elle est déjà en cours : la boucle s'arêtera d'elle même
		// en constatant la désactivation.
		// Soit elle n'est pas en cours (en attente de consigne) : elle ne démarrera
		// pas.
		psChan->sCtxRamp.bRun = FALSE;
	}

	return(usError);
}



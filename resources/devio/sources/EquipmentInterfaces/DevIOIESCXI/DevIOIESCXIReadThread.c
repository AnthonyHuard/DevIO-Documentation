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
/** FILE NAME: DEVIOIESCXIReadThread.c					V1.O				 **/	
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
/**	20/03/2006	Création													 **/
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



USHORT	DevIOSCXICompareChanType (SCXI_CHAN sChan1, SCXI_CHAN sChan2)
{
	USHORT		usError=DEVIO_OK;

	// Tout doit être identique
	if(sChan1.usIOType != sChan2.usIOType)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.ulTypeAna != sChan2.sParameters.ulTypeAna)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dValMax != sChan2.sParameters.dValMax)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dValMin != sChan2.sParameters.dValMin)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dParam1 != sChan2.sParameters.dParam1)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dParam2 != sChan2.sParameters.dParam2)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dParam3 != sChan2.sParameters.dParam3)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dParam4 != sChan2.sParameters.dParam4)
	{
		usError = DEVIO_NO_OK;
	}
	else if(sChan1.sParameters.dParam5 != sChan2.sParameters.dParam5)
	{
		usError = DEVIO_NO_OK;
	}
	else if(stricmp(sChan1.sParameters.szParam, sChan2.sParameters.szParam))
	{
		usError = DEVIO_NO_OK;
	}

	return(usError);
}


USHORT DevIOSCXIAutoReadData(USHORT			usNbChan,
							 PSZ			pszChanNames,
							 PUSHORT		pusChanIDs,
							 PUCHAR			pucValue,
							 PDOUBLE		pdValue,
							 PULONG			pulNbRead,
							 USHORT			usCommonTypeIO,
							 SCXI_PARAMCHAN sCommonParam,
							 USHORT			usIndEq,
							 USHORT			usIndSC,
							 USHORT			usIndMod,
							 BOOL			bAlwaysSetVal)

{
	USHORT				usError = DEVIO_OK;
	USHORT				usErr;
	USHORT				i;
	struct _timeb		sTimePtr ;
	DEVIO_SRV_READWRITE	sReadData;
	CHAR				szBuffErr[MAX_PATH+1];
	CHAR				szTaskName[MAX_PATH+1];
	static USHORT		usNbETORTask=0;
	static USHORT		usNbEANATask=0;


	szBuffErr[0]=0;

	// Suivant le type (ETOR, EANA, ETHT ou RTD)
	switch(usCommonTypeIO)
	{
		case SCXI_ETOR:

			// Lecture des ETOR
//			DevIOScreenMsg(DEVIO_SCR_RED,"\nLecture Automatique ETOR : ... \n");

			// Il faut créer le canal virtuel si pas déjà fait (premier canal du bloc)
			if(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ==0)
			{
				sprintf(szTaskName,"TASK_ETOR_%d", usNbETORTask++);

//				DevIOScreenMsg(DEVIO_SCR_RED,"Creation du canal\n");

				if(SCXICreateInChanDLines (szTaskName,
					                       pszChanNames,
										   szBuffErr,
										   sizeof(szBuffErr),
										   &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ)
										  ))
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\nLecture Automatique ETOR : ... \n");
					DevIOScreenMsg(DEVIO_SCR_RED,"Erreur creation canal (tache = %d)\n",
						           G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);

					usError = DEVIO_NO_OK;
				}

			}

			if(!usError)
			{
//				DevIOScreenMsg(DEVIO_SCR_RED,"Lecture du canal (tache = %d)\n",
//						           G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);

				usError = DevIOSCXIReadETOR(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ,
					                        usIndEq, usIndSC, usIndMod, 
											usNbChan, pszChanNames, pucValue,pulNbRead);

				if(usError)
				{
					// On libère la canal
					SCXIClearChan(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ = 0;
				}
			}

			if(usError)
			{
//				DevIOScreenMsg(DEVIO_SCR_RED,"Erreur lecture : %s \n", pszChanNames);
			}
			else
			{
//				DevIOScreenMsg(DEVIO_SCR_BLUE,"Lecture OK : %s \n", pszChanNames);
			}

			for(i=0; i<usNbChan; i++)
			{
				// Si Changement d'état ou de valeur ou si remontée forcée
				if(bAlwaysSetVal ||
				   DevIOSCXICtrlChangeForChan(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]],
					                          pucValue[i], pdValue[i], usError))
				{
					//*******************************************//
					// Mise à jour de la base de données locale  //
					//*******************************************//

					// La valeur (si pas d'erreur et si lue)
					if(!usError && *pulNbRead)
					{
						G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue = pucValue[i];
					}

					// L'état
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState = usError;
					_ftime( &sTimePtr );

					// La datation
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime.ulTimeT = sTimePtr.time ;
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime.usMs = sTimePtr.millitm;

					//*********************************************//
					// Il faut remonter la donnée au serveur DevIO //
					//*********************************************//

					memset(&sReadData,0,sizeof(sReadData));

					// Concernant l'interface équipement
					// Son numéro
					sReadData.sHeader.sPassport.usNumEquipmentInterface = G_sCtx.usID;

					// Concernant l'équipement
					// Son adresse
					strcpy(sReadData.aucEquipmentAddress, G_sCtx.psEqList[usIndEq].aucAddress);
					// son "call" adresse
					strcpy(sReadData.aucEquipmentCallAddress, G_sCtx.psEqList[usIndEq].aucAddress);
					// ses paramètres
					strcpy(sReadData.aucEquipmentParameters, "");
					// Son handle
					sReadData.hEquipmentHandle = G_sCtx.psEqList[usIndEq].hHandle;
					// Status
					sReadData.sHeader.sStatus.usEquipment = G_sCtx.psEqList[usIndEq].usStatus;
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
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].aucAddress);
					// Son Handle
					sReadData.sObject[0].hHandle = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].hHandle;
					// Son type I/O
					sReadData.sObject[0].usTypeIO = DEVIO_INPUT;
					// Son type DevI/O
					sReadData.sObject[0].usType = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usType;
					// Sa valeur
					switch(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usType)
					{
						case DEVIO_DATA_BOOL: 
							sReadData.sObject[0].sValue.b = (BOOL)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_BYTE: 
							sReadData.sObject[0].sValue.by = (BYTE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_UCHAR: 
							sReadData.sObject[0].sValue.uc = (UCHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_CHAR: 
							sReadData.sObject[0].sValue.c = (CHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_USHORT: 
							sReadData.sObject[0].sValue.us = (USHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_SHORT: 
							sReadData.sObject[0].sValue.s = (SHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_UINT: 
							sReadData.sObject[0].sValue.ui = (UINT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_INT: 
							sReadData.sObject[0].sValue.i = (INT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_ULONG: 
							sReadData.sObject[0].sValue.ul = (ULONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_LONG: 
							sReadData.sObject[0].sValue.l = (LONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_FLOAT: 
							sReadData.sObject[0].sValue.f = (FLOAT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						case DEVIO_DATA_DOUBLE: 
							sReadData.sObject[0].sValue.d = (DOUBLE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].ucValue;
							break;
						default:
							G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState = DEVIO_BAD_CONFIG;
							break;
					}
					// Son Etat 
					sReadData.sObject[0].usState = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState;

					// Son Horodatage (pris dans le contexte)
					sReadData.sObject[0].sTime = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime;

					// Envoi au serveur devIO
					usErr = DevIOReqSend(G_sCtx.aucServerName,
										 DEVIO_RID_UNSOLLICITED_READ,
										 &sReadData,
										 sizeof(sReadData),
										 DEVIO_PRIORITY_MIDLE_HIGHT);

					DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,&sReadData);
				}

			}
			break;

		case SCXI_EANA:
		case SCXI_ETHT:

			// Lecture
//			DevIOScreenMsg(DEVIO_SCR_RED,"\nLecture Automatique ANA : %s \n",pszChanNames);

			// Il faut créer le canal virtuel si pas déjà fait (premier canal du bloc)
			if(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ==0)
			{
				sprintf(szTaskName,"TASK_EANA_%d", usNbEANATask++);

//				DevIOScreenMsg(DEVIO_SCR_RED,"Creation du canal\n");
				if(SCXICreateInChanAna64 (szTaskName,
										  sCommonParam.ulTypeAna,
										  sCommonParam.dRate,
										  sCommonParam.ulNbSamples,
										  sCommonParam.dGain,
										  sCommonParam.dFilterFreq,
										  pszChanNames,
										  sCommonParam.dValMin,
										  sCommonParam.dValMax,
										  sCommonParam.dParam1,
										  sCommonParam.dParam2,
										  sCommonParam.dParam3,
										  sCommonParam.dParam4,
										  sCommonParam.dParam5,
										  sCommonParam.szParam,
										  szBuffErr,
										  sizeof(szBuffErr),
										  &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ)
										  ))
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\nLecture Automatique ANA : %s \n",pszChanNames);
					DevIOScreenMsg(DEVIO_SCR_RED,"Erreur creation canal (tache = %d)\n",
						           G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);

					usError = DEVIO_NO_OK;
				}

			}
			if(!usError)
			{
//				DevIOScreenMsg(DEVIO_SCR_RED,"Lecture du canal (tache = %d)\n",
//						           G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);

				usError = DevIOSCXIReadEANA(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ,
					                        usIndEq, usIndSC, usIndMod,
											usNbChan, pszChanNames, sCommonParam, pdValue, pulNbRead);

				if(usError)
				{
					sprintf(szTaskName,"TASK_EANA_%d", usNbEANATask-1);
					DevIOScreenMsg(DEVIO_SCR_RED,"Libération canal %s (tache = %d)\n",
										szTaskName,
										G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);

					// On libère la canal
					SCXIClearChan(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ);
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[0]].ulTaskDAQ = 0;

				}
			}

			if(usError)
			{
//				DevIOScreenMsg(DEVIO_SCR_RED,"Erreur lecture : %s \n", pszChanNames);
			}
			else
			{
//				DevIOScreenMsg(DEVIO_SCR_BLUE,"Lecture OK : %s \n", pszChanNames);
			}


			for(i=0; i<usNbChan; i++)
			{
				// Si Changement d'état ou de valeur ou si remontée forcée
				if(bAlwaysSetVal ||
				   DevIOSCXICtrlChangeForChan(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]],
					                          pucValue[i], pdValue[i], usError))
				{
					
					//*******************************************//
					// Mise à jour de la base de données locale  //
					//*******************************************//

					// La valeur (si pas d'erreur et lu)
					if(!usError && *pulNbRead)
					{
						G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue = pdValue[i];
					}

					// L'état
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState = usError;
					_ftime( &sTimePtr );

					// La datation
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime.ulTimeT = sTimePtr.time ;
					G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime.usMs = sTimePtr.millitm;

					//*********************************************//
					// Il faut remonter la donnée au serveur DevIO //
					//*********************************************//

					memset(&sReadData,0,sizeof(sReadData));

					// Concernant l'interface équipement
					// Son numéro
					sReadData.sHeader.sPassport.usNumEquipmentInterface = G_sCtx.usID;

					// Concernant l'équipement
					// Son adresse (inconnu)
					strcpy(sReadData.aucEquipmentAddress,  G_sCtx.psEqList[usIndEq].aucAddress);
					// son "call" adresse
					strcpy(sReadData.aucEquipmentCallAddress, G_sCtx.psEqList[usIndEq].aucAddress);
					// ses paramètres
					strcpy(sReadData.aucEquipmentParameters, "");
					// Son handle
					sReadData.hEquipmentHandle = G_sCtx.psEqList[usIndEq].hHandle;
					// Status
					sReadData.sHeader.sStatus.usEquipment = G_sCtx.psEqList[usIndEq].usStatus;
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
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].aucAddress);
					// Son Handle
					sReadData.sObject[0].hHandle = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].hHandle;
					// Son type I/O
					sReadData.sObject[0].usTypeIO = DEVIO_INPUT;
					// Son type DevI/O
					sReadData.sObject[0].usType = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usType;
					// Sa valeur
					switch(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usType)
					{
						case DEVIO_DATA_BOOL: 
							sReadData.sObject[0].sValue.b = (BOOL)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_BYTE: 
							sReadData.sObject[0].sValue.by = (BYTE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_UCHAR: 
							sReadData.sObject[0].sValue.uc = (UCHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_CHAR: 
							sReadData.sObject[0].sValue.c = (CHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_USHORT: 
							sReadData.sObject[0].sValue.us = (USHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_SHORT: 
							sReadData.sObject[0].sValue.s = (SHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_UINT: 
							sReadData.sObject[0].sValue.ui = (UINT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_INT: 
							sReadData.sObject[0].sValue.i = (INT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_ULONG: 
							sReadData.sObject[0].sValue.ul = (ULONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_LONG: 
							sReadData.sObject[0].sValue.l = (LONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_FLOAT: 
							sReadData.sObject[0].sValue.f = (FLOAT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						case DEVIO_DATA_DOUBLE: 
							sReadData.sObject[0].sValue.d = (DOUBLE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].dValue;
							break;
						default:
							G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState = DEVIO_BAD_CONFIG;
							break;
					}
					// Son Etat 
					sReadData.sObject[0].usState = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].usState;

					// Son Horodatage (pris dans le contexte)
					sReadData.sObject[0].sTime = 
						   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[pusChanIDs[i]].sTime;

					// Envoi au serveur devIO
					usErr = DevIOReqSend(G_sCtx.aucServerName,
									     DEVIO_RID_UNSOLLICITED_READ,
										 &sReadData,
										 sizeof(sReadData),
										 DEVIO_PRIORITY_MIDLE_HIGHT);

					///DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,&sReadData);
				}

			}
			break;
		default:
			// C'est une sortie, on ne fait rien
			break;

	}

	return(usError);
}

USHORT DevIOSCXIAutoReadDataRTD(USHORT usIndEq,
								USHORT usIndSC,
								USHORT usIndMod,
								USHORT usIndChan,
								DOUBLE dTemperature,
								BOOL   bAlwaysSetVal,
								USHORT usError)
{
	USHORT				usErr=DEVIO_OK;
	struct _timeb		sTimePtr ;
	DEVIO_SRV_READWRITE	sReadData;
	static USHORT		usNbERTDTask=0;

	if(bAlwaysSetVal ||
	   DevIOSCXICtrlChangeForChan(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan],
					              0, dTemperature, usError))
	{
		//*******************************************//
		// Mise à jour de la base de données locale  //
		//*******************************************//

		// La valeur (si pas d'erreur)
		if(!usError)
		{
			G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue = dTemperature;
		}

		// L'état
		G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usState = usError;
		_ftime( &sTimePtr );

		// La datation
		G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].sTime.ulTimeT = sTimePtr.time ;
		G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].sTime.usMs = sTimePtr.millitm;

		//*********************************************//
		// Il faut remonter la donnée au serveur DevIO //
		//*********************************************//

		memset(&sReadData,0,sizeof(sReadData));

		// Concernant l'interface équipement
		// Son numéro
		sReadData.sHeader.sPassport.usNumEquipmentInterface = G_sCtx.usID;

		// Concernant l'équipement
		// Son adresse (inconnu)
		strcpy(sReadData.aucEquipmentAddress,  G_sCtx.psEqList[usIndEq].aucAddress);
		// son "call" adresse
		strcpy(sReadData.aucEquipmentCallAddress, G_sCtx.psEqList[usIndEq].aucAddress);
		// ses paramètres
		strcpy(sReadData.aucEquipmentParameters, "");
		// Son handle
		sReadData.hEquipmentHandle = G_sCtx.psEqList[usIndEq].hHandle;
		// Status
		sReadData.sHeader.sStatus.usEquipment = G_sCtx.psEqList[usIndEq].usStatus;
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
			   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].aucAddress);
		// Son Handle
		sReadData.sObject[0].hHandle = 
			   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].hHandle;
		// Son type I/O
		sReadData.sObject[0].usTypeIO = DEVIO_INPUT;
		// Son type DevI/O
		sReadData.sObject[0].usType = 
			   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usType;
		// Sa valeur
		switch(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usType)
		{
			case DEVIO_DATA_BOOL: 
				sReadData.sObject[0].sValue.b = (BOOL)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_BYTE: 
				sReadData.sObject[0].sValue.by = (BYTE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_UCHAR: 
				sReadData.sObject[0].sValue.uc = (UCHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_CHAR: 
				sReadData.sObject[0].sValue.c = (CHAR)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_USHORT: 
				sReadData.sObject[0].sValue.us = (USHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_SHORT: 
				sReadData.sObject[0].sValue.s = (SHORT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_UINT: 
				sReadData.sObject[0].sValue.ui = (UINT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_INT: 
				sReadData.sObject[0].sValue.i = (INT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_ULONG: 
				sReadData.sObject[0].sValue.ul = (ULONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_LONG: 
				sReadData.sObject[0].sValue.l = (LONG)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_FLOAT: 
				sReadData.sObject[0].sValue.f = (FLOAT)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			case DEVIO_DATA_DOUBLE: 
				sReadData.sObject[0].sValue.d = (DOUBLE)G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;
				break;
			default:
				G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usState = DEVIO_BAD_CONFIG;
				break;
		}
		// Son Etat 
		sReadData.sObject[0].usState = 
			   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usState;

		// Son Horodatage (pris dans le contexte)
		sReadData.sObject[0].sTime = 
			   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].sTime;

		// Envoi au serveur devIO
		usErr = DevIOReqSend(G_sCtx.aucServerName,
							 DEVIO_RID_UNSOLLICITED_READ,
							 &sReadData,
							 sizeof(sReadData),
							 DEVIO_PRIORITY_MIDLE_HIGHT);

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
DevIOScreenMsg(DEVIO_SCR_GREEN,"\n %s : %f °C", sReadData.sObject[0].aucAddress, (float)sReadData.sObject[0].sValue.d);
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

	}

	return usErr;
}



VOID DevIOSCXIReadThread(VOID)
{
	USHORT				usError = DEVIO_OK;
	USHORT				usIndEq, usIndSC, usIndMod, usIndChan;
	USHORT				usNbChan;
	CHAR				szChanNamesList[(SCXI_MAX_CHANNEL_NAME+2)*SCXI_MAX_CHANNEL_BY_READ];
	CHAR				szChanName[SCXI_MAX_CHANNEL_NAME+1];
	USHORT				ausChanID[SCXI_MAX_CHANNEL_BY_READ];
	UCHAR				aucValue[SCXI_MAX_CHANNEL_BY_READ];
	DOUBLE				adValue[SCXI_MAX_CHANNEL_BY_READ];
	ULONG				ulNbRead;
	USHORT				usEqStatus;
	DEVIO_SRV_STATUS	sSrvStatus;
	BOOL				bCycle=FALSE;
	BOOL				bAlwaysSetVal=FALSE;


	while(!G_sCtx.bEnd)
	{
		for(usIndEq=0; usIndEq<G_sCtx.usNbEq; usIndEq++)
		{
			// Si les cycles de lecture doivent être faits (connexion effective)
			if(G_sCtx.psEqList[usIndEq].bCycle)
			{
				if(!bCycle)
				{
					// On mémorise l'activation des cycles
					bCycle = TRUE;

					// Pour le premier cycle, toutes les valeurs 
					// doivent être remontées
					bAlwaysSetVal = TRUE;

					// On attend avant de commencer
					Sleep(G_sCtx.ulDelayStartCycle);
				}
				else
				{
					// Le premier cycle est passé, on remonte les valeurs
					// que sur changement (valeur ou état)
					bAlwaysSetVal = FALSE;
				}

				// Considère l'équipement comme OK
				usEqStatus = DEVIO_OK;

				for(usIndSC=0; usIndSC<G_sCtx.psEqList[usIndEq].usNbSC; usIndSC++)
				{
					for(usIndMod=0; 
						usIndMod<G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNbMod; 
						usIndMod++)
					{
						usNbChan=0;
						for(usIndChan=0; 
							usIndChan<G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNbChan; 
							usIndChan++)
						{
							// On ne traite pas ici les RTD
							if(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType == SCXI_ETOR ||
							   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType == SCXI_EANA ||
							   G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType == SCXI_ETHT )
							{
								// Si la requête de lecture est "vide" (c'est le premier canal)
								// on l'ajoute sans condition à la liste des canaux à lire
								if(!usNbChan)
								{
									ausChanID[usNbChan] = usIndChan;
									DevIOSCXICreateFullChanName(szChanNamesList,
																G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType,
																G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNum, 
																G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNum, 
																G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usNum);

									usNbChan++;
								}
								else 
								{
									// Il y a déjà des canaux dans la requête :
									// le nouveau canal doit être de même type et avoir les mêmes options
									// que les précédents
									if(!DevIOSCXICompareChanType(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan-1], 
																 G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]))
									{
										ausChanID[usNbChan] = usIndChan;
										DevIOSCXICreateFullChanName(szChanName,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNum, 
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNum, 
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usNum);
										strcat(szChanNamesList,",");
										strcat(szChanNamesList,szChanName);
										usNbChan++;
									}
									else
									{
										// On procède à la lecture
										usError = DevIOSCXIAutoReadData(usNbChan,
																		szChanNamesList,
																		ausChanID,
																		aucValue,
																		adValue,
																		&ulNbRead,
																		G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].usIOType,
																		G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].sParameters,
																		usIndEq,
																		usIndSC,
																		usIndMod,
																		bAlwaysSetVal);
										if(usError)
										{
											// L'équipement est en erreur
											usEqStatus = usError;
										}

										usNbChan = 0;

										// On place le canal dans la requête
										ausChanID[usNbChan] = usIndChan;
										DevIOSCXICreateFullChanName(szChanNamesList,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNum, 
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNum, 
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usNum);
										usNbChan++;
									}
								}

								if(usNbChan >= SCXI_MAX_CHANNEL_BY_READ)
								{
									// On procède à la lecture
									usError = DevIOSCXIAutoReadData(usNbChan,
																	szChanNamesList,
																	ausChanID,
																	aucValue,
																	adValue,
																	&ulNbRead,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].usIOType,
																	G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].sParameters,
																	usIndEq,
																	usIndSC,
																	usIndMod,
																	bAlwaysSetVal);
									if(usError)
									{
										// L'équipement est en erreur
										usEqStatus = usError;
									}

									usNbChan = 0;
								}
							}
						}
						if(usNbChan)
						{
							// On procède à la lecture
							usError = DevIOSCXIAutoReadData(usNbChan,
															szChanNamesList,
															ausChanID,
															aucValue,
															adValue,
															&ulNbRead,
															G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].usIOType,
															G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[ausChanID[0]].sParameters,
															usIndEq,
															usIndSC,
															usIndMod,
															bAlwaysSetVal);
							if(usError)
							{
								// L'équipement est en erreur
								usEqStatus = usError;
							}

							usNbChan = 0;
						}
					}
				}// End SC loop

				if(usEqStatus != G_sCtx.psEqList[usIndEq].usStatus)
				{
					// Le status de l'équipement a changé : il faut le remonter
					memset(&sSrvStatus,0,sizeof(sSrvStatus));
					sSrvStatus.sObjectId.hObjectHandle		= G_sCtx.psEqList[usIndEq].hHandle;
					sSrvStatus.sObjectId.usObjectType		= DEVIO_EQUIPMENT ;
					sSrvStatus.sStatus.usEquipment			= usEqStatus;
					sSrvStatus.sStatus.usEquipmentInterface	= DEVIO_OK;
					sSrvStatus.bHeritage = FALSE;

					DevIOReqSend(G_sCtx.aucServerName,
								 DEVIO_RID_STATUS,
								 &sSrvStatus,
								 sizeof(sSrvStatus),
								 DEVIO_PRIORITY_MIDLE_HIGHT);

					DevIOScreenMsg(DEVIO_SCR_RED,"Lecture ETOR, EANA et ETHT\n");
					DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_STATUS,&sSrvStatus);

					// Mise à jour de la base locale
					G_sCtx.psEqList[usIndEq].usStatus = usEqStatus;
				}

			} // End if Cycle
			else
			{
				if(bCycle)
				{
					bCycle = FALSE;
				}
			}
		} // End Equipment loop

		Sleep(SCXI_AUTO_READ_STEP);

		// Pour chaque module, on effectue une lecture de toutes les entrées
		// (une lecture par module)

	}
}


VOID DevIOSCXIReadThreadRTD(VOID)
{
	USHORT				usError = DEVIO_OK;
	USHORT				usIndEq, usIndSC, usIndMod, usIndChan;
	USHORT				usNbChan;
	USHORT				usEqStatus;
	DEVIO_SRV_STATUS	sSrvStatus;
	BOOL				bCycle=FALSE;
	BOOL				bAlwaysSetVal=FALSE;

	UCHAR				szDMMRessourceName[20];
	UCHAR				szSwitchDeviceName[20];			
	UCHAR				szSwitchScanList[300];
	UCHAR				szTemp[30];
	DOUBLE				dDMMRange, dDMMResolution, dDMMInterval;
	ULONG				ulDMMSampleCount, ulSwitchTopology, ulDMMSession, ulTaskHandle;
	ULONG				ulNbTemperaturesReaded, ulNbRTDByModule, ulInd;
	USHORT				usInd;
	DOUBLE				*pdTemperatures;
	BOOL				bDMMInitialized=FALSE;
	LONG				lErr=-1;



	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//						HYPOTHESES POUR LES RTD 
	// - Une et une seule carte PCI multimètre (DMM) est utilisé par Interface d'échange. 
	//   (le numéro du device est passé en argument de l'IE)
	// - Les RTD sont toutes du même type : 2 ou 4 2 fils (passé en argument de l'IE)
	// - Un seul et unique châssis est utilisé pour les RTD (passé en argument de l'IE)
	// - Les Modules RTD dans le châssis dédié sont des multiplexers avec 16 entrées en 4 fils et 32 en 2 fils.
	// - Le nombre de modules RTD est passé en argument de l'IE.
	// - Les numéros des modules utilisés sont toujours consécutifs (pas de trous)
	// - Le numéro du module pour la source du trigger est passé en argument de l'IE
	// - Le calcul des températures à partir des résistances mesurées est fait à partir de l'Équation de Callendar-Van Dusen
	//   et des coefficients pour RTD de type 3851 
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	//
	// On commence par configurer le multimètre pour les mesures des RTD
	//

	sprintf(szDMMRessourceName, "Dev%d", G_sCtx.usNumDeviceDMM);
	dDMMRange = 1000; // 1000 Ohms
	dDMMResolution = 0.010; 
	dDMMInterval = 0.015;   // Intervalle de 15 ms entre les mesures
	switch(G_sCtx.usWireModeRTD)
	{
		case 2 :
			ulSwitchTopology = SCXI_2WIRE;
			// en deux fils on a 32 channels par module
			ulNbRTDByModule = 32;
			break;
		case 4 :
		default:
			ulSwitchTopology = SCXI_4WIRE;
			// en deux fils on a 16 channels par module
			ulNbRTDByModule = 16;
			break;
	}
	ulDMMSampleCount = ulNbRTDByModule * G_sCtx.usNbModuleRTD;
	sprintf(szSwitchDeviceName, "SC%dMod%d", G_sCtx.usNumScRTD, G_sCtx.usNumFirstModuleRTD);
	sprintf(szSwitchScanList, "");
	for(usInd=G_sCtx.usNumFirstModuleRTD; usInd<(G_sCtx.usNumFirstModuleRTD+G_sCtx.usNbModuleRTD); usInd++)
	{
		sprintf(szTemp, "/SC%dMod%d/ch0:%d->com0;", G_sCtx.usNumScRTD, usInd, ulNbRTDByModule-1);
		strcat(szSwitchScanList, szTemp);
	}


	pdTemperatures = (DOUBLE*)malloc(sizeof(DOUBLE)*ulDMMSampleCount);

	if(pdTemperatures)
	{
		while(!G_sCtx.bEnd)
		{
			lErr = 0;

			if(!bDMMInitialized)
			{
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Configuration du DMM et du Multiplexer (pour RTD)\n", lErr);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   DMM Ressource : %s\n", szDMMRessourceName);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   DMM Range : %f\n", (float)dDMMRange);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   DMM Resolution : %f\n", (float)dDMMResolution);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   DMM Sample Count : %d\n", ulDMMSampleCount);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   DMM Interval : %f\n", (float)dDMMInterval);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   Switch Device : %s\n", szSwitchDeviceName);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   Switch Scan List : %s\n", szSwitchScanList);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   Switch Topology : %d\n", ulSwitchTopology);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   Chassis : %d\n", G_sCtx.usNumScRTD);
 				DevIOScreenMsg(DEVIO_SCR_BLUE,"   Module Trigger : %d\n", G_sCtx.usNumTriggerSourceRTD);

				// Config du DMM
				lErr = SCXIConfigRTDMeasurement(szDMMRessourceName,
												 dDMMRange,
												 dDMMResolution,
												 ulDMMSampleCount,
												 dDMMInterval,
												 szSwitchDeviceName,
												 szSwitchScanList,
												 ulSwitchTopology,
												 G_sCtx.usNumScRTD,
												 G_sCtx.usNumTriggerSourceRTD,
												 &ulDMMSession,
												 &ulTaskHandle);

			}

			if(!lErr)
			{
				// La config du DMM et du multiplexeur s'est bien passée

				bDMMInitialized = TRUE;

			
				// Si au moins un équipement de connecté
				if(G_sCtx.usNbEqConnected)
				{
					// DEMANDE DE L'ENSEMBLE DES TEMPERATURES
					if (SCXIReadRTDMeasurement(ulDMMSession, 
										   ulTaskHandle,
										   ulDMMSampleCount,
										   pdTemperatures,
										   &ulNbTemperaturesReaded) >= 0)
					{
						// Pour tous les équipements
						for(usIndEq=0; usIndEq<G_sCtx.usNbEq; usIndEq++)
						{
							// Si les cycles de lecture doivent être faits (connexion effective)
							if(G_sCtx.psEqList[usIndEq].bCycle)
							{
								if(!bCycle)
								{
									// On mémorise l'activation des cycles
									bCycle = TRUE;

									// Pour le premier cycle, toutes les valeurs 
									// doivent être remontées
									bAlwaysSetVal = TRUE;

									// On attend avant de commencer
									Sleep(G_sCtx.ulDelayStartCycle);
								}
								else
								{
									// Le premier cycle est passé, on remonte les valeurs
									// que sur changement (valeur ou état)
									bAlwaysSetVal = FALSE;
								}

								// Considère l'équipement comme OK
								usEqStatus = DEVIO_OK;


								for(usIndSC=0; usIndSC<G_sCtx.psEqList[usIndEq].usNbSC; usIndSC++)
								{
									for(usIndMod=0; 
										usIndMod<G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNbMod; 
										usIndMod++)
									{
										usNbChan=0;
										for(usIndChan=0; 
											usIndChan<G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNbChan; 
											usIndChan++)
										{
											// On ne traite ici que les RTD
											if(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType == SCXI_ERTD)
											{
												// Recherche de l'indice dans le tableaux des valeurs remontées
												ulInd = (G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNum-1)*ulNbRTDByModule+
														G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usNum-
														(G_sCtx.usNumFirstModuleRTD-1)*ulNbRTDByModule;

												if(ulInd < ulNbTemperaturesReaded)
												{
													usError = DEVIO_OK;
												}
												else
												{
													// L'info est en erreur
													usError = DEVIO_NO_OK;

													// L'équipement est en erreur
													usEqStatus = DEVIO_NO_OK;
												}

												
												// On prend la valeur
												usError = DevIOSCXIAutoReadDataRTD(usIndEq,
																				   usIndSC,
																				   usIndMod,
																				   usIndChan,
																				   pdTemperatures[ulInd],
																				   bAlwaysSetVal,
																				   usError);
											}
										}
									}
								}// End SC loop

								if(usEqStatus != G_sCtx.psEqList[usIndEq].usStatus)
								{
									// Le status de l'équipement a changé : il faut le remonter
									memset(&sSrvStatus,0,sizeof(sSrvStatus));
									sSrvStatus.sObjectId.hObjectHandle		= G_sCtx.psEqList[usIndEq].hHandle;
									sSrvStatus.sObjectId.usObjectType		= DEVIO_EQUIPMENT ;
									sSrvStatus.sStatus.usEquipment			= usEqStatus;
									sSrvStatus.sStatus.usEquipmentInterface	= DEVIO_OK;
									sSrvStatus.bHeritage = FALSE;

									DevIOReqSend(G_sCtx.aucServerName,
												 DEVIO_RID_STATUS,
												 &sSrvStatus,
												 sizeof(sSrvStatus),
												 DEVIO_PRIORITY_MIDLE_HIGHT);

									DevIOScreenMsg(DEVIO_SCR_RED,"Lecture ERTD\n");
									DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_STATUS,&sSrvStatus);

									// Mise à jour de la base locale
									G_sCtx.psEqList[usIndEq].usStatus = usEqStatus;
								}

							} // End if Cycle
							else
							{
								if(bCycle)
								{
									bCycle = FALSE;
								}
							}
						} // End Equipment loop
					}
					else
					{
						// Erreur de lecture, il faut réinitialiser le DMM
						bDMMInitialized = FALSE;
						SCXICloseDMM(ulDMMSession);
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur lors de la lecture des RTD \n");
					}
				}
				else
				{
					// Aucun équipement de connecté, c'est pas la peine de lire (on temporise)
					Sleep(100);
				}
			}
			else
			{
 				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur (Err=%d) lors de la configuration du DMM et du Multiplexer (pour RTD)\n", lErr);
				// On temporise avant une nouvelle tentative de configuration du DMM
				Sleep(3000); 
			}
		}

		if(bDMMInitialized)
		{
			SCXICloseDMM(ulDMMSession);
			Beep(500,500);
		}
	}
	else
	{
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur System (allocation mémoire pour RTD)\n");
	}
}
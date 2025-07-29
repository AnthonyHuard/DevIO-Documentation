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
/** FILE NAME: DEVIOIESCXIRead.c					V1.O					 **/	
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
/**	17/03/2006	Création													 **/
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



USHORT DevIOSCXIReadETOR(ULONG	ulTask,
						 USHORT usIndEq, USHORT usIndSC, USHORT usIndMod,
						 USHORT usNbChans, PSZ pszChanNames, PUCHAR pucValue, PULONG pulNbRead)
{
	USHORT	usError = DEVIO_OK;
	LONG	lErr;
	CHAR	szBuffErr[MAX_PATH+1];
	CHAR	szChanNames[15+1];

	DevIOMutexRequest(G_sCtx.hMutexIO, INFINITE);
//@@@	DevIOMutexRequest(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].hMutex, INFINITE);

	if(!ulTask)
	{
		lErr = SCXICreateChanAndReadDLines ("",(ULONG)usNbChans, pszChanNames, pucValue, pulNbRead, szBuffErr, sizeof(szBuffErr));

	}
	else
	{
		lErr = SCXIReadDLines (ulTask,(ULONG)usNbChans, pucValue, pulNbRead, szBuffErr, sizeof(szBuffErr));
	}

	DevIOMutexRelease(G_sCtx.hMutexIO);
//@@@	DevIOMutexRelease(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].hMutex);

	if(lErr)
	{
		memset(szChanNames,0,sizeof(szChanNames));
		memcpy(szChanNames,pszChanNames, min(strlen(pszChanNames),sizeof(szChanNames)-1));
		DevIOScreenMsg(DEVIO_SCR_RED,"Erreur lecture de %s ... (tache %d) :  \"%s\" \n", szChanNames, ulTask, szBuffErr);
		usError = DEVIO_NO_OK;
	}
	else
	{
//		memset(szChanNames,0,sizeof(szChanNames));
//		memcpy(szChanNames,pszChanNames, min(strlen(pszChanNames),sizeof(szChanNames)-1));
//		DevIOScreenMsg(DEVIO_SCR_BLUE,"Lecture de %s ... (tache %d) OK\n", szChanNames, ulTask);
	}

	return(usError);
}

USHORT DevIOSCXIReadEANA(ULONG	ulTask,
						 USHORT usIndEq, USHORT usIndSC, USHORT usIndMod,
						 USHORT usNbChans, PSZ pszChanNames, 
						 SCXI_PARAMCHAN	sParamChan, PDOUBLE pdValue, PULONG pulNbRead)
{
	USHORT	usError = DEVIO_OK;
	LONG	lErr;
	CHAR	szBuffErr[MAX_PATH+1];
	CHAR	szChanNames[15+1];

	DevIOMutexRequest(G_sCtx.hMutexIO, INFINITE);
//@@@	DevIOMutexRequest(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].hMutex, INFINITE);

	if(!ulTask)
	{
		lErr = SCXICreateChanAndReadAna64 ("",
										   sParamChan.ulTypeAna,
										   sParamChan.dRate,
										   sParamChan.ulNbSamples,
										   sParamChan.dGain,
										   sParamChan.dFilterFreq,
										   (ULONG)usNbChans,
										   pszChanNames,
										   pdValue,
										   pulNbRead,
										   sParamChan.dValMin,
										   sParamChan.dValMax,
										   sParamChan.dParam1,
										   sParamChan.dParam2,
										   sParamChan.dParam3,
										   sParamChan.dParam4,
										   sParamChan.dParam5,
										   sParamChan.szParam,
										   szBuffErr,
										   sizeof(szBuffErr));
	}
	else
	{
		lErr = SCXIReadAna64 (ulTask,
							  (ULONG)sParamChan.ulTypeAna,
 						      (ULONG)usNbChans,
							  sParamChan.ulNbSamples,
							  pdValue,
							  pulNbRead,
							  szBuffErr,
							  sizeof(szBuffErr)
							 );
	}

	DevIOMutexRelease(G_sCtx.hMutexIO);
//@@@	DevIOMutexRelease(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].hMutex);

	if(lErr)
	{
		memset(szChanNames,0,sizeof(szChanNames));
		memcpy(szChanNames,pszChanNames, min(strlen(pszChanNames),sizeof(szChanNames)-1));
		DevIOScreenMsg(DEVIO_SCR_RED,"Erreur lecture de %s ... (tache %d) :  \"%s\" \n", szChanNames, ulTask, szBuffErr);
		usError = DEVIO_NO_OK;
	}
	else
	{
//		memset(szChanNames,0,sizeof(szChanNames));
//		memcpy(szChanNames,pszChanNames, min(strlen(pszChanNames),sizeof(szChanNames)-1));
//		DevIOScreenMsg(DEVIO_SCR_BLUE,"Lecture de %s ... (tache %d) OK\n", szChanNames, ulTask);
	}

	return(usError);
}


USHORT DevIOSCXIReadData(USHORT usRid, 
						 USHORT usLength, 
						 USHORT usPriority,
						 PDEVIO_SRV_READ pReadData)
{
	USHORT			usError = DEVIO_OK;
	USHORT			usTypeES;
	USHORT			usNumChassis;
	USHORT			usNumModule;
	USHORT			usNumCanal;
	USHORT			usIndEq;
	USHORT			usIndSC;
	USHORT			usIndMod;
	USHORT			usIndChan;
	SCXI_PARAMCHAN	sParamChan;
	double			dValue;
	ULONG			ulNbRead;
	UCHAR			ucValue;
	CHAR			szNomCanal[SCXI_MAX_CHANNEL_NAME+1];
	USHORT			usCmp;
	struct _timeb	sTimePtr ;

	memset(&sParamChan,0,sizeof(sParamChan));

	for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
	{
		if(!DevIOSCXICheckAddIO(pReadData->sObject[usCmp].aucAddress,
						   	    &usTypeES, &usNumChassis,&usNumModule,&usNumCanal))
		{
			// L'entité à lire peut être une entrée TOR ou ANA
			// Si elle est de type ANA, elle peut être de type courant, tension,
			// thermocouple ou RTD

			// Init de l'état à OK
			pReadData->sObject[usCmp].usState = DEVIO_OK;

			// Création du nom complet du canal
			DevIOSCXICreateFullChanName(szNomCanal, 
										usTypeES, 
										usNumChassis,
										usNumModule,
										usNumCanal);

			// L'entrée doit être dans la base locale
			usError = DevIOSCXISearchChan2(pReadData->hEquipmentHandle,
										   usNumChassis,
										   usNumModule,
										   usNumCanal,
										   &usIndEq,
										   &usIndSC,
										   &usIndMod,
										   &usIndChan);
			if(!usError)
			{
				switch(usTypeES)
				{
					case SCXI_ETOR:
						// Entrée TOR
						usError = DevIOSCXIReadETOR(0, usIndEq, usIndSC, usIndMod, 
							                        1, szNomCanal, &ucValue, &ulNbRead);

						if(!usError)
						{
							if(ulNbRead)
							{
								switch(pReadData->sObject[usCmp].usType)
								{
									case DEVIO_DATA_BOOL: 
										pReadData->sObject[usCmp].sValue.b = (BOOL)ucValue;
										break;
									case DEVIO_DATA_BYTE: 
										pReadData->sObject[usCmp].sValue.by = (BYTE)ucValue;
										break;
									case DEVIO_DATA_UCHAR: 
										pReadData->sObject[usCmp].sValue.uc = (UCHAR)ucValue;
										break;
									case DEVIO_DATA_CHAR: 
										pReadData->sObject[usCmp].sValue.c = (CHAR)ucValue;
										break;
									case DEVIO_DATA_USHORT: 
										pReadData->sObject[usCmp].sValue.us = (USHORT)ucValue;
										break;
									case DEVIO_DATA_SHORT: 
										pReadData->sObject[usCmp].sValue.s = (SHORT)ucValue;
										break;
									case DEVIO_DATA_UINT: 
										pReadData->sObject[usCmp].sValue.ui = (UINT)ucValue;
										break;
									case DEVIO_DATA_INT: 
										pReadData->sObject[usCmp].sValue.i = (INT)ucValue;
										break;
									case DEVIO_DATA_ULONG: 
										pReadData->sObject[usCmp].sValue.ul = (ULONG)ucValue;
										break;
									case DEVIO_DATA_LONG: 
										pReadData->sObject[usCmp].sValue.l = (LONG)ucValue;
										break;
									case DEVIO_DATA_FLOAT: 
										pReadData->sObject[usCmp].sValue.f = (FLOAT)ucValue;
										break;
									case DEVIO_DATA_DOUBLE: 
										pReadData->sObject[usCmp].sValue.d = (DOUBLE)ucValue;
										break;
									default:
										pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
										break;
								}
							}
							else
							{
								// La lecture n'est pas en erreur, mais elle n'est pas effective
								pReadData->sObject[usCmp].usState = DEVIO_BUSY;
							}
						}
						else
						{
							pReadData->sObject[usCmp].usState = DEVIO_NO_OK;
						}
						break;

					case SCXI_EANA:
					case SCXI_ETHT:
					// case SCXI_ERTD: les RTD sont traitées différemment

						DevIOSCXIExtractParamES (pReadData->sObject[usCmp].aucParameters,
												 usTypeES,
												 &sParamChan);

						usError = DevIOSCXIReadEANA(0, usIndEq, usIndSC, usIndMod, 
							                        1, szNomCanal, sParamChan, &dValue, &ulNbRead);

						if(!usError)
						{
							if(ulNbRead)
							{
								switch(pReadData->sObject[usCmp].usType)
								{
									case DEVIO_DATA_BOOL: 
										pReadData->sObject[usCmp].sValue.b = (BOOL)dValue;
										break;
									case DEVIO_DATA_BYTE: 
										pReadData->sObject[usCmp].sValue.by = (BYTE)dValue;
										break;
									case DEVIO_DATA_UCHAR: 
										pReadData->sObject[usCmp].sValue.uc = (UCHAR)dValue;
										break;
									case DEVIO_DATA_CHAR: 
										pReadData->sObject[usCmp].sValue.c = (CHAR)dValue;
										break;
									case DEVIO_DATA_USHORT: 
										pReadData->sObject[usCmp].sValue.us = (USHORT)dValue;
										break;
									case DEVIO_DATA_SHORT: 
										pReadData->sObject[usCmp].sValue.s = (SHORT)dValue;
										break;
									case DEVIO_DATA_UINT: 
										pReadData->sObject[usCmp].sValue.ui = (UINT)dValue;
										break;
									case DEVIO_DATA_INT: 
										pReadData->sObject[usCmp].sValue.i = (INT)dValue;
										break;
									case DEVIO_DATA_ULONG: 
										pReadData->sObject[usCmp].sValue.ul = (ULONG)dValue;
										break;
									case DEVIO_DATA_LONG: 
										pReadData->sObject[usCmp].sValue.l = (LONG)dValue;
										break;
									case DEVIO_DATA_FLOAT: 
										pReadData->sObject[usCmp].sValue.f = (FLOAT)dValue;
										break;
									case DEVIO_DATA_DOUBLE: 
										pReadData->sObject[usCmp].sValue.d = (DOUBLE)dValue;
										break;
									default:
										pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
										break;
								}
							}
							else
							{
								// La lecture n'est pas en erreur, mais elle n'est pas effective
								pReadData->sObject[usCmp].usState = DEVIO_BUSY;
							}
						}
						else
						{
							pReadData->sObject[usCmp].usState = DEVIO_NO_OK;
						}

						break;

					case SCXI_ERTD:
						dValue = G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].dValue;

						switch(pReadData->sObject[usCmp].usType)
						{
							case DEVIO_DATA_BOOL: 
								pReadData->sObject[usCmp].sValue.b = (BOOL)dValue;
								break;
							case DEVIO_DATA_BYTE: 
								pReadData->sObject[usCmp].sValue.by = (BYTE)dValue;
								break;
							case DEVIO_DATA_UCHAR: 
								pReadData->sObject[usCmp].sValue.uc = (UCHAR)dValue;
								break;
							case DEVIO_DATA_CHAR: 
								pReadData->sObject[usCmp].sValue.c = (CHAR)dValue;
								break;
							case DEVIO_DATA_USHORT: 
								pReadData->sObject[usCmp].sValue.us = (USHORT)dValue;
								break;
							case DEVIO_DATA_SHORT: 
								pReadData->sObject[usCmp].sValue.s = (SHORT)dValue;
								break;
							case DEVIO_DATA_UINT: 
								pReadData->sObject[usCmp].sValue.ui = (UINT)dValue;
								break;
							case DEVIO_DATA_INT: 
								pReadData->sObject[usCmp].sValue.i = (INT)dValue;
								break;
							case DEVIO_DATA_ULONG: 
								pReadData->sObject[usCmp].sValue.ul = (ULONG)dValue;
								break;
							case DEVIO_DATA_LONG: 
								pReadData->sObject[usCmp].sValue.l = (LONG)dValue;
								break;
							case DEVIO_DATA_FLOAT: 
								pReadData->sObject[usCmp].sValue.f = (FLOAT)dValue;
								break;
							case DEVIO_DATA_DOUBLE: 
								pReadData->sObject[usCmp].sValue.d = (DOUBLE)dValue;
								break;
							default:
								pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
								break;
						}
						break;

					default:
						// Type d'entrée inconnu
						pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
						break;

				}
			}
			else
			{
				// l'entrée n'est pas dans la base locale (normalement c'est impossible
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			// L'adresse est mauvaise
			pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
		}
		
		// Datation courante
		_ftime( &sTimePtr );
		pReadData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}

	return(usError);
}

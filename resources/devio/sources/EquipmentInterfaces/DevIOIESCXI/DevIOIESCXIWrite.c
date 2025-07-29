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
/** FILE NAME: DEVIOIESCXIWrite.c					V1.O					 **/	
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



USHORT DevIOSCXIWriteSTOR(PSZ pszChanName, PUCHAR pucValue)
{
	USHORT	usError = DEVIO_OK;
	LONG	lErr;
	CHAR	szBuffErr[MAX_PATH+1];


	DevIOMutexRequest(G_sCtx.hMutexIO, INFINITE);

	lErr = SCXICreateChanAndWriteDLines (1, pszChanName, pucValue, szBuffErr, sizeof(szBuffErr));

	DevIOMutexRelease(G_sCtx.hMutexIO);

	if(lErr)
	{
		usError = DEVIO_NO_OK;
		DevIOScreenMsg(DEVIO_SCR_RED,"Erreur Ecriture de %s (%d) : %s\n",pszChanName, *pucValue, szBuffErr);
	}

	return(usError);
}


USHORT DevIOSCXIWriteSANA(PSZ pszChanName, SCXI_PARAMCHAN sParamChan, PDOUBLE pdValue)
{
	USHORT	usError = DEVIO_OK;
	LONG	lErr;
	CHAR	szBuffErr[MAX_PATH+1];

	DevIOMutexRequest(G_sCtx.hMutexIO, INFINITE);
	lErr = SCXICreateChanAndWriteAna64 (sParamChan.ulTypeAna,
										1,
										pszChanName,
										pdValue,
										sParamChan.dValMin,
										sParamChan.dValMax,
										szBuffErr,
										sizeof(szBuffErr)
									   );
	DevIOMutexRelease(G_sCtx.hMutexIO);

	if(lErr)
	{
		usError = DEVIO_NO_OK;
		DevIOScreenMsg(DEVIO_SCR_RED,"Erreur Ecriture de %s (%f) : %s\n",pszChanName, *pdValue, szBuffErr);
	}

	return(usError);
}



USHORT DevIOSCXIWriteData(USHORT			usRid, 
						  USHORT			usLength, 
						  USHORT			usPriority,
						  PDEVIO_SRV_WRITE	pWriteData)
{
	USHORT			usError = DEVIO_OK;
	USHORT			usTypeES;
	USHORT			usNumChassis;
	USHORT			usNumModule;
	USHORT			usNumCanal;
	SCXI_PARAMCHAN	sParamChan;
	double			dValue;
	UCHAR			ucValue;
	CHAR			szNomCanal[SCXI_MAX_CHANNEL_NAME+1];
	USHORT			usCmp;
	struct _timeb	sTimePtr ;
	USHORT			usIndEq;
	USHORT			usIndSC;
	USHORT			usIndMod;
	USHORT			usIndChan;
	BOOL			bRun;
	SCXI_PARAMRAMP	sParamRamp;
	SCXI_PARAMPID	sParamPID;
	PSCXI_CHAN		psChan;


	memset(&sParamChan,0,sizeof(sParamChan));
	
	for(usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
	{
		psChan=NULL;

		if(!DevIOSCXICheckAddIO(pWriteData->sObject[usCmp].aucAddress,
							    &usTypeES, &usNumChassis,&usNumModule,&usNumCanal))
		{
			// La sortie est-elle dans la base locale
			if(!DevIOSCXISearchChan2(pWriteData->hEquipmentHandle,
									 usNumChassis,
									 usNumModule,
									 usNumCanal,
									 &usIndEq,
									 &usIndSC,
									 &usIndMod,
									 &usIndChan))
			{
				// La sortie est dans la base locale
				psChan = &(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan]);
			}

			// L'entité à écrire peut être une sortie TOR ou ANA
			// Si elle est de type ANA, elle peut être de type courant ou tension.

			// Création du nom complet du canal
			DevIOSCXICreateFullChanName(szNomCanal, 
										usTypeES, 
										usNumChassis,
										usNumModule,
										usNumCanal);

			switch(usTypeES)
			{
				case SCXI_STOR:
					// Sortie TOR

					switch(pWriteData->sObject[usCmp].usType)
					{
						case DEVIO_DATA_BOOL: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.b;
							break;
						case DEVIO_DATA_BYTE: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.by;
							break;
						case DEVIO_DATA_UCHAR: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.uc;
							break;
						case DEVIO_DATA_CHAR: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.c;
							break;
						case DEVIO_DATA_USHORT: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.us;
							break;
						case DEVIO_DATA_SHORT: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.s;
							break;
						case DEVIO_DATA_UINT: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.ui;
							break;
						case DEVIO_DATA_INT: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.i;
							break;
						case DEVIO_DATA_ULONG: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.ul;
							break;
						case DEVIO_DATA_LONG: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.l;
							break;
						case DEVIO_DATA_FLOAT: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.f;
							break;
						case DEVIO_DATA_DOUBLE: 
							ucValue = (UCHAR)pWriteData->sObject[usCmp].sValue.d;
							break;
						default:
							usError = DEVIO_BAD_CONFIG;
							break;
					}

					usError = DevIOSCXIWriteSTOR(szNomCanal, &ucValue);

					// Mise à jour de la base locale
					if(psChan)
					{
						// La valeur si OK
						if(!usError)
						{
							psChan->ucValue = ucValue;
						}
						// Etat
						psChan->usState = usError;

						// Datation courante
						_ftime( &sTimePtr );
						psChan->sTime.ulTimeT = sTimePtr.time;
						psChan->sTime.usMs = sTimePtr.millitm;
					}
					break;


				case SCXI_SANA:

					DevIOSCXIExtractParamES (pWriteData->sObject[usCmp].aucParameters,
											 usTypeES,
											 &sParamChan);

					switch(pWriteData->sObject[usCmp].usType)
					{
						case DEVIO_DATA_BOOL: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.b;
							break;
						case DEVIO_DATA_BYTE: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.by;
							break;
						case DEVIO_DATA_UCHAR: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.uc;
							break;
						case DEVIO_DATA_CHAR: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.c;
							break;
						case DEVIO_DATA_USHORT: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.us;
							break;
						case DEVIO_DATA_SHORT: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.s;
							break;
						case DEVIO_DATA_UINT: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.ui;
							break;
						case DEVIO_DATA_INT: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.i;
							break;
						case DEVIO_DATA_ULONG: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.ul;
							break;
						case DEVIO_DATA_LONG: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.l;
							break;
						case DEVIO_DATA_FLOAT: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.f;
							break;
						case DEVIO_DATA_DOUBLE: 
							dValue = (DOUBLE)pWriteData->sObject[usCmp].sValue.d;
							break;
						default:
							usError = DEVIO_BAD_CONFIG;
							break;
					}

					// Si pas de RAMP ou PID, on fait une écriture "normale"
					if(psChan)
					{
						// La sortie est dans la base locale
							
						if(psChan->sCtxRamp.bRun || psChan->sCtxPID.bRun)
						{
							// On retourne la valeur courante de la sortie
							switch(pWriteData->sObject[usCmp].usType)
							{
								case DEVIO_DATA_BOOL: 
									pWriteData->sObject[usCmp].sValue.b = (BOOL)psChan->dValue;
									break;
								case DEVIO_DATA_BYTE: 
									pWriteData->sObject[usCmp].sValue.by = (BYTE)psChan->dValue;
									break;
								case DEVIO_DATA_UCHAR: 
									pWriteData->sObject[usCmp].sValue.uc = (UCHAR)psChan->dValue;
									break;
								case DEVIO_DATA_CHAR: 
									pWriteData->sObject[usCmp].sValue.c = (CHAR)psChan->dValue;
									break;
								case DEVIO_DATA_USHORT: 
									pWriteData->sObject[usCmp].sValue.us = (USHORT)psChan->dValue;
									break;
								case DEVIO_DATA_SHORT: 
									pWriteData->sObject[usCmp].sValue.s = (SHORT)psChan->dValue;
									break;
								case DEVIO_DATA_UINT: 
									pWriteData->sObject[usCmp].sValue.ui = (UINT)psChan->dValue;
									break;
								case DEVIO_DATA_INT: 
									pWriteData->sObject[usCmp].sValue.i = (INT)psChan->dValue;
									break;
								case DEVIO_DATA_ULONG: 
									pWriteData->sObject[usCmp].sValue.ul = (ULONG)psChan->dValue;
									break;
								case DEVIO_DATA_LONG: 
									pWriteData->sObject[usCmp].sValue.l = (LONG)psChan->dValue;
									break;
								case DEVIO_DATA_FLOAT: 
									pWriteData->sObject[usCmp].sValue.f = (FLOAT)psChan->dValue;
									break;
								case DEVIO_DATA_DOUBLE: 
									pWriteData->sObject[usCmp].sValue.d = (DOUBLE)psChan->dValue;
									break;
								default:
									pWriteData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
									break;
							}

						}

						if(psChan->sCtxRamp.bRun)
						{
							// On lance la ramp (ou on la poursuit si déjà lancée)
							usError = DevIOSCXIStartRamp(usIndEq, usIndSC, usIndMod, usIndChan, dValue);
						}
						else if(psChan->sCtxPID.bRun)
						{
							// On lance la PID (ou on le poursuit si déjà lancé)
							usError = DevIOSCXIStartPID(usIndEq, usIndSC, usIndMod, usIndChan, dValue);

						}
						else
						{
							// Ecriture "normal"
							usError = DevIOSCXIWriteSANA(szNomCanal, sParamChan, &dValue);

							// Mise à jour de la base locale
							if(psChan)
							{
								// La valeur si OK
								if(!usError)
								{
									psChan->dValue = dValue;
								}
								// Etat
								psChan->usState = usError;

								// Datation courante
								_ftime( &sTimePtr );
								psChan->sTime.ulTimeT = sTimePtr.time;
								psChan->sTime.usMs = sTimePtr.millitm;
							}
						}
					}
					else
					{
						// Ecriture "normal"
						usError = DevIOSCXIWriteSANA(szNomCanal, sParamChan, &dValue);

						// Mise à jour de la base locale
						if(psChan)
						{
							// La valeur si OK
							if(!usError)
							{
								psChan->dValue = dValue;
							}
							// Etat
							psChan->usState = usError;

							// Datation courante
							_ftime( &sTimePtr );
							psChan->sTime.ulTimeT = sTimePtr.time;
							psChan->sTime.usMs = sTimePtr.millitm;
						}
					}
					break;

				default:
					// Type de sortie inconnu
					usError = DEVIO_BAD_CONFIG;
					break;

			}
		}
		else if(!DevIOSCXICheckAddSPRM(pWriteData->sObject[usCmp].aucAddress,
									   &usNumChassis,&usNumModule,&usNumCanal))
		{
			//
			// Il s'agit d'un paramétrage
			//

			// Le paramétrage doit être affectée à une sortie ANA uniquement
			if(!DevIOSCXISearchChan2(pWriteData->hEquipmentHandle,
									 usNumChassis,
									 usNumModule,
									 usNumCanal,
									 &usIndEq,
									 &usIndSC,
									 &usIndMod,
									 &usIndChan))
			{
				if(pWriteData->sObject[usCmp].sValue.sBuffer.usLength)
				{
					// On prend les paramètres (RAMP ou PID ?)
					if(!DevIOSCXIExtractParamRamp((PSZ)pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
												  &bRun,
												  &sParamRamp))
					{
						// Paramètres d'une RAMPE
						usError = DevIOSCXIWriteParamRamp(bRun,sParamRamp,usIndEq, usIndSC, usIndMod, usIndChan);
					}
					else if(!DevIOSCXIExtractParamPID((PSZ)pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
													 usIndEq,
													 &bRun,
													 &sParamPID))
					{
						// Paramètres d'une RAMPE
						usError = DevIOSCXIWriteParamPID(bRun,sParamPID,usIndEq, usIndSC, usIndMod, usIndChan);
					}
					else
					{
						// Les paramètres ne sont pas corrects
						usError = DEVIO_NOT_AVAILABLE;
					}
				}
			}
			else
			{
				// L'adresse est mauvaise
				usError = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			// L'adresse est mauvaise
			usError = DEVIO_BAD_CONFIG;
		}
		
		// Etat
		pWriteData->sObject[usCmp].usState = usError;

		// Datation courante
		_ftime( &sTimePtr );
		pWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}

	return(usError);
}

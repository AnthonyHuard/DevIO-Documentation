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
/** FILE NAME: DEVIOIESCXIDataBase.c					V1.O				 **/	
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


// Recherche d'un canal dans la base locale à partir du handle de l'équipement et
// des num Châssis, module et canal.
// Les différents indices sont retournés
USHORT DevIOSCXISearchChan2(_DEVIO_OBJECT_HANDLE	hEqHandle,
							USHORT					usNumSC,
							USHORT					usNumMod,
							USHORT					usNumChan,
							PUSHORT					pusIndEq, 
							PUSHORT					pusIndSC, 
							PUSHORT					pusIndMod, 
							PUSHORT					pusIndChan) 
{
	USHORT	usError = DEVIO_NOT_FOUND;

	if(!DevIOSCXISearchEq(hEqHandle, pusIndEq))
	{
		// Recherche de l'indice du châssis
		if(!DevIOSCXISearchSC(*pusIndEq, usNumSC, pusIndSC))
		{
			// Recherche de l'indice du module
			if(!DevIOSCXISearchMod(*pusIndEq, *pusIndSC, usNumMod, pusIndMod))
			{
				// Recherche de l'indice du canal
				if(!DevIOSCXISearchChan(*pusIndEq, *pusIndSC, *pusIndMod, 
							            usNumChan, pusIndChan))
				{
					usError = DEVIO_OK;
				}
			}
		}
	}

	return(usError);
}



// Recherche d'un canal dans la base locale à partir de
// l'indice équipement, de l'indice SC, de l'indice Modul et n°Chan
USHORT DevIOSCXISearchChan(USHORT		usIndEq, 
						   USHORT		usIndSC,
						   USHORT		usIndMod,
						   USHORT		usNumChan,
						   PUSHORT		pusIndChan)
{
	USHORT	usError = DEVIO_NOT_FOUND;
	USHORT	i;

	// Recherche de l'indice du Canal
	for(i=0; 
		i<G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNbChan && usError==DEVIO_NOT_FOUND; 
		i++)
	{
		if(usNumChan==G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[i].usNum)
		{
			// On a trouvé le canal
			usError = DEVIO_OK;
			*pusIndChan = i;
		}
	}

	return(usError);
}

// Recherche d'un module dans la base locale à partir de
// l'indice équipement, de l'indice SC, du n°Modul
USHORT DevIOSCXISearchMod(USHORT usIndEq,USHORT usIndSC, USHORT usNumMod, PUSHORT pusIndMod)
{
	USHORT	usError = DEVIO_NOT_FOUND;
	USHORT	i;

	// Recherche de l'indice du module
	for(i=0; 
		i<G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNbMod && usError==DEVIO_NOT_FOUND; 
		i++)
	{
		if(usNumMod==G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[i].usNum)
		{
			usError = DEVIO_OK;
			*pusIndMod = i;
		}
	}

	return(usError);
}


// Recherche d'un chassîs dans la base locale à partir de
// l'indice équipement et du n°SC
USHORT DevIOSCXISearchSC(USHORT usIndEq, USHORT usNumSC, PUSHORT pusIndSC)
{
	USHORT	usError = DEVIO_NOT_FOUND;
	USHORT	i;

	// Recherche de l'indice du Châssis
	for(i=0; 
		i<G_sCtx.psEqList[usIndEq].usNbSC && usError==DEVIO_NOT_FOUND; 
		i++)
	{
		if(usNumSC==G_sCtx.psEqList[usIndEq].psSC[i].usNum)
		{
			usError = DEVIO_OK;
			*pusIndSC = i;
		}
	}

	return(usError);
}


// Recherche d'un équipement dans la liste par son Handle
USHORT DevIOSCXISearchEq(_DEVIO_OBJECT_HANDLE hEqHandle, PUSHORT pusIndEq)
{
	USHORT	usError = DEVIO_NOT_FOUND;
	USHORT	i;

	// Recherche de l'indice de l'équipement dans la base locale
	// Recherche de l'indice de l'équipement dans la base locale
	for(i=0; i<G_sCtx.usNbEq && usError==DEVIO_NOT_FOUND; i++)
	{
		if(hEqHandle == G_sCtx.psEqList[i].hHandle)
		{
			usError = DEVIO_OK;
			*pusIndEq = i;
		}
	}

	return(usError);
}


// Ajout d'un équipement dans la liste interne
USHORT	DevIOSCXIAddEqList(SCXI_EQ sEq)
{
	USHORT	usError = DEVIO_OK;

	if(!G_sCtx.usNbEq)
	{
		G_sCtx.psEqList = (PVOID)DevIOMemAlloc(sizeof(SCXI_EQ));

		if(!G_sCtx.psEqList)
		{
			usError = DEVIO_SYSTEM_ERROR;
			G_sCtx.usNbEq = 0;
		}
	}
	else
	{
		G_sCtx.psEqList = (PVOID)DevIOMemReAlloc(G_sCtx.psEqList, sizeof(SCXI_EQ)*(G_sCtx.usNbEq+1));

		if(!G_sCtx.psEqList)
		{
			usError = DEVIO_SYSTEM_ERROR;
			G_sCtx.usNbEq = 0;
		}
	}

	if(!usError)
	{
		memcpy(&G_sCtx.psEqList[G_sCtx.usNbEq], &sEq, sizeof(sEq));
		G_sCtx.usNbEq++;
	}

	return(usError);
}

//
// Création de la liste des équipements gérés par l'interface.
//

USHORT	DevIOSCXICreateEqList ()
{
	USHORT				usError = DEVIO_OK;
	UCHAR				szFileName[MAX_PATH+1];
	FILE				*pFile;
	_DEVIO_EQUIPMENT	sDevIOEq;
	SCXI_EQ				sEq;
	USHORT				usID;

	
	sprintf(szFileName,"%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_EQUIPMENT);

	pFile = fopen(szFileName,"rb");
	if(pFile)
	{
		usID=0;
		while(fread(&sDevIOEq, 1, sizeof(sDevIOEq), pFile) == sizeof(sDevIOEq))
		{
			// L'équipement est il géré par l'interface ?
			if(sDevIOEq.usEquipmentInterfaceNumber == G_sCtx.usID)
			{
				// oui
				sEq.hHandle = sDevIOEq.sHeader.hHandle;
				sEq.usID = usID;
				strcpy(sEq.aucAddress, sDevIOEq.aucAddress);
				sEq.usStatus = sDevIOEq.sHeader.usStatus;
				sEq.bCycle = FALSE;
				sEq.usNbSC = 0;
				sEq.psSC = NULL;
				DevIOSCXIAddEqList(sEq);
			}
			usID++;
		}

		fclose(pFile);
	}
	else
	{
		usError = DEVIO_ERROR_OPEN;
	}

	return(usError);
}


USHORT DevIOSCXIAddChanList(SCXI_CHAN	sChan, 
							USHORT		usIndEqList, 
							USHORT		usNumSC, 
							USHORT		usNumMod)
{
	USHORT		usError = DEVIO_OK;
	USHORT		usIndSC, usIndMod, usIndChan;
	CHAR		szMutexName[MAX_PATH+1];

	// Recherche de l'indice du chassis
	if(DevIOSCXISearchSC(usIndEqList, usNumSC, &usIndSC))
	{
		// Le chassis n'est pas dans la liste, on l'ajoute
		if(!G_sCtx.psEqList[usIndEqList].usNbSC)
		{
			G_sCtx.psEqList[usIndEqList].psSC = (PVOID)DevIOMemAlloc(sizeof(SCXI_SC));

			if(!G_sCtx.psEqList[usIndEqList].psSC)
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}
		else
		{
			G_sCtx.psEqList[usIndEqList].psSC = (PVOID)DevIOMemReAlloc(G_sCtx.psEqList[usIndEqList].psSC,
				                                      sizeof(SCXI_SC)*
				                                         (G_sCtx.psEqList[usIndEqList].usNbSC+1));

			if(!G_sCtx.psEqList[usIndEqList].psSC)
			{
				G_sCtx.psEqList[usIndEqList].usNbSC = 0;
				usError = DEVIO_SYSTEM_ERROR;
			}
		}

		if(!usError)
		{
			usIndSC = G_sCtx.psEqList[usIndEqList].usNbSC;

			G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNum = usNumSC;
			G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usIndEq = usIndEqList;
			G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod = 0;
			G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod = NULL;

			G_sCtx.psEqList[usIndEqList].usNbSC++;
		}
	}

	if(!usError)
	{
		// Recherche de l'indice du module
		if(DevIOSCXISearchMod(usIndEqList, usIndSC, usNumMod, &usIndMod))
		{
			// Le module n'est pas dans la liste, on l'ajoute
			if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod)
			{
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod = (PVOID)DevIOMemAlloc(sizeof(SCXI_MOD));

				if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod)
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
			}
			else
			{
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod = 
										  (PVOID)DevIOMemReAlloc(G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod,
										             sizeof(SCXI_MOD) *
													  	 (G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod+1) );

				if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod)
				{
					G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod = 0;
					usError = DEVIO_SYSTEM_ERROR;
				}
			}

			if(!usError)
			{
				usIndMod = G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod;

				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNum = usNumMod;
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usIndEq = usIndEqList;
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usIndSC = usIndSC;
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNbChan = 0;
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usMaxChan = 0;
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan = NULL;

				// Mutex de protection sur les lectures
				sprintf(szMutexName,"SCXI_MUTEX_%d_%d",usNumSC,usNumMod);
				if(DevIOMutexOpen(szMutexName, TRUE, &(G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].hMutex)))
				{
					// Il n'existe pas, il faut le créer
					DevIOMutexCreate(szMutexName, TRUE, &(G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].hMutex));
				}

				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].usNbMod++;
			}
		}

		if(!usError)
		{
			// Ajout du canal dans la liste

			if(G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNbChan == 
				                  G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usMaxChan)
			{
				// Il fau allouer (par packet)
				if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNbChan)
				{
					G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan =
						(PVOID)DevIOMemAlloc(sizeof(SCXI_CHAN)*SCXI_CHAN_PACKET);

					if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan)
					{
						usError = DEVIO_SYSTEM_ERROR;
					}
				}
				else
				{
					G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan =
						(PVOID)DevIOMemReAlloc(G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan,
						           sizeof(SCXI_CHAN)* 
						              (G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usMaxChan + 
									   SCXI_CHAN_PACKET));

					if(!G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan)
					{
						usError = DEVIO_SYSTEM_ERROR;
					}
				}

				if(!usError)
				{
					G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usMaxChan += SCXI_CHAN_PACKET;
				}
			}

			if(!usError)
			{
				sChan.usIndEq  = usIndEqList;
				sChan.usIndSC  = usIndSC;
				sChan.usIndMod = usIndMod;
				sChan.ulTaskDAQ = 0;
				usIndChan = G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNbChan;
				memcpy(&G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan],
					   &sChan,
					   sizeof(sChan));
				G_sCtx.psEqList[usIndEqList].psSC[usIndSC].psMod[usIndMod].usNbChan++;
			}
		}
	}

	return(usError);
}

USHORT	DevIOSCXIInsertChanList(PSZ pszDevIOFileName, USHORT usType)
{
	USHORT		usError = DEVIO_OK;
	FILE		*pFile;
	_DEVIO_DATA sDevIOData;
	SCXI_CHAN	sChan;
	USHORT		usID, i;
	USHORT		usNumChassis, usNumModule;

	pFile = fopen(pszDevIOFileName,"rb");
	if(pFile)
	{
		usID=0;
		while(fread(&sDevIOData, 1, sizeof(sDevIOData), pFile) == sizeof(sDevIOData))
		{
			// L'entrée et/ou sortie est-elle gérée par l'interface ?
			for(i=0; i<G_sCtx.usNbEq; i++)
			{
				if(sDevIOData.sHeaderIO.usEquipmentNumber == G_sCtx.psEqList[i].usID)
				{
					memset(&sChan,0,sizeof(sChan));

					// L'adresse est-elle correcte ?
					if(!DevIOSCXICheckAddIO(sDevIOData.sHeaderIO.aucAddress,
										    &sChan.usIOType, 
										    &usNumChassis,
										    &usNumModule,
										    &sChan.usNum))
					{
						// Oui
						sChan.hHandle = sDevIOData.sHeader.hHandle;
						sChan.usID = usID;
						sChan.usType = usType;
						//sChan.usState = sDevIOData.sHeader.usStatus;
						sChan.usState = DEVIO_NOT_AVAILABLE; // Pour remontée à la première lecture
						strcpy(sChan.aucAddress, sDevIOData.sHeaderIO.aucAddress);
						strcpy(sChan.aucParameters, sDevIOData.sHeaderIO.aucParameters);
						memcpy(&sChan.sTime,&sDevIOData.sHeader.sTime, sizeof(sChan.sTime));

						DevIOSCXIExtractParamES(sChan.aucParameters,
												sChan.usIOType,
												&sChan.sParameters);

						switch(sChan.usIOType)
						{
							case SCXI_ETOR:
							case SCXI_STOR:
								switch(usType)
								{
									case DEVIO_DATA_BOOL :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.b;
										break;
									case DEVIO_DATA_BYTE :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.by;
										break;
									case DEVIO_DATA_UCHAR :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.uc;
										break;
									case DEVIO_DATA_CHAR :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.c;
										break;
									case DEVIO_DATA_USHORT :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.us;
										break;
									case DEVIO_DATA_SHORT :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.s;
										break;
									case DEVIO_DATA_UINT :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.ui;
										break;
									case DEVIO_DATA_INT :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.i;
										break;
									case DEVIO_DATA_ULONG :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.ul;
										break;
									case DEVIO_DATA_LONG :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.l;
										break;
									case DEVIO_DATA_FLOAT :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.f;
										break;
									case DEVIO_DATA_DOUBLE :
										sChan.ucValue = (UCHAR)sDevIOData.sElectricalValue.d;
										break;
								}
								break;

							default : // EANA, SANA, ETHT, ERTD
								switch(usType)
								{
									case DEVIO_DATA_BOOL :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.b;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.b;
										break;
									case DEVIO_DATA_BYTE :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.by;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.by;
										break;
									case DEVIO_DATA_UCHAR :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.uc;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.uc;
										break;
									case DEVIO_DATA_CHAR :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.c;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.c;
										break;
									case DEVIO_DATA_USHORT :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.us;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.us;
										break;
									case DEVIO_DATA_SHORT :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.s;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.s;
										break;
									case DEVIO_DATA_UINT :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.ui;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.ui;
										break;
									case DEVIO_DATA_INT :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.i;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.i;
										break;
									case DEVIO_DATA_ULONG :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.ul;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.ul;
										break;
									case DEVIO_DATA_LONG :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.l;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.l;
										break;
									case DEVIO_DATA_FLOAT :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.f;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.f;
										break;
									case DEVIO_DATA_DOUBLE :
										sChan.dValue = (DOUBLE)sDevIOData.sElectricalValue.d;
										sChan.dDelta = (DOUBLE)sDevIOData.sDelta.d;
										break;
								}
								break;
						}

						DevIOSCXIAddChanList(sChan, i, usNumChassis, usNumModule);
					}

					// On sort de la boucle
					break;
				}
			}
			usID++;
		}
		fclose(pFile);
	}

	return(usError);
}

USHORT	DevIOSCXICreateChanList()
{
	USHORT		usError = DEVIO_OK;
	CHAR		szFileName[MAX_PATH+1];
	USHORT		usType;

	// BOOL
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_BOOL);
	usType = DEVIO_DATA_BOOL;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// BYTE
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_BYTE);
	usType = DEVIO_DATA_BYTE;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// UCHAR
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_UCHAR);
	usType = DEVIO_DATA_UCHAR;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// CHAR
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_CHAR);
	usType = DEVIO_DATA_CHAR;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// USHORT
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_USHORT);
	usType = DEVIO_DATA_USHORT;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// SHORT
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_SHORT);
	usType = DEVIO_DATA_SHORT;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// UINT
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_UINT);
	usType = DEVIO_DATA_UINT;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// INT
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_INT);
	usType = DEVIO_DATA_INT;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// ULONG
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_ULONG);
	usType = DEVIO_DATA_ULONG;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// LONG
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_LONG);
	usType = DEVIO_DATA_LONG;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// FLOAT
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_FLOAT);
	usType = DEVIO_DATA_FLOAT;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	// DOUBLE
	sprintf(szFileName, "%s\\%s", G_sCtx.aucDataBase, DEVIO_DB_FILE_DATA_DOUBLE);
	usType = DEVIO_DATA_DOUBLE;
	usError = DevIOSCXIInsertChanList(szFileName, usType);

	return(usError);
}



USHORT	DevIOSCXILoadDataBase()
{
	USHORT	usError;

	usError = DevIOSCXICreateEqList();

	if(!usError)
	{
		usError = DevIOSCXICreateChanList();
	}

	return(usError);
}





//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
VOID DevIOSCXIEditList()
{
	FILE	*pFile;
	USHORT	usIndEq, usIndSC, usIndMod, usIndChan;

	pFile=fopen("ChannelList.txt", "w");

	if(pFile)
	{
		fprintf(pFile,"\t\t*********************************\n");
		fprintf(pFile,"\t\t* LISTE DES CANAUX INTERFACE %2.2d *\n",G_sCtx.usID);
		fprintf(pFile,"\t\t*********************************\n\n");

		for (usIndEq=0; usIndEq<G_sCtx.usNbEq; usIndEq++)
		{
			fprintf(pFile,"EQUIPMENT %2.2d (Hdl %3.3ld)\n", G_sCtx.psEqList[usIndEq].usID, G_sCtx.psEqList[usIndEq].hHandle);
			fprintf(pFile,"**********************\n\n");

			for(usIndSC=0; usIndSC<G_sCtx.psEqList[usIndEq].usNbSC; usIndSC++)
			{
				fprintf(pFile,"CHASSIS :  %d\n",  G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNum);

				for(usIndMod=0; usIndMod<G_sCtx.psEqList[usIndEq].psSC[usIndSC].usNbMod; usIndMod++)
				{
					fprintf(pFile,"\tMODULE %d\n",  G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNum);

					for(usIndChan=0; usIndChan<G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].usNbChan; usIndChan++)
					{
						fprintf(pFile,"\t\tCanal %d (Hdl %ld\t Adresse \"%s\") de type ",  
							     G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usNum, 
							     G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].hHandle,
								 G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].aucAddress);
						switch(G_sCtx.psEqList[usIndEq].psSC[usIndSC].psMod[usIndMod].psChan[usIndChan].usIOType)
						{
							case SCXI_ETOR:
								fprintf(pFile,"ETOR");
								break;
							case SCXI_STOR:
								fprintf(pFile,"STOR");
								break;
							case SCXI_EANA:
								fprintf(pFile,"EANA");
								break;
							case SCXI_SANA:
								fprintf(pFile,"SANA");
								break;
							case SCXI_ETHT:
								fprintf(pFile,"ETHT");
								break;
							case SCXI_ERTD:
								fprintf(pFile,"ERTD");
								break;
							default:
								fprintf(pFile,"????");
								break;
						}
						fprintf(pFile,"\n");
					}
				}
			}
		}

		fclose(pFile);
	}
}
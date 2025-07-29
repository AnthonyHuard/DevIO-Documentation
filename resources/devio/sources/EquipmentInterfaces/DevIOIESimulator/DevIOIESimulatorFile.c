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
/** FILE NAME: DEVIOIESimulatorFile.c					V1.O				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...

/**   Simulation des connexion, déconexion logiques équipements
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIESimulator.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIODnc.h"


#include "DevIOIESimulator.h"

DEVIO_SRV_FILE	G_sReqLoadFile;
DEVIO_SRV_FILE	G_sReqUnloadFile;
HANDLE			G_hThrLoadFile;
HANDLE			G_hThrUnloadFile;

VOID DevIOSimulatorThreadLoadFile(VOID)
{
	HANDLE			hThreadLocal;
	DEVIO_SRV_FILE	sFile;

	memcpy(&sFile, &G_sReqLoadFile, sizeof(sFile));

	while(!G_hThrLoadFile)
	{
		Sleep(100);
	}
	hThreadLocal = G_hThrLoadFile;

	G_hThrLoadFile = NULL;

	// On dit que le chargement est démarre
	sFile.usState = DEVIO_TASK_START;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	Sleep(2000);

	// On dit que le chargement est en cours 
	sFile.usState = DEVIO_OK;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	Sleep(2000);


	// On dit que le chargement est terminé
	sFile.usState = DEVIO_TASK_STOP;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	sFile.usState = DEVIO_OK;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	CloseHandle(hThreadLocal);
}



VOID DevIOSimulatorThreadUnloadFile(VOID)
{
	HANDLE			hThreadLocal;
	DEVIO_SRV_FILE	sFile;
	FILE			*pFile;

	memcpy(&sFile, &G_sReqUnloadFile, sizeof(sFile));

	while(!G_hThrUnloadFile)
	{
		Sleep(100);
	}
	hThreadLocal = G_hThrUnloadFile;

	G_hThrUnloadFile = NULL;

	// On dit que le chargement est démarre
	sFile.usState = DEVIO_TASK_START;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	Sleep(2000);

	// On dit que le chargement est en cours 
	sFile.usState = DEVIO_OK;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	Sleep(2000);

	// Création du fichier
	pFile = fopen(sFile.sFile.aucDirFileSource, "w");
	if(pFile)
	{
		fprintf(pFile,"FICHIER SIMULANT UN TELECHARGEMENT DEPUIS UN EQUIPEMENT\n",sFile.hHandle);
		fprintf(pFile,"Handle DevIO du fichier : %ld\n",sFile.hHandle);
		fprintf(pFile,"Handle DevIO de l'équipement : %ld\n",sFile.hEquipmentHandle);
		fprintf(pFile,"Adresse dans l'équipement : %s\n",sFile.sFile.aucDirFileEquipment);

		fclose(pFile);
	}
	else
	{
		// On dit que le chargement est en erreur 
		sFile.usState = DEVIO_ERROR_LOAD;
		DevIOReqSend(sSimulator.aucServerName,
					 DEVIO_RID_UNSOLLICITED_FILE,
					 &sFile,
					 sizeof(sFile),
					 DEVIO_PRIORITY_MIDLE_HIGHT);
	}

	// On dit que le chargement est terminé
	sFile.usState = DEVIO_TASK_STOP;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	sFile.usState = DEVIO_OK;
	DevIOReqSend(sSimulator.aucServerName,
				 DEVIO_RID_UNSOLLICITED_FILE,
				 &sFile,
				 sizeof(sFile),
				 DEVIO_PRIORITY_MIDLE_HIGHT);

	CloseHandle(hThreadLocal);
}


USHORT DevIOSimulatorServiceSendUnsollicitedDevIOAllFileData(USHORT usLength, USHORT usPriority,
												  PDEVIO_SRV_FILE psSrvFile,
												  USHORT usState)
{
USHORT usErreur = DEVIO_OK;

	// dump écran de la requête
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_FILE,(PDEVIO_SRV_HEADER)psSrvFile);
	// acquittement du service 
	usErreur = DevIOReqSend(sSimulator.aucServerName,DEVIO_RID_UNSOLLICITED_FILE , 
							 psSrvFile, 
							usLength, usPriority);
	
	// on ne libère pas le service pour l'instant !!!!

return(usErreur);
}
FILE *DevIOSimulatorOpenFile(PDEVIO_SRV_FILE psSrvFile, INT iTypeFile)
{
FILE *pFile;

	if(strstr(psSrvFile->aucFileParameters,DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE_BIN) )
	{
			// c'est un binaire, on ouvre en binaire
			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rb");
	}
	else if(strstr(psSrvFile->aucFileParameters,DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE_ASCII) )
	{
		// c'est un ASCII on ouvre en A ski (vive les vacances à la montagne )
		pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rt");
	}
	else
	{
		switch(iTypeFile)
		{
		case DEVIO_TYPE_FILE_AXE_CALIBRATION	 :
		case DEVIO_TYPE_FILE_MACROS			:	
		case DEVIO_TYPE_FILE_MACHINE_PARAMETERS:	
		case DEVIO_TYPE_FILE_BIN_ASM			:
		case DEVIO_TYPE_FILE_BIN_LADDER		:	
		case DEVIO_TYPE_FILE_C_LANGUAGE			:
		case DEVIO_TYPE_FILE_TEXT				:
		case DEVIO_TYPE_FILE_EEPROM			:	
		case DEVIO_TYPE_FILE_DNC_PASS			:
		case DEVIO_TYPE_FILE_UTILITY			:
		case DEVIO_TYPE_FILE_DNC_MEM			:
			{
			// c'est un BIN
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Open file <%s> in binary mode",
							psSrvFile->sFile.aucDirFileSource);

			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rb");
			}
			break;
		default:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Open file <%s> in ASCII mode",
							psSrvFile->sFile.aucDirFileSource);

			// c'est un ASCII on ouvre en A ski (vive les vacances à la montagne )
			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rt");
			break;
		}
	}

return(pFile);
}

USHORT DevIOSimulatorLoadFile(USHORT usRid,USHORT usLength, USHORT usPriority,
						  PDEVIO_SRV_FILE psSrvFile)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PBYTE pbyDataSegment;
FILE *pFile ;
DOUBLE dPourcent;
struct   stat sStatFile;
USHORT usNoFile;
INT iTailleTransmise,iCmpBytesRead;
INT iFileType,iMaxLineSize;


	pFile = NULL ;

	// on teste si le fichier est toujours en demande de transfert : l'application peut
	// faire un ABORT à tout instant

	// y a-t il une valeur dans le bloc associée au TYPE FICHIER ? 
	usErreur = DevIOSimulatorGetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE, &iFileType,NULL,NULL);
	
	if(usErreur)
	{
		// Non : y a t-il une valeur statique en conf pour 
		// sinon valeur par défaut
		usErreur = DevIOSimulatorExtractTypeFile(psSrvFile->aucFileParameters,
											DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE,
											DEVIO_DNC_FILE_TYPE_DEFAULT,
											&iFileType);
		if(!usErreur)
		{
			// y a-t il une valeur dans le bloc associée à la maximale d'une ligne à télécharger
			// 
			usErreur = DevIOSimulatorGetValueIntInBlocFile(psSrvFile,
											DEVIO_DNC_PREFIXE_PARAM_FILE_SIZE_LINE,
											&iMaxLineSize,NULL,NULL);
			if(usErreur)
			{
				// Non : y a t-il une valeur statique en conf pour la taille du buffer en anneau
				// sinon valeur par défaut
				 DevIOStringParameter2Int(psSrvFile->aucFileParameters,
										DEVIO_DNC_PREFIXE_PARAM_FILE_SIZE_LINE,
										DEVIO_DNC_FILE_SIZE_LINE_DEFAULT,&iMaxLineSize);
				usErreur = DEVIO_OK ;
			}
		}
	}

	if(!usErreur)
		pFile = DevIOSimulatorOpenFile(psSrvFile,iFileType);

	if(pFile)
	{
      	usNoFile	= fileno(pFile);
      	usErreur	= fstat(usNoFile,&sStatFile);

		iTailleTransmise = 0 ;

		psSrvFile->sFile.ulPositionHigh = 0 ; // Position High compte les segments.
		// on mémorise la taille d'une ligne à lire
		psSrvFile->sFile.ulPositionLow = (ULONG)iMaxLineSize ;

		// on positionne les variables du bloc associé :
		// ETAT = on démarre
		DevIOSimulatorSetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_STATE,DEVIO_TASK_START,DEVIO_OK,NULL);
		// TRANSFER EN COURS
		DevIOSimulatorSetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_IN_PROCESS,TRUE,DEVIO_OK,NULL);			
		// POURCENTAGE
		DevIOSimulatorSetValueDoubleInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_POURCENT_FILE_LOAD,0.0,DEVIO_OK,NULL);	
		// TAILLE FICHIER
		DevIOSimulatorSetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_FILE_SIZE,sStatFile.st_size,DEVIO_OK,NULL);			


		pbyDataSegment = MemAlloc(psSrvFile->sFile.ulPositionLow); // taille segment dans LOw

		if(pbyDataSegment)
		{
			while(iTailleTransmise < sStatFile.st_size)
			{
				// position Higth compte le numéro du segment (= un enregistrement) à transmettre 
				// position Low contient la taille paramétre de la longeur d'une ligne (cf InitSegchargement)
				iTailleTransmise = (psSrvFile->sFile.ulPositionHigh) * psSrvFile->sFile.ulPositionLow ;

				if(iTailleTransmise < sStatFile.st_size)
				{
					fseek(pFile,iTailleTransmise, SEEK_SET);

					// on lit un segment (taille dans low)
					iCmpBytesRead = fread(pbyDataSegment,1,psSrvFile->sFile.ulPositionLow,pFile);

					psSrvFile->sFile.ulPositionHigh += 1 ; // un segment en plus

					if(iCmpBytesRead)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,
							"\n Write file segment Len %u <%s> <%s> size %lu %lu! ",
												psSrvFile->sFile.ulPositionHigh*iCmpBytesRead,
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment,
												iTailleTransmise,sStatFile.st_size);

						// POURCENTAGE de transfert effectué
						dPourcent = ((DOUBLE)(iTailleTransmise+psSrvFile->sFile.ulPositionLow) * 100 ) / sStatFile.st_size ;
								
						DevIOSimulatorSetValueDoubleInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_POURCENT_FILE_LOAD,
													dPourcent,DEVIO_OK,NULL);	

						// Ligne en cours de transfert
						DevIOSimulatorSetValueArrayInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_CURRENT_LINE,
												iCmpBytesRead,pbyDataSegment,DEVIO_OK,NULL);

						// transmettre les variables associées de manière non sollicitées.
						DevIOSimulatorServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,
												psSrvFile,usErreur);

						usErreur = DEVIO_OK ;
					}
					else
					{
						// anormal : puisque normalement on avait encore des octets à transférer d'après
						// le calcul !!
						usErreur = DEVIO_TOO_SMALL ;						

						// on envoie la requête de fin de transfert
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file error 1 <%s> <%s> ! ",
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment);
					}
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_BLUE,"\n File  <%s> <%s> is transfered !... ",
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment);

					// POURCENTAGE
					DevIOSimulatorSetValueDoubleInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_POURCENT_FILE_LOAD,
													100.00,DEVIO_OK,NULL);	

					usErreur = DEVIO_OK ;
				}

			}

		// TRANSFER EN COURS = Faux
		DevIOSimulatorSetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_IN_PROCESS,FALSE,DEVIO_OK,NULL);			

		// ETAT du TRANSFERT = 
		DevIOSimulatorSetValueIntInBlocFile(psSrvFile,DEVIO_DNC_PREFIXE_ADR_STATE,DEVIO_TASK_STOP,DEVIO_OK,NULL);

		MemFree(pbyDataSegment);
		}
		// fermeture annuelle !!
		fclose(pFile);
	}
	else
	{
		// ils ont bu côté applicatif !! il n'y a pas de fichier !
		usErreur = DEVIO_ERROR_OPEN ;

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file error 3 <%s> <%s> ! ",
										psSrvFile->sFile.aucDirFileSource,
										psSrvFile->sFile.aucDirFileEquipment);
	}

	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, usRid,psSrvFile);

	DevIOReqSend(sSimulator.aucServerName,usRid,psSrvFile,usLength,usPriority);
	// on libère le service puisqu'il est acquitté
	DevIOMemFree((PBYTE)psSrvFile);

return(usErreur);
}


USHORT DevIOSimulatorFile(USHORT usRid,USHORT usLength, USHORT usPriority,
						  PDEVIO_SRV_FILE pReqFile)
{
USHORT	usErreur = DEVIO_OK;
DWORD	dwThreadId;

	switch(pReqFile->sFile.usIoCtrl)
	{
		case DEVIO_START:
		case DEVIO_STOP:
			// dump de la réponse
			DevIOScreenReq(DEVIO_RESPONSE, usRid,pReqFile);

			DevIOReqSend(sSimulator.aucServerName,usRid,pReqFile,usLength,usPriority);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree((PBYTE)pReqFile);
			break;
		case DEVIO_LOAD:
			usErreur = DevIOSimulatorLoadFile(usRid,usLength,usPriority,pReqFile);
			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
			memcpy(&G_sReqLoadFile, pReqFile, sizeof(DEVIO_SRV_FILE));
			G_hThrLoadFile = NULL;
			G_hThrLoadFile = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
											0, 
											(LPTHREAD_START_ROUTINE)DevIOSimulatorThreadLoadFile,
											NULL, 
											0,
											&dwThreadId);
			while(G_hThrLoadFile);
			{
				Sleep(100);
			}
			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
			break;
		case DEVIO_UNLOAD:
			usErreur = DevIOSimulatorLoadFile(usRid,usLength,usPriority,pReqFile);

			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
			memcpy(&G_sReqUnloadFile, pReqFile, sizeof(DEVIO_SRV_FILE));
			G_hThrUnloadFile = NULL;
			G_hThrUnloadFile = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
											0, 
											(LPTHREAD_START_ROUTINE)DevIOSimulatorThreadUnloadFile,
											NULL, 
											0,
											&dwThreadId);
			while(G_hThrUnloadFile);
			{
				Sleep(100);
			}
			//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
			break;
		case DEVIO_STATUS:
		case DEVIO_DEL:
		case DEVIO_DIR:
		case DEVIO_CHGDIR: 
		case DEVIO_RUN:
			// dump de la réponse
			DevIOScreenReq(DEVIO_RESPONSE, usRid,pReqFile);

			DevIOReqSend(sSimulator.aucServerName,usRid,pReqFile,usLength,usPriority);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree((PBYTE)pReqFile);
			break;
		case DEVIO_ABORT:
			// dump de la réponse
			DevIOScreenReq(DEVIO_RESPONSE, usRid,pReqFile);

			DevIOReqSend(sSimulator.aucServerName,usRid,pReqFile,usLength,usPriority);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree((PBYTE)pReqFile);
			break;
	}

return(usErreur);
}

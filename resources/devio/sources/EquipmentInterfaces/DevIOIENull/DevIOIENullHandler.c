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
/** FILE NAME: DEVIOIENullHandler.c					V1.O			 **/	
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
/**		IE DevIO : DevIOIENull.exe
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
#include "os2like.h"

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIENull.h"

// Timer associé au controle de flux de réception
VOID DevIONullHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PDEVIO_Null_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PDEVIO_Null_CONTEXT_CHANNEL)pvCtxtTimer;

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		// bon la trame tarde à arrivée : on déclare forfait...
		psContextChannel->usLenLPDUReceive = 0 ;

		DevIOScreenMsg(DEVIO_SCR_RED,"\nFlow control Timeout  on <%s><%s> ",
										psContextChannel->aucChannelInterface,
										psContextChannel->aucChannelAddress) ;			
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
	}
}

// Fonction de traitement des événement sur les canaux
VOID DevIONullEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
USHORT usErreur;
PDEVIO_Null_CONTEXT_CHANNEL psContextChannel;

	psContextChannel = DevIONullGetContextChannel(pszChannelInterfaceName,
													psReceiveData->aucChannelAddress);
	if(psContextChannel)
	{
		usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
									WAIT_MUTEX_INFINI);
		if(!usErreur)
		{
			switch(psReceiveData->sStatus.usChannel)
			{
			case DEVIO_OK:
					// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
					// pas forcément complète, comme il peut y avoir des "parasite" en modem...
					DevIOScreenMsg(DEVIO_SCR_BLACK,"Receive data OK on %s %s ", 
								pszChannelInterfaceName,psReceiveData->aucChannelAddress);
					break;
				case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
				case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
				case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
					DevIOScreenMsg(DEVIO_SCR_RED,"Receive data NOK on %s %s ", 
								pszChannelInterfaceName,
								psReceiveData->aucChannelAddress,
								DevIOStatus2Text(psReceiveData->sStatus.usChannel));
					break;
				case  DEVIO_CONNECTION   ://LNK_CONNECT:
					//connexion sortante ou non sollicitée
					// on signale la connexion
					DevIOScreenMsg(DEVIO_SCR_RED,"CONNECT OK on %s %s ", 
								psReceiveData->aucChannelAddress,
								DevIOStatus2Text(psReceiveData->sStatus.usChannel));
					break;
				case  DEVIO_EQUIPMENT_CONNECTION://LNK_CONNECT_IN:
					//connexion entrante
					// on signale la connexion
					DevIOScreenMsg(DEVIO_SCR_RED,"CONNECT EQUIPMENT OK on %s %s ", 
								psReceiveData->aucChannelAddress,
								DevIOStatus2Text(psReceiveData->sStatus.usChannel));
					break;
					
				case DEVIO_ACCES_DENIED:
				case DEVIO_NO_CARRIER:
				case DEVIO_LINE_BUSY:
				case DEVIO_NOT_READY:
				case DEVIO_HARDWARE_FAILURE :
					// erreur de connexion.
					DevIOScreenMsg(DEVIO_SCR_RED,"Receive data NOK on %s %s ", 
								pszChannelInterfaceName,
								psReceiveData->aucChannelAddress,
								DevIOStatus2Text(psReceiveData->sStatus.usChannel));

					break;
				case DEVIO_DISCONNECTION:
					DevIOReqUnsollicitedCall(	sNull.aucServerName,
												DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
												pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												"",
												"" );
					break;
				default :            
					
					break;
			}

		DosSemClear(psContextChannel->hSemSynchroSendReceive);
		}
	}
}
DWORD WINAPI DevIOIncomingCall(LPVOID unused)
{
	FILE * pFile;
	long lSize;
	char * buffer = NULL;
	char * pch;
	char separateur[4];
	ULONG ulGlobalWait;
	CHAR achPathIncomingFila[MAX_PATH+1];
	
	size_t result;

	separateur[0] = 0x0A;
	separateur[1] = 0x0D;
	separateur[2] = ';';
	separateur[3] = 0;
	

	
	do
	{
		ulGlobalWait = 0;
		sprintf(achPathIncomingFila,"%s//%s",
						sNull.aucDataBase,"IENullIncomCall.txt");
		
		pFile = fopen ( achPathIncomingFila , "rb" );
		if(pFile)
		{
			// obtain file size:
			fseek (pFile , 0 , SEEK_END);
			lSize = ftell (pFile);
			rewind (pFile);
			// allocate memory to contain the whole file:
			buffer = (char*) malloc (sizeof(char)*lSize);
			if (buffer)
			{
				result = fread (buffer,1,lSize,pFile);
				if (result != lSize)
				{
					free (buffer);
					buffer = NULL;
				}
				
			}
			fclose (pFile);
		}
		
		if(buffer)
		{
		
			pch = strtok (buffer,(PSZ) separateur);
			while (pch != NULL)
			{
				if(strstr(pch,"WAIT"))
				{
					if(strlen(pch) > 4 )
					{
						ulGlobalWait += atoi(&pch[4]);
						if(!sNull.bfin)
							Sleep(atoi(&pch[4])*1000);
					}
					else
					{
						if(!sNull.bfin)
							Sleep(sNull.ulIncomingCallPeriod*1000);
					}
				}
				else
				{
					DevIOReqUnsollicitedCall(    sNull.aucServerName,
											 DEVIO_RID_UNSOLLICITED_CONNECTION,
											 "",
											 "",
											 pch,
											 "");
				}

				pch = strtok(NULL,(PSZ) separateur);
			}
			free (buffer);
		}
		if(!sNull.bfin)
		{
			if(ulGlobalWait < sNull.ulIncomingCallPeriod)
			{
				Sleep((sNull.ulIncomingCallPeriod-ulGlobalWait)*1000);
			}
			else
				Sleep(sNull.ulIncomingCallPeriod*1000);
		}
	}while( !sNull.bfin);

	return 0;
}






DWORD WINAPI DevIONullHandlerEventChannel(LPVOID unused)
{
BOOL bFin = FALSE;
USHORT usErreur = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI

	do
	{
		pszName = DevIOGetNameMbxEvent(sNull.aucInternalName);
		usErreur = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);

		if (usErreur == DEVIO_OK)
		{					
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usErreur = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);						
				if(!usErreur)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//  réception
							DevIONullEventChannel(pszSource,pRequest);
							break;
						default:
							break;
					}
						
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( !bFin );

	return 0;
}

/******************************************************************************/
//
// NOM DU FICHIER: DevIOTCPIP.C			
//								
//   COMMENTAIRES:				
//
//   Fichier interfaces TCP/IP sur TCP/IP.
//
// Fonction transfert de fichiers par FTP
// Fonction tansfert de donnees sur socket/tcpip (en utilisation conjointe de l'interface
// canal TCPIP ou RAS).
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			08/02/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#define WIN32_LEAN_AND_MEAN
#define DOUBLE double

#include <windows.h>	      
#include <winsock2.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <direct.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"
#include "lnk.h"        // Définitions et prototypes de l'API LNK
#include "trace.h"      // Gestion des step

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "FtpLib.h"

#include "DevIOIETCPIP.h"
#include "ctxIETCIPchannel.h"

DEVIO_CONTEXT sDevIoContext;						// context de la simulation.

// Version de l'IE TCP/IP FTP
PSZ pszTCPVersion = "V2.01";

extern PCONTEXTSOCKCHLEQUIP  ctxChannelEquip;		// context de la couche channel
extern USHORT		usIdxTimerFtpPutTimeOut;

typedef struct _DevIoUnollicitedDat{
	USHORT          usLength;
	PDEVIO_SRV_READ pReadData; // simulation de données non sollicitées.
}DEVIO_UNSOLLICITED_DATA, *PDEVIO_UNSOLLICITED_DATA ;

DEVIO_UNSOLLICITED_DATA DevioUnsollicitedData;

extern PCONTEXTCNXEQUIPTHREAD	pctxEquipThreadCnx;
extern INT						iNumberofEquipThreadCnx;
extern USHORT FtpPutAccesReserve(VOID);
extern USHORT FtpPutAccesLibere(VOID);
extern USHORT usNumberOfThread;
extern VOID DevIOFtpGetSizePaquet(PSZ pszEquipmentParameters,PUINT puiSizePaket);
extern VOID DevIOFTPNotifyStatus(PSZ pszNameEquipment,
						  _DEVIO_OBJECT_HANDLE hObjectHandle,
						  USHORT usStatus);
extern HANDLE hSemFtpPut;


// pour utilisation de DEVIO dans RDS !! Spécifique..
typedef struct{
	USHORT usSizeStruct;				// pour controle de cohérence des 
										// structure non partagée dans un include,
										// puisque non liée à un produit...
	CHAR auchSpoolSend[MAX_PATH+1];
	CHAR auchSpoolReceive[MAX_PATH+1];
}_RDS_IOCTRL_SET_INTERFACE_EQ,*_PRDS_IOCTRL_SET_INTERFACE_EQ;	

//JR
typedef struct _sFtpSurvTimeOut
{
	HANDLE hSurvPut;
	time_t StartTime;
	PDEVIO_SRV_IOCTRL psReqIoCtrl;
	USHORT usLength;

}FTP_SURV_TIMEOUT,*P_FTP_SURV_TIMEOUT;


P_FTP_SURV_TIMEOUT pStrFtpSurvTimeOut = NULL; 
BOOL			  bFtpfirstPut = FALSE;
extern USHORT usMaxNumberOfThread;



USHORT	DevIOTCPIPInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;
DWORD	dwDevIOThreadID;	// ID du thread .
HANDLE  hDevIOThread;		// Handle du thread 
UCHAR   pszSemEvent[MAX_PATH+1];
	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Initialisation <%s>",sDevIoContext.aucInternalName);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);

	sDevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Initialisation FTP ..");
	FtpInit() ;


	// lance le thread de traitement reception
	hDevIOThread = DevIOCreateThread(NULL,
					0, 
					DevIOTCPIPSpoolFTPGet,
					NULL,						// paramètres du thread
					0,	
					&dwDevIOThreadID);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Initialisation environnement Sockets TCP/IP ..");
	usErreur = DevIOTCPIPSocketInit();

	if((hDevIOThread) && (!usErreur))
	{
		// il faut créer le sémaphore de contrôle d'accès aux tables partagées entre thread
		sprintf(pszSemEvent,"%s%02u",DEVIO_HSEM_EVENT,sDevIoContext.hHandle);
		usErreur = DosCreateSem(CSEM_PUBLIC,&hDevioSemAcces,pszSemEvent); 

		if(!usErreur)
		{
			usErreur = DosSemClear(hDevioSemAcces);			
			DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Initialisation OK");
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Initialisation en echec : creation des semaphores");
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Initialisation en echec : lancement Thread reception FTP ou erreur sockets");
		pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
	}

return(usErreur);
}


USHORT DevIOTCPIPReadWriteDateTime(USHORT usRid,PDEVIO_SRV_TIME pReadWriteTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
	
/* Supp CF	
	if(sDevIoContext.bScreen)
	{
		printf("\n\n READ/WRITE DAYTIME <%s>",sDevIoContext.aucInternalName);	

		printf("\n ChannelInterface        :  <%s> ",pReadWriteTime->sHeader.aucChannelInterface);
		printf("\n ChannelInterface adress :  <%s> ",pReadWriteTime->sHeader.aucChannelAddress);
		printf("\n Acces        :  <%s> ",DevIOAcces2Text(pReadWriteTime->sHeader.usAcces));
		printf("\n 		        :  <%s> ",DevIOFirstNLast2Text(pReadWriteTime->sHeader.usFirstLastAcces));
		printf("\n ClientRid    :  <%u> ",pReadWriteTime->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ",pReadWriteTime->sHeader.sPassport.sId.aucName);
		printf("\n Equipment    :  <%s> ",pReadWriteTime->aucEquipmentAddress);
		printf("\n Equipment parameters : <%> ",pReadWriteTime->aucEquipmentParameters);

		printf("\n Date Time parameters : <%> ",pReadWriteTime->aucParameters);

		printf("\n\n Generic Address		:  <%s> ",pReadWriteTime->aucAddress);
		printf("\n Day Address			:  <%s> ",pReadWriteTime->aucDayAddress);
		printf("\n Month Address			:  <%s> ",pReadWriteTime->aucMonthAddress);
		printf("\n Year Address			:  <%s> ",pReadWriteTime->aucYearAddress);
		printf("\n Hour Address			:  <%s> ",pReadWriteTime->aucHourAddress);
		printf("\n Minute Address		:  <%s> ",pReadWriteTime->aucMinuteAddress);
		printf("\n Second Address		:  <%s> ",pReadWriteTime->aucSecondAddress);
		printf("\n NumDayInWeek Address	:  <%s> ",pReadWriteTime->aucNumDayInWeek);
		printf("\n NumWeek Address		:  <%s> ",pReadWriteTime->aucNumWeekAddress);
	}
*/
	// initialisation des statuts en retour
	pReadWriteTime->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadWriteTime->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReadWriteTime->sHeader.sStatus.usEquipment = usErreur  ;

return(usErreur);
}


USHORT DevIOTCPIPReadData(USHORT usRid,PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
/* Supp CF
USHORT usCmp;


	if(sDevIoContext.bScreen)
	{
		printf("\n\n READ DATA <%s>",sDevIoContext.aucInternalName);	

		printf("\n ChannelInterface        :  <%s> ",pReadData->sHeader.aucChannelInterface);
		printf("\n ChannelInterface adress :  <%s> ",pReadData->sHeader.aucChannelAddress);

		printf("\n Acces        :  <%s> ",DevIOAcces2Text(pReadData->sHeader.usAcces));
		printf("\n 		        :  <%s> ",DevIOFirstNLast2Text(pReadData->sHeader.usFirstLastAcces));
		printf("\n ClientRid    :  <%u> ",pReadData->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ",pReadData->sHeader.sPassport.sId.aucName);
		printf("\n Equipment    :  <%s> (%u)",pReadData->aucEquipmentAddress,
												pReadData->hEquipmentHandle);
		printf("\n Equipment parameters : <%> ",pReadData->aucEquipmentParameters);

		printf("\n Bloc		    :  <%s> (%u)",pReadData->aucBlocAddress,
												pReadData->hBlocHandle)	;
		printf("\n Bloc	parameters :  <%s> ",pReadData->aucBlocParameters);

		printf("\n 			    :  <%s> ",DevIOIoType2Text(pReadData->usBlocTypeIO));
		printf("\n Data Number  :  <%u> ",pReadData->usNumberOfData);

		
		for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
		{
			printf("\n Object adress     :  <%s> ",pReadData->sObject[usCmp].aucAddress);
			printf("\n Object parameters :  <%s> ",pReadData->sObject[usCmp].aucParameters);

			printf("\n      I/O Type     :  <%s> ",
								DevIOIoType2Text(pReadData->sObject[usCmp].usTypeIO));
			printf("\n      Object Type  :  <%s> ",
								DevIOObjectType2Text(pReadData->sObject[usCmp].usType));
			printf("\n      Object Handle  :  <%lu> ",
								pReadData->sObject[usCmp].hHandle);

			printf("\n      Last State   :  <%s> ",
								DevIOState2Text(pReadData->sObject[usCmp].usState));
			printf("\n      Last Value   :  <%s> ",
								DevIOValue2Text(pReadData->sObject[usCmp].usType,
												pReadData->sObject[usCmp].sValue));
			// mise à l'heure : seconde depuis le 1/1/1980
			time(&pReadData->sObject[usCmp].sTime.ulTimeT);
			// milliseconde dans la seconde (simulée)
			pReadData->sObject[usCmp].sTime.usMs = 
									(pReadData->sObject[usCmp].sTime.usMs + 1) % 1000 ;
			
			printf("\n      Time %lu (sec) %u (ms)",pReadData->sObject[usCmp].sTime.ulTimeT,
													 pReadData->sObject[usCmp].sTime.usMs) ;
		}
	}
*/
	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipment = usErreur ;

	
return(usErreur);
}

USHORT DevIOTCPIPWriteData(USHORT usRid,PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
/* Supp CF
USHORT usCmp;


	if(sDevIoContext.bScreen)
	{
		printf("\n\n WRITE DATA <%s>",sDevIoContext.aucInternalName);	

		printf("\n ChannelInterface        :  <%s> ",pWriteData->sHeader.aucChannelInterface);
		printf("\n ChannelInterface Address :  <%s> ",pWriteData->sHeader.aucChannelAddress);
		printf("\n Acces        :  <%s> ",DevIOAcces2Text(pWriteData->sHeader.usAcces));
		printf("\n 		        :  <%s> ",DevIOFirstNLast2Text(pWriteData->sHeader.usFirstLastAcces));
		printf("\n ClientRid    :  <%u> ",pWriteData->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ",pWriteData->sHeader.sPassport.sId.aucName);
		printf("\n Equipment    :  <%s> (%u)",pWriteData->aucEquipmentAddress,
												pWriteData->hEquipmentHandle);
		printf("\n Equipment parameters : <%s> ",pWriteData->aucEquipmentParameters);

		printf("\n Bloc		    :  <%s> (%u)",pWriteData->aucBlocAddress,
												pWriteData->hBlocHandle)	;
		printf("\n Bloc	parameters :  <%s> ",pWriteData->aucBlocParameters);
		printf("\n 			    :  <%s> ",DevIOIoType2Text(pWriteData->usBlocTypeIO));

		printf("\n Data Number  :  <%u> ",pWriteData->usNumberOfData);

		
		for(usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
		{
			printf("\n Object address     :  <%s> ",pWriteData->sObject[usCmp].aucAddress);
			printf("\n Object parameters :  <%s> ",pWriteData->sObject[usCmp].aucParameters);

			printf("\n      I/O Type     :  <%s> ",
								DevIOIoType2Text(pWriteData->sObject[usCmp].usTypeIO));
			printf("\n      Object Type  :  <%s> ",
								DevIOObjectType2Text(pWriteData->sObject[usCmp].usType));
			printf("\n      Object Handle  :  <%lu> ",
								pWriteData->sObject[usCmp].hHandle);
			printf("\n      Last State   :  <%s> ",
								DevIOState2Text(pWriteData->sObject[usCmp].usState));
			printf("\n      Last Value   :  <%s> ",
								DevIOValue2Text(pWriteData->sObject[usCmp].usType,
												pWriteData->sObject[usCmp].sValue));
			// mise à l'heure : seconde depuis le 1/1/1980
			time(&pWriteData->sObject[usCmp].sTime.ulTimeT);
			// milliseconde dans la seconde (simulée)
			pWriteData->sObject[usCmp].sTime.usMs = 
									(pWriteData->sObject[usCmp].sTime.usMs + 1) % 1000 ;
			
			printf("\n      Time %lu (sec) %u (ms)",pWriteData->sObject[usCmp].sTime.ulTimeT,
													 pWriteData->sObject[usCmp].sTime.usMs) ;
		}
	}
*/
	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.usBoard = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipment = usErreur ;

return(usErreur);
}

USHORT DevIOTCPIPReadWriteFile(USHORT usRid,PDEVIO_SRV_FILE pReqFile)
{
USHORT usErreur = DEVIO_OK;
/* Supp CF
USHORT usCmp;


	if(sDevIoContext.bScreen)
	{
		printf("\n\n File <%s>",sDevIoContext.aucInternalName);	
		printf("\n ChannelInterface        :  <%s> ",pReqFile->sHeader.aucChannelInterface);
		printf("\n Acces        :  <%s> ",DevIOAcces2Text(pReqFile->sHeader.usAcces));
		printf("\n ClientRid    :  <%u> ",pReqFile->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ",pReqFile->sHeader.sPassport.sId.aucName);
		printf("\n Equipment    :  <%s> ",pReqFile->aucEquipmentAddress);

		printf("\n Equipment parameters :  <%s> ",pReqFile->aucEquipmentParameters);

		printf("\n 			    :  <%s> ",DevIOIoType2Text(pReqFile->usBlocTypeIO));

		printf("\n Source		:  <%s> ",pReqFile->sFile.aucDirFileSource);
		printf("\n Destination	:  <%s> ",pReqFile->sFile.aucDirFileEquipment);
		// Modif CF 30/09/04 aucFileParameters remplace aucParameters dans la structure définie ds deviokit.h
		printf("\n Parametres	:  <%s> ",pReqFile->aucFileParameters);

		printf("\n Command	    :  <%s> ",DevIOIoCtrl2Text(pReqFile->sFile.usIoCtrl));

		// on change la date pour simuler un changement d'opération fichier
		time(&pReqFile->sFile.ulLastAccessTime);
		// on change la taille pour simuler un changement d'opération fichier
		pReqFile->sFile.ulSize +=1024;
		
		printf("\n Bloc		    :  <%s> (%u)",pReqFile->aucBlocAddress,
												pReqFile->hBlocHandle)	;
		printf("\n Bloc	parameters :  <%s> ",pReqFile->aucBlocParameters);
		printf("\n 			    :  <%s> ",DevIOIoType2Text(pReqFile->usBlocTypeIO));

		printf("\n Data Number  :  <%u> ",pReqFile->usNumberOfData);

		
		for(usCmp = 0 ; usCmp < pReqFile->usNumberOfData ; usCmp++)
		{
			printf("\n Object adress     :  <%s> ",pReqFile->sObject[usCmp].aucAddress);
			printf("\n Object parameters :  <%s> ",pReqFile->sObject[usCmp].aucParameters);

			printf("\n      I/O Type     :  <%s> ",
								DevIOIoType2Text(pReqFile->sObject[usCmp].usTypeIO));
			printf("\n      Object Type  :  <%s> ",
								DevIOObjectType2Text(pReqFile->sObject[usCmp].usType));
			printf("\n      Object Handle  :  <%lu> ",
								pReqFile->sObject[usCmp].hHandle);

			printf("\n      Last State   :  <%s> ",
								DevIOState2Text(pReqFile->sObject[usCmp].usState));
			// on simule une réusite d'écriture
			pReqFile->sObject[usCmp].usState = DEVIO_OK;
			printf("\n      New State   :  <%s> ",
								DevIOState2Text(pReqFile->sObject[usCmp].usState));
			printf("\n      New Value   :  <%s> ",
								DevIOValue2Text(pReqFile->sObject[usCmp].usType,
												pReqFile->sObject[usCmp].sValue));
			// mise à l'heure : seconde depuis le 1/1/1980
			time(&pReqFile->sObject[usCmp].sTime.ulTimeT);
			// milliseconde dans la seconde (simulée)
			pReqFile->sObject[usCmp].sTime.usMs = 
									(pReqFile->sObject[usCmp].sTime.usMs + 1) % 1000 ;
			
			printf("\n      Time %lu (sec) %u (ms)",pReqFile->sObject[usCmp].sTime.ulTimeT,
													 pReqFile->sObject[usCmp].sTime.usMs) ;
		}
	}
*/
	// initialisation des statuts en retour
	pReqFile->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqFile->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReqFile->sHeader.sStatus.usEquipment = usErreur ;

return(usErreur);
}


USHORT DevIoFTPSetInitialisationParameters(PDEVIO_SRV_IOCTRL psReqIoCtrl)
{
USHORT usErreur =DEVIO_OK;
_PRDS_IOCTRL_SET_INTERFACE_EQ psInitEq;
CHAR  szDirFilePacket[MAX_PATH+1];

	psInitEq = (_PRDS_IOCTRL_SET_INTERFACE_EQ)psReqIoCtrl->sIoCtrl.pvInput;

	if(psInitEq->usSizeStruct == sizeof(_RDS_IOCTRL_SET_INTERFACE_EQ))
	{
		///  on est calé à priori et en phase. Attention c'est volontaire pas d'include
		// car pas de dépendance entre les produits :!!!!
		strcpy(sDevIoContext.auchSpoolReceive,psInitEq->auchSpoolReceive);
		strcpy(sDevIoContext.auchSpoolSend,psInitEq->auchSpoolSend);

		sprintf(szDirFilePacket,"%s\\*.*",sDevIoContext.auchSpoolSend);
		DevIoFilePacketDelete(szDirFilePacket);
	}
	else
	{
		// on n'est pas calé avec la structure de l'application qui n fait pas
		// partie d'un include commun puisque spécifique et interne à RDS par 
		// exemple..
		// temps pis.. par défaut..	
	}

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n IO Control set : %s %s",sDevIoContext.auchSpoolSend,
										sDevIoContext.auchSpoolReceive);

return(usErreur);
}
//JR
DWORD WINAPI ThreadDevIOSurvThread(LPVOID unused)
{
USHORT usCmpHandle;	
time_t TimeLocal;
time_t TimeEndTransfert;
UINT uiSizePaket;
_PDEVIO_FILE_ATTRIBUTS pFilesAttributs;
UINT uiNumberofPackets;
BOOL bSuccess;
DWORD dwExitCode;
CHAR pszFileOut[MAX_PATH+1];
CHAR   szDirFilePacket[MAX_PATH+1];
USHORT uscount =0;
CHAR   name[MAX_PATH+1];
FILE *pstream;

	while(1)
	{
		
		if(pStrFtpSurvTimeOut)
		{
			
			// on a la liste
			for(usCmpHandle = 0 ; usCmpHandle < usMaxNumberOfThread ; usCmpHandle++)
			{
				
				if(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut != NULL)
				{
					bSuccess = GetExitCodeThread(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut,// handle to the thread
											&dwExitCode)	;				 // termination status
					if(bSuccess)
					{
						// 	le thread est-il arrété ?
						if(dwExitCode != STILL_ACTIVE )
						{
							// le thread est arrété
							// on libère le handle
							CloseHandle(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut);
							pStrFtpSurvTimeOut[usCmpHandle].hSurvPut = NULL;
							//CloseHandle(ahThreadHandle[usCmpHandle]);
							//ahThreadHandle[usCmpHandle] = NULL;

							// un thread en moins
							usNumberOfThread -= 1 ;							
						}
						else
						{
							time(&TimeLocal);
					
							DevIOFtpGetSizePaquet(pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl->aucEquipmentParameters,
												&uiSizePaket);
							pFilesAttributs = (_PDEVIO_FILE_ATTRIBUTS) pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl->sIoCtrl.pvInput;
							uiNumberofPackets = (pFilesAttributs->ulSize/uiSizePaket) +1;
							//heure de départ
							TimeEndTransfert = pStrFtpSurvTimeOut[usCmpHandle].StartTime;
							//+60 secondes de connexion ftp
							TimeEndTransfert += 60;
							//+ (4 ms par octets + 1seconde) *nb packets 

							TimeEndTransfert += ((uiSizePaket/250)+1)*uiNumberofPackets;

							//TIMEOUT
							if(TimeLocal > TimeEndTransfert)
							{
								if(sDevIoContext.bScreen)
								{
									sprintf(name,"c:\\timeout%d.txt",uscount);
									uscount++;
									
									pstream = fopen(name,"a+");

									if(pstream)
									{
										fprintf(pstream,"\n\n	FTPPUT TimeOut transfert du fichier :\n	%s de %d octets\n 	au bout de %lld minute(s) %lld seconde(s)   \n\n",
												pFilesAttributs->aucDirFileSource,
												pFilesAttributs->ulSize,
												((TimeLocal - pStrFtpSurvTimeOut[usCmpHandle].StartTime)/60),
												((TimeLocal - pStrFtpSurvTimeOut[usCmpHandle].StartTime)%60));
										fclose(pstream);
									}
								}

								DevIOScreenMsg(DEVIO_SCR_BLUE,"\n\n	FTPPUT TimeOut transfert du fichier :\n	%s de %d octets\n 	au bout de %lld minute(s) %lld seconde(s)   \n\n",
												pFilesAttributs->aucDirFileSource,
												pFilesAttributs->ulSize,
												((TimeLocal - pStrFtpSurvTimeOut[usCmpHandle].StartTime)/60),
												((TimeLocal - pStrFtpSurvTimeOut[usCmpHandle].StartTime)%60));

								
								
								//On tue le thread!
								TerminateThread (pStrFtpSurvTimeOut[usCmpHandle].hSurvPut,0xffff);

								//on remonte le status equipement l'IOCTRL
								pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl->usState = DEVIO_TIMEOUT_RESPONSE ;


								sprintf(szDirFilePacket,"%s\\%s",sDevIoContext.auchSpoolSend,
										DevIOPathFile2File(pFilesAttributs->aucDirFileSource ,
										pszFileOut));

								DevIoFilePacketDelete(szDirFilePacket);

								// envoyer le statut pour l'équipement.
								DevIOFTPNotifyStatus("",
										pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl->hHandle,
										DEVIO_TIMEOUT_RESPONSE);

								// remettre à zéro les positions
								pFilesAttributs->ulPositionLow = 0;

								// dump écran de la requête Ajout CF 21/01/05
								DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_IOCTRL,pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl);
								
								// acquitter le traitement
								DevIOReqSend(sDevIoContext.aucServerName,
											DEVIO_RID_IOCTRL,
											pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl,
											pStrFtpSurvTimeOut[usCmpHandle].usLength,
											DEVIO_PRIORITY_MIDLE_HIGHT);
								
								//On libere la requete
								DevIOMemFree( (PCHAR) pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl);
								// on libère le handle
								CloseHandle(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut);
								pStrFtpSurvTimeOut[usCmpHandle].hSurvPut = NULL;

								// un thread en moins
								usNumberOfThread -= 1 ;

								
								
							}
						}
						
					}
					
				}
				
				Sleep(0);
			}
			
		}
		Sleep(2000);
	}

	return 0;
}


USHORT DevIOTCPIPIOControl(USHORT usRid,PDEVIO_SRV_IOCTRL psReqIoCtrl,
						   USHORT usLength,USHORT usPriority)
{
USHORT usErreur=DEVIO_OK;
DWORD	dwThreadID;	// ID du thread .
HANDLE  hThread;		// Handle du thread 
DWORD	dwThreadSurvThreadID;	// ID du thread .
HANDLE  hThreadSurvThread;		// Handle du thread 
//PDEVIO_SRV_IOCTRL psReqIoCtrlLocal;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n IOControl <%s>",sDevIoContext.aucInternalName);	

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Acces        :  <%s> ",DevIOAcces2Text(psReqIoCtrl->sHeader.usAcces));
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n ClientRid    :  <%u> ",psReqIoCtrl->sHeader.usClientRid);

	// deux type de classes sont supportées :
	// paramétrage des spooler send et receive pour les tansferts de fichiers par IOCTRL (soft RDS)
	// demande d'émission
	switch(psReqIoCtrl->sIoCtrl.usClass)
	{
		// demande de paramétrage des répertoires SPOOLER IOCTRL (pour découpe des fichiers)
	case DEVIO_IOCTRL_CLASS_SET:
	{
	// Fonctions d'init
		switch(psReqIoCtrl->sIoCtrl.usFunction)
		{
		case DEVIO_IOCTRL_FUNCTION_INITIALISATION:
		{
			DevIoFTPSetInitialisationParameters(psReqIoCtrl);
			// dump écran de la requête Ajout CF 21/01/05
			DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqIoCtrl);

			DevIOReqSend(sDevIoContext.aucServerName, usRid,psReqIoCtrl,usLength,usPriority);
			DevIOMemFree((PCHAR)psReqIoCtrl);
			psReqIoCtrl->usState = DEVIO_OK ;
			break;
			}
		}
		break;
	}
	// demande de services "assimilables" à des services Natifs du SERVEUR : EVIO_SRV_READ,
	// DEVIO_SRV_WRITE..DEVIO_SRV_FILE....
	case DEVIO_RID :
	{
		switch(psReqIoCtrl->sIoCtrl.usFunction)
		{
			case  DEVIO_RID_FILE:
			{
				// transfert de fichier par IOCTRL
				// mécanisme internes à certaines appications de TECHNILOG (ex RDS)
				// émission du fichier vers le destinataire

				// l'émission est réalisée en parallèle, sur chaque équipement.. un transfert
				// par contre à la fois, vu d'un équipement.
				if(strcmp(sDevIoContext.auchSpoolReceive,"")!=0)
				{
					if(!bFtpfirstPut)
					{
						//pStrFtpSurvTimeOut = (P_FTP_SURV_TIMEOUT) MemAlloc(sDevIoContext.usMaxFtpPut * sizeof(FTP_SURV_TIMEOUT));
						
						usErreur = DosCreateSem(CSEM_PUBLIC,&hSemFtpPut,"FTPThreadPUT");
						FtpPutAccesLibere();


						hThreadSurvThread = DevIOCreateThread(NULL,
												0, 
												ThreadDevIOSurvThread,
												NULL,						// paramètres du thread
												0,&dwThreadSurvThreadID);
						if(!hThreadSurvThread)
						{
							usErreur = DEVIO_SYSTEM_ERROR;
						}
						else
						{
							bFtpfirstPut=TRUE;
						}
						
					}
					//psReqIoCtrlLocal = (PDEVIO_SRV_IOCTRL) MemAlloc(usLength);
					//if(psReqIoCtrlLocal)
					//{
						//memcpy(psReqIoCtrlLocal,psReqIoCtrl,usLength);

						hThread = DevIOCreateThread(NULL,
													0, 
													ThreadDevIOFileIOCtrlSend,
													psReqIoCtrl, // paramètres du thread
													0,&dwThreadID);

						if(hThread)
						{
							// pour l'instant OK mais ne pas oublier que le traitement va se faire
							// en parallèle, dans le thread.. l'acquittement final sera donc différé..
							//usErreur= DEVIO_BUSY ;
							usErreur= DEVIO_OK;
							
							// on mémorise le HANDLE car lorsque le Thread sera terminé, il faut relacher le HANDLE
							// le test de fonctionnement des thread est effectué sur chaque réception 
							// d'une demande de traitement fichiers
							ThreadRegisterActivity(hThread,psReqIoCtrl/*psReqIoCtrlLocal*/,usLength);
						}
						else
						{
							// retourner l'état impossible pour ce traitement et acquitter le seveur
							usErreur = DEVIO_SYSTEM_ERROR; 
						}
						
					//}
				}
				else
				{
					// il faut créer le spooler (option arg -SPOOLER)
					usErreur = DEVIO_BAD_CONFIG;
				}

				if(usErreur)
					{
					// acquitement de la demande sur erreur.. sinon le traitement est réalisé en parallè.
					// est l'acquitteent à lieu en fin  transfert
					psReqIoCtrl->usState = usErreur ;
					// dump écran de la requête Ajout CF 21/01/05
					DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqIoCtrl);

					DevIOReqSend(sDevIoContext.aucServerName, usRid,psReqIoCtrl,usLength,usPriority);
					DevIOMemFree((PCHAR)psReqIoCtrl);
					}
				break;
			}

			case DEVIO_IOCTRL_FUNCTION_SEND_MSG:
			{
				// demande d'émission d'un message vers un équipement, via socket
				DevIOTCPIPSendMsgSocket(usRid, psReqIoCtrl,	 usLength, usPriority);

				// dump écran de la requête Ajout CF 21/01/05
				DevIOScreenReq(DEVIO_RESPONSE,DEVIO_RID_IOCTRL,psReqIoCtrl);

				// acquitter le traitement : le traitement des messages est séquentiel, contrairement
				// aux fichiers...
				DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_IOCTRL,psReqIoCtrl,usLength,
								usPriority);

				// libérer les prisonniers !!..libéréer les prisoniers.!!..enfin bref on se comprend.
				DevIOMemFree((PCHAR)psReqIoCtrl);
			}
			break;
		}	// fin du switch()
	break;
	}
	default:
		psReqIoCtrl->usState = DEVIO_NOT_SUPPORTED ; 
		// dump écran de la requête Ajout CF 21/01/05
		DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqIoCtrl);

		DevIOReqSend(sDevIoContext.aucServerName, usRid,psReqIoCtrl,usLength,usPriority);
		DevIOMemFree((PCHAR)psReqIoCtrl);
		break;
	}

return(usErreur);
}
/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOTCPIP									*
*	 Nom Fonction			: DevIOthreadMsgChannelRAS					*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Attente de la réponse du variateur						*
*																			*
*	 Valeurs de retour : Aucune												*
*																			*
****************************************************************************/

VOID DevIOthreadMsgChannelRAS()
{
USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI
BOOL bFinReception = FALSE;
PDEVIO_SRV_RECEIVE psReceiveData;
INT	   iCmp;
	do
	{
		pszName = DevIOGetNameMbxEvent(sDevIoContext.aucInternalName);
		//On se place en attente d'un message du canal
		usError = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);
		
		if (usError == DEVIO_OK)
		{					
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);						
				if(!usError)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//Reception du cannal
							//si le contextez channel existe
							if(ctxChannelEquip != NULL) 
							{
								psReceiveData = (PDEVIO_SRV_RECEIVE) pRequest;

								DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Fct reception evenement du canal d'adresse %s",
												psReceiveData->aucChannelAddress);
								for(iCmp = 0; iCmp < ctxChannelEquip->usNumberSocketEquipment;iCmp++)
								{
									// si on a ce cannal
									if(strcmp(ctxChannelEquip->str_SockChEquip[iCmp].aucAddressChannel,
											  psReceiveData->aucChannelAddress)==0)
									{										
										switch(psReceiveData->sStatus.usChannel)
										{
											case DEVIO_OK:
											case DEVIO_CONNECTION:
											case DEVIO_EQUIPMENT_CONNECTION:
												break;
											default:
												DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Fct reception canal debloque receive");
												//shutdown(*(ctxChannelEquip->str_SockChEquip[iCmp].pskSocket),2);
												shutdown(*(ctxChannelEquip->str_SockChEquip[iCmp].pskSocket), SD_BOTH);
												closesocket (*(ctxChannelEquip->str_SockChEquip[iCmp].pskSocket));			
												break;
										}
									}
								}

							}

							break;	
						case DEVIO_RID_STOP:
							bFinReception = TRUE;
							break;

					}
				}
				DevIOMemFree(pRequest);
			}
		}

	}while(!bFinReception);
}



USHORT DevIOTCPIPEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT pReqEquipment)
{
USHORT usErreur = DEVIO_OK ;

	switch(pReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX :
		// logique équipement : création des sockets d'écoute et listen accept..
		//Modif CF 06/01/05 changement appel de la fonction usErreur = DevIOTCPIPConnexionEquipment(DEVIO_CNX,pReqEquipment);
		usErreur = DevIOTCPIPConnexionEquipment(pReqEquipment);

		break;
	case DEVIO_DISCNX :
		//Modif CF 06/01/05 changement appel de la fonction usErreur = DevIOTCPIPDisConnexionEquipment(DEVIO_DISCNX,pReqEquipment);
		usErreur = DevIOTCPIPDisConnexionEquipment(pReqEquipment);
		break;
	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

USHORT DevIOTCPIPReadWriteHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
/* Supp CF
USHORT usCmp;


	if(sDevIoContext.bScreen)
	{
		printf("\n\n Historical <%s>",sDevIoContext.aucInternalName);	

		printf("\n ChannelInterface        :  <%s> ",pReqHisto->sHeader.aucChannelInterface);
		printf("\n Acces        :  <%s> ",DevIOAcces2Text(pReqHisto->sHeader.usAcces));
		printf("\n ClientRid    :  <%u> ",pReqHisto->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ",pReqHisto->sHeader.sPassport.sId.aucName);
		printf("\n Equipment    :  <%s> ",pReqHisto->aucEquipmentAddress);

		printf("\n Equipment parameters  :  <%s> ",pReqHisto->aucEquipmentParameters);

		printf("\n 			    :  <%s> ",DevIOIoType2Text(pReqHisto->usBlocTypeIO));

		printf("\n Source		:  <%s> ",pReqHisto->sHistorical.aucDirFileSource);
		printf("\n Destination	:  <%s> ",pReqHisto->sHistorical.aucDirFileEquipment);
		printf("\n Parametres   :  <%s> ",pReqHisto->aucParameters);
		printf("\n Command	    :  <%s> ",DevIOIoCtrl2Text(pReqHisto->sHistorical.usIoCtrl));


		printf("\n Bloc		    :  <%s> ",pReqHisto->aucBlocAddress);
		printf("\n Bloc	parameters :  <%s> ",pReqHisto->aucBlocParameters);
		printf("\n 			    :  <%s> ",DevIOIoType2Text(pReqHisto->usBlocTypeIO));

		printf("\n Data Number  :  <%u> ",pReqHisto->usNumberOfData);

		
		for(usCmp = 0 ; usCmp < pReqHisto->usNumberOfData ; usCmp++)
		{
			printf("\n Object adress     :  <%s> ",pReqHisto->sObject[usCmp].aucAddress);
			printf("\n Object parameters :  <%s> ",pReqHisto->sObject[usCmp].aucParameters);

			printf("\n      I/O Type     :  <%s> ",
								DevIOIoType2Text(pReqHisto->sObject[usCmp].usTypeIO));
			printf("\n      Object Type  :  <%s> ",
								DevIOObjectType2Text(pReqHisto->sObject[usCmp].usType));
			printf("\n      Object Handle  :  <%lu> ",
								pReqHisto->sObject[usCmp].hHandle);

			printf("\n      Last State   :  <%s> ",
								DevIOState2Text(pReqHisto->sObject[usCmp].usState));
			// on simule une réusite d'écriture
			pReqHisto->sObject[usCmp].usState = DEVIO_OK;
			printf("\n      New State   :  <%s> ",
								DevIOState2Text(pReqHisto->sObject[usCmp].usState));
			printf("\n      New Value   :  <%s> ",
								DevIOValue2Text(pReqHisto->sObject[usCmp].usType,
												pReqHisto->sObject[usCmp].sValue));
			// mise à l'heure : seconde depuis le 1/1/1980
			time(&pReqHisto->sObject[usCmp].sTime.ulTimeT);
			// milliseconde dans la seconde (simulée)
			pReqHisto->sObject[usCmp].sTime.usMs = 
									(pReqHisto->sObject[usCmp].sTime.usMs + 1) % 1000 ;
			
			printf("\n      Time %lu (sec) %u (ms)",pReqHisto->sObject[usCmp].sTime.ulTimeT,
													 pReqHisto->sObject[usCmp].sTime.usMs) ;
		}
	}
*/
		// initialisation des statuts en retour
	pReqHisto->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqHisto->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReqHisto->sHeader.sStatus.usEquipment = usErreur ;

return(usErreur);
}

VOID DevIOFtpCreationDirSpooler(PSZ pszRacine)
{
UCHAR uacDirFile[MAX_PATH+1];

	_mkdir(pszRacine);

	//  mémorisation du rep de stockage des fichiers a envoyer
	sprintf(sDevIoContext.auchSpoolReceive,"%s\\%s",
					pszRacine,sDevIoContext.aucInternalName);
	_mkdir(sDevIoContext.auchSpoolReceive);
	
	sprintf(sDevIoContext.auchSpoolReceive,"%s\\%s\\receive",
					pszRacine,sDevIoContext.aucInternalName);

	_mkdir(sDevIoContext.auchSpoolReceive);

	sprintf(sDevIoContext.auchSpoolSend,"%s\\%s",
					pszRacine,sDevIoContext.aucInternalName);
	
	_mkdir(sDevIoContext.auchSpoolSend);

	sprintf(sDevIoContext.auchSpoolSend,"%s\\%s\\send",
					pszRacine,sDevIoContext.aucInternalName);
	
	_mkdir(sDevIoContext.auchSpoolSend);

	if(_stricmp(sDevIoContext.auchSpoolSend,"") !=0)
	{
		//sprintf(uacDirFile,"del %s\\*.0*",sDevIoContext.auchSpoolSend);
		//system(uacDirFile);
		sprintf(uacDirFile,"%s\\*.0*",sDevIoContext.auchSpoolSend);
		DeleteAllFile(uacDirFile);

		DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Suppression de tous les fichiers sous %s !!",
														uacDirFile);
	}
}

VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		sDevIoContext.ulCnxRetry = TCPIP_SOCKET_CNX_REPLY ; // toutes les x ms, tenter une connexion socket si erreur

		sDevIoContext.ulPeriodicity = 3000 ; // toutes les 3 secondes regarder si un fichier
											 // .00000 a été déposé par le serveur FTP
		sDevIoContext.uiSizePaket = 51200 ;	 // par défaut : 50 Ko

		sDevIoContext.usMaxEquipement = TCPIP_MAX_SOCKET ; // 32 equipements supportés par défaut

		sDevIoContext.usMaxFtpPut = 100; //

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur 
				strcpy(sDevIoContext.aucServerName,Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nInterface TCPIP connected to server \"%s\" with the name \"%s\"\n", 
							   sDevIoContext.aucServerName, sDevIoContext.aucInternalName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-SPOOLER")==0)
			{
				DevIOFtpCreationDirSpooler(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-ZIP")==0)
			{
				//  mémorisation le flag de Zip
				if (atoi(Argv[usCmp+1]) > 0)
				{
					sDevIoContext.bZip = TRUE;
				}
				else
				{
					sDevIoContext.bZip = FALSE;
				}
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-PACK")==0)
			{
				//  mémorisation la taille des paquets (octet)
				sDevIoContext.uiSizePaket = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NB_EQ")==0)
			{
				//  mémorisation la taille des paquets (octet)
				sDevIoContext.usMaxEquipement = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NB_FTPPUT")==0)
			{
				//Par défaut 100
				sDevIoContext.usMaxFtpPut = atoi(Argv[usCmp+1]);
				usCmp += 1;
			}
			


		usCmp += 1 ;	
		}

  		//  version 
		DevIOScreenMsg(DEVIO_SCR_RED,"\n(c) TECHNILOG 1999-2005 - FTP TCPIP Socket %s",pszTCPVersion);
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) - N(%u) Server DevIO Connection %s \n",
							sDevIoContext.aucInternalName,
							sDevIoContext.hHandle,sDevIoContext.usInterfaceNumber,DevIOStatus2Text(usError));

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Spooler emission <%s>",sDevIoContext.auchSpoolSend);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Spooler reception <%s>",sDevIoContext.auchSpoolReceive);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Zip %u, Taille des Paquets %lu, PGP %u", sDevIoContext.bZip ,sDevIoContext.uiSizePaket,
											sDevIoContext.usPGP);


		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST,usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOTCPIPInterfaceEquipmentInitialisation(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non

								DevIOScreenSet(sDevIoContext.bScreen);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	 
								// commande d'init ou connexion logique de l'équipemeent.
								
								
								//On lance un thread pour communiquer avec l'interface channel RAZ
								
								DevIOTCPIPEquipment(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_READ :
								DevIOTCPIPReadData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_WRITE :
								DevIOTCPIPWriteData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);							
								break ;
							case DEVIO_RID_READ_DAYTIME:		
							case DEVIO_RID_WRITE_DAYTIME:		
								DevIOTCPIPReadWriteDateTime(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_FILE:			
								DevIOTCPIPReadWriteFile(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_HISTORICAL:		
								DevIOTCPIPReadWriteHistoricalData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;

							case DEVIO_RID_IOCTRL :

								// on libère les HANDLE des threads qui sont arrétés.
								//ThreadFreeHandle();
								
								// on traite l'IO
								DevIOTCPIPIOControl(usRid,pRequest,usLength,usPriority);						

								break ;
							
							case DEVIO_RID_STOP :
								
								//il faut arreter la communication avec l'interface canal
								//on envoi un DEVIO_RID_STOP à sa boite interne de communication avec le canal
								DevIOReqSend(	DevIOGetNameMbxEvent(sDevIoContext.aucInternalName),
												DEVIO_RID_STOP,
												(PVOID) NULL,
												0,
												DEVIO_PRIORITY_HIGHT);

								StopTimer(usIdxTimerFtpPutTimeOut);

								Sleep(2000);
								
								// arret de DevIO

								sDevIoContext.bArret = TRUE ;
								DevIOScreenMsg(DEVIO_SCR_RED,"\n\n Arret............");
								usError = DEVIO_NO_OK; 
								((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest)->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							}

						}
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			//
			DevIOScreenMsg(DEVIO_SCR_RED,"/n DANGER!!!!!!!!!!!!!!!!  %d !!!!!!!!!!!!!!",usError);
			// on se désenregistre de DEVIO.
			Sleep(500);
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

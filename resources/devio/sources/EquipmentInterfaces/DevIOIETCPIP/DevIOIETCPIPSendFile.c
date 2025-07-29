/******************************************************************************/
//
// NOM DU FICHIER: DevIOTCPIPIESendFile.C			
//								
//   COMMENTAIRES:				
//
//   Fichier interfaces TCP/IP sur TCP/IP.
//
// Fonction d'émission de fichiers par FTP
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

#include <windows.h>	      

// APIRIC
#include "servren.h"    // rennomage des fonctions APIRIC
#include "serv.h"       // Déclaration des fonctions Apiric
#include "lnk.h"        // Définitions et prototypes de l'API LNK
#include "trace.h"      // Gestion des step

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIETCPIP.h"

#include "FtpLib.h"


typedef struct _sFtpPutTimeOut
{
	netbuf *nControl;
	time_t StartTime;
	UINT   uiSizePaket;

}FTP_PUT_TIMEOUT,*P_FTP_PUT_TIMEOUT;

// Ajout CF 21/01/05
struct NetBuf {
    char *cput,*cget;
    int handle;
    int cavail,cleft;
    char *buf;
    int dir;
    netbuf *ctrl;
    netbuf *data;    
    int cmode;
    struct timeval idletime;
    FtpCallback idlecb;
    void *idlearg;
    int xfered;
    int cbbytes;
    int xfered1;
    char response[256];
};


P_FTP_PUT_TIMEOUT pStrFtpPutTimeOut; 
//BOOL			  bFtpfirstPut = FALSE;

USHORT		usIdxTimerFtpPutTimeOut;

HANDLE hSemFtpPut;


VOID DevIOFTPNotifyStatus(PSZ pszNameEquipment,
						  _DEVIO_OBJECT_HANDLE hObjectHandle,
						  USHORT usStatus)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle	= hObjectHandle;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;
	strcpy(sSrvStatus.sObjectId.aucName,pszNameEquipment);
	
	sSrvStatus.sStatus.usChannel = usStatus ;

	// dump écran de la requête Ajout CF 21/01/05
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_STATUS,&sSrvStatus);

	// et faire suivre au serveur
	DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}

VOID DevIoFileTransfertSendForActivity(PSZ  aucChannelInterface,
										PSZ aucChannelAddress)
{
USHORT usErreur;
struct sTrameEmise{				// définition d'un trame émise
	DEVIO_SRV_SEND sInfos;
	}sTrame;

	memset(&sTrame,0,sizeof(sTrame));

	// envoie des donnnées nulles au canal pour simuler l'activité de communication
	// en émission et réception.

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(aucChannelInterface,NULL);
	
	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		
		// simuler un identifiant propre à l'interface équipement pour association du ACK sur 
		// le SEND
		strcpy(sTrame.sInfos.aucChannelAddress,aucChannelAddress);

		// nombre d'octets à émettre
		sTrame.sInfos.ulNumberOfByte = 1;

		// dump écran de la requête Ajout CF 21/01/05
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_SEND_WITH_NO_ACK,&sTrame);
		
		// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
		usErreur = DevIOReqSend(aucChannelInterface,
								DEVIO_RID_SEND_WITH_NO_ACK,
								&sTrame,sizeof(sTrame),DEVIO_PRIORITY_HIGHT );
	}

}


// les adresses en confgurtion sont du type 
// HOSTNAME
// HOSTNAME/xx.xx.xx.xx avec xx.xx.xx.xx : adresse IP
// xx.xx.xx.xx avec xx.xx.xx.xx : adresse IP
//
//
BOOL DevIoFTPConnect(PSZ pszEquipmentAddress,netbuf **pnControl)
{
BOOL   bConnect = FALSE;
PCHAR pcSlach = NULL;
ULONG ulGetTickCount;
netbuf *nControl;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connection au serveur FTP <%s>",pszEquipmentAddress);
	ulGetTickCount = GetTickCount();
	

	// Le nom est du type HOSTNAME (avec ou sans /xx.xx.xx.xx derrière)
	
	if(pcSlach = strstr(pszEquipmentAddress,"/")) 
	{
		// ok format de l'adresse de type NAME/xx.xx.xx.xx (adresse IP placée dans RAS par exemple)
		// Lors d'une connexion sortante, après connexion, en RAS, le nom est
		// connu de la machine (même s'il n'est pas dans le HOST)
		// peut être que le transfert est suite à une connexion sortante (dans ce cas il faut cibler
		// l'adresse IP 
		*pcSlach = 0 ; // fin du NOM
	}

	//bConnect = FtpConnect2(pszEquipmentAddress ,&nControl,pulElt, uiSizePaket);
	bConnect = FtpConnect(pszEquipmentAddress ,&nControl);
	
	if(pcSlach)
	{
		*pcSlach  ='/' ; // remettre le slach;
	
		if(!bConnect)
		{
			// on n'y arrive pas par NOM car peut-être que la connexion est entrante sur RAS
			// on demande peut être un transfert suite à une telle connexion
			// dans ce cas, c'est l'adresse placé dans les propriétés TCP/IP de l'appelant
			// pour cette machine locale appelée, qui sont connue de la machine locale
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Deuxieme tentative avec l'adresse IP <%s>.. \n",
																		pcSlach+1);
			// l'adresse IP est derriere le slach
			//bConnect = FtpConnect2(pcSlach+1 ,&nControl, pulElt, uiSizePaket)  ;
			bConnect = FtpConnect(pcSlach+1 ,&nControl);
		}
	}

	if(bConnect) // retourner pour les fonctions FTP FTPput, LOGIN...
		*pnControl = nControl;
	else
		*pnControl = NULL ;

	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion a l'adresse <%s> : %s en %lu ms \n",pszEquipmentAddress,
												 (bConnect)?"SUCCES":"ECHEC",
												 GetTickCount()- ulGetTickCount);

return(bConnect);
}


BOOL DevIoFTPLogin(PSZ pszEquipmentParameters, netbuf *pControl) 
{
BOOL bSucces = FALSE ;
PSZ pszUser,pszPwd ;
PCHAR pcEspace;
ULONG ulGetTickCount;
CHAR  pszEquipmentParametersSave[MAX_PATH];

	strcpy(pszEquipmentParametersSave,pszEquipmentParameters);

	if(pszUser = strstr(pszEquipmentParametersSave , "-USER") )
	{
		// se placer derrière la chaine -USER
		pszUser = pszUser + strlen("-USER") + 1 ;
	}

	if(pszPwd =  strstr(pszEquipmentParametersSave , "-PWD") )
	{
		// se placer derrière la chaine -PWD
		pszPwd = pszPwd + strlen("-PWD") + 1 ;

	}

	if(pszUser)
	{
		// extraire les param entete de la chaine
		pcEspace = strtok( pszUser, " ");

		if(pcEspace)
		{
			// mettre une fin de chaine
			pcEspace = 0 ;
		}
	}

	if(pszPwd)
	{
		pcEspace = strtok( pszPwd, " ");

		if(pcEspace)
		{
			// mettre une fin de chaine
			pcEspace = 0 ;
		}
	}


	// on extrait des parametres le USER (-USER) et le PASSWORD (-PWD)
	if(pszUser &&  pszPwd)
	{
		ulGetTickCount = GetTickCount();
		bSucces = FtpLogin(pszUser , pszPwd , pControl ) ;

		if(bSucces)
		{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Login : User <%s>, Password <%s> en %lu ms ",pszUser,pszPwd, 
													GetTickCount()-ulGetTickCount);
		}
		else
		{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur au Login pour User <%s>, Password <%s> en %lu ms ",pszUser,pszPwd, 
													GetTickCount()-ulGetTickCount);

		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur de configuration des parametres equipement <%s> ",
															pszEquipmentParameters);

		bSucces = FALSE ;
	}

return(bSucces);
}

INT FTPPutCallBackIOCTRL(netbuf *nControl, INT xfered, PVOID pArg)
{
INT iRet= TRUE;
PDEVIO_SRV_IOCTRL psReqIoCtrl ;

	// c'est un PUT FILE suite à un IOCTRL
	 psReqIoCtrl = (PDEVIO_SRV_IOCTRL) pArg;
/*
	if(sDevIoContext.bScreen)
	{
		printf("\n Transmission des %u octets ",xfered);
	}
*/
return(iRet);
}

VOID DevIOFtpGetSizePaquet(PSZ pszEquipmentParameters,PUINT puiSizePaket)
{
PSZ pszSizePaquet;
PCHAR pcEspace;
CHAR  pszEquipmentParametersSave[MAX_PATH];

	// par défaut
	*puiSizePaket = sDevIoContext.uiSizePaket ;

	strcpy(pszEquipmentParametersSave,pszEquipmentParameters);

	// extrait si présent la taille des paquets pour cet équipement.
	if(pszSizePaquet =  strstr(pszEquipmentParametersSave , "-PACK") )
	{
		// se placer derrière la chaine -PACK
		pszSizePaquet = pszSizePaquet + strlen("-PACK") + 1 ;

		// extraire les param entete de la chaine
		pcEspace = strtok( pszSizePaquet, " ");

		if(pcEspace)
		{
			// mettre un fin de chaine
			pcEspace = 0 ;
			*puiSizePaket = atol(pszSizePaquet);
		}
	}
}

//JR accés au contextes
USHORT FtpPutAccesReserve(VOID)
{
USHORT usErreur=0;

	if(hSemFtpPut)
		usErreur = DosSemRequest(hSemFtpPut,0xffffffff);

return(usErreur);
}

//JR fin accés au contextes
USHORT FtpPutAccesLibere(VOID)
{
USHORT usErreur =0;

	if(hSemFtpPut)
		DosSemClear(hSemFtpPut);

return(usErreur);
}

//JR
//fonction qui indiqe si l'element du context est initialisé
BOOL RetrieveContextPutFtpUse(ULONG ulElt)
{
	BOOL bRet = FALSE;
	if(pStrFtpPutTimeOut != NULL)
	{
		
		if(ulElt < sDevIoContext.usMaxFtpPut)
		{
			if(pStrFtpPutTimeOut[ulElt].nControl != NULL)
				bRet = TRUE;
		}
		
	}
	return bRet;
}
//JR
// fonction qui retourne le premier element disponible du contexte des FTPPUT  
BOOL RetrieveContextPutFtpFree(PULONG pulElt)
{
	BOOL bRet = FALSE;
	*pulElt = 0;
	if(pStrFtpPutTimeOut != NULL)
	{
		while((!bRet)&&(*pulElt < sDevIoContext.usMaxFtpPut))
		{
			if(pStrFtpPutTimeOut[(*pulElt)].nControl == NULL)
			{
				bRet = TRUE;
			}
			else
			{
				*pulElt += 1;
			}
		}
	}
	return bRet;
}


//JR 
//fonction qui surveille le tableau de put ftp encour pour voir si il ne sont pas bloqué
/*VOID HdlTimerFtpPutTimeOut(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
	ULONG  ulCmp;
	time_t TimeLocal;
	time_t TimeEndTransfert;
	
	for(ulCmp = 0; ulCmp < sDevIoContext.usMaxFtpPut;ulCmp++)
	{

		if(pStrFtpPutTimeOut[ulCmp].nControl != NULL)
		{
			time(&TimeLocal);
			//OFFSET = 1ms*Nombre d'octet + 5seconde;
			TimeEndTransfert = pStrFtpPutTimeOut[ulCmp].StartTime + (pStrFtpPutTimeOut[ulCmp].uiSizePaket/1000) + 60;
			if( TimeLocal > TimeEndTransfert)
			{

				if(sDevIoContext.bScreen)
				{
					printf("\n\n			FTPPUT TimeOut au bout de %d secondes   \n\n",
								(TimeLocal - pStrFtpPutTimeOut[ulCmp].StartTime) );
				}
				//FtpPutAccesReserve();
				// On quitte le serveur pour débloquer la fonction put FTP
				//FtpQuit(pStrFtpPutTimeOut[ulCmp].nControl);
				
				if(pStrFtpPutTimeOut[ulCmp].nControl != NULL)
					FtpQuit2(pStrFtpPutTimeOut[ulCmp].nControl);
				//JR Attention  FtpQuit2 peut être blocquer!!
				FtpPutAccesReserve();

				if(sDevIoContext.bScreen)
				{
					printf("\n FTPQUIT Deblocage de la fonction put FTP" );
				}
				pStrFtpPutTimeOut[ulCmp].nControl = NULL;
				FtpPutAccesLibere();
			}
		}

	}

}*/
// l'émission d'un fichier peut être déclenchée suite à une commande RID_FILE ou
// une commande RID_IOCTL.
// l'émission repose sur le protocole FTP
// Les fichiers sont découpés en sou-fichier afin de garantir le transfert sur des
// lignes de mauvaises qualité. La taille unitaire d'un paquet est paramétrable en argument
// La découpe est effectuée sous un répertoire tempon d'émission
// L'émission est réalisée vers un serveur FTP connu par son NOM lors d'un appel sortnt RAS
// ou son adresse IP (fixée par exemple en RAS lors de la définition de la connexion).

USHORT DevIOFileIOCtrlSend(USHORT usRid,PDEVIO_SRV_IOCTRL psReqIoCtrl,
						   USHORT usLenght, USHORT usPrority,
						    PSZ pszEquipmentAddress, 
							PSZ pszEquipmentParameters,
							_PDEVIO_FILE_ATTRIBUTS psFile) 
{
USHORT usErreur = DEVIO_OK;
ULONG  ulNumberOfPackets;
CHAR   szDirFilePacket[MAX_PATH+1];
netbuf *nControl;
CHAR szRemoteFile[MAX_PATH+1];
CHAR szLocalDirFile[MAX_PATH+1];
CHAR szFile[MAX_PATH+1];
ULONG ulCmpPackets;
BOOL iSuccessFTP;
UINT uiSizePaket;
//ULONG ulElt;
ULONG ulStopPut,ulStartPut;
INT (*pFctFTPCallBack)(PVOID, INT, PVOID) = &FTPPutCallBackIOCTRL;
BOOL bBlocage = FALSE;

	// on initialise le thread périodique de surveillance des PUTS
	/*if(!bFtpfirstPut)
	{
		pStrFtpPutTimeOut = (P_FTP_PUT_TIMEOUT) MemAlloc(sDevIoContext.usMaxFtpPut * sizeof(FTP_PUT_TIMEOUT));
		usErreur = AllocTimer(	HdlTimerFtpPutTimeOut,
								&usIdxTimerFtpPutTimeOut,								100,
								NULL);
		if(!usErreur)
		{
			//déclenchement du timer périodique
			StartTimer(usIdxTimerFtpPutTimeOut, TRUE, 1000);
			bFtpfirstPut = TRUE;
			//accés aux contextes
			usErreur = DosCreateSem(CSEM_PUBLIC,&hSemFtpPut,"FTPPUT");
			FtpPutAccesLibere();

		}
		

	}*/
	// on doit transmettre le fichier vers un serveur FTP

	// on découpe le fichier en packets
	// lire le paramétrage pour les paquets pour cet equipement
	// si non présent, découpe par défaut.
	DevIOFtpGetSizePaquet(pszEquipmentParameters,&uiSizePaket);

	// les attributs du fichier mentionnent le l'avant dernier paquet éventuellement transmis avec
	// succès.
	usErreur = DevIOFile2Packets(psFile->aucDirFileSource,	 sDevIoContext.auchSpoolSend,
						 uiSizePaket, &psFile->ulPositionLow,
						 &ulNumberOfPackets, szDirFilePacket,sDevIoContext.bScreen);
	if(!usErreur)
	{
		// pas d'erreur de découpe
		// on se connecte au serveur : 
		if(DevIoFTPConnect(pszEquipmentAddress,&nControl))
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DevIoFTPConnect a %s : OK ",pszEquipmentAddress);
			// indiquer du trafic au canal RAS pour ne pas tomber en inactivité
			DevIoFileTransfertSendForActivity(psReqIoCtrl->sHeader.aucChannelInterface,
												psReqIoCtrl->sHeader.aucChannelAddress);

			/*FtpPutAccesReserve();
			//On cherche le premier element disponible du FTPPUT;
			if(RetrieveContextPutFtpFree(&ulElt))
			{

				//on remet à jour l'heure de départ
				time(&(pStrFtpPutTimeOut[ulElt].StartTime));
				pStrFtpPutTimeOut[ulElt].nControl = nControl;
				time(&(pStrFtpPutTimeOut[ulElt].StartTime));
				pStrFtpPutTimeOut[ulElt].uiSizePaket = uiSizePaket; 
				

			}
			FtpPutAccesLibere();*/
			//Si le contexte est en cours...
			

			// on s'authentifie..
			// on se looge
			if ( DevIoFTPLogin(pszEquipmentParameters,nControl ) )
			{
				// indiquer du trafic au canal RAS pour ne pas tomber en inactivité
				DevIoFileTransfertSendForActivity(psReqIoCtrl->sHeader.aucChannelInterface,
													psReqIoCtrl->sHeader.aucChannelAddress);

				FtpOptions( FTPLIB_IDLETIME, 100, nControl );
				FtpOptions( FTPLIB_CALLBACK, (LONG)pFctFTPCallBack, nControl );
				FtpOptions( FTPLIB_CALLBACKARG, (LONG)psReqIoCtrl, nControl );
				FtpOptions( FTPLIB_CALLBACKBYTES, 1024, nControl );

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Transmission des %lu paquets a partir de %lu",
										ulNumberOfPackets,psFile->ulPositionLow);
				
				// on est connecté
				// on transfert tous les paquets : le premier est le 00001
				for(ulCmpPackets = psFile->ulPositionLow ; ulCmpPackets < ulNumberOfPackets ; ulCmpPackets++)
				{
					// indiquer du trafic au canal RAS pour ne pas tomber en inactivité
					DevIoFileTransfertSendForActivity(psReqIoCtrl->sHeader.aucChannelInterface,
													psReqIoCtrl->sHeader.aucChannelAddress);

					sprintf(szRemoteFile,"%s.%05lu",DevIOPathFile2File(szDirFilePacket,szFile),
																		ulCmpPackets);
					sprintf(szLocalDirFile,"%s.%05lu",szDirFilePacket,ulCmpPackets);


					while(bBlocage)
						Sleep(0);

					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Debut PUT en FTP du fichier %s",szRemoteFile);
			
					//Si le contexte est en cours...
					/*FtpPutAccesReserve();
					if(RetrieveContextPutFtpUse(ulElt))
					{
						
						//on remet à jour l'heure de départ
						time(&(pStrFtpPutTimeOut[ulElt].StartTime));
					
					}
					FtpPutAccesLibere();*/
					ulStartPut = GetTickCount();
					// OK on est logge on peut envoyer
					iSuccessFTP = FtpPut(szLocalDirFile ,szRemoteFile, FTPLIB_BINARY,nControl );

					if(!iSuccessFTP)
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Echec au PUT en FTP du fichier %s. ERREUR %s ",szRemoteFile,nControl->response);
						usErreur  = DEVIO_TIMEOUT_RESPONSE;
						// on mémorise le paquet en echec : paquet précédent..
						psFile->ulPositionLow = ulCmpPackets - 1 ;
						break;
					}
					else
					{
						ulStopPut = GetTickCount();
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Transfert en FTP du fichier %s en [%d] (ms)",szRemoteFile,(ulStopPut - ulStartPut));
					}
				}

				if(!usErreur)
				{
					// indiquer du trafic au canal RAS pour ne pas tomber en inactivité
					DevIoFileTransfertSendForActivity(psReqIoCtrl->sHeader.aucChannelInterface,
														psReqIoCtrl->sHeader.aucChannelAddress);

					// envoyer le paquet 0, qui informe sur le transfert..
					sprintf(szRemoteFile,"%s.%05lu",DevIOPathFile2File(szDirFilePacket,szFile),	0);
					sprintf(szLocalDirFile,"%s.%05lu",szDirFilePacket,0);
					// OK on est logge on peut envoyer
					//Si le contexte est en cours...
					/*FtpPutAccesReserve();
					if(RetrieveContextPutFtpUse(ulElt))
					{
						
						//on remet à jour l'heure de départ
						time(&(pStrFtpPutTimeOut[ulElt].StartTime));	
						
					}
					//FtpPutAccesLibere();*/
					
					// CF ajout trace
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Debut du PUT en FTP pour le fichier %s, paquet entete",szRemoteFile);

					ulStartPut = GetTickCount();
					iSuccessFTP = FtpPut(szLocalDirFile ,szRemoteFile, FTPLIB_BINARY,nControl );

					if(!iSuccessFTP)
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Arret du transfert des %lu paquets de <%s> au paquet d'entete. Erreur %s",
												ulNumberOfPackets,
												psFile->aucDirFileSource,nControl->response);
						usErreur  = DEVIO_TIMEOUT_RESPONSE;

						// on indique le paquet précédent...
						// on mémorise le paquet en echec : paquet précédent qui est le dernier..
						psFile->ulPositionLow = ulNumberOfPackets -1;
					}
					else
					{
						ulStopPut = GetTickCount();
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Transfert en FTP du fichier entete %s en [%d](ms)",szRemoteFile,(ulStopPut - ulStartPut));
						DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Transmission avec succes des %lu paquets de <%s>",
												ulNumberOfPackets,
												psFile->aucDirFileSource);
						usErreur = DEVIO_OK;
					}
				}

			}
			else
			{
				usErreur = DEVIO_AUTHENTICATION_FAILURE;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Echec au login sur le serveur %s. Erreur : %s",pszEquipmentAddress,nControl->response);

			}
		
		

			//FtpPutAccesReserve();
			// On quitte le serveur...
			FtpQuit(nControl);

			// la connection avait eu lieu, les transferts sont soit OK, 
			// soit en erreur réseau, soit en TIMEOUT.
			/*if(pStrFtpPutTimeOut[ulElt].nControl != NULL)
			{
				// on est sortie soit en cas OK soit en erreur autre que TIMEOUT
				// Il faut tout libérér : les pointeurs et le close SOCKET 
				// la surveillance TIMER est arrtée si dessous.
				FtpQuit(nControl);
				printf("\n @ \n @       FIN\n @");
				
			}
			else
			{
				// on est sortie en TIMEOUT : le close Socket a déja été fait par le TIMER
				// et les buffers on été libérés	
				// le FTPQuit 2 a été fait
				usErreur = DEVIO_TIMEOUT_ACTIVITY;
			}

			//On libere le contexte
			if(RetrieveContextPutFtpUse(ulElt))
			{
				
				//on remet à jour l'heure de départ
				pStrFtpPutTimeOut[ulElt].nControl = NULL;	
				
			}
			FtpPutAccesLibere();*/

		
		}
		else
		{
			// Tout a été libérer dans FTPConnect2
			usErreur = DEVIO_ERROR_OPEN;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Echec de connexion au serveur %s",pszEquipmentAddress);

		}

	// on détruit les paquets constitués
	DevIoFilePacketDelete(szDirFilePacket);
	}
	else
	{
		// Erreur de découpe
		DevIOScreenMsg(DEVIO_SCR_RED,"\n ERREUR de decoupe pour %s",psFile->aucDirFileSource);

	}


return(usErreur);
}

ULONG ulThread;

DWORD WINAPI ThreadDevIOFileIOCtrlSend(PVOID pThreadReqIoCtrl)
{
PDEVIO_SRV_IOCTRL psReqIoCtrl ;
USHORT usErreur = DEVIO_NO_OK;
USHORT usLenght ;

	// en paramètre le requête issue du serveur, allouée en mémoire
	psReqIoCtrl = (PDEVIO_SRV_IOCTRL)pThreadReqIoCtrl ;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Thread %lu pour %s %s ",++ulThread,psReqIoCtrl->aucEquipmentAddress,
								  psReqIoCtrl->aucEquipmentParameters);

	usLenght = (USHORT)(sizeof(DEVIO_SRV_IOCTRL)+ psReqIoCtrl->sIoCtrl.usInputLength +
											psReqIoCtrl->sIoCtrl.usOutputLength) ;

	usErreur = DevIOFileIOCtrlSend(DEVIO_RID_IOCTRL,psReqIoCtrl,usLenght,
					DEVIO_PRIORITY_MIDLE_LOW,
					psReqIoCtrl->aucEquipmentAddress,
					psReqIoCtrl->aucEquipmentParameters,
					(_PDEVIO_FILE_ATTRIBUTS)psReqIoCtrl->sIoCtrl.pvInput) ; // pointe sur une structure FICHIER

	// acquitement du transfert réussi ou en erreur de transmission.
	// est l'acquitteent à lieu en fin  transfert
	psReqIoCtrl->usState = usErreur ;

	// envoyer le statut pour l'équipement.
	DevIOFTPNotifyStatus("",psReqIoCtrl->hHandle,usErreur);

	// dump écran de la requête Ajout CF 21/01/05
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_IOCTRL,psReqIoCtrl);
		
	// acquitter le traitement
	DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_IOCTRL,psReqIoCtrl,usLenght,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	if(psReqIoCtrl) // normalement ne peut arriver
		DevIOMemFree((PCHAR)psReqIoCtrl);

	ulThread -= 1 ; // uste pour visu

	return 0;
}




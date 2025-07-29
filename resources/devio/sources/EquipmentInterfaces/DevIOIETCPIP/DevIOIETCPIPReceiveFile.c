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

// les fichiers reçus sont placés sous un répertoires configurés dans le serveur FTP 
// pour chaque  clients. Dans le cas de DEvIO, ce répertoire est unique par interface 
// et est commun à tous les clients.
// la réception consiste :
//  - à surveiller ce répertoire et voir l'arrivée d'un fichier de type xxxxxxxxxxx.00000
//  - reconstituer le fichier d'origine qui a était découpé en émission éventuellement.
//  - indiquer un IOCTL entrant 


USHORT DevIONotifyIOCTLReceiveFile(PSZ pszDirFileReceive )
{
USHORT usErreur ;
typedef struct _sReqFileIOCTRL {							// recréer un message de réponse pour le serveur
	DEVIO_SRV_IOCTRL sReqIOCtrl ;// acquittement par IOCTRL
	_DEVIO_FILE_ATTRIBUTS sFiles;
}REQ_FILE_IOCTRL ;

REQ_FILE_IOCTRL sReqAcq ;

	// le fichier est bien place sur l'emplacement final
	// on avertit Le serveur DEVIO
	memset(&sReqAcq, 0, sizeof(sReqAcq));

	// caractérise l'IOCTL
	sReqAcq.sReqIOCtrl.sIoCtrl.usClass = DEVIO_RID ;
	sReqAcq.sReqIOCtrl.sIoCtrl.usFunction = DEVIO_RID_UNSOLLICITED_FILE ;

	// fichier reçu
	strcpy(sReqAcq.sFiles.aucDirFileEquipment,pszDirFileReceive);

	// IOCTL avec des données en entrées (comme pour un IOCTL sollicité)
	sReqAcq.sReqIOCtrl.sIoCtrl.pvInput = (PCHAR)(&sReqAcq) + 
										sizeof(DEVIO_SRV_IOCTRL);
	sReqAcq.sReqIOCtrl.sIoCtrl.usInputLength = sizeof(sReqAcq.sFiles);
	sReqAcq.sReqIOCtrl.sIoCtrl.usOutputLength  = 0 ;

	// requête asynchrone
	sReqAcq.sReqIOCtrl.sHeader.usAcces = DEVIO_ASYNCHRONE ;
	// statuts d'indication 
	sReqAcq.sReqIOCtrl.sHeader.sStatus.usEquipment = DEVIO_OK ;
	sReqAcq.sReqIOCtrl.usState = DEVIO_OK ;

	// dump écran de la requête Ajout CF 21/01/05
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_IOCTRL,&sReqAcq);

	usErreur = DevIOReqSend(sDevIoContext.aucServerName,
									DEVIO_RID_IOCTRL,
									&sReqAcq,
									sizeof(sReqAcq),
									DEVIO_PRIORITY_MIDLE_HIGHT);
return(usErreur);
}



DWORD WINAPI DevIOTCPIPSpoolFTPGet(LPVOID unused)
{
USHORT usErreur = DEVIO_OK ; 
CHAR pszFilePacket[MAX_PATH+1 ] ;
CHAR pszDirFileReceive[MAX_PATH+1 ] ;

	// Surveillance de l'arrivée de fichier d'extension .00000
	while(!sDevIoContext.bArret)
	{
		// ED le 19/09/2003 Sleep(sDevIoContext.ulPeriodicity);

		if(DevIONotifyEndOfPackets(sDevIoContext.auchSpoolReceive,pszFilePacket) )
		{
			// un fichier de type .00000 est arrivé
			// on reconstitue le fichier source
			usErreur = DevIOPackets2File(pszFilePacket,
							sDevIoContext.auchSpoolReceive,pszDirFileReceive,
							sDevIoContext.bScreen);
			if(!usErreur)
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Appel de DevIONotifyIOCTLReceiveFile <%s> ",pszDirFileReceive);
				usErreur = DevIONotifyIOCTLReceiveFile(pszDirFileReceive);
			}
		}
		else
		{
			Sleep(sDevIoContext.ulPeriodicity);
		}
	}

	return 0;
}


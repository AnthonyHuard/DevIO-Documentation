//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       LAYERCLIENTTCPIP.c 
//
//    DESCRIPTION :
//			Fct du proto Modbus Client TCPIP
//
//    FONCTIONS   :
//       
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 26/08/2004 Création.
//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Liste des includes
//----------------------------------------------------------------------------
#include <windows.h>	      
//#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <process.h>

#include <sys\types.h>
#include <sys\stat.h>
// include 
#include <servren.h>
#include <serv.h>
#include <lnk.h>
#include <apitr.h>

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIO_srv.h"
#include "DevIOModbus.h"
#include "LayerClientTCPIP.h"
// include du module
#include "DevioNetIP.h"
//----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Vars Globales
//----------------------------------------------------------------------------
DEVIOIEDLLINIT stInit;
PDEVIOIEDLLSENDRECEIVE G_psSend;

DEVIOLISTEQUIP	*pListEquipmentAddress; //pointeur liste des équipements modbustcpip connectés
USHORT usNbEquipment = 0;			//Nombre d équipement modbus connecté 

extern PS_SK_ADDR	psSkAddrList;

extern USHORT	DevIOModbusTCPConnect( PDEVIOIEDLLSENDRECEIVE);
extern USHORT	DevIOModbusTCPSend(PDEVIOIEDLLSENDRECEIVE);
//-----------------------------------------------------------------------------
// Fonctions                                                                  |
//-----------------------------------------------------------------------------

VOID FctPourTesterAppelCallBack(VOID)
{
	USHORT usError;

	Sleep(1000);

	// Exemple de param
	G_psSend->usPDLLen = 8;

	G_psSend->pucPDU[0] = 0x03;
	G_psSend->pucPDU[1] = 0x06;
	G_psSend->pucPDU[2] = 0x02;
	G_psSend->pucPDU[3] = 0x2B;
	G_psSend->pucPDU[4] = 0x00;
	G_psSend->pucPDU[5] = 0x00;
	G_psSend->pucPDU[6] = 0x00;
	G_psSend->pucPDU[7] = 0x64;

	// appel de la callback de l'application
	usError = (* stInit.CallBackReceive )(G_psSend);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       InitLayer()
//
//    DESCRIPTION :
//		Initialisation du layer 
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       USHORT :  Code Retour 
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
LAYERCLIENTTCPIP USHORT InitLayer(PDEVIOIEDLLINIT psInit)
{
	USHORT retour = DEVIO_OK;

	// Sauvegarde de la structure d'init
	memcpy(&stInit, psInit, sizeof(stInit));	

	return retour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       SendLayer()
//
//    DESCRIPTION :
//		Envoie de la trame demande par l'application
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       USHORT :  Code Retour 
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
LAYERCLIENTTCPIP USHORT SendLayer(PDEVIOIEDLLSENDRECEIVE psSend)
{
	USHORT usErreur = DEVIO_OK;
	
	
	BOOL    bFound = FALSE;
	BOOL    bConnect = FALSE;
	
				

	G_psSend = psSend;


	//on ne fais rien si on ne trouve pas l'équipement deans la liste 
	//et la fonctuiion nous retourne NOT_FOUND
	usErreur = DevIOModbusTCPSend(psSend);
	if(usErreur == DEVIO_NOT_FOUND)
	{
		// il n'y a pas de SOCKET on tente une connexion TCPIP 
		usErreur = DevIOModbusTCPConnect(psSend);
		if( (usErreur == DEVIO_OK)||
			(usErreur == DEVIO_EQUIPMENT_CONNECTION)	)
		{
			//on a notre connection!!!
			//on le refait moins crisper
			usErreur = DevIOModbusTCPSend(psSend);
		}
	}

	/*
	if(usNbEquipment == 0)
	{
		pListEquipmentAddress = (PDEVIOLISTEQUIP) MemAlloc(sizeof(DEVIOLISTEQUIP));
		if(pListEquipmentAddress)
		{
			sprintf(pListEquipmentAddress->aucEquipmentAddress,"%s",psSend->aucEquipmentAddress);
			//ConnectTcpIP(psSend->aucEquipmentAddress);
			pListEquipmentAddress->bConnect = FALSE;
			bConnect = FALSE;
		}
	}
	else
	{
		for(usCmp = 0;usCmp < usNbEquipment;usCmp++)
		{
			if(strcmp(psSend->aucEquipmentAddress,pListEquipmentAddress[usCmp].aucEquipmentAddress)==0)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound == FALSE)
		{
			usNbEquipment++;
			pListEquipmentAddress = (PDEVIOLISTEQUIP) MemRealloc(pListEquipmentAddress,usNbEquipment*sizeof(DEVIOLISTEQUIP));
			if(pListEquipmentAddress)
			{
				sprintf(pListEquipmentAddress[usNbEquipment].aucEquipmentAddress,"%s",psSend->aucEquipmentAddress);
				//ConnectTcpIP(psSend->aucEquipmentAddress);
				pListEquipmentAddress[usNbEquipment].bConnect = FALSE;
				bConnect = FALSE;
			}
		}
		else
		{
			if(pListEquipmentAddress[usCmp].bConnect == TRUE)
				bConnect = TRUE;
		}
	}
	if(bConnect == FALSE)
	{
		
		usErreur = DevIOModbusTCPConnect(sCnx);
		if( (usErreur == DEVIO_OK)||
			(usErreur == DEVIO_EQUIPMENT_CONNECTION)	)
			pListEquipmentAddress[usCmp].bConnect = TRUE;
		else
			pListEquipmentAddress[usCmp].bConnect = FALSE;
	}
	if(bConnect)
	{


	}

	hDevIOThread = CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						0, 
						(LPTHREAD_START_ROUTINE)FctPourTesterAppelCallBack,
						NULL,				// paramètres du thread
						0,	
						&dwDevIOThreadID);

	if(hDevIOThread)
	{
		Beep(1000,1000);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	*/
	return usErreur;
}


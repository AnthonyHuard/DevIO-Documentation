//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																			 **/
/** FILE NAME: DEVIOIEDLLUtwXIP.c			V1.0						 **/
/**																			 **/
/**   COMMENTS:																 **/
/**																			 **/
/**   Fichier couches Liaison / réseau MODBUS Maître)						 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------										 **/
/**		IE DevIO : DevIOIEMODBUS.exe ou autre (DevIOIExxxxxx...)			 **/
/**		-------------------------------										 **/
/**		IEDLL :    DevIOIEDLLModbusRTUMaster.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwXIP (.lib)	(.DLL)				 **/
/**																			 **/
/**   REFERENCES  :															 **/
/**																			 **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/
/**	Historicals Informations :												 **/
/******************************************************************************/

#define _DEVIO_UTWDLL_

#pragma warning( disable: 4786 4275 4251 )

#include "utwxip.hpp"
#include "AutoRequest.h"
#include "EventSend.h"
#include "EventConnect.h"
#include "EventDisconnect.h"

//*****************************************************************************************
//
// Fonctions appelées sur initiatice de l'interface d'échange ModbusRTU
//
//
//*****************************************************************************************

// Fonction d'initialisation de l'interface ModbusRTU
//
extern "C" DEVIO_UTWDLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest)
{
	return UtwXIP::global()->initialize( psRequest );
}

// Connexion / déconnexion d'un esclave. Les esclaves peuvent être sur RS485 ou sur Modem !
// les équipements sont donc "connectables"
// Attention, DevIO supporte les voies redondées. Un même esclave peut donc être vu 
// au travers de canaux différents. Néanmoins, deux esclaves de même adresse ModbusRTU ne peuvent
// être gérés par une même interface (unicité de l'adresse IE-EQ).
//
extern "C" DEVIO_UTWDLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,
												PDEVIOIEDLLCNX psRequest)
{
	USHORT error;
	HANDLE event = CreateEvent(0, TRUE, FALSE, 0);
	switch(usAction)
	{
	case DEVIO_CNX:
		UtwXIP::global()->eventManager.pushEvent( new EventConnect( psRequest, event, &error ) );
		break;

	case DEVIO_DISCNX:
		UtwXIP::global()->eventManager.pushEvent( new EventDisconnect( psRequest, event, &error ) );
		break;
	
	default :
		CloseHandle(event);
		return DEVIO_BAD_PARAMETERS;
	}
	WaitForSingleObject(event, INFINITE);
	CloseHandle(event);
	return error;
}

extern "C" DEVIO_UTWDLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
	AutoRequest<DEVIOIEDLLSENDRECEIVE> request(psSend);
	UtwXIP::global()->eventManager.pushEvent(new EventSend(request));



	return DEVIO_OK;
//	return UtwXIP::global()->send( psSend );
}

extern "C" DEVIO_UTWDLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL)
{
	DevIOScreenMsg(DEVIO_SCR_RED,": IOCTRL Not supported !! " );
	return DEVIO_OK;
}

extern "C" DEVIO_UTWDLL USHORT DevIOIEDLLUpdateEquipmentAddress (PSZ szChannelInterface,
																	 PSZ szChannelAddress,
																	 PSZ szEquipmentCallAddress,
																	 PSZ szCurrentEquipmentAddress,
																	 PSZ szNewEquipmentAddress)
{
	return UtwXIP::global()->updateEquipmentAddress(szChannelInterface,
													 szChannelAddress,
													 szEquipmentCallAddress,
													 szCurrentEquipmentAddress,
													 szNewEquipmentAddress);
}

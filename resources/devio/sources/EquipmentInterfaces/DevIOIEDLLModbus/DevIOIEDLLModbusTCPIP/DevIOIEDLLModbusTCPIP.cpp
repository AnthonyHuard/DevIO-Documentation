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
/** FILE NAME: DEVIOIEDLLModbusTCPIP.c			V1.0						 **/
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
/**		WINDOWS :		DEVIOIEDLLModbusTCPIP (.lib)	(.DLL)				 **/
/**																			 **/
/**   REFERENCES  :															 **/
/**																			 **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/
/**	Historicals Informations :												 **/
/******************************************************************************/

#define _DEVIO_MODBUS_DLL_

#pragma warning( disable: 4786 )

#include "modbustcpip.hpp"

class ModbusTCPIPHolder {
public:
   ModbusTCPIPHolder() { object = 0; }
   ~ModbusTCPIPHolder() { reset(); }
   void reset(ModbusTCPIP *o = 0) { delete object; object = o; }
   bool isValid() const { return object != 0; }
   ModbusTCPIP *operator->() { return object; }
private:
   ModbusTCPIP *object;
};
ModbusTCPIPHolder modbusTCPIPHolder;

//*****************************************************************************************
//
// Fonctions appelées sur initiatice de l'interface d'échange ModbusRTU
//
//
//*****************************************************************************************

// Fonction d'initialisation de l'interface ModbusRTU
//
extern "C" DEVIO_MODBUS_DLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest)
{
	modbusTCPIPHolder.reset( new ModbusTCPIP );
	return modbusTCPIPHolder->initialize( psRequest );
}

// Connexion / déconnexion d'un esclave. Les esclaves peuvent être sur RS485 ou sur Modem !
// les équipements sont donc "connectables"
// Attention, DevIO supporte les voies redondées. Un même esclave peut donc être vu 
// au travers de canaux différents. Néanmoins, deux esclaves de même adresse ModbusRTU ne peuvent
// être gérés par une même interface (unicité de l'adresse IE-EQ).
//
extern "C" DEVIO_MODBUS_DLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,
												PDEVIOIEDLLCNX psRequest)
{
	switch(usAction)
	{
	case DEVIO_CNX:
		return modbusTCPIPHolder->connect( psRequest->psEqCnx->sEquipment[0], psRequest->psEqCnx->sHeader, psRequest->ulSocket );

	case DEVIO_DISCNX:
		return modbusTCPIPHolder->disconnect( psRequest->psEqCnx->sEquipment[0], psRequest->ulSocket );
	
	default :
		return DEVIO_BAD_PARAMETERS;
	}
}

extern "C" DEVIO_MODBUS_DLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
	return modbusTCPIPHolder->send( psSend );
}
//notification de la reception
extern "C" DEVIO_MODBUS_DLL VOID DevIOIEDLLReceive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest)
{
	modbusTCPIPHolder->receive(usRid,pszSource,usLength,psRequest);
}

extern "C" DEVIO_MODBUS_DLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL)
{
	DevIOScreenMsg(DEVIO_SCR_RED,": IOCTRL Not supported !! " );
	return DEVIO_OK;
}

extern "C" DEVIO_MODBUS_DLL USHORT DevIOIEDLLUpdateEquipmentAddress (PSZ szChannelInterface,
																	 PSZ szChannelAddress,
																	 PSZ szEquipmentCallAddress,
																	 PSZ szCurrentEquipmentAddress,
																	 PSZ szNewEquipmentAddress)
{
	return modbusTCPIPHolder->updateEquipmentAddress(szChannelInterface,
													 szChannelAddress,
													 szEquipmentCallAddress,
													 szCurrentEquipmentAddress,
													 szNewEquipmentAddress);
}

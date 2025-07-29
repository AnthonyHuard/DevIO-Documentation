//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIENapbusSendReceive_h
#define DevIOIENapbusSendReceive_h

#include "DevIO.h"

#define NAPBUS_RTU_LEN_MAX_PDU			256		// ADR (1 byte) FCT (1 byte) Data(0 à 252 byte)  CRC (2 byte)
#define NAPBUS_MAX_BYTES_EXTENDED_PDU	1024
#define NAPBUS_ERROR_ON_FCT				0x80	// (FCT | 0x80) indique que la FCT est en erreur dans le PLC
#define NAPBUS_ADR_LIAISON_DIFFUSION	0		// adresse de diffusion

#define NAPBUS_DEFAULT_TIME_OUT			1000	// 1000 milliseconde de time out réponse
#define NAPBUS_DEFAULT_MAX_RETRY		1

#define NAPBUS_PDU_OFFSET_ADR			0		// en sélecting et polling
#define NAPBUS_PDU_OFFSET_FUNCTION		1		// en sélecting et polling
#define NAPBUS_PDU_OFFSET_DATA_LIAISON	2		// en sélecting et polling

/// @brief Structure associée aux demandes d'émission de données (PDU) encodées.
struct DevIOIENapbusSendReceive
{
	UCHAR				aucChannelInterface[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];

	ULONG				ulResponseTimeout;
	ULONG				ulEndFrameTimeout;
	ULONG				ulEndFrameRetry;
	USHORT				usMaxRetry;

	_DEVIO_STATUS		sStatus;

	BOOL				bModbusProcessUnsollicitedData;
	BOOL				bModbusSlaveReponse;
	BOOL				bSwitchFromVideotext;
	BYTE				byModbusAddress;
	BYTE				byModbusFunction;
	USHORT				usPDULen;
	BYTE				abyPDU[NAPBUS_MAX_BYTES_EXTENDED_PDU];
};

typedef DevIOIENapbusSendReceive * PDevIOIENapbusSendReceive;

#endif // DevIOIENapbusSendReceive_h

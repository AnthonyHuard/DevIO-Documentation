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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusActionReadData.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"
#include "DevIOIEModbusActionUnsolicitedDisconnect.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionReadData
//-----------------------------------------------------------------------------
DevIOIEModbusActionReadData::DevIOIEModbusActionReadData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIEModbusActionReadWriteData(readWriteRequest)
{
}

VOID DevIOIEModbusActionReadData::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_MAX_ECHANGES );
		return;
	}

	if (equipment.wantToDisconnect())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): waiting for disconnection - Action cancelled", equipment.equipmentAddress().c_str());
		setAllDataState( DEVIO_MAX_ECHANGES );
		return;
	}

	UCHAR ucFunctionCode;
	USHORT usStartingAddress, usQuantity = -1;
	BOOL addressOk = FALSE;

	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' &&
		 m_readWriteRequest->usNumberOfData == 1 &&
		 (	m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT ||
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		// Lecture de variables isolées -> fonctions 1, 2, 3, 4
		addressOk = decodeAddress( m_readWriteRequest->sObject[0].aucAddress, true,
									ucFunctionCode, usStartingAddress, usQuantity );
		if ( addressOk && usQuantity == (USHORT)-1 )
			usQuantity = 1;
		else
			addressOk = FALSE;

		if ( ( ( ucFunctionCode != 1 && ucFunctionCode != 2 ) ||
				m_readWriteRequest->sObject[0].usType != DEVIO_DATA_BOOL ) &&
				( ( ucFunctionCode != 3 && ucFunctionCode != 4 ) ||
				( m_readWriteRequest->sObject[0].usType != DEVIO_DATA_SHORT &&
					m_readWriteRequest->sObject[0].usType != DEVIO_DATA_USHORT ) ) )
		{
			// si fct=1 ou fct=2 => type=BOOL
			//  ou fct=3 ou fct=4 => type=SHORT ou USHORT
			addressOk = FALSE;
		}
	}
	else if ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			m_readWriteRequest->usNumberOfData >= 1 &&
			( m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT ||
				m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		// Lecture de bloc -> fonctions 1, 2, 3, 4
		addressOk = decodeAddress( m_readWriteRequest->aucBlocAddress, true,
									ucFunctionCode, usStartingAddress, usQuantity );
	}
	else
	{
		// Erreur BAD_CONFIG
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
	{
		if (ucFunctionCode == 8)
			;
		else if (usStartingAddress == 0)
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Illegal null base address for -ONE");
			setAllDataState( DEVIO_BAD_CONFIG );
			return;
		}
		else
			usStartingAddress -= 1;
	}

	// Créer la trame de lecture de table de données
	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);

	if ( addressOk && usQuantity != -1 )
	{
		// Trame standard
		sSend.byModbusAddress = equipment.modbusAddress();
		sSend.byModbusFunction = ucFunctionCode;

		*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
		std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

		if (ucFunctionCode == 8)
		{
			USHORT usLenDataPdu;
			DevIOPDUCommonEncoding(	DEVIO_PDU_MOTOROLA_CODING,
												DEVIO_MAX_IOTYPE,
												m_readWriteRequest.data(),
												m_modbusDataMaxPDUSize - 2,
												&sSend.abyPDU[2],
												&usLenDataPdu );

			sSend.usPDULen = usLenDataPdu + 2;
		}
		else
		{
			*(PUSHORT)&sSend.abyPDU[2] = usQuantity;
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
			sSend.usPDULen = 4;
		}

		sSend.ulControlFlag = equipment.socket();

		// Envoyer la trame de lecture de table de données
		USHORT usErreur = DevIOIEModbusInterface::global().m_modbusDllFctSend(&sSend);
		if ( usErreur != DEVIO_OK )
		{
			setAllDataState( usErreur );
			return;
		}

		// Indiquer que l'action n'est pas terminée
		m_active = TRUE;
	}
	else
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		m_active = FALSE;
	}
}

VOID DevIOIEModbusActionReadData::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK && !equipment.noDisconnectOnError() )
	{
		setAllDataState( pModbusEvent->sStatus.usEquipment );
		equipment.startAction( new DevIOIEModbusActionUnsolicitedDisconnect() );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	USHORT usErreur = DEVIO_OK;
	UCHAR ucFunctionCode;
	USHORT usStartingAddress, usQuantity = -1;
	BOOL addressOk = decodeAddress( m_readWriteRequest->sObject[0].aucAddress, true,
								ucFunctionCode, usStartingAddress, usQuantity );
	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' )
	{

		// Cohérence déjà testée
		if ( ucFunctionCode == 1 || ucFunctionCode == 2 )
		{
			m_readWriteRequest->sObject[0].sValue.b = pModbusEvent->abyPDU[ 1 ];
		}
		else
		{
			// Big-endian aka Motorola
			m_readWriteRequest->sObject[0].sValue.us =
						256 * pModbusEvent->abyPDU[ 1 ] + pModbusEvent->abyPDU[ 2 ];
		}
	}
	else
	{
		USHORT usDataOffset = 1;
		if ( ucFunctionCode == 8 )
			usDataOffset = 2;
		usErreur = DevIOPDUCommonDecoding( DEVIO_PDU_MOTOROLA_CODING, DEVIO_MAX_IOTYPE,
	  									pModbusEvent->usPDULen - usDataOffset,
										pModbusEvent->abyPDU + usDataOffset, // 1: byte count / 2: sub-function
										m_readWriteRequest.data() );
	}
	setAllDataState( usErreur );
}

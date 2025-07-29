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

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionIncomingCall.h"
#include "DevIOIENapbusPduValue.h"
#include <set>
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionIncomingCall
//-----------------------------------------------------------------------------
DevIOIENapbusActionIncomingCall::DevIOIENapbusActionIncomingCall()
	: m_active(TRUE)
	, m_subAction(SubActionConnectFirstStage)
	, m_slaveConnected(TRUE)
	, m_historicalHandle(0)
{
}

DevIOIENapbusActionIncomingCall::~DevIOIENapbusActionIncomingCall()
{
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, DEVIO_OK );
	}
}

BOOL DevIOIENapbusActionIncomingCall::active()
{
	return m_active;
}

VOID DevIOIENapbusActionIncomingCall::clean()
{
}

VOID DevIOIENapbusActionIncomingCall::start(DevIOIENapbusEquipment & equipment)
{
}

VOID DevIOIENapbusActionIncomingCall::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usChannel != DEVIO_OK ) return;
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK ) return;

	switch ( m_subAction )
	{
		case SubActionConnectFirstStage:
			processConnectFirstStage(equipment, pModbusEvent);
			break;

		case SubActionConnectFirstStageAck:
			processConnectFirstStageAck(equipment, pModbusEvent);
			break;

		case SubActionConnectSecondStage:
			processConnectSecondStage(equipment, pModbusEvent);
			break;

		case SubActionRequestFromMasterAck:
			processRequestFromMasterAck(equipment, pModbusEvent);
			break;

		case SubActionRequestFromMaster:
			processRequestFromMaster(equipment, pModbusEvent);
			break;

		case SubActionSwitchToSlaveAck:
			processSwitchToSlaveAck(equipment, pModbusEvent);
			break;

		case SubActionNotSupportedRequestAck:
			processNotSupportedRequestAck(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionIncomingCall::processConnectFirstStage(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( pModbusEvent->bModbusSlaveReponse )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected unsolicited modbus acknowledge");
		return;
	}

	m_byModbusAddress = pModbusEvent->byModbusAddress;
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Incoming call for %d (first stage)", m_byModbusAddress);

	if ( pModbusEvent->byModbusFunction != m_modbusFctLogicalConnection )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected modbus function %d", pModbusEvent->byModbusFunction);
		processNotSupportedRequest(equipment, pModbusEvent, UndefinedFunction);
		return;
	}

	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	// Lire les options
	while ( pduFirst < pduLast )
	{
		// Lire le code de l'option
		BYTE optionCode = *pduFirst++;
		if ( optionCode <= 0x80 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad option code (0x%x)", optionCode);
			processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
			return;
		}

		// Lire la longueur de l'option
		if ( pduFirst >= pduLast )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
			processNotSupportedRequest(equipment, pModbusEvent, FrameTooLong);
			return;
		}
		BYTE optionLength = *pduFirst++;

		if ( optionLength == 0 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad option length (%d)", optionLength);
			processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
			return;
		}

		// Lire la valeur de l'option
		if ( pduFirst + optionLength > pduLast )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
			processNotSupportedRequest(equipment, pModbusEvent, FrameTooLong);
			return;
		}

		switch ( optionCode )
		{
			case m_napbusPmNameOptionCode:
			{
				m_napbusPmName.assign( (PCSTR) pduFirst, optionLength );
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\n P_M name: %s", m_napbusPmName.c_str() );
				break;
			}

			case m_napbusFrameSizeOptionCode:
			{
				if ( optionLength != sizeof(USHORT) )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad frame size option length (%d)", optionLength);
					processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
					return;
				}

				USHORT napbusFrameSize = *reinterpret_cast<USHORT *>( pduFirst );

				if ( napbusFrameSize < NAPBUS_RTU_LEN_MAX_PDU )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad frame size option (%d)", napbusFrameSize);
					processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
					return;
				}

				if ( napbusFrameSize > NAPBUS_MAX_BYTES_EXTENDED_PDU )
				{
					napbusFrameSize = NAPBUS_MAX_BYTES_EXTENDED_PDU;
				}

				DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Frame size: 0x%x", napbusFrameSize);
				equipment.napbusFrameSize(napbusFrameSize);
				break;
			}
		}

		pduFirst += optionLength;
	}

	// Créer la trame de réponse à la 1ère étape de la connexion
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctLogicalConnection;

	// CodC
	sSend.abyPDU[ sSend.usPDULen++ ] = ConnectionPending;

	// Ecrire les 4 octets de la clef de cryptage
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;

	// Option Taille de trame
	if ( equipment.extendedFrameSupported() )
	{
		sSend.abyPDU[ sSend.usPDULen++ ] = m_napbusFrameSizeOptionCode;
		sSend.abyPDU[ sSend.usPDULen++ ] = sizeof(USHORT);
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = equipment.napbusFrameSize();
		sSend.usPDULen += sizeof(USHORT);
	}

	// Envoyer la trame de réponse à la 1ère étape de la connexion
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionConnectFirstStageAck;
}

VOID DevIOIENapbusActionIncomingCall::processConnectFirstStageAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( !assertAcknowledgment(equipment, pModbusEvent) ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionConnectSecondStage;
}

VOID DevIOIENapbusActionIncomingCall::processConnectSecondStage(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( pModbusEvent->bModbusSlaveReponse )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected unsolicited modbus acknowledge");
		return;
	}

	if ( m_napbusPmName.empty() )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Incoming call for %d (second stage)", m_byModbusAddress );
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Incoming call from %s (second stage)", m_napbusPmName.c_str() );
	}

	if ( pModbusEvent->byModbusAddress != m_byModbusAddress )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad modbus address %d", pModbusEvent->byModbusAddress);
		processNotSupportedRequest(equipment, pModbusEvent, IncorrectAddress);
		return;
	}

	if ( pModbusEvent->byModbusFunction != m_modbusFctLogicalConnection )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad modbus function %d", pModbusEvent->byModbusFunction);
		processNotSupportedRequest(equipment, pModbusEvent, UndefinedFunction);
		return;
	}

	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	if ( pduFirst + (m_napbusUserPasswordSize + 1) * 2 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		processNotSupportedRequest(equipment, pModbusEvent, FrameTooLong);
		return;
	}

	if ( m_napbusPmName.empty() )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Missing P_M name option: using user name as P_M name");

		BYTE napbusPmNameSize = *pduFirst++;

		if ( napbusPmNameSize == 0 || napbusPmNameSize > m_napbusUserPasswordSize )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad user name length (%d)", napbusPmNameSize);
			processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
			return;
		}

		m_napbusPmName.assign( (PCSTR) pduFirst, napbusPmNameSize );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n P_M name: %s", m_napbusPmName.c_str() );
	}

	// Créer la trame de réponse à la 2ème étape de la connexion
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctLogicalConnection;

	// CodC
	sSend.abyPDU[ sSend.usPDULen++ ] = Connected;

	// Type du site appelé (on émule un KERWIN)
	enum { KERWIN = 3 };
	sSend.abyPDU[ sSend.usPDULen++ ] = KERWIN;

	// Bloc d'identification du site appelé:

	// Nom (m_napbusUserPasswordSize char max) (non utilisé, on envoie DEVIO)
	std::string siteName = "DEVIO";
	sSend.abyPDU[ sSend.usPDULen ]
		= static_cast<BYTE>(siteName.copy( (PSZ) &sSend.abyPDU[ sSend.usPDULen + 1 ], m_napbusUserPasswordSize ));
	sSend.usPDULen += 1 + m_napbusUserPasswordSize;

	// Date d'installation (non utilisé, on envoie 01/01/2007)
	sSend.abyPDU[ sSend.usPDULen++ ] = 07;
	sSend.abyPDU[ sSend.usPDULen++ ] = 01;
	sSend.abyPDU[ sSend.usPDULen++ ] = 01;

	// Version (non utilisé, on envoie 1)
	reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = 1;
	sSend.usPDULen += sizeof(USHORT);

	// Options (non utilisé, on envoie aucune)
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;

	// Numéro de série (non utilisé, on envoie 0)
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;

	// Envoyer la trame de réponse à la 2ème étape de la connexion
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionRequestFromMasterAck;
}

VOID DevIOIENapbusActionIncomingCall::processRequestFromMasterAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( !assertAcknowledgment(equipment, pModbusEvent) ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionRequestFromMaster;
}

VOID DevIOIENapbusActionIncomingCall::processRequestFromMaster(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( pModbusEvent->bModbusSlaveReponse )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected unsolicited modbus acknowledge");
		return;
	}

	if ( pModbusEvent->byModbusAddress != m_byModbusAddress )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad modbus address %d", pModbusEvent->byModbusAddress);
		processNotSupportedRequest(equipment, pModbusEvent, IncorrectAddress);
		return;
	}

	switch ( pModbusEvent->byModbusFunction )
	{
		case m_modbusFctSpecial:
		{
			// Lire le code de sous fonction spéciale
			if ( pModbusEvent->usPDULen < 1 )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
				processNotSupportedRequest(equipment, pModbusEvent, FrameTooLong);
				return;
			}

			switch ( pModbusEvent->abyPDU[0] )
			{
				case m_modbusFctSendAlarm:
					processSendAlarm(equipment, pModbusEvent);
					break;

				case m_modbusFctConfirmAlarm:
					processConfirmAlarm(equipment, pModbusEvent);
					break;

				case m_modbusFctSwitchToSlave:
					processSwitchToSlave(equipment, pModbusEvent);
					break;

				default:
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Not supported modbus special function %d/%d",
						m_modbusFctSpecial,
						pModbusEvent->abyPDU[0] );
					processNotSupportedRequest(equipment, pModbusEvent, UndefinedFunction);
			}

			break;
		}

		case m_modbusFctLogicalConnection:
			processDisconnect(equipment, pModbusEvent);
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Not supported modbus function %d", pModbusEvent->byModbusFunction);
			processNotSupportedRequest(equipment, pModbusEvent, UndefinedFunction);
	}
}

VOID DevIOIENapbusActionIncomingCall::processSendAlarm(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Receiving alarms from %s", m_napbusPmName.c_str() );

	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	// Lire (ignorer) le code de sous fonction spéciale
	pduFirst++;

	// Lire (ignorer) le code 0xFF
	pduFirst++;

	// Lire (ignorer) le numéro du site
	pduFirst++; // poids fort
	pduFirst++; // poids faible

	// Lire (ignorer) les 4 octets réservés
	pduFirst += 4;

	// Lire (ignorer) le nombre d'alarmes
	BYTE alarmCount = *pduFirst++;

	if ( alarmCount > 0 )
	{
		// Lire (ignorer) le nombre d'octets de la partie variable de la réponse
		pduFirst++;

		// Lire chaque alarme
		typedef std::multiset<Alarm> SortedAlarms;
		SortedAlarms sortedAlarms;

		for ( BYTE alarmIndex = 0; alarmIndex < alarmCount; alarmIndex++ )
		{
			Alarm alarm;
			USHORT usErreur = alarm.decode( pduFirst, pduLast );
			if ( usErreur != DEVIO_OK )
			{
				processNotSupportedRequest(equipment, pModbusEvent, IncorrectData);
				return;
			}

			pduFirst += Alarm::AlarmBlocSize;

			sortedAlarms.insert(alarm);
		}

		// Préparer la remontée des alarmes non sollicitées vers le serveur DevIO
		if ( !m_historicalHandle )
		{
			DEVIO_SRV_HISTORICAL historicalRequest;
			memset( &historicalRequest, 0, sizeof(historicalRequest) );

			historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
			m_napbusPmName.copy( (PSZ) historicalRequest.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );

			historicalRequest.hHandle = DEVIO_NO_HANDLE;
			strcpy( (PSZ) historicalRequest.sHistorical.aucDirFileEquipment, m_UnsolicitedAlarmHistoAddress );

			DevIOStartHistoricalRecord( &historicalRequest, &m_historicalHandle );
		}

		// Envoyer les alarmes au serveur DevIO
		for ( SortedAlarms::const_iterator alarmIt = sortedAlarms.begin(); alarmIt != sortedAlarms.end(); ++alarmIt )
		{
			alarmIt->sendHistoricalRecord( m_historicalHandle );
		}
	}

	// Créer la trame de réponse à la requête d'envoi d'alarme
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Envoyer la trame de réponse à la requête d'envoi d'alarme
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionRequestFromMasterAck;
}

VOID DevIOIENapbusActionIncomingCall::processConfirmAlarm(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Confirming alarms reception from %s", m_napbusPmName.c_str() );

	// Créer la trame de réponse à la requête de confirmation de prise en charge des alarmes
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Envoyer la trame de réponse à la requête de confirmation de prise en charge des alarmes
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionRequestFromMasterAck;
}

VOID DevIOIENapbusActionIncomingCall::processDisconnect(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Disconnection from %s", m_napbusPmName.c_str() );

	// Créer la trame de réponse à la requête de déconnexion
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctLogicalConnection;

	// CodC
	sSend.abyPDU[ sSend.usPDULen++ ] = Disconnected;

	// Dernière trame en mode esclave. La prochaine sera en mode maître
	sSend.bModbusProcessUnsollicitedData = FALSE;

	// Envoyer la trame de réponse à la requête de déconnexion
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionSwitchToSlaveAck;
	m_slaveConnected = FALSE;
}

VOID DevIOIENapbusActionIncomingCall::processSwitchToSlave(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	// Lire (ignorer) le code de sous fonction spéciale
	pduFirst++;

	// Lire l'adresse modbus esclave de l'équipement
	m_byModbusAddress = *pduFirst++;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Request from %s to switch to slave mode", m_napbusPmName.c_str() );

	// Créer la trame de réponse à la requête de passage en mode esclave
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Dernière trame en mode esclave. La prochaine sera en mode maître
	sSend.bModbusProcessUnsollicitedData = FALSE;

	// Envoyer la trame de réponse à la requête de passage en mode esclave
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionSwitchToSlaveAck;
	m_slaveConnected = TRUE;
}

VOID DevIOIENapbusActionIncomingCall::processSwitchToSlaveAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( !assertAcknowledgment(equipment, pModbusEvent) ) return;

	// Avertir le serveur Devio que l'équipement s'est connecté de manière non sollicité.
	// Le serveur enverra, suite à cela, une requête de connexion
	equipment.incomingConnection( m_napbusPmName, m_slaveConnected );

	DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Unsolicited connection from %s", equipment.equipmentAddress().c_str() );
}

VOID DevIOIENapbusActionIncomingCall::processNotSupportedRequest(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent, ErrorCode errorCode)
{
	// Créer la trame de réponse à la requête inconnue
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusAddress = pModbusEvent->byModbusAddress;
	sSend.byModbusFunction = pModbusEvent->byModbusFunction | NAPBUS_ERROR_ON_FCT;

	// Numéro de l'erreur
	sSend.abyPDU[ sSend.usPDULen++ ] = errorCode;

	// Envoyer la trame de réponse à la 1ère étape de la connexion
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_subAction = SubActionNotSupportedRequestAck;
}

VOID DevIOIENapbusActionIncomingCall::processNotSupportedRequestAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( !assertAcknowledgment(equipment, pModbusEvent) ) return;
}

BOOL DevIOIENapbusActionIncomingCall::assertAcknowledgment(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	if ( pModbusEvent->bModbusSlaveReponse ) return TRUE;

	DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected unsolicited modbus event");
	processNotSupportedRequest(equipment, pModbusEvent, UndefinedFunction);

	return FALSE;
}

VOID DevIOIENapbusActionIncomingCall::setReqHeader(
	const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusSendReceive & sSend
	) const
{
	DevIOIENapbusAction::setReqHeader(equipment, sSend);
	sSend.bModbusProcessUnsollicitedData = TRUE;
	sSend.bModbusSlaveReponse = TRUE;
	sSend.byModbusAddress = m_byModbusAddress;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusActionIncomingCall::Alarm
//-----------------------------------------------------------------------------

bool DevIOIENapbusActionIncomingCall::Alarm::operator<(const Alarm & rhs) const
{
	return m_horodate < rhs.m_horodate;
}

USHORT DevIOIENapbusActionIncomingCall::Alarm::decode(BYTE * pduFirst, BYTE * pduLast)
{
	if ( pduFirst + AlarmBlocSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Lire NumAlarm
	m_num = *pduFirst++;	// poids fort
	m_num <<= 8;
	m_num |= *pduFirst++;	// poids faible

	// Lire Date
	USHORT usErreur = m_horodate.decode( pduFirst, pduLast );
	if ( usErreur != DEVIO_OK )
	{
		return DEVIO_NO_OK;
	}

	pduFirst += DevIOIENapbusHorodate::HorodateSize;

	// Lire Nature
	m_nature = *pduFirst++;

	// Lire (ignorer) Niveau
	pduFirst++;

	// Lire Type
	m_type = *pduFirst++;

	// Lire (ignorer) Référence
	pduFirst += 2;

	// Lire NumVoie
	m_voie = *pduFirst++;

	return DEVIO_OK;
}

void DevIOIENapbusActionIncomingCall::Alarm::sendHistoricalRecord(const HANDLE & m_historicalHandle) const
{
	_DEVIO_HISTO_RECORD historicalRecord;
	memset( &historicalRecord, 0, sizeof(historicalRecord) );

	bool booleanValue;

	switch ( m_type )
	{
		case 'L': // Entrée logique
		case 'T': // Télécommande
		case 'X': // Téléréglage
		case 'A': // Entrée analogique
		{
			switch ( m_nature )
			{
				case 'N':
				{
					booleanValue = FALSE;
					break;
				}

				case 'D':
				case 'M':
				case 'X':
				{
					booleanValue = TRUE;
					break;
				}

				default:
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Skipping unsupported alarm nature (%c)", m_nature);
					return;
				}
			}

			break;
		}

		default:
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Skipping unsupported alarm type (%c)", m_type);
			return;
		}
	}

	historicalRecord.usState = DEVIO_OK;
	historicalRecord.sTime = m_horodate;
	historicalRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

	// Envoyer la valeur de l'item au serveur DevIO
	unsolicitedAddress(false).copy( (PSZ) historicalRecord.aucDataAddress, DEVIO_LEN_ADDRESS );
	historicalRecord.usObjectType = DEVIO_DATA_BYTE;
	historicalRecord.sValue.by = m_nature;
	DevIOSetHistoricalRecord( m_historicalHandle, historicalRecord );

	unsolicitedAddress(true).copy( (PSZ) historicalRecord.aucDataAddress, DEVIO_LEN_ADDRESS );
	historicalRecord.usObjectType = DEVIO_DATA_BOOL;
	historicalRecord.sValue.b = booleanValue;
	DevIOSetHistoricalRecord( m_historicalHandle, historicalRecord );
}

std::string DevIOIENapbusActionIncomingCall::Alarm::unsolicitedAddress(bool convertAlarm) const
{
	std::ostringstream os;
	os	<< DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamUnsolicitedAlarmType ].key
		<< " " << char(m_type)
		<< " "
		<< DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamUnsolicitedAlarmNature ].key
		<< " " << USHORT(m_voie);

	if ( convertAlarm )
	{
		os	<< " "
			<< DevIOIENapbusInterface::global()
				.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ].key;
	}

	return os.str();
}

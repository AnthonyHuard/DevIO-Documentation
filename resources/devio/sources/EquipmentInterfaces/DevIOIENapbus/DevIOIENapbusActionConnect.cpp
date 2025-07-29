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
#include "DevIOIENapbusActionConnect.h"
#include "DevIOIENapbusEquipments.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionConnect
//-----------------------------------------------------------------------------
DevIOIENapbusActionConnect::DevIOIENapbusActionConnect(
	const DevIOIENapbusEquipments & equipments,
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_equipments(equipments)
	, m_connectRequest(connectRequest)
	, m_active(FALSE)
	, m_modbusLayerConnected(FALSE)
	, m_codC(ConnectionPending)
{
}

BOOL DevIOIENapbusActionConnect::active()
{
	return m_active;
}

VOID DevIOIENapbusActionConnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

VOID DevIOIENapbusActionConnect::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de connexion sont remplies
	if ( equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already connected");
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return;
	}

	// Maj des paramètres de l'équipement
	if ( !equipment.equipmentParameters(m_connectRequest->sEquipment[0].aucParameters,
										m_connectRequest->sEquipment[0].ulTimeOut,
										m_connectRequest->sEquipment[0].usMaxRetry,
										m_connectRequest->sEquipment[0].aucUser,
										m_connectRequest->sEquipment[0].aucPassword) )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// Connecter la couche basse modbus
	if ( !equipment.connectToModbusLayer() )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// Si l'équipement est en cours de connection entrante
	if ( equipment.incomingConnection() )
	{
		if ( equipment.incomingConnectionConnected() )
		{
			// Indiquer que l'équipement est connecté
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			equipment.connected(TRUE);
			return;
		}
		else
		{
			// Reset l'indicateur de connection entrante
			equipment.connected(FALSE);
		}
	}

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus en cas d'erreur
	DevIOIENapbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	// Envoyer la 1ère étape de la trame de connexion logique
	if ( !sendFirstStageFrame(equipment) ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionConnect::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// On est en erreur par défaut
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_active = FALSE;

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus en cas d'erreur
	DevIOIENapbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK ) return;

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		return;
	}

	switch ( m_codC )
	{
		case ConnectionPending:
			processConnectionPendingReply(equipment, pModbusEvent);
			break;

		case Connected:
			processConnectedReply(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionConnect::processConnectionPendingReply(
	DevIOIENapbusEquipment & equipment,
	PDevIOIENapbusSendReceive pModbusEvent
	)
{
	USHORT pduIndex = 0;

	// Verifier que l'équipement n'est pas désynchronisé
	if ( pModbusEvent->usPDULen >= 1 && pModbusEvent->abyPDU[ pduIndex ] == Disconnected )
	{
		// L'équipement était déja connecté et a interprété
		// notre 1ère requête de connexion comme une requête de déconnexion.
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Resynchronizing equipment connection state");

		// Renvoyer la 1ère requête de connexion
		if ( !sendFirstStageFrame(equipment) ) return;

		// Indiquer que l'action n'est pas terminée
		m_active = TRUE;
		return;
	}

	// Le PDU a au moins 1 octet de CodC + 4 octets de clef de cryptage
	if ( pModbusEvent->usPDULen < 5 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 1 (%d)", pModbusEvent->usPDULen);
		return;
	}

	// Verifier le CodC
	if ( pModbusEvent->abyPDU[ pduIndex ] != m_codC )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad CodC (%d)", pModbusEvent->abyPDU[ pduIndex ]);
		return;
	}

	// Lire les 4 octets de la clef de cryptage
	pduIndex++;
	m_cryptoKey.assign( (PCSTR) &pModbusEvent->abyPDU[ pduIndex ], 4 );
	pduIndex += 4;

	// Lire les options
	while ( pduIndex < pModbusEvent->usPDULen )
	{
		// Lire le code et la longueur de l'option
		if ( pduIndex + 1 >= pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 2 (%d)", pModbusEvent->usPDULen);
			return;
		}

		BYTE optionCode = pModbusEvent->abyPDU[ pduIndex++ ];
		BYTE optionLength = pModbusEvent->abyPDU[ pduIndex++ ];

		// Lire l'option
		if ( pduIndex + optionLength > pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 3 (%d)", pModbusEvent->usPDULen);
			return;
		}

		switch ( optionCode )
		{
			case m_napbusFrameSizeOptionCode:
			{
				if ( optionLength != sizeof(USHORT) )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad frame size option length (%d)", optionLength);
					return;
				}

				equipment.napbusFrameSize( reinterpret_cast<USHORT &>( pModbusEvent->abyPDU[ pduIndex ] ) );
				break;
			}
		}

		pduIndex += optionLength;
	}

	// Envoyer la 2ème étape de la trame de connexion logique
	if ( !sendSecondStageFrame(equipment) ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
	m_codC = Connected;
}

VOID DevIOIENapbusActionConnect::processConnectedReply(
	DevIOIENapbusEquipment & equipment,
	PDevIOIENapbusSendReceive pModbusEvent
	)
{
	USHORT pduIndex = 0;

	// Le PDU a au moins 1 octet de CodC + 1 octet de Type + 1 octet de longueur de Nom + m_napbusPeNameSize octets de Nom
	//    + 3 octets de Date + 2 octets de Version + 5 octets d'Options + 8 octets de Numéro de série
	if ( pModbusEvent->usPDULen < 1 + 1 + 1 + m_napbusPeNameSize + 3 + 2 + 5 + 8 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 4 (%d)", pModbusEvent->usPDULen);
		return;
	}

	// Verifier le CodC
	if ( pModbusEvent->abyPDU[ pduIndex ] != m_codC )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad CodC (%d)", pModbusEvent->abyPDU[ pduIndex ]);
		return;
	}

	// Verifier le Nom
	pduIndex += 2;
	BYTE napbusPeNameSize = pModbusEvent->abyPDU[ pduIndex++ ];
	if ( napbusPeNameSize == 0 || napbusPeNameSize > m_napbusPeNameSize )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PE name length (%d)", napbusPeNameSize);
		return;
	}

	std::string napbusPeName( (PCSTR) &pModbusEvent->abyPDU[ pduIndex ], napbusPeNameSize );
	pduIndex += m_napbusPeNameSize;

	// Lire (ignorer) la Date
	pduIndex += 3;

	// Lire (ignorer) la Version
	pduIndex += 2;

	// Lire (ignorer) les Options
	pduIndex += 5;

	// Lire (ignorer) le Numéro de série
	pduIndex += 8;

	// Lire les options
	while ( pduIndex < pModbusEvent->usPDULen )
	{
		// Lire le type et la longueur de l'option
		if ( pduIndex + 1 >= pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 5 (%d)", pModbusEvent->usPDULen);
			return;
		}

		BYTE optionType = pModbusEvent->abyPDU[ pduIndex++ ];
		BYTE optionLength = pModbusEvent->abyPDU[ pduIndex++ ];

		// Lire l'option
		if ( pduIndex + optionLength > pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length 6 (%d)", pModbusEvent->usPDULen);
			return;
		}

		switch ( optionType )
		{
			case m_napbusLongNameOptionType:
			{
				napbusPeName.assign( (PCSTR) &pModbusEvent->abyPDU[ pduIndex ], optionLength );
				break;
			}
		}

		pduIndex += optionLength;
	}

	if ( napbusPeName != equipment.equipmentAddress() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Bad PE name (%s != %s)", napbusPeName.c_str(), equipment.equipmentAddress().c_str() );
		return;
	}

	// Indiquer que l'équipement est connecté
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	equipment.connected(TRUE);
}

BOOL DevIOIENapbusActionConnect::sendFirstStageFrame(DevIOIENapbusEquipment & equipment)
{
	// Créer la 1ère étape de la trame de connexion logique
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.bSwitchFromVideotext = TRUE;
	sSend.byModbusFunction = m_modbusFctLogicalConnection;

	// Option Taille de trame
	USHORT usRequestedFrameSize;

	DevIOIENapbusInterface::global().parameters[ DevIOIENapbusInterface::ParamNapbusFrameSize ]
		.in( equipment.actualEquipmentParameters().c_str() )
		.getValue( usRequestedFrameSize );

	if ( usRequestedFrameSize < NAPBUS_RTU_LEN_MAX_PDU || usRequestedFrameSize > NAPBUS_MAX_BYTES_EXTENDED_PDU )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size must be between 0x%x and 0x%x", NAPBUS_RTU_LEN_MAX_PDU, NAPBUS_MAX_BYTES_EXTENDED_PDU);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return FALSE;
	}

	sSend.abyPDU[ sSend.usPDULen++ ] = m_napbusFrameSizeOptionCode;
	sSend.abyPDU[ sSend.usPDULen++ ] = sizeof(USHORT);
	reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = usRequestedFrameSize;
	sSend.usPDULen += sizeof(USHORT);

	// Envoyer la 1ère étape de la trame de connexion logique
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return FALSE;
	}

	return TRUE;
}

BOOL DevIOIENapbusActionConnect::sendSecondStageFrame(DevIOIENapbusEquipment & equipment)
{
	// Créer la 2ème étape de la trame de connexion logique
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctLogicalConnection;
	
	ULONG xflowSecondStageMinResponseTimeout = 0;
	DevIOIENapbusInterface::global().parameters[ DevIOIENapbusInterface::ParamEquipmentXflowConTimeout ]
		.in( equipment.actualEquipmentParameters().c_str() )
		.getValue( xflowSecondStageMinResponseTimeout );

	if ( equipment.typeIs("XFLOW") && equipment.responseTimeout() < xflowSecondStageMinResponseTimeout )
	{
		sSend.ulResponseTimeout = xflowSecondStageMinResponseTimeout;
	}

	std::string user = equipment.user();
	std::string password = equipment.password();

	sSend.abyPDU[ sSend.usPDULen ]
		= static_cast<BYTE>(user.copy( (PSZ) &sSend.abyPDU[ sSend.usPDULen + 1 ], m_napbusUserPasswordSize ));
	sSend.usPDULen += 1 + m_napbusUserPasswordSize;

	sSend.abyPDU[ sSend.usPDULen ]
		= static_cast<BYTE>(password.copy( (PSZ) &sSend.abyPDU[ sSend.usPDULen + 1 ], m_napbusUserPasswordSize ));
	sSend.usPDULen += 1 + m_napbusUserPasswordSize;

	if (!DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamEquipmentNoCrypt ]
		.in( equipment.actualEquipmentParameters().c_str() )
		.isSet())
	{
		cryptUserAndPassword(sSend);
	}

	// Envoyer la 2ème étape de la trame de connexion logique
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK ) return FALSE;

	return TRUE;
}

VOID DevIOIENapbusActionConnect::cryptUserAndPassword(DevIOIENapbusSendReceive & sSend)
{
	USHORT keyIndex = 0;
	BYTE lastByte = 0;

	for ( USHORT pduIndex = 0; pduIndex < sSend.usPDULen; ++pduIndex )
	{
		lastByte = ~sSend.abyPDU[pduIndex] + static_cast<BYTE>( m_cryptoKey[keyIndex] ) + lastByte;
		sSend.abyPDU[pduIndex] = lastByte;
		keyIndex = (keyIndex + 1) & 3;
	}
}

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
   #pragma warning( disable : 4786 4503 4250 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionHistorical.h"
#include "DevIOIENapbusActionGetData.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusHorodate.h"

#include <sstream>
#include <fstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionHistorical
//-----------------------------------------------------------------------------
PCSTR			DevIOIENapbusActionHistorical::m_dumpFileNamePrefix					= "DevIOIENapbusHistoDump";
PCSTR			DevIOIENapbusActionHistorical::m_dumpFileNameExtension				= ".txt";

DevIOIENapbusActionHistorical::DevIOIENapbusActionHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
	BOOL getOnlyRecordStruct
	)
	: m_historicalRequest(historicalRequest)
	, m_active(FALSE)
	, m_getOnlyRecordStruct(getOnlyRecordStruct)
	, m_dumpingRecordStruct(FALSE)
	, m_historicalItems(historicalRequest)
	, m_readAllRecord(FALSE)
	, m_acknowledgeAlarms(FALSE)
{
}

BOOL DevIOIENapbusActionHistorical::active()
{
	return m_active;
}

VOID DevIOIENapbusActionHistorical::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIENapbusActionHistorical::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}
	else if (equipment.disconnectOnMaxEchanges())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment has already lost connection");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if ( strcmp( (PCSTR) m_historicalRequest->sHistorical.aucDirFileEquipment, m_UnsolicitedAlarmHistoAddress ) == 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Skipping unsolicited alarm historical");
		setState( DEVIO_NO_DATA );
		return;
	}

	m_acknowledgeAlarms = DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoAcknowledgeAlarms ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.isSet();

	m_dumpingRecordStruct = DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoDumpStruct ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() )
		.isSet();

	if ( m_getOnlyRecordStruct || m_dumpingRecordStruct )
	{
		// Déterminer l'unité de la position de départ lors de la lecture de la structure du fichier
		readFirstFieldAtOffset(equipment, 0);
	}
	else
	{
		if ( m_acknowledgeAlarms && equipment.skipAlarmAcknowledge() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error during a preceding alarm read request."
				"\n Skipping alarm acknowledgement");
			setState( DEVIO_NO_OK );
			return;
		}

		if ( m_historicalRequest->usNumberOfData == 0 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n No historical data to read");
			setState( DEVIO_BAD_CONFIG );
			return;
		}

		// Déterminer l'unité de la position de départ lors de la lecture de la structure du fichier
		if ( DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamHistoOffsetInByte ]
			.in( (PCSTR) m_historicalRequest->aucParameters )
			.orIn( equipment.actualEquipmentParameters().c_str() )
			.isSet() )
		{
			m_recordStruct.setOffsetUnitInByte();
		}

		// Lire la structure du fichier
		readRecordStruct(equipment);
	}
}

VOID DevIOIENapbusActionHistorical::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		lastRecord( equipment, pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		lastRecord( equipment, DEVIO_NO_OK );
		return;
	}

	switch ( m_subAction )
	{
		case SubActionFirstFieldAtOffset0:
			processFirstFieldAtOffset0(equipment, pModbusEvent);
			break;

		case SubActionFirstFieldAtOffset1:
			processFirstFieldAtOffset1(equipment, pModbusEvent);
			break;

		case SubActionRecordStruct:
			processRecordStruct(equipment, pModbusEvent);
			break;

		case SubActionPreliminaryData:
			processPreliminaryData(equipment, pModbusEvent);
			break;

		case SubActionRecordNumberSinceDate:
			processRecordNumberSinceDate(equipment, pModbusEvent);
			break;

		case SubActionRecords:
			processRecords(equipment, pModbusEvent);
			break;

		case SubActionAcknowledge:
			processAcknowledge(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionHistorical::readFirstFieldAtOffset(DevIOIENapbusEquipment & equipment, BYTE offset)
{
	m_subAction = (offset == 0) ? SubActionFirstFieldAtOffset0 : SubActionFirstFieldAtOffset1;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading structure at offset %u", (UINT)offset);

	// Créer la trame de lecture de la structure d'un fichier structuré
	// avec une position de départ à offset.
	DevIOIENapbusSendReceive sSend;
	setReqReadRecord(equipment, sSend, m_readStructure, 1, offset);

	// Envoyer la trame de lecture de la structure  d'un fichier structuré
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionHistorical::processFirstFieldAtOffset0(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	USHORT usErreur = skipAnsRecordHeader(equipment, pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	if ( pduFirst + DevIOIENapbusRecordField::napbusPduHeaderSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		setState( DEVIO_NO_OK );
		return;
	}

	// Stocker la trame reçu pour l'offset 0, a partir de l'octet 1
	m_firstFieldDump0.assign( (PCSTR) pduFirst + 1, DevIOIENapbusRecordField::napbusPduHeaderSize - 1);

	// Lire la trame pour l'offset 1
	readFirstFieldAtOffset(equipment, 1);
}

VOID DevIOIENapbusActionHistorical::processFirstFieldAtOffset1(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	USHORT usErreur = skipAnsRecordHeader(equipment, pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	usErreur = determineFirstFieldOffsetUnit(pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Lire la structure du fichier
	readRecordStruct(equipment);
}

USHORT DevIOIENapbusActionHistorical::determineFirstFieldOffsetUnit(
	BYTE * pduFirst,
	BYTE * pduLast
	)
{
	if ( pduFirst == pduLast )
	{
		// L'offset 1 correspond au champ d'index 1, et ce champ n'existe pas.
		// L'unité de l'offset est donc en nb. de champs
		return DEVIO_OK;
	}

	if ( pduFirst + DevIOIENapbusRecordField::napbusPduHeaderSize - 1 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	std::string firstFieldDump1( (PCSTR) pduFirst, DevIOIENapbusRecordField::napbusPduHeaderSize - 1);

	if ( m_firstFieldDump0 == firstFieldDump1 )
	{
		// L'offset 1 correspond à l'octet 1.
		// L'unité de l'offset est donc en nb. d'octets
		m_recordStruct.setOffsetUnitInByte();
	}
	else
	{
		// L'offset 1 ne correspond pas à l'octet 1.
		// L'unité de l'offset est donc en nb. de champs
	}

	return DEVIO_OK;
}

VOID DevIOIENapbusActionHistorical::readRecordStruct(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionRecordStruct;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Parsing structure");

	// Créer la trame de lecture de la structure d'un fichier structuré
	DevIOIENapbusSendReceive sSend;
	setReqReadRecord( equipment, sSend, m_readStructure, 1, m_recordStruct.nextFieldOffset() );

	// Envoyer la trame de lecture de la structure  d'un fichier structuré
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionHistorical::processRecordStruct(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	USHORT usErreur = skipAnsRecordHeader(equipment, pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	if ( pduFirst != pduLast )
	{
		usErreur = m_recordStruct.setRecordStruct(equipment, pduFirst, pduLast);
		if ( usErreur == DEVIO_OK )
		{
			// Lire la suite de la structure du fichier
			readRecordStruct(equipment);
			return;
		}
		else if ( usErreur != DEVIO_ALREADY )
		{
			setState( usErreur );
			return;
		}
	}

	// On a lu toute la structure

	if ( m_getOnlyRecordStruct )
	{
		// Interrompre l'action
		return;
	}

	if ( m_dumpingRecordStruct )
	{
		// Dumper la structure
		dumpRecordStruct(equipment);

		// Interrompre l'action
		setState( DEVIO_NO_DATA );
		return;
	}

	usErreur = m_historicalItems.init(m_recordStruct);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Lire les données préliminaires
	readPreliminaryData(equipment);
}

VOID DevIOIENapbusActionHistorical::readPreliminaryData(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionPreliminaryData;

	// Créer l'action de lecture de la table des fichiers
	m_getDataAction = PGetDataAction( new DevIOIENapbusActionGetData( PrelMax ) );

	// Numéro de la table des fichiers
	DevIOParameter fileTableNumberParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoFileTableIndex ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	if ( !m_getDataAction->setBlocAddress(
			DevIOIENapbusInterface::ParamDataTableIndex,
			fileTableNumberParam
			) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	// Numéro du fichier
	if ( !m_getDataAction->setBlocAddress(
			DevIOIENapbusInterface::ParamDataLineIndex,
			(PCSTR) m_historicalRequest->sHistorical.aucDirFileEquipment
			) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	// Demander le nombre max d'enregistrements
	if ( !setPreliminaryData(PrelRecordMax, DevIOIENapbusInterface::ParamHistoRecordMaxIndex, DevIOIENapbusInterface::ParamHistoRecordMaxType, equipment) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	m_getDataAction->setCompatibleDataType(PrelRecordMax, m_recordMax);

	// Demander le nombre d'enregistrements
	if ( !setPreliminaryData(PrelRecordNumber, DevIOIENapbusInterface::ParamHistoRecordNumberIndex, DevIOIENapbusInterface::ParamHistoRecordNumberType, equipment) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	m_getDataAction->setCompatibleDataType(PrelRecordNumber, m_recordNumber);

	// Demander le pointeur sur le prochain enregistrement
	if ( !setPreliminaryData(PrelNextRecordPointer, DevIOIENapbusInterface::ParamHistoRecordPointerIndex, DevIOIENapbusInterface::ParamHistoRecordPointerType, equipment) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	m_getDataAction->setCompatibleDataType(PrelNextRecordPointer, m_nextRecordPointer);

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading preliminary data");

	// Démarrer l'action de lecture de la table des fichiers
	m_getDataAction->start(equipment);
	m_active = m_getDataAction->active();

	if ( !m_active )
	{
		setState( m_getDataAction->getState() );
	}
}

VOID DevIOIENapbusActionHistorical::processPreliminaryData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des fichiers
	m_getDataAction->processEvent(equipment, pModbusEvent);
	m_active = m_getDataAction->active();
	if ( m_active ) return;

	// L'action de lecture de la table des fichiers est terminée
	if ( m_getDataAction->getState() != DEVIO_OK )
	{
		setState( m_getDataAction->getState() );
		return;
	}

	// Obtenir les données préliminaires
	m_getDataAction->getValue(PrelRecordMax, m_recordMax);
	m_getDataAction->getValue(PrelRecordNumber, m_recordNumber);
	m_getDataAction->getValue(PrelNextRecordPointer, m_nextRecordPointer);

	DevIOScreenMsg(DEVIO_SCR_BLACK,
		"\n Record max = %ld"
		"\n Record number = %ld"
		"\n Next record pointer = %ld",
		m_recordMax, m_recordNumber, m_nextRecordPointer);

	if (m_recordMax < 0 ||
		m_recordNumber < 0 || m_recordNumber > m_recordMax ||
		m_nextRecordPointer < 0 || m_nextRecordPointer >= m_recordMax)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Invalid values");
		setState( DEVIO_NO_OK );
		return;
	}

	// Déterminer le nombre d'enregistrements à lire
	determineRecordToReadNumber(equipment);
}

VOID DevIOIENapbusActionHistorical::determineRecordToReadNumber(DevIOIENapbusEquipment & equipment)
{
	// Lire le nombre d'enregistrements du fichier structuré depuis la date de la dernière lecture
	if ( !readRecordNumberSinceDate(equipment) )
	{
		// Si on ne peut pas lire le fichier contenant la date, on lit tous les enregistrements
		m_readAllRecord = TRUE;
		m_recordToReadNumber = m_recordNumber;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Reading all records");

		// Lire les 1ers enregistrements
		readFirstRecords(equipment);
	}
}

BOOL DevIOIENapbusActionHistorical::readRecordNumberSinceDate(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionRecordNumberSinceDate;

	// Lire la date du dernier enregistrement
	std::istringstream dateStream( m_historicalRequest->sHistorical.achIEContext );

	DevIOIENapbusHorodate savedLastRecordTime;
	dateStream >> savedLastRecordTime;

	if ( !dateStream )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: can't read last record time");
		return FALSE;
	}

	m_lastRecordTime = savedLastRecordTime;

	// Créer la trame de lecture du nombre d'enregistrements d'un fichier structuré depuis une date
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Code sous fonction spéciale
	sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctRecordNumberSinceDate;

	// Longueur des données
	sSend.abyPDU[ sSend.usPDULen++ ] = m_napbusReqRecordNumberSinceDateSize;

	// Numéro du fichier
	sSend.abyPDU[ sSend.usPDULen++ ] = fileNumber();

	// Date
	USHORT usErreur = savedLastRecordTime.encode(
		&sSend.abyPDU[ sSend.usPDULen ],
		&sSend.abyPDU[ NAPBUS_RTU_LEN_MAX_PDU ],
		&sSend.usPDULen
		);

	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return TRUE;
	}

	// Envoyer la trame de lecture du nombre d'enregistrements d'un fichier structuré depuis une date
	usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return TRUE;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;

	return TRUE;
}

VOID DevIOIENapbusActionHistorical::processRecordNumberSinceDate(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Lire le nombre d'enregistrements du fichier structuré depuis la date de la dernière lecture
	if ( pModbusEvent->usPDULen < m_napbusAnsRecordNumberSinceDateSize )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		setState( DEVIO_NO_OK );
		return;
	}

	m_recordToReadNumber = reinterpret_cast<USHORT &>( pModbusEvent->abyPDU[1] );

	if (m_recordToReadNumber < 0 || m_recordToReadNumber > m_recordMax)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Invalid number of records to read: %ld",
			m_recordToReadNumber);
		setState( DEVIO_NO_OK );
		return;
	}

	// Lire les 1ers enregistrements
	readFirstRecords(equipment);
}

VOID DevIOIENapbusActionHistorical::readFirstRecords(DevIOIENapbusEquipment & equipment)
{
	m_nextRecordToRead = m_nextRecordPointer - m_recordToReadNumber;
	if ( m_nextRecordToRead < 0 ) m_nextRecordToRead += m_recordMax;

	m_historicalItems.start( !m_readAllRecord, m_lastRecordTime );

	m_lastRecordTimeOk = FALSE;

	if ( m_acknowledgeAlarms )
	{
		m_lastAcknowledgedRecordTimeOk = FALSE;
	}

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading first records");

	// Lire les 1ers enregistrements
	readRecords(equipment);
}

VOID DevIOIENapbusActionHistorical::readRecords(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionRecords;

	DevIOScreenMsg(DEVIO_SCR_BLACK,
		"\n Number of records to read = %ld"
		"\n Next record to read = %ld",
		m_recordToReadNumber, m_nextRecordToRead);

	if ( m_recordToReadNumber <= 0 )
	{
		// Fin de la lecture des enregistrements
		lastRecord(equipment, DEVIO_OK);
		return;
	}

	// Créer la trame de lecture des enregistrements d'un fichier structuré
	DevIOIENapbusSendReceive sSend;
	setReqReadRecord(equipment, sSend, m_nextRecordToRead, m_recordToReadNumber, 0);

	// Envoyer la trame de lecture des enregistrements d'un fichier structuré
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		lastRecord(equipment, usErreur);
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionHistorical::processRecords(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	BYTE * pduFirst = pModbusEvent->abyPDU;
	BYTE * pduLast = pduFirst + pModbusEvent->usPDULen;

	USHORT usErreur = skipAnsRecordHeader(equipment, pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
	{
		lastRecord(equipment, usErreur );
		return;
	}

	// Lire chaque enregistrement
	LONG processedRecordNumber = m_historicalItems.processRecords(
		equipment,
		m_recordStruct,
		pduFirst,
		pduLast,
		m_lastRecordTimeOk,
		m_lastRecordTime
		);
	
	if ( processedRecordNumber == 0 )
	{
		// Fin de la lecture des enregistrements
		lastRecord(equipment, DEVIO_OK);
		return;
	}

	// Préparer la lecture des enregistrements suivants
	LONG firstRecordToAcknowledge = m_nextRecordToRead;
	m_recordToReadNumber -= processedRecordNumber;
	m_nextRecordToRead += processedRecordNumber;
	if ( m_nextRecordToRead >= m_recordMax ) m_nextRecordToRead -= m_recordMax;

	if ( m_acknowledgeAlarms )
	{
		// Acquitter les enregistrements reçus dans le cas des alarmes
		LONG lastRecordToAcknowledge = firstRecordToAcknowledge + processedRecordNumber - 1;
		if ( lastRecordToAcknowledge >= m_recordMax ) lastRecordToAcknowledge -= m_recordMax;

		acknowledge(equipment, firstRecordToAcknowledge, lastRecordToAcknowledge);
	}
	else
	{
		// Lire les enregistrements suivants
		readRecords(equipment);
	}
}

VOID DevIOIENapbusActionHistorical::acknowledge(DevIOIENapbusEquipment & equipment, LONG firstRecordToAcknowledge, LONG lastRecordToAcknowledge)
{
	m_subAction = SubActionAcknowledge;

	DevIOScreenMsg(DEVIO_SCR_BLACK,
		"\n Acknowledge records from %ld to %ld",
		firstRecordToAcknowledge, lastRecordToAcknowledge);

	// Créer la trame d'acquittement des alarmes
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Code sous fonction spéciale
	sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctUpdateAlarmsStatus;

	// Numéro de la première alarme à acquitter
	reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = static_cast<USHORT>(firstRecordToAcknowledge);
	sSend.usPDULen += sizeof(USHORT);

	// Numéro de la dernière alarme à acquitter
	reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = static_cast<USHORT>(lastRecordToAcknowledge);
	sSend.usPDULen += sizeof(USHORT);

	// Ancien status de l'alarme
	sSend.abyPDU[ sSend.usPDULen++ ] = 0xF0; // Alarme active (critique ou mineure)

	// Nouveau status de l'alarme
	sSend.abyPDU[ sSend.usPDULen++ ] = 'P'; // Alarme prise en charge

	// Numéro d'ordre de la direction d'appel concernée
	sSend.abyPDU[ sSend.usPDULen++ ] = 0xFF; // Toutes

	// Acquittement au passage 
	sSend.abyPDU[ sSend.usPDULen++ ] = 1; // Acquittement

	// Envoyer la trame d'acquittement des alarmes
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		lastRecord(equipment, usErreur);
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionHistorical::processAcknowledge(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	m_lastAcknowledgedRecordTimeOk = m_lastRecordTimeOk;
	m_lastAcknowledgedRecordTime = m_lastRecordTime;

	// Lire les enregistrements suivants
	readRecords(equipment);
}

VOID DevIOIENapbusActionHistorical::lastRecord(DevIOIENapbusEquipment & equipment, USHORT usState)
{
	// Acquiter la requête
	setState( usState );

	if ( m_subAction >= SubActionRecords )
	{
		// Si on a fait m_historicalItems.start()
		m_historicalItems.stop( usState );

		BOOL lastRecordTimeOk;
		_DEVIO_TIME lastRecordTime;

		if ( m_acknowledgeAlarms )
		{
			lastRecordTimeOk = m_lastAcknowledgedRecordTimeOk;
			lastRecordTime = m_lastAcknowledgedRecordTime;
		}
		else
		{
			lastRecordTimeOk = m_lastRecordTimeOk;
			lastRecordTime = m_lastRecordTime;
		}

		if ( lastRecordTimeOk )
		{
			// Ecrire la date du dernier enregistrement
			std::ostringstream dateStream;
			dateStream << DevIOIENapbusHorodate( lastRecordTime ) << std::ends;
			dateStream.str().copy( m_historicalRequest->sHistorical.achIEContext, DEVIO_LEN_PARAMETERS );
		}
	}
}

VOID DevIOIENapbusActionHistorical::setReqReadRecord(
	DevIOIENapbusEquipment & equipment,
	DevIOIENapbusSendReceive & sSend,
	LONG firstRecord,
	LONG recordToReadNumber,
	USHORT firstRecordOffset
	)
{
	setReqHeader(equipment, sSend);

	// Type de trame
	if ( equipment.extendedFrameSupported() )
	{
		// Trame étendue
		sSend.byModbusFunction = m_modbusFctExtendedFrame;

		// Longueur totale de la trame (début)
		sSend.usPDULen += sizeof(USHORT);

		// Numéro de référence de la trame
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = equipment.getNewExtendedFrameIndex();
		sSend.usPDULen += sizeof(USHORT);

		// Taille maxi de la trame de retour
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = equipment.napbusFrameSize();
		sSend.usPDULen += sizeof(USHORT);

		// 2 octets réservé
		sSend.usPDULen += 2;

		// Code sous fonction trame étendue
		sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctReadStructuredFileExt;
	}
	else
	{
		// Trame standard
		sSend.byModbusFunction = m_modbusFctReadStructuredFileStd;

		// Mode de lecture étendue
		sSend.abyPDU[ sSend.usPDULen++ ] = 0xFF;
	}

	// Numéro du fichier
	sSend.abyPDU[ sSend.usPDULen++ ] = fileNumber();

	// Position du 1er enregistrement à lire
	reinterpret_cast<LONG &>( sSend.abyPDU[ sSend.usPDULen ] ) = firstRecord;
	sSend.usPDULen += sizeof(LONG);

	// Position de départ dans le 1er enregistrement à lire
	reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = firstRecordOffset;
	sSend.usPDULen += sizeof(USHORT);

	// Nombre d'enregistrements à lire
	if ( equipment.extendedFrameSupported() )
	{
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] )
			= (recordToReadNumber > 0xFFFF) ? static_cast<USHORT>(0xFFFF) : static_cast<USHORT>(recordToReadNumber);
		sSend.usPDULen += sizeof(USHORT);
	}
	else
	{
		sSend.abyPDU[ sSend.usPDULen++ ] = (recordToReadNumber > 0xFF) ? static_cast<BYTE>(0xFF) : static_cast<BYTE>(recordToReadNumber);
	}

	// Filtre
	if ( firstRecord == m_readStructure )
	{
		// Si on demande la structure
		sSend.abyPDU[ sSend.usPDULen++ ] = 0x02; // Ajoute les libellés des variables
	}
	else
	{
		// Status d'alarme
		sSend.abyPDU[ sSend.usPDULen++ ] = 0xFF; // Pas de filtrage

		// Direction d'appel
		sSend.abyPDU[ sSend.usPDULen++ ] = 0xFF; // Pas de filtrage
	}

	if ( equipment.extendedFrameSupported() )
	{
		// Longueur totale de la trame (fin)
		reinterpret_cast<USHORT &>( sSend.abyPDU[ m_napbusReqExtFullLengthOffset ] )
			= sSend.usPDULen + m_napbusReqExtHeaderSize;
	}
}

USHORT DevIOIENapbusActionHistorical::skipAnsRecordHeader(
	const DevIOIENapbusEquipment & equipment,
	BYTE * & pduFirst,
	BYTE * pduLast
	) const
{
	if ( equipment.extendedFrameSupported() )
	{
		// Lire (ignorer) la longueur totale et la référence de la trame
		pduFirst += sizeof(USHORT) + sizeof(USHORT);

		// Lire (ignorer) le nombre d'enregistrements parcourus
		pduFirst += sizeof(USHORT);
	}
	else
	{
		// Lire (ignorer) le nombre d'enregistrements parcourus
		pduFirst++;

		// Lire (ignorer) le nombre d'octets de la partie variable de la réponse
		pduFirst++;
	}

	if ( pduFirst > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}

VOID DevIOIENapbusActionHistorical::dumpRecordStruct(DevIOIENapbusEquipment & equipment)
{
	// Determiner le nom du fichier de dump
	std::ostringstream dumpFileName;
	dumpFileName
		<< DevIOIENapbusInterface::global().binPath()
		<< m_dumpFileNamePrefix
		<< "_"
		<< m_historicalRequest->hEquipmentHandle
		<< "_"
		<< equipment.equipmentAddress()
		<< "_"
		<< m_historicalRequest->sHistorical.aucDirFileEquipment
		<< m_dumpFileNameExtension;

	// Ouvrir le fichier
	std::ofstream dumpFile( dumpFileName.str().c_str() );
	if ( !dumpFile )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: can't open file %s",
			dumpFileName.str().c_str() );
		return;
	}

	dumpFile << m_recordStruct;

	if ( !dumpFile )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: can't write file %s",
			dumpFileName.str().c_str() );
	}
}

BOOL DevIOIENapbusActionHistorical::setPreliminaryData(
	PreliminaryData preliminaryData,
	int columnNumber,
	int columnType,
	DevIOIENapbusEquipment & equipment
	)
{
	// Numéro de colonne
	DevIOParameter columnNumberParam =
		DevIOIENapbusInterface::global()
		.parameters[ columnNumber ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	if ( !m_getDataAction->setDataAddress(
			preliminaryData,
			DevIOIENapbusInterface::ParamDataColumnIndex,
			columnNumberParam
			) )
	{
		return FALSE;
	}

	// Type de colonne
	DevIOParameter columnTypeParam =
		DevIOIENapbusInterface::global()
		.parameters[ columnType ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	if ( !m_getDataAction->setDataParameter(
			preliminaryData,
			DevIOIENapbusInterface::ParamDataColumnType,
			columnTypeParam
			) )
	{
		return FALSE;
	}

	return TRUE;
}

BYTE DevIOIENapbusActionHistorical::fileNumber() const
{
	return static_cast<BYTE>(strtoul( (PCSTR) m_historicalRequest->sHistorical.aucDirFileEquipment, 0, 10 ));
}

VOID DevIOIENapbusActionHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	DevIOGetTime( &m_historicalRequest->sTime );
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusActionGetRecordStruct
//-----------------------------------------------------------------------------
DevIOIENapbusActionGetRecordStruct::DevIOIENapbusActionGetRecordStruct(BYTE fileNumber)
	: DevIOIENapbusActionHistorical( DevIOAutoRequestGeneric::createEmptyRequest(
		DEVIO_RID_HISTORICAL, sizeof(DEVIO_SRV_HISTORICAL) ), TRUE )
{
	std::ostringstream osFileName;
	osFileName << static_cast<unsigned int>(fileNumber) << std::ends;

	osFileName.str().copy( (PSZ) m_historicalRequest->sHistorical.aucDirFileEquipment, MAX_PATH );
}

USHORT DevIOIENapbusActionGetRecordStruct::getState() const
{
	return m_historicalRequest->usState;
}

const DevIOIENapbusRecordStruct & DevIOIENapbusActionGetRecordStruct::recordStruct() const
{
	return m_recordStruct;
}

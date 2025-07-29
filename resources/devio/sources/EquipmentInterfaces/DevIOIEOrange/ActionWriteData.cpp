//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"

namespace DevIO { namespace OrangeIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

ActionWriteData::~ActionWriteData()
{
	// Deconnexion de l'équipement
	if ( checkEquipmentConnected())
		m_equipment.unsollicitedDisconnect();
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	if ( (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT) &&
		 (m_readWriteRequest->usNumberOfData == 1))
	{
		if(strstr((PSZ) m_readWriteRequest->sObject[0].aucAddress,"MQTTRCNX") && 
			m_readWriteRequest->sObject[0].sValue.b)
		{
			std::string msgRcnx = "RCNX";
			USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( msgRcnx.size() ),
									(PBYTE) msgRcnx.data(),
									0 );
			if(ackResult != DEVIO_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to disconnect/reconnect mqtt client") % m_equipment.id;
				setAllDataState( DEVIO_NO_BD_REFRESH );
				return Failed;
			}

			m_readWriteRequest->sObject[0].sValue.b = FALSE;
			setAllDataState( DEVIO_OK);
			m_equipment.restartInactivityTimer();
			return Completed;
		}
	}

	setAllDataState( DEVIO_NO_BD_REFRESH );
	m_equipment.restartInactivityTimer();
	return Completed;
}
}}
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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include <windows.h>
#include <wchar.h>
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ActionCommutTrsII.h"
#include "Send.h"
#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventRetry.h"
namespace DevIO { namespace TrsIIIE {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
	, m_incomingCall (false)
{
}
ActionConnect::ActionConnect(Equipment& equipment)
	: Action(equipment)
	, m_incomingCall(true)
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	if (m_connectRequest.valid())
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	Action::Result result;
	if (!m_incomingCall)
	{
		if (Interface::global().simulConnect() && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED)
		{
			m_equipment.setConnected(true);
			m_equipment.setEquipmentCallAddress(m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry,
				m_connectRequest->sEquipment[0].ulTimeOut);
			return Completed;
		}

		if (m_equipment.connected()
			&& (m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED
				|| (Interface::global().callback() && m_equipment.equipmentCallAddress().find("-TCP")==0)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			return Completed;
		}
		// Maj des paramètres de l'équipement
		else if ( !m_equipment.setEquipmentParameters(m_connectRequest->sEquipment[0].aucParameters, m_connectRequest->sEquipment[0].aucPassword) )
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		if (m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED
			|| (Interface::global().callback() && m_equipment.equipmentCallAddress().find("-TCP") == 0))
			m_equipment.setEquipmentCallAddress(m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

		m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry,
			m_connectRequest->sEquipment[0].ulTimeOut);
	}

	m_actionCommutTrsII.reset( new ActionCommutTrsII( m_equipment, m_incomingCall ) );
	result = startSubAction( castDevIOSharedPtr(m_actionCommutTrsII) );

	if(result == Failed)
	{
		if (m_connectRequest.valid())
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	else
	{
		return result;
	}
}

Action::Result ActionConnect::processEvent(const EventEndSubAction & event)
{
	Action::Result result;

	if ( event.result == Failed )
	{
		if (m_connectRequest.valid())
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		if (m_incomingCall || m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
			DevIOLnkDisconnect((PSZ)m_equipment.id.channelInterface.c_str(), (PSZ)m_equipment.equipmentCallAddress().c_str(), m_equipment.equipmentControlFlag());
		return Failed;
	}

	//******* TRSII ***********
	if (m_actionCommutTrsII.get())
	{
		m_actionCommutTrsII.reset();

		m_actionIdent.reset( new ActionIdent( m_equipment, m_incomingCall ) );
		result = startSubAction( castDevIOSharedPtr(m_actionIdent) );

		if(result == Failed)
		{
			if (m_connectRequest.valid())
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		return result;
	}
	//******* IDENT ********
	if (m_actionIdent.get())
	{
		std::string address = m_actionIdent->getIdentApp();
		m_actionIdent.reset();

		if (m_incomingCall)
		{
			if (Interface::global().callback() && m_equipment.equipmentCallAddress().find("-TCP") == 0)
			{
				m_equipment.setConnected(false);
				DevIOReqUnsollicitedCallback((PSZ)Interface::global().serverName().c_str(),
					(PSZ)m_equipment.id.channelInterface.c_str(),
					(PSZ)m_equipment.id.channelAddress.c_str(),
					(PSZ)address.c_str(),
					"",
					TRUE);

				DevIOLnkDisconnect((PSZ)m_equipment.id.channelInterface.c_str(), (PSZ)m_equipment.equipmentCallAddress().c_str(), m_equipment.equipmentControlFlag());

				return Completed;
			}

			DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_CONNECTION,
				(PSZ)m_equipment.id.channelInterface.c_str(),
				(PSZ)m_equipment.id.channelAddress.c_str(),
				(PSZ)address.c_str(),
				"");

			EquipmentId id = m_equipment.id;
			id.equipmentAddress = address;
			EquipmentInListPtr eqPtr = Interface::global().equipments.find(id);
			if (eqPtr.get() != 0)
			{
				// Si l'équipement entrant est déjà connecté en sortant,
				//  On réutilise l'équipement existant en fermant le socket sortant et commutant sur le socket entrant
				//  pour acquitter les alarmes. La connection est transformée par le serveur en connexion entrante qui va se 
				//  fermer probablement à la fin de la récupération des alarmes. L'appli responsable de la connexion sortante
				//  devra la relancer
				DevIOLnkDisconnect((PSZ)eqPtr->id.channelInterface.c_str(), (PSZ)eqPtr->equipmentCallAddress().c_str(), eqPtr->equipmentControlFlag());
				eqPtr->setEquipmentControlFlag(m_equipment.equipmentControlFlag());
				eqPtr->setEquipmentCallAddress(m_equipment.equipmentCallAddress());
				return Completed;
			}

			m_equipment.setConnected(true);
			EquipmentId newId = m_equipment.id;
			newId.equipmentAddress = address;

			m_equipment.renameTo(newId);
			m_equipment.setWantToStopOrStopped(false);
			return Completed;
		}
		else
		{
			m_actionAcces.reset( new ActionAcces( m_equipment) );
			result = startSubAction( castDevIOSharedPtr(m_actionAcces) );
			if(result == Failed)
			{
				if (m_connectRequest.valid())
					m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				return Failed;
			}

			return result;
		}
	}
	//********* ACCES ******
	if (m_actionAcces.get())
	{
		m_actionAcces.reset();

		if (m_equipment.getSetTime() && (!m_incomingCall && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED))
		{
			if (m_equipment.getTypeEquipement() == EQU_DOMINNO)
			{
				m_actionWriteDate.reset(new ActionWriteDate(m_equipment, setDateTime().substr(0, 8)));
				result = startSubAction(castDevIOSharedPtr(m_actionWriteDate));
			}
			else
			{
				m_actionReadDateTime.reset(new ActionReadDateTime(m_equipment));
				result = startSubAction(castDevIOSharedPtr(m_actionReadDateTime));
			}

			if(result == Failed)
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			
			return result;
		}
		else
		{
			if (m_connectRequest.valid())
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			m_equipment.setConnected(true);
			m_equipment.setWantToStopOrStopped(false);
			return Completed;
		}
	}
	//********* READ DATE TIME **********
	if (m_actionReadDateTime.get())
	{
		m_actionReadDateTime.reset();
		time_t ulHoro;
		time(&ulHoro);
		if ((ulHoro <= (m_equipment.getEqTime() + 60)) &&
			(ulHoro >= (m_equipment.getEqTime() - 60)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): is onclock")
				% m_equipment.id;
			if (m_connectRequest.valid())
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			m_equipment.setConnected(true);
			m_equipment.setWantToStopOrStopped(false);
			return Completed;
		}

		m_actionWriteDateTime.reset( new ActionWriteDateTime( m_equipment) );
		result = startSubAction( castDevIOSharedPtr(m_actionWriteDateTime) );
		if(result == Failed)
		{
			if (m_connectRequest.valid())
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		else
		{
			return result;
		}
	}
	//******** WRITE DATE TIME *********
	if (m_actionWriteDateTime.get())
	{
		m_actionWriteDateTime.reset();
		if (m_connectRequest.valid())
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true);
		m_equipment.setWantToStopOrStopped(false);
		return Completed;
	}
	//********* DATE **********
	if (m_actionWriteDate.get())
	{
		m_actionWriteDate.reset();

		m_actionWriteTime.reset(new ActionWriteTime(m_equipment, setDateTime().substr(9)));
		result = startSubAction(castDevIOSharedPtr(m_actionWriteTime));
		if (result == Failed)
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		
		return result;
	}
	//******** TIME *********
	if (m_actionWriteTime.get())
	{
		m_actionWriteTime.reset();
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true);
		m_equipment.setWantToStopOrStopped(false);
		return Completed;
	}

	return Failed;	
}

//**************************************
std::string ActionConnect::setDateTime()
{
	SYSTEMTIME time;
    GetLocalTime(&time);
	std::ostringstream oss; //JJ/MM/AA HH:MM:SS
	oss << std::setfill('0') << std::setw(2) << time.wDay << '/' << std::setw(2) << time.wMonth << '/' << time.wYear - 2000
		<< " " << std::setfill('0') << std::setw(2) << time.wHour<< ':' << std::setw(2) << time.wMinute<<':' <<  std::setw(2) << time.wSecond;
	return oss.str();
}


} }

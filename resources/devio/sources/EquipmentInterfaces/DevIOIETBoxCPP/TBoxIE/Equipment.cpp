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
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "TBoxIE/Equipment.h"
#include "TBoxIE/Error.h"
#include "TBoxIE/interface.h"
#include "DevIOKitTrace.h"



namespace DevIO { namespace TBoxIE {

extern const char * TypeOfRtuToText(int aTypeOfRtu);

typedef void (Equipment::*StartNextAction)();

template<class Event>


void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, bPSTN(FALSE)
{
}

Equipment::~Equipment()
{
	while(!m_UnsollDatas.empty())
	{
		std::set <DEVIO_SRV_READ>::iterator itUnsolData;
		itUnsolData = m_UnsollDatas.begin();
		sendUnsollData(*itUnsolData);
		m_UnsollDatas.erase(itUnsolData);
		
	}
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}
void Equipment::sendUnsollData(DEVIO_SRV_READ aUnsollData)
{
	memset(aUnsollData.aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
	EqAddWhenSlave.copy((PSZ)aUnsollData.aucEquipmentAddress,min(EqAddWhenSlave.length(),DEVIO_LEN_ADDRESS_EQUIPMENT));
	// transmision des données vers le serveur
	DevIOReqSend((PSZ)   Interface::global().serverName().c_str(),
						(USHORT)DEVIO_RID_UNSOLLICITED_READ,
						(PVOID)&aUnsollData,
						sizeof(DEVIO_SRV_READ),
						(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;
}

const std::string & Equipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool Equipment::setEquipmentParameters(PUCHAR pszEquipmentParameters)
{
	m_equipmentParameters = (PCSTR) pszEquipmentParameters;

	if(Interface::global().parameters[ Interface::ParamIeEqPSTN ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.isSet())
		bPSTN = TRUE;

	if(!Interface::global().parameters[ Interface::ParamIeEqUser ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.getValue(strUserName))
		return false;
	
	if(strUserName.size() > 8)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setEquipmentParameters username:\"%s\" > 8") % strUserName;
		return false;
	}

	if(!Interface::global().parameters[ Interface::ParamIeEqPwd ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.getValue(nPassword))
		return false;



	return true;
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::processEvent(const EventEndFunction & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTCommDownloadAlerts & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTCommDownloadDB2MSec & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventTCommReadMultipleAlerts & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}


void Equipment::traceTboxINFO()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nTboxINFO for [%s]:\n \
		type=%s\n \
		nAddress=%d\n \
		nSubAddress=%d\n \
		szStationName=%s\n \
		SoftwareVersion=%d\n \
		nHardwareVersion=%d\n \
		nBuildNumber=%d\n \
		szProductName=%s\n \
		szSerialNumber=%s\n \
		szProgrammerName=%s\n \
		nProgramVersion=%d\n \
		wLoaderVersion=%d\n \
		wLoaderBuildNumber=%d\n \
		wHardwareModifications=%d\n \
		wHardwareOptionsMask=%d\n \
		wProgramCycle=%d\n \
		nCurrentCommPort=%d\n \
		nMmcCardInfo=%d\n \
		nEvaluationMode=%d\n \
		nRunningMode=%d\n \
		")% id
		% TypeOfRtuToText((INT)TboxINFO.nType)
		% (USHORT) TboxINFO.nAddress
		% (USHORT) TboxINFO.nSubAddress
		% TboxINFO.szStationName
		% (USHORT) TboxINFO.nSoftwareVersion
		% (USHORT) TboxINFO.nHardwareVersion
		% (USHORT) TboxINFO.nBuildNumber
		% TboxINFO.szProductName
		% TboxINFO.szSerialNumber
		% TboxINFO.szProgrammerName
		% (USHORT) TboxINFO.nProgramVersion
		% (USHORT) TboxINFO.wLoaderVersion
		% (USHORT) TboxINFO.wLoaderBuildNumber
		% (USHORT) TboxINFO.wHardwareModifications
		% (USHORT) TboxINFO.wHardwareOptionsMask
		% (USHORT) TboxINFO.wProgramCycle
		% (USHORT) TboxINFO.nCurrentCommPort
		% (USHORT) TboxINFO.nMmcCardInfo
		% (USHORT) TboxINFO.nEvaluationMode
		% (BOOL) TboxINFO.nRunningMode;

}

} }

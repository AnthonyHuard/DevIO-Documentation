//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventTimerInterface.h"

using namespace std;

namespace DevIO { namespace IESMS {

std::string UpperCase(std::string instring)
{
	std::string::iterator it;
	for ( it = instring.begin();it!=instring.end();it++)
	{
		*it = toupper( *it );
	}
	return instring;
}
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
	:id(aId),
	m_connected(false),
	m_wantToStop(false),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() ),
	m_address(aId.equipmentAddress),
	m_numberDigitalChannel(0),
	m_numberAnalogChannel(0)
{
	m_timerBegining.setCallBack(this, &Equipment::timerBegining);
	m_timerWaitSms.setCallBack(this, &Equipment::timerWaitSms);
	m_timerResetCounter.setCallBack(this, &Equipment::timerResetCounter);
}

Equipment::Equipment(const EquipmentId & aId, string separateur, string finTrame, bool checkSum, 
						 string adrEntete, string requeteEmise, string requeteEnAttente)					
	:id(aId),
	m_connected(false),
	m_wantToStop(false),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() ),
	m_address(aId.equipmentAddress),
	m_numberDigitalChannel(0),
	m_numberAnalogChannel(0)
{
	m_timerBegining.setCallBack(this, &Equipment::timerBegining);
	m_timerWaitSms.setCallBack(this, &Equipment::timerWaitSms);
	m_timerResetCounter.setCallBack(this, &Equipment::timerResetCounter);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	m_timer.stop();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

void Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_goodParameterXilog = false;
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	Interface::global().parameters[ Interface::ParamEqType ].in( m_equipmentParameters.c_str() ).getValue( m_typeEquipXilog );

	std::string typeEquip = UpperCase(m_typeEquipXilog);

	if( typeEquip == EQU_XILOG_1F )
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 0;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_1P)
	{
		m_numberDigitalChannel = 0;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_2)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_2I)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 1;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_3I)
	{
		m_numberDigitalChannel = 2;
		m_numberAnalogChannel = 2;
		m_goodParameterXilog = true;
	}
	else if(typeEquip == EQU_XILOG_9)
	{
		m_numberDigitalChannel = 4;
		m_numberAnalogChannel = 7;
		m_goodParameterXilog = true;
	}
	
}
bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timer.stop();
	m_connected = connected;
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	m_wantToStop = true;
}


bool Equipment::isRunning()
{
	return (m_timer.isRunning() || m_timerBegining.isRunning() || m_timerWaitSms.isRunning() || m_timerResetCounter.isRunning() );
}


void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	return;	
}


void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	return;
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

void Equipment::setEquipmentAdress( PUCHAR  pszAddress )
{
	m_address = (PCSTR)pszAddress;
}

const std::string & Equipment::equipmentCallAddress() const
{
	return m_equipmentCallAddress;
}

bool Equipment::setEquipmentCallAddress(PUCHAR pszEquipmentCallAddress)
{
	m_equipmentCallAddress = (PCSTR) pszEquipmentCallAddress;

	return true;
}


void Equipment::processEvent(const EventChannel & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timerBegining ) && !event.isGeneratedBy( m_timerWaitSms ) && !event.isGeneratedBy( m_timerResetCounter )) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

//***********************************************************
void Equipment::timerBegining(const DevIOTimerEvent & event)
{
	return;
}

void Equipment::startTimerBegininig(unsigned long delay)
{
	return;
}
//******
void Equipment::timerWaitSms(const DevIOTimerEvent & event)
{
	return;
}

void Equipment::startTimerWaitSms(unsigned long delay)
{
	return;
}
//********
void Equipment::timerResetCounter(const DevIOTimerEvent & event)
{
	return;
}

void Equipment::startTimerResetCounter(unsigned long delay)
{
	return;
}
//*****
void Equipment::stopTimer()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop All Timers in Equipment(%s)")	% id;

	m_timerBegining.stop();
	m_timerWaitSms.stop();
	m_timerResetCounter.stop();
}
//***************


} }

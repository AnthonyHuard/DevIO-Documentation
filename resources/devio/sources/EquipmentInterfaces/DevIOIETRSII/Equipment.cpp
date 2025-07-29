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
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventRetry.h"
#include "ActionIdent.h"
#include "DevIOKitScrambleText.h"

using namespace std;

namespace DevIO { namespace TrsIIIE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
bool processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return false;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return true;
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

	equipment.keepAlive(true);
	return true;
}

Equipment::Equipment(const EquipmentId & aId)
	:id(aId),
	newId("","",""),
	m_nombreTrace(0),
	m_addressInfoMax(1),
	m_addressInfoMin(0),
	m_separateur("TAB"),
	m_finTrame("ETX"),
	m_checkSum(true),
	m_setTime(true),
	m_nbrRessource(10), //Initialisation nombre de ressources demandées
	m_nbrNextTrace(10),
	m_connected(false),
	m_wantToStop(false),
	m_testStop(false),
	m_trame(""),
	m_retry(0),
	m_directionNumber( Interface::global().defaultDirectionNumber() ),
	m_AckJ(Interface::global().defaultAckJ()),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() ),
	m_ulControlFlag(0),
	m_keepAliveCounter(0),
	m_bAlarmHistoryBool(false)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Constructor1 called")
		% id;
	m_timer.setCallBack(this, &Equipment::timerTimeout);
	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
}

Equipment::Equipment(const EquipmentId & aId, string separateur, string finTrame, bool checkSum, 
						  string requeteEmise, string requeteEnAttente)					
	:id(aId),
	newId("", "", ""),
	m_separateur(separateur),
	m_finTrame(finTrame),
	m_checkSum(checkSum),
	m_requeteEmise(requeteEmise),
	m_requeteEnAttente(requeteEnAttente),
	m_connected(false),
	m_wantToStop(false),
	m_testStop(false),
	m_retry(0),
	m_directionNumber( Interface::global().defaultDirectionNumber() ),
	m_AckJ(Interface::global().defaultAckJ()),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() ),
	m_ulControlFlag(0),
	m_bAlarmHistoryBool(false)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Constructor2 called")
		% id;
	m_timer.setCallBack(this, &Equipment::timerTimeout);
	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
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

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timerConnect.stop();
	m_connected = connected;
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
	m_wantToStop = true;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timer.start(delay);
}

bool Equipment::isRunning()
{
	return m_timer.isRunning();
}

void Equipment::stopTimer()
{
	m_timer.stop();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event, EventTimerEquipment::TO_RESPONSE ) );	
}

bool Equipment::retry()
{
	if( ++m_retry >= m_retryNumberMax )
	{
		m_retry = 0;
		return false;
	}
	return true;
}


void Equipment::retry( const EventChannel & event )
{
	Interface::global().eventManager.pushEvent( new EventRetry( id, EventRetry::TO_MAX_RETRY ) );
}

void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event, EventTimerEquipment::TO_CONNECT ) );
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	action->keepAlive();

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

void Equipment::updateEquipmentAddress(const std::string &address)
{
	const_cast<EquipmentId&>(id).equipmentAddress = address;
}

void Equipment::renameTo(const EquipmentId& id)
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	updateEquipmentAddress(id.equipmentAddress);
	newId = EquipmentId();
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

bool Equipment::setEquipmentParameters(PUCHAR pszEquipmentParameters, PUCHAR pszEquipmentPassword)
{
	m_equipmentParameters = (PCSTR) pszEquipmentParameters;

	Interface::global().parameters[ Interface::ParamSepar ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.getValue(m_separateur);


	Interface::global().parameters[ Interface::ParamFinTrame ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.getValue(m_finTrame);

	m_checkSum = Interface::global().parameters[ Interface::ParamCheckSum ]
		.in( (PCSTR) m_equipmentParameters.c_str() )
		.isSet();

	if(Interface::global().parameters[ Interface::ParamDirection ].in( (PCSTR) m_equipmentParameters.c_str() ).isSet())
		Interface::global().parameters[ Interface::ParamDirection ]
			.in( (PCSTR) m_equipmentParameters.c_str() )
			.getValue(m_directionNumber);

	if (Interface::global().parameters[Interface::ParamAckJ].in((PCSTR)m_equipmentParameters.c_str()).isSet())
		Interface::global().parameters[Interface::ParamAckJ]
		.in((PCSTR)m_equipmentParameters.c_str())
		.getValue(m_AckJ);

	Interface::global().parameters[ Interface::ParamTypeEquip ]
			.in( (PCSTR) m_equipmentParameters.c_str() )
			.getValue(m_typeEquip);

	if (pszEquipmentPassword[0] != '\0')
	{
		char pwd[256];
		if (DevIOKitUnscrambleText64((PSZ)pszEquipmentPassword, pwd, 256) == DEVIO_OK)
			m_code = pwd;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password Error");
	}

	m_setTime = Interface::global().parameters[ Interface::ParamTime ] // ""-STIME""
			.in( (PCSTR) m_equipmentParameters.c_str() )
			.isSet();

	m_fastConnect = Interface::global().parameters[ Interface::ParamConnect ] // "" -FASTC""
			.in( (PCSTR) m_equipmentParameters.c_str() )
			.isSet();

	m_bAlarmHistoryBool = Interface::global().parameters[ Interface::ParamAlarmHistoryBool ] // "" -AHB""
			.in( (PCSTR) m_equipmentParameters.c_str() )
			.isSet();

	short nbTraces = 0;
	Interface::global().parameters[Interface::ParamEqNbrTraces]
		.in((PCSTR)m_equipmentParameters.c_str())
		.getValue(nbTraces);

	setMaxAddress(nbTraces);

	if(m_typeEquip == EQU_EASY)
	{
		USHORT usMaxR;
		Interface::global().parameters[Interface::ParamMaxR]
			.in((PCSTR)m_equipmentParameters.c_str())
			.getValue(usMaxR);
		if (usMaxR > 1)
			m_addressInfoMax = usMaxR - 1;

		Interface::global().parameters[Interface::ParamMaxT]
			.in((PCSTR)m_equipmentParameters.c_str())
			.getValue(m_nombreTrace);
	}
	
	int etx=0x03,cr=0x0D,lf=0x0A;
	std::string sEtx, sCr, sLf;
	sEtx=etx; sCr=cr; sLf=lf;
	std::string sCrLf = sCr; sCrLf += sLf;
	m_finTrameEqu = m_finTrame == "ETX" ? sEtx : sCrLf;

	return true;
}

void Equipment::processEvent(const EventChannel & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timer ) && !event.isGeneratedBy( m_timerConnect ) ) return;

	if (!processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction ))
		keepAlive(false);
}

void Equipment::processEvent(const EventRetry & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

string Equipment::getSeparateur() const
{
	int sep;
	string strSep;
	if(m_separateur == "ESP")
		return strSep=sep=0x20;
	else//TAB
		return strSep=sep=0x09;
}

bool Equipment::isCheckSum() const
{
	if(m_checkSum && m_separateur != "ESP") //=TAB
		return true;
	else
		return false;
}

string Equipment::getFinTrame()const
{
	int finT;
	string strFinT;
	if(m_finTrame == "ETX")
		return strFinT=finT=0x03;
	else //CR
		return strFinT=finT=0x0D;
}

string Equipment::getFinTrameEqu()const
{
	return m_finTrameEqu;
}
std::string Equipment::printTrame(std::string &trame)
{
	std::ostringstream oss;

	for ( std::string::iterator it=trame.begin(); it!=trame.end(); ++it)
	{
		if((*it) < 32  )
		{
			oss << "<" << std::setw( 2 ) << std::setfill( '0' ) << std::hex<< static_cast<int>(*it) << ">";
		}
		else
		{
			oss << (*it);
		}
	}
	return oss.str();
}

void Equipment::keepAlive(bool start)
{
	if (!start)
	{
		startAction(new ActionIdent(*this, false));
		return;
	}

	if (m_actions.empty()
		&& Interface::global().keepAlivePeriod() != 0
		&& (Interface::global().keepAliveMax() == 0 || m_keepAliveCounter < Interface::global().keepAliveMax()))
		startTimer(1000 * Interface::global().keepAlivePeriod());
}

} }

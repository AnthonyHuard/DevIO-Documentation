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
   #pragma warning( disable : 4786 4275 4251)
#endif

//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOIELISAHEvents.h"
#include "DevIOIELISAHAction.h"
#include "DevIOCreateThread.h"
#include "DevIOIELISAHEquipment.h"
#include "DevIOIELISAHInterface.h"

#include <time.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>


//-----------------------------------------------------------------------------
// class DevIOIELISAHEquipmentId
//-----------------------------------------------------------------------------
DevIOIELISAHEquipmentId::DevIOIELISAHEquipmentId(
	PUCHAR pszEquipmentAddress,
	PUCHAR pszParameters,
	PUCHAR pszEquipmentCallAddress
	)
	: m_szEquipmentAddress((PCSTR) pszEquipmentAddress)
	, m_szEquipmentParameters((PCSTR) pszParameters)
	, m_szEquipmentCallAddress((PCSTR) pszEquipmentCallAddress)
{
}

DevIOIELISAHEquipmentId::~DevIOIELISAHEquipmentId()
{
}

bool DevIOIELISAHEquipmentId::operator<(const DevIOIELISAHEquipmentId & rhs) const
{
	int compare = m_szEquipmentAddress.compare( rhs.m_szEquipmentAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = m_szEquipmentParameters.compare( rhs.m_szEquipmentParameters );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = m_szEquipmentCallAddress.compare( rhs.m_szEquipmentCallAddress );
	if ( compare < 0 ) return true;
	return false;
}


//-----------------------------------------------------------------------------
// class DevIOIELISAHEquipment
//-----------------------------------------------------------------------------

DevIOIELISAHEquipment::DevIOIELISAHEquipment(const DevIOIELISAHEquipmentId & aId)
	: id(aId)
	, m_connected(FALSE)
	, m_stopping(FALSE)
	, m_timeout(~0)
	,m_timerAlloc(FALSE)
{
}

DevIOIELISAHEquipment::~DevIOIELISAHEquipment()
{
}

BOOL DevIOIELISAHEquipment::mustBeDeleted() const
{
	return !m_connected && m_actionQueue.empty();
}

VOID DevIOIELISAHEquipment::destroyActions( BOOL all, USHORT state )
{
	while ( !m_actionQueue.empty() )
	{
		DevIOIELISAHAction * pAction = m_actionQueue.front();
		pAction->clean( *this, state );
		m_actionQueue.pop();
		delete pAction;
		if( !all)
			return;
	}
}

VOID DevIOIELISAHEquipment::startAction( DevIOIELISAHAction * pAction )
{
	// Empiler l'action
	m_actionQueue.push(pAction);
	if ( m_actionQueue.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

VOID DevIOIELISAHEquipment::startNextAction()
{
	while ( !m_actionQueue.empty() )
	{
		DevIOIELISAHAction * pAction = m_actionQueue.front();
		pAction->start( *this );

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		// L'action est terminée. Dépiler l'action, et commencer l'action suivante
		m_actionQueue.pop();
		delete pAction;
	}
}

VOID DevIOIELISAHEquipment::processEvent(DevIOIELISAHEventHwnd & event)
{
	if( m_actionQueue.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIELISAHAction * pAction = m_actionQueue.front();
	pAction->processEvent( *this, event );

	if( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIELISAHEquipment::processEvent()
{
	if( m_actionQueue.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for equipment");
		return;
	}

	DevIOIELISAHAction * pAction = m_actionQueue.front();
	pAction->processEvent( *this );

	if( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

VOID DevIOIELISAHEquipment::connected(BOOL isConnected)
{
	m_connected = isConnected;
}

BOOL DevIOIELISAHEquipment::connected() const
{
	return m_connected;
}

BOOL DevIOIELISAHEquipment::stopping() const
{
	return m_stopping;
}

VOID DevIOIELISAHEquipment::quit()
{
	m_stopping = TRUE;
}

const std::string & DevIOIELISAHEquipment::equipmentAddress() const
{
	return id.m_szEquipmentAddress;
}

const std::string & DevIOIELISAHEquipment::equipmentCallAddress() const
{
	return id.m_szEquipmentCallAddress;
}

short DevIOIELISAHEquipment::testPort( )
{
	return IsPortCommFree( m_port );
}

VOID DevIOIELISAHEquipment::setParam( const std::vector <std::string> & vec )
{
	
	std::vector<std::string>::const_iterator it;
	USHORT i;
	for(i=0,it=vec.begin(); it != vec.end(); ++it,++i)
	{
		switch(i)
		{
		case e_TmpCession:
			m_delay=strtol(it->c_str(),NULL,0);
			break;
		case e_NomFic:
			m_nomFic=*it;
			break;
		case e_Tel:
			m_numTel=*it;
			break;
		case e_Code1:
			m_codeAcces=*it;
			break;
		case e_Code2:
			m_codeTrans=*it;
			break;
		case e_Port:
			m_port=strtol(it->c_str(),NULL,0);
			break;
		case e_Vitesse:
			m_vitesse=strtol(it->c_str(),NULL,0);
			break;
		case e_Parite:
			m_parite=strtol(it->c_str(),NULL,0);
			break;
		case e_Bit:
			m_nbBits=strtol(it->c_str(),NULL,0);
			break;
		case e_Stop:
			m_nbStops=strtol(it->c_str(),NULL,0);
			break;
		default:
			break;			
		}
	}
}

VOID DevIOIELISAHEquipment::setHwnd(const HWND & hwnd)
{
	m_hwnd=hwnd;
}
std::string DevIOIELISAHEquipment::getNomFic()
{
	return m_nomFic;
}
std::string DevIOIELISAHEquipment::getTel()
{
	return m_numTel;
}
USHORT DevIOIELISAHEquipment::getPort()
{
	return m_port;
}
USHORT DevIOIELISAHEquipment::getVitesse()
{
	return m_vitesse;
}
USHORT DevIOIELISAHEquipment::getParite()
{
	return m_parite;
}
USHORT DevIOIELISAHEquipment::getBit()
{
	return m_nbBits;
}
USHORT DevIOIELISAHEquipment::getStop()
{
	return m_nbStops;
}
HWND DevIOIELISAHEquipment::getHwnd()
{
	return m_hwnd;
}
std::string DevIOIELISAHEquipment::getCodeAcces()
{
	return m_codeAcces;
}
std::string DevIOIELISAHEquipment::getCodeTrans()
{
	return m_codeTrans;
}

VOID DevIOIELISAHEquipment::collecte(const USHORT &typeCollecte, const std::string &eqAdr, char *IEContext, char *paramHisto)
{
std::string dateD, dateF, str;
	
	if( strlen(IEContext) != 0 )
	{
		dateD=IEContext;
		dateD.replace(dateD.find_first_of('|'),1," ");
	}
	else if( strlen(paramHisto) != 0 )
	{
		dateD=paramHisto;
		dateD.replace(dateD.find_first_of('|'),1," ");
	}
	else
		dateD = "1970-01-01 00:00:00";

	dateF = CTime::GetCurrentTime().Format("%Y-%m-%d %H:%M:%S");

	CollecterStation( atoi( eqAdr.c_str() ),//type station
					 typeCollecte,			//nature de la demande 1: fichier glissant 2: collecte de l'instantané
					 getNomFic().c_str(),	// nom du fichier
					 "PLQ2000",				// mnémo station
					 getTel().c_str(),		//tel
					 getCodeAcces().c_str(),//code accès
					 getVitesse(),			//vitesse
					 getParite(),			//parité
					 getBit(),				//bit
					 getStop(),				//stop
					 getCodeTrans().c_str(),//mode trans. mdp pql

					 dateD.c_str(),			//date début et fin pour fichier glissant. forme: %Y-%m-%d %H:%M:%S
					 dateF.c_str(),

					 getPort(),				//port
					 (long)getHwnd() );		//handle fenêtre

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n collecte  %i : %i : %s : %s : %i : %i : %i : %i : %s : %s : %s : %i : %i",atoi( eqAdr.c_str()), typeCollecte, getNomFic().c_str(),
																		getCodeAcces().c_str(), getVitesse(), getParite(), getBit(), getStop(),
																		getCodeTrans().c_str(), dateD.c_str(), dateF.c_str(), getPort(), (long)getHwnd());
}

INT DevIOIELISAHEquipment::createWin()
{
	//Thread d'attente message
	m_event=CreateEvent(NULL, 0, 0, NULL);

	m_hwndThread.start(this, &DevIOIELISAHEquipment::eventHwnd);

	WaitForSingleObject(m_event, INFINITE);

	if( m_hwnd == NULL )
		return FALSE;
	else
		return TRUE;
}

INT DevIOIELISAHEquipment::eventHwnd(void*)
{
BOOL bRet;
MSG msg;

	m_hwnd=CreateWindow(
		  TEXT(WNDCLASSENAME),
		  TEXT(""),
		  WS_DISABLED,
		  0,0,0,0,
		  (HWND)NULL,
		  (HMENU)NULL,
		  DevIOIELISAHInterface::global().getHinstance(),
		  (LPVOID)NULL);

	if( m_hwnd == NULL )
	{
		//DevIOScreenMsg( DEVIO_SCR_RED, "\n Error CreateWindow : %s", TEXT(WNDCLASSENAME));
		SetEvent(m_event);
		return FALSE;
	}

	SetEvent(m_event);			

	while( (bRet = GetMessage( &msg, m_hwnd, 0, 0 )) != 0)
	{
		if (bRet == -1)
		{
			//
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Ret -1 GetMessage ! %i", m_hwnd);
			return 1;
		}
		else
		{
			TranslateMessage(&msg); 
			DispatchMessage(&msg); 
		}
	}
return 1;
}

VOID DevIOIELISAHEquipment::waitThread()
{
	m_hwndThread.wait();
}

USHORT DevIOIELISAHEquipment::getTimerId()
{
	return m_timerId;
}

BOOL DevIOIELISAHEquipment::getTimerAlloc()
{
	return m_timerAlloc;
}

VOID DevIOIELISAHEquipment::timerHandler( USHORT usTimerIndex )
{
	destroyActions( false, DEVIO_TIMEOUT_SESSION );

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nTimeout. Id : %u", usTimerIndex );
}

VOID DevIOIELISAHEquipment::timerHandler( USHORT usTimerIndex, PVOID pvCtxtTimer )
{
	static_cast<DevIOIELISAHEquipment *>( pvCtxtTimer )->timerHandler( usTimerIndex );
}

VOID DevIOIELISAHEquipment::timerStart( )
{
	if( !m_timerAlloc )
	{
		USHORT err = DevIOTimerAlloc( &DevIOIELISAHEquipment::timerHandler, &m_timerId, 0, this );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nAlloc timer %u ", err );
		m_timerAlloc = TRUE;
	}
	if( m_delay > 0 )
	{
		USHORT err = DevIOTimerStart( m_timerId, FALSE, m_delay*1000 );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nStart timer. id : %u. delay : %u. err : %u ",m_timerId, m_delay*1000, err );
	}
	else 
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n timer not started. id : %u. delay : %u ",m_timerId, m_delay );
}

VOID DevIOIELISAHEquipment::timerStop()
{
	USHORT err = DevIOTimerStop( m_timerId );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nStop timer. id : %u. err : %u ",m_timerId, err );
}
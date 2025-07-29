//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventProcessFileSetitec.h"
#include "EventProcessFileLuebbering.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <DevIOKitScrambleText.h>

#include <boost/format.hpp>

#include <fstream>

namespace DevIO { namespace EDUIE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & evnt, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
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
		Action::Result result = m_actions.front()->processEventBySubAction( evnt );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}


	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_renamed( false )
	, m_timer( 0 )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_inactivityCounter( 0 )
	, m_inactivityEnabled( false )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;

	m_periodicTimer = new DevIOTimer(this, &Equipment::onPeriodicTimer);
	m_periodicTimer->start(1000UL, true);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	if ( m_timer )
		delete m_timer;

	if ( m_periodicTimer )
		delete m_periodicTimer;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;

	if ( m_connected )
		startInactivityTimer();
	else
		stopInactivityTimer();
}

void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_timeOut;
/*
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Waiting %d ms")
		% id
		% delay;
*/
	if ( !m_timer )
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
	startInactivityTimer();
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

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		/* Interface::global().checkCallAddress() ? (PSZ)id.channelInterface.c_str() : */ "",
		/* Interface::global().checkCallAddress() ? (PSZ)id.channelAddress.c_str() : */ "",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !m_timer || !evnt.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processUnsollicitedEvent(const std::string &response)
{
	startInactivityTimer();


	size_t pos = response.find("]");
	if (pos != std::string::npos && response.length() > pos + 1)
	{
		std::string frame = response.substr(pos + 1);
		processUnsollicitedEvent(frame);
	}
}

void Equipment::sendUnsollicitedData(size_t descNo, USHORT devioType, const std::string& parameter, const std::string& formattedString)
{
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
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::timerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, evnt ) );
}

void Equipment::processEvent(const EventTimerEquipmentPeriodic & evnt)
{

	std::string sharedDir = m_path;
	std::string::size_type p;
	if ((p = sharedDir.find('\\')) != std::string::npos)
		sharedDir.erase(p);
	std::string sharedPath = (boost::format("\\\\%1s\\%2s") % id.equipmentAddress % sharedDir).str();

	std::string filter = (boost::format("\\\\%1s\\%2s\\*.xls") % id.equipmentAddress % m_path).str();

	LogInfo logInfoMain = m_loginfo;
	logInfoMain.sharedDirectory = sharedPath;

	bool logBackup = false;
	std::string sharedPathBak;
	LogInfo logInfoBackup = m_loginfo;
	if (!m_backupPath.empty() && m_backupPath.find(':') == std::string::npos)
	{
		std::string sharedDirBak = m_backupPath;
		if ((p = sharedDirBak.find('\\')) != std::string::npos)
			sharedDirBak.erase(p);
		logBackup = sharedDir != sharedDirBak;
		if (logBackup)
		{
			sharedPathBak = (boost::format("\\\\%1s\\%2s") % id.equipmentAddress % sharedDirBak).str();
			logInfoBackup.sharedDirectory = sharedPathBak;
		}
	}

	bool ok = true;
	Login loginMain(id.equipmentAddress, logInfoMain);
	Login loginBackup(id.equipmentAddress, logInfoBackup);
	try {
		loginMain.connect(m_session, Login::ForceNewLogin);
		if (logBackup)
			loginBackup.connect(m_sessionBackup, Login::ForceNewLogin);
	}
	catch (ServNT::Error& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::connect: connect error : %s")
			% e;
		ok = false;
		unsollicitedDisconnect();
		return;
	}

	WIN32_FIND_DATA findData;
	HANDLE hDir = FindFirstFile(filter.c_str(), &findData);
	BOOL again = hDir != INVALID_HANDLE_VALUE;
	while (again)
	{
		std::string fileName = (boost::format("\\\\%1s\\%2s\\%3s") % id.equipmentAddress % m_path % findData.cFileName).str();
		bool backup = false;

		if (!m_backupPath.empty())
		{
			std::string fileNameBackup;
			if (m_backupPath.find(':') == std::string::npos)
				fileNameBackup = (boost::format("\\\\%1s\\%2s\\%3s") % id.equipmentAddress % m_backupPath % findData.cFileName).str();
			else
			{
				CreateDirectory((m_backupPath + "\\" + id.equipmentAddress).c_str(), nullptr);
				fileNameBackup = m_backupPath + "\\" + id.equipmentAddress + "\\" + findData.cFileName;
			}
			DeleteFile(fileNameBackup.c_str());
			if (MoveFile(fileName.c_str(), fileNameBackup.c_str()) == FALSE)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unable to move file to backup : %s => %s")
					% fileName % fileNameBackup;
				ok = false;
				unsollicitedDisconnect();
				return;
			}
			fileName = fileNameBackup;
			backup = true;
		}

		char buffer[FILENAME_MAX];
		std::string tempName = std::tmpnam(buffer);
		CopyFile(fileName.c_str(), tempName.c_str(), FALSE);

		auto evt = EventProcessFile::create(m_fileType, id, fileName, tempName, backup);
		if (evt != nullptr)
			Interface::global().eventManager.pushEvent(evt);
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Invalid file type (%s)") % id % m_fileType;

		again = FindNextFile(hDir, &findData);
	}
	FindClose(hDir);

	if (ok)
	{
//		ok = (CopyFile(job->source.c_str(), job->destination.c_str(), FALSE) != 0);
		//if (!ok)
		//	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n CopyFile(%s, %s) error : %s (%s)")
		//	% job->source.c_str()
		//	% job->destination.c_str()
		//	% errorCodeToText(GetLastError())
		//	% GetLastError();
	}
}

std::string Equipment::errorCodeToText(unsigned long aErrorCode)
{
	class FormatMessageBuffer
	{
	public:
		FormatMessageBuffer() : buffer(0) {}
		~FormatMessageBuffer() { if (buffer) LocalFree(buffer); }
		LPVOID & get() { return buffer; }
	private:
		LPVOID buffer;
	};

	FormatMessageBuffer buffer;

	if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_FROM_SYSTEM,
		0,
		aErrorCode,
		0,
		reinterpret_cast<LPTSTR>(&buffer.get()),
		0,
		0) == 0)
	{
		// Message d'erreur introuvable
		return "";
	}
	else
	{
		// Message d'erreur obtenu
		std::string msg = static_cast<LPTSTR>(buffer.get());
		while (msg.length() > 0 && (msg[msg.length() - 1] == '\n' || msg[msg.length() - 1] == '\r'))
			msg.erase(msg.length() - 1);
		return msg;
	}
}

void Equipment::onPeriodicTimer(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentPeriodic( id, evnt )
		);
}

void Equipment::startInactivityTimer()
{
	m_inactivityEnabled = true;
	m_inactivityCounter = 0;
}

void Equipment::stopInactivityTimer()
{
	m_inactivityEnabled = false;
	m_inactivityCounter = 0;
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;

	Interface::global().parameters[Interface::ParamEqPath].in(equipParameters.c_str()).getValue(m_path);
	Interface::global().parameters[Interface::ParamEqBackupPath].in(equipParameters.c_str()).getValue(m_backupPath);
	Interface::global().parameters[Interface::ParamEqFileType].in(equipParameters.c_str()).getValue(m_fileType);

	std::string userDomainName;
	Interface::global().parameters[Interface::ParamEqUser].in(equipParameters.c_str()).getValue(userDomainName);
	size_t pos;
	if ((pos = userDomainName.find('\\')) != std::string::npos)
	{
		m_loginfo.userName = userDomainName.substr(pos + 1);
		m_loginfo.domain = userDomainName.substr(0, pos);
	}
	else
	{
		m_loginfo.userName = userDomainName;
		m_loginfo.domain = "";
	}
	//*** Login params userName & pwd
	m_loginfo.loginDefault = m_loginfo.userName.length() == 0;
	Interface::global().parameters[Interface::ParamEqPassword].in(equipParameters.c_str()).getValue(m_loginfo.passwordBase64);

#ifdef _DEBUG

	char pwd[256];
	USHORT rc = DevIOKitUnscrambleText64(m_loginfo.passwordBase64.c_str(), pwd, 256);
	// Pas d'exception: le mot de passe est crypté

	if (rc != DEVIO_OK)
	{
		// Exception: crypter le password de test
		char pwd[256];
		rc = DevIOKitScrambleText64(m_loginfo.passwordBase64.c_str(), pwd, 256);
		if (rc == DEVIO_OK)
			m_loginfo.passwordBase64 = pwd;
	}

#endif

	return true;
}

} }

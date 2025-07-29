//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4005 4275 4786 4503 4251 4250 )
#endif

#include "SiaServer.h"
#include "ActionSend.h"
#include "EventSend.h"

namespace DevIO { namespace SiaServer {

ActionSend::ActionSend(const std::string& frame, FrameInfo& frameInfo)
	: Action()
	, m_frame(frame)
	, m_retry(0)
	, m_frameInfo(frameInfo)
{
}

Action::Result ActionSend::start()
{
	if(SiaServer::global().backupFrameCounter() == 0)
		SiaServer::global().sendFrame(m_frame);
	else
		SiaServer::global().sendFrameToBackup(m_frame);
	
	SiaServer::global().startTimer();
	return StillActive;
}

Action::Result ActionSend::processEvent(const EventAcknowledgement & evt)
{
	// Message d'acquittement - ACK (<LF><CRC><0LLL><"ACK"><seq><Rrcvr><Lpref><#acct>[]<CR>)
	// Message d'acquittement - Pas supporté / pas connu (<LF><CRC><0LLL><"DUH"><seq><Rrcvr><Lpref><#acct>[]<CR>)
	// Message d'acquittement - RTN (<LF><CRC><0LLL><"RTN"><seq><Rrcvr><Lpref><#acct>[…data…] <CR>)
	// Message d'acquittement - PAS OK (<LF><CRC><0LLL><"NAK"><0000><R0><L0>[]<CR>)
	std::string frame = evt.frame();
	sockaddr_in from = evt.sockaddr();

	char address[INET_ADDRSTRLEN];	
	inet_ntop(AF_INET, &(from.sin_addr), address, INET_ADDRSTRLEN);
	SiaServer::global().logMessage((boost::format("ActionSend: ACK message from [%1%:%2%] %3%")
		% address
		% ntohs(from.sin_port)
		% SiaServer::global().siaReplace(frame)).str());
	return checkACK(frame, evt.fromBackup());
}

Action::Result ActionSend::processEvent(const EventTimer & evt)
{
	SiaServer::global().logMessage((boost::format("ActionSend: no ACK message received")).str());

	if (SiaServer::global().backupAddress().empty())
		return Failed;

	++m_retry;
	if (SiaServer::global().maxRetry() < m_retry)
	{
		SiaServer::global().resetBackupFrameCounter();
		return Failed;
	}
		
	// resend frame to backup server
	SiaServer::global().sendFrameToBackup(m_frame);

	SiaServer::global().startTimer();
	return StillActive;
}

Action::Result ActionSend::checkACK(const std::string& ackFrame, bool fromBackup)
{
	// vérification des informations transmises dans la trame d'acquittement
	const boost::regex ack("\n([0-9A-F]{4})([0-9A-F]{4})(\"([A-Z]{3})\"([0-9]{4})[R]?(.*)?[L](.*)[#](.*)\\[(.*)?\\](.*)?)\r");
	boost::smatch match;
	if (!boost::regex_search(ackFrame, match, ack))
	{
		SiaServer::global().logMessage((boost::format("ActionSend: ACK message format is not correct")).str());
		SiaServer::global().stopTimer();
		return Failed;
	}

	// vérification de la valeur du crc
	if (!ckeckCRC(match.str(1), match.str(3)))
	{
		SiaServer::global().stopTimer();
		return Failed;
	}

	// Le numéro de séquence 0000 est réservé aux tests de liaison et aux réponses NAK.
	// Absence de réception d'un ACK ou d'un incapacité à recevoir correctement les données dans un réponse à une demande.
	std::string id = match.str(4);
	if (_stricmp(id.c_str(),"NAK") == 0)
	{
		// resend frame
		if (SiaServer::global().backupFrameCounter() == 0)
			SiaServer::global().sendFrame(m_frame);
		else
			SiaServer::global().sendFrameToBackup(m_frame);

		SiaServer::global().restartTimer();
		return StillActive;
	}

	// vérification du numéro de séquence
	std::string sequence = match.str(5);
	if (_stricmp(sequence.c_str(), m_frameInfo.sequence.c_str()) != 0)
	{
		SiaServer::global().logMessage((boost::format("ActionSend: ACK Sequence Number not compatible(%1%<>%2%)")
			% m_frameInfo.sequence
			% sequence).str());
		SiaServer::global().stopTimer();
		return Failed;
	}

	// vérification de l'identifiant du récepteur
	std::string receiver = match.str(6);
	if (_stricmp(receiver.c_str(), m_frameInfo.receiver.c_str()) != 0)
	{
		SiaServer::global().logMessage((boost::format("ActionSend: ACK Receiver Number not compatible(%1%<>%2%)")
			% m_frameInfo.receiver
			% receiver).str());
		SiaServer::global().stopTimer();
		return Failed;
	}

	// vérification du préfixe
	std::string pref = match.str(7);
	if (_stricmp(pref.c_str(), m_frameInfo.pref.c_str()) != 0)
	{
		SiaServer::global().logMessage((boost::format("ActionSend: ACK Account Prefix not compatible(%1%<>%2%)")
			% m_frameInfo.pref
			% pref).str());
		SiaServer::global().stopTimer();
		return Failed;
	}

	// vérification de l'identifiant du transmetteur
	std::string acct = match.str(8);
	if (_stricmp(acct.c_str(), m_frameInfo.acct.c_str()) != 0)
	{
		SiaServer::global().logMessage((boost::format("ActionSend: ACK Account Number not compatible(%1%<>%2%)")
			% m_frameInfo.acct
			% acct).str());
		SiaServer::global().stopTimer();
		return Failed;
	}

	if (fromBackup)
		SiaServer::global().incrementBackupFrameCounter();

	SiaServer::global().stopTimer();
	return Completed;
}

bool ActionSend::ckeckCRC(const std::string& crc, const std::string& frame_crc)
{
	std::stringstream crc16;
	crc16 << std::hex << std::setfill('0') << std::setw(4) << std::uppercase << SiaServer::global().crc16(frame_crc);
	if (_stricmp(crc16.str().c_str(), crc.c_str()) == 0)
		return true;

	SiaServer::global().logMessage((boost::format("ActionSend: ACK CRC value incorrect")).str());
	return false;
}
}}
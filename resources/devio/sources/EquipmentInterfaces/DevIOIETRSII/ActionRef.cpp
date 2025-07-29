#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "ActionRef.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include <boost/tokenizer.hpp>
#include "Interface.h"
#include "EventRetry.h"
#include <string.h>

namespace DevIO { namespace TrsIIIE {

ActionRef::ActionRef( Equipment &equipment )
	: ActionTRSII( equipment )
{
}

std::string ActionRef::traceName() const
{
	return "sending REF command";
}

Action::Result ActionRef::start()
{
	std::ostringstream trame;
	trame << ADR_REF << "?" << m_equipment.getSeparateur() ;

	Send send(m_equipment);

	if( send.sendTrame(trame.str()) != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Incorrect Ref   ");	
		return Failed;
	}

	m_equipment.setRequeteEnAttente(ADR_REF);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionRef::processEvent(const EventChannel & event)
{
	std::string typeApp,typeLogiciel,langueVers,aagrement,typeVersion;
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	// Decode VAR 1 ----> Cc_00111.92a		
	typeApp = trame.substr(5,3);		// Type appareil ( 3 caractères)
	typeLogiciel = trame.substr(8,3);	// Type Logiciel ( 3 caractères )
	langueVers = trame.substr(11,1);	// Langue de la version ( 1 caractère)
	aagrement = trame.substr(12,1);		// Agrément ( 1 caractère)
	m_versionLog = trame.substr(14,2);	// Version Logicielle ( 2 caractères )
	typeVersion = trame.substr(16,1);	// Type de version ( 1 caractère)

		// Type appareil ( 3 caractères)
	if( ( typeApp == "Cn_") || ( typeApp == "Ca_"))
	{
		m_equipment.setMaxAddressNano();
		m_typeAppRef = "CLIP NANO";
	}

	else if( typeApp == "Cc_")
		m_typeAppRef = "CLIP";

	else if ( typeApp == "FP_")
		m_typeAppRef = "FORCE PLUS";

	else if ( typeApp == "FX_")
		m_typeAppRef = "FORCE 0 OU MINI";

	else return Failed ;

	// Langue de la version ( 1 caractère)

	if ( langueVers == "1")
		m_typeLangue = ActionRef::Langue::French;

	else if ( langueVers == "2")
		m_typeLangue = ActionRef::Langue::Italien;

	else if ( langueVers == "3")
		m_typeLangue = ActionRef::Langue::Deutch;

	else return Failed;

	// Agrément ( 1 caractère)

	if ( aagrement == "1")
		m_typeAgrement = ActionRef::Agrement::France;

	else if ( aagrement == "2")
		m_typeAgrement = ActionRef::Agrement::Suisse;

	else if ( aagrement == "3")
		m_typeAgrement = ActionRef::Agrement::Italie;

	else if ( aagrement == "5")
		m_typeAgrement = ActionRef::Agrement::Belgique;

	else return Failed;

	// Type de version ( 1 caractère)


	if ( typeVersion == "a" )
	{
		m_typeVersion = ActionRef::Version::Commerciale;
		return Completed;
	}
	else if ( typeVersion == "d" )
	{
		m_typeVersion = ActionRef::Version::Demonstration;
		return Completed;
	}
	else if ( typeVersion == "b")
	{
		m_typeVersion = ActionRef::Version::Beta;
		return Completed;
	}

	else return Failed;
}

Action::Result ActionRef::processEvent(const EventRetry & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionRef::processEvent - Retry");

	if( event.kind == EventRetry::TO_RETRY)
	{
		return start();
	}
	else
	{
		return Failed;
	}
}
} }
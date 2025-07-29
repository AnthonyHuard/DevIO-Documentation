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
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "ActionAcquis.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE {

//********************* ACQUIS ? ************************************
ActionAcquis::ActionAcquis( Equipment & equipment)
	: ActionTRSII( equipment )
	, m_finAcquis(false)
{
	m_equipment.resetRetry();
}

std::string ActionAcquis::traceName() const
{
	return "sending Command Acquis";
}

Action::Result ActionAcquis::start()
{
	std::ostringstream trame;
	trame << ADR_ACQUIS << "?" << m_equipment.getSeparateur()  ;

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ACQUIS);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionAcquis::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionAcquis::decodeTrame(std::string & trame)
{
	
	/*
	ACQUIS=<09>No(3)<09>AAMMJJHHmmss<09>NoPoint<09>Valeur<09>..........NoPoint<09
	>Valeur<09> <crc><etx>
	*/
	Data data;
	data.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	size_t i=1;

	if( trameField[0] == "STATUT" )
	{
		m_finAcquis=true;
		decodeStatutRead(trameField);
		return Action::Completed;
	}

	else if ( trameField[0] == "ACQUIS=")
	{
		data.setType(Data::SIMPLE);
		data.setAdr(trameField[1]);
		data.setHoroHisto(formeHoro(trameField[2]));
		
		while( (2*i)+2 < trameField.size() )
		{
			std::string adr;
			adr = trameField[(2*i)+1];
			std::istringstream iss( adr );     // Adresse de la ressource "0X" ====> "X" supprimer les "0" a gauche
			int iadr; iss >> iadr; iadr += 0;
			std::ostringstream oss; oss << iadr;
			std::string val=trameField[(2*i)+2];  // Valeur de l'enregistrement
			data.setValListAcquis(oss.str(), val); // Liste d'enristrements desressources à la méme heure
			++i;
		}

		m_data[ data.getAdr() ] = data;
		return Action::Completed;
	}				

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ActionAcquis::decodeTrameAcquis Error >>> ") ;
	return Action::Failed;
}

//**************************** AQUIS ! *********************************
ActionAcquisAcq::ActionAcquisAcq( Equipment &equipment)
	: ActionTRSII( equipment )
{
}

std::string ActionAcquisAcq::traceName() const
{
	return "sending Command Acquis Acq";
}

Action::Result ActionAcquisAcq::start()
{
	std::ostringstream trame;
	trame << ADR_ACQUIS << "!" << m_equipment.getSeparateur();
	
	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionAcquisAcq::processEvent(const EventChannel & event)
{
	std::string trame= m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutRead(trameField);
}



} }

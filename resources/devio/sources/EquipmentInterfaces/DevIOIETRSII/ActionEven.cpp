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

#include "ActionEven.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"

namespace DevIO { namespace TrsIIIE {

ActionEven::ActionEven( Equipment &equipment, unsigned short numTel )
	: ActionTRSII( equipment ),
	m_numTel(numTel),
	m_finEven(false)
{
}

std::string ActionEven::traceName() const
{
	return "sending Command Even";
}

Action::Result ActionEven::start()
{
	std::ostringstream trame;

	trame << ADR_EVEN << "?" << m_equipment.getSeparateur();
	if(m_numTel ==0)
		trame << "X" << m_equipment.getSeparateur();
	else
		trame << m_numTel << m_equipment.getSeparateur();

	Send send(m_equipment);	
	
	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_EVEN);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEven::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}


Action::Result ActionEven::decodeTrame(std::string &trame)
{
	Data data;
	data.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if(trameField[0] == ADR_STATUT)
	{
		m_finEven =true;
		return decodeStatutRead(trameField);
	}

	else if( trameField[0] == "EVEN=" )
	{
		data.setHoroHisto(trameField[2]); // VAR 2
		data.setAdr(trameField[3]); // VAR 3
		data.setAdr(data.getAdr(0));

		std::string cEtat = trameField[4]; //VAR 4
		std::string val = trameField[5];  //VAR 5

		data.setCmdEtat(cEtat);
		data.setType(Data::SIMPLE);

		if(cEtat=="." )
		{
			data.setDataSimple(DEVIO_DATA_BOOL, "0");
		}
		else if(cEtat=="A" || cEtat=="!" || cEtat=="P")
		{
			data.setDataSimple(DEVIO_DATA_BOOL, "1");
		}
		else if(cEtat=="-" || cEtat=="=" || cEtat=="+")  //:+9
		{
			std::string valPropre=val.substr( val.find(":")+1, val.size()-(val.find(":")+1) );
			data.setDataSimple(DEVIO_DATA_FLOAT, valPropre);
		}
		else if(cEtat=="c" || cEtat=="C")
		{
			std::string valPropre=val.substr( val.find(":")+1, val.size()-(val.find(":")+1) );
			data.setDataSimple(DEVIO_DATA_LONG, valPropre);
		}

		m_data.clear();
		m_data[ data.getAdr() ] = data;

		return Action::Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameEven Error >>> ") ;
	return Action::Failed;
}

//*************************************************************
ActionEvenAcq::ActionEvenAcq( Equipment &equipment, unsigned short numTel )
	: ActionTRSII( equipment ),
	m_numTel(numTel)
{
}

std::string ActionEvenAcq::traceName() const
{
	return "sending Command Even Acq";
}

Action::Result ActionEvenAcq::start()
{
	std::ostringstream trame;

	trame << ADR_EVEN <<"!"<<  m_equipment.getSeparateur();
	if(m_numTel ==0)
		trame << "X" << m_equipment.getSeparateur();
	else
		trame << m_numTel << m_equipment.getSeparateur();

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEvenAcq::processEvent(const EventChannel & event)
{
	std::string trame= m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> output;
	tokenize2( output, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite(output);
}


} }

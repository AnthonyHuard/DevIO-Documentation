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


#include "ActionJ.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

#define NBR_EVENT_J 10

namespace DevIO { namespace TrsIIIE {

ActionJ::ActionJ( Equipment &equipment, std::string index, bool bindex)
: ActionTRSII( equipment ),
m_argument(index),
m_bindex(bindex),
m_finJ(false)
	
{
}

std::string ActionJ::traceName() const
{
	return "reading event with J command";
}

Action::Result ActionJ::start()
{
	std::ostringstream trame;
	trame << ADR_J << "?" << m_equipment.getSeparateur() ;  // Request : J?

	if ( m_argument != "" && m_bindex == false)
		trame <<m_argument<<m_equipment.getSeparateur();   // Request : J? / index  OU J? / Date
	
	if(m_argument !="" && m_bindex == true)
		trame << m_argument << m_equipment.getSeparateur() << m_equipment.getSeparateur() << NBR_EVENT_J << m_equipment.getSeparateur();  //Request : J? / Inedex /  10 evenements suivant

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_J);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionJ::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionJ::decodeTrame(std::string &trame)
{
	size_t i(0),n;
	double val;
	DataJ data;
	data.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT )
	{
		m_finJ=true;   //: m_fin=true ===> on commence le Record
		return decodeStatutRead(trameField) ;
	}

	else if (  trameField[0] == "J=" )
	{
		for( n=1; n<=NBR_EVENT_J; n++)
		{	
			// : Si fin trame et nombre évenements < 10 ==> plus d'evenements on arrete
			if( trameField.size() < (n*10 + 1)) // (10) champs se répétent "n" fois + "J=" (1)
			{ 
				return Action::Completed; 
			}

			m_recentIndex=(trameField[i+1]);
			m_recentDate = (trameField[i+2]);
			
			data.setIndex(trameField[i+1]);
			data.setDate(data.formeHoroDate(trameField[2]));
			data.setDateReqJ(data.formeHoroDate(trameField[i+2]));
			data.setSiteId(trameField[i+3]);
			data.setSiteNom (trameField[i+4]);

			std::istringstream iss(trameField[i+5]);
			int numRess; iss >> numRess;
			std::ostringstream oss;
			oss << numRess;

			data.setNumRess(oss.str());
			data.setMnemoRess(trameField[i+6]);
			data.setCodeStatut(trameField[i+7]);
			data.setEtatRess(trameField[i+8]); 
			data.setAttribut (trameField[i+9]);

			std::string cEtat=trameField[i+7];
			cEtat=cEtat.substr(0,1);

			if(cEtat=="." ||cEtat == "D")
			{
				data.setDataSimpleJ(DEVIO_DATA_BOOL, "0");
			}
			else if(cEtat=="A" || cEtat=="!" || cEtat=="P")
			{
				data.setDataSimpleJ(DEVIO_DATA_BOOL, "1");
			}
			else if(cEtat=="-" || cEtat=="=" || cEtat=="+")  //:+9
			{
				data.setDataSimpleJ(DEVIO_DATA_FLOAT, "0");
			}
			else if(cEtat=="c" || cEtat=="C")
			{
				data.setDataSimpleJ(DEVIO_DATA_LONG, "0");
			}
			extractVal(val, trameField[i+8]);
			data.setVal(val);
			data.setInfoRess(trameField[i+10]);
			m_data.push_back(data);
			// Si bindex=false on a 1 seul évenement a lire sinon 10
			if(!m_bindex)
				n=NBR_EVENT_J;
			
			i += 10;
		}
	return Action::Completed;
	}

return Action::Failed;
}

ActionAckJ::ActionAckJ(Equipment &equipment, std::string index )
	: ActionTRSII(equipment),
	m_argument(index),
	m_finJ(false)
{
}

std::string ActionAckJ::traceName() const
{
	return "Ack J command";
}

Action::Result ActionAckJ::start()
{
	std::ostringstream trame;
	trame << ADR_J << "?" << m_equipment.getSeparateur();  // Request : J?

	if (m_argument != "" )
		trame << m_argument << m_equipment.getSeparateur() << m_equipment.getAckJ() << m_equipment.getSeparateur() << "0" << m_equipment.getSeparateur();  //Request : J? / Index / directions /  0 evenements suivant
	else
		return Failed;

	Send send(m_equipment);

	if (send.sendTrame(trame.str()) != DEVIO_OK)
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_J);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionAckJ::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if (event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionAckJ::decodeTrame(std::string &trame)
{
	std::vector<std::string> trameField;
	tokenize2(trameField, trame, m_equipment.getSeparateur());

	if (trameField[0] == ADR_STATUT)
	{
		m_finJ = true;   //: m_fin=true ===> on commence le Record
		return decodeStatutRead(trameField);
	}
	return Action::Failed;
}

} }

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

#include "ActionT.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE {

	ActionT::ActionT( Equipment &equipment, unsigned short numTrace,std::string aCtxTime)
	: ActionTRSII( equipment ),
		m_numTrace(numTrace),
		m_ctxTime(aCtxTime)
{
}

std::string ActionT::traceName() const
{
	return "sending Command T";
}

Action::Result ActionT::start()
{
	std::ostringstream trame;
	trame << ADR_T << "?" << m_equipment.getSeparateur()
		  << m_numTrace << m_equipment.getSeparateur();

	
	if(m_ctxTime != "")
		trame << m_equipment.getSeparateur() << m_ctxTime << m_equipment.getSeparateur();
		
	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_T);
	m_equipment.startTimer(m_equipment.timeout());

	m_dataT.clear();

	return StillActive;
}
		
Action::Result ActionT::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action:: Result ActionT::decodeTrame(std::string &trame)
{
	//m_dataT.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	unsigned short nbrSample=0;
	size_t i = 1;

	if( trameField[0] == ADR_STATUT)
	{
		return decodeStatutRead(trameField) ;
	}
	else if ( trameField[0] != "T=" )
	{
		// Possible désynchronisation : attendre la trame suivante ou le timeout
		return Action::StillActive;
	}
	else if ( trameField.size() >= 11 )
	{	
		unsigned short numTrace = 0;
		if ((numTrace = atoi(trameField[1].c_str())) != m_numTrace)
		{
			// Possible désynchronisation : attendre la trame suivante ou le timeout
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameT Error : Num trace expected %d - received %d >>> ") % m_numTrace % numTrace ;
			return Action::StillActive;
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Num trace %d - s %d >>> ") % m_numTrace % numTrace ;

		m_dataT.setAdrTp(trameField[1]);
		m_dataT.setTypeTp(trameField[2]);
		m_dataT.setEtatTp(trameField[3]);
		m_dataT.setPas (trameField[4]);

		std::ostringstream oss;
		oss << trameField[5] << trameField[6] << trameField[7] 
			<< trameField[8] << trameField[9] << trameField[10];

		m_dataT.setRecentDateT(m_dataT.formeHoroTrace2(oss.str()));
		std::ostringstream oss2;
		oss2 << trameField[7] << trameField[6] << trameField[5] 
			<< trameField[8] << trameField[9] << trameField[10];
		std::string lastDateTime = oss2.str();
		while ((i+10) < trameField.size())
		{
			//Trace Evenementielle
			if (m_dataT.getPas()== 0 && trameField[10+i].find("=") !=std::string::npos)  //: Si le pas ==0 =====> Valeur sous forme ( aaaammjjhhmmss = Val ) **20130621110000=40**
			{
				std::string dateTime; std::string val;

				val=trameField[10+i].substr(trameField[10+i].find("=")+1);
				dateTime=trameField[10+i].substr(0, trameField[10+i].find("="));
				m_dataT.setListSamples(getUlTime(m_dataT.formeHoroTrace3(dateTime)), val);
			}
			//Trace Non Evenementielle
			else
			{
				m_dataT.setListSamples(getUlTime(m_dataT.getRecentDate()) - nbrSample*m_dataT.getPas(), trameField[i+10]);
			}
			nbrSample++;
			++i;
		}
		if (nbrSample <= 1 || m_dataT.getPas() != 0)
			return Action::Completed;
		else
		{
			std::ostringstream trame;
			trame << ADR_T << "?" << m_equipment.getSeparateur()
				<< m_numTrace << m_equipment.getSeparateur() << m_equipment.getSeparateur() << lastDateTime << m_equipment.getSeparateur();

			Send send(m_equipment);

			if (send.sendTrame(trame.str()) != DEVIO_OK)
				return Failed;

			m_equipment.setRequeteEnAttente(ADR_T);
			m_equipment.startTimer(m_equipment.timeout());

			return Action::StillActive;
		}
	}

	return Action::Failed;
}

} }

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

#include "ActionTrace.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE {

ActionTrace::ActionTrace( Equipment &equipment, unsigned short numTrace, bool autoDecouvre)
	: ActionTRSII( equipment ),
		m_numTrace(numTrace),
		m_autoDecouvre(autoDecouvre)		
{
}

std::string ActionTrace::traceName() const
{
	return "sending Command TRACE";
}

Action::Result ActionTrace::start()
{
	std::ostringstream trame;
	trame << ADR_TRACE << "?" << m_equipment.getSeparateur()
			<< m_numTrace << m_equipment.getSeparateur();
	
	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_TRACE);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}
		
Action::Result ActionTrace::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	return decodeTrame(trame);
}


Action:: Result ActionTrace::decodeTrame(std::string &trame)
{
	m_dataTrace.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	size_t i=1;

	if( trameField[0] == ADR_STATUT)
	{
		return decodeStatutRead(trameField) ;
	}

	else if ( trameField[0] == "TRACE=" && trameField.size() >= 10 )
	{
		m_dataTrace.setAdrTp(trameField[1]);
		m_dataTrace.setEtatTp(trameField[2]);

		if ( m_autoDecouvre)        //  Si on est dans l'autoDécouverte on a pas besoin de décoder les autres champs
		{
			return Action::Completed;
		}

		else
		{
			m_dataTrace.setNombrePas(trameField[3]);
			m_dataTrace.setPas(trameField[4]);

			std::ostringstream oss;
			oss<< trameField[5] << trameField[6];//JJMM

			SYSTEMTIME time;
			GetLocalTime(&time);            // l'année est mentionée dans la trame par "20" donc on prend l'année en cours on peut pas tout deviner ^^ 
			oss  << std::setw(4) <<  time.wYear << trameField[8] << trameField[9]  << "00"; //JJMMAAAAHHMMSS
			m_dataTrace.setRecentDateT(m_dataTrace.formeHoroTrace2(oss.str()));

			while ((i+9) < trameField.size())
			{
				time_t recentDateUl = getUlTime(m_dataTrace.getRecentDate());
				time_t timePas = static_cast<time_t>(recentDateUl - (m_dataTrace.getNombrePas()  - i) * (m_dataTrace.getPas()*60));
				m_dataTrace.setListSamples(timePas, trameField[i+9]);
				++i;
			}
		}
		return Action::Completed;
	}

return Action::Failed;
}	


} }

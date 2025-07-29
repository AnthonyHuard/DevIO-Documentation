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

#include "ActionTp.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE {

ActionTp::ActionTp( Equipment &equipment, unsigned short numTrace, unsigned short nbrTrace)
	: ActionTRSII( equipment ),
		m_numTrace(numTrace),
		m_nbrTrace(nbrTrace)
{
}

std::string ActionTp::traceName() const
{
	return "sending Command TP";
}

Action::Result ActionTp::start()
{
	std::ostringstream trame;

	trame << ADR_TP << "?" << m_equipment.getSeparateur()
			<< m_numTrace << m_equipment.getSeparateur();

	if(m_equipment.getTypeEquipement()!= EQU_EASY && m_nbrTrace > 1) //Demande le nombre de trace dans une requete (TP?) marche que pour le CLIP
		trame << m_nbrTrace << m_equipment.getSeparateur();
	
	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_TP);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionTp::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionTp::decodeTrame( std::string & trame)
{
//: TP = NumTrace / EtatTrace / NomVariable / Delai / Unité / Moyenne / Valmin / Valmax / Type / Libellé
	DataTp data;
	data.clear();
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT)
	{
		return decodeStatutRead(trameField) ;
	}
	else if (trameField[0] == "TP=" && trameField.size() >= 1)
	{
		for (size_t i = 0; (i + 10) < trameField.size(); i += 10)
		{
			data.setAdrTp(trameField[i + 1]);
			data.setEtatTp(trameField[i + 2]);
			data.setNomTp(trameField[i + 3]);
			data.setDelaiTp(trameField[i + 4]);
			data.setUnitTp(trameField[i + 5]);
			data.setMoyenneTp(trameField[i + 6]);
			data.setValMinTp(trameField[i + 7]);
			data.setValMaxTp(trameField[i + 8]);
			data.setTypeTp(trameField[i + 9]);
			data.setMnemoTp(trameField[i + 10]);
			m_dataTp[data.getAdrTp(0)] = data;
		}

		return Action::Completed;
	}
	else 
		return Action::Failed;

	return Action::StillActive;	
}

} }

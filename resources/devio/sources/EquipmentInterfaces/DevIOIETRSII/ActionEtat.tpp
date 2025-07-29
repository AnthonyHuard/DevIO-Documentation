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
   #pragma warning( disable : 4275 4786 )
#endif

#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"

namespace DevIO { namespace TrsIIIE {

ActionEtatLecture::ActionEtatLecture( Equipment &equipment, int numInfo, int nbrInfo )
	: Action( equipment ),
		m_numInfo(numInfo),
		m_nbrInfo(nbrInfo)
{
}

std::string ActionEtatLecture::traceName() const
{
	return "sending Command Read Etat";
}

Action::Result ActionEtatLecture::start()
{
	std::string trame = ADR_ETAT;
	trame += "?";
	trame += m_equipment.getSeparateur();
	std::ostringstream oss;
	oss << m_numInfo;
	trame += oss.str();
	trame += m_equipment.getSeparateur();
	oss.str("");

	if( m_nbrInfo > 1 )
	{
		oss << m_nbrInfo;
		trame += oss.str();
		trame += m_equipment.getSeparateur();
		oss.str("");
	}

	Send send(m_equipment);	
	if (m_equipment.isCheckSum() )
		trame += send.checkSum(trame);

	trame += m_equipment.getFinTrame();
	if( send.sendTrame(trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ETAT);

	return StillActive;
}

/////////////////////////////////////
template <typename Type> 
ActionEtatEcriture<Type>::ActionEtatEcriture(Equipment & equipment, int numInfo, Type type)
	: Action( equipment ),
		m_numInfo(numInfo),
		m_val(type)
{
}

template <typename Type> 
std::string ActionEtatEcriture<Type>::traceName() const
{
	return "sending Command Write Etat";
}

template <typename Type> 
Action::Result ActionEtatEcriture<Type>::start()
{
	std::string trame = ADR_ETAT;
	trame += "!";
	trame += m_equipment.getSeparateur();
	std::ostringstream oss;
	oss << m_numInfo;
	trame += oss.str();
	trame += m_equipment.getSeparateur();
	oss.str("");

	oss << m_val;
	trame += oss.str();
	trame += m_equipment.getSeparateur();
	oss.str("");

	Send send(m_equipment);	
	if (m_equipment.isCheckSum() )
		trame += send.checkSum(trame);

	trame += m_equipment.getFinTrame();
	if( send.sendTrame(trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ETAT);

	return StillActive;
}

} }

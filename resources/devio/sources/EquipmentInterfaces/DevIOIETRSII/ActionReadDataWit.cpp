//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionReadDataWit.h"
#include "Interface.h"
#include "ActionEtat.h"
#include "data.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace TrsIIIE {

// class ActionReadData
ActionReadDataWit::ActionReadDataWit(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> &readWriteRequest)
	: Action( equipment),
	m_readWriteRequest(readWriteRequest),
	m_ifirstval(0),
	m_ilastVal(0),
	m_nbVal(0)
{
}

std::string ActionReadDataWit::traceName() const
{
	return "reading data with WIT Adresses";
}

Action::Result ActionReadDataWit::start()
{
	m_bMin = false;
	m_bMax = false;
	std::vector<unsigned short> vectRess;
	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);

	for ( unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		std::ostringstream oss; oss << m_readWriteRequest->sObject[i].aucAddress;
		std::string adr = oss.str();

		if (adr.rfind(CODE_ETAT) != std::string::npos) //"CODE_ETAT/Adr"
		{
			adr = adr.substr(adr.rfind("/")+1);
		}
		else if (adr.rfind(ETAT_RESSOURCE) != std::string::npos) // "ETAT_RESSOURCE/Adr"
		{
			adr = adr.substr(adr.rfind("/")+1);
		}

		if(adr.find_first_not_of("0123456789") == std::string::npos )
		{
			std::istringstream iss(adr);
			unsigned short numRess; iss >> numRess;
			vectRess.push_back(numRess);
		}
	}
	std::sort (vectRess.begin(), vectRess.end());

	if ( vectRess.size() >= 1)
	{
		m_ifirstval = vectRess[0];
		m_ilastVal = vectRess[vectRess.size() -1];
		m_nbVal = m_ilastVal - m_ifirstval +1;
		return StartSubActionEtatLecture(m_equipment, m_ifirstval, m_nbVal);
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Adresses WIT") ;
	return Failed;
}

Action::Result ActionReadDataWit::processEvent(const EventEndSubAction & event)
{
	if (m_actionEtatLecture.get())
	{
		saveData(m_actionEtatLecture->getDataEtat());
		m_actionEtatLecture.reset();

		if ( event.result == Failed )
		{
			return Failed;
		}
	}

	DevIOTime now = DevIOTime::now(); 

	for ( unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		std::ostringstream sadr;
		std::string adr;
		sadr << m_readWriteRequest->sObject[i].aucAddress;

		if (sadr.str().rfind(ALARM_MIN) != std::string::npos ) //"ALARM_MIN_RESSOURCE/Adr"
		{
			m_bMin = true; m_bMax = false;
		}
		else if (sadr.str().rfind(ALARM_MAX) != std::string::npos)//"ALARM_MAX_RESSOURCE/Adr"
		{
			m_bMax = true; m_bMin = false;
		}
		//"CODE_ETAT/Adr" ou "ETAT_RESSOURCE/Adr"
		else if (sadr.str().rfind(CODE_ETAT) != std::string::npos || sadr.str().rfind(ETAT_RESSOURCE) != std::string::npos)
		{
			m_bMin =false; m_bMax = false;
		}

		adr = sadr.str().substr(sadr.str().rfind("/")+1);
		DataMap::iterator it;
		it=m_data.find(adr);

		if( it != m_data.end())
		{
			if((*it).second.getType() == Data::SIMPLE)
			{
				if( !m_bMin && !m_bMax)
				{
					DataSimple dSimple = (*it).second.getDataSimple();
					m_readWriteRequest->sObject[i].sValue = dSimple.getDevValue();	
				}
				else if(m_bMax)
				{
					if( (*it).second.getCmdEtat() == "+")
						m_readWriteRequest->sObject[i].sValue.b = true;
					else
						m_readWriteRequest->sObject[i].sValue.b = false;
				}
				else if(m_bMin)
				{
					if( (*it).second.getCmdEtat() == "-")
						m_readWriteRequest->sObject[i].sValue.b = true;
					else
						m_readWriteRequest->sObject[i].sValue.b = false;
				}

				m_readWriteRequest->sObject[i].sTime = now;
				m_readWriteRequest->sObject[i].usState = DEVIO_OK;
			}
		}
	}
	return Completed;
}

void ActionReadDataWit::saveData(DataMap const& data)
{
	for (DataMap::const_iterator it = data.begin(); it != data.end(); it++)
		m_data[(*it).first] = (*it).second;
}

Action::Result ActionReadDataWit::StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr)
{
	m_actionEtatLecture.reset( new ActionEtatLecture(equipment, numInfo, nbr) );
	return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
}
}}

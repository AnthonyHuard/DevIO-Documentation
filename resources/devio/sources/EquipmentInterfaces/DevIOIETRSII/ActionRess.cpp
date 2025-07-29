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

#include "ActionRess.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE {

ActionRess::ActionRess( Equipment &equipment, unsigned short numInfo, int nbr)
	: ActionTRSII( equipment ),
		m_numInfo(numInfo),
		m_nombre(nbr),
		m_ressourceCheck(true)
{
	m_equipment.resetRetry();
}

std::string ActionRess::traceName() const
{
	return "sending Command Ress";
}

Action::Result ActionRess::start()
{
	std::ostringstream trame;
	trame << ADR_RESS << "?" << m_equipment.getSeparateur()
			<< m_numInfo << m_equipment.getSeparateur();
	if( m_nombre > 1)
	{
		trame << m_nombre << m_equipment.getSeparateur() ;
	}

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_RESS);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionRess::processEvent(const EventChannel & event)
{
	if(event.isDisconnection())
	{
		return Failed;
	}
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	return decodeTrame( trame);
}


Action:: Result ActionRess::decodeTrame(std::string &trame)
{
	//RESS=/012/Entrée Mesure Linéaire/B/3/Température E.C.S
	//RESS=/012/PGM(H ou A)/Entrée Mesure Linéaire/B/3/Température E.C.S
	unsigned short i=0;
	Data dataSample;
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if(trameField.size() != 6+ 4*(m_nombre-1) )
	{
		return Failed;		
	}

	if(trameField[0] == "RESS=")
	{
		dataSample.setAdr(trameField[1]);

		for ( int nnm=0; nnm<m_nombre; ++nnm )
		{
				//VAR2 : FONCTION LOGICIELLE
			if( trameField[i+2] == "PGMH" || trameField[i+2] == "PGMA" )			// DOMINNO PGMA ou  PGMH
			{
				m_ressourceCheck=false;

				if(trameField[i+2] == "PGMH")
				{
					dataSample.setType(Data::PGMH);		
				}
				else
				{
					dataSample.setType(Data::PGMA);
				}
			}

			else if( trameField[i+2] == "Optimiseur C") // DOMINNO OPTIMISUER
			{
				m_ressourceCheck=false;
				dataSample.setType(Data::OPTIMI);
				dataSample.setDescription(trameField[i+2]);	
			}

			else if(trameField[i+2] != "PGMH" && trameField[i+2] != "PGMA" && trameField[i+2] != "Optimiseur C")
			{
				if( trameField[i+2] != RESS_NON_UTILISEE )
				{
					m_ressourceCheck=false; // Si m_ressourcecheck est différent de "nbr" (nombre de ressources demandées) on fait ActionEtat		
				}

				dataSample.setType(Data::SIMPLE);
				dataSample.setDescription(trameField[i+2]);			
			}

			//VAR5
			std::string mnemo = trameField[i+5].substr (0, trameField[i+5].find_last_not_of (" " ) + 1);
			dataSample.setMnemo(mnemo); //  Libéllé qui se termine toujours par un ESPACE

			m_data[ dataSample.getAdr() ] = dataSample; // Sauvegarde les infos de la ressources dans m_data 	
			i+=4;
			dataSample.setAdr(dataSample.getAdr(1)); //Ressource suivante
		}
		return Action::Completed;
	}


	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameRESS Error >>> ") ;
	return Action::Failed;
}


} }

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
#define NBR_CHAMPS_PID  13 
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "ActionEtat.h"
#include "EventRetry.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionEtatLecture::ActionEtatLecture( Equipment &equipment, unsigned short numInfo, int nbr)
	: ActionTRSII( equipment ),
		m_numInfo(numInfo),
		m_nombre(nbr)
{
}

std::string ActionEtatLecture::traceName() const
{
	return "sending Command Read Etat";
}

Action::Result ActionEtatLecture::start()
{
	std::ostringstream trame;
	trame << ADR_ETAT << "?" << m_equipment.getSeparateur() << m_numInfo << m_equipment.getSeparateur();
	
	if( m_nombre > 1)
	{
		trame << m_nombre << m_equipment.getSeparateur() ;
	}

	Send send(m_equipment);
	
	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ETAT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEtatLecture::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}


void setDataMinMax(const std::string &etat, const std::string &adr, DataMap &mdata)
{
	Data dataMin;
	Data dataMax;

	dataMin.setAdr(adr+"_min");
	dataMin.setType(Data::SIMPLE);
	
	dataMax.setAdr(adr+"_max");
	dataMax.setType(Data::SIMPLE);

	if(etat== "=")
	{
		dataMin.setDataSimple(DEVIO_DATA_BOOL, "0");
		dataMax.setDataSimple(DEVIO_DATA_BOOL, "0");

		mdata[adr+"_min"] = dataMin;
		mdata[adr+"_max"] = dataMax;
	}
	else if(etat=="-")
	{
		dataMin.setDataSimple(DEVIO_DATA_BOOL, "1");
		dataMax.setDataSimple(DEVIO_DATA_BOOL, "0");

		mdata[adr+"_min"] = dataMin;
		mdata[adr+"_max"] = dataMax;
	}
	else if(etat=="+")
	{
		dataMin.setDataSimple(DEVIO_DATA_BOOL, "0");
		dataMax.setDataSimple(DEVIO_DATA_BOOL, "1");

		mdata[adr+"_min"] = dataMin;
		mdata[adr+"_max"] = dataMax;
	}
}

Action::Result ActionEtatLecture::decodeTrame(std::string &trame)
{
	/*
	ETAT= / Numéro de la première ressource / Code état
			/ Etat de la ressource / Code état / Etat de la ressource…
	*/

	/*									janvier 32bits fevrier
	ETAT=<09>yy<09>D/I<09><xx><xx><xx><xx><09><xx><xx><xx><xx
	><09>.....//.<crc><FT>
	*/

	/*							dimanche				lundi
	ETAT=<09>yy<09>D/I<09>hhmmhhmmhhmmhhmmhhmmhhmm<09>hhmmhhm
	mhhmmhhmmhhmmhhmm<09>..<09><crc><FT>
	*/

	/* optimisation 
	ETAT=<09>yy<09>O<09>Champ Etat<09><crc><FT> 
	*/

	// info non présente = champ vide
	
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	if(trameField[0] == ADR_ETAT "=")
	{
		Data data;

		data.setAdr(trameField[1]);

		unsigned short numInfo = 0;
		if (trameField.size() > 2 && (numInfo = atoi(trameField[1].c_str())) != m_numInfo)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameEtat Error : Num info expected %d - received %d >>> ") % m_numInfo % numInfo ;
			// Possible désynchronisation : attendre la trame suivante ou le timeout
			return Action::StillActive;
		}

		unsigned short i = 0;
		for (int nnm = 0; nnm < m_nombre; ++nnm)
		{
			if( trameField[2] == "I" || trameField[2] == "D" ) //horaire
			{
				std::string direct = trameField[2];
				std::string str = trameField[3];
				size_t k = 0;
				if(str.size() == 8)//pgma
				{
					data.setType(Data::PGMA, direct);
					int m=1;
					
					while ((k+3) < trameField.size() )
					{
						data.setDataPGMA((DataPGMA::Mois)m++, trameField.at(k+3));
						if(m==13)
						{
							m=1;
						}
						++k;
						++i;
					}
				}

				else if(str.size() == 24)//pgmh
				{
					data.setType(Data::PGMH, direct);
					int j=0;
					while ((k+3) < trameField.size() )
					{
						data.setDataPGMH((DataPGMH::Jour)j++,trameField.at(k+3));
						if(j==8)
						{
							j=0;
						}
						++k;
					}
				}	
				m_data.insert( std::pair<std::string, Data>(data.getAdr() , data ) );				
			}
			else if( trameField[2] == "O" ) //OPTIMISEUR
			{
				data.setType(Data::OPTIMI);
				std::vector<std::string> optimiField;
				std::string delimOptimi ("_");
				tokenize2( optimiField, trameField[3], delimOptimi );
				data.setDataOptimi( optimiField);
				m_data.insert( std::pair<std::string, Data>(data.getAdr() , data ) );
			}
			else if (trameField.size() > i + 3) //classique
			{
				std::string cEtat = trameField.at(i+2);
				std::string val=trameField.at(i+3);
				data.setType(Data::SIMPLE);
				data.setTypeSimple(Data::DEFAUT);
				data.setCmdEtat(cEtat);
		
				if(cEtat==".")
				{
					data.setDataSimple(DEVIO_DATA_BOOL, "0");
					data.setUnit(val);
				}
				else if(cEtat=="A" || cEtat=="!" || cEtat=="P" || cEtat=="p")
				{
					data.setDataSimple(DEVIO_DATA_BOOL, "1");
					data.setUnit(val);
				}
				else if(cEtat=="-" || cEtat=="=" || cEtat=="+" || cEtat=="Z")  //:+9 "Z" ==> Courbe_Chauffe cas DOMINNO
				{
					if( cEtat=="Z" ) // COURBE CHAUFFE DOMINNO
					{	std::vector<std::string> courbeField;
						std::string delim("_");
						tokenize2( courbeField, trameField[3], delim );
						data.setTypeSimple(Data::COURBE);
						data.setDataCourbChauf(courbeField);
					}
					std::string valPropre = val.substr( val.find(":")+1, val.size()-(val.find(":")+1) );
					data.setUnit(val.substr(val.rfind("=")+1, val.find(":")-val.rfind("=")-1));
					data.setDataSimple(DEVIO_DATA_FLOAT, valPropre );
				}
				else if (cEtat == "c" || cEtat == "C")
				{
					std::string valPropre = val.substr(val.find(":") + 1, val.size() - (val.find(":") + 1));
					data.setUnit(val.substr(val.rfind("=") + 1, val.find(":") - val.rfind("=") - 1));
					data.setDataSimple(DEVIO_DATA_DOUBLE, valPropre);
					setDataMinMax(cEtat, data.getAdr(), m_data);
				}
				else if ( trameField.size() == NBR_CHAMPS_PID) // PID DOMINNO
				{
					std::string val = trameField[12];
						 std::string valPropre = val.substr( val.find(":")+1, val.size()-(val.find(":")+1) );
						 data.setDataSimple(DEVIO_DATA_FLOAT, valPropre );
						 data.setUnit(trame.substr(trame.rfind("=")+1, trame.find(":")-trame.rfind("=")-1));
						 data.setTypeSimple(Data::PID);
						 data.setDataPID(trameField, m_equipment.getSeparateur());
					 }
					 else
					 {
						data.setType(Data::AUTRE);
					 }
				if(data.getType() != Data::AUTRE)
				{
					m_data.insert( std::pair<std::string, Data>(data.getAdr() , data ) );
				}		
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameEtat Error >>> Not enough fields in frame");
				return Action::Failed;
			}
				
			data.setAdr(data.getAdr(1));//Ressource suivante
			i+=2; // VAR1 et VAR2 répete n fois
		}
		return Action::Completed;
	}
		
	// Possible désynchronisation : attendre la trame suivante ou le timeout
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< ListeData::decodeTrameEtat Error >>> Expected <ETAT=> - received <%s>") % trameField[0];
	return Action::StillActive;
}

//******************************************* PGMH ******************************************************************************
ActionEtatEcriturePGMH::ActionEtatEcriturePGMH( Equipment &equipment, DataPGMH data, std::string adr)
	: ActionTRSII( equipment ),
		m_data(data),
		m_adr(adr)
{
}

std::string ActionEtatEcriturePGMH::traceName() const
{
	return "sending Command Write Etat PGMH";
}

Action::Result ActionEtatEcriturePGMH::start()
{
	std::ostringstream trame;
	std::string s;
	m_data.getDirect() ? s="D": s="I";
	trame << ADR_ETAT << "!" << m_equipment.getSeparateur() << m_adr << m_equipment.getSeparateur()  << s << m_equipment.getSeparateur() ;

	for(DataPGMH::Jour j=DataPGMH::Jour::dimanche; j<=DataPGMH::Jour::samedi; j=DataPGMH::Jour(int(j)+1) )
	{
		for ( int k=1; k <= NUM_SLICES_PER_DAY; ++k )
		{
			std::string debut = m_data.getHeureDebut(j, k);
			std::string fin = m_data.getHeureFin(j, k);
			//12:12
			trame << debut.substr(0,2) << debut.substr(3,2) << fin.substr(0,2) << fin.substr(3,2)  ;
		}
		trame << m_equipment.getSeparateur();
	}

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);

	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEtatEcriturePGMH::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite(trameField);
}



//********************************** PGMA **********************************************************
ActionEtatEcriturePGMA::ActionEtatEcriturePGMA( Equipment &equipment, DataPGMA data, std::string adr)
	: ActionTRSII( equipment ),
		m_data(data),
		m_adr(adr)
{
}

std::string ActionEtatEcriturePGMA::traceName() const
{
	return "sending Command Write Etat PGMA";
}

Action::Result ActionEtatEcriturePGMA::start()
{	
	std::ostringstream trame;
	std::string s;
	m_data.getDirect() ? s="D": s="I";
	trame << ADR_ETAT << "!" << m_equipment.getSeparateur() << m_adr << m_equipment.getSeparateur()  << s << m_equipment.getSeparateur() ;
	
	for(DataPGMA::Mois m=DataPGMA::Mois::janvier; m<=DataPGMA::Mois::decembre; m=DataPGMA::Mois(int(m)+1) )
	{
		DataPGMA::DataMap data = m_data.getInfos();
		ULONG val=0;
		vector<bool>::reverse_iterator rit;
		for(rit=data[m].rbegin() ; rit < data[m].rend(); ++rit)		
		{
			val <<= 1;

			if( *rit)
				val	|= 1;
			else
				val |= 0;
		}
		//00000040
		std::ostringstream oss;
		oss << std::setfill('0') 
			<< std::setw(8)
			<< std::uppercase
			<< std::hex << val;
		trame << oss.str() << m_equipment.getSeparateur();	 
	}

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEtatEcriturePGMA::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite(trameField);
}


//****************************************  Optimiseur ****************************************************
ActionEtatEcritureOPTIMI::ActionEtatEcritureOPTIMI( Equipment &equipment, const std::string& trame, const std::string& adr)
	: ActionTRSII( equipment ),
		m_trame(trame),
		m_adr(adr)
{
}

std::string ActionEtatEcritureOPTIMI::traceName() const
{
	return "sending Command Write Etat OPTIMI";
}

Action::Result ActionEtatEcritureOPTIMI::start()
{
	std::ostringstream trame;
	std::string s;
	trame << ADR_ETAT << "!" << m_equipment.getSeparateur() << m_adr << m_equipment.getSeparateur() << m_trame << m_equipment.getSeparateur();

	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionEtatEcritureOPTIMI::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite(trameField);
}

} }

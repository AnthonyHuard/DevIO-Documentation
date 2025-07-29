//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionWritePlanning.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "ActionEtat.h"

namespace DevIO { namespace TrsIIIE {


// class ActionWritePlanning

ActionWritePlanning::ActionWritePlanning(Equipment & equipment, const char * planningFileName)
	: Action( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
	, m_trameOptimi("")
{
}

USHORT ActionWritePlanning::status() const
{
	return m_status;
}

std::string ActionWritePlanning::traceName() const
{
	return "writing planning";
}
//******************************************************
Action::Result ActionWritePlanning::startSubA()
{
	//***** DOMINNO ********************************
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		DataMap::iterator it=m_data.begin();
		if(it != m_data.end() )
		{
			std::string adr = (*it).first;
			if( (*it).second.getType()==Data::Type::PGMH )
			{
				DataPGMH data = (*it).second.getDataPGMH();
				m_data.erase(it);
				m_actionEtatEcriturePGMH.reset( new ActionEtatEcriturePGMH(m_equipment, data, adr.substr(adr.find("H")+2)) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriturePGMH) );
			}
			else if( (*it).second.getType()==Data::Type::PGMA )
			{
				DataPGMA data = (*it).second.getDataPGMA();
				m_data.erase(it);
				m_actionEtatEcriturePGMA.reset( new ActionEtatEcriturePGMA(m_equipment, data, adr.substr(adr.find("A")+2)) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriturePGMA) );
			}
			else if( (*it).second.getType()==Data::Type::OPTIMI )
			{
				DataOptimi data = (*it).second.getDataOptimi();
				m_data.erase(it);
				m_actionEtatEcritureOPTIMI.reset( new ActionEtatEcritureOPTIMI(m_equipment, data.getTrameToWrite(), adr.substr(adr.find("O")+2)) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcritureOPTIMI) );
			}
		}
		else
			return Completed;
	}
	//************* EASY ************************
	if(m_equipment.getTypeEquipement()== EQU_EASY)
	{
		m_actionWritePlanningEasy.reset( new ActionWritePlanningEasy(m_equipment, m_fileOrder) );
		return startSubAction( castDevIOSharedPtr(m_actionWritePlanningEasy) );
	}
	//**************** CLIP   *******************
	if(m_equipment.getTypeEquipement()== EQU_CLIP)
	{
		m_actionWritePlanningClip.reset( new ActionWritePlanningClip(m_equipment, m_fileOrder ));
		return startSubAction( castDevIOSharedPtr(m_actionWritePlanningClip) );
	}
	return Failed;
}
//****************************************
Action::Result ActionWritePlanning::start()
{
	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), FALSE);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Le fichier :  %s") %m_planningFileName;
	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	if( m_equipment.getTypeEquipement()== EQU_CLIP || m_equipment.getTypeEquipement()== EQU_EASY )
	{
		return startSubA();
	}

	planning = m_fileOrder->pFirstPlanning;
	
	if ( !parseAll( planning ) )
		return Failed;

		return startSubA();

	return Completed;
}
//******************************************************************************
Action::Result ActionWritePlanning::processEvent(const EventEndSubAction & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if ( event.result == Failed )
	{
		return Failed;
	}
	//****** CLIP ************
	if(m_actionWritePlanningClip.get())
	{
		m_actionWritePlanningClip.reset();
		return Completed;
	}

	//****** EASY ************
	if(m_actionWritePlanningEasy.get())
	{
		m_actionWritePlanningEasy.reset();	
		return Completed;
	}
	// *************** DOMINNO *********************
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		if( m_actionEtatEcritureOPTIMI.get())
		{
			m_actionEtatEcritureOPTIMI.reset();
			return startSubA();
		}

		if( m_actionEtatEcriturePGMA.get())
		{
			m_actionEtatEcriturePGMA.reset();
			return startSubA();
		}

		if( m_actionEtatEcriturePGMH.get())
		{
			m_actionEtatEcriturePGMH.reset();
			return startSubA();
		}
	}

	return Completed;
}
//******************************** ALL Planning *********************
bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_PLANNING planning)
{
	while ( planning )
	{
		if ( !parse(planning) )
			return false;
		planning = planning->pNextPlanning;
	}

	return true;
}
//*********************** 1 Planning *******************************
bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_PLANNING planning)
{
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		Data data;
		std::string adr( planning->achAddress );
		m_data[adr] = data;
		m_data[adr].setAdr(adr);

		std::istringstream iss(planning->achOffPeriodValue);
		int direct; iss >> direct;

		
		PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;

		if ( !parseAll(day, adr) )
			return false;
		//****** Optimiseur **********
		if( m_data[adr].getType() == Data::Type::OPTIMI && m_equipment.getTypeEquipement()== EQU_DOMINNO)
		{
			m_trameOptimi += "_";
			m_trameOptimi += planning->achOffPeriodValue; //Code Verrou
			m_data[adr].getDataOptimi().setTrameToWrite(m_trameOptimi);
			m_trameOptimi ="";
			return true;
		}

		else if( m_data[adr].getType() == Data::Type::PGMA )
		{			
			m_data[adr].getDataPGMA().setDirect(direct ? false:true);
			initPGMH(m_data[adr].getDataPGMA());
		}
		else if( m_data[adr].getType() == Data::Type::PGMH )
		{
			m_data[adr].getDataPGMH().setDirect(direct ? false:true);
		}

		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = planning->pFirstExceptionPeriod;
		

		if ( !parseAll(exceptionPeriod, adr) )
			return false;

		return true;
	 }
	
	return false;
}
//******************** All Days *******************************************
bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_DAY day, std::string adr)
{
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		if( day )
		{
			if( adr.find("H") != std::string::npos)
				m_data[adr].setType(Data::Type::PGMH);
			if( adr.find("A") != std::string::npos)
				m_data[adr].setType(Data::Type::PGMA);
			if( adr.find("O") != std::string::npos)
				m_data[adr].setType(Data::Type::OPTIMI);
		}

	}

	while ( day )
	{
		if ( !parse(day, adr) )
			return false;

		day = day->pNextDay;
	}

	return true;
}
//******************** 1 Day  *******************************************
bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_DAY day, std::string adr)
{
	
	PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;
	
	if( ! timePeriod)
	{
		return true;
	}

	else if ( !parseAll(timePeriod, day->eIDDay, adr) )
			return false;

	return true;
}
//************************* All Period **********************************************************************************
bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, E_DEVIO_TIME_ZONE_ID_DAY eday, std::string adr)
{
	while ( timePeriod )
	{
		if ( !parse(timePeriod, eday, adr) )
			return false;

		timePeriod = timePeriod->pNextTimePeriod;
	}
	
	if( m_equipment.getTypeEquipement()== EQU_DOMINNO && m_data[adr].getType() == Data::Type::OPTIMI)
	{
		if( m_firstCouple.length() && m_secondCouple.length() && m_thirdCouple.length()
			&& m_fourthCouple.length() && m_fifthCouple.length() && m_sixthCouple.length() )
		{
			m_trameOptimi  += m_firstCouple; 
			m_trameOptimi  += m_secondCouple; 
			m_trameOptimi  += m_thirdCouple; 
			m_trameOptimi  += m_fourthCouple; 
			m_trameOptimi  += m_fifthCouple; 
			m_trameOptimi  += m_sixthCouple;

			m_firstCouple = "";
			m_secondCouple = "";
			m_thirdCouple = "";
			m_fifthCouple = "";
			m_sixthCouple = "";
		}
		else
			return false;
	}
	return true;
}
// ******************** Periode Optimiseur  *************************************
std::string ActionWritePlanning::parsePeriodeOptimi ( USHORT heure, USHORT minute)
{
	std::ostringstream oss;
	if(heure != 99)
	{
		oss << std::setfill('0') << std::setw(2) << heure;
	}
	else 
	{
		oss << "FF";
	}

	if(minute != 99)
	{
		oss << std::setfill('0') << std::setw(2) << minute;
	}
	else 
	{
		oss << "FF";
	}
	return oss.str();
}

//******************************** 1 Periode **************************************************************************
bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, E_DEVIO_TIME_ZONE_ID_DAY eday, std::string adr)
{
	std::ostringstream oss;
	//****** Optimiseur *******
	if( adr.find("O") != std::string::npos && m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		if(strcmp(timePeriod->achName, "Relance_Coupure") == 0 )
		{
			m_firstCouple = parsePeriodeOptimi(timePeriod->usStartHour, timePeriod->usStartMinute);
			m_fifthCouple =  parsePeriodeOptimi(timePeriod->usStopHour, timePeriod->usStopMinute);
		}
		//test = "Couple 3_4";
		else if(strcmp(timePeriod->achName, "Intermittance") == 0) 
		{
			m_thirdCouple = parsePeriodeOptimi(timePeriod->usStartHour, timePeriod->usStartMinute);
			m_fourthCouple =  parsePeriodeOptimi(timePeriod->usStopHour, timePeriod->usStopMinute);

		}
		//test = "Couple 5_6";
		else if(strcmp(timePeriod->achName, "Occupation") == 0) 
		{
			m_secondCouple =  parsePeriodeOptimi(timePeriod->usStartHour, timePeriod->usStartMinute);
			m_sixthCouple =  parsePeriodeOptimi(timePeriod->usStopHour, timePeriod->usStopMinute);

		}
		return true;
	}
	
	if( timePeriod->usStartHour < 24 )
		oss << std::setfill('0') << std::setw(2) << timePeriod->usStartHour;
	else if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss <<"FF";
	
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss << ":";
		
	if( timePeriod->usStartMinute < 60 )
		oss << std::setfill('0') << std::setw(2) << timePeriod->usStartMinute;
	else if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss <<"FF";
	

	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss << "-";
		
	if( timePeriod->usStopHour < 24 )
		oss << std::setfill('0') << std::setw(2) << timePeriod->usStopHour;
	else if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss <<"FF";
	
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)	
		oss << ":";
		
	if( timePeriod->usStopMinute < 60 )
		oss << std::setfill('0') << std::setw(2) << timePeriod->usStopMinute;
	else if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		oss<<"FF";
	
	// ******************** PGMH DMINNO *************
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
		m_data[adr].setDataPGMHsetHeure( (DataPGMH::Jour)eday, oss.str() );

	return true;
}
//************************ All Exceptions Periode ****************************************************
bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, std::string adr)
{
	while ( exceptionPeriod )
	{
		if ( !parse(exceptionPeriod, m_data[adr].getDataPGMA() ) )
			return false;

		exceptionPeriod = exceptionPeriod->pNextExceptionPeriod;
	}

	return true;
}
// *********************************** 1 Exception Periode *******************************************
bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, DataPGMA & dataPGMA)
{
	// ***** DOMINNO PGMA ******************************
	if(m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		for(int i=exceptionPeriod->usStartMonth; i<=exceptionPeriod->usStopMonth; ++i)
		{
			int nbDay=0;
			switch( (DataPGMA::Mois)i )
			{
			case DataPGMA::Mois::janvier:
			case DataPGMA::Mois::mars:
			case DataPGMA::Mois::mai:
			case DataPGMA::Mois::juillet:
			case DataPGMA::Mois::aout:
			case DataPGMA::Mois::octobre:
			case DataPGMA::Mois::decembre:
				nbDay=31;
				break;
			case DataPGMA::Mois::avril:
			case DataPGMA::Mois::juin:
			case DataPGMA::Mois::septembre:
			case DataPGMA::Mois::novembre:
				nbDay=30;
				break;
			case DataPGMA::Mois::fevrier:
				nbDay=29;
				break;
			}

			for(int j=1; j<=nbDay; ++j)
			{
				if( j>=exceptionPeriod->usStartDay && j<=exceptionPeriod->usStopDay )
					dataPGMA.setInfo( (DataPGMA::Mois)i, j-1, !dataPGMA.getDirect() );
			}
		}
		return true;
	}

	return true;
}
//*****************************************************
void ActionWritePlanning::initPGMH(DataPGMA & dataPGMA)
{
	for(DataPGMA::Mois m=DataPGMA::Mois::janvier; m<=DataPGMA::Mois::decembre; m=DataPGMA::Mois(int(m)+1) )
	{
		int j=0;
		switch(m)
		{
		case DataPGMA::Mois::janvier:
		case DataPGMA::Mois::mars:
		case DataPGMA::Mois::mai:
		case DataPGMA::Mois::juillet:
		case DataPGMA::Mois::aout:
		case DataPGMA::Mois::octobre:
		case DataPGMA::Mois::decembre:
			j=31;
			break;
		case DataPGMA::Mois::avril:
		case DataPGMA::Mois::juin:
		case DataPGMA::Mois::septembre:
		case DataPGMA::Mois::novembre:
			j=30;
			break;
		case DataPGMA::Mois::fevrier:
			j=29;
			break;
		}

		for(int i=0; i!=j; ++i)
			dataPGMA.setInfo( m, dataPGMA.getDirect() );
	}
}

} }

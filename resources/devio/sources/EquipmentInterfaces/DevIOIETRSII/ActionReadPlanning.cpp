//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionReadPlanning.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "ActionEtat.h"
#include "ActionPB.h"
#include "Data.h"
#include "Interface.h"


namespace DevIO { namespace TrsIIIE {

//  class ActionReadPlanning
	ActionReadPlanning::ActionReadPlanning(Equipment & equipment, const char * planningFileName, std::string adrInfos)
	: Action( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
	, m_adrInfos( adrInfos )
	, m_numBoucle(1)
{
}

USHORT ActionReadPlanning::status() const
{
	return m_status;
}

std::string ActionReadPlanning::traceName() const
{
	return "Begin reading planning";
}

Action::Result ActionReadPlanning::start()
{
	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), TRUE);

	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;

		return Failed;
	}
	// *************************** Start ReadPlanning for DOMINNO **************************************
	if (m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		if( !createListeAdr() )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters")
			% m_equipment.id;
			return Failed;
		}

		if( !m_adrH.empty() )
		{
			std::istringstream iss(m_adrH.back());
			m_adrH.pop_back();
			int i; iss >> i;

			m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
			return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
		}

		if( !m_adrA.empty() )
		{
			std::istringstream iss(m_adrA.back());
			m_adrA.pop_back();
			int i; iss >> i;

			m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
			return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
		}

		if( !m_adrO.empty() )
		{
			std::istringstream iss(m_adrO.back()); 
			m_adrO.pop_back();
			int i; iss >> i;

			m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
			return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
		}
	}
	//*************************    Start ReadPlanning for CLIP ************************************************************
    if (m_equipment.getTypeEquipement()== EQU_CLIP)
	{
		m_actionReadPb.reset( new ActionReadPb(m_equipment,m_numBoucle) );
		return startSubAction( castDevIOSharedPtr(m_actionReadPb) );
	}
	//  *************************   Start ReadPlanning for EASY ************************************************************
	if (m_equipment.getTypeEquipement()== EQU_EASY)
	{
		m_ressClass.clear();
		m_actionReadRessL.reset( new ActionReadRessL(m_equipment, m_ressClass, "340") );
		return startSubAction( castDevIOSharedPtr(m_actionReadRessL) );
	}
	return Failed;
}

//*****************************************************************************
Action::Result ActionReadPlanning::processEvent(const EventEndSubAction & event)
{
	if(event.result==Failed)
	{
		return Failed;
	}
	// ***** For CLIP  PB ******
	if( m_actionReadPb.get())
	{
		saveDataPb(m_actionReadPb->getDataPb());
		m_actionReadPb.reset();
		//  4 lists of Planning
		if (m_numBoucle < 4 )
		{
			m_numBoucle++;
			m_actionReadPb.reset( new ActionReadPb(m_equipment,m_numBoucle) );
			return startSubAction( castDevIOSharedPtr(m_actionReadPb) );
		}
		else
		{	//  Send PE? Request 
			m_numBoucle=1;
			m_actionReadPe.reset( new ActionReadPe(m_equipment,m_numBoucle) );
			return startSubAction( castDevIOSharedPtr(m_actionReadPe) );
		}
	}
	//  ****** Receive PE= ..******
	if( m_actionReadPe.get())
	{
		saveDataPe(m_actionReadPe->getDataPe());
		m_actionReadPe.reset();
		//2 lists of Exeptions
		if(m_numBoucle < 2 )
		{
			m_numBoucle++;
			m_actionReadPe.reset( new ActionReadPe(m_equipment,m_numBoucle) );
			return startSubAction( castDevIOSharedPtr(m_actionReadPe) );
		}
		//******** Finish ====> Lunch CreateFileClip ********
		saveDataPePb();
		return createFileClip();
	}
	//  ****** For EASY : RESSL =..*********
	if( m_actionReadRessL.get())
	{
		if (m_actionReadRessL->typeResource() == "340")
		{
			m_actionReadRessL.reset(new ActionReadRessL(m_equipment, m_ressClass, "341"));
			return startSubAction(castDevIOSharedPtr(m_actionReadRessL));
		}

		m_actionReadRessL.reset();

		m_ressClassIt = m_ressClass.begin(); // Chercher le premier planning quotidien ou hebdomadaire 
		if (m_ressClassIt != m_ressClass.end())
		{
			m_numRess = m_ressClassIt->first;

			m_actionReadEress.reset(new ActionReadEress(m_equipment, m_numRess, m_ressClassIt->second, m_fileOrder));  // Eress ? Request pour le premier planning
			return startSubAction(castDevIOSharedPtr(m_actionReadEress));
		}
	}
	// ******* ERESS = .********
	if(m_actionReadEress.get())
	{
		m_actionReadEress.reset();

		if ( DevIOTimeZoneWriteFile( m_planningFileName.c_str(), m_fileOrder.get() ) != DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
				% m_equipment.id
				% m_planningFileName;
			return Failed;
		}
		// On recherche le Planning suivant

		++m_ressClassIt;

		if (m_ressClassIt != m_ressClass.end())
		{
			m_numRess = m_ressClassIt->first;
			m_actionReadEress.reset(new ActionReadEress(m_equipment, m_numRess, m_ressClassIt->second, m_fileOrder));
			return startSubAction(castDevIOSharedPtr(m_actionReadEress));
		}
	}
	//  ****** Read Planning for DOMINNO ***********
	if (m_equipment.getTypeEquipement()== EQU_DOMINNO)
	{
		if (m_actionEtatLecture.get())
		{
			saveDataDominno(m_actionEtatLecture->getDataEtat());
			m_actionRess.reset(new ActionRess(m_equipment, m_actionEtatLecture->numInfo(), 1));
			m_actionEtatLecture.reset();

			return startSubAction(castDevIOSharedPtr(m_actionRess));
		}
		if(m_actionRess.get())
		{
			saveMnemoDominno(m_actionRess->getDataRess());
			m_actionRess.reset();

			if( m_adrA.empty() && m_adrH.empty() && m_adrO.empty() )
			{
				createFile();
				return Completed;
			}

			if( !m_adrH.empty() )
			{
				std::istringstream iss(m_adrH.back()); 
				m_adrH.pop_back();
				int i; iss >> i;

				m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
			}

			if( !m_adrA.empty() )
			{
				std::istringstream iss(m_adrA.back()); 
				m_adrA.pop_back();
				int i; iss >> i;

				m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
			}

			if( !m_adrO.empty() )
			{
				std::istringstream iss(m_adrO.back()); 
				m_adrO.pop_back();
				int i; iss >> i;

				m_actionEtatLecture.reset( new ActionEtatLecture(m_equipment, i, 1) );
				return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
			}
		}
	}
	return Completed;
}
//********************************* Create File << DOMINNO >>*****************************
bool ActionReadPlanning::createListeAdr()
{	//Axx Hxx
	size_t found;
	found=m_adrInfos.find("H");

	while (found!=std::string::npos)
	{
		size_t found2 = m_adrInfos.substr(found).find(" ");

		if( found2 != std::string::npos )
			m_adrH.push_back(m_adrInfos.substr(found+1,found2-1));
		else
			m_adrH.push_back(m_adrInfos.substr(found+1,m_adrInfos.size()-(found+1)));

		found=m_adrInfos.find("H",found+1);
	}

	found=m_adrInfos.find("A");

	while (found!=std::string::npos)
	{
		size_t found2 = m_adrInfos.substr(found).find(" ");

		if( found2 != std::string::npos )
			m_adrA.push_back(m_adrInfos.substr(found+1,found2-1));
		else
			m_adrA.push_back(m_adrInfos.substr(found+1,m_adrInfos.size()-(found+1)));

		found=m_adrInfos.find("A",found+1);		
	}

	found=m_adrInfos.find("O");

	while (found!=std::string::npos)
	{
		size_t found2 = m_adrInfos.substr(found).find(" ");

		if( found2 != std::string::npos )
			m_adrO.push_back(m_adrInfos.substr(found+1,found2-1));
		else
			m_adrO.push_back(m_adrInfos.substr(found+1,m_adrInfos.size()-(found+1)));

		found=m_adrInfos.find("O",found+1);		
	}

	if( m_adrA.empty() && m_adrH.empty() && m_adrO.empty() )
		return false;

	return true;
}
//**************************************************
template <class CharArray>
void setId(unsigned short id, CharArray&  charArray)
{
	std::ostringstream osId;
	osId << id;
	osId.str().copy( charArray, sizeof(charArray) - 1 );
}
// ***************************  Decode PlanningDay for DOMINNO ************************************
PDEVIO_TIME_ZONE_DAY ActionReadPlanning::decodePlanningDay( DataPGMH & dataH, DataPGMH::Jour jour )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;

	for ( int k=1; k <= NUM_SLICES_PER_DAY; ++k )
	{ 
		std::string debut = dataH.getHeureDebut(jour, k);
		std::string fin = dataH.getHeureFin(jour, k);

		int usStartHour, usStartMinute, usStopHour, usStopMinute;
		std::istringstream iss;

		if( debut!="FF:FF" && debut != "" )
		{
			iss.clear(); 
			iss.str(debut.substr(0,2)); iss>>usStartHour;
			iss.clear(); 
			iss.str(debut.substr(3,2)); iss>>usStartMinute;
		}
		else
		{
			usStartHour=99; usStartMinute=99;
		}

		if( fin!="FF:FF" && fin != "" )
		{
			iss.clear(); 
			iss.str(fin.substr(0,2)); iss>>usStopHour;
			iss.clear(); 
			iss.str(fin.substr(3,2)); iss>>usStopMinute;
		}
		else
		{
			if( debut!="FF:FF" && debut != "" )
			{
				usStopHour=23;
				usStopMinute=59;
			}
			else
			{
				usStopHour=99;
				usStopMinute=99;
			}
		}

		if ( dayPtr.get() == 0)
		{
			dayPtr.put() = DevIOTimeZoneAllocDay();
		}
	
		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

		DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
		setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

		std::ostringstream timePeriodName;
		timePeriodName << ( k + 1 );
		strcpy((PSZ)timePeriod->achName, timePeriodName.str().c_str());

		timePeriod->usStartHour = usStartHour;
		timePeriod->usStartMinute = usStartMinute;
		timePeriod->usStopHour = usStopHour;
		timePeriod->usStopMinute = usStopMinute;
		
		strcpy((PSZ)timePeriod->achInPeriodValue, dataH.getDirect() ? "1":"0");
	}
	return dayPtr.release();
}
//********************************** OPTIMISEUR DOMINNO **************************************************
PDEVIO_TIME_ZONE_DAY ActionReadPlanning::decodePlanningDayOPTIMI( DataOptimi & dataO, DataPGMH::Jour jour )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;
	std::map< DataPGMH::Jour, std::vector<DataOptimi::HORODATE> >  data = dataO.getHoro();
	std::map< DataPGMH::Jour, std::vector<DataOptimi::HORODATE> >::iterator it;

	for ( int k=1; k <= NUM_SLICES_PER_DAY; ++k )
	{ 
		if( data.count( jour ) > 0 )
		{
			std::string timePeriodName, debut, fin;
			it = data.find(jour);
			DataOptimi::HORODATE horo = (*it).second.back();
		
			switch(k)
			{
			case 1:
				debut = horo.dRelance;			// heure de debut de periode === HEURE DEBUT RELANCE
				fin = horo.dRechCoupureH ;			// heure de fin de la periode === HEURE DEBUT OCCUPATION
				timePeriodName = "Relance_Coupure";	// Nome de la periode "Couple 1_2"
				break;
			case 2:
				debut = horo.dIntermittence;	// heure de debut de periode === HEURE DEBUT INTERMITTANCE
				fin = horo.fIntermittence;		// heure de fin de la periode === HEURE FIN INTERMITTANCE
				timePeriodName = "Intermittance";	// Nome de la periode "Couple 3_4"
				break;
			case 3 :
				debut= horo.dOccupation;		// heure de debut de periode === HEURE DEBUT RECHERCHE COUPURE
				fin = horo.fOccupation;			// heure de fin de la periode === HEURE FIN OCCUPATION
				timePeriodName = "Occupation";	// Nome de la periode "Couple 5_6"
				break;
		
			default:
				timePeriodName ="";
				break;
			}

			int usStartHour, usStartMinute, usStopHour, usStopMinute;
			std::istringstream iss;

			if( debut!="FFFF" && debut != "" )
			{
				iss.clear(); 
				iss.str(debut.substr(0,2)); iss>>usStartHour;
				iss.clear(); 
				iss.str(debut.substr(2,2)); iss>>usStartMinute;
			}
			else
			{
				usStartHour=99; usStartMinute=99;
			}
			if( fin!="FFFF" && fin != "" )
			{
				iss.clear(); 
				iss.str(fin.substr(0,2)); iss>>usStopHour;
				iss.clear(); 
				iss.str(fin.substr(2,2)); iss>>usStopMinute;
			}
			else
			{
				if( debut!="FFFF" && debut != "" )
				{
					usStopHour=23;
					usStopMinute=59;
				}
				else
				{
					usStopHour=99;
					usStopMinute=99;
				}
			}

			if ( dayPtr.get() == 0)
			{
				dayPtr.put() = DevIOTimeZoneAllocDay();
			}
	
			DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

			DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
			setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

			strcpy((PSZ)timePeriod->achName, timePeriodName.c_str());

			timePeriod->usStartHour = usStartHour;
			timePeriod->usStartMinute = usStartMinute;
			timePeriod->usStopHour = usStopHour;
			timePeriod->usStopMinute = usStopMinute;
			
			strcpy((PSZ)timePeriod->achInPeriodValue,dataO.getVerrou() ? "1" : "0"); // PeriodeValue == MODE VERROU (1 ou 0)
		}
	}
	return dayPtr.release();
}
//**********************************************************************************
PDEVIO_TIME_ZONE_DAY decodePlanningDayException( bool direct, bool trancheDay=false )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;
	dayPtr.put() = DevIOTimeZoneAllocDay();

	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

	DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
	setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

	std::ostringstream timePeriodName;
	timePeriodName << 1 ;
	strcpy((PSZ)timePeriod->achName, timePeriodName.str().c_str());

	timePeriod->usStartHour = 0;
	timePeriod->usStartMinute = 0;

	if( trancheDay )
	{
		timePeriod->usStopHour = 0;
		timePeriod->usStopMinute = 0;
	}
	else
	{
		timePeriod->usStopHour = 23;
		timePeriod->usStopMinute = 59;
	}
	strcpy((PSZ)timePeriod->achInPeriodValue, direct ? "1":"0");

	return dayPtr.release();
}
//************************************** ExceptionPeriod  ********************************************************************************
void ActionReadPlanning::ExceptionPeriod(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, int periode, int startM, int startD, int stopM, int stopD, bool direct)
{
	DevIO::kit::TimeZone::ExceptionPeriodAutoPtr exceptionPeriodPtr( DevIOTimeZoneAllocExceptionPeriod() );
									
	DevIOTimeZoneAddExceptionPeriod( planningPtr.get(), exceptionPeriodPtr.release() );

	exceptionPeriodPtr->usStartMonth = startM;
	exceptionPeriodPtr->usStartDay = startD;
	exceptionPeriodPtr->usStartHour = 0;
	exceptionPeriodPtr->usStartMinute = 0;
	exceptionPeriodPtr->usStopMonth = stopM;
	exceptionPeriodPtr->usStopDay = stopD;	
	exceptionPeriodPtr->usStopHour = 0;
	exceptionPeriodPtr->usStopMinute = 0;	

	setId( planningPtr.get()->usNbExceptionPeriods, exceptionPeriodPtr->achIDExceptionPeriod );

	std::ostringstream exceptionPeriodName;
	exceptionPeriodName << "periode_" << periode;
	strcpy((PSZ)exceptionPeriodPtr->achName, exceptionPeriodName.str().c_str());
	
	PlanningDay fullWeek[ WEEK_DAY_NUMBER ];
	PlanningDay *days = fullWeek;
	DevIO::kit::TimeZone::DayAutoPtr dayPtr2( decodePlanningDayException( direct ) );

	DevIOTimeZoneAddExceptionPeriodDay( exceptionPeriodPtr.get(), dayPtr2.release() );
	
	dayPtr2->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
}
 //******************************* DOMINNO  CREATE FILE  **************************************************
Action::Result ActionReadPlanning::createFile()
{
	createListeAdr();
	///////////// PGMH ////////////////////////////////////////
	if( !m_adrH.empty() )
	{	
		std::list<std::string>::iterator itAdr;
		int i;
	
		for(i=1,itAdr=m_adrH.begin(); itAdr!=m_adrH.end();++itAdr,++i)
		{
			std::string adr;
			adr = "H_";
			adr += *itAdr;

			if( m_dataH.count( *itAdr ) > 0 )
			{
				DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
				DataMap::iterator it;
				it = m_dataH.find(*itAdr);

				if( it != m_dataH.end() )
				{
					if( (*it).second.getType() == Data::PGMH )
					{
						strcpy((PSZ)planningPtr->achIDPlanning, (*itAdr).c_str());
						strcpy((PSZ)planningPtr->achName, (*it).second.getMnemo().c_str());
						strcpy((PSZ)planningPtr->achAddress, adr.c_str());
						strcpy((PSZ)planningPtr->achOffPeriodValue, (*it).second.getDataPGMH().getDirect() ? "0":"1");

						for ( int j = 0; j < 7; ++j )
						{
							DevIO::kit::TimeZone::DayAutoPtr day( decodePlanningDay( (*it).second.getDataPGMH(), (DataPGMH::Jour)j ) );

							if ( day.get() )
							{
								day->eIDDay=(e_DevIOTimeZoneIdDay)j;
								DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );
							}
						}

						DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );
					}
				}
			}
		}
		m_adrH.clear();
	}
	/////////////////////////////// OPTIMISEUR /////////////////////////
	if( !m_adrO.empty() )
	{	
		std::list<std::string>::iterator itAdr;
		int i;

		for(i=1,itAdr=m_adrO.begin(); itAdr!=m_adrO.end();++itAdr,++i)
		{
			std::string adr;
			adr = "O_";
			adr += *itAdr;

			if( m_dataO.count( *itAdr ) > 0 )
			{
				DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
				DataMap::iterator it;
				it = m_dataO.find(*itAdr);

				if( it != m_dataO.end() )
				{
					if( (*it).second.getType() == Data::OPTIMI )
					{
						strcpy((PSZ)planningPtr->achIDPlanning, (*itAdr).c_str());
						strcpy((PSZ)planningPtr->achName, (*it).second.getMnemo().c_str());
						strcpy((PSZ)planningPtr->achAddress, adr.c_str());
						strcpy((PSZ)planningPtr->achOffPeriodValue, (*it).second.getDataOptimi().getVerrou() ? "1" : "0");

						for ( int j = 0; j < 7; ++j )
						{
							DataOptimi dataOp = (*it).second.getDataOptimi();
							DevIO::kit::TimeZone::DayAutoPtr day( decodePlanningDayOPTIMI(dataOp , (DataPGMH::Jour)j ) );
							if ( day.get() )
							{
								day->eIDDay=(e_DevIOTimeZoneIdDay)j;
								DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );
							}
						}

						DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );
					}
				}
			}
		}
		m_adrO.clear();
	}
	//////////////////////////// PGMA //////////////////////////////////////////
	if( !m_adrA.empty() )
	{		
		std::list<std::string>::iterator itAdr;
		int i;
		for(i=1,itAdr=m_adrA.begin(); itAdr!=m_adrA.end();++itAdr,++i)
		{
			std::string adr;
			adr = "A_";
			adr += *itAdr;
			if( m_dataA.count( *itAdr ) > 0 )
			{
				DataMap::iterator it;
				it = m_dataA.find( *itAdr );

				if( it != m_dataA.end() )
				{
					if( (*it).second.getType() == Data::PGMA )
					{
						DataPGMA dataA = (*it).second.getDataPGMA();

						DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
						strcpy((PSZ)planningPtr->achName, (*it).second.getMnemo().c_str());
						strcpy((PSZ)planningPtr->achAddress, adr.c_str());
						strcpy((PSZ)planningPtr->achIDPlanning, (*itAdr).c_str());
						strcpy((PSZ)planningPtr->achOffPeriodValue, dataA.getDirect() ? "0":"1");

						DevIO::kit::TimeZone::DayAutoPtr day( decodePlanningDayException(dataA.getDirect(), true) );
						day->eIDDay=DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
						DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );


						DataPGMA::DataMap dataMap = dataA.getInfos();
						bool direct= dataA.getDirect();		
						int periode=1;
						DataPGMA::Mois fvMonth=DataPGMA::Mois::janvier;

						for(DataPGMA::Mois m=DataPGMA::Mois::janvier; m<=DataPGMA::Mois::decembre; m=DataPGMA::Mois(int(m)+1) )
						{														
							size_t j = 0, fvDay = 0;
							bool vDay;

							for ( j=0; j < dataMap[m].size(); j++)
							{
								if( dataMap[m][j] != direct && fvDay == 0)									
								{
									vDay=dataMap[m][j];
									fvMonth = m;
									fvDay=j+1;
								}
								else if( dataMap[m][j] == direct && fvDay != 0 )
								{
									ExceptionPeriod(planningPtr, periode++, (int)fvMonth, fvDay, (int)fvMonth, j, !direct);
									fvDay=0;
								}
							}

							if( fvDay != 0 )
							{
								ExceptionPeriod(planningPtr, periode++, (int)fvMonth, fvDay, (int)fvMonth, j-1, !direct);
							}
						}

						DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );
					}
				}
			}
		}
		m_adrA.clear();
	}

	if( m_equipment.getTypeEquipement() == EQU_DOMINNO )
	{
		strcpy((PSZ) m_fileOrder.get()->achType, "DOMINNO" );
	}

	m_status = DevIOTimeZoneWriteFile( m_planningFileName.c_str(), m_fileOrder.get() );

	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}
	return Completed;
}

//****************************************    Create File <<  CLIP  >> **********************************************
Action::Result ActionReadPlanning::createFileClip()
{
	
	int periode =0;
	std::map<std::string, DataP> data = m_dataPb;
	std::map<std::string, DataP>::iterator it;
	
	for ( it=data.begin(); it!= data.end(); ++it)
	{
		std::ostringstream oss;
		std::vector<std::string> boucleJour = (*it).second.getBoucleJour();
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
		strcpy((PSZ)planningPtr->achIDPlanning, (*it).first.c_str());
		if( Interface::global().isWit() )
		{
			oss << (*it).second.getRess() << "(PH" << (*it).first << ")"; //NumRess(PH NUM_BOUCLE)
			strcpy((PSZ)planningPtr->achName, oss.str().c_str());
		}
		else
		{
			strcpy((PSZ)planningPtr->achName, (*it).second.getRess().c_str());
		}
		strcpy((PSZ)planningPtr->achOffPeriodValue, "0");
		
		for ( size_t j = 0; j < boucleJour.size(); ++j )
		{
			DevIO::kit::TimeZone::DayAutoPtr day( decodePlanningDayPb( boucleJour[j], j) );
			if ( day.get() )
			{
				day->eIDDay=(e_DevIOTimeZoneIdDay)j;
				DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );
			}
		}
		std::vector<std::string> listExcept = (*it).second.getExceptList();
		
		for (size_t i = 0; i < listExcept.size(); i++)
		{	
			ExceptionPeriodPe(planningPtr, listExcept[i], (i+1), (*it).second.getHDebutFinExcep1(), (*it).second.getHDebutFinExcep1(), true);
		}

		DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );
	}
	
	if( m_equipment.getTypeEquipement() == EQU_CLIP )
	{
		strcpy((PSZ) m_fileOrder.get()->achType, "CLIP" );
	}

	m_status = DevIOTimeZoneWriteFile( m_planningFileName.c_str(), m_fileOrder.get() );

	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;

		return Failed;
	}
	return Completed;
}

//****************************** Ajout des periodes d'exceptiions CLIP  ******************************************************************************
void ActionReadPlanning::ExceptionPeriodPe(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, std::string DateDebutFin, int NumExcept, std::string hDebutFinExcept1, std::string hDebutFinExcept2, bool direct)
{
	DevIO::kit::TimeZone::ExceptionPeriodAutoPtr exceptionPeriodPtr( DevIOTimeZoneAllocExceptionPeriod() );								
	DevIOTimeZoneAddExceptionPeriod( planningPtr.get(), exceptionPeriodPtr.release() );
	int Dm, Fm, Dj, Fj;
	std::istringstream iss;
	
	iss.str(DateDebutFin.substr(0,2)); // jjMMJJMM
	iss >> Dj;
	iss.clear();
	iss.str(DateDebutFin.substr(2,2)); // JJmmJJMM
	iss >> Dm;
	iss.clear();
	iss.str(DateDebutFin.substr(4,2)); //JJMMjjMM
	iss >> Fj;
	iss.clear();
	iss.str(DateDebutFin.substr(6,2)); //JJMMJJmm
	iss >> Fm;
	iss.clear();
	
	exceptionPeriodPtr->usStartMonth = Dm;
	exceptionPeriodPtr->usStartDay = Dj;
	exceptionPeriodPtr->usStartHour = 0;
	exceptionPeriodPtr->usStartMinute = 0;
	exceptionPeriodPtr->usStopMonth = Fm;
	exceptionPeriodPtr->usStopDay = Fj;	
	exceptionPeriodPtr->usStopHour = 0;
	exceptionPeriodPtr->usStopMinute = 0;	

	std::ostringstream exceptionPeriodName;
	
	if(NumExcept > 20)
	{
		NumExcept=NumExcept-20;
		ostringstream oss;
		oss << std::setfill('0') << std::setw(2) <<  NumExcept; // : Pour la listeException 02 =====> on a 20 exception de 21 à 40
		exceptionPeriodName << "List" << 2 << "_Except" << oss.str();
		sprintf(exceptionPeriodPtr->achIDExceptionPeriod ,exceptionPeriodName.str().c_str() );
		strcpy((PSZ)exceptionPeriodPtr->achName, exceptionPeriodName.str().c_str());
	}
	else
	{
		ostringstream oss;
		oss << std::setfill('0') << std::setw(2) <<  NumExcept;
		exceptionPeriodName << "List" << 1 << "_Except" << oss.str();  // Pour la listeException 01 =====> on a 20 exception de 1 à 20
		sprintf(exceptionPeriodPtr->achIDExceptionPeriod ,exceptionPeriodName.str().c_str() );
		strcpy((PSZ)exceptionPeriodPtr->achName, exceptionPeriodName.str().c_str());
	}
	
	PlanningDay fullWeek[ WEEK_DAY_NUMBER ];
	PlanningDay *days = fullWeek;

	if(NumExcept > 20) //Liste Exception N°2
	{
		DevIO::kit::TimeZone::DayAutoPtr dayPtr2( decodePlanningDayExceptionPe( true, hDebutFinExcept2 ) );
		DevIOTimeZoneAddExceptionPeriodDay( exceptionPeriodPtr.get(), dayPtr2.release() );
		dayPtr2->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
	}
	else //Liste Exception N°1
	{
		DevIO::kit::TimeZone::DayAutoPtr dayPtr2( decodePlanningDayExceptionPe( true, hDebutFinExcept1 ) );
		DevIOTimeZoneAddExceptionPeriodDay( exceptionPeriodPtr.get(), dayPtr2.release() );
		dayPtr2->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
	}	
}

//**************************************  Decoder le PlanningDay de PB? *************************************
PDEVIO_TIME_ZONE_DAY ActionReadPlanning::decodePlanningDayPb( std::string heureDebutFin, int jour )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;
	std::string debut = heureDebutFin.substr(0,4); // hhmmHHMM
	std::string fin = heureDebutFin.substr(4,4);// HHMMhhmm
	
	int usStartHour, usStartMinute, usStopHour, usStopMinute;
	std::istringstream iss;

	if( debut!="9999" && debut != "" )
	{
		iss.clear(); 
		iss.str(debut.substr(0,2)); iss >> usStartHour;
		iss.clear(); 
		iss.str(debut.substr(2,2)); iss >> usStartMinute;
	}
	else
	{
		usStartHour=99; usStartMinute=99;
	}

	if( fin!="9999" && fin != "" )
	{
		iss.clear(); 
		iss.str(fin.substr(0,2)); iss >> usStopHour;
		iss.clear(); 
		iss.str(fin.substr(2,2)); iss >> usStopMinute;
	}
	else
	{
		if( debut!="9999" && debut != "" )
		{
			usStopHour=23;
			usStopMinute=59;
		}
		else
		{
			usStopHour=99;
			usStopMinute=99;
		}
	}

	if ( dayPtr.get() == 0)
	{
		dayPtr.put() = DevIOTimeZoneAllocDay();
	}

	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

	DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
	setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

	std::ostringstream timePeriodName;
	timePeriodName << jour;
	strcpy((PSZ)timePeriod->achName, timePeriodName.str().c_str());

	timePeriod->usStartHour = usStartHour;
	timePeriod->usStartMinute = usStartMinute;
	timePeriod->usStopHour = usStopHour;
	timePeriod->usStopMinute = usStopMinute;
	
	strcpy((PSZ)timePeriod->achInPeriodValue,"0");

	return dayPtr.release();
}

//***************************** Decode PlanningDayExeption PE? ******************************************
PDEVIO_TIME_ZONE_DAY ActionReadPlanning::decodePlanningDayExceptionPe( bool direct,std::string hDebutFin )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;
	dayPtr.put() = DevIOTimeZoneAllocDay();

	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

	DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
	setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

	std::ostringstream timePeriodName;
	timePeriodName << 1 ;
	strcpy((PSZ)timePeriod->achName, timePeriodName.str().c_str());
	
	std::string debut = hDebutFin.substr(0,4); //hhmmHHMM
	std::string fin = hDebutFin.substr(4,4); //HHMMhhmm

	int usStartHour, usStartMinute, usStopHour, usStopMinute;
	std::istringstream iss;
	iss.clear(); 
	iss.str(debut.substr(0,2)); iss >> usStartHour;
	iss.clear(); 
	iss.str(debut.substr(2,2)); iss >> usStartMinute;
	iss.clear(); 
	iss.str(fin.substr(0,2)); iss >> usStopHour;
	iss.clear(); 
	iss.str(fin.substr(2,2)); iss >> usStopMinute;

	timePeriod->usStartHour = usStartHour;
	timePeriod->usStartMinute = usStartMinute;
	timePeriod->usStopHour = usStopHour;
	timePeriod->usStopMinute = usStopMinute;

	strcpy((PSZ)timePeriod->achInPeriodValue, direct ? "1":"0");
	return dayPtr.release();
}
//*********************************************************

void ActionReadPlanning::saveDataDominno(DataMap data)
{
	DataMap::iterator it;

	for(it=data.begin(); it!=data.end(); it++)
	{
		if((*it).second.getType() == Data::PGMA)
		{
			m_dataA[(*it).first] = (*it).second;
		}
		else if((*it).second.getType() == Data::PGMH)
		{
			m_dataH[(*it).first] = (*it).second;
		}
		else if((*it).second.getType() == Data::OPTIMI)
		{
			m_dataO[(*it).first] = (*it).second;
		}
	}
}

void ActionReadPlanning::saveMnemoDominno(DataMap data)
{
	DataMap::iterator it;

	for(it=data.begin(); it!=data.end(); it++)
	{
		if((*it).second.getType() == Data::PGMA)
		{
			m_dataA[(*it).first].setMnemo((*it).second.getMnemo());
		}
		else if((*it).second.getType() == Data::PGMH)
		{
			m_dataH[(*it).first].setMnemo((*it).second.getMnemo());
		}
		else if((*it).second.getType() == Data::OPTIMI)
		{
			m_dataO[(*it).first].setMnemo((*it).second.getMnemo());
		}
	}
}

void ActionReadPlanning::saveDataPb(DataP data)
{
	m_dataPb.insert(std::pair<std::string , DataP> (data.getBoucleNum(), data) );	
}

void ActionReadPlanning::saveDataPe(DataP data)
{
	m_dataPe.insert(std::pair<std::string , DataP> (data.getListeNum(), data) );
}

void ActionReadPlanning::saveDataPePb()
{
	std::map<std::string, DataP>::iterator it;
	std::map<std::string, DataP>::iterator it2;

	for(it=m_dataPb.begin(); it!= m_dataPb.end(); it++)
	{
		for(it2=m_dataPe.begin(); it2!= m_dataPe.end(); it2++)
		{
			(*it).second.concatenateExceptList((*it2).second.getExceptList()); //Mettre tout dans m_dataPb
		}
	}
}

}}
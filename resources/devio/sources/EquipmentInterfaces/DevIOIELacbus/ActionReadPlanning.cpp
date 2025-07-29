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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionReadPlanning.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {


// class ActionReadPlanning
ActionReadPlanning::ActionReadPlanning(Equipment & equipment, const char * planningFileName)
	: ActionReadExploitParam( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
	, m_readConfig( false )
	, m_configOk( false )
{
}

USHORT ActionReadPlanning::status() const
{
	return m_status;
}

std::string ActionReadPlanning::traceName() const
{
	return "reading planning";
}

Action::Result ActionReadPlanning::start()
{
	m_status = DevIOTimeZoneReadFileV2(m_planningFileName.c_str(), &m_fileOrder.put(), TRUE, ReadPhV2);
	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	if ( m_equipment.isLacbus() )
	{
		m_actionWriteUI_C_blockA.reset( new ActionWriteUI_C_blockA(m_equipment, true ) );
		return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_blockA ) );
	}
	else
	{
		m_actionReadPlanningSlots.reset( new ActionReadPlanningSlots( m_equipment, *this ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadPlanningSlots ) );
	}
}

Action::Result ActionReadPlanning::processEvent(const EventEndSubAction & event)
{
	//sous-actions Sofbus
	if ( m_actionReadPlanningSlots.get() )
	{
		ActionReadPlanningSlots::Ptr actionReadPlanningSlots = m_actionReadPlanningSlots;
		m_actionReadPlanningSlots.reset();

		if ( m_status == DEVIO_OK && actionReadPlanningSlots->status() == DEVIO_OK )
		{
			if ( m_equipment.isS500() )
			{
				m_actionReadPlanningExceptionsS500.reset( new ActionReadPlanningExceptionsS500( m_equipment, *this ) );
				return startSubAction( castDevIOSharedPtr( m_actionReadPlanningExceptionsS500 ) );
			}
			else
			{
				m_actionReadPlanningExceptionsS50.reset( new ActionReadPlanningExceptionsS50( m_equipment, *this ) );
				return startSubAction( castDevIOSharedPtr( m_actionReadPlanningExceptionsS50 ) );
			}
		}
	}

	if ( m_actionReadPlanningExceptionsS50.get() )
	{
		ActionReadPlanningExceptionsS50::Ptr actionReadPlanningExceptionsS50 = m_actionReadPlanningExceptionsS50;
		m_actionReadPlanningExceptionsS50.reset();

		if ( m_status == DEVIO_OK && actionReadPlanningExceptionsS50->status() == DEVIO_OK )
		{
			// Terminé pour S50
			return decodePlanningS50();
		}
	}

	if ( m_actionReadPlanningExceptionsS500.get() )
	{
		ActionReadPlanningExceptionsS500::Ptr actionReadPlanningExceptionsS500 = m_actionReadPlanningExceptionsS500;
		m_actionReadPlanningExceptionsS500.reset();

		if ( m_status == DEVIO_OK && actionReadPlanningExceptionsS500->status() == DEVIO_OK )
		{
			m_actionReadUniversalSlots.reset( new ActionReadUniversalSlots( m_equipment, *this ) );
			return startSubAction( castDevIOSharedPtr( m_actionReadUniversalSlots ) );
		}
	}

	if ( m_actionReadUniversalSlots.get() )
	{
		ActionReadUniversalSlots::Ptr actionReadUniversalSlots = m_actionReadUniversalSlots;
		m_actionReadUniversalSlots.reset();

		if ( m_status == DEVIO_OK && actionReadUniversalSlots->status() == DEVIO_OK )
		{
			// Terminé pour S500
			if(m_fileOrder.get()->usVersion < 2)
				return decodePlanningS500();
			else
				return decodePlanningS500V2();
		}
	}

	//sous-actions Lacbus
	if ( m_actionWriteUI_C_blockA.get())
	{
		ActionWriteUI_C_blockA::Ptr actionWriteUI_C_Block_A = m_actionWriteUI_C_blockA;
		m_actionWriteUI_C_blockA.reset();

		if ( event.result == Completed )
		{
			if ( actionWriteUI_C_Block_A->isConfig() )
				m_readConfig = true;

			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}

		return Failed;
	}

	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			return Failed;
		}
		else if ( m_readConfig && m_equipment.controlTable().configDataLength )
		{
			if ( !m_ActionReadUI_PL_standby.get() )
				m_ActionReadUI_PL_standby.reset( new ActionReadUI_PL( m_equipment, m_discoveryData ) );
			else
				m_ActionReadUI_PL_standby->restart();

			m_ActionReadUI_PL = m_ActionReadUI_PL_standby;
			m_ActionReadUI_PL_standby.reset();

			return startSubAction( castDevIOSharedPtr( m_ActionReadUI_PL ) );
		}
		else if ( m_readConfig )
		{
			// Traiter les libellés 

			m_readConfig = false;

			// Envoyer la requête de demande de paramètres
			m_actionWriteUI_C_blockA.reset( new ActionWriteUI_C_blockA(m_equipment,false));
			return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_blockA ) );
		}
		else if ( m_equipment.controlTable().summaryDataLength )
		{
			m_ActionReadUI_K.reset( new ActionReadUI_K( m_equipment, *this ) );
			return startSubAction( castDevIOSharedPtr( m_ActionReadUI_K ) );
		}
		else
		{
			if(m_fileOrder.get()->usVersion < 2)
				decodePlanningS500();
			else
				decodePlanningS500V2();
			//on ne doit pas finir par la lecture de la table de controle 
			m_status = DEVIO_NO_DATA;
			return Completed;
		}
	}

	if ( m_ActionReadUI_PL.get() )
	{
		ActionReadUI_PL::Ptr actionReadUI_PL = m_ActionReadUI_PL;
		m_ActionReadUI_PL.reset();
		m_equipment.setStatus( actionReadUI_PL->status() );

		if ( event.result == Completed && m_equipment.controlTable().moreConfigPresent )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			m_ActionReadUI_PL_standby = actionReadUI_PL;
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else
		{
			if(event.result == Completed)
			{
				m_configOk = true;
			}
			m_actionWriteUI_C_blockA.reset( new ActionWriteUI_C_blockA(m_equipment, false ) );
			return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_blockA ) );
		}
	}

	if ( m_ActionReadUI_K.get() )
	{
		ActionReadUI_K::Ptr actionReadUI_K = m_ActionReadUI_K;
		m_ActionReadUI_K.reset();
		m_equipment.setStatus( actionReadUI_K->status() );

		if ( event.result == Completed && m_equipment.controlTable().moreSummaryDataPresent )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else if(event.result == Completed)
		{
			// Terminé pour S500
			if(m_fileOrder.get()->usVersion < 2)
				return decodePlanningS500();
			else
				return decodePlanningS500V2();
		}
		return event.result;
	}

	return Failed;
}

template <class CharArray>
void setCharArray(CharArray & charArray, const std::string & value)
{
	value.copy( charArray, sizeof(charArray) - 1 );
}

template <class CharArray>
void setId(unsigned short id, CharArray & charArray)
{
	std::ostringstream osId;
	osId << id;
	osId.str().copy( charArray, sizeof(charArray) - 1 );
}

PDEVIO_TIME_ZONE_DAY ActionReadPlanning::decodePlanningDay( PlanningDay& day )
{
	DevIO::kit::TimeZone::DayAutoPtr dayPtr;

	for ( int k = 0; k < NUM_SLICES_PER_DAY; ++k )
	{

		if ( dayPtr.get() == 0 )
		{
			dayPtr.put() = DevIOTimeZoneAllocDay();
		}
	
		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );

		DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
		setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );

		std::ostringstream timePeriodName;
		timePeriodName << ( k + 1 );
		setCharArray( timePeriod->achName, timePeriodName.str() );


		timePeriod->usStartHour = day.slices[k].startHour;
		timePeriod->usStartMinute = day.slices[k].startMinute;
		timePeriod->usStopHour = day.slices[k].endHour;
		timePeriod->usStopMinute = day.slices[k].endMinute;
	}
	return dayPtr.release();
}

Action::Result ActionReadPlanning::decodePlanningS50()
{
	size_t i;
	std::vector<bool> normalSlots, replacementSlots;
	for ( i = 0; i < m_planningSlots.size(); ++i )
	{
		normalSlots.push_back( m_planningSlots[ i ].validity != 0 );
		replacementSlots.push_back( false );
	}

	for ( i = 0; i < m_S50Exceptions.size(); ++i )
	{
		ExceptionS50 &exc = m_S50Exceptions[ i ];
		if ( exc.normalSlotNumber != 0 && exc.normalSlotNumber <= m_planningSlots.size() )
		{
			if ( exc.replacementSlotNumber != 0 && exc.replacementSlotNumber <= m_planningSlots.size() )
				normalSlots[ exc.normalSlotNumber - 1 ] = true;
			else
				normalSlots[ exc.normalSlotNumber - 1 ] = false;
		}

		if ( exc.replacementSlotNumber != 0 && exc.replacementSlotNumber <= m_planningSlots.size() )
		{
			replacementSlots[ exc.replacementSlotNumber - 1 ] = true;
			normalSlots[ exc.replacementSlotNumber - 1 ] = false;
		}
	}

	std::vector<PDEVIO_TIME_ZONE_PLANNING> allPlannings;
	USHORT idPlanning = 1;
	for ( i = 0; i < m_planningSlots.size(); ++i )
	{
		PlanningSlot &slot = m_planningSlots[i];

		if ( slot.validity && !replacementSlots[ i ] )
		{
			DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
			allPlannings.push_back( planningPtr.get() );

			std::ostringstream planningName;
			std::ostringstream planningId;

			planningId << (i +1 );
			setCharArray( planningPtr->achIDPlanning, planningId.str() );

			if ( m_configOk )
			{
				std::map<USHORT, std::string>::const_iterator ii = m_discoveryData.weeklyPeriodNames.find( static_cast<unsigned short>(i + 1) );
				if ( ii != m_discoveryData.weeklyPeriodNames.end() )
				{
					planningName << ii->second << "/";
				}
			}
			planningName << ( i + 1 );
			setCharArray( planningPtr->achName, planningName.str() );
			
			for ( int j = 0; j < WEEK_DAY_NUMBER; ++j )
			{
				DevIO::kit::TimeZone::DayAutoPtr day( decodePlanningDay( slot.days[j] ) );

				if ( day.get() )
				{
					DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );
					if ( j == SUNDAY )
						day->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
					else
						day->eIDDay = static_cast<e_DevIOTimeZoneIdDay>(j + 1);
				}
			}

			DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );
			//setId( m_fileOrder->usNbPlannings, allPlannings[i]->achIDPlanning );
		}
		else
			allPlannings.push_back( 0 );
	}


	for ( i = 0; i < m_S50Exceptions.size(); ++i )
	{
		ExceptionS50 &exc = m_S50Exceptions[i];

		USHORT usIDException = 0;
		if ( exc.normalSlotNumber == 0 || exc.normalSlotNumber > m_planningSlots.size() )
			continue;

		if ( exc.start.day != 0 && exc.start.month != 0 && exc.end.day != 0 && exc.end.month != 0 && exc.normalSlotNumber != 0 )
		{
			if ( allPlannings[ exc.normalSlotNumber - 1 ] == 0 )
				continue;

			DevIO::kit::TimeZone::ExceptionPeriodAutoPtr exceptionPeriodPtr( DevIOTimeZoneAllocExceptionPeriod() );

			DevIOTimeZoneAddExceptionPeriod( allPlannings[ exc.normalSlotNumber - 1 ], exceptionPeriodPtr.release() );
			exceptionPeriodPtr->usStartMinute = exc.start.minute;
			exceptionPeriodPtr->usStartHour = exc.start.hour;
			exceptionPeriodPtr->usStartDay = exc.start.day;
			exceptionPeriodPtr->usStartMonth = exc.start.month;
			exceptionPeriodPtr->usStopMinute = exc.end.minute;
			exceptionPeriodPtr->usStopHour = exc.end.hour;
			exceptionPeriodPtr->usStopDay = exc.end.day;
			exceptionPeriodPtr->usStopMonth = exc.end.month;

			setId( allPlannings[ exc.normalSlotNumber - 1 ]->usNbExceptionPeriods, exceptionPeriodPtr->achIDExceptionPeriod );

			std::ostringstream exceptionPeriodName;
			if ( m_configOk )
			{
				std::map<USHORT, std::string>::const_iterator ii = m_discoveryData.universalPeriodNames.find( exc.universalSlotNumber );
				if ( ii != m_discoveryData.universalPeriodNames.end() )
				{
					exceptionPeriodName << ii->second << "/";
				}
				ii = m_discoveryData.weeklyPeriodNames.find( exc.replacementSlotNumber );
				if ( ii != m_discoveryData.weeklyPeriodNames.end() )
				{
					exceptionPeriodName << ii->second << "/";
				}
			}

			if ( exc.universalSlotNumber != (USHORT)-1 )
				exceptionPeriodName << "N" << USHORT(i+1) << "U" << exc.universalSlotNumber << "D" << exc.replacementSlotNumber;
			else
				exceptionPeriodName << "N" << USHORT(i+1) << "D" << exc.replacementSlotNumber;
			setCharArray( exceptionPeriodPtr->achName, exceptionPeriodName.str() );

			USHORT usNbDays = WEEK_DAY_NUMBER;
			PlanningDay fullWeek[ WEEK_DAY_NUMBER ];
			PlanningDay *days = fullWeek;
			if ( exc.replacementSlotNumber != 0 && exc.replacementSlotNumber <= m_planningSlots.size() )
			{
				days = m_planningSlots[ exc.replacementSlotNumber - 1 ].days;
			}
			else if ( exc.replacementSlotNumber == 0 )
			{
				for ( int j = 0; j < WEEK_DAY_NUMBER; ++j )
				{
					days[ j ].slices[ 0 ].endHour = 23;
					days[ j ].slices[ 0 ].endMinute = 59;
				}
			}
			else
			{
				usNbDays = 1;
			}

			for ( int j = 0; j < usNbDays; ++j )
			{
				DevIO::kit::TimeZone::DayAutoPtr dayPtr( decodePlanningDay( days[j] ) );

				DevIOTimeZoneAddExceptionPeriodDay( exceptionPeriodPtr.get(), dayPtr.release() );
				if ( j == SUNDAY )
					dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
				else
					dayPtr->eIDDay = static_cast<e_DevIOTimeZoneIdDay>(j + 1);
			}
		}
	}
	if(m_equipment.isS500())
		strcpy((PSZ) m_fileOrder.get()->achType, "S500");
	else
		strcpy((PSZ) m_fileOrder.get()->achType, "S50");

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


Action::Result ActionReadPlanning::decodePlanningS500V2()
{	
	if(!m_fileOrder.get())
		return Failed;

	PS500_TIME_ZONE_PLANNINGS  pPlannings = S500AllocPlannings();
	if(!pPlannings){m_status = DEVIO_SYSTEM_ERROR; return Failed;}

	m_fileOrder.get()->pPlanningsV2 = pPlannings;
	int i;
	for (i = 0; i < m_planningSlots.size(); ++i )
	{
		PlanningSlot &weeklySlot = m_planningSlots[i];
		if ( weeklySlot.validity )
		{
			PS500_TIME_ZONE_WEEKLY_PERIOD pWeekly= S500AllocWeeklyPeriod();
			if(!pWeekly){m_status = DEVIO_SYSTEM_ERROR; return Failed;}

			pWeekly->usNumber = (USHORT) i+1;
			for ( int j = 0; j < WEEK_DAY_NUMBER; ++j )
			{
				PlanningDay day = weeklySlot.days[j];
				PS500_TIME_ZONE_DAY pDay = S500AllocDay();
				if(!pDay){m_status = DEVIO_SYSTEM_ERROR; return Failed;}

				if ( j == SUNDAY )
					pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
				else
					pDay->eIDDay = static_cast<e_DevIOTimeZoneIdDay>(j + 1);
				for ( int k = 0; k < NUM_SLICES_PER_DAY; ++k )
				{
					PlanningSlice Slice= day.slices[k];
					PS500_TIME_ZONE_TIME_RANGE pTimeRange = S500AllocTimeRange();
					if(!pTimeRange){m_status = DEVIO_SYSTEM_ERROR; return Failed;}

					pTimeRange->usNumber = k+1;
					pTimeRange->usStartHour		= Slice.startHour;
					pTimeRange->usStartMinute	= Slice.startMinute;
					pTimeRange->usStopHour		= Slice.endHour;
					pTimeRange->usStopMinute	= Slice.endMinute;
					S500AddDayTimeRange(pDay,pTimeRange);
				}
				S500AddWeeklyPeriodDay(pWeekly,pDay);
			}
			S500AddWeeklyPeriod(pPlannings,pWeekly);
		}
	}
	for ( i = 0; i < m_universalSlots.size(); ++i )
	{
		UniversalSlot &universalSlot = m_universalSlots[i];
		//if ( universalSlot.start.day != 0 && universalSlot.start.month != 0 && universalSlot.end.day != 0 && universalSlot.end.month)
		if( universalSlot.validity )
		{

			PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversal = S500AllocUniversalPeriod();
			if(!pUniversal){m_status = DEVIO_SYSTEM_ERROR; return Failed;}

			pUniversal->usNumber = i+1;
			pUniversal->usStartDay		= universalSlot.start.day;
			pUniversal->usStartMonth	= universalSlot.start.month;
			pUniversal->usStartHour		= universalSlot.start.hour;
			pUniversal->usStartMinute	= universalSlot.start.minute;
			pUniversal->usStopDay		= universalSlot.end.day;	
			pUniversal->usStopMonth		= universalSlot.end.month;
			pUniversal->usStopHour		= universalSlot.end.hour;
			pUniversal->usStopMinute	= universalSlot.end.minute;
			S500AddUniversalPeriod(pPlannings,pUniversal);
		}
	}
	for ( i = 0; i < m_S500Exceptions.size(); ++i )
	{
		ExceptionS500 &derogationSlot = m_S500Exceptions[i];
		//if ( derogationSlot.normalSlotNumber != 0  )
		if( derogationSlot.validity )
		{
			PS500_TIME_ZONE_DEROGATION pDerogation = S500AllocDerogation();
			if(!pDerogation){ m_status = DEVIO_SYSTEM_ERROR; return Failed;}

			pDerogation->usNumber = i+1;
			pDerogation->usUniversal =  derogationSlot.universalSlotNumber;
			pDerogation->usNormal = derogationSlot.normalSlotNumber;
			pDerogation->usReplacement = derogationSlot.replacementSlotNumber;
			S500AddDerogation(pPlannings,pDerogation);
		}
	}
	m_status = DevIOTimeZoneWriteFileV2( m_planningFileName.c_str(), m_fileOrder.get(),WritePhV2 );
	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}
	return Completed;
}


Action::Result ActionReadPlanning::decodePlanningS500()
{
	for ( size_t i = 0; i < m_S500Exceptions.size(); ++i )
	{
		ExceptionS50 exc;
		exc.normalSlotNumber = m_S500Exceptions[ i ].normalSlotNumber;
		exc.replacementSlotNumber = m_S500Exceptions[ i ].replacementSlotNumber;
		exc.universalSlotNumber = m_S500Exceptions[ i ].universalSlotNumber;
		if ( m_S500Exceptions[ i ].universalSlotNumber != 0 &&
				m_S500Exceptions[ i ].universalSlotNumber <= m_universalSlots.size() &&
				m_S500Exceptions[ i ].normalSlotNumber != 0 )
		{
			exc.start = m_universalSlots[ m_S500Exceptions[ i ].universalSlotNumber - 1 ].start;
			exc.end = m_universalSlots[ m_S500Exceptions[ i ].universalSlotNumber - 1 ].end;
		}
		m_S50Exceptions.push_back( exc );
	}

	return decodePlanningS50();
}

void ActionReadPlanning::setPlanningSlot(  const std::vector<USHORT> &data )
{
	if ( data.size() != sizeof( PlanningSlot ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}
	std::vector<USHORT>::const_iterator ci = data.begin();
	USHORT i= *ci;
	if ( i >= m_planningSlots.size() )
	{
		m_planningSlots.resize( i + 1);
	}
	m_planningSlots[ i-1 ] = PlanningSlot( ci );
	m_planningSlots[ i-1 ].validity = 1;
}

void ActionReadPlanning::addPlanningSlot( const std::vector<USHORT> &data )
{
	if ( data.size() != sizeof( PlanningSlot ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}

	std::vector<USHORT>::const_iterator ci = data.begin();
	m_planningSlots.push_back( PlanningSlot( ci ) );
}

void ActionReadPlanning::addPlanningSlot()
{
	m_planningSlots.push_back( PlanningSlot() );
}

void ActionReadPlanning::addS50Exception( const std::vector<USHORT> &data )
{
	if ( data.size() != ActionReadPlanning::TAILLE_PERIODE_EXCEPTION_S50 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}

	std::vector<USHORT>::const_iterator ci = data.begin();
	m_S50Exceptions.push_back( ExceptionS50( ci ) );
}

void ActionReadPlanning::addS50Exception()
{
	m_S50Exceptions.push_back( ExceptionS50() );
}

void ActionReadPlanning::addS500Exception( const std::vector<USHORT> &data )
{
	if ( data.size() != sizeof( ExceptionS500 ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}

	std::vector<USHORT>::const_iterator ci = data.begin();
	m_S500Exceptions.push_back( ExceptionS500( ci ) );
}
void ActionReadPlanning::setS500Exception(const std::vector<USHORT> &data )
{
	if ( (data.size()-1) != sizeof( ExceptionS500 ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}

	std::vector<USHORT>::const_iterator ci = data.begin();
	USHORT i= *ci++;
	if ( i > m_S500Exceptions.size() )
	{
		m_S500Exceptions.resize( i );
	}
	
	m_S500Exceptions[ i-1 ] = ExceptionS500( ci );
	
}

void ActionReadPlanning::addS500Exception()
{
	m_S500Exceptions.push_back( ExceptionS500() );
}

void ActionReadPlanning::setUniversalSlot( const std::vector<USHORT> &data )
{
	if ( (data.size()-1) != sizeof( UniversalSlot ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}
	std::vector<USHORT>::const_iterator ci = data.begin();
	USHORT i= *ci++;
	if ( i >= m_universalSlots.size() )
	{
		m_universalSlots.resize( i + 1);
	}
	m_universalSlots[i-1] = UniversalSlot( ci ) ;
}
void ActionReadPlanning::addUniversalSlot( const std::vector<USHORT> &data )
{
	if ( data.size() != sizeof( UniversalSlot ) / 2 )
	{
		m_status = DEVIO_BAD_OBJECT;
		return;
	}

	std::vector<USHORT>::const_iterator ci = data.begin();
	m_universalSlots.push_back( UniversalSlot( ci ) );
}

void ActionReadPlanning::addUniversalSlot()
{
	m_universalSlots.push_back( UniversalSlot() );
}

//------------------------

ActionReadPlanningSlots::ActionReadPlanningSlots(Equipment & equipment, ActionReadPlanning &action)
	: ActionReadModbus( equipment, ModbusSender::READ_REGISTERS )
	, m_action( action )
{
	m_address = ActionReadPlanning::ADR_VALIDITE_PROGRAMME_HORAIRE;
	if ( m_equipment.isS500() )
		m_lengthRemaining = ActionReadPlanning::ADR_FIN_PROGRAMME_HORAIRE_S500 - ActionReadPlanning::ADR_VALIDITE_PROGRAMME_HORAIRE;
	else
		m_lengthRemaining = ActionReadPlanning::ADR_FIN_PROGRAMME_HORAIRE_S50 - ActionReadPlanning::ADR_VALIDITE_PROGRAMME_HORAIRE;
	m_maxLengthByFrame = sizeof( ActionReadPlanning::PlanningSlot ) / 2;
}

std::string ActionReadPlanningSlots::traceName() const
{
	return "reading planning slots";
}

void ActionReadPlanningSlots::decodeUI( std::vector<USHORT> &data )
{
	if ( m_equipment.isS500() && data.size() > 0 ) // Forcer la validité pour les S500
		data[0] = 1;

	m_action.addPlanningSlot( data );
	data.clear();
	m_status = DEVIO_OK;
}

Action::Result ActionReadPlanningSlots::onError( ModbusSender &mRecv )
{
	m_action.addPlanningSlot();
	m_status = DEVIO_OK;
	return StillActive;
}

//------
ActionReadPlanningExceptionsS50::ActionReadPlanningExceptionsS50(Equipment & equipment, ActionReadPlanning &action)
	: ActionReadModbus( equipment, ModbusSender::READ_REGISTERS )
	, m_action( action )
{
	m_address = ActionReadPlanning::ADR_DEBUT_PERIODE_EXCEPTION_S50;
	m_lengthRemaining = ActionReadPlanning::ADR_FIN_PERIODE_EXCEPTION_S50 - ActionReadPlanning::ADR_DEBUT_PERIODE_EXCEPTION_S50;
	m_maxLengthByFrame = ActionReadPlanning::TAILLE_PERIODE_EXCEPTION_S50;
}

std::string ActionReadPlanningExceptionsS50::traceName() const
{
	return "reading S50 planning exceptions";
}

void ActionReadPlanningExceptionsS50::decodeUI( std::vector<USHORT> &data )
{
	m_action.addS50Exception( data );
	data.clear();
	m_status = DEVIO_OK;
}

Action::Result ActionReadPlanningExceptionsS50::onError( ModbusSender &mRecv )
{
	m_action.addS50Exception();
	m_status = DEVIO_OK;
	return StillActive;
}

//------
ActionReadPlanningExceptionsS500::ActionReadPlanningExceptionsS500(Equipment & equipment, ActionReadPlanning &action)
	: ActionReadModbus( equipment, ModbusSender::READ_REGISTERS )
	, m_action( action )
{
	m_address = ActionReadPlanning::ADR_DEBUT_PERIODE_EXCEPTION_S500;
	m_lengthRemaining = ActionReadPlanning::ADR_FIN_PERIODE_EXCEPTION_S500 - ActionReadPlanning::ADR_DEBUT_PERIODE_EXCEPTION_S500;
	m_maxLengthByFrame = sizeof( ActionReadPlanning::ExceptionS500 ) / 2;
}

std::string ActionReadPlanningExceptionsS500::traceName() const
{
	return "reading S500 planning exceptions";
}

void ActionReadPlanningExceptionsS500::decodeUI( std::vector<USHORT> &data )
{
	m_action.addS500Exception( data );
	data.clear();
	m_status = DEVIO_OK;
}

Action::Result ActionReadPlanningExceptionsS500::onError( ModbusSender &mRecv )
{
	m_action.addS500Exception();
	m_status = DEVIO_OK;
	return StillActive;
}

//-------
ActionReadUniversalSlots::ActionReadUniversalSlots(Equipment & equipment, ActionReadPlanning &action)
	: ActionReadModbus( equipment, ModbusSender::READ_REGISTERS )
	, m_action( action )
{
	m_address = ActionReadPlanning::ADR_DEBUT_PERIODE_UNIVERSELLE;
	m_lengthRemaining = ActionReadPlanning::ADR_FIN_PERIODE_UNIVERSELLE - ActionReadPlanning::ADR_DEBUT_PERIODE_UNIVERSELLE;
	m_maxLengthByFrame = sizeof( ActionReadPlanning::UniversalSlot ) / 2;
}

std::string ActionReadUniversalSlots::traceName() const
{
	return "reading S500 universal slots";
}

void ActionReadUniversalSlots::decodeUI( std::vector<USHORT> &data )
{
	m_action.addUniversalSlot( data );
	data.clear();
	m_status = DEVIO_OK;
}

Action::Result ActionReadUniversalSlots::onError( ModbusSender &mRecv )
{
	m_action.addUniversalSlot();
	m_status = DEVIO_OK;
	return StillActive;
}

} }

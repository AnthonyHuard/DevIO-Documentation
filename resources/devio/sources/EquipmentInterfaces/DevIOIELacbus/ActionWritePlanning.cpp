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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionWritePlanning.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "UISerializer.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {


// class ActionWritePlanning

ActionWritePlanning::ActionWritePlanning(Equipment & equipment, const char * planningFileName)
	: Action( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
	, m_planningSlots( equipment.isLacbus() ? 0 : equipment.isS500() ? NUM_SLOTS_S500 : NUM_SLOTS_S50)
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

Action::Result ActionWritePlanning::start()
{
	m_status = DevIOTimeZoneReadFileV2(m_planningFileName.c_str(), &m_fileOrder.put(), FALSE, ReadPhV2);
	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}
	if(m_fileOrder.get()->usVersion < 2)
	{
		PDEVIO_TIME_ZONE_PLANNING planning = m_fileOrder->pFirstPlanning;
		if ( !parseAll( planning ) )
			return Failed;
	}
	else
	{
		PS500_TIME_ZONE_PLANNINGS plannings = (PS500_TIME_ZONE_PLANNINGS) m_fileOrder.get()->pPlanningsV2;
		if ( !parseAll( plannings ) )
			return Failed;
	}

	if ( m_equipment.isLacbus() )
	{
		m_actionWriteUI_C_pru.reset( new ActionWriteUI_C_pru( m_equipment, m_planningSlots, m_universalSlots, m_S500Exceptions ) );
		return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_pru ) );
	}
	else
	{
		m_actionWritePlanningSlots.reset( new ActionWritePlanningSlots( m_equipment, m_planningSlots ) );
		return startSubAction( castDevIOSharedPtr( m_actionWritePlanningSlots ) );
	}
}

Action::Result ActionWritePlanning::processEvent(const EventEndSubAction & event)
{
	if ( m_actionWritePlanningSlots.get() )
	{
		ActionWritePlanningSlots::Ptr actionWritePlanningSlots = m_actionWritePlanningSlots;
		m_actionWritePlanningSlots.reset();

		if ( event.result == Completed )
		{
			if ( m_equipment.isS500() )
			{
				m_actionWriteUniversalSlots.reset( new ActionWriteUniversalSlots( m_equipment, m_universalSlots ) );
				return startSubAction( castDevIOSharedPtr( m_actionWriteUniversalSlots ) );
			}
			else
			{
				m_actionWriteExceptionsS50.reset( new ActionWriteExceptionsS50( m_equipment, m_S50Exceptions ) );
				return startSubAction( castDevIOSharedPtr( m_actionWriteExceptionsS50 ) );
			}
		}
		else
			m_status = actionWritePlanningSlots->status(); 
	}
	if( m_actionWriteUniversalSlots.get() )
	{
		ActionWriteUniversalSlots::Ptr actionWriteUniversalSlots = m_actionWriteUniversalSlots;
		m_actionWriteUniversalSlots.reset();
		if( event.result == Completed )
		{
			m_actionWriteDerogationSlots.reset( new ActionWriteDerogationSlots( m_equipment, m_S500Exceptions ) );
				return startSubAction( castDevIOSharedPtr( m_actionWriteDerogationSlots ) );

		}
		else
			m_status = actionWriteUniversalSlots->status(); 

	}
	if( event.result == Failed )
	{
		if(m_actionWriteDerogationSlots.get())
			m_status = m_actionWriteDerogationSlots->status();
		if(m_actionWriteExceptionsS50.get())
			m_status = m_actionWriteExceptionsS50->status();
		if(m_actionWriteUI_C_pru.get())
			m_status = m_actionWriteUI_C_pru->status();
	}
	return event.result;
}

bool ActionWritePlanning::parseAll(PS500_TIME_ZONE_PLANNINGS plannings)
{
	if(plannings)
	{
		PS500_TIME_ZONE_WEEKLY_PERIOD weeklyPeriod = plannings->pFirstWeeklyPeriod;
		while(weeklyPeriod)
		{
			if ( !parse(weeklyPeriod) )
				return false;
			weeklyPeriod = weeklyPeriod->pNextWeeklyPeriod;
		}
		PS500_TIME_ZONE_UNIVERSAL_PERIOD universalPeriod = plannings->pFirstUniversalPeriod;
		while(universalPeriod)
		{
			if ( !parse(universalPeriod) )
				return false;
			universalPeriod = universalPeriod->pNextUniversalPeriod;
		}
		PS500_TIME_ZONE_DEROGATION derogation = plannings->pFirstDerogation;
		while(derogation)
		{
			if ( !parse(derogation) )
				return false;
			derogation = derogation->pNextDerogation;
		}
	}
	return true;
}

bool ActionWritePlanning::parse(PS500_TIME_ZONE_WEEKLY_PERIOD weeklyPeriod)
{
	if(weeklyPeriod)
	{
		if(!weeklyPeriod->usNumber)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad weeklyPeriod number: %d")
									% m_equipment.id
									% weeklyPeriod->usNumber;
									m_status = DEVIO_BAD_PARAMETERS;
			return false;
		}
		if (  weeklyPeriod->usNumber > m_planningSlots.size() )
			m_planningSlots.resize( weeklyPeriod->usNumber ); 

		PlanningSlot &planningSlot = m_planningSlots[ weeklyPeriod->usNumber - 1 ];
		planningSlot.validity = 1; 

		PS500_TIME_ZONE_DAY day = weeklyPeriod->pFirstDay;

		if ( !parseAll(day, planningSlot, weeklyPeriod->usNumber) )
			return false;

	}
	return true;
}

bool ActionWritePlanning::parseAll(PS500_TIME_ZONE_DAY day, PlanningSlot &planningSlot, USHORT planningSlotNumber)
{
	while ( day )
	{
		if ( !parse(day, planningSlot, planningSlotNumber ) )
			return false;

		day = day->pNextDay;
	}

	return true;
}

bool ActionWritePlanning::parse(PS500_TIME_ZONE_DAY day, PlanningSlot &planningSlot, USHORT planningSlotNumber)
{
	if ( day->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): The planning %d can't have day with an id == EVERYDAY")
			% m_equipment.id
			% planningSlotNumber;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	PS500_TIME_ZONE_TIME_RANGE timeRange = day->pFirstTimeRange;

	PlanningSlotDay dayNumber;
	if ( day->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY )
		dayNumber = SUNDAY;
	else
		dayNumber = static_cast<PlanningSlotDay>( day->eIDDay - 1 );
	return parseAll(timeRange, planningSlot.days[ dayNumber ], planningSlotNumber);
}

bool ActionWritePlanning::parseAll(PS500_TIME_ZONE_TIME_RANGE timeRange, PlanningDay &planningDay, USHORT planningSlotNumber)
{
	while ( timeRange )
	{
		if ( !parse(timeRange, planningDay, planningSlotNumber) )
			return false;

		timeRange = timeRange->pNextTimeRange;
	}
	return true;
}

bool ActionWritePlanning::parse(PS500_TIME_ZONE_TIME_RANGE timeRange, PlanningDay &planningDay, USHORT planningSlotNumber)
{
	
	if( ( timeRange->usNumber < 1 )||( timeRange->usNumber > 4 ))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Planning %d: Bad TimeRange number: %d")
			% m_equipment.id
			% planningSlotNumber
			% timeRange->usNumber;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}
	planningDay.slices[ timeRange->usNumber - 1 ].startHour = timeRange->usStartHour;
	planningDay.slices[ timeRange->usNumber - 1 ].startMinute = timeRange->usStartMinute;
	planningDay.slices[ timeRange->usNumber - 1 ].endHour = timeRange->usStopHour;
	planningDay.slices[ timeRange->usNumber - 1 ].endMinute = timeRange->usStopMinute;
	return true;
}

bool ActionWritePlanning::parse(PS500_TIME_ZONE_UNIVERSAL_PERIOD universalPeriod)
{
	if ( universalPeriod->usNumber > m_universalSlots.size() )
		m_universalSlots.resize( universalPeriod->usNumber ); 

	UniversalSlot &universalSlot = m_universalSlots[ universalPeriod->usNumber - 1 ];
	universalSlot.start.month = universalPeriod->usStartMonth;
	universalSlot.start.day = universalPeriod->usStartDay;
	universalSlot.start.hour = universalPeriod->usStartHour;
	universalSlot.start.minute = universalPeriod->usStartMinute;
	universalSlot.end.month = universalPeriod->usStopMonth;
	universalSlot.end.day = universalPeriod->usStopDay;
	universalSlot.end.hour = universalPeriod->usStopHour;
	universalSlot.end.minute = universalPeriod->usStopMinute;
	universalSlot.validity = true;
	return true;
}

bool ActionWritePlanning::parse(PS500_TIME_ZONE_DEROGATION derogation)
{
	if ( derogation->usNumber > m_S500Exceptions.size() )
		m_S500Exceptions.resize(derogation->usNumber);

	ExceptionS500 &exceptionS500 = m_S500Exceptions[derogation->usNumber - 1];
	exceptionS500.universalSlotNumber = derogation->usUniversal;
	exceptionS500.normalSlotNumber = derogation->usNormal;
	exceptionS500.replacementSlotNumber = derogation->usReplacement;
	exceptionS500.validity = true;
	return true;
}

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

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_PLANNING planning)
{
	int planningSlotNumber;
	std::stringstream planningName;
	std::string pn( planning->achName );
	std::string::size_type pos = pn.rfind( '/' );
	if ( pos != std::string::npos )
	{
		pn.erase( 0, pos + 1 );
	}
	planningName << pn;
	planningName >> planningSlotNumber;
	if ( !planningName )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad planning name: %s")
			% m_equipment.id
			% planning->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	if ( planningSlotNumber != 0 && planningSlotNumber > static_cast<int>(m_planningSlots.size()) )
		m_planningSlots.resize( planningSlotNumber ); 

	PlanningSlot &planningSlot = m_planningSlots[ planningSlotNumber - 1 ];
	planningSlot.validity = 1; //pour LACBUS 

	PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;

	if ( !parseAll(day, planningSlot, planningSlotNumber) )
		return false;

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = planning->pFirstExceptionPeriod;

	if ( !parseAll(exceptionPeriod, planningSlotNumber) )
		return false;

	return true;
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_DAY day, PlanningSlot &planningSlot, int planningSlotNumber)
{
	while ( day )
	{
		if ( !parse(day, planningSlot, planningSlotNumber ) )
			return false;

		day = day->pNextDay;
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_DAY day, PlanningSlot &planningSlot, int planningSlotNumber)
{
	if ( day->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): The planning %d can't have day with an id == EVERYDAY")
			% m_equipment.id
			% planningSlotNumber;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;

	PlanningSlotDay dayNumber;
	if ( day->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY )
		dayNumber = SUNDAY;
	else
		dayNumber = static_cast<PlanningSlotDay>( day->eIDDay - 1 );
	return parseAll(timePeriod, planningSlot.days[ dayNumber ], planningSlotNumber);
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, PlanningDay &planningDay, int planningSlotNumber)
{
	while ( timePeriod )
	{
		if ( !parse(timePeriod, planningDay, planningSlotNumber) )
			return false;

		timePeriod = timePeriod->pNextTimePeriod;
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, PlanningDay &planningDay, int planningSlotNumber)
{
	unsigned short sliceNumber;
	std::stringstream timePeriodName;
	timePeriodName << timePeriod->achName;
	timePeriodName >> sliceNumber;
	if ( !timePeriodName )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Planning %d: Bad TimePeriod name: %s")
			% m_equipment.id
			% planningSlotNumber
			% timePeriod->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	planningDay.slices[ sliceNumber - 1 ].startHour = timePeriod->usStartHour;
	planningDay.slices[ sliceNumber - 1 ].startMinute = timePeriod->usStartMinute;
	planningDay.slices[ sliceNumber - 1 ].endHour = timePeriod->usStopHour;
	planningDay.slices[ sliceNumber - 1 ].endMinute = timePeriod->usStopMinute;
 
	return true;
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, int planningSlotNumber)
{
	while ( exceptionPeriod )
	{
		if ( !parse(exceptionPeriod, planningSlotNumber ) )
			return false;

		exceptionPeriod = exceptionPeriod->pNextExceptionPeriod;
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, int planningSlotNumber)
{
	std::stringstream exceptionPeriodName;
	std::string pn( exceptionPeriod->achName );
	std::string::size_type pos = pn.rfind( '/' );
	if ( pos != std::string::npos )
	{
		pn.erase( 0, pos + 1 );
	}
	exceptionPeriodName << pn;
	char N, U, D;
	USHORT num = 0, universalSlotNumber, replacementSlotNumber;
	exceptionPeriodName >> N >> num;
	exceptionPeriodName >> U >> universalSlotNumber;
	if ( U == 'U' )
		exceptionPeriodName >> D >> replacementSlotNumber;
	else
	{
		replacementSlotNumber = universalSlotNumber;
		universalSlotNumber = (USHORT)-1;
	}

	if ( U == 'D' && num != 0 )
	{
		if ( num > m_S50Exceptions.size() )
			m_S50Exceptions.resize( num );

		ExceptionS50 &exc = m_S50Exceptions[ num - 1 ];
		exc.start.month = exceptionPeriod->usStartMonth;
		exc.start.day = exceptionPeriod->usStartDay;
		exc.start.hour = exceptionPeriod->usStartHour;
		exc.start.minute = exceptionPeriod->usStartMinute;
		exc.end.month = exceptionPeriod->usStopMonth;
		exc.end.day = exceptionPeriod->usStopDay;
		exc.end.hour = exceptionPeriod->usStopHour;
		exc.end.minute = exceptionPeriod->usStopMinute;

		exc.normalSlotNumber = planningSlotNumber;
		exc.replacementSlotNumber = replacementSlotNumber;
	}
	else if ( universalSlotNumber != 0 && universalSlotNumber != 65535 )
	{
		if ( universalSlotNumber > m_universalSlots.size() )
			m_universalSlots.resize( universalSlotNumber ); 

		UniversalSlot &universalSlot = m_universalSlots[ universalSlotNumber - 1 ];
		universalSlot.start.month = exceptionPeriod->usStartMonth;
		universalSlot.start.day = exceptionPeriod->usStartDay;
		universalSlot.start.hour = exceptionPeriod->usStartHour;
		universalSlot.start.minute = exceptionPeriod->usStartMinute;
		universalSlot.end.month = exceptionPeriod->usStopMonth;
		universalSlot.end.day = exceptionPeriod->usStopDay;
		universalSlot.end.hour = exceptionPeriod->usStopHour;
		universalSlot.end.minute = exceptionPeriod->usStopMinute;
	}

	if ( replacementSlotNumber != 0 && replacementSlotNumber != 65535 )
	{
		if ( replacementSlotNumber > m_planningSlots.size() )
			m_planningSlots.resize( replacementSlotNumber ); 

		PlanningSlot &planningSlot = m_planningSlots[ replacementSlotNumber - 1 ];
		planningSlot.validity = 1; //pour LACBUS 

		PDEVIO_TIME_ZONE_DAY day = exceptionPeriod->pFirstDay;
		return parseAll(day, planningSlot, replacementSlotNumber);
	}

	return true;
}

//------
ActionWriteUI_C_pru::ActionWriteUI_C_pru(Equipment & equipment, std::vector<PlanningSlot> &planningSlots, std::vector<UniversalSlot> &universalSlots, std::vector<ExceptionS500> &derogationSlots)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_planningSlots( planningSlots )
	, m_universalSlots( universalSlots )
	, m_derogationSlots( derogationSlots )
	, m_uiSerializer( m_equipment, 'C' )
{
	
}

std::string ActionWriteUI_C_pru::traceName() const
{
	return "writing planning slots for Lacbus";
}

Action::Result ActionWriteUI_C_pru::start()
{
	if ( m_planningSlots.empty() && m_universalSlots.empty() && m_derogationSlots.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No planning to write")
			% m_equipment.id;
		return Failed;
	}

	bool found = false;
	size_t i;
	for ( i = 0; i < m_planningSlots.size(); i++ )
	{
		if ( m_planningSlots[i].validity )
		{
			found = true;
			m_planningSlots[i].validity = (USHORT)i + 1;
			m_uiSerializer << UISerializer::Blockp( m_planningSlots[ i ] );
		}
	}
	for ( i = 0; i < m_universalSlots.size(); i++ )
	{
		if( m_universalSlots[i].start.month != 0 ||
			m_universalSlots[i].validity )
		{
			found = true;
			m_uiSerializer << UISerializer::Blocku( (USHORT)i + 1, m_universalSlots[ i ] );
		}
	}
	for ( i = 0; i < m_derogationSlots.size(); i++ )
	{
		if ((m_derogationSlots[i].universalSlotNumber != 0 && m_derogationSlots[i].normalSlotNumber != 0) ||
			m_derogationSlots[i].validity)
		{
			found = true;
			m_uiSerializer << UISerializer::Blockr( (USHORT)i + 1, m_derogationSlots[ i ] );
		}
	}
	if ( !found )
		return Completed;

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_C_pru::processEvent(const EventEndSubAction & event)
{
	if ( m_actionSendUI.get() )
	{
		ActionSendUI::Ptr actionSendUI = m_actionSendUI;
		m_actionSendUI.reset();
		m_status = actionSendUI->status();
	}
	return event.result;
}

ActionWritePlanningSlots::ActionWritePlanningSlots(Equipment & equipment, std::vector<PlanningSlot> &planningSlots)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_planningSlots( planningSlots )
	, m_slotIndex( 0 )
{
}

USHORT ActionWritePlanningSlots::status() const
{
	return m_status;
}

std::string ActionWritePlanningSlots::traceName() const
{
	return "writing planning slots for Sofbus";
}

Action::Result ActionWritePlanningSlots::start()
{
	if ( m_planningSlots.empty() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No planning to write")
			% m_equipment.id;
		return Completed;
	}

	return sendNextPlanningSlot();
}

Action::Result ActionWritePlanningSlots::sendNextPlanningSlot()
{
	while(!m_planningSlots[m_slotIndex].validity)
	{
		m_slotIndex += 1;
		if ( m_slotIndex == m_planningSlots.size() )
			return Completed;
	}
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	USHORT length = sizeof( PlanningSlot ) / 2;
	mSend << USHORT( ADR_VALIDITE_PROGRAMME_HORAIRE + m_slotIndex * length );
	mSend << length;
	mSend << BYTE( length * 2 );
	mSend << m_planningSlots[ m_slotIndex ];

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWritePlanningSlots::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_slotIndex += 1;
	if ( m_slotIndex == m_planningSlots.size() )
		return Completed;

	return sendNextPlanningSlot();
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::PlanningSlice &s )
{
	ms << s.startHour << s.startMinute << s.endHour << s.endMinute;

	return ms;
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::PlanningDay &d )
{
	for ( int i = 0; i < PlanningData::NUM_SLICES_PER_DAY; ++i )
		ms << d.slices[ i ];

	return ms;
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::PlanningSlot &s )
{
	ms << s.validity;
	for ( int i = 0; i < PlanningData::WEEK_DAY_NUMBER; ++i )
		ms << s.days[ i ];

	return ms;
}

//-----------------------------------------

ActionWriteUniversalSlots::ActionWriteUniversalSlots(Equipment & equipment, std::vector<UniversalSlot> &universalSlots)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_universalSlots( universalSlots )
	, m_slotIndex( 0 )
{
}

USHORT ActionWriteUniversalSlots::status() const
{
	return m_status;
}

std::string ActionWriteUniversalSlots::traceName() const
{
	return "writing universal slots for Sofbus";
}

Action::Result ActionWriteUniversalSlots::start()
{
	if ( m_universalSlots.empty() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No universal period to write")
			% m_equipment.id;
		return Completed;
	}

	return sendNextUniversalSlot();
}

Action::Result ActionWriteUniversalSlots::sendNextUniversalSlot()
{
	while(!m_universalSlots[m_slotIndex].start.month && !m_universalSlots[m_slotIndex].validity)
	{
		m_slotIndex += 1;
		if ( m_slotIndex == m_universalSlots.size() )
			return Completed;
	}
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	USHORT length = sizeof( UniversalSlot ) / 2;
	mSend << USHORT( ADR_DEBUT_PERIODE_UNIVERSELLE + m_slotIndex * length );
	mSend << length;
	mSend << BYTE( length * 2 );
	mSend << m_universalSlots[ m_slotIndex ];

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWriteUniversalSlots::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_slotIndex += 1;
	if ( m_slotIndex == m_universalSlots.size() )
		return Completed;

	return sendNextUniversalSlot();
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::ExceptionDate &e )
{
	ms << e.day;
	ms << e.month;
	ms << e.hour;
	ms << e.minute;

	return ms;
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::UniversalSlot &s )
{
	ms << s.start;
	ms << s.end;

	return ms;
}
//-----------------------------------------
ActionWriteDerogationSlots::ActionWriteDerogationSlots(Equipment & equipment, std::vector<ExceptionS500> &derogationSlots)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_derogationSlots( derogationSlots )
	, m_slotIndex( 0 )
{
}

USHORT ActionWriteDerogationSlots::status() const
{
	return m_status;
}

std::string ActionWriteDerogationSlots::traceName() const
{
	return "writing derogation slots for Sofbus";
}

Action::Result ActionWriteDerogationSlots::start()
{
	if ( m_derogationSlots.empty() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No derogation to write")
			% m_equipment.id;
		return Completed;
	}

	return sendNextDerogationSlot();
}

Action::Result ActionWriteDerogationSlots::sendNextDerogationSlot()
{
	while(	( !m_derogationSlots[m_slotIndex].universalSlotNumber || !m_derogationSlots[m_slotIndex].normalSlotNumber )&&
			!m_derogationSlots[m_slotIndex].validity	)
	{
		m_slotIndex += 1;
		if ( m_slotIndex == m_derogationSlots.size() )
			return Completed;
	}
	ModbusSender mSend( m_equipment );
	
	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	USHORT length = sizeof( ExceptionS500 ) / 2;
	mSend << USHORT( ADR_DEBUT_PERIODE_EXCEPTION_S500 + m_slotIndex * length );
	mSend << length;
	mSend << BYTE( length * 2 );
	mSend << m_derogationSlots[ m_slotIndex ];

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWriteDerogationSlots::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_slotIndex += 1;
	if ( m_slotIndex == m_derogationSlots.size() )
		return Completed;

	return sendNextDerogationSlot();
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::ExceptionS500 &s )
{
	ms << s.universalSlotNumber;
	ms << s.normalSlotNumber;
	ms << s.replacementSlotNumber;

	return ms;
}
//-----------------------------------------

ActionWriteExceptionsS50::ActionWriteExceptionsS50(Equipment & equipment, std::vector<ExceptionS50> &exceptions)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_exceptions( exceptions )
	, m_slotIndex( 0 )
{
}

USHORT ActionWriteExceptionsS50::status() const
{
	return m_status;
}

std::string ActionWriteExceptionsS50::traceName() const
{
	return "writing S50 exceptions for Sofbus";
}

Action::Result ActionWriteExceptionsS50::start()
{
	if ( m_exceptions.empty() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No planning to write")
			% m_equipment.id;
		return Failed;
	}

	return sendNextException();
}

Action::Result ActionWriteExceptionsS50::sendNextException()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	USHORT length = TAILLE_PERIODE_EXCEPTION_S50;

	mSend << USHORT( ADR_DEBUT_PERIODE_EXCEPTION_S50 + m_slotIndex * length );
	mSend << length;
	mSend << BYTE( length * 2 );
	mSend << m_exceptions[ m_slotIndex ];

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWriteExceptionsS50::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_slotIndex += 1;
	if ( m_slotIndex == m_exceptions.size() )
		return Completed;

	return sendNextException();
}

ModbusSender &operator<<( ModbusSender &ms, const PlanningData::ExceptionS50 &s )
{
	ms << s.start;
	ms << s.end;
	ms << s.normalSlotNumber;
	ms << s.replacementSlotNumber;

	return ms;
}

} }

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

#ifndef _LacbusPC_equipment_h_
#define _LacbusPC_equipment_h_


namespace DevIO { namespace LacbusPCIE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;

	class Equipment
	{
		public:
			enum VariableKind {
				BOOL_INPUT,
				WORD_INPUT,
				DWORD_INPUT,
				BOOL_OUTPUT,
				WORD_OUTPUT,
				BOOL_ALARM,
				BOOL_ACK_DEST,
				BOOL_ACK_LOCAL,
				BOOL_ACK_REMOTE,
				BOOL_ACK_UNIT,
				BOOL_NO_ACK,
				BOOL_NEUTRAL,
				BOOL_INHIBIT,
				BOOL_INTERV,
				BOOL_VALID,
				INTERNAL_COMMAND,
				DIGITAL_INPUT, // LACBUS Begins
				DIGITAL_OUTPUT,
				ANALOG_INPUT,
				ANALOG_OUTPUT,
				DIGITAL_ALARM,
				LAST_VARIABLE_KIND
			};
			enum SummaryVariableKind {
				WORD_INPUT_AVERAGE,
				WORD_INPUT_MIN,
				WORD_INPUT_MAX,
				DWORD_INPUT_HOLD,
				DWORD_INPUT_ON_PEAK,
				DWORD_INPUT_OFF_PEAK,
				DWORD_INPUT_STANDARD,
				BOOL_INPUT_EVT_COUNT,
				BOOL_INPUT_DURATION,
				LAST_SUMMARY_VARIABLE_KIND
			};
			enum LockType {
				LOCK_AND_VALUE = 1,
				VALUE_NO_LOCK,
				UNLOCK_NO_VALUE,
				LAST_LOCK_TYPE
			};
			enum InformationFormat {
				BOOL_VALUE = 1,
				DOOBLE_VALUE = 2,
				FLOAT_VALUE = 3,
				LAST_VALUE_TYPE
			};
	};

} }
#endif 

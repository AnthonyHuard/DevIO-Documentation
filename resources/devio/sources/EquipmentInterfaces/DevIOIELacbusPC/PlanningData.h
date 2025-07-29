//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _PlanningData_h_
#define _PlanningData_h_

#include <vector>

class PlanningData {
	public:
		enum {
			NUM_SLICES_PER_DAY = 4,
			NUM_SLOTS_S500 = 25,
			NUM_SLOTS_S50 = 10,

			TAILLE_PERIODE_EXCEPTION_S50 = 10,

			ADR_VALIDITE_PROGRAMME_HORAIRE = 25001,

			ADR_FIN_PROGRAMME_HORAIRE_S50 = 26131,
			ADR_FIN_PROGRAMME_HORAIRE_S500 = 27826,

			ADR_DEBUT_PERIODE_EXCEPTION_S50 = 28001,
			ADR_FIN_PERIODE_EXCEPTION_S50 = 28101,

			ADR_DEBUT_PERIODE_EXCEPTION_S500 = 28201,
			ADR_FIN_PERIODE_EXCEPTION_S500 = 28351,

			ADR_DEBUT_PERIODE_UNIVERSELLE = 29001,
			ADR_FIN_PERIODE_UNIVERSELLE = 29201
		};

		enum PlanningSlotDay {
			MONDAY = 0,
			TUESDAY,
			WEDNESDAY,
			THURSDAY,
			FRIDAY,
			SATURDAY,
			SUNDAY,
			WEEK_DAY_NUMBER
		};
		struct PlanningSlice {
			PlanningSlice() : startHour(0), startMinute(0), endHour(0), endMinute(0) {}
			PlanningSlice( std::vector<USHORT>::const_iterator &ci ) : startHour(*ci++), startMinute(*ci++), endHour(*ci++), endMinute(*ci++) {}
			USHORT startHour;
			USHORT startMinute;
			USHORT endHour;
			USHORT endMinute;
		};
		struct PlanningDay {
			PlanningDay() {}
			PlanningDay( std::vector<USHORT>::const_iterator &ci ) {
				for ( int i = 0; i < NUM_SLICES_PER_DAY; ++i )
					slices[ i ] = PlanningSlice( ci );
			}
			PlanningSlice slices[NUM_SLICES_PER_DAY];

		};
		struct PlanningSlot {
			PlanningSlot() : validity(0) {}
			PlanningSlot( std::vector<USHORT>::const_iterator &ci ) : validity(*ci++) {
				for ( int i = 0; i < WEEK_DAY_NUMBER; ++i )
					days[ i ] = PlanningDay( ci );
			}
			USHORT validity;
			PlanningDay days[WEEK_DAY_NUMBER];

		};

		struct ExceptionDate {
			ExceptionDate() : day(0), month(0), hour(0), minute(0) {}
			ExceptionDate( std::vector<USHORT>::const_iterator &ci ) : day(*ci++), month(*ci++), hour(*ci++), minute(*ci++) {}
			USHORT day;
			USHORT month;
			USHORT hour;
			USHORT minute;
		};
		struct ExceptionS50 {
			ExceptionS50() : normalSlotNumber(0), replacementSlotNumber(0), universalSlotNumber(-1) {}
			ExceptionS50( std::vector<USHORT>::const_iterator &ci ) {
				start = ExceptionDate( ci );
				end = ExceptionDate( ci );
				normalSlotNumber = *ci++;
				replacementSlotNumber = *ci++;
				universalSlotNumber = (USHORT)-1;
			}
			ExceptionDate start;
			ExceptionDate end;
			USHORT normalSlotNumber;
			USHORT replacementSlotNumber;
			// Donnée non présente dans l'automate
			USHORT universalSlotNumber;

		};
		struct ExceptionS500 {
			ExceptionS500() : universalSlotNumber(0), normalSlotNumber(0), replacementSlotNumber(0) {}
			ExceptionS500( std::vector<USHORT>::const_iterator &ci ) : universalSlotNumber(*ci++), normalSlotNumber(*ci++), replacementSlotNumber(*ci++) {}
			USHORT universalSlotNumber;
			USHORT normalSlotNumber;
			USHORT replacementSlotNumber;
		};
		struct UniversalSlot {
			UniversalSlot() {}
			UniversalSlot( std::vector<USHORT>::const_iterator &ci ) : start( ci ), end( ci ) {}
			ExceptionDate start;
			ExceptionDate end;

		};

};


#endif 

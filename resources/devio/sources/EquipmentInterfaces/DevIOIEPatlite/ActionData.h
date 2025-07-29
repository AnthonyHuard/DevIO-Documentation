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

#ifndef _patlite_ActionData_h_
#define _patlite_ActionData_h_

#include "Action.h"
#include "Value.h"

#include <DevIoKitAutoRequest.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>

#include <map>
#include <list>
#include <vector>
#include <sstream>
#include <iomanip>

inline std::ostream& operator<<(std::ostream& os, const DevIODuration& d) {
	if (d.sMs >= 1000)
		os << (d.lTimeT + 1) << "." << std::setfill('0') << std::setprecision(3) << (d.sMs - 1000);
	else
		os << d.lTimeT << "." << std::setfill('0') << std::setprecision(3) << d.sMs;
	return os;
}

namespace DevIO { namespace PatliteIE
{
	class EquipmentId;

	inline DevIODuration operator/(const DevIODuration& d, ULONG n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}

	class ActionData : public Action
	{
	public:

		const ValueMap& valueList() { return m_valueList; }

		USHORT failureReason() const { return m_failureReason; };

		void markStart();
		DevIODuration getDuration();
		DevIODuration getDuration(const DevIOTime& e);
		DevIODuration addDuration(const DevIODuration& d);

	protected:

		USHORT m_failureReason;
		ValueMap m_valueList;

		DevIOTime m_start;
		bool m_started;
		DevIODuration m_duration;
		size_t m_occurences;
	};

} }

#endif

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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Equipment.h"
#include "ActionData.h"
#include "EventChannel.h"

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#include "boost/regex.hpp"

namespace DevIO { namespace PatliteIE {

void ActionData::markStart()
{
	m_start = DevIOTime::now();
	m_started = true;
}

DevIODuration ActionData::getDuration()
{
	if (m_started)
		return m_started = false, DevIOTime::now() - m_start;
	else
		return m_occurences > 0 ? m_duration / m_occurences : 0;
}

DevIODuration ActionData::getDuration(const DevIOTime& e)
{
	if (m_started)
		return m_started = false, (m_duration = (e - m_start));
	else
		return m_occurences > 0 ? m_duration / m_occurences : 0;
}

DevIODuration ActionData::addDuration(const DevIODuration& d)
{
	m_duration = m_duration + d;

//	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n ActionData::addDuration %s %s") % d % m_duration;

	if (d.lTimeT != 0 || d.sMs != 0)
		m_occurences += 1;
	return m_occurences > 0 ? m_duration / m_occurences : 0;
}

} }

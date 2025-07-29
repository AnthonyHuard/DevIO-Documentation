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
#include "ActionWriteData.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <fstream>
#include <sstream>

namespace DevIO { namespace CognexIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	PCHAR pAdditionalData = (PCHAR)&m_readWriteRequest->sObject[m_readWriteRequest->usNumberOfData]; // One step beyond
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING || object.usType == DEVIO_DATA_STRUCTURE)
		{
			object.sValue.sBuffer.pvData = pAdditionalData;
			pAdditionalData += object.sValue.sBuffer.usLengthMax;
		}
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		std::string s;
		object.usState = devioValue >> s;
		if (object.usState == DEVIO_OK)
		{
			if (_stricmp((PSTR)object.aucAddress, "SERIAL") == 0)
				m_equipment.rxCurrentSerial(s);
			else if (_stricmp((PSTR)object.aucAddress, "REF") == 0)
				m_equipment.rxCurrentReference(s);
			else if (_stricmp((PSTR)object.aucAddress, "STOP") == 0)
				m_equipment.cognexStopCommand();
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): data <%s> not writable")
					% m_equipment.id
					% (PSZ)object.aucAddress;
				return Failed;
			}
		}
		else
			return Failed;
	}

	return Completed;
}


} }

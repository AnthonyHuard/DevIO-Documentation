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

#include "ActionReadData.h"
#include "Equipment.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace CognexIE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_equipment.eqType() == Equipment::Cognex)
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	DevIOTime now = DevIOTime::now();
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

		if (_stricmp((PSTR)object.aucAddress, "SERIAL") == 0)
			object.usState = devioValue << m_equipment.rxCurrentSerial();
		else if (_stricmp((PSTR)object.aucAddress, "REF") == 0)
			object.usState = devioValue << m_equipment.rxCurrentReference();
		else
			object.usState = DEVIO_BAD_CONFIG;

		object.sTime = now;
	}

	return Completed;
}

} }

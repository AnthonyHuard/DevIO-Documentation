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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "DefineSigfoxV2.h"

namespace DevIO { namespace SigFoxIE {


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
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}

	if ( (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) &&
		 (m_readWriteRequest->usNumberOfData == 1) &&
		 strstr((PSZ) m_readWriteRequest->sObject[0].aucAddress,"EnableCallBack_"))
	{
		
		std::string Add = std::string((PSZ) m_readWriteRequest->sObject[0].aucAddress);
		Add = Add.erase(0,strlen("EnableCallBack_"));
		size_t found = Add.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad EnableCallBack address(%s)") % m_equipment.id % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
			setAllDataState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		std::string deviceTypeId = Add.substr(0,found);
		std::string callbackId = Add.erase(0,found+1);
		json_spirit::mObject vide;
		//POST https://backend.sigfox.com/api/devicetypes/{devicetype-id}/callbacks/{callback-id}/enable?enabled=true
		std::string Postrequest = "devicetypes/" + deviceTypeId + "/callbacks/" + callbackId + "/enable?enabled=";
		Postrequest += (m_readWriteRequest->sObject[0].sValue.b != FALSE)? "true":"false";
		return startSubAction( new ActionHttpPost(m_equipment, Postrequest,vide), this, &ActionWriteData::subActionHttpEnableCallback);
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}
	setAllDataState( DEVIO_NO_BD_REFRESH );
	return Completed;
}

Action::Result ActionWriteData::subActionHttpEnableCallback(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || httpStatusToDevioStatus(subAction.httpStatus()) != DEVIO_OK )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	setAllDataState( DEVIO_OK );
	return Completed;
}

} }

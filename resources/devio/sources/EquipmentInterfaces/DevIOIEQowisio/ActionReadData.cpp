//----------------------------------------------------------------------------|
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace QowisioIE 
{
// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_index(0)
	, m_udcnxReadData(false)
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}
ActionReadData::~ActionReadData()
{
	// Deconnexion de l'équipement
	if( m_udcnxReadData)
	{
		m_equipment.unsollicitedDisconnect();
	}
}
Action::Result ActionReadData::startReadSubAction()
{
	std::string dataAddress((PSZ)m_readWriteRequest->sObject[m_index].aucAddress);

	std::stringstream url;
	url << Interface::global().baseUrl() + "measures/" + m_eqAdr + "." + dataAddress + "/0/0/1";

	return startSubAction(new ActionHttpGet(m_equipment, url.str(),m_equipment.getToken()), this, &ActionReadData::subActionHttpGetCompleted);
}
Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}
	m_eqAdr = (PSZ)m_readWriteRequest->aucEquipmentAddress;
	return startReadSubAction();
}
Action::Result ActionReadData::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setDataState(m_index,DEVIO_NO_OK);
		m_udcnxReadData = true;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		setDataState(m_index,httpStatusToDevioStatus(subAction.httpStatus()));
		m_udcnxReadData = true;
		return Failed;
	}

	if(subAction.responseValue().type() != json_spirit::array_type )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subAction.responseValue() not a JSON") % m_equipment.id;
		setDataState(m_index,DEVIO_NO_OK);
		m_udcnxReadData = true;
		return Failed;
	}
	json_spirit::mArray objArray = subAction.responseValue().get_array();

	if (objArray.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): JSON Object null") % m_equipment.id;
		m_index++;
		setDataState(m_index,DEVIO_OK);
		if(m_index < m_readWriteRequest->usNumberOfData)
			return startReadSubAction();
		else
			return Completed;
	}
	
	std::string mesure,ValueName;
	Interface::global().parameters[ Interface::ParamDataValueName ].in((PSZ)m_readWriteRequest->sObject[m_index].aucParameters).getValue(ValueName);
	
	json_spirit::mObject mesuresObj = objArray[0].get_obj();
	json_spirit::mObject::const_iterator itMesures = mesuresObj.find(ValueName);

	if (itMesures != mesuresObj.end())
	{
		mesure = itMesures->second.get_str();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetCompleted Invalid Value Name") % m_equipment.id;
		setDataState(m_index,DEVIO_BAD_CONFIG);
		m_udcnxReadData = true;
		return Failed;
	}

	DevIO::kit::RefValue devioQowisioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[m_index].usType), m_readWriteRequest->sObject[m_index].sValue);	
	USHORT usState = devioQowisioValue << mesure;
	setDataState(m_index,usState);

	m_index++;
	if(m_index < m_readWriteRequest->usNumberOfData)
	{
		return startReadSubAction();
	}

	return Completed;
}
}}
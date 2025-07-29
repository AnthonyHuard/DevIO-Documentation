//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Action.h"
#include "ActionReadHistorical.h"

namespace DevIO { namespace nexcapIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_currentData(0)
	, m_currentSearchCount(0)
{
}
ActionReadHistorical::~ActionReadHistorical()
{
}
void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_NO_BD_REFRESH );
}
std::string ActionReadHistorical::traceName() const
{
	return "materials search";
}
bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [BlocSensorOne][DataAdress] ===>  blocAddress = BlocSensorOne; fullAddress = DataAdress;

	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}
Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_NO_BD_REFRESH );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : no data found") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
	return materialsSearch();
}

Action::Result ActionReadHistorical::materialsSearch()
{
	// récuperer la liste des outils dans une armoire.
	// Request URL : {BASEURL}/materials/search
	// Request Method: POST
	// Request header : User-Agent, signature, Accept-Language, userSticker, body.
	// Request body :
	/*	{
	filter	[...]
	limit	integer($int32)
	start	integer($int32)
	sort	[...]
	}

	filter	[{
	property	string
	comparison	string
	value	{}
	type	string
	}]

	sort	[{
	property	string
	direction	string
	type	string
	}]
	*/

	json_spirit::mObject request_body;
	request_body["start"] = m_currentSearchCount;
	request_body["limit"] = Interface::global().searchLimit();

	json_spirit::mArray filter;
	json_spirit::mObject filter_object;
	filter_object["property"] = "location." + Interface::global().searchFilterProperty();	
	filter_object["value"] = m_equipment.id.equipmentAddress;
	filter_object["type"] = "STRING";
	filter_object["comparison"] = Interface::global().searchFilterComparison();
		
	filter.push_back(filter_object);
	request_body["filter"] = filter;

	json_spirit::mArray sort;
	json_spirit::mObject sort_object;
	sort_object["property"] = "name";
	sort_object["direction"] = "ASC";
	sort.push_back(sort_object);
	request_body["sort"] = sort;

	return startSubAction(new ActionHttpPost(m_equipment, Interface::global().baseUrl() + "/nexcap/api/v0.1/materials/search", request_body, Interface::global().signature()), this, &ActionReadHistorical::subActionHttpPostCompleted);
}

Action::Result ActionReadHistorical::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	// Responses:
	/*{
	success	boolean
	error	NexessError
	{
	name	string
	code	integer($int32)
	message	string
	}
	message	string
	alertList	[...]
	total	integer($int32)
	data	[...]
	}

	data	[{
	verificationFrequency	integer($int32)
	lastActionUpdateDate	string($date-time)
	assignedLocation	{...}
	codes	[...]
	useCount	integer($int32)
	availabilityDate	string($date)
	name	string
	code	{...}
	lastUpdateDate	string($date-time)
	lastOperation	{...}
	status	string
	properties	[...]
	useDate	string($date)
	location	{...}
	files	[...]
	alerts	[...]
	calibrationDate	string($date)
	id	integer($int64)
	productReference	{...}
	description	string
	specificChecks	[...]
	picture	{...}
	}]

	location	{
	path	string(path of the location)
	name*	string(name of the location)
	isStock	boolean
	authorizedUsers	[...]
	code	{...}
	lastUpdateDate	string($date-time)
	properties	[...]
	parentPosition*	{...}
	address	string(full address of the location)
	id	integer($int64)
	description	string(description of the location)
	picture	{...}
	}


	productReference	{
	materialIdList	[integer($int64)]
	productReferencePropertyConfigurationList	[...]
	inheritedProductReferencePropertyConfigurationList	[...]
	codeList	[...]
	productCategory	{...}( productCategory -> name)
	lastUpdateDate	string($date-time)(last update date of the reference)
	properties	[...]
	assignedLocForPositions	[...]
	materialSetIdList	[integer($int64)]
	interventionOrderList	[...]
	designation*	string(designation of the reference)
	materialPropertyConfigurationList	[...]
	referenceCode*	string(code of the reference)
	inheritedSpecificCheckConfigurationList	[...]
	identified*	boolean
	id	integer($int64)
	picture	{...}(picture -> pictureName)
	inheritedMaterialPropertyConfigurationList	[{...}]
	specificCheckConfigurationList	[...]
	}
	*/

	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted HTTP Fail") % m_equipment.id;
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mValue responses;
	try
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), responses);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (responses.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = responses.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	// total
	USHORT total = 0;
	json_spirit::mObject::const_iterator it = obj.find("total");
	if (it != obj.end())
		total =it->second.get_int();

	// data
	json_spirit::mArray dataArray;
	it = obj.find("data");
	if (it != obj.end())
		dataArray = it->second.get_array();

	if (dataArray.size() > 0)
	{
		return readRecords(dataArray, total);
	}

	setState(DEVIO_OK);
	return Completed;
}

Action::Result ActionReadHistorical::readRecords(json_spirit::mArray dataArray, USHORT total)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

	DEVIO_SRV_OBJECT &sObject = m_historicalRequest->sObject[m_currentData];
	std::string blocAddress = "", dataAddress = "";
	if (!tokenizeItemAddress((PSZ)sObject.aucAddress, blocAddress, dataAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad data address %s")
			% m_equipment.id
			% (PSZ)sObject.aucAddress;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
	strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str()); // data index
	sRecord.usObjectType = sObject.usType;
	sRecord.sValue = sObject.sValue;
	sRecord.usState = DEVIO_OK;
	
	DevIOTime now = DevIOTime::now();
	sRecord.sTime = now;

	for (json_spirit::mArray::iterator it = dataArray.begin(); it != dataArray.end(); ++it)
	{
		if (it->type() != json_spirit::obj_type)
			continue;
		
		json_spirit::mObject search_result;
		json_spirit::mObject data_object = it->get_obj();

		json_spirit::mObject::const_iterator it1 = data_object.find("id");
		if (it1 == data_object.end() || it1->second.type() != json_spirit::int_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : product id not found")
				% m_equipment.id;
			continue;
		}
		search_result["id"] = it1->second.get_int();

		it1 = data_object.find("lastUpdateDate");
		if (it1 != data_object.end() && it1->second.type() == json_spirit::str_type)
			search_result["lastUpdateDate"] = it1->second.get_str();

		// productReference & Categorie
		parseProductRef(search_result, data_object);

		// properties -> name : Tiroir.
		parseProperties(search_result, data_object);

		std::string result = jsonText(search_result);
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
		sRecord.usState = devioValue << result;
		if (sRecord.usState != DEVIO_OK)
			continue;
		
		DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
		m_historicalRequest->sObject[m_currentData].sValue = sRecord.sValue;
		m_historicalRequest->sObject[m_currentData].sTime = sRecord.sTime;
		m_historicalRequest->sObject[m_currentData].usState = sRecord.usState;	
	}

	m_currentSearchCount += dataArray.size();
	if (m_currentSearchCount < total)
		return materialsSearch();
		
	setState(DEVIO_OK);
	return Completed;
}

void ActionReadHistorical::parseProductRef(json_spirit::mObject& search_result, json_spirit::mObject data_object)
{
	json_spirit::mObject::const_iterator it = data_object.find("productReference");
	if (it == data_object.end() || it->second.type() != json_spirit::obj_type)
		return;
	
	json_spirit::mObject::const_iterator it1 = it->second.get_obj().find("referenceCode");
	if (it1 == it->second.get_obj().end() || it1->second.type() != json_spirit::str_type)
		return;

	search_result["Ref.code"] = it1->second.get_str();

	it1 = it->second.get_obj().find("productCategory");
	if (it1 == it->second.get_obj().end() || it1->second.type() != json_spirit::obj_type)
		return;

	json_spirit::mObject::const_iterator it2 = it1->second.get_obj().find("id");
	if (it2 != it1->second.get_obj().end() && it2->second.type() == json_spirit::int_type)
		search_result["Cat.id"] = it2->second.get_int();
}

void ActionReadHistorical::parseProperties(json_spirit::mObject& search_result, json_spirit::mObject data_object)
{
	json_spirit::mObject::const_iterator it = data_object.find("properties");
	if (it == data_object.end() || it->second.type() != json_spirit::array_type)
		return;
	
	json_spirit::mArray propertiesArray = it->second.get_array();
	for (json_spirit::mArray::iterator it1 = propertiesArray.begin(); it1 != propertiesArray.end(); ++it1)
	{
		json_spirit::mObject propertie = it1->get_obj();
		json_spirit::mObject::const_iterator it2 = propertie.find("name");
		if (it2 == propertie.end() || it2->second.type() != json_spirit::str_type)
			continue;

		std::string propertiesName = it2->second.get_str();
		if (propertiesName != "Tiroir")
			continue;

		it2 = propertie.find("value");
		if (it2 == propertie.end() || it2->second.type() != json_spirit::str_type)
			break;

		search_result["Tiroir"] = it2->second.get_str();
	}
}

void ActionReadHistorical::setState(USHORT usState)
{
	if (m_historicalHandle) 
		DevIOStopHistoricalRecord( m_historicalHandle, usState );

	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}

std::string ActionReadHistorical::jsonText(const json_spirit::mObject& value)
{
	try
	{
		return json_spirit::write_string(static_cast<const json_spirit::mValue&>(value));
	}
	catch (const std::exception&)
	{
		return "";
	}
}
}}
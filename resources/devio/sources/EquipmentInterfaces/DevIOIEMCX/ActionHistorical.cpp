//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionHistorical.h"
#include "Interface.h"
#include "Action.h"
#include <DevIoKitValue.h>
#include <string>
#include <iostream>
namespace DevIO { namespace MCXIE
{


ActionHistorical::ActionHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	,m_numberOfHistoricalRecord( 0 )
{
}
ActionHistorical::~ActionHistorical()
{
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
	}
}
std::string ActionHistorical::traceName() const
{
	return "reading historical";
}

void ActionHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionHistorical::start()
{	
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle);

	std::string Date; // date (TimeStamp) de l'échantillion le plus récent dans le context
	std::string param;
	if (strlen(m_historicalRequest->sHistorical.achIEContext))
		Date = m_historicalRequest->sHistorical.achIEContext;

	if (strlen((char*)(m_historicalRequest->aucParameters)))
		param= (char*)m_historicalRequest->aucParameters;

	std::string EqAdr((PSZ)m_historicalRequest->aucEquipmentAddress);
	std::string callAdr((PSZ)m_historicalRequest->aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;

	unsigned int countAddr=1;						
	std::stringstream ss;

	ss << "rq=0x600";
	ss << "&fname="<< m_historicalRequest->sHistorical.aucDirFileEquipment;

	if ( Date.length() )
	{
		ss << "&startt="<<Date;
	}
	else if(Interface::global().defaultMaxDay() != 0)
	{
		time_t ulTime = time(NULL);
		ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;

		std::ostringstream st;
		st.imbue(std::locale::classic());
		st << ulTime;
		ss << "&startt="<<st.str();
	}
	else
	{
		ss << "&startt=1";
	}	
	ss << "&nsamples="<<Interface::global().recordNumber();
	time_t ulTime = time(NULL);
	ulTime += 2 * 24 * 3600;
	std::ostringstream et;
	et.imbue(std::locale::classic());
	et << ulTime;
	m_endt=et.str();
	ss << "&endt="<<m_endt;
	ss << "&speriod=1";
	ss << "&type=3";
	ss << "&addr0=0x00";
	for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
	{	
		std::string blocAddress,dataAddress;	
		if(!tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[j].aucAddress), blocAddress, dataAddress))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
			setState( DEVIO_BAD_PARAMETERS );
			return Failed;
		}
		
		ss << "&addr"<< std::dec << countAddr << "=0x" << std::hex << ::atoi(dataAddress.c_str());
		countAddr++;
		
	}	
	prefix =  m_equipment.isHttpS() ? "https://":"http://";

	return startSubAction( new ActionHttpPost(m_equipment, prefix + callAdr + "/cgi-bin/hisdata.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionHistorical::subActionHttpPostCompleted);

	setState( DEVIO_NO_OK );
	return Failed;
}
Action::Result ActionHistorical::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionHistorical::subActionHttp HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionHistorical::subAction.httpStatus() httpStatus!= 200") % m_equipment.id;
		setState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionHistorical::subAction.responseValue() empty response") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if(ValuesDecoder(subAction.responseValue()))
	{	
		std:: string StartDate;
		USHORT usErreur=recordSamples();	
		if(usErreur!=DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Cannot Create recordSamples !!") % m_equipment.id;
			return Failed;
		}

		if (strlen(m_historicalRequest->sHistorical.achIEContext))
		StartDate = m_historicalRequest->sHistorical.achIEContext;

		std::string EqAdr((PSZ)m_historicalRequest->aucEquipmentAddress);
		std::string callAdr((PSZ)m_historicalRequest->aucEquipmentCallAddress);
		if(( callAdr == "" )||( callAdr == "null" ))
			callAdr = EqAdr;

		if(!StartDate.empty() && m_endt!= StartDate && m_samplenumber >= Interface::global().recordNumber())
		{
			unsigned int countAddr=1;						
			std::stringstream ss;
			ss << "rq=0x600";
			ss << "&fname="<< m_historicalRequest->sHistorical.aucDirFileEquipment;
			ss << "&startt="<<StartDate;
			ss << "&nsamples="<<Interface::global().recordNumber();
			time_t ulTime = time(NULL);
			ulTime += 2 * 24 * 3600;
			std::ostringstream et;
			et.imbue(std::locale::classic());
			et << ulTime;
			m_endt=et.str();
			ss << "&endt="<<m_endt;
			ss << "&speriod=1";
			ss << "&type=3";
			ss << "&addr0=0x00";
			for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
			{
				std::string blocAddress,dataAddress;
				if(!tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[j].aucAddress), blocAddress, dataAddress))
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
					setState( DEVIO_BAD_PARAMETERS );
					return Failed;
				}	
				ss << "&addr"<< std::dec << countAddr << "=0x" << std::hex << ::atoi(dataAddress.c_str());
				countAddr++;			
			}	
			return startSubAction( new ActionHttpPost(m_equipment, prefix + callAdr + "/cgi-bin/hisdata.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionHistorical::subActionHttpPostCompleted);
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n  Equipment(%s) ActionReadHistorical::ValuesDecoder bad response type") % m_equipment.id ;
		setState(DEVIO_NO_OK);
		return Failed;
	}
return Completed;
}
bool ActionHistorical::ValuesDecoder(std::string xmldata)
{
	m_response.vals.clear();
	std::stringstream ss;
	ss << xmldata;

	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);	
	m_samplenumber=0;
    auto example_range = pt.get_child("values").equal_range("samples");

    for( auto it = example_range.first; it != example_range.second; ++it )
    {
		m_samplenumber++;
        auto test_range = it->second.equal_range("data");
        for( auto test_it = test_range.first; test_it != test_range.second; ++test_it )
        {
            auto test_value = test_it->second.equal_range("value");
			for( auto test_itt = test_value.first; test_itt != test_value.second; ++test_itt )
			{
				if(test_itt == test_value.first)
				{
					HistoDate.m_date = test_itt->second.data();
				}
				else
				{
					m_histValue.push_back(test_itt->second.data());
				}
			}
			if(HistoDate.m_date != "")
			{
				m_response.vals.insert(Elems_Pair(HistoDate.m_date,m_histValue));	
				m_histValue.clear();
			}
        }
    }
	return true;
}
struct LastValues 
{
	USHORT usState;
	_DEVIO_VALUE sValue;
	_DEVIO_TIME sTime;
};
USHORT ActionHistorical::recordSamples()
{
	USHORT usError = DEVIO_OK;
	_DEVIO_HISTO_RECORD sRecord;
	std::map<std::string,LastValues> lastValues;
	std::map<std::string,std::string> lastHistoTime;
	std::string blocAddress;
	std::string dataAddress;
	for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
	{
		if(tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[j].aucAddress), blocAddress, dataAddress))
		{						
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), dataAddress.c_str());
			sRecord.usObjectType = m_historicalRequest->sObject[j].usType;

			for( std::map<std::string,std::vector< std::string>>::iterator it=m_response.vals.begin(); it!=m_response.vals.end(); ++it)
			{
				std::vector< std::string> Vecvalues=it->second;

				switch(sRecord.usObjectType)
				{
					case DEVIO_DATA_DOUBLE:
						sRecord.sValue.d =  ((double) ::atoi(Vecvalues[j].c_str()))/10;
						sRecord.usState = DEVIO_OK;
						break;
					case DEVIO_DATA_FLOAT:
						sRecord.sValue.f=  (float) ((double) ::atoi(Vecvalues[j].c_str()))/10;
						sRecord.usState = DEVIO_OK;
						break;
					default:
						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
						sRecord.usState = devioValue << ::atoi(Vecvalues[j].c_str());
						break;
				}
					time_t Datetime;
					StringToValue<time_t>(it->first.c_str(), Datetime);
					sRecord.sTime.ulTimeT = static_cast<ULONG>(Datetime);

					if( DevIOSetHistoricalRecord( m_historicalHandle, sRecord ) == DEVIO_OK )
					{
						m_numberOfHistoricalRecord++;
						lastValues[dataAddress].usState = sRecord.usState;	
						lastValues[dataAddress].sValue = sRecord.sValue;
						lastValues[dataAddress].sTime.ulTimeT = sRecord.sTime.ulTimeT;

						lastHistoTime[INDEX]=it->first.c_str();

					}
			}

		}
	}
	if(!lastValues.empty())
	{	
		for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			if(tokenizeItemAddress(std::string((char*)m_historicalRequest->sObject[j].aucAddress), blocAddress, dataAddress))
			{
	
				m_historicalRequest->sObject[j].sValue = lastValues[dataAddress].sValue;
				m_historicalRequest->sObject[j].sTime.ulTimeT= lastValues[dataAddress].sTime.ulTimeT;
				m_historicalRequest->sObject[j].usState=lastValues[dataAddress].usState;					
			}							
		}

		time_t Stime;
		StringToValue<time_t>(lastHistoTime[INDEX].c_str(), Stime);
		Stime+=1;
		std::ostringstream st;
		st<<Stime;
		strcpy((char*)m_historicalRequest->sHistorical.achIEContext,st.str().c_str());
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
	{
		setState( DEVIO_OK );
	}
	else
	{
		setState( DEVIO_NO_DATA);
	}
	return usError;
}

bool ActionHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	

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
void ActionHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}

} }

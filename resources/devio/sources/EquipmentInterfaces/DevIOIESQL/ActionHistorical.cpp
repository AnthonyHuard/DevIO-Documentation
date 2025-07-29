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
   #pragma warning( disable : 4786 4275 )
#endif

#include <boost/regex.hpp>

#include "Interface.h"
#include "ActionHistorical.h"
#include "Equipment.h"
#include "Action.h"
#include <time.h>
#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>
#include <DevIOKitTime.h>
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

namespace DevIO { namespace IESQL {
//-----------------------------------------------------------------------------
// class ActionHistorical
//-----------------------------------------------------------------------------

ActionHistorical::ActionHistorical(Equipment & equipment,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_numberOfHistoricalRecord( 0 )
	, m_udcnxHistorical( false )
	, m_localTime(false)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionHistorical::ActionHistorical" );
    
	for(DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++ )
	{
		std::string str = (char*)m_historicalRequest->sObject[i].aucAddress;
		size_t p = str.rfind( "][" );
		if( p > 1 && p + 3 < str.length() )
		{
			std::string s1 = str.substr(p + 2, str.length() - p - 3),
						s2 = str.substr(1, p - 1);
			m_addressHisto[str.substr(p + 2, str.length() - p - 3)] = std::make_pair(i, str.substr(1, p - 1));
		}
	}

	
}

ActionHistorical::~ActionHistorical()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionHistorical::~ActionHistorical" );
	

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
	}

	m_addressHisto.clear();

	// Deconnexion de l'équipement
	if( m_udcnxHistorical)
	{
		DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								"",
								"",
								(PSZ)m_historicalRequest->aucEquipmentAddress,
								"" );
	}
}

std::string ActionHistorical::traceName() const
{
	return "Historical";
}

VOID ActionHistorical::clean()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionHistorical::clean" );
	setState( DEVIO_EQUIPMENT_DISCONNECTION );

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, DEVIO_EQUIPMENT_DISCONNECTION);
	}

}

Action::Result ActionHistorical::start()
{
	m_localTime = Interface::global().parameters[Interface::ParamLocalTime].in((PSZ)m_historicalRequest->aucParameters).isSet();

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Historical Processing ......" );
	USHORT usErreur = DEVIO_OK;
	usErreur = DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle );

	if(usErreur == DEVIO_OK)
	{
		if ( m_equipment.connected() )
		{	 
			std::string id ="";
			std::string mode = Interface::global().getMode();
			std::string tableName = ((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
			if(mode == "Kerwin")
			{
				if(tableName.find("T")!= string::npos)
				{
					id = "DT";
				}
				else
				{
					id = "dt";
				}
			}
			else if(mode == "Topkapi")
			{
				id = "EVTTIME";
				if(Interface::global().nhisto())
					tableName = "DT";
			}


			std::string formatCmd = getCmd(mode,tableName,id);
			if(!formatCmd.empty())
			{
				usErreur = proceedHisto(formatCmd,id,mode);
				if(usErreur==DEVIO_OK)
					return Completed;
			}
		}	
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical (equipment not connected)");
			return Failed;
		}
	}
	else if(usErreur != DEVIO_OK )
		setState( usErreur );

		 
return Failed;
}

VOID ActionHistorical::setState( USHORT usState )
{
	m_historicalRequest->usState = usState;
	DevIOGetTime( &m_historicalRequest->sTime );
}

string ActionHistorical::getCmd(const string& mode,const string& tableName, const string& id)
{
	string formatCmd = "";
	string convertDate = "";
	std::string date = "";
	std::string context= m_historicalRequest->sHistorical.achIEContext;
				

	if(mode == "Kerwin")
	{
		if ( Interface::global().defaultMaxHour() != 0 )
		{
			if(context=="")
			{
				date =proceedHoroSecondToDate(Interface::global().defaultMaxHour());
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE %2% > %3% order by %4% ASC") 
								%tableName %id %convertDate %id).str();
			}
			else
			{
				date = proceedHoroDevioToSQLDate(context);
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE  %2% > %3% order by %4% ASC") 
								%tableName %id %convertDate %id).str();
			}
		}
		else
		{		
			if(context=="")	
				formatCmd = (boost::format("SELECT * FROM %1% order by %2% ASC") %tableName %id).str();
				
			else
			{
				date = proceedHoroDevioToSQLDate(context);
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE %2% > %3% order by %4% ASC") 
								%tableName %id %convertDate %id).str();
			}
		}
	}
	else if(mode == "Topkapi")
	{
		std::ostringstream oss;
		DEVIO_OBJECT_NUMBER dataNumber = m_historicalRequest->usNumberOfData;
		for( DEVIO_OBJECT_NUMBER j = 0; j < dataNumber; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string AdresseData = str.substr(p + 2, str.length() - p - 3);
				oss<< AdresseData;

				if(j != (dataNumber-1))
					oss << ",";
			}
		}

		if ( Interface::global().defaultMaxHour() != 0 )
		{
			if(context=="")
			{
				date = proceedHoroSecondToDate(Interface::global().defaultMaxHour());	
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE EVTCELLULE IN(%2%) AND %3% > %4% order by %5% ASC") 
								%tableName % oss.str() %id %convertDate %id).str();
			}
			else
			{
				date = proceedHoroDevioToSQLDate(context);
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE EVTCELLULE IN(%2%) AND %3% > %4% order by %5% ASC") 
								%tableName % oss.str() %id %convertDate %id).str();	
			}
		}
		else
		{		
			if(context=="")
				formatCmd = (boost::format("SELECT * FROM %1% WHERE EVTCELLULE IN(%2%) order by %3% ASC") 
							%tableName %oss.str() %id ).str();
			
			else
			{
				date = proceedHoroDevioToSQLDate(context);
				if(convertToDate(date,convertDate))
					formatCmd = (boost::format("SELECT * FROM %1% WHERE EVTCELLULE IN(%2%) AND %3% > %4% order by %5% ASC") 
								%tableName % oss.str() %id %convertDate %id).str();	
			}
		}
	}

return formatCmd;
}
bool ActionHistorical::convertToDate(const std::string& date,std::string& convertDate)
{
	if(_stricmp(Interface::global().getType().c_str(),"POSTGRESQL") == 0)
		convertDate = (boost::format("'%1%'") %date).str();
	else if(_stricmp(Interface::global().getType().c_str(),"SQLSERVER") == 0)
		convertDate = (boost::format("CONVERT(DATETIME, '%1%', 120)") %date).str();
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Database type not found (SQLSERVER ou POSTGRESQL)");
		return false;
	}
	
return true;
}
std::string ActionHistorical::sDate(struct tm *ltm)
{
	std::ostringstream ss;
	ss << std::setw(4) << std::setfill( '0' ) << 1900+ltm->tm_year <<"-";
	ss << std::setw(2) << std::setfill( '0' ) << 1+ltm->tm_mon<<"-";
	ss << std::setw(2) << std::setfill( '0' ) << ltm->tm_mday<<" ";
	ss << std::setw(2) << std::setfill( '0' ) << ltm->tm_hour<<":";
	ss << std::setw(2) << std::setfill( '0' ) << ltm->tm_min<<":";
	ss << std::setw(2) << std::setfill( '0' ) << ltm->tm_sec;

	return ss.str();
}
string ActionHistorical::proceedHoroSecondToDate(ULONG horo)
{
	time_t ulTime = time(NULL);
	ulTime -= horo * 3600;
	struct tm *ltm = gmtime(&ulTime);

	return sDate(ltm);
}
string ActionHistorical::proceedHoroDevioToSQLDate(const std::string &date)
{	
	unsigned long devIOUlTime;
	stringstream(date) >> devIOUlTime;
	time_t ulTime = devIOUlTime;
	struct tm *ltm = m_localTime ? localtime(&ulTime) : gmtime(&ulTime);

	return sDate(ltm);
}

VOID ActionHistorical::proceedHoro( std::string horo, time_t& ulTime )
{
static boost::regex reODBC("([0-9]{4})-((?:0[1-9])|(?:1[0-2]))-((?:0[1-9])|(?:[12][0-9])|(?:3[01]))[T ]((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])(?:\\.[0-9]+)?(?:(?:([-+][0-9][0-9]):([0-9][0-9]))|(Z))?");
static int sIdxODBC[] = {0,1,2,3,4,5,6,7,8,9};
static boost::regex reFr("((?:0[1-9])|(?:[12][0-9])|(?:3[01]))/((?:0[1-9])|(?:1[0-2]))/([0-9]{4}) ((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])(?:\\.[0-9]+)?");
static int sIdxFr[] = {0,3,2,1,4,5,6,0,0,0};

	int *sIdx = 0;
	boost::smatch what;
	if (boost::regex_match(horo,what,reODBC))
		sIdx = sIdxODBC;
	else if (boost::regex_match(horo,what,reFr))
		sIdx = sIdxFr;

	if (sIdx != 0)
	{
		struct tm sTime;
		::memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = atoi(what.str(sIdx[3]).c_str());
		sTime.tm_mon  = atoi(what.str(sIdx[2]).c_str()) - 1;
		sTime.tm_year = atoi(what.str(sIdx[1]).c_str()) - 1900;
		sTime.tm_hour = atoi(what.str(sIdx[4]).c_str());
		sTime.tm_min  = atoi(what.str(sIdx[5]).c_str());
		sTime.tm_sec  = atoi(what.str(sIdx[6]).c_str());
		sTime.tm_isdst = -1;

		ulTime = mktime(&sTime);

		time_t now = ulTime; // on est pas forcément en même dst que le timestamp

		struct tm *utc = gmtime(&now);
		utc->tm_isdst = -1;
		time_t utcTime = mktime(utc);

		struct tm *locTime = localtime(&now);
		locTime->tm_isdst = -1;
		time_t local = mktime(locTime);

		long localTimeOffsetSeconds = local - utcTime;

		if (sIdx[9] != 0 && what.length(sIdx[9]) != 0)
		{
			ulTime += localTimeOffsetSeconds;
		}
		else if (sIdx[8] != 0 && what.length(sIdx[8]) != 0)
		{
			int offset = atoi(what.str(sIdx[7]).c_str()) * 3600;
			if (offset < 0)
				offset -= atoi(what.str(sIdx[8]).c_str()) * 60;
			else
				offset += atoi(what.str(sIdx[8]).c_str()) * 60;

			ulTime += (localTimeOffsetSeconds - offset);
		}
		else if (!m_localTime)
		{
			ulTime += localTimeOffsetSeconds;
		}
	}
	else
		ulTime = 0;
}

struct Values 
{
	USHORT usState;
	_DEVIO_VALUE sValue;
	_DEVIO_TIME sTime;
};

USHORT ActionHistorical::proceedHisto(const std::string& formatCmd,const std::string& idName,const std::string& mode)
{
	USHORT usError = DEVIO_OK;
	_DEVIO_HISTO_RECORD histoRecord;
	bool firstPass = true;
	TablePtr tbl= TablePtr (new Table);
	std::string tableName =((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	std::string index="indexlasthistotime";
	std::map<string,Values> lastValues;
	stringMap lastHistoTime;
	
	if((mode == "Topkapi") && Interface::global().nhisto())
		tableName ="DT";

	if(!m_equipment.getDataBase()->isConnected())
	{
		setState( DEVIO_DISCONNECTION );
		return DEVIO_DISCONNECTION;
	}

	if( m_equipment.getDataBase()->OpenSchemaTable(tableName, *tbl,Interface::global().trace()) == DataBase::Failed )
	{
		m_udcnxHistorical = true; 	//deconnexion de l'equipement
		setState( DEVIO_NO_OK );
		return DEVIO_NO_OK;
	}

	if( m_equipment.getDataBase()->OpenSchemaColumn(tableName, *tbl,Interface::global().trace()) == DataBase::Failed )
	{
		m_udcnxHistorical = true; //deconnexion de l'equipement
		setState( DEVIO_NO_OK );
		return DEVIO_NO_OK;
	}

	if(m_equipment.getDataBase()->Execute(formatCmd, *tbl,Interface::global().trace()) == DataBase::Failed)
	{
		m_udcnxHistorical = true; //deconnexion de l'equipement
		setState( DEVIO_NO_OK );
		return DEVIO_NO_OK;
	}

	columnVector vColumnInfos;
	tbl->GetColumnInfos(vColumnInfos);

	if(vColumnInfos.empty())
	{
		setState(DEVIO_NO_OK);
		return DEVIO_NO_OK;
	}

	while(!tbl->ISEOF())
	{
		std::ostringstream oss;
		// récupérer l'ID (numéro de ligne )
		for (USHORT i = 0; i < vColumnInfos.size(); i++)
		{
			if( firstPass)
			{
				if(!tbl->ISEOF())
				{
					firstPass = false;
					tbl->MoveFirst();
				}
				else
				{
					setState( DEVIO_NO_DATA);
					return DEVIO_OK;
				}
			}

			std::string columnName  = vColumnInfos[i].columnName;
			if(_stricmp(columnName.c_str(),idName.c_str()) == 0)
			{
				_variant_t var;
				std::string sId;
				if(tbl->ISEOF())
				{
					setState( DEVIO_NO_DATA);
					return DEVIO_OK;
				}
				
				if(tbl->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
				{
					setState( DEVIO_NO_OK );
					return DEVIO_NO_OK;
				}
				else
				{
					DecodeTools::variant2string(sId, &var);
					oss << sId;
				}

				break;	
			}
		}
		// Récupere la valeur de chaque colonne
		if(mode == "Kerwin")
		{
			for (size_t i = 0; i < vColumnInfos.size(); i++)
			{		
				std::string columnName  = vColumnInfos[i].columnName;
				for(size_t j = 0; j < m_historicalRequest->usNumberOfData; j++ )
				{
					std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
					size_t p = str.rfind( "][" );
					if( p > 1 && p + 3 < str.length() )
					{
						std::string AdresseData = str.substr(p + 2, str.length() - p - 3),
						AdresseBloc = str.substr(1, p - 1);
						//Comparer les noms des colonnes de la table à celles entrées.
						if(_stricmp(AdresseData.c_str(),columnName.c_str()) == 0)
						{	
							VARIANT varToVar;
							_variant_t var;
							if(tbl->ISEOF())
							{
								setState( DEVIO_NO_DATA);
								return DEVIO_OK;
							}
							
							if(tbl->Get(columnName,var,Interface::global().trace()) == DataBase::Success)
							{
								varToVar = var.Detach();
							
								::memset( &histoRecord, 0, sizeof( _DEVIO_HISTO_RECORD ));
								histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
								::strcpy( (char*)histoRecord.aucBlocAddress,AdresseBloc.c_str());
								::strcpy( (char*)histoRecord.aucDataAddress,  AdresseData.c_str());
								histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;
								proceedHoro(oss.str(), histoRecord.sTime.ulTimeT );

								DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(histoRecord.usObjectType), histoRecord.sValue);
								histoRecord.usState = devioValue << varToVar;


								if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
								{
									m_numberOfHistoricalRecord++;

									lastValues[columnName].usState = histoRecord.usState;
									lastValues[columnName].sValue = histoRecord.sValue;
									lastValues[columnName].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
									std::ostringstream ss;
									ss << histoRecord.sTime.ulTimeT;
									lastHistoTime[index] = ss.str();
								
								}
							}
							else
							{
								setState( DEVIO_NO_OK );
								return DEVIO_NO_OK;
							}
						}
					}
				}
				
			}
			oss.str("");
			tbl->MoveNext();
		}	
		else if(mode == "Topkapi")
		{
			std::string dataAddr;
			std::string dataValue;

			for (size_t i = 0; i < vColumnInfos.size(); i++)
			{	
				if(tbl->ISEOF())
				{
					setState( DEVIO_NO_DATA);
					return DEVIO_OK;
				}

				std::string columnName  = vColumnInfos[i].columnName;
				if(_stricmp(columnName.c_str(),"EVTCELLULE") == 0)
				{
					variant_t var;
					if(tbl->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
					{
						setState( DEVIO_NO_OK );
						return DEVIO_NO_OK;
					}
					else
						DecodeTools::variant2string(dataAddr, &var);	
				}

				if(_stricmp(columnName.c_str(),"EVTVALUE") == 0)
				{
					variant_t var;
					if(tbl->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
					{
						setState( DEVIO_NO_OK );
						return DEVIO_NO_OK;
					}
					else
						DecodeTools::variant2string(dataValue, &var);			
				}

				if(!dataAddr.empty() && !dataValue.empty())
					break;
			}

			for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
			{
				std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
				size_t p = str.rfind( "][" );
				if( p > 1 && p + 3 < str.length() )
				{
					std::string AdresseData = str.substr(p + 2, str.length() - p - 3),
					AdresseBloc = str.substr(1, p - 1);
					
					if(_stricmp(AdresseData.c_str(),dataAddr.c_str()) == 0)
					{

						::memset( &histoRecord, 0, sizeof( _DEVIO_HISTO_RECORD ));
						histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						::strcpy( (char*)histoRecord.aucBlocAddress,AdresseBloc.c_str());
						::strcpy( (char*)histoRecord.aucDataAddress,  AdresseData.c_str());
						histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;
						proceedHoro(oss.str(), histoRecord.sTime.ulTimeT );

						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(histoRecord.usObjectType), histoRecord.sValue);
						histoRecord.usState = devioValue << dataValue;


						if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
						{
							m_numberOfHistoricalRecord++;

							lastValues[dataAddr].usState = histoRecord.usState;
							lastValues[dataAddr].sValue = histoRecord.sValue;
							lastValues[dataAddr].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
							std::ostringstream ss;
							ss << histoRecord.sTime.ulTimeT;
							lastHistoTime[index] = ss.str();
						}
					}
				}
			}

			oss.str("");
			tbl->MoveNext();
		}
	}

	if(!lastValues.empty())
	{
		for(DEVIO_OBJECT_NUMBER j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string adresseData = str.substr(p + 2, str.length() - p - 3);
				std::map<string,Values>::iterator it = lastValues.find(adresseData);
				if (it != lastValues.end())
				{
					m_historicalRequest->sObject[j].sValue = lastValues[adresseData].sValue;
					m_historicalRequest->sObject[j].sTime.ulTimeT= lastValues[adresseData].sTime.ulTimeT;
					m_historicalRequest->sObject[j].sTime.usMs = 0;
					m_historicalRequest->sObject[j].usState=lastValues[adresseData].usState;
				}
			}
		}

		::strcpy((char*)m_historicalRequest->sHistorical.achIEContext,lastHistoTime[index].c_str());
		usError=DEVIO_OK;
	}

	if( m_numberOfHistoricalRecord )
		setState( DEVIO_OK );
	else
		setState( DEVIO_NO_DATA);
		
	return usError;
}

}}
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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"

namespace DevIO { namespace S7IE {

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_client(0)
	, m_currentData(0)
	, m_udcnxReadData(false)
	, m_commonDecoding(false)
{
}
std::string ActionReadData::traceName() const
{
	return "Reading Data";
}
ActionReadData::~ActionReadData()
{
	// deconnexion de l'équipement
	if( m_udcnxReadData)
	{
		m_equipment.wantToStop();
		DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								"",
								"",
								(PSZ)m_readWriteRequest->aucEquipmentAddress,
								"" );
	}
}

Action::Result ActionReadData::start()
{
	TraceFunction tf(id, "ActionReadData::start", "trace starting", "trace   ending");

	if ( m_equipment.disconnectionWaiting() || 
			m_equipment.blocIsPending((PSTR)m_readWriteRequest->aucBlocAddress)	)
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( !checkEquipmentConnected())
	{
		//deconnexion de l'equipement
		m_udcnxReadData = true;
		setAllDataState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Bad IO Type for input")
			% id;
		setAllDataState( DEVIO_ILLEGAL );
	}

	if ( !setup() ) 
		return Failed;

	// Vérifier l'adresse du bloc, commencent par le décodage 
	// de l'adresse qui est sous la forme 
	// [DBusDBNumber/usByteNumber] ou [A|E|M|T|Z/usByteNumber]
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);

	boost::regex blocAddressFilterDB("DB([0-9]+)\\/([0-9]+)");
	boost::regex blocAddressFilterAEMTZ("([AEMTZ])\\/([0-9]+)");
	boost::smatch mResult;

	if (boost::regex_match(blocAddress, mResult, blocAddressFilterDB))
	{
		m_commonDecoding = true;
		int db = std::atoi (mResult.str(1).c_str());
		int start = std::atoi(mResult.str(2).c_str());
		return startCliReadCommonDecodingAction(start, S7AreaDB, db);
	}
	else if(boost::regex_match(blocAddress, mResult, blocAddressFilterAEMTZ))
	{
		int area = 0;
		S7Area(mResult.str(1), area);
		int start = std::atoi(mResult.str(2).c_str());
		m_commonDecoding = true;
		return startCliReadCommonDecodingAction(start, area);
	}
	
	return startCliReadAction();
}

Action::Result ActionReadData::startCliReadAction()
{
	int DBNum=0, Start=0, WLen=0, Area=0, Amount=0, ArrayLong=0;
	std::string Type;
	bool isarray = false;
	while(m_currentData < m_readWriteRequest->usNumberOfData)
	{
		if(decodeDataBool(m_readWriteRequest->sObject[m_currentData]))
		{
			int Bit;
			if(decodeAddressDataBlockBool(m_readWriteRequest->sObject[m_currentData], DBNum, WLen, Area, Start, Bit, Amount))
			{
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, Bit, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
			}
			else if(decodeAddressAEMBool(m_readWriteRequest->sObject[m_currentData], WLen, Area, Start, Bit, Amount))
			{
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, Bit, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Bad data address")
					% id;
				setDataState(m_currentData ,DEVIO_BAD_CONFIG);
				++m_currentData;
			}
		}
		else if (decodeAddressDataBlock(m_readWriteRequest->sObject[m_currentData], DBNum, WLen, Area, Start, Type, Amount, isarray, ArrayLong))
		{
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, 0, m_currentData, isarray, ArrayLong));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
		}
		else if(decodeAddressAEM(m_readWriteRequest->sObject[m_currentData], WLen, Area, Start, Type, Amount, isarray, ArrayLong))
		{
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, 0, m_currentData, isarray, ArrayLong));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
		}
		else if(decodeAddressTimer(m_readWriteRequest->sObject[m_currentData], WLen, Area, Start, Amount))
		{		
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, "", Amount, 0, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );	
		}
		else if(decodeAddressCounter(m_readWriteRequest->sObject[m_currentData], WLen, Area, Start, Amount))
		{
				m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, "", Amount, 0, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Bad data address")
				% id;
			setDataState(m_currentData ,DEVIO_BAD_CONFIG);
			++m_currentData;
		}
	}	
return Completed;
}
Action::Result ActionReadData::startCliReadCommonDecodingAction(int Start ,int Area, int DBNum)
{
	USHORT size = 0;
	for(USHORT usCmp = 0 ; usCmp < m_readWriteRequest->usNumberOfData ; usCmp++)
	{
		USHORT usByteNumber = 0;
		USHORT usBitNumber = 0;
		DEVIO_SRV_OBJECT sObject =  m_readWriteRequest->sObject[usCmp];
		if(!getAddressByteNumber(usByteNumber, usBitNumber, sObject))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(<%s>): Bad data address or bloc address")
					% id;
			setDataState(usCmp ,DEVIO_BAD_CONFIG);
			return Failed;
		}
		
		USHORT usObjectSizeEncoded = 0;
		if(sObject.usType == DEVIO_DATA_STRING)
		{
			if(strstr((PSZ)sObject.aucParameters,"DT"))
				usObjectSizeEncoded += 8;
			else if(strstr((PSZ)sObject.aucParameters,"S5TIME") || strstr((PSZ)sObject.aucParameters,"DATE"))
				usObjectSizeEncoded += sizeof(USHORT);
			else if(strstr((PSZ)sObject.aucParameters,"TIME") || strstr((PSZ)sObject.aucParameters,"TOD"))
				usObjectSizeEncoded += sizeof(ULONG);
			else
				usObjectSizeEncoded += sObject.sValue.sBuffer.usLengthMax/sizeof(USHORT);
		}
		else if(sObject.usType == DEVIO_DATA_ARRAY)
			usObjectSizeEncoded += sObject.sValue.sBuffer.usLengthMax;
		else
			DevIOPDUGetSizeObjetInByte( sObject, &usObjectSizeEncoded);

		// mémoriser l'indice de l'octets le plus grands, décodé/encodé dans le PDU	
		if(usObjectSizeEncoded + usByteNumber > size)		
			size = usObjectSizeEncoded + usByteNumber ;  
	}
	

	m_actionReadSubAction.reset( new ActionReadSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, 0, Area, Start, "", size, 0, 0, false, 0, m_commonDecoding ));
	return startSubAction( castDevIOSharedPtr( m_actionReadSubAction ) );
}

Action::Result ActionReadData::processEvent(const EventEndSubAction & evnt)
{
	TraceFunction tf(id, "ActionReadData::processEvent", "trace starting", "trace   ending");

	if ( m_equipment.disconnectionWaiting())
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_actionReadSubAction.get() )
	{
		ActionReadSubAction::Ptr actionReadSubAction = m_actionReadSubAction;
		m_actionReadSubAction.reset();
		if ( evnt.result == Failed )
		{
			setAllDataState(actionReadSubAction->status());
			if (actionReadSubAction->client() == 0)
				m_udcnxReadData = true;
			return Failed;
		}

		int connected = 0;
		Cli_GetConnected(m_client, &connected);
		if ( connected == 0 )
		{
			//deconnexion de l'equipement
			m_udcnxReadData = true;
			setAllDataState( DEVIO_MAX_ECHANGES );
			return Failed;
		}

		if(!m_commonDecoding)
		{
			m_currentData++;
			if (m_currentData >= m_readWriteRequest->usNumberOfData)
				return evnt.result;
			else
				return startCliReadAction();
		}
	}

	return evnt.result;
}
//------------------------------------------   ActionReadSubAction-----------------------------------------
ActionReadSubAction::ActionReadSubAction( Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum, int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit,
										int currentData, bool isarray, int ArrayLong, bool commonDecoding)
	: ActionReadS7(equipment, readWriteRequest, client, DBNum, WLen, Area, Start, Type, Amount, Bit, currentData, isarray, ArrayLong, commonDecoding)
	, m_readWriteRequest( readWriteRequest )
{
}

}}

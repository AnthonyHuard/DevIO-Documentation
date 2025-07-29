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
	#pragma warning( disable : 4275 4786 4503)
#endif

#include "stdafx.h"
#include "ActionWriteData.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace S7IE{
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_client(0)
	, m_currentData(0)
	, m_udcnxWriteData(false)
	, m_blocDecoding(false)
{
	equipment.addPendingBloc((PSTR)m_readWriteRequest->aucBlocAddress);
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

ActionWriteData::~ActionWriteData()
{
	// Deconnexion de l'équipement
	if( m_udcnxWriteData)
	{
		m_equipment.wantToStop();
		DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								"",
								"",
								(PSZ)m_readWriteRequest->aucEquipmentAddress,
								"" );
	}

	m_equipment.removePendingBloc((PSTR)m_readWriteRequest->aucBlocAddress);
}

Action::Result ActionWriteData::start()
{
	if ( m_equipment.disconnectionWaiting())
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( !checkEquipmentConnected())
	{
		setAllDataState( DEVIO_MAX_ECHANGES );
		//deconnexion de l'equipement
		m_udcnxWriteData = true;
		return Failed;
	}

	if (!setup() ) return Failed;

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}
	if ( m_readWriteRequest->usNumberOfData == 0 )
		return Failed;

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);

	// Vérifier l'adresse du bloc, commencent par le décodage 
	// de l'adresse du bloc qui est sous la forme 
	// [DBusDBNumber/usByteNumber] ou [A|E|M|T|Z/usByteNumber]
	boost::regex blocAddressFilter("DB([0-9]+)\\/([0-9]+)");
	boost::regex blocAddressFilterAEMTZ("([AEMTZ])\\/([0-9]+)");
	boost::cmatch mResult;
	
	if (boost::regex_search(blocAddress.c_str(), mResult, blocAddressFilter))
	{
		m_blocDecoding = true;
		m_blocArea = S7AreaDB;
		m_blocDBNum = std::atoi (mResult[1].str().c_str());
		m_blocByteNumber = (USHORT)std::atoi (mResult[2].str().c_str());
		return startCliWriteBlocAction();
	}
	else if(boost::regex_search(blocAddress.c_str(), mResult, blocAddressFilterAEMTZ))
	{
		m_blocDecoding = true;
		S7Area(mResult[1].str(),m_blocArea);
		m_blocByteNumber = (USHORT)std::atoi (mResult[2].str().c_str());
		return startCliWriteBlocAction();
	}
	
	return startCliWriteAction();
}

Action::Result ActionWriteData::startCliWriteAction()
{
	int DBNum =0,Start=0,WLen=0,Area=0,Amount=0,ArrayLong=0;
	std::string Type;
	bool isarray = false;
	while(m_currentData < m_readWriteRequest->usNumberOfData)
	{
		if(decodeDataBool(m_readWriteRequest->sObject[m_currentData]))
		{
			int Bit;
			if(decodeAddressDataBlockBool(m_readWriteRequest->sObject[m_currentData], DBNum, WLen, Area, Start, Bit, Amount))
			{
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, Bit, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );
			}
			else if(decodeAddressAEMBool(m_readWriteRequest->sObject[m_currentData], WLen, Area, Start, Bit, Amount))
			{
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, Bit, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address")
					% m_equipment.id;
				setDataState(m_currentData ,DEVIO_BAD_CONFIG);
				++m_currentData;
			}
		}
		else if (decodeAddressDataBlock(m_readWriteRequest->sObject[m_currentData],DBNum,WLen,Area,Start,Type,Amount,isarray,ArrayLong))
		{
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, 0, m_currentData, isarray, ArrayLong));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );
		}
		else if(decodeAddressAEM(m_readWriteRequest->sObject[m_currentData],WLen,Area,Start,Type,Amount,isarray,ArrayLong))
		{
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, Type, Amount, 0, m_currentData, isarray, ArrayLong));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );
		}
		else if(decodeAddressTimer(m_readWriteRequest->sObject[m_currentData],WLen,Area,Start,Amount))
		{		
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, "", Amount, 0, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );	
		}
		else if(decodeAddressCounter(m_readWriteRequest->sObject[m_currentData],WLen,Area,Start,Amount))
		{
				m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, DBNum, WLen, Area, Start, "", Amount, 0, m_currentData, false, 0));
				return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address")
				% m_equipment.id;
			setDataState(m_currentData ,DEVIO_BAD_CONFIG);
			++m_currentData;
		}
	}
		
return Completed;
}
Action::Result ActionWriteData::startCliWriteBlocAction()
{
	DEVIO_SRV_OBJECT sObject =  m_readWriteRequest->sObject[m_currentData];
	USHORT usBitNumber = 0;
	if(!getAddressByteNumber(m_blocByteNumber, usBitNumber, sObject))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad data address or bloc address")
				% m_equipment.id;
		setDataState(m_currentData ,DEVIO_BAD_CONFIG);
		return Failed;
	}

	USHORT usObjectSizeEncoded = 0;
	int WLen = 0;
	std::string sDataType = "";
	// sur combien d'octets est codée la valeur ?
	if(sObject.usType == DEVIO_DATA_STRING)
		getSizeStringParameters(sObject, usObjectSizeEncoded, sDataType, m_blocByteNumber, WLen);
	else if(sObject.usType == DEVIO_DATA_ARRAY)
		usObjectSizeEncoded = sObject.sValue.sBuffer.usLengthMax;
	else
		DevIOPDUGetSizeObjetInByte(sObject,	&usObjectSizeEncoded);

	m_actionWriteSubAction.reset( new ActionWriteSubAction( m_equipment, m_readWriteRequest, m_client, m_blocDBNum, WLen, m_blocArea, m_blocByteNumber, sDataType, usObjectSizeEncoded, usBitNumber, m_currentData, false, usObjectSizeEncoded, m_blocDecoding));
	return startSubAction( castDevIOSharedPtr( m_actionWriteSubAction ) );

return Completed;
}

void ActionWriteData::getSizeStringParameters(DEVIO_SRV_OBJECT sObject, USHORT& usObjectSizeEncoded, std::string& sDataType, 
										  USHORT& usByteNumber, int& wlen)
{
	if(strstr((PSZ)sObject.aucParameters,"DT"))
	{	
		usObjectSizeEncoded += 8;
		sDataType = "DT";
		wlen = S7WLByte;
	}
	else if(strstr((PSZ)sObject.aucParameters,"S5TIME"))
	{
		usObjectSizeEncoded += sizeof(USHORT);
		sDataType = "S5TIME";
		wlen = S7WLWord;
	}
	else if(strstr((PSZ)sObject.aucParameters,"DATE"))
	{
		usObjectSizeEncoded += sizeof(USHORT);
		sDataType = "DATE";
		wlen = S7WLWord;
	}
	else if(strstr((PSZ)sObject.aucParameters,"TIME"))
	{
		usObjectSizeEncoded += sizeof(ULONG);
		sDataType = "TIME";
		wlen = S7WLDWord;
	}
	else if(strstr((PSZ)sObject.aucParameters,"TOD"))
	{
		usObjectSizeEncoded += sizeof(ULONG);
		sDataType = "TOD";
		wlen = S7WLDWord;
	}
	else
	{
		usObjectSizeEncoded += sObject.sValue.sBuffer.usLengthMax/sizeof(USHORT);
		sDataType = "STRING";
		usByteNumber -= 2;
		wlen = S7WLByte;
	}
}

Action::Result ActionWriteData::processEvent(const EventEndSubAction & evnt)
{
	if ( m_equipment.disconnectionWaiting())
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_actionWriteSubAction.get() )
	{
		ActionWriteSubAction::Ptr actionWriteSubAction = m_actionWriteSubAction;
		m_actionWriteSubAction.reset();
		if ( evnt.result == Failed )
		{
			setDataState(m_currentData, actionWriteSubAction->status());
			if (actionWriteSubAction->client() == 0)
				m_udcnxWriteData = true;
			return Failed;
		}

		int connected = 0;
		Cli_GetConnected(m_client, &connected);
		if ( connected == 0 )
		{
			//deconnexion de l'equipement
			m_udcnxWriteData = true;
			setAllDataState( DEVIO_MAX_ECHANGES );
			return Failed;
		}

		m_currentData++;
		if (m_currentData >= m_readWriteRequest->usNumberOfData)
			return evnt.result;
		else if(!m_blocDecoding)
			return startCliWriteAction();
		else
			return startCliWriteBlocAction();
	}

	return evnt.result;
}
//------------------------------------------ActionWriteSubAction-----------------------------------------
ActionWriteSubAction::ActionWriteSubAction( Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum,
	int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int currentData, bool isarray, int arrayLong, bool blocDecoding)
	: ActionWriteS7(equipment, readWriteRequest, client, DBNum, WLen, Area, Start, Type, Amount, Bit, currentData, isarray, arrayLong, blocDecoding)
	, m_readWriteRequest( readWriteRequest )
{ 
}

}}
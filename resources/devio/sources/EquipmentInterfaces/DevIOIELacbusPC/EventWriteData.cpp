//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#include "stdafx.h"
#include "EventWriteData.h"
#include "FR1000.h"
#include "Interface.h"

namespace DevIO { namespace LacbusPCIE
{

EventWriteData::EventWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: m_readWriteRequest( readWriteRequest )
{
}

void EventWriteData::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

bool EventWriteData::checkAddr()
{
	std::string parameter =  std::string((PSZ) m_readWriteRequest->aucEquipmentParameters);
	std::string eqAddr = std::string((PSZ) m_readWriteRequest->aucEquipmentAddress);
	std::string itemAddr = std::string((PSZ) m_readWriteRequest->sObject[0].aucAddress);
	bLacbus = false;
	bLock = false;
	item = 0;
	dataType = "";
	
	const boost::regex rtuFilter("([0-9]+)");
	boost::smatch what;
	if ( boost::regex_search(eqAddr, what, rtuFilter ) )
	{
		numRTU = atoi(what[1].str().c_str());
		if(numRTU > 500)
			return false;
	}
	else
		return false;

	if((itemAddr==AD_SHUTDONE) ||
	   (itemAddr==AD_UPDATE_TIME)||
	   (itemAddr==AD_CNX_CMD1)||
	   (itemAddr==AD_CNX_CMD2)||
	   (itemAddr==AD_CNX_TIME)	)
	{
		dataType = itemAddr;
		return true;
	}
	else if(strstr(itemAddr.c_str(),AD_AO))
	{
		const boost::regex Filter("AO([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_AO;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;

		bLacbus = true;
	}	
	else if(strstr(itemAddr.c_str(),AD_DO))
	{
		const boost::regex Filter("DO([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_DO;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;

		bLacbus = true;
	}
	else if(strstr(itemAddr.c_str(),AD_AI))
	{
		const boost::regex Filter("AI([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_AI;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;
		bLacbus = true;
	}
	else if(strstr(itemAddr.c_str(),AD_TC))
	{
		const boost::regex Filter("TC([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_TC;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;
	}
	else if(strstr(itemAddr.c_str(),AD_TR))
	{
		const boost::regex Filter("TR([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_TR;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;
	}
	else if(strstr(itemAddr.c_str(),AD_TL))
	{
		const boost::regex Filter("TL([0-9]+)");
		boost::smatch whatitem;
		if ( boost::regex_search(itemAddr, whatitem, Filter ) )
		{
			dataType = AD_TL;
			item = atoi(whatitem[1].str().c_str());
		}
		else
			return false;
	}
	
	else
	{
		return false;
	}

	if(strstr(parameter.c_str(),"-LOCK"))
		bLock = true;

	return true;
}

bool EventWriteData::EncodeUpdateTime(PtrLacbusPCMsg &lacbusPCMsg)
{
	LacbusPCMsg::BlockPtr Block;
	LacbusPCMsg::BlockList Blocks;
	FILETIME f_now;
	SYSTEMTIME s_now;
	GetLocalTime(&s_now);
	SystemTimeToFileTime(&s_now,&f_now);
	Block.reset( new LacbusPCMsg::BlockH(f_now));
	Blocks.clear();
	Blocks.push_back(Block);
	lacbusPCMsg.reset( new LacbusPCMsg(Blocks,numRTU));
	try{	
		(*lacbusPCMsg.get()) << Blocks;
	}
	catch ( LacbusPCMsg::MissingData & )
	{		
		return false;
	}
	return true;
}

bool EventWriteData::EncodeShutDone(PtrLacbusPCMsg &lacbusPCMsg)
{
	LacbusPCMsg::BlockPtr Block;
	LacbusPCMsg::BlockList Blocks;		
	Block.reset( new LacbusPCMsg::BlockC(5,true));
	Blocks.clear();
	Blocks.push_back(Block);
	lacbusPCMsg.reset( new LacbusPCMsg(Blocks,numRTU));
	try{	
		(*lacbusPCMsg.get()) << Blocks;
	}
	catch ( LacbusPCMsg::MissingData & )
	{	
		return false;
	}
	return true;
}

bool EventWriteData::EncodeCnxCmd(PtrLacbusPCMsg &lacbusPCMsg)
{
	LacbusPCMsg::BlockPtr BlockD,BlockS;
	LacbusPCMsg::BlockList Blocks;

	Blocks.clear();
	BlockD.reset( new LacbusPCMsg::BlockD(Interface::global().GetRtuCnxTime(numRTU)));
	Blocks.push_back(BlockD);
	if( dataType == AD_CNX_CMD2)
	{
		BlockS.reset( new LacbusPCMsg::BlockS());
		Blocks.push_back(BlockS);
	}
	lacbusPCMsg.reset( new LacbusPCMsg(Blocks,numRTU));
	try{	
		(*lacbusPCMsg.get()) << Blocks;
	}
	catch ( LacbusPCMsg::MissingData & )
	{
		return false;
	}
	return true;
}

bool EventWriteData::EncodeWriteData(PtrLacbusPCMsg &lacbusPCMsg)
{
	UISerializer &uiSerializer = UISerializer::UISerializer(numRTU,'C',bLacbus);
	if(bLacbus)
	{
		if(dataType == AD_DO)
		{
			uiSerializer << UISerializer::Blockf(item,(bool)(m_readWriteRequest->sObject[0].sValue.b==FALSE) ? false:true , bLock ? Equipment::LOCK_AND_VALUE : Equipment::VALUE_NO_LOCK);
		}
		else if(dataType == AD_AO)
		{
			uiSerializer << UISerializer::Blockf(item,(double) m_readWriteRequest->sObject[0].sValue.d , bLock ? Equipment::LOCK_AND_VALUE : Equipment::VALUE_NO_LOCK);
		}
		else if(dataType == AD_AI)
		{
			uiSerializer << UISerializer::Blockf(item,(double) m_readWriteRequest->sObject[0].sValue.d , true,Equipment::VALUE_NO_LOCK);
		}
		else
			return false;
	}
	else
	{
		if(dataType == AD_TC)
		{
			uiSerializer << UISerializer::Blocka(item,(bool)(m_readWriteRequest->sObject[0].sValue.b==FALSE) ? false:true , bLock );
		}
		else if(dataType == AD_TR)
		{
			uiSerializer << UISerializer::BlockbS(item,(USHORT)m_readWriteRequest->sObject[0].sValue.us,bLock);
		}
		else if(dataType == AD_TL)
		{
			uiSerializer << UISerializer::Blockc(item,(ULONG)m_readWriteRequest->sObject[0].sValue.ul);
		}
		else
			return false;
	}
	uiSerializer.finalize();
	uiSerializer.getfirstbuffer();
	lacbusPCMsg.reset( new LacbusPCMsg(uiSerializer));
	try{	
		(*lacbusPCMsg.get()) << uiSerializer;
	}
	catch ( LacbusPCMsg::MissingData & )
	{			
		return false;
	}
	return true;
}

void EventWriteData::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventWriteData ");
	if ( m_readWriteRequest->usNumberOfData == 0 )
	{
		m_readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: No data to  write");
		return;
	}
	if( m_readWriteRequest->usNumberOfData > 1)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: Write multi data not supported");
		setState(DEVIO_NOT_SUPPORTED);
		return;
	}
	if( m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: DATA:%s not a output") % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
		setState(DEVIO_ILLEGAL);
		return;
	}
	if(( m_readWriteRequest->sObject[0].usType == DEVIO_DATA_BOOL)&&(m_readWriteRequest->sObject[0].sValue.b == FALSE)&&(m_readWriteRequest->sObject[0].aucAddress[0]=='_'))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n EventWriteData: DATA:%s is FALSE") % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
		setState(DEVIO_OK);
		return;
	}
	if(!checkAddr())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: Address Not Checked @eq:%s @data:%s") % (PSZ) m_readWriteRequest->aucEquipmentAddress % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
		setState(DEVIO_NOT_SUPPORTED);
		return;
	}
	
	//FR1000
	if(dataType == AD_CNX_TIME)
	{
		Interface::global().SetRtuCnxCmdTime(numRTU,m_readWriteRequest->sObject[0].sValue.us);
		setState(DEVIO_OK);
		return;
	}
	else
	{	
		DevIOFR1000 * pFR1000;
		pFR1000 = Interface::global().GLswVortex.get()->findFR1000(1);
		if(!pFR1000)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: critical Error not FR1000 ctx @eq:%s @data:%s")% (PSZ) m_readWriteRequest->aucEquipmentAddress % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
			setState(DEVIO_SYSTEM_ERROR);				
			return;	
		}
		PtrLacbusPCMsg lacbusPCMsg;
		bool bEncoded=false;

		if( dataType == AD_UPDATE_TIME)
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventWriteData EncodeUpdateTime");
			bEncoded = EncodeUpdateTime( lacbusPCMsg);
		}
		else if( dataType == AD_SHUTDONE)
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventWriteData EncodeShutDone");
			bEncoded = EncodeShutDone(lacbusPCMsg);
		}
		else if(( dataType == AD_CNX_CMD1)||(dataType == AD_CNX_CMD2))
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventWriteData EncodeCnxCmd");
			bEncoded = EncodeCnxCmd(lacbusPCMsg);
		}
		else
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n processing EventWriteData EncodeWriteData");
			bEncoded = EncodeWriteData(lacbusPCMsg);
		}

		if(!bEncoded)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: lacbusPCMsg not encoded @eq:%s @data:%s")% (PSZ) m_readWriteRequest->aucEquipmentAddress % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
			setState(DEVIO_BAD_CONFIG);	
			return;
		}

		if(!lacbusPCMsg.get()->isReadyToSend())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventWriteData: lacbusPCMsg is not ready to be send@eq:%s @data:%s")% (PSZ) m_readWriteRequest->aucEquipmentAddress % (PSZ) m_readWriteRequest->sObject[0].aucAddress;
			setState(DEVIO_BAD_CONFIG);	
			return;
		}
		pFR1000->PushLacbusPCMsg(lacbusPCMsg,m_readWriteRequest);
		if(pFR1000->connected())
		{
			if(pFR1000->HaveMsgsToSend() == 1)
				Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventSendMsgs(pFR1000->m_numFR1000));
		}
	}

}

void EventWriteData::setState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}




}}
//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif
#include "Lernefront.h"
#include "EventLerne.h"
#include "ActionLerne.h"




//extern LERNE_CONTEXT G_LerneCtx;
extern LERNE_CONTEXT G_LerneCtx;




void EventQuit::process()
{
	G_LerneCtx.pLogMsg("DevioLerneFront","Processing EventQuit");
	//DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventQuit");
	G_LerneCtx.eventManager.quit();
}

//-----------------------------------------------------------------------------
// class EventRafraichis
//-----------------------------------------------------------------------------
EventRafraichis::EventRafraichis(MESSAGE aMsg)
: id( std::string(aMsg.Satellite) )
, msg(aMsg)
{
}

void EventRafraichis::process()
{
	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( id );
	equipment->startAction( new ActionRafraichis(*equipment,msg) );
}
//-----------------------------------------------------------------------------
// class EventHistorique
//-----------------------------------------------------------------------------
EventHistorique::EventHistorique(MESSAGE aMsg)
: EventRafraichis(aMsg)
{
}
void EventHistorique::process()
{

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( id );

	equipment->startAction( new ActionHistorique(*equipment,msg) );
}
//-----------------------------------------------------------------------------
// class EventPoolRadio
//-----------------------------------------------------------------------------
EventPoolRadio::EventPoolRadio(std::string aId)
: id(aId)
{
	
}

void EventPoolRadio::process()
{
	iiRadios itR = G_LerneCtx.Radios.find(id);
	if(itR != G_LerneCtx.Radios.end())
	{
		PtrRadio ptrRadio = itR->second;
		if(!ptrRadio->empty())
		{
			MESSAGE msg = ptrRadio->front();
			int iType = atoi(msg.TypeInfo);

			ptrRadio->pop_front();
			if(iType == RAFRAICHIS)
				ptrRadio->push_back(msg);
			if(iType == RAFRAICHIS_RADIO)
				sprintf(msg.TypeInfo,"%02d",RAFRAICHIS );

			EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( std::string(msg.Satellite) );
			equipment->SetRadio(true);
			
			if(iType == RAFRAICHIS)
				equipment->startAction( new ActionPoolRadio(*equipment,msg) );	
			else
				equipment->startAction( new ActionWrite(*equipment,msg) );
		}
	}
	
}
//-----------------------------------------------------------------------------
// class EventSetRadioPriority
//-----------------------------------------------------------------------------
EventSetRadioPriority::EventSetRadioPriority(std::string aId)
: id(aId)
{
	
}

class compare
{	
	public:
		compare(std::string aId):id(aId){}
		bool operator()(MESSAGE msg)
		{ 
			if(atoi(msg.TypeInfo) == RAFRAICHIS)
				return (id == std::string(msg.Satellite));
			else
				return false;
		}
	private:
		std::string id;	
};


void EventSetRadioPriority::process()
{
	iiRadios itRs = G_LerneCtx.Radios.find(id);
	if(itRs != G_LerneCtx.Radios.end())
	{
		PtrRadio ptrRadio = itRs->second;
		if(!ptrRadio->empty())
		{
			iRadio itR = std::find_if(ptrRadio->begin(),ptrRadio->end(), compare(id) );
			if(itR != ptrRadio->end() )
			{
				if(itR != ptrRadio->begin())
				{
					MESSAGE msg = *itR;
					/*sprintf(msg.TypeInfo,"%02d",RAFRAICHIS_RADIO);msg.TypeInfo = RAFRAICHIS_RADIO;*/
					ptrRadio->erase(itR);
					ptrRadio->push_front(msg);
				}
			}
		}
	}
	
}

//-----------------------------------------------------------------------------
// class EventTimerCnx
//-----------------------------------------------------------------------------
EventTimerRetry::EventTimerRetry(const std::string & aId,
											const DevIOTimerEvent & timerEvent)
: DevIOTimerEvent( timerEvent )
, id( aId )
{
}

void EventTimerRetry::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventTimerRetry","Processing Retry Cnx for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}
//-----------------------------------------------------------------------------
// class EventTimerRafraichis
//-----------------------------------------------------------------------------
EventTimerRafraichis::EventTimerRafraichis(const std::string & aId,
											const DevIOTimerEvent & timerEvent)
: DevIOTimerEvent( timerEvent )
, id( aId )
{
}

void EventTimerRafraichis::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventTimerRafraichis","Processing EventTimerRafraichis for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}
//-----------------------------------------------------------------------------
// class EventTimerRadio
//-----------------------------------------------------------------------------
EventTimerRadio::EventTimerRadio(const std::string & aId,
											const DevIOTimerEvent & timerEvent)
: DevIOTimerEvent( timerEvent )
, id( aId )
{
}

void EventTimerRadio::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventTimerRadio","Processing EventTimerRadio for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}

//-----------------------------------------------------------------------------
// class EventTimerCnxRadio
//-----------------------------------------------------------------------------
EventTimerCnxRadio::EventTimerCnxRadio(const std::string & aId,
											const DevIOTimerEvent & timerEvent)
: DevIOTimerEvent( timerEvent )
, id( aId )
{
}

void EventTimerCnxRadio::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventTimerCnxRadio","Processing EventTimerCnxRadio for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}
//-----------------------------------------------------------------------------
// class EventTimerStayInLive
//-----------------------------------------------------------------------------
EventTimerStayALive::EventTimerStayALive(const std::string & aId,
											const DevIOTimerEvent & timerEvent)
: DevIOTimerEvent( timerEvent )
, id( aId )
{
}

void EventTimerStayALive::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventTimerStayALive","Processing EventTimerStayALive for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( id );

	equipment->startAction( new ActionDcnx(*equipment) );
	
}

//-----------------------------------------------------------------------------
// class EventCnx
//-----------------------------------------------------------------------------
EventCnx::EventCnx(const std::string & aId)
: id( aId )
{
}

void EventCnx::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventCnx","Processing EventCnx for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}
//-----------------------------------------------------------------------------
// class EventNotCnx
//-----------------------------------------------------------------------------
EventNotCnx::EventNotCnx(const std::string & aId,bool anotavailable)
: id( aId )
, notavailable(anotavailable)
{
}

void EventNotCnx::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventNotCnx","Processing EventNotCnx for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		if(equipment->neverconnected())
			equipment->processEvent( *this );
	}
}

//-----------------------------------------------------------------------------
// class EventDcnx
//-----------------------------------------------------------------------------
EventDcnx::EventDcnx(const std::string & aId)
: id( aId )
{
}

void EventDcnx::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventDcnx","Processing EventDcnx for Equipment(%s)",id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}

EventIoCtrlState::EventIoCtrlState(const std::string & aId,USHORT aIoCtrlState)
: id( aId )
, usIoCtrlState( aIoCtrlState )
{
}

void EventIoCtrlState::process()
{

	G_LerneCtx.pLogMsg("DevioLerneFront EventIoCtrlState","Processing EventIoCtrlState: %d for Equipment(%s)",usIoCtrlState,id.c_str());

	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}
EventWrite::EventWrite(MESSAGE aMsg)
:id( std::string(aMsg.Satellite) )
,msg(aMsg) 
{
	
}
void EventWrite::process()
{
	EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( id );

	equipment->startAction( new ActionWrite(*equipment,msg) );

}

EventRadioWrite::EventRadioWrite(MESSAGE aMsg)
:id( std::string(aMsg.Satellite) )
,msg(aMsg) 
{
	
}
void EventRadioWrite::process()
{
	iiRadios itR = G_LerneCtx.Radios.find(id);
	if(itR != G_LerneCtx.Radios.end())
	{
		PtrRadio ptrRadio = itR->second;
		ptrRadio->push_front(msg);
	}
}
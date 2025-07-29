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

#ifndef _Lerne_EventLerne_h
#define _Lerne_EventLerne_h


#include "Event.h"


#include <string>


class EventRafraichis : public Event
{
	public:
		EventRafraichis(MESSAGE aMsg);
	protected:
		virtual void process();
		std::string id;
		MESSAGE msg;

};
class EventHistorique : public EventRafraichis
{
	public: 
		EventHistorique(MESSAGE aMsg);
	protected:
		virtual void process();
};
class EventPoolRadio: public Event
{
	public: 
		EventPoolRadio(std::string aId);
	protected:
		virtual void process();
		std::string id;
		MESSAGE msg;

};
class EventSetRadioPriority: public Event
{
	public: 
		EventSetRadioPriority(std::string aId);
	protected:
		virtual void process();
		std::string id;
};

class EventTimerRetry : public Event, public DevIOTimerEvent
{
	public:
		EventTimerRetry(	const std::string & aId,
						const DevIOTimerEvent & timerEvent);

		const std::string id;

	protected:
		virtual void process();
};
class EventTimerRafraichis : public Event, public DevIOTimerEvent
{
	public:
		EventTimerRafraichis( const std::string & aId,
								const DevIOTimerEvent & timerEvent);

		const std::string id;

	protected:
		virtual void process();
};
class EventTimerRadio : public Event, public DevIOTimerEvent
{
	public:
		EventTimerRadio( const std::string & aId,
								const DevIOTimerEvent & timerEvent);

		const std::string id;

	protected:
		virtual void process();
};
class EventTimerCnxRadio : public Event, public DevIOTimerEvent
{
	public:
		EventTimerCnxRadio( const std::string & aId,
								const DevIOTimerEvent & timerEvent);

		const std::string id;

	protected:
		virtual void process();
};
class EventTimerStayALive : public Event, public DevIOTimerEvent
{
	public:
		EventTimerStayALive(	const std::string & aId,
			const DevIOTimerEvent & timerEvent);

		const std::string id;

	protected:
		virtual void process();
};

class EventCnx : public Event
{
	public:
		EventCnx(	const std::string & aId);

		const std::string id;

	protected:
		virtual void process();
};
class EventNotCnx : public Event
{
	public:
		EventNotCnx(	const std::string & aId,bool anotavailable=false);
		bool notavailable;
		const std::string id;

	protected:
		virtual void process();
		
};
class EventDcnx : public Event
{
	public:
		EventDcnx(	const std::string & aId);

		const std::string id;

	protected:
		virtual void process();
};

class EventIoCtrlState : public Event
{
	public:
		EventIoCtrlState(	const std::string & aId, USHORT aIoCtrlState);
		const std::string id;
		USHORT usIoCtrlState;
	protected:
		virtual void process();
		
};
class EventWrite : public Event
{
	public:
		EventWrite(MESSAGE aMsg);
	protected:
		virtual void process();
		std::string id;
		MESSAGE msg;
};
class EventRadioWrite : public Event
{
	public:
		EventRadioWrite(MESSAGE aMsg);
	protected:
		virtual void process();
		std::string id;
		MESSAGE msg;
};

#endif // _Lerne_Event_h

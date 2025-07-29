
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_EventCallbacks_h
#define _opcuaclient_EventCallbacks_h

#include "Event.h"
#include "Interface.h"
#include "Equipment.h"
#include <gcroot.h>

using namespace Opc::Ua;

namespace DevIO { namespace OPCUAClientIE {

	class EventOnDataChangeCallback : public Event
	{
		public:
			EventOnDataChangeCallback(Equipment::itemInfo& item);

			
			void setPvData(DEVIO_SRV_OBJECT& object, PCHAR data);
			Equipment::itemInfo item() { return m_item; }

		protected:
			virtual void process();

		private:
			Equipment::itemInfo m_item;
	};

	class EventOnReverseConnectCallback : public Event
	{
	public:
		EventOnReverseConnectCallback(bool s, std::string const& a, std::string const& ca, std::string const& e) : selectEndpoint(s), address(a), callAddress(ca), error(e) {}
		EventOnReverseConnectCallback(bool s, std::string const& a, std::string const& ca, ITransportWaitingConnection ^ c) : selectEndpoint(s), address(a), callAddress(ca), connection(c) {}

		gcroot<ITransportWaitingConnection ^> connection;
		std::string address;
		std::string callAddress;
		std::string error;
		bool selectEndpoint;

	protected:
		virtual void process();
	};
}}

#endif
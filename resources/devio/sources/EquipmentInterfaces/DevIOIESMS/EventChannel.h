//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IESMS_EventChannel_h
#define _IESMS_EventChannel_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"
#include "sms.h"


namespace DevIO { namespace IESMS {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal
class EventChannel : public Event
{
	public:
		EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
		
		bool isOk() const;
		bool isIncomingCall() const;
		bool isDisconnection() const;
		bool isError() const;
		std::string getSms() const { return m_sms;}
		
		const DevIOAutoRequest<DEVIO_SRV_SEND> data;
	
	protected:
		virtual void process();
		void trace();
		void decodeSms( unsigned short const constructeur, PduIterator &pdu, std::string &callAdr);
		static const char * channelStatusToText(USHORT channelStatus);

	private:
		void getConstructeur(const std::string &strPdu);
		unsigned short m_constructeur;
		unsigned short m_numSms;
		unsigned short m_numSite;
		long m_timeNow;
		std::string m_sms;

};

}}

#endif

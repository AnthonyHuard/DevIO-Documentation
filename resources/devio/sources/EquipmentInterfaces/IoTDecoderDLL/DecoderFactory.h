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

#ifndef _sigfoxie_DecoderFectory_h
#define _sigfoxie_DecoderFectory_h

#include "IDecoder.h"
#include "IInterface.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderFactory
	{
	public:
		DecoderFactory(const std::string& intf);
		IDecoder* createDecoder(IInterface* piInterface,const std::string& typeDecoder, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,time_t oldestRecord=0, std::string parameter = "");
		void boolAreAlarms(bool b) { m_boolAreAlarms = b; }

		// Devrait être réparti dans chaque décodeur !!!
		void insertBlocDownlinkData(DevIO::kit::DiscoveredBloc& downlink, const std::string& model, const std::string& prefix, const std::string& addressPrefix, bool bFr, bool& isblocDownlink);

	private:
		std::string m_interface;
		bool m_boolAreAlarms;
	};
}}
#endif


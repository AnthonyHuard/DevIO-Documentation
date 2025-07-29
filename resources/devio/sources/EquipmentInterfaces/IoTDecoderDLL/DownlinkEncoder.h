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

#ifndef _sigfoxie_DownlinkEncoder_h
#define _sigfoxie_DownlinkEncoder_h

namespace DevIO { namespace IoT
{
	class DEVIO_IOT EncoderFactory
	{
		public:
			enum EnlessConfig{
				TX_TEMP		= 1,
				TX_TEMP_HUM = 2,
				TX_PT_100	= 3,
				TX_PULSE	= 4,
				TX_CONTACT	= 5,
				TX_CO2		= 6,
				TX_4_TO_20	= 7,
				TX_0_TO_5	= 8,
				TX_0_TO_10	= 9,
				TX_ENERGIE	= 0x0d
			};

			EncoderFactory(const std::string& intf);
			std::string DownlinkEncoder(std::string Updata,PDEVIO_SRV_READWRITE pRequest,std::string Model, bool write = false);
			std::string DownlinkEncoder(std::string Updata,PDEVIO_SRV_READWRITE pRequest,std::string Model, int& port, bool write = false);

		private:
			std::string m_interface;
		
	};
	
}}
#endif
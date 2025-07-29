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

#ifndef _bacnetportforward_PfwPdu_h_
#define _bacnetportforward_PfwPdu_h_

#include "BACnetPortForward/PduIterator.h"

namespace DevIO { namespace BACnetPortForward
{

	class PfwPdu
	{
		public:
			enum
			{
				BvlcType = 0xFD
			};

			enum FunctionType
			{
				RegisterServer,
				RegisterServerAck,
				RegisterServerNack,
				ForwardedLpdu,
				ForwardedBroadcastLpdu
			};

			explicit PfwPdu(PduIterator pfwPduIt);

			std::string pfwPdu();
			bool isBvlcType() const;

			unsigned char bvlcType;
			unsigned char bvlcFunction;

		protected:
			explicit PfwPdu(FunctionType aFunctionType);
			PfwPdu(FunctionType aFunctionType, const std::string & pdu);

			PduIterator m_pduIt;
	};

	class PfwPduRegisterServer : public PfwPdu
	{
		public:
			explicit PfwPduRegisterServer(unsigned short timeToLive);
			explicit PfwPduRegisterServer(const PfwPdu & aPfwPdu);

			std::string pfwPdu();

			unsigned short timeToLive() const;

		protected:
			unsigned short m_timeToLive;
	};

	class PfwPduRegisterServerAckBase : public PfwPdu
	{
		public:
			std::string pfwPdu();

			std::string serverAddress() const;

		protected:
			PfwPduRegisterServerAckBase(FunctionType aFunctionType, const std::string & serverAddress);
			PfwPduRegisterServerAckBase(const PfwPdu & aPfwPdu);

			std::string m_serverAddress;
	};

	class PfwPduRegisterServerAck : public PfwPduRegisterServerAckBase
	{
		public:
			explicit PfwPduRegisterServerAck(const std::string & serverAddress);
			explicit PfwPduRegisterServerAck(const PfwPdu & aPfwPdu);
	};

	class PfwPduRegisterServerNack : public PfwPduRegisterServerAckBase
	{
		public:
			explicit PfwPduRegisterServerNack(const std::string & serverAddress);
			explicit PfwPduRegisterServerNack(const PfwPdu & aPfwPdu);
	};

	class PfwPduForwardedLpdu : public PfwPdu
	{
		public:
			PfwPduForwardedLpdu(const std::string & remoteAddress, const std::string & lpdu);
			explicit PfwPduForwardedLpdu(const PfwPdu & aPfwPdu);

			std::string pfwPdu();

			std::string remoteAddress() const;
			std::string lpdu() const;

		protected:
			std::string m_remoteAddress;
			std::string m_lpdu;
	};

	class PfwPduForwardedBroadcastLpdu : public PfwPdu
	{
		public:
			PfwPduForwardedBroadcastLpdu(const std::string & lpdu);
			explicit PfwPduForwardedBroadcastLpdu(const PfwPdu & aPfwPdu);

			std::string pfwPdu();

			std::string remoteAddress() const;
			std::string lpdu() const;

		protected:
			std::string m_lpdu;
	};

} }

#endif // _bacnetportforward_PfwPdu_h_

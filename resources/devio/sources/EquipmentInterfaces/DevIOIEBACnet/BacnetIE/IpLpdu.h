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

#ifndef _bacnetie_IpLpdu_h_
#define _bacnetie_IpLpdu_h_

#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/PduIterator.h"
#include "BACnetIE/Address.h"
#include "DevIoKitTime.h"
#include <list>

namespace DevIO { namespace BACnetIE
{

	class BroadcastDistributionTableEntry
	{
		public:
			std::string address;
			std::string mask;

			static const std::string twoHopMask;
	};

	class ForeignDeviceTableEntry
	{
		public:
			void registerForeignDevice(std::string aAddress, unsigned short aTimeToLive);
			bool expired();
			unsigned short timeRemaining() const;
			void timeRemaining(unsigned short aTimeRemaining);

			std::string address;
			unsigned short timeToLive;

		private:
			DevIOTime timeOfRegistration;

			static DevIODuration gracePeriod;
			
	};

	class IpLpdu
	{
		public:
			enum
			{
				BvlcType = 0x81
			};

			enum FunctionType
			{
				BvlcResult,
				WriteBroadcastDistributionTable,
				ReadBroadcastDistributionTable,
				ReadBroadcastDistributionTableAck,
				ForwardedNpdu,
				RegisterForeignDevice,
				ReadForeignDeviceTable,
				ReadForeignDeviceTableAck,
				DeleteForeignDeviceTableEntry,
				DistributeBroadcastToNetwork,
				OriginalUnicastNpdu,
				OriginalBroadcastNpdu
			};

			explicit IpLpdu(PduIterator lpduIt);

			std::string lpdu();
			bool isBvlcType() const;
			unsigned short bvlcLength() const;

			unsigned char bvlcType;
			unsigned char bvlcFunction;

		protected:
			explicit IpLpdu(FunctionType aFunctionType);
			IpLpdu(FunctionType aFunctionType, const std::string & pdu);

			unsigned short m_bvlcLength;
			PduIterator m_pduIt;
	};

	class IpLpduBvlcResult : public IpLpdu
	{
		public:
			enum ResultCode
			{
				SuccessfullCompletion					= 0x0000,
				WriteBroadcastDistributionTableNack		= 0x0010,
				ReadBroadcastDistributionTableNack		= 0x0020,
				RegisterForeignDeviceNack				= 0x0030,
				ReadForeignDeviceTableNack				= 0x0040,
				DeleteForeignDeviceTableEntryNack		= 0x0050,
				DistributeBroadcastToNetworkNack		= 0x0060
			};

			explicit IpLpduBvlcResult(ResultCode resultCode);
			explicit IpLpduBvlcResult(const IpLpdu & aIpLpdu);

			std::string lpdu();

			ResultCode resultCode() const;

		protected:
			unsigned short m_resultCode;
	};

	class IpLpduBroadcastDistributionTableBase : public IpLpdu
	{
		public:
			std::string lpdu();

			typedef std::list<BroadcastDistributionTableEntry> BdtEntries;
			BdtEntries bdtEntries;

		protected:
			IpLpduBroadcastDistributionTableBase(FunctionType aFunctionType);
			IpLpduBroadcastDistributionTableBase(const IpLpdu & aIpLpdu);
	};

	class IpLpduWriteBroadcastDistributionTable : public IpLpduBroadcastDistributionTableBase
	{
		public:
			IpLpduWriteBroadcastDistributionTable();
			explicit IpLpduWriteBroadcastDistributionTable(const IpLpdu & aIpLpdu);
	};

	class IpLpduReadBroadcastDistributionTable : public IpLpdu
	{
		public:
			IpLpduReadBroadcastDistributionTable();
			explicit IpLpduReadBroadcastDistributionTable(const IpLpdu & aIpLpdu);
	};

	class IpLpduReadBroadcastDistributionTableAck : public IpLpduBroadcastDistributionTableBase
	{
		public:
			IpLpduReadBroadcastDistributionTableAck();
			explicit IpLpduReadBroadcastDistributionTableAck(const IpLpdu & aIpLpdu);
	};

	class IpLpduForwardedNpdu : public IpLpdu
	{
		public:
			IpLpduForwardedNpdu(const std::string & originatingAddress, const std::string & originatingNpdu);
			explicit IpLpduForwardedNpdu(const IpLpdu & aIpLpdu);

			std::string lpdu();

			std::string originatingAddress() const;
			std::string originatingNpdu() const;

		protected:
			std::string m_originatingAddress;
			std::string m_originatingNpdu;
	};

	class IpLpduRegisterForeignDevice : public IpLpdu
	{
		public:
			explicit IpLpduRegisterForeignDevice(unsigned short timeToLive);
			explicit IpLpduRegisterForeignDevice(const IpLpdu & aIpLpdu);

			std::string lpdu();

			unsigned short timeToLive() const;

		protected:
			unsigned short m_timeToLive;
	};

	class IpLpduReadForeignDeviceTable : public IpLpdu
	{
		public:
			IpLpduReadForeignDeviceTable();
			explicit IpLpduReadForeignDeviceTable(const IpLpdu & aIpLpdu);
	};

	class IpLpduReadForeignDeviceTableAck : public IpLpdu
	{
		public:
			IpLpduReadForeignDeviceTableAck();
			explicit IpLpduReadForeignDeviceTableAck(const IpLpdu & aIpLpdu);

			std::string lpdu();

			typedef std::list<ForeignDeviceTableEntry> FdtEntries;
			FdtEntries fdtEntries;
	};

	class IpLpduDeleteForeignDeviceTableEntry : public IpLpdu
	{
		public:
			explicit IpLpduDeleteForeignDeviceTableEntry(const std::string & foreignDeviceAddress);
			explicit IpLpduDeleteForeignDeviceTableEntry(const IpLpdu & aIpLpdu);

			std::string lpdu();

			std::string foreignDeviceAddress() const;

		protected:
			std::string m_foreignDeviceAddress;
	};

	class IpLpduDistributeBroadcastToNetwork : public IpLpdu
	{
		public:
			explicit IpLpduDistributeBroadcastToNetwork(const std::string & npdu);
			explicit IpLpduDistributeBroadcastToNetwork(const IpLpdu & aIpLpdu);

			std::string npdu() const;
	};

	class IpLpduOriginalUnicastNpdu : public IpLpdu
	{
		public:
			explicit IpLpduOriginalUnicastNpdu(const std::string & npdu);
			explicit IpLpduOriginalUnicastNpdu(const IpLpdu & aIpLpdu);

			std::string npdu() const;
	};

	class IpLpduOriginalBroadcastNpdu : public IpLpdu
	{
		public:
			explicit IpLpduOriginalBroadcastNpdu(const std::string & npdu);
			explicit IpLpduOriginalBroadcastNpdu(const IpLpdu & aIpLpdu);

			std::string npdu() const;
	};

} }

#endif // _bacnetie_IpLpdu_h_

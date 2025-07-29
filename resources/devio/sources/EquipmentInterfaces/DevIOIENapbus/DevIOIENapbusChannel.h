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

#ifndef DevIOIENapbusChannel_h
#define DevIOIENapbusChannel_h

#include "DevIOIENapbusChannelId.h"
#include "DevIOIENapbusSendReceive.h"
#include "DevIoKitMemory.h"
#include "DevIoKitTime.h"
#include <queue>

class DevIOIENapbusEventChannel;
class DevIOIENapbusEventTimer;

//-----------------------------------------------------------------------------
/// @brief Représente un canal connecté
class DevIOIENapbusChannel
{
	public:
		DevIOIENapbusChannel(const DevIOIENapbusChannelId & id);
		~DevIOIENapbusChannel();
	
		const DevIOIENapbusChannelId & id() const;

		bool connectEquipment();
		bool disconnectEquipment();

		USHORT sendRequest(PDevIOIENapbusSendReceive pSend);
		void processEvent(const DevIOIENapbusEventChannel & channelEvent);
		void processEvent(const DevIOTimerEvent & timerEvent);

		static std::string dump(const std::string & frame, const char * indent = "");

	private:
		#define FOR_EACH_CHANNEL_STATE( doMacro ) \
			doMacro( StateInit ) \
			doMacro( StateMasterIdle ) \
			doMacro( StateMasterWaitResponse ) \
			doMacro( StateMasterWaitEndFrame ) \
			doMacro( StateMasterWaitEndFrameMore ) \
			doMacro( StateMasterWaitInterFrame ) \
			doMacro( StateMasterWaitBeforeVideotext ) \
			doMacro( StateMasterWaitBeforeIdle ) \
			doMacro( StateSlaveIdle ) \
			doMacro( StateSlaveWaitEndFrame ) \
			doMacro( StateSlaveWaitEndFrameMore )

		#define DECLARE_CHANNEL_STATE( state ) state,

		enum State
		{
			FOR_EACH_CHANNEL_STATE( DECLARE_CHANNEL_STATE )
			StateLast
		};

		#undef DECLARE_CHANNEL_STATE

		enum FrameState
		{
			IncompleteFrame,
			BadFrame,
			GoodFrame
		};

		void pushRequest(PDevIOIENapbusSendReceive pSend);
		bool pullNextRequest();
		void sendCurrentRequest();
		void sendVideotext();
		bool sendFrame(const std::string & frame) const;
		void retry(ULONG delai);
		void ackCurrentRequest(e_DEVIO_Status status);
		void checkReceivedMasterFrame();
		void checkReceivedSlaveFrame();
		FrameState checkReceivedFrame(bool checkAddressAndFunction);
		void ackRequest(PDevIOIENapbusSendReceive pSend, e_DEVIO_Status equipmentStatus, e_DEVIO_Status channelStatus = DEVIO_OK) const;

		void startTimer(ULONG delai);
		void timerTimeout(const DevIOTimerEvent & event);

		void setState(State state);
		static const char * stateToText(State state);

		static std::string computeSendBuffer(const PDevIOIENapbusSendReceive pSend);
		static USHORT modbusCRC16(const char * pPDU, USHORT usLenPDU);

		DevIOIENapbusChannelId m_id;
		unsigned int m_nbConnectedEquipments;
		State m_state;

		typedef DevIOSharedPtr<DevIOIENapbusSendReceive> RequestPtr;
		typedef std::queue<RequestPtr> Requests;
		Requests m_requests;

		std::string m_sendBuffer;
		USHORT m_nbSendRetry;
		USHORT m_nbVideotextRetry;
		std::string m_receiveBuffer;

		DevIOTimer m_timer;
};

#endif // DevIOIENapbusChannel_h

//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_equipment_h_
#define _dnp3_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace DNP3IE {

	class EventTimerEquipment;
	class EventTimerEquipmentInactivity;
	class Interface;

	struct registrationInfo
	{
		registrationInfo() { changed = false; }
		std::string dataAddress;
		std::string channelAddress;
		std::string channelInterface;
		std::string blocAddress;
		_DEVIO_VALUE sValue;
		_DEVIO_OBJECT_HANDLE hHandle;
		_DEVIO_OBJECT_HANDLE hEquipmentHandle;
		_DEVIO_OBJECT_HANDLE hBlocHandle;
		USHORT type;
		USHORT usObjectType;
		USHORT usLengthMax;
		USHORT index;
		UINT blocNo;
		USHORT usState;
		DNPDEFS_OBJ_GROUP_ID objectGroup;
		USHORT pointNumber;
		_DEVIO_TIME sTime;
		boost::shared_array<BYTE> arrayMemory;
		EquipmentId id;
		struct {
			TMWTYPES_BOOL binaryLastReportedValue;
			TMWDEFS_DPI_TYPE doubleBinaryLastReportedValue;
			TMWTYPES_ULONG counterLastReportedValue;
			TMWSIM_DATA_TYPE analogLastReportedValue;
		} data;
		bool changed;
	};
	typedef std::map<DNPDEFS_OBJ_GROUP_ID, std::map<USHORT, registrationInfo>> registrationDataMap;
	typedef std::map<DNPDEFS_OBJ_GROUP_ID, std::map<USHORT, registrationInfo>>::iterator iregistrationDataMap;
	typedef std::pair<DNPDEFS_OBJ_GROUP_ID, std::map<USHORT, registrationInfo>> pregistrationDataMap;
	typedef std::pair<USHORT, registrationInfo> pregistrationDataItems;

	
	struct TlsInfo
	{
		TlsInfo() {}
		TlsInfo(const std::string& ca, const std::string& crl, const std::string& ct, const std::string& cn, const std::string& c, const std::string& pk, const std::string& p, ULONG r, ULONG rc, ULONG rt, ULONG ht, USHORT d)
			: tlsCertAuthority(ca), tlsCRL(crl), tlsCertType(ct), tlsCommonName(cn), tlsCert(c), tlsPrivateKey(pk), tlsPassword(p), tlsRenegotiation(r), tlsRenegotiationCount(rc), tlsRenegotiationTimeout(rt),
			tlsHandshakeMsTimeout(ht), tlsDepth(d) {}

		std::string tlsCertAuthority;
		std::string tlsCRL;
		std::string tlsCertType;
		std::string tlsCommonName;
		std::string tlsCert;
		std::string tlsPrivateKey;
		std::string tlsPassword;
		ULONG tlsRenegotiation;
		ULONG tlsRenegotiationCount;
		ULONG tlsRenegotiationTimeout;
		ULONG tlsHandshakeMsTimeout;
		USHORT tlsDepth;
	};

	struct SAInfo
	{
		SAInfo() { noUserAtStartup = false; updateKeyChangeSym = false; enabled = false; }
		// DNP3-SA
		std::string userName;
		std::string userRole;
		// It is possible to start an SAV5 session with no users and have them added by
		// the Authority / Master using a remote key change mehthod.
		// If SAv5, add or edit a user over DNP every XX minutes or add first user over DNP in 10 seconds
		bool noUserAtStartup;
		bool updateKeyChangeSym;
		bool enabled;
		ULONG updateKeyInterval;
		USHORT userNumber;
		std::string saUserUpdateKey;
		//DNP3-SA Asymmetric Update Key Change
		std::string saOutPublicKey;
		std::string saAuthPrivateKey;
		std::string saAuthPrivateKeyPassword;
		std::string saUserPublicKey;
		std::string saUserPrivateKey;
		std::string saUserPrivateKeyPassword;
		std::string saKeyChangeMethod;
		//DNP3-SA Symmetric Update Key Change
		std::string saCertAuthority;
	};

	struct SessionStruct
	{
		SessionStruct() { useSecureAuthentication = false; firstKeyUpdate = false; dualEndPointEnabled = false; discoverRequest = false; statusChangeSequenceNumber = 0; lastUpdateKey = 0; lastIntegrityPoll = 0;}
		EquipmentId equipmentId;
		registrationDataMap registrationData;
		SAInfo saInfo;
		MDNPBRM_REQ_DESC request;
		MDNPBRM_REQ_DESC SArequest;
		TMWSESN* session;
		TMWCHNL* channel;
		time_t ftPrevious;
		ULONG statusChangeSequenceNumber;
		ULONG lastIntegrityPoll;
		ULONG lastUpdateKey;
		void* pUserNameDbHandle;
		bool useSecureAuthentication;
		bool firstKeyUpdate;
		bool dualEndPointEnabled;
		bool discoverRequest;
	};

	class Equipment
	{
		public:
		
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			
			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			bool dual() const
			{
				return m_dualEndPointEnabled;
			}
			
			bool unsolEnabled() const
			{
				return m_unsolEnabled;
			}

			USHORT dualListener() const
			{
				return m_tcpPortListener;
			}

			USHORT localUdpPort() const
			{
				return m_localUdpPort;
			}

			time_t ftCurrent() const
			{
				return m_ftCurrent;
			}

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setConnected(bool connected);

			void startTimer(unsigned long delay = 0);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();
			void unsollicitedConnect();
			
			TlsInfo& tlsInfo() { return m_tlsInfo; }
			SAInfo& saInfo() { return m_saInfo; }
		
			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventCallbackConnect& event);

			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			time_t fileWriteTime(HANDLE hConfigFile);
			unsigned __int64 filetimeToTimetMs(const FILETIME& ft);
		
			bool m_connected;
			bool m_dualEndPointEnabled;
			bool m_unsolEnabled;
			DevIOTimer * m_timer;
			DevIOTimer * m_inactivityTimer;
			ActionQueue m_actions;
			USHORT m_tcpPortListener;
			USHORT m_retryMax;
			USHORT m_localUdpPort;
			ULONG m_timeOut;
			time_t m_ftCurrent;

			TlsInfo m_tlsInfo;
			SAInfo m_saInfo;
	};
}}
#endif 



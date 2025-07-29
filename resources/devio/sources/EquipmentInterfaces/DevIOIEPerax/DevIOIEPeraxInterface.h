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

#ifndef DevIOIEPeraxInterface_h
#define DevIOIEPeraxInterface_h

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitThreads.h"
#include "DevIoKitTime.h"

#include "DevIOIEDLLModbus.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxAddressMap.h"
#include "DevIOIEPeraxError.h"

/// @brief Représente l'interface Modbus
class DevIOIEPeraxInterface
{
	public:
		
		DevIOIEPeraxInterface();
		

		//static DevIOIEPeraxAddressMap peraxAddrMap;

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static DevIOIEPeraxInterface & global()
			{ return *pPeraxInterface; }

		const string & serverName() const
			{ return m_szServerName; }

		const string & binPath() const
			{ return m_binPath; }

		const string & dataBasePath() const
			{ return m_dataBasePath; }

		void signalIncomingConnection(std::string const& address, int code, std::string const& fault) {
			if (m_xmlRpcServer.get() != nullptr)
				m_xmlRpcServer->signalIncomingConnection(address, code, fault);
		}

		bool updateTime() const { return m_updateTime; }
		

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeHandle,					///< Handle de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeLog,						///< Indicateur de journalisation
			ParamModbusDll,					///< Nom de la Dll MODBUS
			ParamEquipmentModbusAddress,	///< Address modbus of equipment
			ParamEquipmentNoSignal,			///< Ne pas envoyer la séquence d'identification de l'adresse Modbus
			ParamEquipmentYearOffset,		///< Décalage d'année pour les vieux équipements
			ParamModbusFrameSize,			///< Taille maximum des trames modbus étendues
			ParamEquipmentDeviceType,		///< Check for type Equipment P400XI, P200XM, P200V4 or P16XT
			ParamIeXmlRpcPort,				///< Http port number for XML-RPC
			ParamIeRpcLog,					///< Log all incoming http requests
			ParamIeUpdateTime,				///< Update time on disconnect
			ParamLast
		};

		struct DllEntry {
			std::string dll;

			HMODULE modbusDllHandle;
			CALLBACKDEVIOIEDLLINIT modbusDllFctInit;
			CALLBACKDEVIOIEDLLCNX modbusDllFctCnxDcnx;
			CALLBACKDEVIOIEDLLSEND modbusDllFctSend;
			CALLBACKDEVIOIEDLLRECEIVE modbusDllFctReceive;
			CALLBACKDEVIOIEDLLUPDATEEQADD	modbusDllFctUpdateEqAdd;	///< Fonction de mise à jour de l'adresse équipement couche basse
			CALLBACKDEVIOIEDLLIOCTRL modbusDllFctIoCtrl;
		};

		const DllEntry& getModbusDll( std::string channel ) const;

		DevIOParameters parameters;					///< Liste des paramètres formels

		
		

		static PCSTR m_szVersion;							///< Version de l'IE
		static PCSTR m_szVariantType;						///< Type VARIANT

		class InitError {};

		class DllNotFound : public ErrorMessage<DllNotFound> {
		public:
			DllNotFound( const char *m ) : ErrorMessage<DllNotFound>( m ) {}
		};

	private:
		VOID setupBinPath();
		VOID setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);
		bool loadEntry( DllEntry &e, DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest, bool init );

		DWORD channelProcessing(LPVOID unused);
		static USHORT modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive);

		string m_szServerName;
		string m_szInternalName;
		_DEVIO_OBJECT_HANDLE m_hHandle;
		USHORT m_usNumber;
		BOOL m_bLog;
		string m_binPath;
		string m_dataBasePath;
		bool m_logAll;
		bool m_updateTime;


		volatile DevIO::kit::Thread m_channelProcessingThread;
		volatile bool m_stopChannelProcessing;

		volatile DevIOIEPeraxEquipments m_connectedEquipments;	///< Liste des équipements connectés

		static DevIOParameterDescription m_parametersDescription[];

		static PCSTR m_modbusDllPrefix;							///< Prefix du nom de la Dll MODBUS

		static DevIOIEPeraxInterface * pPeraxInterface;		///< Objet statique principal

		class DevIOKitInitializer
		{
			public:
				DevIOKitInitializer(const string & szInternalName, const string & szServerName);
				~DevIOKitInitializer();
		};	
		typedef std::map<std::string,DllEntry> DllMap;

		DllMap m_dllMap;

		class XmlRpcServer
		{
		public:
			typedef std::shared_ptr<XmlRpcServer> Ptr;
			XmlRpcServer(int port, bool logAll);
			~XmlRpcServer();

			void signalIncomingConnection(std::string const& address, int code, std::string const& fault);

		private:
			HANDLE m_hReqQueue;
			ULONGLONG m_urlGroupId;
			ULONGLONG m_ssID;
			DevIO::kit::Thread m_httpProcessingThread;
			DevIOTimer m_timer;
			struct IncomingRequest {
				int counter;
				HANDLE hRequest;
				ULONGLONG requestId;
			};
			std::map<std::string, IncomingRequest> m_incomingRequestMap;
			DevIOMutex m_mutex;
			bool m_logAll;


			void timerHandler(const DevIOTimerEvent& event);
			DWORD WINAPI httpProcessing(LPVOID lpParameter);
		};
		XmlRpcServer::Ptr m_xmlRpcServer;
};

#endif // DevIOIEPeraxInterface_h

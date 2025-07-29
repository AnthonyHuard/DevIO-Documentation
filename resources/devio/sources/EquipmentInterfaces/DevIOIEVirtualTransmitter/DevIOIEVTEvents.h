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

#ifndef DevIOIEVTEvents_h
#define DevIOIEVTEvents_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitNonCopiable.h"
#include "DevIoKitMemory.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOIEVTError.h"
#include "DevIOIEVTEquipments.h"
#include "pdu.h"
#include "libxml/tree.h"

#define ADR_HISTO_H							"UI_H"
#define ADR_HISTO_PCVUE						"Histo"
#define ADR_HISTO_ALARME					"UI_A"
#define ADR_BLOC_INFO						"INFO"
#define ADR_BLOC_INPUT						"UI_I"
#define ADR_BLOC_INPUT_PCVUE				"BlocMesures"
#define ADR_BLOC_ALARM_PCVUE				"BlocAlarmes"
#define ADR_NUM_FILE						"N_FILE"
#define ADR_HISTO_SCHNEIDER					"HISTO"
#define ADR_BLOC_SCHNEIDER					"BLOC_H"
#define ADR_BLOC_COMMANDS					"COMMANDS"

#define NBR_DATA_BLOC_INFOS	1

namespace DevIO { namespace IEVT {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorType )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorHisto )

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class DevIOIEVTEvent : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEVTEvent();
		virtual VOID clean()
			{}
		virtual VOID process( DevIOIEVTEquipments & equipments )
			{}
		virtual VOID renameFile(std::string &filePath, std::string extension);


	protected:
		DevIOIEVTEvent();
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
class DevIOIEVTEventQuit : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventQuit();
		virtual VOID process( DevIOIEVTEquipments & equipments );
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class DevIOIEVTEventConnectDisconnect : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventConnectDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest );

		virtual VOID clean();
		virtual VOID process( DevIOIEVTEquipments & equipments );

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'auto-découverte Xilog
class DevIOIEVTEventDiscovery : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventDiscovery(
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest );

		virtual VOID clean();
		virtual VOID process( DevIOIEVTEquipments & equipments );

	private:
		DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'appel entrant
class DevIOIEVTEventLerne : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventLerne( std::string lerneFile );
		virtual VOID process( DevIOIEVTEquipments & equipments );
		static	bool decodeLine(std::string line);

	private:
		std::string m_lerneFile;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement des commandes via l'API file import
class DevIOIEVTEventHttpCommands : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventHttpCommands(const std::string& equipmentAdress, const std::string& requestId);
		virtual VOID process(DevIOIEVTEquipments& equipments);

	private:
		std::string m_equipmentAdress;
		std::string m_requestId;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement Ijinus
class DevIOIEVTEventIjinus : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventIjinus( std::string ijinusFile, std::string equipmentAdresse );
		DevIOIEVTEventIjinus(std::map<std::string, std::string> query);
		virtual VOID process( DevIOIEVTEquipments & equipments );
		virtual VOID clean();

	private:
		std::string m_ijinusFile;
		std::string m_equipmentAddress;
		bool m_http;

		std::map<std::string, std::string> m_query;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement Nitrolog
class DevIOIEVTEventNitrolog : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventNitrolog(std::string nitrologFile, std::string equipmentAdresse);
		DevIOIEVTEventNitrolog(std::map<std::string, std::string> query);
		virtual VOID process(DevIOIEVTEquipments& equipments);
		virtual VOID clean();

	private:
		std::string m_nitrologFile;
		std::string m_equipmentAddress;
		bool m_http;

		std::map<std::string, std::string> m_query;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement Xilog
class DevIOIEVTEventXilog : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventXilog( std::string xilogFile, std::string equipmentAdresse );
		virtual VOID process( DevIOIEVTEquipments & equipments );
		virtual VOID clean();
		bool decodeFileName();

	private:
		std::string m_xilogFile;
		std::string m_equipmentAddress;
		bool m_typeFile;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement Casip
class DevIOIEVTEventCasip : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventCasip(std::string casipFile);
		DevIOIEVTEventCasip(std::map<std::string, std::string> query);
		virtual VOID process(DevIOIEVTEquipments& equipments);
		virtual VOID clean();
		bool decodeFileName();

	private:
		std::string m_casipFile;
		std::string m_equipmentAddress;
		bool m_http;

		std::map<std::string, std::string> m_query;
};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement Schneider
class DevIOIEVTEventSchneider : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventSchneider( std::string schneiderFile);
		virtual VOID process( DevIOIEVTEquipments & equipments );
		virtual VOID clean();
		USHORT FileUNZip( PSZ pszZipFile, PSZ pszDestination );
		int FileUNZipEXternal(PSZ pszZipFile, PSZ pszDestination);
		bool decodeFileName();

	private:
		std::string m_zipFile;
		std::string m_csvFile;
		std::string m_extractDirectory;
		std::string m_equipmentAddress;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de décodage d'un fichier PCVue
class DevIOIEVTEventPcVue : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventPcVue( std::string xmlFile );

		virtual VOID clean();
		virtual VOID process( DevIOIEVTEquipments & equipments );
		USHORT parseHisto(xmlNode *pXmlNodeHist, std::string &dataAdress);
		USHORT parseEquipment( xmlNodePtr pXmlNodeStart, std::string &equipmentAdress);
		USHORT sendHisto();
		USHORT sendHistoAlarme();

	private:
		std::string m_xmlFile;
		std::string m_equipmentAddress;
		std::map<std::string, DataPcVuePtr> m_infos;

};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement du timer Interface
class DevIOIEVTEventTimerInterface : public DevIOIEVTEvent, public DevIOTimerEvent
{
	public:
		DevIOIEVTEventTimerInterface(const DevIOTimerEvent & timerEvent);
		virtual void process(DevIOIEVTEquipments & equipments );

};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'appel entrant
class DevIOIEVTEventIncomingCall : public DevIOIEVTEvent
{
	public:
		DevIOIEVTEventIncomingCall( std::string xmlFile );

		virtual VOID clean();
		virtual VOID process( DevIOIEVTEquipments & equipments );

	private:
		std::string m_xmlFile;

		USHORT getEquipmentAddress( xmlNodePtr pXmlNodeStart, std::string& address );
		

		std::map<std::string, DataPcVuePtr> m_infos;

};
//-----------------------------------------------------------------------------
/// @brief Représente un évenement générique d'acces aux données
class DevIOIEVTEventDataAccess : public DevIOIEVTEvent
{
	public:
		virtual VOID process( DevIOIEVTEquipments & equipments );

	protected:
		virtual DevIOIEVTEquipments::EquipmentIterator findEquipment(
			DevIOIEVTEquipments & equipments
			) = 0;

		virtual VOID startAction( DevIOIEVTEquipment & equipment ) = 0;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de données
class DevIOIEVTEventReadWriteData : public DevIOIEVTEventDataAccess
{
	public:
		DevIOIEVTEventReadWriteData(
			DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest );

		virtual VOID clean();
		virtual DevIOIEVTEquipments::EquipmentIterator findEquipment(
			DevIOIEVTEquipments & equipments );

		virtual VOID startAction( DevIOIEVTEquipment & equipment );

	private:
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historique
class DevIOIEVTEventHistorical : public DevIOIEVTEventDataAccess
{
	public:
		DevIOIEVTEventHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest );

		virtual VOID clean();
		virtual DevIOIEVTEquipments::EquipmentIterator findEquipment(
			DevIOIEVTEquipments & equipments );

		virtual VOID startAction( DevIOIEVTEquipment & equipment );

	private:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement Protight
class EventProtight : public DevIOIEVTEvent
{
	public:
		EventProtight( const std::string& file );
		virtual VOID process( DevIOIEVTEquipments & equipments );
		virtual VOID clean();

	private:
		USHORT getEquipmentAddressProtight( xmlNodePtr pXmlNodeStart, std::string& address );

		std::string m_file;
		std::string m_equipmentAddress;
};
}}

#endif // DevIOIEVTEvents_h

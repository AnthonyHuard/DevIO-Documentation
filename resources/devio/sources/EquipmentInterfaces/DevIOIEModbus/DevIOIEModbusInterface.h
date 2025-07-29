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

#ifndef DevIOIEModbusInterface_h
#define DevIOIEModbusInterface_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusActionHistorical.h"

#include <string>

/// @brief Représente l'interface Modbus
class DevIOIEModbusInterface
{
	public:
		DevIOIEModbusInterface();

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static DevIOIEModbusInterface & global()
			{ return *pModbusInterface; }

		const std::string & serverName() const
			{ return m_szServerName; }

		const std::string & binPath() const
			{ return m_binPath; }

		const std::string & dataBasePath() const
			{ return m_dataBasePath; }

		BOOL useAddress() const
			{ return m_bUseAddress; }

		bool hasFTP() const
			{ return m_hasFTP != FALSE; }

		bool doLog() const
			{ return m_bLog != FALSE; }

		bool doScreen() const
			{ return m_bScreen != FALSE; }

		bool doCallback() const
			{ return m_doCallback != FALSE; }

		bool isMultiAction() const
			{ return m_multi != FALSE; }

		bool ftpForbidReuse() const
			{ return m_ftpForbidReuse != FALSE; }

		bool ftpUseFreshAlways() const
			{ return m_ftpUseFreshAlways != FALSE; }

		bool ftpUseFreshOnFirst() const
			{ return m_ftpUseFreshOnFirst != FALSE; }

		bool baseOne() const
			{ return m_baseOne != FALSE; }

		SHORT ftpMaxConnects() const
			{ return m_ftpMaxConnects; }

		DevIOSharedPtr<DevIOIEModbusFtpTransfer> ftpTransfer() 
			{ return m_ftpTransfer; }

		VOID pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, CURLcode result) volatile;

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeHandle,					///< Handle de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeLog,						///< Indicateur de journalisation
			ParamIeModbusDll,				///< Nom de la Dll MODBUS
			ParamIeHasFTP,					///< Initialise libcurl
			ParamIeUseAddress,				///< Utiliser l'adresse de l'équipement pour identifier le transmetteur. Empêche les appels entrants qui se basent sur la call address
			ParamIECallback,
			ParamIESingle,
			ParamIEFtpForbidReuse,
			ParamIEFtpUseFreshAlways,
			ParamIEFtpUseFreshOnFirst,
			ParamIEFtpMaxConnects,
			ParamEquipmentModbusAddress,	///< Adresse modbus de l'équipement
			ParamEquipmentBaseOne,
			ParamEquipmentFTPNetwork,		///< Nombre de bits de masque de sous-réseau (pour ftp)
			ParamEquipmentFTPAddress,		///< Sous adresse FTP. A combiner avec la call address et le masque pour générer l'adresse FTP
			ParamModbusFrameSize,			///< Taille maximum des trames modbus étendues
			ParamHistoAlarms,
			ParamHistoDoPostDele,
			ParamHistoSeparator,
			ParamHistoDecimal,
			ParamHistoHasHeader,
			ParamHistoRenameTo,
			ParamEquipmentNoDisconnectOnError,
			ParamLast
		};

		DevIOParameters parameters;					///< Liste des paramètres formels

		CALLBACKDEVIOIEDLLINIT		m_modbusDllFctInit;		///< fonctions d'initialisation de la couche basse
		CALLBACKDEVIOIEDLLCNX		m_modbusDllFctCnxDcnx;	///< fonctions de connexion equipement de la couche basse
		CALLBACKDEVIOIEDLLSEND		m_modbusDllFctSend;		///< fonction d'émission de PDU niveau application
		CALLBACKDEVIOIEDLLIOCTRL	m_modbusDllFctIoCtrl;	///< Fonction d'IOCTRL couche basse

		static PCSTR m_szVersion;							///< Version de l'IE
		static PCSTR m_szVariantType;						///< Type VARIANT

	private:
		BOOL setupBinPath();
		VOID setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);

		static USHORT modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive);

		std::string m_szServerName;
		std::string m_szInternalName;
		_DEVIO_OBJECT_HANDLE m_hHandle;
		USHORT m_usNumber;
		BOOL m_bLog;
		BOOL m_bUseAddress;
		BOOL m_bScreen;
		std::string m_binPath;
		std::string m_dataBasePath;
		std::string m_modbusDll;
		HMODULE m_modbusDllHandle;
		BOOL	m_hasFTP;
		BOOL	m_doCallback;
		BOOL	m_multi;
		BOOL	m_ftpForbidReuse;
		BOOL	m_ftpUseFreshAlways;
		BOOL	m_ftpUseFreshOnFirst;
		SHORT	m_ftpMaxConnects;
		BOOL	m_baseOne;
		BOOL	m_noDisconnectOnError;

		DevIOSharedPtr<DevIOIEModbusFtpTransfer> m_ftpTransfer;

		volatile DevIOIEModbusEquipments m_connectedEquipments;	///< Liste des équipements connectés

		static DevIOParameterDescription m_parametersDescription[];

		static PCSTR m_modbusDllPrefix;							///< Prefix du nom de la Dll MODBUS

		static DevIOIEModbusInterface * pModbusInterface;		///< Objet statique principal
};

#endif // DevIOIEModbusInterface_h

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

#ifndef DevIOIENapbusInterface_h
#define DevIOIENapbusInterface_h

#include "DevIOKit.h"
#include "DevIoKitParameter.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusSendReceive.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusChannels.h"
#include "DevIOKitThreads.h"

#include <string>

/// @brief Représente l'interface Napbus
class DevIOIENapbusInterface
{
	public:
		DevIOIENapbusInterface();

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static DevIOIENapbusInterface & global()
			{ return *pNapbusInterface; }

		const std::string & serverName() const
			{ return m_szServerName; }

		const std::string & binPath() const
			{ return m_binPath; }

		const std::string & dataBasePath() const
			{ return m_dataBasePath; }

		ULONG interFrameTimeout() const
			{ return m_ulInterFrameTimeout; }

		ULONG slaveToMasterTimeout() const
			{ return m_ulSlaveToMasterTimeout; }

		ULONG endFrameTimeout() const
			{ return m_ulEndFrameTimeout; }

		ULONG endFrameRetry() const
			{ return m_ulEndFrameRetry; }

		bool UseDesc() const
			{ return m_useDesc; }

		DevIOIENapbusChannels & connectedChannels()
			{ return m_connectedChannels; }

		USHORT sendReceiveConnectDisconnect(USHORT usAction, const DevIOIENapbusChannelId & id);
		USHORT sendReceiveRequest(PDevIOIENapbusSendReceive pSend);
		VOID   sendReceiveCallBack(PDevIOIENapbusSendReceive pReceive);
		VOID   pushTimerEvent(const DevIOIENapbusChannelId & channelId, const DevIOTimerEvent & timerEvent);

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeLog,						///< Indicateur de journalisation
			ParamIeInterFrameTimeout,		///< Temps mini entre deux émissions de trames
			ParamIeSlaveToMasterTimeout,	///< Temps mini entre la dernière réponse en tant qu'esclave et la 1ère demande en tant que maître
			ParamIeEndFrameTimeout,			///< Temps maxi inter caractère. Au-delà, la trame est terminée
			ParamIeEndFrameRetry,			///< Multiplicateur appliqué à ParamIeEndFrameTimeout pour calculer le timeout de fin de trame si ParamIeEndFrameTimeout n'a pas suffi
			ParamIeDiscoWithDesc,			///< Utiliser la description des donnée pour l'AD
			ParamEquipmentModbusAddress,	///< Adresse modbus de l'équipement
			ParamEquipmentConfFile,			///< Suffixe du nom du fichier de configuration de l'équipement
			ParamNapbusFrameSize,			///< Taille maximum des trames napbus étendues
			ParamNapbusFrameSizeMargin,		///< Nb d'octets à retrancher pour obtenir un FrameSize réellement utilisable avec les équipements
			ParamEquipmentNoCrypt,			///< Ne pas crypter l'utilisateur et le mot de passe
			ParamEquipmentXflowConTimeout,	///< Temps mini d'attente de réponse à la 2ème étape de connexion des XFLOW
			ParamEquipmentXflowRecordOp,	///< Découverte des opérations d'enregistrement
			ParamDataTableIndex,			///< Numéro de table
			ParamDataLineIndex,				///< Numéro de ligne
			ParamDataColumnIndex,			///< Numéro de colonne
			ParamDataColumnType,			///< Type de colonne
			ParamDataBooleanInverse,		///< La valeur des données booléennes est inversée
			ParamDataSkipAlarmAckOnError,	///< Si les données ne peuvent pas être lues, sauter les acquittements d'alarmes
			ParamConvertAlarm,				///< Indique que la valeur de l'alarme doit être convertie en booléen
			ParamHistoFileTableIndex,		///< Numéro de la table des fichiers
			ParamHistoRecordMaxIndex,		///< Numéro de colonne du nombre max d'enregistrements
			ParamHistoRecordMaxType,		///< Type de colonne du nombre max d'enregistrements
			ParamHistoRecordNumberIndex,	///< Numéro de colonne du nombre d'enregistrements
			ParamHistoRecordNumberType,		///< Type de colonne du nombre d'enregistrements
			ParamHistoRecordPointerIndex,	///< Numéro de colonne du pointeur des fichiers
			ParamHistoRecordPointerType,	///< Type de colonne du pointeur des fichiers
			ParamHistoDumpStruct,			///< Indicateur de dump de la structure du fichier structuré
			ParamHistoOffsetInByte,			///< Indique que l'offset est en octets lors de la lecture de la structure du fichier
			ParamHistoTimeIndex,			///< Numéro de colonne de l'horodatage dans le fichier structuré
			ParamHistoNameIndex,			///< Numéro de colonne du nom de la variable dans le fichier structuré
			ParamHistoAcknowledgeAlarms,	///< Indique que les enregistrements sont des alarmes à acquitter
			ParamHistoValueIndex,			///< Numéro de colonne de la valeur de la variable dans le fichier structuré
			ParamHistoIsAlarm,				///< Indique une alarme
			ParamHistoValueName,			///< Nom de la variable dans le fichier structuré
			ParamHistoValueOp,				///< Opération sur la variable dans le fichier structuré
			ParamUnsolicitedAlarmType,		///< Adresse d'une alarme non solicité; champ: Type
			ParamUnsolicitedAlarmNature,	///< Adresse d'une alarme non solicité; champ: Nature
			ParamUnsolicitedAlarmLevel,		///< Adresse d'une alarme non solicité; champ: Niveau
			ParamUnsolicitedAlarmValue,		///< Adresse d'une alarme non solicité; champ: Valeur
			ParamDiscoveryItemHistoricalDataCreate,	///< Demande de création d'items associés au stockage des valeurs des historiques
			ParamLast
		};

		DevIOParameters parameters;							///< Liste des paramètres formels

		static PCSTR m_szVersion;							///< Version de l'IE
		static PCSTR m_szVariantType;						///< Type VARIANT

		class InitError {};

	private:
		VOID setupBinPath();
		VOID setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);
		DWORD channelProcessing(LPVOID);

		std::string m_szServerName;
		std::string m_szInternalName;
		USHORT m_usNumber;
		BOOL m_bLog;
		std::string m_binPath;
		std::string m_dataBasePath;
		ULONG m_ulInterFrameTimeout;
		ULONG m_ulSlaveToMasterTimeout;
		ULONG m_ulEndFrameTimeout;
		ULONG m_ulEndFrameRetry;
		bool  m_useDesc;

		volatile DevIOIENapbusEquipments	m_connectedEquipments;	///< Liste des équipements connectés
		DevIOIENapbusChannels				m_connectedChannels;	///< Liste des canaux connectés

		volatile DevIO::kit::Thread m_channelProcessingThread;
		volatile bool m_stopChannelProcessing;
		
		static DevIOParameterDescription m_parametersDescription[];

		static DevIOIENapbusInterface * pNapbusInterface;		///< Objet statique principal

		class DevIOKitInitializer
		{
			public:
				DevIOKitInitializer(const std::string & szInternalName, const std::string & szServerName);
				~DevIOKitInitializer();
		};
};

#endif // DevIOIENapbusInterface_h

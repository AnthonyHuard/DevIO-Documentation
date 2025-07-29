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

#ifndef _bacnetie_interface_h_
#define _bacnetie_interface_h_


#include "BACnetIE/WebSocketDirectConnect.h"
#include "BACnetIE/ChannelSC.h"
#include "BACnetIE/EventManager.h"
#include "BACnetIE/Equipments.h"
#include "BACnetIE/LayerStacks.h"
#include "BACnetIE/Bbmd.h"
#include "BACnetIE/NatMap.h"
#include "BACnetIE/ServerDeviceObject.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

#include <string>
#include <set>

#include <boost/regex.hpp>

namespace DevIO { namespace BACnetIE {

	class ChannelIP;
	class ChannelSC;
	class WebSocketDirectConnect;

	/// @brief ptr map des channel bacnet sc
	typedef std::map<std::string, ChannelSC::Ptr> ChannelSCMap;

	/// @brief Représente l'interface BACnet
	class Interface
	{
		public:
			/// @brief Type de l'adresse des équipements
			/// Indique à quelle propriété du DeviceObjet correspond l'adresse DevIO de l'équipement
			enum EquipmentAddressType
			{
				AddressIsObjectName,			///< ObjectName
				AddressIsInstanceNumberHex,		///< ObjectIdentifier.instanceNumber en hex
				AddressIsInstanceNumberDec,		///< ObjectIdentifier.instanceNumber en dec
				AddressIsObjectIdentifierHex,	///< ObjectIdentifier (unsigned long) en hex
				AddressIsObjectIdentifierDec,	///< ObjectIdentifier (unsigned long) en dec
			};

			/// @brief Modes de gestion des layerStacks
			enum LayerStackMode
			{
				DirectMode,	///< Il n'y a qu'un seul layerStack
				NatMode,	///< Il y a un layerStack par routeur NAT distant
				// TODO: Mode VPN multiples
			};

			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			const std::string & internalName() const
				{ return m_szInternalName; }

			const std::string & binPath() const
				{ return m_binPath; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			unsigned long routerBusyToNetworkTimeout() const
				{ return m_routerBusyToNetworkTimeout; }

			unsigned short udpPort() const
				{ return m_udpPort; }

			long historicalChunkSize() const
				{ return m_historicalChunkSize; }

			EquipmentAddressType equipmentAddressType() const
				{ return m_equipmentAddressType; }

			LayerStackMode layerStackMode() const
				{ return m_layerStackMode; }

			const std::string & publicIP() const
				{ return m_publicIP; }

			const std::string& vmac() const
				{ return m_vmac; }

			const std::string& uuid() const
				{ return m_uuid; }

			const std::string& directConnectBindURI() const
				{ return m_directConnectBindURI; }

			unsigned long maxClockDifference() const
				{ return m_maxClockDifference; }

			unsigned long inactivityTimeout() const
				{ return m_inactivityTimeout; }

			unsigned char proposedWindowSize() const
				{ return m_proposedWindowSize; }

			unsigned long blocMaxSize() const
				{ return m_blocMaxSize; }

			unsigned long discoMaxSize() const
				{ return m_discoMaxSize; }

			bool discoBloc() const
				{ return m_discoBloc; }

			bool currentUser() const 
				{ return m_currentUser; }

			bool acceptUntrusted() const 
				{ return m_acceptUntrusted; }

			bool defaultSecureProtocols() const
				{ return m_defaultSecureProtocols; }

			bool closeSecureConnexion() const
				{ return m_closeSecureConnexion; }

			bool reconnexionRetry() const
				{ return !m_reconnexionRetry; }

			std::string certName() const 
				{ return m_certName; }

			unsigned long discoveryDataPeriod() const
				{ return m_discoveryDataPeriod; }

			unsigned long discoveryHistoAlarmPeriod() const
				{ return m_discoveryHistoAlarmPeriod; }

			unsigned short discoveryStringSize() const
				{ return m_discoveryStringSize; }

			unsigned long reconnexionDelay() const
				{ return m_reconnexionDelay; }

			unsigned short maxBvlcLength() const
				{ return m_maxBvlcLength; }

			unsigned short maxNpduLength() const
				{ return m_maxNpduLength; }

			unsigned long reconnexionRetryCount() const
				{ return m_reconnexionRetryCount; }

			unsigned long bacnetPacketCount() const
				{ return m_bacnetPacketCount; }

			ChannelIP & channelIP() const
				{ return *m_channelIP; }

			ChannelSCMap channelSCMap()
				{ return m_channelSCMap; }

			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamIeLogLevel,				///< Niveau de journalisation (voir Logger::Level)
				ParamIeRouterBusyTimeout,		///< Temps pendant lequel un router est considéré busy
				ParamIeUdpPort,					///< Port UDP du Data Link Layer IP
				ParamIeBindIP,					///< Adresse IP du Data Link Layer IP
				ParamIeHistoChunkSize,			///< Nombre d'enregistrements d'historique lus lors de chaque requête ReadRange
				ParamIeAddressType,				///< Type de l'adresse des équipements: cf. EquipmentAddressType.
												///< Valeurs possibles: ObjectName, InstanceNumberHex, InstanceNumberDec, ObjectIdentifierHex, ObjectIdentifierDec.
				ParamIeNAT,						///< Mode NAT: adresse IP publique de l'IE BACnet
				ParamIeBBMD,					///< Utilisation du BBMD: adresse IP de l'IE BACnet.
												///< (Uniquement en mode Direct, non compatible avec le mode NAT)
				ParamIeNatMap,					///< Active le fichier de mapping des adresses IP publiques (uniquement en mode NAT)
				ParamIePortForward,				///< Adresse IP du service DevIOBACnetPortForward
				ParamIeDeviceObjectIdentifier,	///< InstanceNumber du Device Object de l'IE BACnet
				ParamIeDeviceObjectName,		///< Nom du Device Object de l'IE BACnet
				ParamIeDeviceObjectSegTimeout,	///< ApduSegmentTimeout du Device Object de l'IE BACnet
				ParamIeNoUnsolAlarmHistorical,	///< pour COFELY: DDM10910 [BACnet]: Ne pas envoyer les historiques non sollicités vers CofelyVision.
				ParamIeNoUnsolAlarmCnx,			///< Ne pas envoyer de connexion non sollicitée.
				ParamIeForceUnsolAlarmCnx,		///< Forcer la connexion non sollicitée pour des équipements déjà connectés
				ParamIeMaxClockDifference,		///< Ecart de temps max entre l'horloge de DevIO et celle de l'équipement, entrainant une mise à l'heure de l'équipement.
				ParamIeMaxBvlcLength,			///< The maximum BVLC message size 
				ParamIeMaxNpduLength,			///< The maximum NPDU message size
				ParamIeUUID,					///< ID de l'hôte
				ParamIeDirectConnectBindURI,	///< Point de terminaison - URI to bind to  
				ParamIeAllowDirectConnections,  ///< Autoriser les connexions directes
				ParamIeNoIP,					///< Désactiver les communications BACnet/IP
				ParamIeCloseSecureConnexion,	///< Fermer les connexions sécurisées à la déconnexion du dernier équipement utilisant le même URL Endpoint
				ParamIeReconnexionRetry,
				ParamIeReconnexionDelay,        ///< Délai avant nouvelle tentative de reconnexion
				ParamIeReconnexionRetryCount,	///< Nombre max de tentatives de reconnexion
				ParamIeBacnetPacketCount,		///< Nombre de packet non Bacnet reçus de manière consécutive
				ParamIeEqInactivityTimeout,		///< Temps d'inactivité
				ParamIeEqProposedWindowSize,	///< Proposed Window Size (Spec 5.2.2)
				ParamIeEqBlocMaxSize,			///< Nombre maximum de données dans une trame lors de la lecture par bloc
				ParamIeEqDiscoMaxSize,			///< Nombre maximum de propriétés dans une trame lors de l'auto-découvertes
				ParamIeEqDiscoBloc,				///< Grouper les variables auto-découvertes dans des blocs
				ParamIeEqDiscoDataPeriod,		///< Périodicité des données auto-découvertes
				ParamIeEqDiscoHistoAlarmPeriod,	///< Périodicité des historiques d'alarme auto-découverts
				ParamIeEqDiscoStringSize,		///< Taille des chaines auto-découvertes.
				ParamIeEqDiscoWithDesc,			///< utiliser la description ou le libellé des objet Bacnet lors de l'AD
				ParamIeEqDiscoIHDC,
				ParamIeEqDiscoNoEventState,		///< pour COFELY: On ne tient plus compte de la propriété EventState des TrendLog lors de l'auto-découverte.
				ParamIeEqCurrentUser,
				ParamIeDefaultSecureProtocols,
				ParamIeEqCertName,				///< the subject name of the certificate
				ParamIeEqAcceptUntrusted,
				ParamEqIP,						///< Adresse IP de l'équipement (utilisée uniquement si ParamIeAddressType != ObjectName). Obsolète.
				ParamEqSC,
				ParamEqNoConnectAtStart,
				ParamEqEndpointPATH,
				ParamEqReadArrayOnebyOne,		///< Lecture des arrays élément par élément; 
				ParamDataObjectType,			///< Type de l'objet à accéder (ASN::BACnetObjectType)
				ParamDataObjectNumber,			///< Numéro d'instance de l'objet à accéder
				ParamDataPropertyIdentifier,	///< Identifiant de la propriété à accéder (ASN::BACnetPropertyIdentifier)
				ParamDataPropertyArrayIndex,	///< Indice du tableau de la propriété à accéder
				ParamDataPropertyType,			///< Type de la propriété à accéder
				ParamDataWritePriority,			///< Priorité de l'écriture de la propriété
				ParamDataReadReliability,		///< Indique que le statut de la lecture de la propriété doit tenir compte de la propriété Reliability du même objet
				ParamHistoValue,				///< Indique que l'item d'historique correspond à la valeur de l'enregistrement
				ParamHistoAlarm,				///< Indique que l'item d'historique correspond au champ alarme du statut de l'enregistrement
				ParamHistoValueIsAlarm,			///< Indique que la valeur de l'enregistrement d'historique est une alarme
				ParamLast
			};

			DevIOParameters parameters;	///< Liste des paramètres formels

			volatile EventManager eventManager;
			Equipments equipments;
			LayerStacks layerStacks;
			Bbmd bbmd;
			NatMap natMap;
			ServerDeviceObject serverDeviceObject;

			typedef std::set<EquipmentId> IncomingCallEquipmentIds;
			IncomingCallEquipmentIds incomingCallEquipmentIds;

			static PCSTR szVersion;	///< Version de l'IE

			class InitError {};
			bool discoWithDesc(){ return m_discoWithDesc; }
			bool discoIhdc(){ return m_discoIhdc; }
			bool discoNoEventState(){ return m_discoNoEventState; }
			bool noUnsolAlarmHistorical(){return m_noUnsolAlarmHistorical;}
			bool noUnsolAlarmCnx(){ return m_noUnsolAlarmCnx; }
			bool forceUnsolAlarmCnx() { return m_forceUnsolAlarmCnx; }

			ChannelSC::Ptr findOrCreateChannelSc(const std::string& equipmentAddress, const Address& urlAddressP, const Address& urlAddressF);
			ChannelSC::Ptr findChannelSc(const std::string& urlEndpoint) const;
			void eraseChannelSc(const std::string& urlEndpoint);
			void clearChannelSc();

		private:
			VOID setupBinPath();
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			DWORD channelProcessing(LPVOID unused);

			std::string m_szServerName;
			std::string m_szInternalName;
			BOOL m_bLog;
			std::string m_binPath;
			std::string m_dataBasePath;
			std::string m_certName;
			std::string m_directConnectBindURI;
			std::string m_uuid;
			std::string m_vmac;
			unsigned long m_routerBusyToNetworkTimeout;
			unsigned short m_udpPort;
			long m_historicalChunkSize;
			EquipmentAddressType m_equipmentAddressType;
			LayerStackMode m_layerStackMode;
			std::string m_publicIP;
			unsigned long m_maxClockDifference;
			unsigned long m_inactivityTimeout;
			unsigned char m_proposedWindowSize;
			unsigned long m_blocMaxSize;
			unsigned long m_discoMaxSize;
			bool m_discoBloc;
			unsigned long m_discoveryDataPeriod;
			unsigned long m_discoveryHistoAlarmPeriod;
			unsigned short m_discoveryStringSize;
			unsigned short m_maxBvlcLength;
			unsigned short m_maxNpduLength;
			unsigned long m_reconnexionRetryCount;
			unsigned long m_bacnetPacketCount;
			bool m_discoWithDesc;
			bool m_discoIhdc;
			bool m_discoNoEventState;
			bool m_noUnsolAlarmHistorical;
			bool m_noUnsolAlarmCnx;
			bool m_forceUnsolAlarmCnx;
			bool m_currentUser;
			bool m_acceptUntrusted;
			bool m_allowDirectConnections;
			bool m_noIP;
			bool m_defaultSecureProtocols;
			bool m_closeSecureConnexion;
			bool m_reconnexionRetry;
			unsigned long m_reconnexionDelay;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			WebSocketDirectConnect * m_webSocketDirectConnect;

			ChannelIP * m_channelIP;
			ChannelSCMap m_channelSCMap;
			
			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;	///< Objet statique principal

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};

} }

#endif

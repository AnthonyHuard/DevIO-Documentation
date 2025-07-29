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

#ifndef IESintonyInterface_h
#define IESintonyInterface_h

#include "DevIoKitParameter.h"
#include "DevIoKitAutoRequest.h"
#include "IESintonyEquipments.h"
#include "IESintonyEventManager.h"
#include <string>

/// @brief Représente l'interface Sintony
class IESintonyInterface
{
	public:
		IESintonyInterface();

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static IESintonyInterface & global()
			{ return *pSintonyInterface; }

		const std::string & serverName() const
			{ return m_szServerName; }

		const std::string & binPath() const
			{ return m_binPath; }

		const std::string & dataBasePath() const
			{ return m_dataBasePath; }

		IESintonyEquipments & equipments()
			{ return m_equipments; }

		volatile IESintonyEventManager & eventManager()
			{ return m_eventManager; }

		enum Parameters
		{
			ParamIeServer,						///< Nom du serveur Devio
			ParamIeName,						///< Nom de l'IE
			ParamIeNumber,						///< Numéro de l'IE
			ParamIeLog,							///< Indicateur de journalisation
			ParamEquipmentUser,					///< Utilisateur de connexion
			ParamInterGoodFrameTimeout,			///< Attente après un échange de données réussi
			ParamInterBadFrameTimeout,			///< Attente après un échange de données échoué
			ParamSessionTimeout,				///< Attente max entre 2 échanges de données
			ParamBlocType,						///< Type de structure à lire
			ParamBlocStart,						///< Indice de la première structure à lire
			ParamBlocEnd,						///< Indice de la dernière structure à lire
			ParamDataCommand,					///< Commande à passer en écriture
			ParamDataIndex,						///< Indice de la structure à lire ou à écrire
			ParamDataField,						///< Nom du champ dans la structure à lire
			ParamLast
		};

		DevIOParameters parameters;				///< Liste des paramètres formels
		static PCSTR szVersion;					///< Version de l'IE
		
		static const unsigned long defaultMaxRetry;
		static const unsigned long defaultWaitResponseDelay;
		
		class InitError {};

	private:
		void setupBinPath();
		void setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest);
		void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		void readWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
		static DWORD WINAPI channelProcessing(LPVOID);
		void channelProcessing();

		std::string m_szServerName;
		std::string m_szInternalName;
		USHORT m_usNumber;
		BOOL m_bLog;
		std::string m_binPath;
		std::string m_dataBasePath;

		IESintonyEquipments m_equipments;					///< Liste des équipements connectés
		volatile IESintonyEventManager m_eventManager;		///< Gère tous les évenements de l'IE
		
		volatile HANDLE m_channelProcessingThread;
		volatile bool m_stopChannelProcessing;
		
		static DevIOParameterDescription m_parametersDescription[];

		static IESintonyInterface * pSintonyInterface;		///< Objet statique principal

		class DevIOKitInitializer
		{
			public:
				DevIOKitInitializer(const std::string & szInternalName, const std::string & szServerName);
				~DevIOKitInitializer();
		};
};

#endif // IESintonyInterface_h

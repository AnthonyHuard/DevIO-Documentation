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

#ifndef _TBoxie_interface_h_
#define _TBoxie_interface_h_

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"

#include "TBoxIE/EventManager.h"
#include "TBoxIE/Equipments.h"
#include "TBoxIE/hFileAlternateChannels.h"

#include "TComm.h"
#include "DevIoKitMutex.h"


#include <string>

#define FOR_EACH_TYPE_OF_RTU( doMacro ) \
				doMacro( UNKNOWN,			-1	) \
				doMacro( TBOX_TBOX300,		0	) \
				doMacro( TBOX50,			1	) \
				doMacro( TBOX100,			2	) \
				doMacro( TLOG_TLOG100,		0x100) \
				doMacro( TLOG200,			0x101) \
				doMacro( RM10,				0x200) \
				doMacro( LP,				0x500) \
				doMacro( FLOCOM,			0x501) \
				doMacro( TBOXLP,			0x502) \
				doMacro( TBOXLP300,		0x503) \
				doMacro( OSC16,			0x600) \
				doMacro( MS16,				0x601) \
				doMacro( TG16,				0x602) \
				doMacro( LT16,				0x603) \
				doMacro( FLOCOM16,			0x604) \
				doMacro( TBOXLP16,			0x605) \
				doMacro( OSC32,			0x700) \
				doMacro( MS32,				0x701) \
				doMacro( MS32X,      0x702) \
				doMacro( LT2,        0x703) \
				doMacro( MS32S2,     0x704) \
				doMacro( SIMULATOR,  0x705) \
				doMacro( CORE,       0x706) \
				doMacro( OSC32_RTOS,     0x800) \
				doMacro( NANO,           0x801) \

			
#define DECLARE_TYPE_OF_RTU( name, value ) name = value,
enum TypeOfRTU
{
	FOR_EACH_TYPE_OF_RTU( DECLARE_TYPE_OF_RTU )
};
#undef DECLARE_TYPE_OF_RTU


namespace DevIO { namespace TBoxIE {

	/// @brief Représente l'interface TBox
	class Interface
	{
		public:
			Interface();

			/// @brief Fonction principale appelée par ::main
			VOID main(INT Argc, CHAR *Argv[]);

			static Interface & global()
				{ return *pInterface; }

			const std::string & serverName() const
				{ return m_szServerName; }

			const std::string & binPath() const
				{ return m_binPath; }

			const std::string & dataBasePath() const
				{ return m_dataBasePath; }

			enum Parameters
			{
				ParamIeServer,					///< Nom du serveur Devio
				ParamIeName,					///< Nom de l'IE
				ParamIeHandle,					///< Handle de l'IE
				ParamIeNumber,					///< Numéro de l'IE
				ParamIeLog,						///< Indicateur de journalisation
				ParamDiagnosticErrors,			///< Tcomm stores a message each time a warning or error occur
				ParamDiagnosticDebug,			///< idem line up + Debug mode. reserved to Techno Trade.	
				ParamDiagnosticPathFile,		///< Path file stored message
				ParamIeEqPwd,					///< Eq Username
				ParamIeEqUser,					///< Eq PassWord
				ParamIeEqPSTN,					///< Eq is connected to a switched network
				ParamIeJbusAddress,              ///< TBox Jbus address (0 - 255).
				ParamIeAckByAla_On,						///< Acquittement global de toutes les alarmes
				ParamIeAckByAlaCur,			///< Acquittement spécifique des alarmes
				ParamIeAckByAlaRec,	///< Acquittement par destinataire
				ParamIeAckDestNumber,	///< Numéro du destinataire (nous) pour l'Acquittement par destinataire
				ParamIcTCP,
				ParamIODigital,	
				ParamIOAnalog32,
				ParamIOAnalog16,
				ParamIOText,
				ParamAlarms,
				ParamHistoChroDig,
				ParamHistoChroAna,
				ParamHistoSampling,
				ParamRecTypeMean,
				ParamRecTypeMin,
				ParamRecTypeMax,
				ParamRecTypeInst,
				ParamRecTypeIncr,
				ParamAlertPowerUp,		
				ParamAlertReset,			
				ParamAlertPowerFail,		
				ParamAlertBatteryFail,	
				ParamAlertLadderAlarm,	
				ParamAlertDebug,			
				ParamAlertLogon,			
				ParamAlertLogoff,			
				ParamAlertNewProgram,		
				ParamAlertAIPowerFailure,	
				ParamAlertBlacklistNumber,
				ParamLast
			};

			DevIOParameters parameters;					///< Liste des paramètres formels

			BOOL findTCommRegisterInAdd(std::string aDataAddress,PULONG apulRegister);
			BOOL findFirstTCommRegister(PDEVIO_SRV_READWRITE aReadWriteDataRequest, PINT apiAddress,USHORT aIgnoreIOType);
			BOOL findLengthOfBlockTCommRegister(PDEVIO_SRV_READWRITE aReadWriteDataRequest,INT iTypeRegister,INT iFirstRegister,PINT apiLength,USHORT aIgnoreIOType);
			USHORT ErrorTCommToDevIO(ULONG aErrorTComm);

			volatile EventManager eventManager;
			Equipments equipments;
			FileAlternateChannels AlternateChannels;
			DWORD m_dwTimeout; 
			//TBOXCALLBACK2 pfnDownloadDb2CallBack;

			static PCSTR m_szVersion;							///< Version de l'IE

			class InitError {};

		private:
			VOID setupBinPath();
			VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
			void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			DWORD channelProcessing(LPVOID unused);

			TCOMM_ALTAPISET AlternateAPISet;

			std::string m_szServerName;
			std::string m_szInternalName;
			USHORT m_usNumber;
			BOOL m_bLog;
			std::string m_binPath;
			std::string m_dataBasePath;

			std::string m_szDiagnosticFile;
			int m_iDiagnosticMode;

			volatile DevIO::kit::Thread m_channelProcessingThread;
			volatile bool m_stopChannelProcessing;

			static DevIOParameterDescription m_parametersDescription[];

			static Interface * pInterface;		///< Objet statique principal

			

			class Initializer
			{
				public:
					Initializer(const std::string & szInternalName, const std::string & szServerName);
					~Initializer();
			};
	};

} }

#endif

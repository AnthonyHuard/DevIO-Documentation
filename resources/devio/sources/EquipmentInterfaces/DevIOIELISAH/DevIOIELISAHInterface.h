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

#ifndef DevIOIELISAHInterface_h
#define DevIOIELISAHInterface_h
//#include "apigen.h"

#define WNDCLASSENAME "createWndClass"

#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitThreads.h"
#include "DevIOIELISAHEquipments.h"

/// @brief Représente l'interface LISAH
class DevIOIELISAHInterface
{
	public:
		DevIOIELISAHInterface ();

		/// @brief Fonction principale appelée par ::main
		VOID main( INT Argc, CHAR *Argv[] );

		static DevIOIELISAHInterface & global()
			{ return *pLISAHInterface; }

		const std::string & serverName() const
			{ return m_szServerName; }

		volatile DevIOIELISAHEquipments & connectedEquipments()
			{ return m_connectedEquipments; }

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeHandle,					///< Handle de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeLog,						///< Indicateur de journalisation
			ParamPath,						///< chemin de scrutation des fichiers
			ParamLast
		};

		DevIOParameters parameters;			///< Liste des paramètres formels

		static PCSTR m_szVersion;			///< Version de l'IE

		class InitError {};

		HINSTANCE getHinstance();
		BOOL regClass();

	private:
		VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );

		std::string m_szServerName;
		std::string m_szInternalName;
		_DEVIO_OBJECT_HANDLE m_hHandle;
		USHORT m_usNumber;
		BOOL m_bLog;
		std::string m_dataBasePath;

		volatile DevIOIELISAHEquipments m_connectedEquipments;	///< Liste des équipements connectés

		static DevIOParameterDescription m_parametersDescription[];

		static DevIOIELISAHInterface * pLISAHInterface;		///< Objet statique principal

		class DevIOKitInitializer
		{
			public:
				DevIOKitInitializer( const std::string & szInternalName, const std::string & szServerName );
				~DevIOKitInitializer();
		};
		
		HINSTANCE m_hInstance; //handle de la fenêtre (soi même)
};

#endif // DevIOIELISAHInterface_h

//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIELISAHEquipment_h
#define DevIOIELISAHEquipment_h

#define GLISSANT	1
#define	COLLECTE	2

//#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitThreads.h"
#include "DevIOKitAutoRequest.h"
#include "DevIoKitMemory.h"

#include <set>
#include <map>
#include <queue>
#include <stdlib.h>

class DevIOIELISAHAction;
class DevIOIELISAHEventHwnd;

//-----------------------------------------------------------------------------
/// @brief Représente l'id d'un équipement connecté
class DevIOIELISAHEquipmentId
{
	public:

		DevIOIELISAHEquipmentId(
		PUCHAR pszEquipmentAddress,
		PUCHAR pszParameters,
		PUCHAR pszEquipmentCallAddress
		);

		~DevIOIELISAHEquipmentId();

		bool operator<(const DevIOIELISAHEquipmentId & rhs) const;

		std::string m_szEquipmentAddress;
		std::string m_szEquipmentParameters;
		std::string m_szEquipmentCallAddress;
};


//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class DevIOIELISAHEquipment
{
	public:	
		typedef DevIOSharedPtr<DevIOIELISAHEquipment> Ptr;

		DevIOIELISAHEquipment(const DevIOIELISAHEquipmentId & aId);

		~DevIOIELISAHEquipment();

		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.				
		 VOID startAction( DevIOIELISAHAction * pAction );	

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.			
		 VOID processEvent( DevIOIELISAHEventHwnd & event);	
		 VOID processEvent();	

		/// Indique que l'équipement a fini toutes ses actions en cours,
		/// et qu'il est déconnecté. Il doit donc être retiré de la liste
		/// des équipements connectés.
		BOOL mustBeDeleted() const;

		/// Positionne l'indicateur de connexion
		VOID connected(BOOL isConnected);

		/// Retourne l'indicateur de connexion
		BOOL connected() const;

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne l'indicateur de demande d'arret du thread eventProcessing
		BOOL stopping() const;

		const std::string & equipmentAddress() const;
		const std::string & equipmentCallAddress() const;

		VOID updateEquipmentAddress( PUCHAR pszEquipmentAddress );
		VOID setTimeout( ULONG ulTimeOut ) { m_timeout = ulTimeOut; if ( m_timeout == 0 ) m_timeout = ~0; }
		
		enum paramCnx 
		{
			e_TmpCession,
			e_NomFic,
			e_Tel,
			e_Code1,
			e_Code2,
			e_Port,
			e_Vitesse,
			e_Parite,
			e_Bit,
			e_Stop,
			e_max
		};

		//VOID setParam(const USHORT &, const std::string &);
		VOID setParam( const std::vector <std::string> & );
		VOID setHwnd(const HWND &);
		
		std::string getNomFic();
		std::string getTel();
		USHORT getPort();
		USHORT getVitesse();
		USHORT getParite();
		USHORT getBit();
		USHORT getStop();
		HWND getHwnd();
		std::string getCodeAcces();
		std::string getCodeTrans();

		short testPort( );

		VOID collecte(const USHORT &, const std::string &, char *, char *);

		const DevIOIELISAHEquipmentId id;
		
		INT createWin();
		VOID waitThread();
		VOID destroyActions(BOOL, USHORT);

		USHORT getTimerId();
		BOOL getTimerAlloc();
		VOID timerStart( );
		VOID timerStop( );

	private:
		VOID startNextAction();
		INT eventHwnd(void*);

		VOID timerHandler( USHORT );
		static VOID timerHandler( USHORT, PVOID );

		ULONG	m_timeout;

		BOOL m_connected;			///< Indique si l'équipement est connecté
		BOOL m_stopping;			///< Indicateur de demande d'arret du thread eventProcessing.
									///< Indique que l'équipement ne doit plus être connecté
	
		typedef std::queue<DevIOIELISAHAction *> ActionQueue;
		ActionQueue m_actionQueue; ///< Liste des actions en cours

		DevIO::kit::Thread m_hwndThread;

		USHORT		nTypeStation;
		USHORT		nTypeInterrogation;
		std::string szNomFichier;
		std::string szMnemoStation;
		std::string szDateDebut;
		std::string szDateFin;

		std::string	m_nomFic;
		std::string m_numTel;
		std::string m_codeAcces; //code1
		USHORT		m_vitesse;
		USHORT		m_parite;
		USHORT		m_nbBits;
		USHORT		m_nbStops;
		std::string m_codeTrans; //code2
		USHORT		m_port;
		HWND		m_hwnd;

		HANDLE m_event;
		BOOL m_timerAlloc;
		USHORT m_timerId;
		USHORT m_delay;
};

#endif // DevIOIELISAHEquipment_h

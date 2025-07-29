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

#ifndef IESintonyEquipment_h
#define IESintonyEquipment_h

#include "IESintonyEquipmentId.h"
#include "IESintonyFrame.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "devio.h"
#include <queue>

class IESintonyAction;
class IESintonyEventChannel;

//-----------------------------------------------------------------------------
/// @brief Représente un équipement connecté
class IESintonyEquipment
{
	public:
		IESintonyEquipment(const IESintonyEquipmentId & id);
		~IESintonyEquipment();

		/// Commence une nouvelle action. Si une action est déja en cours,
		/// la nouvelle action est mise en attente.
		void startAction(IESintonyAction * pAction);

		/// Continue l'action en cours. Si l'action en cours se termine,
		/// commence les actions en attente.
		void processAction(e_DEVIO_Status status);

		/// Indique que l'équipement a fini toutes ses actions en cours,
		/// et qu'il est déconnecté. Il doit donc être retiré de la liste
		/// des équipements connectés.
		bool mustBeDeleted() const;

		const std::string & equipmentAddress() const;
		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		
		bool connected() const;
		void connected(bool isConnected);
		
		e_DEVIO_Status sendRequest(IESintonyFrame::TypeTag frameType, const std::string & data);
		void processEvent(const IESintonyEventChannel & channelEvent);
		void processEvent(const DevIOTimerEvent & timerEvent);
		
		std::istringstream answerData;	///< Données de la trame de réponse à la dernière requête

	private:
		#define FOR_EACH_CHANNEL_STATE( doMacro ) \
			doMacro( StateIdle ) \
			doMacro( StateWaitResponse ) \
			doMacro( StateWaitInterGoodFrame ) \
			doMacro( StateWaitInterBadFrame ) \
			doMacro( StateUnsollicitedDisconnection )
		
		#define DECLARE_CHANNEL_STATE( state ) state,
		
		enum State
		{
			FOR_EACH_CHANNEL_STATE( DECLARE_CHANNEL_STATE )
			StateLast
		};
		
		#undef DECLARE_CHANNEL_STATE
		
		void startNextAction();
		e_DEVIO_Status sendFrame();
		void checkReceivedFrame();
		void waitForMoreData();
		void waitBeforeRetry(const char * reason);
		void retry();
		
		void startTimer(ULONG delai);
		void restartSessionTimer();
		void timerTimeout(const DevIOTimerEvent & event);
		
		void setState(State newState);
		static const char * stateToText(State state);

		IESintonyEquipmentId m_id;
		std::string m_equipmentAddress;
		std::string m_equipmentParameters;

		State m_state;
		bool m_connected;
		
		IESintonyFrame::TypeTag m_frameType;
		std::string m_dataToSend;
		unsigned long m_nbRetry;
		unsigned char m_frameId;
		std::string m_receivedFrame;	///< Données brutes reçues par le canal

		typedef std::queue<IESintonyAction *> ActionQueue;
		ActionQueue m_actionQueue;	///< Liste des actions en cours
		
		unsigned long m_maxRetry;
		unsigned long m_waitResponseDelay;
		unsigned long m_interGoodFrameDelay;
		unsigned long m_interBadFrameDelay;
		unsigned long m_sessionTimeoutDelay;
		
		DevIOTimer m_timer;
		DevIOTimer m_sessionTimer;
};

#endif // IESintonyEquipment_h

#ifndef NTSERVICE_HPP
#define NTSERVICE_HPP

// La classe NtService permet d'exécuter une application indifférement en mode
// console ou en mode service.
//
// Au début du main, ajouter les lignes:
//    try
//	 {
//	 NtServiceRef ntService = makeNtService(
//	    argc,
//	    argv,
//	    NtService::AcceptPause,        // ou NtService::NoPause
//	    mainServiceThread,             // functor qui accepte argc, argv en arguments
//	    signalMainServiceThread,       // functor qui accepte NtService::SignalReason en argument
//	    "nom du service par défaut" );
//
//	 ntService->start();
//	 }
//    catch (NtServiceErrorStreamable & e)
//	 {
//	 // e peut être insérée dans un flux, par example:
//	 std::cout << e;
//	 }
//
// La fonction makeNtService creer un objet service dont le mode d'exécution dépend
// des arguments argc et argv qui sont les paramètres de la fonction main().
// Les arguments reconnus sont:
//    "-consoleMode"                      : Exécute la fonction mainServiceThread en mode console
//                                          (c'est le mode par défault si aucun argument n'est spécifié)
//    "-serviceMode"                      : Exécute la fonction mainServiceThread en mode service
//    "-installService"                   : Installe le service dans la base de registre de Windows
//    "-uninstallService"                 : Désinstalle le service de la base de registre de Windows
//    "-startService"                     : Donne l'ordre à Windows de démarrer le service
//    "-stopService"                      : Donne l'ordre à Windows d'arrêter le service
//    "-serviceName" <nom>                : Remplace le nom du service par défaut par <nom>
//    "-serviceDisplayName" <nom visible> : Remplace le nom visible du service par défaut par <nom visible>
//                                          (le nom visible du service par défaut est égal
//                                          au nom du service par défaut)
//
// Il est possible d'obtenir le résultat de l'analyse des arguments à l'aide des fonction:
//    serviceName()        : Retourne le nom du service
//    serviceDisplayName() : Retourne le nom visible du service
//    mode()               : Retourne le mode d'exécution du service
//
// Un seul objet service doit être créé.
// Tant que l'objet service existe, il est possible d'obtenir un référence
// sur l'objet service à l'aide de la fonction statique service().
//
// La fonction start() permet d'exécuter l'action demandée en fonction du mode.
//
// Dans le case où start() exécute le functor mainServiceThread, l'application doit appeler
// la fonction state() pour avertir Windows de tout changement d'état du service.
// 
// Dans le cas où un événement asynchrone survient, le functor signalMainServiceThread
// est appelé pour avertir l'application.
// Les événements possibles sont:
//    Stop      : Le service doit s'arreter
//    Pause     : Le service doit se mettre en pause (uniquement en mode service)
//    Continue  : Le service doit quitter la pause (uniquement en mode service)
//    Interrupt : L'application à reçu le signal CTRL+C
//    Break     : L'application à reçu le signal CTRL+BREAK

#include <boost/shared_ptr.hpp>
#include <boost/utility.hpp>
#include <string>
#include <vector>

   #include <Windows.h>

class NtService : private boost::noncopyable
{
	public:
		enum Mode
		{
			ConsoleMode,
			ServiceMode,
			InstallServiceMode,
			UninstallServiceMode,
			StartServiceMode,
			StopServiceMode
		};
		enum State { Running, PausePending, Paused, ContinuePending, StopPending };
		enum SignalReason { Stop, Pause, Continue, Interrupt, Break };
		enum PauseSupport { AcceptPause, NoPause };

		virtual ~NtService();

		std::string serviceName() const;
		std::string serviceDisplayName() const;
		Mode mode() const;

		void start();
		void state(State state);

		static NtService & service();

	protected:
		NtService(int &argc, char **argv, PauseSupport pauseSupport, std::string defaultServiceName);

		static NtService * m_ntService;

	private:
		typedef std::vector<std::string> Args;
		void parseArgs();
		void parseArgsForServiceName(Args & args);
		void parseArgsForServiceDisplayName(Args & args);
		void parseArgsForMode(Args & args);

		static void WINAPI serviceMainStatic(DWORD argc, LPSTR * argv);
		void serviceMain(DWORD argc, LPSTR * argv);
		static DWORD WINAPI serviceCtrlHandlerStatic(DWORD controlCode, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext);
		DWORD serviceCtrlHandler(DWORD controlCode, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext);
		static BOOL WINAPI consoleCtrlHandlerStatic(DWORD controlCode);
		bool consoleCtrlHandler(DWORD controlCode);

		void installService();
		void uninstallService();
		void startService();
		void stopService();

		enum WaitedState { WaitForRunning, WaitForStopped };
		void waitForServiceState(WaitedState waitedState);

		static SC_HANDLE openSCManager(DWORD desiredAccess);
		static SC_HANDLE openService(SC_HANDLE hManager, const char * serviceName, DWORD desiredAccess);

		static std::string fullPathToSelf();

		virtual void mainServiceThread(int &argc, char **argv) const = 0;
		virtual void signalMainServiceThread(SignalReason signalReason) const = 0;

		static const std::string m_consoleModeToken;
		static const std::string m_serviceModeToken;
		static const std::string m_installServiceToken;
		static const std::string m_uninstallServiceToken;
		static const std::string m_startServiceToken;
		static const std::string m_stopServiceToken;
		static const std::string m_serviceNameToken;
		static const std::string m_serviceDisplayNameToken;

		int & m_argc;
		char ** m_argv;
		PauseSupport m_pauseSupport;
		Mode m_mode;
		std::string m_serviceName;
		std::string m_serviceDisplayName;
		std::string m_serviceArgs;

		SERVICE_TABLE_ENTRY m_serviceTableEntry[2];
		SERVICE_STATUS_HANDLE m_statusHandle;
		SERVICE_STATUS m_status;

		class ServiceHandle : private boost::noncopyable
		{
			public:
				explicit ServiceHandle(SC_HANDLE handle) : m_owner(true), m_handle(handle) {};
				~ServiceHandle() { if (m_owner) CloseServiceHandle(m_handle); };
				operator SC_HANDLE () { return m_handle; };
				SC_HANDLE release() { m_owner = false; return m_handle; };

			private:
				bool m_owner;
				SC_HANDLE m_handle;
		};
	};


template <typename MainFct, typename SignalFct>
class NtServiceRunnable : public NtService
{
	public:
		typedef MainFct MainServiceThread;
		typedef SignalFct SignalMainServiceThread;

		NtServiceRunnable(	int &argc,
							char **argv,
							PauseSupport pauseSupport,
							MainServiceThread _mainServiceThread,
							SignalMainServiceThread _signalMainServiceThread,
							std::string defaultServiceName = "" )
			: NtService(argc, argv, pauseSupport, defaultServiceName)
			, m_mainServiceThread( _mainServiceThread )
			, m_signalMainServiceThread( _signalMainServiceThread )
		{
			m_ntService = this;
		}

	private:
		virtual void mainServiceThread(int &argc, char **argv) const
		{
			m_mainServiceThread(argc, argv);
		}

		virtual void signalMainServiceThread(SignalReason signalReason) const
		{
			m_signalMainServiceThread(signalReason);
		}

		MainServiceThread m_mainServiceThread;
		SignalMainServiceThread m_signalMainServiceThread;
};


typedef boost::shared_ptr<NtService> NtServiceRef;

template <typename MainFct, typename SignalFct>
NtServiceRef makeNtService(	int &argc,
							char **argv,
							NtService::PauseSupport pauseSupport,
							MainFct _mainServiceThread,
							SignalFct _signalMainServiceThread,
							std::string defaultServiceName = "" )
{
	NtServiceRef ntServiceRef( new NtServiceRunnable<MainFct, SignalFct>( argc, argv, pauseSupport, _mainServiceThread, _signalMainServiceThread, defaultServiceName ));
	return ntServiceRef;
}

#endif //NTSERVICE_HPP

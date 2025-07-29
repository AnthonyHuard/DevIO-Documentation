//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventChannel.h"
#include "EventBLM.h"
#include <DevIOKitTrace.h>
#include <iostream>
#include <ServRegistry.h>

#include <boost/algorithm/string.hpp>

#include <msclr/marshal_cppstd.h>

using namespace System::Threading::Tasks;
using namespace System::Globalization;
using namespace System::Runtime::InteropServices;

namespace DevIO { namespace IEOpenProtocol {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V2.18";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,				"-SERVER" },
	{ ParamIeName,					"-NAME" },
	{ ParamIeLog,					DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,					"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeVerbose,				"-VERBOSE",			DevIOParameterDescription::NoValue },
	{ ParamIeEqInactivityTimeout,	"-KA",				DEVIO_PARAMETER_NUMBER(15) },
	{ ParamIePathToPsetFiles,		"-PATH",			DevIOParameterDescription::NoValue },	//path to pset xml files
	{ ParamIeModeSafe,				"-ACK",				DevIOParameterDescription::NoValue },	//mode ACK - NO ACK
	{ ParamEqModeNotSafe,			"-NOACK",			DevIOParameterDescription::NoValue },	//mode NO ACK - ACK
	{ ParamEqSubscriptions,			"-SUBS",			"[]" },

	{ ParamIeRevNumber,				"-REV",				DEVIO_PARAMETER_NUMBER(3) },
	{ ParamIeRevResVal,				"-RESV",			DEVIO_PARAMETER_NUMBER(3) },
	{ ParamIeCurveHistory,			"-CH",				DevIOParameterDescription::NoValue },
	{ ParamDataRevision,			"-R",				""	},
	{ ParamDataProgramId,			"-PID",				"0001" },
	{ ParamIeEqUseBlmStreaming,		"-BLM",				DevIOParameterDescription::NoValue },
	{ ParamIeBlmStreamingLogLevel,	"-BLMLL",			DEVIO_PARAMETER_NUMBER(3) },
	{ ParamBlocSubscribe,			"-S",				DevIOParameterDescription::NoValue },
	{ ParamIeMidFunction,			"-MF",				""	},
	{ ParamEqMessageAck,			"-MA",				DevIOParameterDescription::NoValue },
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters(sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription)
	, m_defaultTimeout(5000)
	, m_defaultMaxRetry(5)
	, m_bLog(false)
	, m_Ihdc(false)
	, m_verbose(false)
	, m_stopChannelProcessing(false)
	, m_stopPollingDir(false)
	, m_SeqNumber(0)
	, m_FlgKA(false)
	, m_RevResValue(1)
	, m_RevNumParam(1)
	, m_ignoreCallAddress(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;
	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "(c) TECHNILOG 1999-2024 %s %s") % "OpenProtocol" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(m_szInternalName))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nBad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		parameters[Interface::ParamIeEqInactivityTimeout].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamIeRevNumber].in(argc, argv).getValue(m_RevNumParam);
		parameters[Interface::ParamIeRevResVal].in(argc, argv).getValue(m_RevResValue);
		m_ModeSafe = parameters[Interface::ParamIeModeSafe].in(argc, argv).isSet();
		m_curveHistory = Interface::global().parameters[Interface::ParamIeCurveHistory].in(argc, argv).isSet();
		if (parameters[Interface::ParamIeEqUseBlmStreaming].in(argc, argv).isSet())
		{
			try {
				short loglevel;
				parameters[Interface::ParamIeBlmStreamingLogLevel].in(argc, argv).getValue(loglevel);
				m_BLMApiManagerHandlers = gcnew BLMApiManagerHandlers(loglevel);
			}
			catch (Exception^)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nException initializing BLM Streaming");
			}
		}

		parameters[ParamIePathToPsetFiles].in(argc, argv).getValue(m_pathXML);
		parameters[ParamIeMidFunction].in(argc, argv).getValue(m_midFunction);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		DevIOTimerInitializer timerInitializer(TRUE);
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);

		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur);

			if (usErreur == DEVIO_OK)
			{
				// on traite la demande.
				switch (request.rid())
				{
				case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
					// initialisation de l'interface equipement	
					setup(request);
					break;

				case DEVIO_RID_EQUIPMENT:
					// commande de connexion/déconnexion logique équipement
					connectOrDisconnect(request);
					break;

				case DEVIO_RID_READ:
				case DEVIO_RID_WRITE:
					// lecture/écriture de données
					eventManager.pushEvent(new EventReadWriteData(request));
					break;

				case DEVIO_RID_STOP:
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
					stopRequest = request;
					break;

				default:
					// la demande est inconnue : on signale l'erreur dans le statut
					request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if (request->sStatus.usEquipmentInterface != DEVIO_OK)
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		} while ((usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA));
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000, 1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		Beep(1000, 1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;
	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;
	m_Ihdc = parameters[Interface::ParamIeIhdc].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	if (m_BLMApiManagerHandlers.operator->() != nullptr)
		m_BLMApiManagerHandlers->logVersion();
	
	midFunction();
}

void Interface::midFunction()
{
	std::string fileName = m_midFunction.empty() ? (m_dataBasePath + "\\" + m_szInternalName + ".ini") : m_midFunction;
	std::ifstream midFunctionFile(fileName);
	if (!midFunctionFile.is_open())
		return;

	std::string line;
	while (getline(midFunctionFile, line))
	{
		if (!line.size()) continue;
		std::vector<std::string> midFunc;
		boost::split(midFunc, line, boost::is_any_of("\t"));
		if (midFunc.size() < 2) continue;

		USHORT mid = atoi(midFunc[0].c_str());
		std::string function = midFunc[1].c_str();
		m_midFunctionMap.insert(std::pair<USHORT, std::string>(mid, function));
	}
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if (connectRequest->usNumberOfEquipment != 1)
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nNo equipment to connect or disconnect");
		return;
	}

	switch (connectRequest->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
	{
		eventManager.pushEvent(new EventConnect(connectRequest));
		break;
	}

	case DEVIO_DISCNX:
	{
		eventManager.pushEvent(new EventDisconnect(connectRequest));
		break;
	}

	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnsupported request");
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status)DevIOOpen((PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str());

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 OpenProtocol %s") % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n<%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if (usErreur != DEVIO_OK) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

//-----------------------------------------------------------------------------
// class BLMApiManagerHandlers
//-----------------------------------------------------------------------------
Interface::BLMApiManagerHandlers::BLMApiManagerHandlers(unsigned short loglevel)
{
	if (loglevel > 5)
		loglevel = 5;

	std::string binPath = ServNT::Registry::Key::HKLM
		.openSubKey("Software\\TECHNILOG\\DevIOParameters", KEY_QUERY_VALUE)
		.queryValueString("PATH_BIN");

	if (!binPath.empty() && *binPath.rbegin() != '\\')
	{
		binPath += '\\';
	}
	binPath += "AtlasCopcoApi.STRwrench.dll";


	blmAssembly = Assembly::LoadFrom(msclr::interop::marshal_as<String^>(binPath));
	blmApiManagerType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.InterfaceLayer.BLMApiManager");
	DeviceInfoType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.InterfaceLayer.DeviceInfo");
	ConnectionInfoType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.Connection.ConnectionInfo");
	ConnectionResultType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.Connection.ConnectionResult");
	GetActiveProgramMessageType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.APIMessages.GetMessages.GetActiveProgramMessage");
	GetActiveProgramMessageTrapPrototypeType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.APIMessages.GetMessages.GetActiveProgramMessage+TrapPrototype");
	SetTrapSubscriptionMessageType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.APIMessages.SetMessages.SetTrapSubscriptionMessage`1");
	SetTrapSubscriptionMessage_GetActiveProgramMessageType = SetTrapSubscriptionMessageType->MakeGenericType({ GetActiveProgramMessageType });
	TrapMessageCallbackType = blmAssembly->GetType("AtlasCopcoApi.STRwrench.InterfaceLayer.BLMApiManager+TrapMessageCallback`1");
	TrapMessageCallback_GetActiveProgramMessageType = TrapMessageCallbackType->MakeGenericType({ GetActiveProgramMessageType });

	PropertyInfo^ pi = GetActiveProgramMessageType->GetProperty("TorqueMeasure");
	getTorqueMI = pi->GetGetMethod();
	pi = pi->PropertyType->BaseType->GetProperty("Value", BindingFlags::DeclaredOnly | BindingFlags::Public | BindingFlags::Instance);
	getTorqueValueMI = pi->GetGetMethod();
	pi = GetActiveProgramMessageType->GetProperty("AngleMeasureZ");
	getAngleMI = pi->GetGetMethod();
	pi = pi->PropertyType->BaseType->GetProperty("Value", BindingFlags::DeclaredOnly | BindingFlags::Public | BindingFlags::Instance);
	getAngleValueMI = pi->GetGetMethod();
	pi = GetActiveProgramMessageType->GetProperty("TimeMeasure");
	getTimeMI = pi->GetGetMethod();
	pi = pi->PropertyType->GetProperty("Value", BindingFlags::DeclaredOnly | BindingFlags::Public | BindingFlags::Instance);
	getTimeValueMI = pi->GetGetMethod();

	blmApiManager = blmApiManagerType->GetMethod("GetInstance")->Invoke(nullptr, nullptr);
	EventInfo^ deviceDisconnectedEvent = blmApiManagerType->GetEvent("DeviceDisconnected");
	deviceDisconnectedEvent->AddEventHandler(blmApiManager,
		System::Delegate::CreateDelegate(deviceDisconnectedEvent->EventHandlerType, this, GetType()->GetMethod("DeviceDisconnected")));
	EventInfo^ logMessageTrappedEvent = blmApiManagerType->GetEvent("LogMessageTrapped");
	if (logMessageTrappedEvent != nullptr)
	{
		EventInfo^ logMessageTrappedEvent = blmApiManagerType->GetEvent("LogMessageTrapped");
		logMessageTrappedEvent->AddEventHandler(blmApiManager,
			Delegate::CreateDelegate(logMessageTrappedEvent->EventHandlerType, this, GetType()->GetMethod("LogMessageTrapped")));
		array<Object^>^ params = { int(loglevel), "", true };
		blmApiManagerType->GetMethod("SetLogPreferences")->Invoke(blmApiManager, params);
	}
	else
	{
		array<EventInfo^>^ evts = blmApiManagerType->GetEvents();
		for (int i = 0; i < evts->Length; ++i)
		{
			EventInfo^ ev = evts[i];
			if (ev->Name == "Log4NetLoggingEventOccurred")
			{
				ev->AddEventHandler(blmApiManager,
					Delegate::CreateDelegate(ev->EventHandlerType, this, GetType()->GetMethod("LogMessageTrapped")));
				array<Object^>^ params = { int(loglevel), "" };
				blmApiManagerType->GetMethod("SetLogPreferences")->Invoke(blmApiManager, params);
				break;
			}
		}
	}
}

void Interface::BLMApiManagerHandlers::logVersion()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\nLoading BLM assembly from <%s>. Version: <%s>")
		% msclr::interop::marshal_as<std::string>(blmAssembly->Location)
		% msclr::interop::marshal_as<std::string>(blmAssembly->GetName()->Version->ToString());
}

Object^ Interface::BLMApiManagerHandlers::getConnectionInfo(String^ a, int p)
{
	array<Object^>^ p1 = { a, p };
	return Activator::CreateInstance(ConnectionInfoType, p1);
}

Object^ Interface::BLMApiManagerHandlers::getDeviceInfo(Object^ cr)
{
	return ConnectionResultType->GetProperty("DeviceInfo")->GetGetMethod()->Invoke(cr, nullptr);
}

int Interface::BLMApiManagerHandlers::getDeviceIdFromDeviceInfo(Object^ di)
{
	return Convert::ToInt32(DeviceInfoType->GetProperty("DeviceId")->GetGetMethod()->Invoke(di, nullptr));
}

ref class MyBinder : public Binder {
public:
	virtual FieldInfo^ BindToField(BindingFlags bindingAttr, array<FieldInfo^>^ match, Object^ value, CultureInfo^ culture) override
		{ return nullptr; }
	virtual MethodBase^ BindToMethod(BindingFlags bindingAttr, array<MethodBase^>^ match, array<Object^>^% args, array<ParameterModifier>^ modifiers, System::Globalization::CultureInfo^ culture, array<String^>^ names, [Out]Object^% state) override
		{ return match[1]; }
	virtual Object^ ChangeType(Object^ value, Type^ myChangeType, CultureInfo^ culture) override
		{ return nullptr; }
	virtual void ReorderArgumentArray(array<Object^>^% args, Object^ state) override {}
	virtual MethodBase^ SelectMethod(BindingFlags bindingAttr, array<MethodBase^>^ match, array<Type^>^ types, array<ParameterModifier>^ modifiers) override
		{ return nullptr; }
	virtual PropertyInfo^ SelectProperty(BindingFlags bindingAttr, array<PropertyInfo^>^ match, Type^ returnType, array<Type^>^ indexes, array<ParameterModifier>^ modifiers) override
		{ return nullptr; }

};

Object^ Interface::BLMApiManagerHandlers::getActiveProgramMessageTrapPrototype(bool enabled)
{
	Object^ activeProgramTrapPrototype = Activator::CreateInstance(GetActiveProgramMessageTrapPrototypeType, {});
	//array<Object^>^ p = { enabled };
	//GetActiveProgramMessageTrapPrototypeType->GetProperty("TorqueMeasureEnabled")->GetSetMethod()->Invoke(activeProgramTrapPrototype, p);
	//GetActiveProgramMessageTrapPrototypeType->GetProperty("AngleMeasureZEnabled")->GetSetMethod()->Invoke(activeProgramTrapPrototype, p);
	array<Object^>^ p = { };
	GetActiveProgramMessageTrapPrototypeType->GetMethod("EnableAllFields")->Invoke(activeProgramTrapPrototype, p);

	if (enabled)
		return Activator::CreateInstance(SetTrapSubscriptionMessage_GetActiveProgramMessageType,
			activeProgramTrapPrototype,
			Delegate::CreateDelegate(TrapMessageCallback_GetActiveProgramMessageType, this, GetType()->GetMethod("ActiveProgramCallback")),
			nullptr);
	else
	{
		array<Object^>^ p2 = {
			activeProgramTrapPrototype,
			nullptr,
			nullptr
		};
		return Activator::CreateInstance(SetTrapSubscriptionMessage_GetActiveProgramMessageType,
			BindingFlags::Default, gcnew MyBinder, p2, CultureInfo::CurrentCulture);
	}
}

void Interface::BLMApiManagerHandlers::sendMessageToDevice(Object^ di, Object^ m)
{
	array<Object^>^ p = { m };
	DeviceInfoType->GetMethod("SendMessageToDevice")->Invoke(di, p);
}

Object^ Interface::BLMApiManagerHandlers::ConnectTo(Object^ ci)
{
	array<Object^>^ p2 = { ci };
	return blmApiManagerType->GetMethod("ConnectTo")->Invoke(blmApiManager, p2);
}

void Interface::BLMApiManagerHandlers::Disconnect(Object^ di)
{
	Object^ p = getActiveProgramMessageTrapPrototype(false);
	sendMessageToDevice(di, p);
	DeviceInfoType->GetMethod("Disconnect")->Invoke(di, nullptr);
}

bool Interface::BLMApiManagerHandlers::isConnected(Object^ cr)
{
	Object^ r = ConnectionResultType->GetProperty("Result")->GetGetMethod()->Invoke(cr, nullptr);
	return Convert::ToInt32(r) == 0;
}

Object^ Interface::BLMApiManagerHandlers::findDeviceById(int id)
{
	array<Object^>^ p = { id };
	return blmApiManagerType->GetMethod("FindDeviceById")->Invoke(blmApiManager, p);
}

void Interface::BLMApiManagerHandlers::DeviceDisconnected(Object^ sender, EventArgs^ e)
{
	// Déconnexion détecté sur OpenProtocol FIXME
	// 
	int deviceId = Convert::ToInt32(e->GetType()->GetProperty("DeviceId")->GetGetMethod()->Invoke(e, nullptr));
	EquipmentId id;
	if (Interface::global().getBLMDevice(deviceId, id))
	{
		Interface::global().eventManager.pushEvent(new EventBLM(EquipmentId(id), deviceId, false));
	}
}

void Interface::BLMApiManagerHandlers::ActiveProgramCallback(int sourceDeviceId, Object^ activeProgramMessage, Object^ asyncStatus)
{
	EquipmentId id;
	if (Interface::global().getBLMDevice(sourceDeviceId, id))
	{
		array<Object^>^ p = {};
		Object^ torqueMeasure = getTorqueMI->Invoke(activeProgramMessage, p);
		float torque = (float)getTorqueValueMI->Invoke(torqueMeasure, p);
		Object^ angleMeasure = getAngleMI->Invoke(activeProgramMessage, p);
		float angle = (float)getAngleValueMI->Invoke(angleMeasure, p);
		Object^ timeMeasure = getTimeMI->Invoke(activeProgramMessage, p);
		unsigned int time = (unsigned int)getTimeValueMI->Invoke(timeMeasure, p);

		//DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): %5u Streaming %6.2fNm %4.1fdeg") % id% time% torque% angle;

		Interface::global().eventManager.pushEvent(new EventBLM(id, sourceDeviceId, time, torque, angle));
	}
}

void Interface::BLMApiManagerHandlers::LogMessageTrapped(System::Object^ o, EventArgs^ e)
{
	if (getLogMessageMI == nullptr)
	{
		PropertyInfo^ pi = e->GetType()->GetProperty("RenderedLogMessage");
		if (pi != nullptr)
			getLogMessageMI = pi->GetGetMethod();
	}

	if (getLogMessageMI == nullptr)
	{
		PropertyInfo^ pi = e->GetType()->GetProperty("LogMessage");
		if (pi != nullptr)
			getLogMessageMI = pi->GetGetMethod();
	}

	if (getLogMessageMI == nullptr)
		return;

	String^ msg = Convert::ToString(getLogMessageMI->Invoke(e, nullptr));
	std::string message = msclr::interop::marshal_as<std::string>(msg);
	message.erase(std::remove(message.begin(), message.end(), '\r'), message.end());
	//size_t p = message.rfind('\n');
	//if (p != std::string::npos)
	//	message.erase(p, 1);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n%s") % message;
}

//-----------------------------------------------------------------------------
// class ChannelInitializer
//-----------------------------------------------------------------------------
Interface::ChannelInitializer::ChannelInitializer(volatile DevIO::kit::Thread& channelProcessingThread)
	: m_channelProcessingThread(channelProcessingThread)
	, m_stopChannelProcessing(false)
{
	m_channelProcessingThread.start(this, &ChannelInitializer::channelProcessing);
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent((PSZ)Interface::global().internalName().c_str());
	e_DEVIO_Status usErreur;

	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT);

		if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL)
		{
			try
			{
				switch (channelData->sStatus.usChannel)
				{
				case DEVIO_OK:
				case DEVIO_DISCONNECTION:
					Interface::global().eventManager.pushEvent(new EventChannel(channelData));
					break;
				default:
					DevIOScreenMsg(DEVIO_SCR_BLACK, "\nsStatus.usChannel %u", channelData->sStatus.usChannel);
					break;
				}
			}
			catch (ServNT::Error &e)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing channel event from %s\n %s")
					% channelData.source()
					% e;
			}
		}
	} while (!m_stopChannelProcessing);

	return 0;
}

#pragma unmanaged

//-----------------------------------------------------------------------------
// class EquipmentsInitializer
//-----------------------------------------------------------------------------
Interface::EquipmentsInitializer::EquipmentsInitializer(Equipments& equipments)
	: m_equipments(equipments)
{
}

Interface::EquipmentsInitializer::~EquipmentsInitializer()
{
	m_equipments.clear();
}


} }

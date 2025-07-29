//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventCallBacks.h"

namespace DevIO { namespace OPCUAClientIE {

Equipment::AllBlocList Equipment::m_allBlocList;
DevIOMutex Equipment::m_allBlocListMutex;

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if (m_actions.empty())
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction(event);
		if (result == Action::StillActive)
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd(result);
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	: id(aId)
	, m_connected(false)
	, m_nodeID(false)
	, m_reverseConnect(false)
	, m_getReverseConnectEndpoint(false)
	, m_certificateStore(Interface::global().certificateStore())
	, m_currentUser(Interface::global().currentUser())
	, m_read(Interface::global().read())
	, m_timer(0)
	, m_inactivityTimer(0)
	, m_queueSize(0)
	, m_equipmentIndex("")
	, m_identity(nullptr)
	, m_securityMode(MessageSecurityMode::None)
	, m_securityPolicy("None")
	, m_serverCertificate(Array::Empty<unsigned char>())
	, m_inactivityTimeout(Interface::global().inactivityTimeout())
{

}

Equipment::~Equipment()
{
	if (m_timer)
		delete m_timer;

	if (m_inactivityTimer)
		delete m_inactivityTimer;

	if (m_subscription.operator->() != nullptr)
		unSubscribe();

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}

	DevIOScopedLock sl(m_allBlocListMutex);
	m_allBlocList.erase(id);
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	if (!m_timer)
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if (m_timer)
	{
		delete m_timer;
		m_timer = 0;
	}
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push(action);

	if (m_actions.size() == 1)
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if (!m_timer || !event.isGeneratedBy(*m_timer)) return;

	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	Interface::global().parameters[Interface::ParamIeEqQueueSize].in((PCSTR)equipParameters.c_str()).getValue(m_queueSize);
	if (Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)equipParameters.c_str()).isSet())
		Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)equipParameters.c_str()).getValue(m_equipmentIndex);

	m_reverseConnect = Interface::global().parameters[Interface::ParamEqReverseConnect].in((PCSTR)equipParameters.c_str()).isSet();
	m_getReverseConnectEndpoint = Interface::global().parameters[Interface::ParamEqGetReverseConnectEndpoint].in((PCSTR)equipParameters.c_str()).isSet();
	if (m_getReverseConnectEndpoint && !m_reverseConnect) m_reverseConnect = true;

	m_certificateStore |= Interface::global().parameters[Interface::ParamEqCertStoreW].in((PCSTR)equipParameters.c_str()).isSet();	
	m_currentUser |= Interface::global().parameters[Interface::ParamEqCurrentUser].in((PCSTR)equipParameters.c_str()).isSet();
	m_read |= Interface::global().parameters[Interface::ParamIeEqRead].in((PCSTR)equipParameters.c_str()).isSet();
	
	// Obtenir l'option security policies
	Interface::global().parameters[Interface::ParamEqSecurityPolicy].in((PCSTR)equipParameters.c_str()).getValue(m_securityPolicy);

	// Obtenir l'option security mode
	std::string securityMode;
	Interface::global().parameters[Interface::ParamEqSecurityMode].in((PCSTR)equipParameters.c_str()).getValue(securityMode);
	setSecurityMode(securityMode);

	// Obtenir l'option server certificate
	std::string serverCertificate;
	Interface::global().parameters[Interface::ParamEqServerCertificate].in((PCSTR)equipParameters.c_str()).getValue(serverCertificate);
	if (!setServerCertificate(serverCertificate)) return false;

	m_nodeID = Interface::global().parameters[Interface::ParamIeEqNodeID].in((PCSTR)equipParameters.c_str()).isSet();
	if (!m_nodeID)
		m_nodeID = Interface::global().nodeID();
	if (!m_nodeID && id.equipmentAddress.find("ns=") == 0)
		m_nodeID = true;

	// Obtenir l'identité OPCUA UTILISATEUR/MOT DE PASSE (Initialise l'objet avec un nom d'utilisateur et un mot de passe.)
	std::string password = (PSZ)connectRequest->sEquipment[0].aucPassword;
	std::string user = (PSZ)connectRequest->sEquipment[0].aucUser;
	if (!user.empty())
	{
		try
		{
			if (!password.empty())
			{
				char c_pwd[256];
				DevIOKitUnscrambleText64(password.c_str(), c_pwd, 256);
				password = c_pwd;
			}	
			m_identity = gcnew UserIdentity(gcnew String(user.c_str()), gcnew String(password.c_str()));
			m_identity->GrantedRoleIds->Add(ObjectIds::WellKnownRole_AuthenticatedUser);
		}
		catch (ServNT::Error& ex)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): password unscramble Error -> %s")
				% id
				% ex;
			return false;
		}

		return true;
	}
	
	// Obtenir l'identité OPCUA Anonyme (Initialise l'objet en tant qu'utilisateur anonyme.)
	m_identity = gcnew UserIdentity();
	m_identity->GrantedRoleIds->Add(ObjectIds::WellKnownRole_Anonymous);
	return true;
}

ULONG Equipment::queueSize() const
{
	return ((m_queueSize == 0) ? Interface::global().queueSize() : m_queueSize);
}

void Equipment::startNextAction()
{
	while (!m_actions.empty())
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if (result == Action::StillActive)
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd(result);
		}
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::unsollicitedDisconnect()
{
	if (m_connected)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): unsollicited disconnection \n") % id;

		USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_DISCONNECTION,
			"",
			"",
			(PSZ)id.equipmentAddress.c_str(),
			(PSZ)id.equipmentCallAddress.c_str());

		if (unsollicitedCallResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
				% id
				% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
		}

		setConnected(false);
	}
}

void Equipment::setSecurityMode(const std::string& securityMode)
{
	if (strcmp(securityMode.c_str(), "None_1") == 0)
	{
		m_securityMode = MessageSecurityMode::None;
		return;
	}

	if (strcmp(securityMode.c_str(), "Sign_2") == 0)
	{
		m_securityMode = MessageSecurityMode::Sign;
		return;
	}

	if (strcmp(securityMode.c_str(), "SignAndEncrypt_3") == 0)
	{
		m_securityMode = MessageSecurityMode::SignAndEncrypt;
		return;
	}
}

bool Equipment::setServerCertificate(const std::string& cnOrFileName)
{
	if (m_securityMode == MessageSecurityMode::None)
		return true;

	if (cnOrFileName.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): certificate CN/File name not found")
			% id;
		return false;
	}

	try
	{
		X509Certificate2^ certificate = nullptr;
		if (m_certificateStore)
		{
			StoreLocation storeLocation = m_currentUser ? StoreLocation::CurrentUser : StoreLocation::LocalMachine;
			X509Store^ store = gcnew X509Store(StoreName::My, storeLocation);
			store->Open(OpenFlags::ReadOnly);
			auto certificateCollection = gcnew X509Certificate2Collection(store->Certificates);
			if (certificateCollection->Count == 0)
			{
				store->Close();
				return false;
			}

			String^ subjectName = gcnew String(cnOrFileName.c_str());
			auto certificateCollectionFind = gcnew X509Certificate2Collection(store->Certificates->Find(X509FindType::FindBySubjectName, subjectName, false));
			if (certificateCollectionFind->Count == 1)
				certificate = gcnew X509Certificate2(certificateCollectionFind[0]);
			else if(certificateCollectionFind->Count > 1)
			{
				// Retrouvez tous les certificats actuellement valides.
				auto certificateCollectionFindByTimeValid = gcnew X509Certificate2Collection(certificateCollectionFind->Find(X509FindType::FindByTimeValid, DateTime::Now, false));
				if (certificateCollectionFindByTimeValid->Count >= 1)
					certificate = gcnew X509Certificate2(certificateCollectionFindByTimeValid[0]);
			}
		}
		else
		{
			if (Interface::global().certStorePath().empty())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): error on loading server certificate, certificate store path not found")
					% id;
				return false;
			}

			std::string path = Interface::global().certStorePath() + "\\" + cnOrFileName + ".der";
			String^ serverCertificatePath = gcnew String(path.c_str());
			if (path.find('%') == 0) serverCertificatePath = Utils::ReplaceSpecialFolderNames(gcnew String(path.c_str()));

			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): Loading server certificate %s")
				% id
				% msclr::interop::marshal_as<std::string>(serverCertificatePath);

			certificate = gcnew X509Certificate2(serverCertificatePath);
		}
		
		if (certificate != nullptr)
			m_serverCertificate = certificate->GetRawCertData();
	}
	catch (Exception^ ex)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): exception on loading server certificate(%s)")
			% id
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString());	
		return false;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): exception on loading server certificate!!")
			% id;
		return false;
	}

	return true;
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipment(id, event));
}

void Equipment::processEvent(const EventTimerEquipmentInactivity& event)
{
	if (!m_inactivityTimer || !event.isGeneratedBy(*m_inactivityTimer)) return;
	try
	{
		if (m_subscription.operator->() != nullptr)
		{
			// Ajoute de l'abonnement à la session
			session()->AddSubscription(m_subscription);
			// Créer l'abonnement côté serveur
			if (!m_subscription->Created)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Adds subscription to the session") % id;
				m_subscription->Create();
			}	

			for (auto ii = m_monitoredItemsClientHandle->GetEnumerator(); ii.MoveNext();)
				m_subscription->AddItem(ii.Current.Value);
		}
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Adds subscription to the session failed(%s)")
			% id
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return;
	}

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent& event)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipmentInactivity(id, event));
}

void Equipment::startInactivityTimer()
{
	if (m_inactivityTimeout != 0)
	{
		if (!m_inactivityTimer)
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if (m_inactivityTimer)
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}
}

void Equipment::processEvent(EventOnDataChangeCallback & evnt)
{
	startInactivityTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Processing EventOnDataChangeCallback(%s/%s)")
		% id
		% evnt.item().dataAddress
		% evnt.item().hHandle;

	unsollicitedRead(evnt);
}

void Equipment::processEvent(EventOnReverseConnectCallback & evnt)
{
	processEventForEquipment(evnt, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::unsollicitedRead(EventOnDataChangeCallback & evnt)
{
	try
	{
		int usCmp = 0;
		BlocPtr bloc;
		{
			DevIOScopedLock sl(m_allBlocListMutex);
			bloc = m_allBlocList[id][evnt.item().blocNo];
		}

		BlocDescPtr blocDesc;
		if (bloc.get() == 0)
		{
			DevIOScopedLock sl(m_blocListMutex);
			blocDesc = m_blocList[evnt.item().blocNo];
		}

		if (bloc.get() == 0 && blocDesc.get() != 0)
		{
			bloc.reset(new Bloc);
			bloc->request.reset(reinterpret_cast<PDEVIO_SRV_READ>(new char[sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT) + blocDesc->additionalLength]));
			memset(bloc->request.get(), 0, sizeof(DEVIO_SRV_READ)); // header only
			bloc->currentAdditionalLength = 0;
			bloc->blocDesc = blocDesc;

			ReadRequestPtr pSrvRead = bloc->request;
			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = evnt.item().hEquipmentHandle;
			pSrvRead->hBlocHandle = evnt.item().hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), evnt.item().equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), evnt.item().equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), evnt.item().blocAddress.c_str());

			DevIOScopedLock sl(m_allBlocListMutex);
			m_allBlocList[id][evnt.item().blocNo] = bloc;

		}

		if (bloc.get() == 0)
		{
			ULONG usLen = 0;
			ULONG usPvDataPos = 0;
		
			if (evnt.item().type == DEVIO_DATA_ARRAY || evnt.item().type == DEVIO_DATA_STRING)
			{
				if (evnt.item().sValue.sBuffer.usLength != 0 && evnt.item().sValue.sBuffer.usLength <= evnt.item().sValue.sBuffer.usLengthMax)
				{
					usLen = sizeof(DEVIO_SRV_READ) + evnt.item().sValue.sBuffer.usLengthMax;
					usPvDataPos = sizeof(DEVIO_SRV_READ);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UnsollicitedRead: Size Error !!");
					return;
				}

			}
			else
				usLen = sizeof(DEVIO_SRV_READ);
			
			DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead;
			pSrvRead.reset((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
			memset(pSrvRead.get(), 0, usLen);

			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = evnt.item().hEquipmentHandle;
			pSrvRead->hBlocHandle = evnt.item().hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			pSrvRead->usNumberOfData = 1;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), evnt.item().equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), evnt.item().equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), evnt.item().blocAddress.c_str());

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			usPvDataPos = 0;
			if (setObjectValue(object, evnt, (PCHAR)(pSrvRead.get() + 1), usPvDataPos))
			{
				pSrvRead->sHeader.sTimeResponse = DevIOTime::now();

				DevIOReqSendL((char*)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
			}

			return;
		}

		DEVIO_SRV_READ& request = *bloc->request;
		DataPresence::iterator already = bloc->presence.find(evnt.item().index);
		if (already != bloc->presence.end())
		{
			while (!readBloc(bloc))
			{
				DevIOScopedLock sl(m_blocListMutex);
				blocDesc = m_blocList[evnt.item().blocNo];
				if (blocDesc.get() == 0)
					break;
			}
		}

		usCmp = request.usNumberOfData;
		DEVIO_SRV_OBJECT& object = request.sObject[usCmp];

		bool first = true;
		while (blocDesc.get() == 0)
		{
			blocDesc = bloc->blocDesc.lock();
			if (blocDesc.get() == 0 && first)
			{
				DevIOScopedLock sl(m_blocListMutex);
				bloc->blocDesc = m_blocList[evnt.item().blocNo];
				first = false;
			}
			else if (!first)
				break;
		}

		if (blocDesc.get() != 0 && setObjectValue(object, evnt, (PCHAR)&request.sObject[blocDesc->numberOfData], bloc->currentAdditionalLength))
		{
			bloc->presence.insert(evnt.item().index);
			request.usNumberOfData += 1;
		}
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UnsollicitedRead: Erreur !!");
	}
}

bool Equipment::setObjectValue(DEVIO_SRV_OBJECT& object, EventOnDataChangeCallback & evnt, PCHAR requestTail, ULONG& currentAdditionalLength)
{
	USHORT devioTypeIO = DEVIO_INPUT_OUTPUT;
	memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
	strcpy(reinterpret_cast<char*>(object.aucAddress), evnt.item().dataAddress.c_str());
	object.usType = evnt.item().type;
	object.usTypeIO = devioTypeIO;
	object.sTime = evnt.item().time;
	object.usState = evnt.item().usState;
	object.hHandle = evnt.item().hHandle;

	if (object.usType == DEVIO_DATA_ARRAY)
	{
		USHORT typeObject = evnt.item().sValue.sBuffer.usObjectType;

		switch (typeObject)
		{
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
			case DEVIO_DATA_USHORT:
			case DEVIO_DATA_SHORT:
			case DEVIO_DATA_UINT:
			case DEVIO_DATA_BOOL:
			case DEVIO_DATA_INT:
			case DEVIO_DATA_ULONG:
			case DEVIO_DATA_LONG:
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
				evnt.setPvData(object, requestTail + currentAdditionalLength);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				break;
		}
	}
	else if (object.usType == DEVIO_DATA_STRING)
	{
		USHORT typeObject = evnt.item().sValue.sBuffer.usObjectType;
		switch (typeObject)
		{
			case DEVIO_DATA_USHORT:
				evnt.setPvData(object, requestTail + currentAdditionalLength);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				break;
		}
	}
	else
	{
		object.sValue = evnt.item().sValue;
	}

	return true;
}

bool Equipment::readBloc(BlocPtr bloc)
{
	BlocDescPtr blocDesc = bloc->blocDesc.lock();
	if (blocDesc.get() == 0)
		return false;

	DEVIO_SRV_READ& request = *bloc->request;
	ULONG ulLength0 = sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulLength = sizeof(DEVIO_SRV_READ) + (request.usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	memmove((PCHAR)(&request) + ulLength, (PCHAR)(&request) + ulLength0, bloc->currentAdditionalLength);
	ulLength += bloc->currentAdditionalLength;

	request.sHeader.sTimeResponse = DevIOTime::now();

	DevIOReqSendL((char*)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		&request,
		ulLength,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &request);

	request.usNumberOfData = 0;
	bloc->currentAdditionalLength = 0;
	bloc->presence.clear();

	return true;
}
size_t Equipment::registerBloc(PDEVIO_SRV_READ readRequest)
{
	BlocDescPtr bloc(new BlocDesc);
	bloc->numberOfData = readRequest->usNumberOfData;
	bloc->additionalLength = 0;
	for (USHORT usCmp = 0; usCmp < readRequest->usNumberOfData; ++usCmp)
	{
		if (readRequest->sObject[usCmp].usType == DEVIO_DATA_STRING || readRequest->sObject[usCmp].usType == DEVIO_DATA_ARRAY)
			bloc->additionalLength += readRequest->sObject[usCmp].sValue.sBuffer.usLengthMax;
	}

	DevIOScopedLock sl(m_blocListMutex);

	size_t blocNo = m_blocList.size();
	m_blocList.push_back(bloc);

	return blocNo;
}
void Equipment::getAllBlocList(AllBlocList& allBlocList)
{
	DevIOScopedLock sl(m_allBlocListMutex);
	std::swap(m_allBlocList, allBlocList);
}

template<typename T, typename T2 = T>
USHORT convertToDevioValue(DevIO::kit::Value& lhs, Variant^ variant, USHORT usObjectType, USHORT usLengthMax)
{
	if (variant->TypeInfo->ValueRank == -1)
	{
		T2 v = (T2)variant->Value;
		return lhs << (T)v;
	}
	else if (variant->TypeInfo->ValueRank == 1)
	{
		lhs.value().sBuffer.usObjectType = usObjectType;
		lhs.value().sBuffer.usLength = 0;
		lhs.value().sBuffer.usLengthMax = usLengthMax;
		array<T2>^ v = (array<T2>^)variant->Value;
		std::vector<T> vec;
		vec.reserve(v->Length);
		for each (auto i in v) vec.push_back((T)i);
		return lhs << vec;
	}
	return DEVIO_NO_OK;
}

USHORT Equipment::opcVariantToDevio(USHORT usDevIOObjectType, USHORT usObjectType, USHORT usLengthMax, Variant ^variant, _DEVIO_VALUE& sValue)
{
	USHORT usState = DEVIO_NO_OK;
	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(usDevIOObjectType), sValue);

	switch (variant->TypeInfo->BuiltInType)
	{
	case BuiltInType::Null:
		return usState;
	case BuiltInType::Boolean:
		usState = convertToDevioValue<bool>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::SByte:
		usState = convertToDevioValue<CHAR>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Byte:	
		usState = convertToDevioValue<BYTE>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Int16:
		usState = convertToDevioValue<SHORT>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::UInt16:
		usState = convertToDevioValue<USHORT>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Int32:
		usState = convertToDevioValue<INT>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::UInt32:
		usState = convertToDevioValue<UINT>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Int64:
		usState = convertToDevioValue<LONG64>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::UInt64:
		usState =convertToDevioValue<ULONG64>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Float:
		usState = convertToDevioValue<float>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::Double:
		usState = convertToDevioValue<double>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::StatusCode:
		usState = convertToDevioValue<ULONG, StatusCode>(devioValue, variant, usObjectType, usLengthMax);
		break;
	case BuiltInType::ByteString:
		if (variant->TypeInfo->ValueRank == -1)
		{
			devioValue.value().sBuffer.usObjectType = usObjectType;
			devioValue.value().sBuffer.usLength = 0;
			devioValue.value().sBuffer.usLengthMax = usLengthMax;
			array<BYTE>^ v = (array<BYTE>^)variant->Value;
			std::vector<BYTE> vec;
			vec.reserve(v->Length);
			for each (auto i in v) vec.push_back((BYTE)i);
			usState = devioValue << vec;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n OpcVariantToDevio(OPC Value to Devio Value) : Type not supported (%s)\n")
				% msclr::interop::marshal_as<std::string>(variant->TypeInfo->ToString());
		}
		break;
	case BuiltInType::String:
	case BuiltInType::DateTime:
	case BuiltInType::Guid:
	case BuiltInType::NodeId:
	case BuiltInType::ExpandedNodeId:
	case BuiltInType::QualifiedName:
	case BuiltInType::LocalizedText:
	{
		if (variant->TypeInfo->ValueRank == -1)
		{
			String ^value = variant->ToString();
			std::string string_value = msclr::interop::marshal_as<std::string>(value);
			devioValue.value().sBuffer.usObjectType = usObjectType;
			devioValue.value().sBuffer.usLength = 0;
			devioValue.value().sBuffer.usLengthMax = usLengthMax;
			usState = devioValue << string_value;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n OpcVariantToDevio(OPC Value to Devio Value) : Type not supported (%s)\n")
				% msclr::interop::marshal_as<std::string>(variant->TypeInfo->ToString());
		}
		break;
	}
	case BuiltInType::XmlElement:
	case BuiltInType::Enumeration:
	case BuiltInType::Number:
	case BuiltInType::Integer:
	case BuiltInType::UInteger:
	case BuiltInType::DiagnosticInfo:
	case BuiltInType::Variant:
	case BuiltInType::DataValue:
	case BuiltInType::ExtensionObject:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n OpcVariantToDevio(OPC Value to Devio Value) : Type not supported (%s)\n")
			% msclr::interop::marshal_as<std::string>(variant->TypeInfo->ToString());
		break;
	}

return usState;
}

void Equipment::opcStatusCodeToDevio(USHORT& usState, StatusCode statusCode)
{
	usState = DEVIO_NO_OK;
	if (StatusCode::IsBad(statusCode))
		usState = DEVIO_NO_OK;
	else if (StatusCode::IsGood(statusCode))
		usState = DEVIO_OK;	
	else if (StatusCode::IsUncertain(statusCode))
		usState = DEVIO_ILLEGAL;
}

void Equipment::unSubscribe()
{
	if (m_subscription.operator->() != nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): unSubscribe all data\n") % id;
		try
		{
			for (auto ii = m_monitoredItemsClientHandle->GetEnumerator(); ii.MoveNext();)
				m_subscription->RemoveItem(ii.Current.Value);
			m_subscription->ApplyChanges();
			m_monitoredItemsClientHandle->Clear();
			m_subscription->Delete(false); // silent = false.
		}
		catch (Exception ^e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Error: unSubscribe(%s)")
				% msclr::interop::marshal_as<std::string>(e->ToString());
			return;
		}
		finally
		{
			try
			{
				session()->RemoveSubscription(m_subscription);
			}
			catch (ServiceResultException ^)
			{
				session()->RemoveSubscription(m_subscription);
			}
		}

		delete m_subscription;
		m_subscription = nullptr;
	}
}

void Equipment::callback(Object ^o, SubscribeEventArgs ^ea)
{
	try
	{
		itemInfo item;
		item.dataAddress = msclr::interop::marshal_as<std::string>(ea->getItemAddress());
		item.type = ea->getItemType();
		item.usObjectType = ea->getObjectType();
		item.usLengthMax = ea->getLengthMax();
		
		if (ea->getItemType() == DEVIO_DATA_ARRAY || ea->getItemType() == DEVIO_DATA_STRING) {
			item.arrayMemory.reset(new BYTE[item.usLengthMax]);
			item.sValue.sBuffer.pvData = item.arrayMemory.get();
			memset(item.sValue.sBuffer.pvData, 0, item.usLengthMax);
		}

		opcVariantToDevio(item.type, item.usObjectType, item.usLengthMax, ea->getItemValue()->WrappedValue, item.sValue);
		opcStatusCodeToDevio(item.usState, ea->getStatusCode());
		item.equipmentAddress = msclr::interop::marshal_as<std::string>(ea->getEquipmentAddress());
		item.equipmentCallAddress = msclr::interop::marshal_as<std::string>(ea->getEquipmentCallAddress());
		item.blocAddress = msclr::interop::marshal_as<std::string>(ea->getBlocAddress());
		item.blocNo = ea->getBlocNo();
		item.index = ea->getIndex();
		item.hHandle = ea->getHandle();
		item.hEquipmentHandle = ea->getEquipmentHandle();
		item.hBlocHandle = ea->getBlocHandle();
		item.time = ea->getItemTime();

		Interface::global().queueDelayedWrite(Event::Ptr(new EventOnDataChangeCallback(item)));
	}
	catch (...)
	{
	}
}

}}

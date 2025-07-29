//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning (disable: 4275)

#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <iostream>
#include <direct.h>
#include <future>

#include <DevIO.h>
#include "SvcMqtt.h"

#include "DevIOKitScrambleText.h"

namespace DevIO { namespace SvcMqtt {
extern "C" {
	__declspec(dllexport) void StartingFct(USHORT usVersion, USHORT usRevision, PCHAR pchPackNumber, PCHAR pszRepBin, PCHAR pszLineArgv, PCHAR pszArguments, PCHAR pszRepBase, USHORT usInitialisationType);
	__declspec(dllexport) void StartedFct(USHORT usErreur, ULONG ulTime);
	__declspec(dllexport) void ClosingFct();
	__declspec(dllexport) void ClosedFct();
	__declspec(dllexport) void EventFct(_PDEVIO_EVENT psEvent, BOOL bDetails);
}

SvcMqtt * SvcMqtt::psvcMqtt = 0;
boost::shared_ptr<SvcMqtt> p_svcMqtt;

const std::set<std::string> functionTypes = { "starting", "started", "closing", "closed", "event" };

typedef std::map<std::string, SvcMqtt::FieldDesc> DataToFieldMap;
const DataToFieldMap dataToFieldMap = {
	{ "ServerName",{ 1, json_spirit::str_type, true } },
};

SvcMqtt::SvcMqtt()
	: m_logFile(0)
	, m_logFileCount(0)
	, m_logBufferSize(0x100000)
	, m_logBufferFlush(false)
	, m_keepaliveInterval(30)
	, m_connectTimeout(30)
{
	time(&m_logTime);
}

void SvcMqtt::logMessage(const std::string& message)
{
	std::ostringstream msg;
	msg << currentDate() << " "
		<< message;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		if (m_logFile != 0) fclose(m_logFile);
		std::ostringstream oss;
		oss << m_logDirectory << "\\DevIOSvcMqtt_" << m_logTime << "_" << m_logFileCount << ".log";

		m_logFileCount += 1;
		m_logMessageCount = 0;
		if (m_logFile != 0) fclose(m_logFile);

		m_logFile = fopen(oss.str().c_str(), "w");
		if (m_logBuffer.get() == 0)
			m_logBuffer.reset(new char[m_logBufferSize]);
		setvbuf(m_logFile, m_logBuffer.get(), _IOFBF, m_logBufferSize);
	}

	if (m_logFile != 0)
	{
		fprintf(m_logFile, "%s\n", msg.str().c_str());
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;
	}
}

bool SvcMqtt::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);
	try
	{
		std::string logBufferFlush = pt.get("DevIOSvcMqtt.<xmlattr>.logFlush", "false");
		if (_stricmp(logBufferFlush.c_str(), "true") == 0)
			m_logBufferFlush = true;

		m_hostName = pt.get("DevIOSvcMqtt.<xmlattr>.hostname", "");
		if (m_hostName.empty())
			return false;

		boost::regex numeric("[0-9]+");
		std::string port = pt.get("DevIOSvcMqtt.<xmlattr>.port", "");
		if (port != "" && boost::regex_match(port, numeric))
			m_port = atoi(port.c_str());
		else if (port != "")
			return false;


		m_clientId = pt.get("DevIOSvcMqtt.<xmlattr>.clientId", "");
		if (m_clientId.empty())
			return false;

		std::string websockets = pt.get("DevIOSvcMqtt.<xmlattr>.websockets", "");
		if (websockets != "")
			m_websocket = websockets == "true" || websockets == "1";

		m_user = pt.get("DevIOSvcMqtt.<xmlattr>.user", "");
		m_pwd = pt.get("DevIOSvcMqtt.<xmlattr>.password", "");
		m_endpoint = pt.get("DevIOSvcMqtt.<xmlattr>.endpoint", "");
		m_certStore = pt.get("DevIOSvcMqtt.<xmlattr>.certStore", "");
		m_caCertificate = pt.get("DevIOSvcMqtt.<xmlattr>.caCertificate", "");
		m_clientCertificate = pt.get("DevIOSvcMqtt.<xmlattr>.clientCertificate", "");
		m_clientPrivateKey = pt.get("DevIOSvcMqtt.<xmlattr>.clientPrivateKey", "");
		m_clientPrivateKeyPassword = pt.get("DevIOMqttServer.<xmlattr>.clientPrivateKeyPassword", "");

		std::string cleanSession = pt.get("DevIOSvcMqtt.<xmlattr>.cleanSession", "false");
		if (cleanSession == "")
			return false;

		if (_stricmp(cleanSession.c_str(), "true") == 0)
			m_cleanSession = true;
		else if (_stricmp(cleanSession.c_str(), "false") == 0)
			m_cleanSession = false;

		std::string ack = pt.get("DevIOSvcMqtt.<xmlattr>.ack", "false");
		if (ack == "")
			return false;

		if (_stricmp(ack.c_str(), "true") == 0)
			m_ack = true;
		else if (_stricmp(ack.c_str(), "false") == 0)
			m_ack = false;

		std::string minInterval = pt.get("DevIOSvcMqtt.<xmlattr>.minInterval", "60");
		if (minInterval != "" && boost::regex_match(minInterval, numeric))
			m_minInterval = atoi(minInterval.c_str());
		else
			return false;

		std::string maxInterval = pt.get("DevIOSvcMqtt.<xmlattr>.maxInterval", "60");
		if (maxInterval != "" && boost::regex_match(maxInterval, numeric))
			m_maxInterval = atoi(maxInterval.c_str());
		else
			return false;

		std::string keepaliveInterval = pt.get("DevIOSvcMqtt.<xmlattr>.keepaliveInterval", "30");
		if (keepaliveInterval != "" && boost::regex_match(keepaliveInterval, numeric))
			m_keepaliveInterval = atoi(keepaliveInterval.c_str());
		else
			return false;

		std::string connectTimeout = pt.get("DevIOSvcMqtt.<xmlattr>.connectTimeout", "30");
		if (connectTimeout != "" && boost::regex_match(connectTimeout, numeric))
			m_connectTimeout = atoi(connectTimeout.c_str());
		else
			return false;

		try
		{
			for (boost::property_tree::ptree::value_type const& m : pt.get_child("DevIOSvcMqtt"))
			{
				if (m.first == "Function")
				{
					FunctionConfig config;
					if (!parseFunction(config, m.second))
						return false;
					m_functionConfig[config.type] = config;
				}
			}
		}
		catch (std::exception const&)
		{
			return false;
		}
	}
	catch (std::exception const& exc)
	{
		logMessage(exc.what());
		return false;
	}

	return true;
}

bool SvcMqtt::parseFunction(FunctionConfig &function, const boost::property_tree::ptree& m)
{
	try
	{
		std::string type = m.get("<xmlattr>.type", "");
		if (type.empty() || functionTypes.find(type) == functionTypes.end())
		{
			logMessage((boost::format("parseFunction : function type <%s> not found or invalid") % type).str());
			return false;
		}
			
		function.type = type;

		//Publish topic
		std::string publishTopic = m.get("<xmlattr>.publishTopic", "");
		if (publishTopic.empty())
			return false;

		if (publishTopic.find('$') != std::string::npos)
			replace(publishTopic);

		function.publishTopic = publishTopic;

		//Qos
		boost::regex numeric("[0-2]");
		std::string qos = m.get("<xmlattr>.qos", "1");
		if (qos == "" || !boost::regex_match(qos, numeric))
			return false;
		int iQos = atoi(qos.c_str());
		function.qos = iQos;
	}
	catch (std::exception const& exc)
	{
		logMessage(exc.what());
		return false;
	}

	return true;
}

void SvcMqtt::initMQTTAsync(const std::string& pathBin, const std::string& pathBase)
{
	std::string::size_type pos;
	while ((pos = m_certStore.find("%PATH_BIN%")) != std::string::npos)
	{
		m_certStore.replace(pos, 10, pathBin);
	}
	while ((pos = m_certStore.find("%PATH_BASE%")) != std::string::npos)
	{
		m_certStore.replace(pos, 11, pathBase);
	}

	if (m_certStore.empty())
		m_certStore = pathBin;

	if (!m_clientCertificate.empty())
	{
		m_pathClientCertFile = m_certStore;
		m_pathClientCertFile += "\\" + m_clientCertificate;

		struct stat s;
		int rc = stat(m_pathClientCertFile.c_str(), &s);
		if (rc != 0)
			m_pathClientCertFile += ".pem";
	}

	if (!m_clientPrivateKey.empty())
	{
		m_pathClientPrivateKeyFile = m_certStore;
		m_pathClientPrivateKeyFile += "\\" + m_clientPrivateKey;

		struct stat s;
		int rc = stat(m_pathClientPrivateKeyFile.c_str(), &s);
		if (rc != 0)
			m_pathClientPrivateKeyFile += ".pem";
	}

	std::ostringstream oss;
	if (!m_caCertificate.empty())
	{
		m_pathCACertFile = m_certStore;
		m_pathCACertFile += "\\" + m_caCertificate;

		struct stat s;
		int rc = stat(m_pathCACertFile.c_str(), &s);
		if (rc != 0)
			m_pathCACertFile += ".pem";
	}

	if (!m_websocket && !m_pathCACertFile.empty())
		oss << URI_SSL;
	else if (!m_websocket)
		oss << URI_TCP;
	else if (!m_pathCACertFile.empty())
		oss << URI_WSS;
	else
		oss << URI_WS;

	oss << m_hostName << ":";
	oss << m_port;

	if (!m_endpoint.empty())
	{
		if (m_endpoint.find('/') != 0)
			oss << "/";
		oss << m_endpoint;
	}
	m_hostName = oss.str();

	m_mqttClient = new mqtt::async_client(m_hostName, m_clientId);
}

bool SvcMqtt::connectMQTTAsync()
{
	try
	{
		m_connOptsPtr = std::make_shared<mqtt::connect_options>();
		// activer ou désactiver clean session
		// définit si le serveur doit mémoriser l'état du client via les reconnexions.
		m_connOptsPtr->set_clean_session(m_cleanSession);

		// Activer ou désactiver les reconnexions automatiques
		m_connOptsPtr->set_automatic_reconnect(m_minInterval, m_maxInterval);

		//Activer ou désactiver l'ack automatique
		m_connOptsPtr->set_automatic_ack(m_ack);

		if (m_keepaliveInterval != 0)
			m_connOptsPtr->set_keep_alive_interval(m_keepaliveInterval);

		if (!m_user.empty())
			m_connOptsPtr->set_user_name(m_user);

		if (!m_pwd.empty())
			m_connOptsPtr->set_password(m_pwd);

		if (!m_pathCACertFile.empty())
		{
			mqtt::ssl_options sslopts;
			sslopts.set_trust_store(m_pathCACertFile);

			if (!m_pathClientCertFile.empty())
				sslopts.set_key_store(m_pathClientCertFile);

			if (!m_pathClientPrivateKeyFile.empty())
				sslopts.set_private_key(m_pathClientPrivateKeyFile);

			if (!m_clientPrivateKeyPassword.empty())
			{
				char pwd[256];
				if (DevIOKitUnscrambleText64(m_clientPrivateKeyPassword.c_str(), pwd, 256) == DEVIO_OK)
				{
					std::string privateKeyPassword = pwd;
					sslopts.set_private_key_password(privateKeyPassword);
				}
			}

			m_connOptsPtr->set_ssl(sslopts);
		}

		m_connOptsPtr->set_connect_timeout(m_connectTimeout);
		m_cb = std::make_shared<MqttCallback>();
		m_mqttClient->set_callback(*m_cb);
		m_mqttClient->connect(*m_connOptsPtr, nullptr, *m_cb);

		while (!m_cb->connected())
		{
			if (m_cb->connectionFailure())
				return false;
		}
	}
	catch (const mqtt::exception& exc)
	{
		logMessage((boost::format("connectMQTTAsync : %s") % exc.what()).str());
		return false;
	}
	catch (ServNT::Error&)
	{
		return false;
	}

	return true;
}

void SvcMqtt::publish(const std::string& message, const std::string& type)
{
	FunctionConfig& function = functionConfig(type);
	if (function.type != type)
		return;

	std::string topic = function.publishTopic;
	try
	{
		mqtt::message_ptr pubmsg = mqtt::make_message(topic, message.data(), message.size());
		pubmsg->set_qos(function.qos);

		m_cbPubListener.reset(new delivery_listener());
		mqtt::token_ptr pub = m_mqttClient->publish(pubmsg, nullptr, *m_cbPubListener);

		while ((type == "closed") && !pub->is_complete())
		{
			if (m_cbPubListener->deliveryFailure())
				return;
		}
	}
	catch (const mqtt::exception& exc)
	{
		logMessage((boost::format("publish : function type %s -> %s") % type %exc.what()).str());
		return;
	}
}
bool SvcMqtt::init(const std::string& pathBin, const std::string& pathBase)
{
	psvcMqtt = this;

	try
	{
		m_logDirectory = pathBin + "..\\log";
		time(&m_logTime);

		std::string pathConfigFile = pathBase + "DevIOSvcMqtt.xml";

		struct stat fs;
		if (stat(pathConfigFile.c_str(), &fs) != 0)
			pathConfigFile = pathBin + "DevIOSvcMqtt.xml";
		if (!parseConfigFile(pathConfigFile))
			return false;

		initMQTTAsync(pathBin, pathBase);
		if (!connectMQTTAsync())
			return false;
	}
	catch (std::exception const& exc)
	{
		logMessage((boost::format("init : %s") %exc.what()).str());
		return false;
	}

	return true;
}

void SvcMqtt::closingSvcMqtt()
{
	m_mqttClient->disconnect();

	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}
}

void SvcMqtt::replace(std::string& strToReplace)
{
	for (auto di : dataToFieldMap)
	{
		std::string::size_type pos;
		if ((pos = strToReplace.find("$" + di.first)) != std::string::npos)
			replaceAll(strToReplace, "$" + di.first, getValue(di.second.id).get_str());
	}
}

void SvcMqtt::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}

json_spirit::mValue SvcMqtt::getValue(int position)
{
	json_spirit::mValue val;
	switch (position)
	{
		case 1: // ServerName
			val = getServerName();
			break;
		default:
			break;
	}

	return val;
}

std::string SvcMqtt::getServerName()
{
	std::string serverName;
	ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
	std::auto_ptr<wchar_t> buffer(new wchar_t[ulLength]);
	if (GetComputerName(buffer.get(), &ulLength) != 0)
	{
		std::wstring ws(buffer.get());
		std::string str(ws.begin(), ws.end());
		serverName = str;
	}
	else
		return "";

	return serverName;
}

std::string SvcMqtt::currentDate()
{
	SYSTEMTIME systime;
	::GetSystemTime(&systime);

	std::ostringstream now;
	now << std::setw(2) << std::setfill('0') << systime.wDay << "-"
		<< std::setw(2) << std::setfill('0') << systime.wMonth << "-"
		<< std::setw(4) << std::setfill('0') << systime.wYear << "T"
		<< std::setw(2) << std::setfill('0') << systime.wHour << ":"
		<< std::setw(2) << std::setfill('0') << systime.wMinute << ":"
		<< std::setw(2) << std::setfill('0') << systime.wSecond << "."
		<< std::setw(3) << std::setfill('0') << systime.wMilliseconds << "Z";

	return now.str();
}

VOID DevioTime2Text(time_t ulTime, PSZ pszHoro)
{
	//ISO : AAAA-mm-qqThh:mi:ss.msZ 
	struct tm*  pstTime;

	// Lire la date et l'heure.
	pstTime = localtime(&ulTime);

	if (pstTime)
	{
		// Formater.
		sprintf(pszHoro,
			"%02d-%02d-%04dT%02d:%02d:%02d",
			pstTime->tm_mday,
			pstTime->tm_mon + 1,
			pstTime->tm_year + 1900,
			pstTime->tm_hour,
			pstTime->tm_min,
			pstTime->tm_sec);
	}
	else
	{
		// Retourner une chaîne vide.
		strcpy(pszHoro, "");
	}
}

CHAR pszValeur2Text2[MAX_TEXTE_VALEUR2TEXTE + 1];
bool DevIOValue2mValue(enum e_DEVIO_Objects usObjectType, _DEVIO_VALUE sValue, json_spirit::mValue& value)
{
	CHAR pszValeurArray[MAX_TEXTE_VALEURARRAY + 1];
	USHORT usCmp, usNbValue;
	// raz chaine ;
	pszValeur2Text2[0] = 0;

	if (usObjectType != DEVIO_UNSIGNIFIANT)
	{
		if (usObjectType & DEVIO_DATA_TYPE_2_DOUBLE)
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			value = sValue.d;
			
		}
		else
		{
			switch (usObjectType)
			{
				case DEVIO_BOARD:
				case DEVIO_CHANNEL:
				case DEVIO_EQUIPMENT_INTERFACE:
				case DEVIO_EQUIPMENT:
				case DEVIO_BLOC:
					value = sValue.us;
					break;
				case DEVIO_DATA_BOOL:
					value = sValue.b;
					break;
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
					value = sValue.i;
					break;
				case DEVIO_DATA_FLOAT:
					value = sValue.f;
					break;
				case DEVIO_DATA_DOUBLE:
					value = sValue.d;
					break;
				case DEVIO_DATA_STRUCTURE:
					for (usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					{
						if ((strlen(pszValeur2Text2) + sizeof(pszValeurArray)) >= MAX_TEXTE_VALEUR2TEXTE)
							break;

						// encore de la place...creer l'affichage de la valeur de cet octet
						sprintf(pszValeurArray, "%02x",
							((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
						// ajouter la valeur
						strcat(pszValeur2Text2, pszValeurArray);
					}
					value = std::string(pszValeur2Text2);
					break;
				case DEVIO_DATA_ARRAY:
				case DEVIO_DATA_STRING:
				case DEVIO_DATA_COUNTER:
				case DEVIO_DATA_CHRONOMETER:
					// nombre de valeurs dans le buffer : les chrono et compteurs sont vus comme des tableaux
					usNbValue = DevIONumberOfValueInBuffer(&sValue);
					for (usCmp = 0; usCmp < usNbValue; usCmp++)
					{
						if ((strlen(pszValeur2Text2) + sizeof(pszValeurArray)) < MAX_TEXTE_VALEUR2TEXTE)
						{
							// encore de la place...creer l'affichage de l avaleur de cet octet
							sprintf(pszValeurArray, "%s",
								DevIOTxtValueInBuffer(&sValue, usCmp));

							// ajouter la valeur
							strcat(pszValeur2Text2, pszValeurArray);
						}
					}
					value = std::string(pszValeur2Text2);
					break;
				case DEVIO_DATA_PHYSICAL:
					value = sValue.d;
					break;
				case DEVIO_DATA_LOGICAL:
				case DEVIO_DATA_ALARM:
				case DEVIO_OBJECTS_LOGICAL:
					value = sValue.b;
					break;
				case DEVIO_OBJECTS_ARRAY:
					return DevIOValue2mValue(DEVIO_DATA_ARRAY, sValue, value);
					break;
				case DEVIO_OBJECTS_INTEGER:
					value = sValue.i;
					break;
				case DEVIO_OBJECTS_REAL:
					value = sValue.d;
					break;
				default:
					return false;
			}
		}
	}
	else
		return false;

	return true;
}

bool InitSvcMqtt(const std::string& repBin, const std::string& repBas)
{
	std::string pathBase = std::string(repBas) + "\\";
	std::string pathBin = std::string(repBin) + "\\";

	p_svcMqtt.reset(new SvcMqtt);
	return p_svcMqtt->init(pathBin, pathBase);
}
void StartingFct(USHORT usVersion, USHORT usRevision, PCHAR pchPackNumber, PCHAR pszRepBin, PCHAR pszLineArgv, PCHAR pszArguments, PCHAR pszRepBase, USHORT usInitialisationType)
{
	if (!InitSvcMqtt(std::string(pszRepBin), std::string(pszRepBase)))
		return;

	json_spirit::mObject starting;
	starting["Type"] = "Starting";
	starting["Version"] = (boost::format("%d.%d-%s") % usVersion %usRevision %pchPackNumber).str();
	starting["PATH_BIN"] = pszRepBin;
	starting["Arguments"] = pszLineArgv;

	if (pszArguments != 0 && pszArguments[0] != 0)
		starting["Arguments"] = pszArguments;

	starting["PATH_BASE"] = pszRepBase;

	std::string initialisationType = "";
	switch (usInitialisationType)
	{
		case DEVIO_START_HOT:
			initialisationType = "Hot Start";
			break;
		case  DEVIO_START_COLD:
			initialisationType = "Cold Start";
			break;
		case DEVIO_START_DEFAULT:
			initialisationType = "Start with default values";
			break;
		case DEVIO_START_CONFIGURATION:
			initialisationType = "Start with configuration options";
			break;
	}

	starting["Initialisation type"] = initialisationType;
	
	std::string starting_data_to_send = json_spirit::write_string((const json_spirit::mValue &) starting);
	SvcMqtt::global().publish(starting_data_to_send, "starting");
}

void StartedFct(USHORT usErreur, ULONG ulTime)
{
	if (SvcMqtt::global().callback()->connectionFailure())
		return;

	json_spirit::mObject started;
	started["Type"] = "Started";
	started["Date"] = SvcMqtt::global().currentDate();
	if(usErreur == DEVIO_ALREADY)
		started["Erreur"] = "DevIO Already started or Project opened in Read/Write mode in DevIO Studio";

	std::string status = DevIOStatus2Text((e_DEVIO_Status)usErreur);
	if (status.find('?') != std::string::npos)
		status= (boost::format("%u") %usErreur).str();
	
	started["Status"] = status;

	std::string started_data_to_send = json_spirit::write_string((const json_spirit::mValue &) started);
	SvcMqtt::global().publish(started_data_to_send, "started");
}

void ClosingFct()
{
	if (SvcMqtt::global().callback()->connectionFailure())
		return;

	json_spirit::mObject closing;
	closing["Type"] = "Closing";

	std::string closing_data_to_send = json_spirit::write_string((const json_spirit::mValue &) closing);
	SvcMqtt::global().publish(closing_data_to_send, "closing");
}

void ClosedFct()
{
	if (SvcMqtt::global().callback()->connectionFailure())
		return;
	
	json_spirit::mObject closed;
	closed["Type"] = "Closed";

	std::string closed_data_to_send = json_spirit::write_string((const json_spirit::mValue &) closed);
	SvcMqtt::global().publish(closed_data_to_send, "closed");
}

void EventFct(_PDEVIO_EVENT psEvent, BOOL bDetails)
{
	if (SvcMqtt::global().callback()->connectionFailure())
		return;

	json_spirit::mObject event;
	event["Type"] = "Event";

	CHAR	pszDateTime[50 + 1];
	DevioTime2Text(psEvent->sTime.ulTimeT, pszDateTime);
	json_spirit::mObject event_data;

	if ((psEvent->sId.usObjectType & DEVIO_DATA_TYPE_2_DOUBLE) != 0)
	{
		if (bDetails || psEvent->usState)
		{
			event["Date"] = (boost::format("%s.%03uZ") % pszDateTime %psEvent->sTime.usMs).str();
			event["Name"] = std::string((PSZ)psEvent->sId.aucName);

			std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
			if (status.find('?') != std::string::npos)
				status = (boost::format("%u") % psEvent->usState).str();

			event["Status"] = status;

			json_spirit::mValue event_value;
			if (DevIOValue2mValue((e_DEVIO_Objects)DEVIO_DATA_DOUBLE, psEvent->uValue.sData, event_value))
				event["Value"] = event_value;

			std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
			SvcMqtt::global().publish(event_data_to_send, "event");

			return;
		}
	}

	switch (psEvent->sId.usObjectType)
	{
		case DEVIO_SERVER:			// server it self
		case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
		case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
		case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
		case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
			{
				event["Date"] = (boost::format("%s.%03uZ") % pszDateTime %psEvent->sTime.usMs).str();
				event["Name"] = std::string((PSZ)psEvent->sId.aucName);

				std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
				if (status.find('?') != std::string::npos)
					status = (boost::format("%u") % psEvent->usState).str();

				event["Status"] = status;

				std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
				SvcMqtt::global().publish(event_data_to_send, "event");
			}
			break;
		case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
		case DEVIO_CHANNEL:			// hardware : canal (COMx...)
			{
				event["Date"] = (boost::format("%s.%03uZ") % pszDateTime %psEvent->sTime.usMs).str();
				event["Name"] = std::string((PSZ)psEvent->sId.aucName);

				std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
				if (status.find('?') != std::string::npos)
					status = (boost::format("%u") % psEvent->usState).str();

				event["Status"] = status;

				json_spirit::mValue event_value;
				if (DevIOValue2mValue((e_DEVIO_Objects)psEvent->sId.usObjectType, psEvent->uValue.sData, event_value))
					event["Value"] = event_value;

				std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
				SvcMqtt::global().publish(event_data_to_send, "event");
			}
			break;
		case DEVIO_BLOC:				// blocs of I/O 
		case DEVIO_DATA_BOOL:
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
		case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
		case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
		case DEVIO_DATA_ALARM:
		case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
		case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 
		case DEVIO_DATA_ARRAY:		// array of I/O with same type
		case DEVIO_DATA_STRUCTURE:	// structures
		case DEVIO_DATA_STRING:	// structures
			if (bDetails || psEvent->usState)
			{
				event["Date"] = (boost::format("%s:%03u") % pszDateTime %psEvent->sTime.usMs).str();
				event["Name"] = std::string((PSZ)psEvent->sId.aucName);

				std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
				if (status.find('?') != std::string::npos)
					status = (boost::format("%u") % psEvent->usState).str();

				event["Status"] = status;

				json_spirit::mValue event_value;
				if (DevIOValue2mValue((e_DEVIO_Objects)psEvent->sId.usObjectType, psEvent->uValue.sData, event_value))
					event["Value"] = event_value;

				std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
				SvcMqtt::global().publish(event_data_to_send, "event");
			}
			break;
		case DEVIO_DATA_DAY_TIME:	// equipment time and day
			if (bDetails || psEvent->usState)
			{
				event["Date"] = (boost::format("%s:%03u") % pszDateTime %psEvent->sTime.usMs).str();
				event["Name"] = std::string((PSZ)psEvent->sId.aucName);
				event["Timestamp"] = std::to_string(psEvent->uValue.sDayTime.sTime.ulTimeT);
				event["Day"] = psEvent->uValue.sDayTime.usDay;
				event["Month"] = psEvent->uValue.sDayTime.usMonth;
				event["Year"] = psEvent->uValue.sDayTime.usYear;
				event["Hour"] = psEvent->uValue.sDayTime.usHour;
				event["Minute"] = psEvent->uValue.sDayTime.usMinute;
				event["Second"] = psEvent->uValue.sDayTime.usSecond;
				event["NumDayInWeek"] = psEvent->uValue.sDayTime.usNumDayInWeek;
				event["usNumWeekInYear"] = psEvent->uValue.sDayTime.usNumWeekInYear;

				std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
				if (status.find('?') != std::string::npos)
					status = (boost::format("%u") % psEvent->usState).str();

				event["Status"] = status;

				std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
				SvcMqtt::global().publish(event_data_to_send, "event");
			}
			break;
		case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
		case DEVIO_DATA_HISTORICALS_RECORDS:
		case DEVIO_DATA_FILE:		// files echange with equipments
			if (bDetails || psEvent->usState)
			{
				event["Date"] = (boost::format("%s.%03uZ") % pszDateTime %psEvent->sTime.usMs).str();
				event["Name"] = std::string((PSZ)psEvent->sId.aucName);

				std::string status = DevIOState2Text((e_DEVIO_Status)psEvent->usState);
				if (status.find('?') != std::string::npos)
					status = (boost::format("%u") % psEvent->usState).str();

				event["Status"] = status;

				std::string event_data_to_send = json_spirit::write_string((const json_spirit::mValue &) event);
				SvcMqtt::global().publish(event_data_to_send, "event");
			}
			break;
	}
}
}}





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
#pragma warning( disable :4244 4786 4275 4503 4251 4996)
#endif

#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"
#include "EventBLM.h"
#include "ActionReadOneData.h"
#include "ActionSubscriptions.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/shared_array.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/variant.hpp>

namespace DevIO { namespace IEOpenProtocol {

	std::map<int, std::string> unitMap = {
		{0, ""}, {1, "N\xc2\xb7m"}, {2, "ft lbf"}, {3, "cN\xc2\xb7m"}, {4, "kN\xc2\xb7m"}, {5, "MN\xc2\xb7m"}, {6, "in lbf"}, {7, "Kpm"},
		{8, "Kfcnm"}, {9, "%"}, {10, "Ozf\x2din"}, {11, "dNm"}, {12, "mNm"}, {13, "kgf.cm"}, {14, "gf\xc2\xb7\x63m"}, {15, "ft\xc2\xb7ozf"},
		{50, "\xc2\xb0"}, {51, "rad"}, {100, "Hz"}, {101, "rpm"}, {150, "N\xc2\xb7m / \xc2\xb0"}, {151, "ft lbf / \xc2\xb0"}, 
		{152, "cN\xc2\xb7m / \xc2\xb0"}, {153, "kN\xc2\xb7m / \xc2\xb0"}, {154, "MN\xc2\xb7m / \xc2\xb0"}, {155, "in lbf / \xc2\xb0"},
		{160, "N\xc2\xb7m / rad"}, {161, "ft lbf / rad"}, {162, "cN\xc2\xb7m / rad"}, {200, "s"}, {201, "min"}, {202, "ms"},
		{203, "\x68"}, {250, "K"}, {251, "\xc2\xb0\x43"}, {252, "\xc2\xb0\x46"}, {300, "N"}, {301, "kN"}, {302, "lbf"}, {303, "kgf"},
		{304, "ozf"}, {305, "MN"}, {350, "m"}, {351, "mm"}, {352, "in"}, {400, "m/s"}, {401, "mm/s"}, {450, "N / mm"}, {451, "kN / mm"},
		{452, "lbf / in"}, {453, "Kgf / mm"}, {454, "Ozf / in"}, {455, "MN / mm"}, {500, "m/s2"}, {501, "mm/s2"}, {550, "kg"}, {551, "lb"},
		{600, "L"}, {601, "m3"}, {650, "m2"}, {700, "\x57"}, {750, "A"}, {751, "\x56"}, {752, "O"}, {753, "F"}, {754, "H"}, {800, "%"},
		{850, "kPa"}, {900, "N\xc2\xb7m / ms"}, {901, "ft lbf / ms"}, {902, "cN\xc2\xb7m / ms"}, {903, "kN\xc2\xb7m / ms"}, 
		{904, "MN\xc2\xb7m / ms"}, {905, "in lbf / ms"}, {910, "\xc2\xb0 / ms"}, {911, "rad / ms"}, {920, "N / ms"}, {921, "kN / ms"},
		{922, "Lbf / ms"}, {923, "kgf / ms"}, {924, "ozf / ms"}, {925, "MN / ms"},
	};

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & evnt, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if (m_actions.empty())
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction(evnt);
		if (result == Action::StillActive)
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd(result);
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing event for Equipment(%s)\n %s")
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
	, m_handle(DEVIO_NO_HANDLE)
	, m_connected(false)
	, m_renamed(false)
	, m_messageAck(false)
	, m_timer(0)
	, m_inactivityTimer(0)
	, m_inactivityTimeout(Interface::global().inactivityTimeout())
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_msgPart(0)
	, m_partNumber(0)
	, m_desoutterTiD(0)
	, m_RevResValue(1)
	, m_RevNumParam(1)
	, m_useBlmStreaming(false)
	, m_blmDeviceId(-1)
{
	resetTighteningIds();
	memset(&m_taskFlagsObject, 0, sizeof m_taskFlagsObject);
	m_taskFlagsObject.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_taskFlagsObject.aucAddress, "MID0001");
}

Equipment::~Equipment()
{
	if (m_timer != 0)
		delete m_timer;

	if (m_inactivityTimer != 0)
		delete m_inactivityTimer;

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;

	if (m_connected)
		startInactivityTimer(1);
	else
		stopInactivityTimer(2);
}

void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::setEquipmentRetryMaxAndTimeout(PDEVIO_SRV_IOCTRL_EQUIPMENT req)
{
	m_retryMax = req->sEquipment[0].usMaxRetry;
	m_timeOut = req->sEquipment[0].ulTimeOut;

	if (Interface::global().parameters[Interface::ParamIeRevNumber].in((PSZ)req->sEquipment[0].aucParameters).isSet())
		Interface::global().parameters[Interface::ParamIeRevNumber].in((PSZ)req->sEquipment[0].aucParameters).getValue(m_RevNumParam);
	else
		m_RevNumParam = Interface::global()._getRevNumParam();

	if (Interface::global().parameters[Interface::ParamIeRevResVal].in((PSZ)req->sEquipment[0].aucParameters).isSet())
		Interface::global().parameters[Interface::ParamIeRevResVal].in((PSZ)req->sEquipment[0].aucParameters).getValue(m_RevResValue);
	else
		m_RevResValue = Interface::global()._getNumRevRES();

	bool safeOrNot = Interface::global().parameters[Interface::ParamIeModeSafe].in((PSZ)req->sEquipment[0].aucParameters).isSet() ||
					Interface::global().parameters[Interface::ParamEqModeNotSafe].in((PSZ)req->sEquipment[0].aucParameters).isSet();
	if (!safeOrNot)
		m_ModeSafe = Interface::global()._getSafeMode();
	else
		m_ModeSafe = Interface::global().parameters[Interface::ParamIeModeSafe].in((PSZ)req->sEquipment[0].aucParameters).isSet();

	m_messageAck = Interface::global().parameters[Interface::ParamEqMessageAck].in((PSZ)req->sEquipment[0].aucParameters).isSet();
}


void Equipment::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_timeOut;

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Waiting %d ms")
		% id
		% delay;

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
	startInactivityTimer(3);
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

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		(PSZ)id.channelInterface.c_str(),
		(PSZ)id.channelAddress.c_str(),
		(PSZ)id.equipmentAddress.c_str(),
		"");

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
	Interface::global().resetSeqNumber();//reset du sequence number.
	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if (!m_timer || !evnt.isGeneratedBy(*m_timer)) return;

	processEventForEquipment(evnt, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::processEvent(const EventBLM& evnt, bool recurs)
{
	if (evnt.kind == EventBLM::Streaming)
	{
		ULONG ulLen = sizeof(DEVIO_SRV_READ) + 2 * sizeof(DEVIO_SRV_OBJECT);
		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
		memset(pSrvRead.get(), 0, ulLen);

		pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
		pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
		pSrvRead->hEquipmentHandle = handle();
		pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO = DEVIO_INPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		pSrvRead->usNumberOfData = 3;

		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "CURRENT_VALUES");

		float time = evnt.timeValue;
		const float* data[3] = { &evnt.torqueValue, &evnt.angleValue, &time };
		for (int i = 0; i < 3; ++i)
		{
			std::ostringstream oss;
			oss << "[" << std::dec << i << "]";
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
			strcpy((PSZ)object.aucAddress, oss.str().c_str());
			object.sTime = pSrvRead->sHeader.sTimeResponse;
			object.usState = DEVIO_OK;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = i == 2 ? DEVIO_DATA_UINT : DEVIO_DATA_FLOAT;
			object.hHandle = currentValuesHandle(i);

			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
			object.usState = devioValue << *data[i];
		}

		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead.get(),
			ulLen,
			DEVIO_PRIORITY_MIDDLE_HIGH);

		//DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): %5u Streaming %6.2fNm %4.1fdeg") % id % evnt.timeValue % evnt.torqueValue % evnt.angleValue;

		return;
	}
	else if (m_actions.empty())
	{
		if (m_connected && !evnt.connected)
			unsollicitedDisconnect();
		return;
	}
	else if (evnt.kind == EventBLM::Connection && !evnt.connected && m_connected)
	{
		unsollicitedDisconnect();
		return;
	}

	if (!recurs)
		processEventForEquipment(evnt, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::processEvent(const EventChannel & evnt)
{
	

	if (!m_actions.empty())
	{
		processEventForEquipment(evnt, *this, m_actions, &Equipment::startNextAction);
		if (evnt.data->sStatus.usChannel == DEVIO_DISCONNECTION)
			unsollicitedDisconnect();
		return;
	}
	else if (evnt.data->sStatus.usChannel == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	m_response += std::string((PSZ)evnt.data->abyFrame, evnt.data->ulNumberOfByte);
	if (m_response.length() < 8 || m_response.find('\0') == std::string::npos)
		return;

	std::string midCode;
	processResponse(m_response, midCode);

	//--> ACK des mid reçues si parametre présent
	bool blnAckMode = getSafeMode();
	if (blnAckMode)
	{
		std::string MidResponse = ActionData::searchResponse(midCode);
		if (MidResponse.empty())
		{
			strcpy((PSZ)m_taskFlagsObject.aucAddress, MidResponse.c_str());
			strcpy((PSZ)m_taskFlagsObject.aucParameters, midCode.c_str());
			startAction(new ActionReadOneData(*this, m_taskFlagsObject, true, false));//envois des réponses
		}
	}
}

void Equipment::processResponse(const std::string &response, std::string& midCode)
{
	USHORT msgExpSize;

	startInactivityTimer(4);

	if (m_response.length() < 8)
		return;

	msgExpSize = getMidLength(m_response);
	midCode = getMidNumber(m_response);
	bool mid900 = midCode == "MID0900";
	if (m_response.length() < msgExpSize + (mid900 ? 0 : 1)) // avec \0 terminal sauf mid900 qui a des donnees binaires
		return;

	USHORT nRevNb = getRevNumParam();

	std::string parameter, formattedString;
	
	size_t pzero = std::string::npos;
	if (midCode != "MID7410")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): MID received : %s") % id % m_response;
		m_partNumber = 0;
		m_msgPart = 0;
		processResponse(midCode, parameter, m_response);
		if (mid900)
			pzero = msgExpSize - 1; // \0 en milieu de trame et compté dans la longueur
		else
			pzero = m_response.find('\0');
	}
	else if (m_response.length() >= 91)
	{
		USHORT revision = (m_response.substr(8, 3) == "   " || m_response.substr(8, 3) == "000") ? 1 : atoi(m_response.substr(8, 3).c_str());
		int msgPartIdx = revision == 1 ? 89 : 117;
		int dataIdx = revision == 1 ? 91 : 119;

		int partNumberIdx = revision == 1 ? 85 : 113;

		int tighteningId = 0;
		if (revision > 1)
			tighteningId = std::stoi(m_response.substr(31, 10));

		int partNumber = std::stoi(m_response.substr(partNumberIdx, 2));
		int msgPart = std::stoi(m_response.substr(msgPartIdx,2));
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): MID part received : %d of %d - %s") % id % msgPart % partNumber % m_response.substr(0, dataIdx);
		pzero = m_response.find('\0');

		bool error = false;
		if (m_partNumber == 0 && msgPart == 1)
		{
			m_partNumber = partNumber;
			m_msgPart = msgPart;
			m_desoutterTiD = tighteningId;
		}
		else if (m_desoutterTiD != 0 && tighteningId != m_desoutterTiD)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Missing parts detected (tid: %d)") % id % tighteningId;
			error = true;
		}
		else if (m_partNumber != 0 && msgPart <= m_msgPart)
		{
			// Duplicate
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Duplicated parts detected (tid: %d)") % id% m_msgPart % tighteningId;
		}
		else if (m_partNumber == 0 || msgPart != m_msgPart + 1)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Missing parts detected (tid: %d)") % id % tighteningId;
			error = true;
		}
		else if (m_partNumber != partNumber)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Part number changed: %d vs %d (tid: %d)") % id % partNumber % m_partNumber % tighteningId;
			error = true;
		}
		else
		{
			m_msgPart = msgPart;
		}

		if (!error)
		{
			if (m_msgPart > 1)
				m_tighteningParameters.curveData += m_response.substr(dataIdx, pzero - dataIdx);
			else
				m_tighteningParameters.curveData = m_response.substr(0, pzero);
			m_tighteningParameters.midCode = "MID7410";

			if (m_msgPart == m_partNumber)
			{
				processDataDessouter();
				clearTighteningParameters();
				m_msgPart = 0;
				m_desoutterTiD = 0;
				m_partNumber = 0;
			}

			std::string command = "00207411001         ";
			command += std::string(1, '\0');
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: %s (%s)") % id % "MID7411" % command;
			DevIOLnkSend((PSZ)id.channelInterface.c_str(),
				(PSZ)id.channelAddress.c_str(),
				(PSZ)id.equipmentCallAddress.c_str(),
				DEVIO_RID_SEND_WITH_NO_ACK,
				static_cast<ULONG>(command.size()),
				(PBYTE)command.data(),
				0);
		}
	}
	if (pzero != std::string::npos)
		m_response.erase(0, pzero + 1);

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): data remaining = %ld") % id % m_response.length();

	if (!m_response.empty())
		processResponse(m_response, midCode);
}

void Equipment::processResponseMID0900(const std::string& parameter, const std::string& dataString)
{
	std::map<int, std::list<int>> const fields = {
		{1, { 10, 19, 3, -1, 2, 2, 3, 3, -1, 3, -2, 5, -3, -4 } },
		{2, { 10, 19, 3, -1, 2, 2, 3, 4, 3, -1, 3, -2, 5, -3, -4 } },
		{3, { 10, 19, 4, 1, 4, 3, -1, 2, 2, 2, 3, 4, 3, -1, 3, -2, 5, -3, -4 } },
	};
	struct traits {
		int dataFieldsLocation;
		int resolutionFieldsLocation;
		int typeLocation;
		int unitLocation;
	};
	std::map<int, traits> const dataFieldLocations{
		{1, {8, 10, 4, 6}},
		{2, {9, 11, 4, 6}},
		{3, {13, 15, 7, 10}},
	};
	std::vector<int> const dataFields = {5, 3, 2, 3, 4, -4};
	std::vector<int> const resolutionFields = {5, 5, 3, 2, 3, -3};

	int rev = atoi(dataString.substr(8, 3).c_str());
	auto revFld = fields.find(rev);
	if (revFld == fields.end())
		return;
	size_t dataIndex = 20, fIndex = 1;
	auto ifld = revFld->second.begin();
	std::vector<int>::const_iterator iVfld, iVfld_begin, iVfld_end;
	int nbVariableFld = 0; // nombre de lignes attendues dans la table courante

	typedef std::vector<std::vector<std::string>> table_type;
	std::vector<boost::variant<std::string, table_type>> data;
	std::vector<double> samples;
	double factor = 1.0;
	int nbSamples = 0;
	int sampleType = 0;
	std::map<std::string, double> dataParameters;
	double resolution = 0.0; // TODO: table de résolutions pour créer un array de résolutions si résolutions hétérogènes dans la courbe
	ULONG timestamp = 0;
	std::vector<unsigned short> unit;

	while (dataIndex < dataString.length() && ifld != revFld->second.end())
	{
		auto lg = dataString.length() - dataIndex;
		auto lgFld = *ifld;

		if (nbVariableFld != 0)
		{
			if (iVfld == iVfld_end)
			{
				iVfld = iVfld_begin;
				nbVariableFld -= 1;
				if (nbVariableFld > 0)
					boost::get<table_type>(data.back()).push_back(table_type::value_type()); // add a row
				else
					++ifld;
				continue;
			}

			int lg = *iVfld;
			auto& dataBackTbl = boost::get<table_type>(data.back());
			if (lg < 0)
			{
				lg = atoi(dataBackTbl.back()[dataBackTbl.back().size() + lg].c_str());
				auto currentField = dataString.substr(dataIndex, lg);
				dataBackTbl.back().push_back(currentField);
				dataIndex += lg;
			}
			else
			{
				auto currentField = dataString.substr(dataIndex, lg);
				dataBackTbl.back().push_back(currentField);
				dataIndex += lg;
			}
			++iVfld;
		}
		else if (lgFld > 0)
		{
			data.push_back(decltype(data)::value_type());
			auto& dataBackStr = boost::get<std::string>(data.back());
			dataBackStr = dataString.substr(dataIndex, lgFld);

			dataIndex += lgFld;
			++ifld;
		}
		else if (lgFld == -1)
		{
			auto& dataBackStr = boost::get<std::string>(data.back());
			nbVariableFld = atoi(dataBackStr.c_str());
			data.push_back(decltype(data)::value_type());
			if (nbVariableFld != 0)
			{
				data.back() = table_type();
				auto& dataBackTbl = boost::get<table_type>(data.back());
				dataBackTbl.push_back(table_type::value_type()); // Première ligne
				iVfld = iVfld_begin = dataFields.begin();
				iVfld_end = dataFields.end();
			}
			else
				++ifld;
		}
		else if (lgFld == -2)
		{
			auto& dataBackStr = boost::get<std::string>(data.back());
			nbVariableFld = atoi(dataBackStr.c_str());
			data.push_back(decltype(data)::value_type());
			if (nbVariableFld != 0)
			{
				data.back() = table_type();
				auto& dataBackTbl = boost::get<table_type>(data.back());
				dataBackTbl.push_back(table_type::value_type());
				iVfld = iVfld_begin = resolutionFields.begin();
				iVfld_end = resolutionFields.end();
			}
			else
				++ifld;
		}
		else if (lgFld == -3)
		{
			if (dataString[dataIndex] != '\0')
			{
				//Error
				return;
			}

			auto dli = dataFieldLocations.find(rev);
			if (data.size() <= dli->second.typeLocation || boost::get<std::string>(&data[dli->second.typeLocation]) == nullptr)
				return;
			auto const& sampleTypeStr = boost::get<std::string>(data[dli->second.typeLocation]);
			sampleType = atoi(sampleTypeStr.c_str());

			nbSamples = atoi(boost::get<std::string>(data.back()).c_str());
			if (data.size() <= dli->second.dataFieldsLocation || boost::get<table_type>(&data[dli->second.dataFieldsLocation]) == nullptr)
				return;
			for (auto pi = boost::get<table_type>(data[dli->second.dataFieldsLocation]).begin(); pi != boost::get<table_type>(data[dli->second.dataFieldsLocation]).end(); ++pi)
			{
				auto& param = *pi;
				if (param[0] == "02214")
				{
					factor = strtod(param[5].c_str(), nullptr);
				}
				else if (param[0] == "02213")
				{
					factor = strtod(param[5].c_str(), nullptr);
					factor = 1.0 / factor;
				}
				else if (param[0] == "00053")
				{
					timestamp = strtoul(param[5].c_str(), nullptr, 10);
				}
				if (!param[5].empty())
					dataParameters[param[0]] = strtod(param[5].c_str(), nullptr);
			}
			if (data.size() > dli->second.resolutionFieldsLocation
				&& boost::get<table_type>(&data[dli->second.resolutionFieldsLocation]) != nullptr)
			{
				auto& resolutionTable = boost::get<table_type>(data[dli->second.resolutionFieldsLocation]);
				if (!resolutionTable.empty() && resolutionTable.front().size() == 6)
					resolution = strtod(resolutionTable.front()[5].c_str(), nullptr); // TODO: ne pas prendre que la première ligne
			}
			if (data.size() > dli->second.unitLocation && boost::get<std::string>(&data[dli->second.unitLocation]) != nullptr)
			{
				auto u = atoi(boost::get<std::string>(data[dli->second.unitLocation]).c_str());

				unit.resize(unitMap[u].length());
				auto l = MultiByteToWideChar(CP_UTF8, 0, unitMap[u].c_str(), boost::numeric_cast<int>(unitMap[u].length()), (LPWSTR)unit.data(), boost::numeric_cast<int>(unit.size()));
				unit.resize(l);
			}

			dataIndex += 1;
			++ifld;
		}
		else if (lgFld == -4)
		{
			short iv = (unsigned char)dataString[dataIndex + 1] + (unsigned char)dataString[dataIndex] * 256;
			double d = (double)iv;
			d *= factor;
			samples.push_back(d);
			dataIndex += 2;
			if (samples.size() == nbSamples)
				break;
		}
	}

	USHORT dataNumber = boost::numeric_cast<USHORT>(dataParameters.size() + 1 + (resolution != 0.0 ? 1 : 0) + (unit.empty() ? 0 : 1));
	size_t ulLen = sizeof(DEVIO_SRV_READ) + (dataNumber - 1) * sizeof(DEVIO_SRV_READ::sObject[0]) + sizeof(double) * samples.size() + sizeof(wchar_t) * unit.size();

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
	memset(pSrvRead.get(), 0, ulLen);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = dataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	std::ostringstream oss;
	oss << "MID0900/" << sampleType;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

	int i = 0;
	for (auto& dp : dataParameters)
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, dp.first.c_str());
		object.sTime = pSrvRead->sHeader.sTimeResponse;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_DOUBLE;
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << dp.second;
		++i;
	}
	if (resolution != 0.0)
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "resolution");
		object.sTime = pSrvRead->sHeader.sTimeResponse;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_DOUBLE;
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << resolution;
		++i;
	}
	if (!unit.empty())
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "unit");
		object.sTime = pSrvRead->sHeader.sTimeResponse;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_STRING;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(unit.size() * 2);
		object.sValue.sBuffer.usLength = object.sValue.sBuffer.usLengthMax;
		object.sValue.sBuffer.pvData = &pSrvRead.get()->sObject[dataNumber];
		object.hHandle = DEVIO_NO_HANDLE;

		memcpy(object.sValue.sBuffer.pvData, unit.data(), object.sValue.sBuffer.usLength);
		object.usState = DEVIO_OK;
		++i;
	}
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "curve");
		object.sTime = pSrvRead->sHeader.sTimeResponse;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_DOUBLE;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(sizeof(double) * samples.size());
		object.sValue.sBuffer.pvData = reinterpret_cast<PCHAR>(&pSrvRead.get()->sObject[dataNumber]) + 2 * unit.size();
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << samples;
		++i;
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		boost::numeric_cast<ULONG>(ulLen),
		DEVIO_PRIORITY_MIDDLE_HIGH);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	std::string command = "002400050010    00  0900" + std::string(1, '\0');
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: %s (%s)") % id% command.substr(4, 4) % command;
	DevIOLnkSend((PSZ)id.channelInterface.c_str(),
		(PSZ)id.channelAddress.c_str(),
		(PSZ)id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		0);

}

void Equipment::processResponseMID0901(const std::string& parameter, const std::string& dataString)
{
}

std::set<std::string> midOPv2 = {
	"MID0704"
};

std::map<std::string, MidDataDescription> OPV2Parameters = {
	/*
	01200 | Tool type name									| The type name of the tool that made the tightening. Could for example be “QST50-150CTT”
	01201 | Tool article number								| The article number of the tool that made the tightening. Will be sent as a string
	01202 | Tool serial number								| The serial number of the tool that made the tightening. Will be sent as a string
	01203 | Tool type										| 00=No Tool, 01=S-tool, 02=DS-tool, 03=Ref. transducer, 04=ST-tool, 05=EP-tool, 06=ETX-tool, 07=SL-tool, 08=DL-tool, 09=IRC Offline, 10=STB-tool, 11=QST-tool, 12=STT-tool, 13=ST wrench, 14 = EStool, 15 = ESB, 16 = SB, 17 = SB+, 18 = PST, 19 = STR, 20 = ETD M, 21 = ETD MC, 22 = ETD MT, 23 = QMC, 24 = QMT, 25 = BCV-RE, 26 = BCP-RE, 27 = E-LIT, 28 = ISB, 29 = ITB, 30 = ITP, 31 = QshieldC, 32 = DeltaWrench, 33 = STRWrench, 34 = XPBM, 35 = ExBC, 36 = ExD
	01204 | Speed Factor
	01205 | Tool number										| The index or number of the tool
	01210 | Tool total number of tightenings					| The total number of tightenings made with the tool
	01211 | Tool total number of tightenings since service	| The total number of tightenings made with the tool since last service, possible values are: 1 = Reset tightenings since last service 0 = To do nothing
	01212 | Tool total number of tightenings to service		| The total number of tightenings before the tool need to be serviced
	01213 | Tool Temperature									| To read out the different tool temperatures
	01214 | Service Interval									| To get the service interval
	*/
	{"01215", {0,DEVIO_DATA_USHORT, {}, 0, "Battery: State of charge"}},
	{"01216", {0,DEVIO_DATA_USHORT, {}, 0, "Battery: State of health"}},
	{"01217", {0,DEVIO_DATA_STRING, {}, 0, "Battery: Product number"}},
	{"01218", {0,DEVIO_DATA_ULONG, {}, 0, "Battery: First usage day", true}},
};

void Equipment::processReponseOPv20(const std::string& parameter, const std::string& dataString)
{
	size_t l = dataString.length();
	if (l < 23)
		return;
	std::string mid = dataString.substr(4, 4);
	std::string rev = dataString.substr(8, 3);
	int nbValues = atoi(dataString.substr(20, 3).c_str());
	size_t p = 23;
	MidValues midValueList;
	m_nDataLength = 0;
	for (int i = 0; i < nbValues; ++i)
	{
		if (l - p < 17)
			return;
		auto pid = dataString.substr(p, 5);
		auto len = atoi(dataString.substr(p + 5, 3).c_str());
		auto dtyp = atoi(dataString.substr(p + 8, 2).c_str());
		int unit = atoi(dataString.substr(p + 10, 3).c_str());
		int step = atoi(dataString.substr(p + 13, 4).c_str());
		if (l - p < 17 + len)
			return;
		std::string data = dataString.substr(p + 17, len);
		p += 17 + len;

		auto ii = OPV2Parameters.find(pid);
		if (ii != OPV2Parameters.end())
		{
			MidValue& value = midValueList[i] = MidValue();
			value.data = data;
			value.type = ii->second.usValueType;
			if (value.data.length() == 19 && ii->second.isDate && ii->second.usValueType == DEVIO_DATA_ULONG)
			{
				struct tm date {
					atoi(value.data.substr(17, 2).c_str()),
						atoi(value.data.substr(14, 2).c_str()),
						atoi(value.data.substr(11, 2).c_str()),
						atoi(value.data.substr(8, 2).c_str()),
						atoi(value.data.substr(5, 2).c_str()) - 1,
						atoi(value.data.substr(0, 4).c_str()) - 1900,
						0,
						0,
						-1
				};
				time_t ts = mktime(&date);
				value.data = boost::lexical_cast<std::string>(ts);
				value.type = DEVIO_DATA_ULONG;
			}
			if (value.type == DEVIO_DATA_STRING)
				m_nDataLength += boost::numeric_cast<USHORT>(value.data.length());
			value.address = pid;
			value.description = ii->second.strValueDescr;
		}
	}

	m_MidValues.swap(midValueList);
}

void Equipment::processResponse(std::string midCode, DEVIO_SRV_READ& request, std::string const& parameters, std::string const& dataString)
{
	if (midOPv2.find(midCode) != midOPv2.end())
		processReponseOPv20(parameters, dataString);
	else
		fcReadMID(midCode, dataString);

	DevIOTime now = DevIOTime::now();
	for (int i = 0; i < request.usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& obj = request.sObject[i];
		std::string address = (PSZ)obj.aucAddress;
		boost::smatch m;
		int j = -1;
		if (boost::regex_match(address, m, boost::regex("\\[([0-9]+)\\]")))
		{
			j = atoi(m.str(1).c_str());
			if (j >= m_MidValues.size())
				j = -1;
		}
		else if (boost::regex_match(address, m, boost::regex("([0-9]+)")))
		{
			int pid = atoi(m.str(1).c_str());
			for (j = 0; j < m_MidValues.size(); ++j)
				if (atoi(m_MidValues[j].address.c_str()) == pid)
					break;
			if (j == m_MidValues.size())
				j = -1;
		}
		if (j != -1)
		{
			obj.sTime = now;
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			obj.usState = devioValue << m_MidValues[j].data.c_str();
		}
		else
			obj.usState = DEVIO_NO_BD_REFRESH;
	}
}

void Equipment::processResponse(std::string midCode, const std::string& parameter, const std::string& dataString)
{
	if (midCode == "MID0005" && !m_messageAck)
		return;

	if (midCode == "MID0900")
	{
		processResponseMID0900(parameter, dataString);
		return;
	}

	if (midCode == "MID0901")
	{
		processResponseMID0901(parameter, dataString);
		return;
	}

	if (midOPv2.find(midCode) != midOPv2.end())
		processReponseOPv20(parameter, dataString);
	else
		fcReadMID(midCode, dataString);

	size_t dataNumber = m_MidValues.size();
	ULONG ulDataPos = 0;
	size_t ulLen;

	if (dataNumber > 1)
		ulLen = sizeof(DEVIO_SRV_READ) + ((dataNumber - 1) * (sizeof(DEVIO_SRV_OBJECT) + 2 * m_nDataLength));
	else
		ulLen = sizeof(DEVIO_SRV_READ) + 2 * m_nDataLength;

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
	memset(pSrvRead.get(), 0, ulLen);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(dataNumber);

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	std::ostringstream oss;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), midCode.c_str());
	int i = 0;

	for (auto ii = m_MidValues.begin(); ii != m_MidValues.end(); ++ii, ++i)
	{
		MidValue const& value = ii->second;
		oss.str("");
		if (value.address.empty())
			oss << "[" << std::dec << i << "]";
		else
			oss << value.address;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = pSrvRead->sHeader.sTimeResponse;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = value.type;
		object.hHandle = DEVIO_NO_HANDLE;

		if ((object.usType & 0x8000) != 0)
		{
			object.sValue.sBuffer.usObjectType = object.usType & 0x7fff;
			object.usType = DEVIO_DATA_ARRAY;

			USHORT nb = std::count(value.data.begin(), value.data.end(), ',') + 1;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = nb * DevIO::kit::AutoValue::typeSize(object.sValue.sBuffer.usObjectType);
			object.sValue.sBuffer.pvData = ((PCHAR)(pSrvRead.get() + 1)) + sizeof(DEVIO_SRV_OBJECT) * (pSrvRead->usNumberOfData - 1) + ulDataPos;
			ulDataPos += object.sValue.sBuffer.usLengthMax;
			//DevIO::kit::ConstValue::arrayDelimiters("", " ", "");
		}
		else if (object.usType == DEVIO_DATA_STRING)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * value.data.size());
			object.sValue.sBuffer.pvData = ((PCHAR)(pSrvRead.get() + 1)) + sizeof(DEVIO_SRV_OBJECT) * (pSrvRead->usNumberOfData - 1) + ulDataPos;
			ulDataPos += object.sValue.sBuffer.usLengthMax;
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << value.data.c_str();
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		boost::numeric_cast<ULONG>(ulLen),
		DEVIO_PRIORITY_MIDDLE_HIGH);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	std::set<std::string> midToAcknowledge = {
				"MID0015", "MID0022", "MID0035", "MID0052", "MID0061", 
				"MID0071", "MID0074", "MID0076", "MID0091", "MID0101", 
				"MID0107", "MID0124", "MID0152", "MID0211", "MID0217", 
				"MID0221", "MID0242", "MID0251", "MID0262", "MID0401", 
				"MID0421", "MID0501", "MID1000", "MID1202", "MID1601", 
				"MID2604",
				// Desoutter
				"MID7404", "MID7406", "MID7410", "MID7421",
				// Setitec
				"MID7701", "MID7746", "MID7711", "MID7721", "MID7735",
				"MID7741"};
	if (midToAcknowledge.find(midCode) != midToAcknowledge.end())
	{
		USHORT mid = atoi(midCode.substr(3).c_str());

		std::string command = "0020" + ActionData::lrZeropadd(boost::lexical_cast<std::string>(mid + 1), 4) + "001         ";
		command += std::string(1, '\0');
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: %s (%s)") % id % command.substr(4,4) % command;
		DevIOLnkSend((PSZ)id.channelInterface.c_str(),
				(PSZ)id.channelAddress.c_str(),
				(PSZ)id.equipmentCallAddress.c_str(),
				DEVIO_RID_SEND_WITH_NO_ACK,
				static_cast<ULONG>(command.size()),
				(PBYTE)command.data(),
				0);
	}
}

void Equipment::fcReadMID(std::string midCode, const std::string &dataString)
{
	USHORT revision = (dataString.substr(8, 3) == "   " || dataString.substr(8, 3) == "000") ? 1 : atoi(dataString.substr(8, 3).c_str());

	MidValues midDataList;
	MidDataDescriptionList midDataDescList;
	USHORT nombreChamps;
	fcBrnData(midCode, nombreChamps, revision, midDataDescList);

	if (nombreChamps == 0)//La MID n'est pas supportée 
		return;

	m_nDataLength = 0;
	
	try {
		std::map<int,int> nbElemValues;
		struct group {
			USHORT nb;
			USHORT groupSize;
			int size;
		};
		std::map<int,group> groupSizes;
		for (int i = 1; i <= nombreChamps; ++i)
		{
			MidDataDescription& desc = midDataDescList[i];
			if (desc.usStride != 0 && desc.usNbElem != 0)
				nbElemValues[desc.usNbElem] = 0;
			if (desc.usStrideGroup != 0)
			{
				groupSizes[desc.usStrideGroup].nb = desc.usNbElem;
				groupSizes[desc.usStrideGroup].groupSize = desc.usStride;
				groupSizes[desc.usStrideGroup].size = 0;
			}
		}

		for (int i = 1; i <= nombreChamps; ++i)
		{
			MidDataDescription& desc = midDataDescList[i];
			std::string label = desc.strValueDescr;
			std::string bornesChamp;
			USHORT index = desc.usValueIdx;

			USHORT debutChamp, longueurChamp;
			if (desc.fieldsDesc.empty())
			{
				if (revision <= 1)
					bornesChamp = desc.strDsRev[0];
				else if (revision >= midDataDescList[i].strDsRev.size())
					bornesChamp = desc.strDsRev.back();
				else
					bornesChamp = desc.strDsRev[revision - 1];

				size_t p1 = bornesChamp.find(',');
				size_t p2 = bornesChamp.find(']');
				//*** extraction borne début et longueur
				debutChamp = atoi(bornesChamp.substr(1, p1 - 1).c_str());
				longueurChamp = atoi(bornesChamp.substr(p1 + 1, (p2 - 1) - p1).c_str());
			}
			else
			{
				if (desc.fieldsDesc.empty())
					continue;
				auto& fd = desc.fieldsDesc[std::min((size_t)revision, desc.fieldsDesc.size()) - 1];
				debutChamp = fd.position;
				longueurChamp = fd.size;
				if (longueurChamp == 0)
					continue;
				if (fd.index != -1)
					index = fd.index;
			}
			for (int k = 1; k < desc.usStrideGroup; ++k)
			{
				std::map<int,group>::iterator ii = groupSizes.find(k);
				if (ii != groupSizes.end())
					debutChamp += ii->second.size;
			}

			//*** extraction donnée
			std::string valeurChamp = longueurChamp != 0 ? dataString.substr(debutChamp, longueurChamp) : dataString.substr(debutChamp);

			//*** nettoyage spaces début et fin
			size_t posC = valeurChamp.find_first_not_of(" ", 0);
			if (posC > 0 && posC != std::string::npos)
				valeurChamp.erase(0, posC);

			size_t posD = valeurChamp.find_last_not_of(" ", valeurChamp.size());
			if (posD < valeurChamp.length() - 1 && posD != std::string::npos)
				valeurChamp.erase(posD + 1, valeurChamp.size());

			//*** mise en variable donnée et datatype
			MidValue midData;
			midData.type = desc.usValueType;
			int nbLoop = 0;
			if (desc.usNbElem != 0)
				nbLoop = nbElemValues[desc.usNbElem];

			if (desc.usStride != 0 || desc.usValueType == DEVIO_DATA_ARRAY)
			{
				midData.type = (desc.usStride != 0 ? desc.usValueType : desc.usValueArray) | 0x8000;
				if (desc.usStride != 0)
				{
					desc.usSizeElem = longueurChamp;
				}
				USHORT nb = 0;
				std::ostringstream oss;
				do {
					while (!valeurChamp.empty())
					{
						if (valeurChamp.size() >= desc.usSizeElem)
						{
							oss << "," << valeurChamp.substr(0, desc.usSizeElem);
							valeurChamp.erase(0, desc.usSizeElem);
						}
						else
						{
							oss << "," << valeurChamp;
							valeurChamp = "";
						}
						nb += 1;
					}
					if (desc.usStride != 0 && (nb * desc.usStride + debutChamp) + longueurChamp <= dataString.length() && (nbLoop == 0 || nb < nbLoop))
					{
						valeurChamp = dataString.substr(debutChamp + nb * desc.usStride, longueurChamp);

						//*** nettoyage spaces début et fin
						size_t posC = valeurChamp.find_first_not_of(" ", 0);
						if (posC > 0 && posC != std::string::npos)
							valeurChamp.erase(0, posC);

						size_t posD = valeurChamp.find_last_not_of(" ", valeurChamp.size());
						if (posD < valeurChamp.length() - 1 && posD != std::string::npos)
							valeurChamp.erase(posD + 1, valeurChamp.size());
					}
				} while (desc.usStride != 0 && (nb * desc.usStride + debutChamp) + longueurChamp <= dataString.length() && (nbLoop == 0 || nb < nbLoop));

				valeurChamp = oss.str();
				if (valeurChamp.size() > 0)
					valeurChamp.erase(0, 1);
				midData.data = valeurChamp;
				m_nDataLength += nb * DevIO::kit::AutoValue::typeSize(desc.usStride != 0 ? desc.usValueType : desc.usValueArray);
			}
			else if (desc.usValueType == DEVIO_DATA_FLOAT)
			{
				float flval;
				int ivalue = atoi(valeurChamp.c_str());

				if (desc.uslngValue != 0)
					flval = (float)ivalue / desc.uslngValue;
				else
					flval = ivalue;

				midData.data = boost::lexical_cast<std::string>(flval);
			}
			else if (desc.usValueType == DEVIO_DATA_ULONG && desc.isDate)
			{
				struct tm date {
						atoi(valeurChamp.substr(17, 2).c_str()),
						atoi(valeurChamp.substr(14, 2).c_str()),
						atoi(valeurChamp.substr(11, 2).c_str()),
						atoi(valeurChamp.substr(8, 2).c_str()),
						atoi(valeurChamp.substr(5, 2).c_str()) - 1,
						atoi(valeurChamp.substr(0, 4).c_str()) - 1900,
						0,
						0,
						-1
				};
				time_t ts = mktime(&date);
				midData.data = boost::lexical_cast<std::string>(ts);
			}
			else
			{
				midData.data = valeurChamp;
				if (desc.usValueType == DEVIO_DATA_STRING)
					m_nDataLength += boost::numeric_cast<USHORT>(valeurChamp.size());

				if (nbElemValues.find(i) != nbElemValues.end())
				{
					nbElemValues[i] = atoi(valeurChamp.c_str());
					for (int k = 0; k < groupSizes.size(); ++k)
					{
						if (groupSizes[k].nb == i)
							groupSizes[k].size = groupSizes[k].groupSize * nbElemValues[i];
					}
				}
			}
			if (midData.type >= DEVIO_DATA_BOOL && midData.type <= DEVIO_DATA_DOUBLE && midData.data == std::string(midData.data.length(), '\x20'))
				midData.data = std::string(midData.data.length() - 1, '\x20') + "0";
			midData.description = label;
			if (midData.address.empty())
				midData.address = (boost::format("[%s]") % (index - 1)).str();

			midDataList[index] = midData;

			std::map<std::string, std::string>::const_iterator im;
			//if (desc.map != nullptr && (im = desc.map->find(midData.data)) != desc.map->end())
			//{
			//	midData.data = im->second;
			//	m_nDataLength += boost::numeric_cast<USHORT>(midData.data.length());
			//	midData.address = (boost::format("[%s]") % (index + 999)).str();
			//	midData.type = DEVIO_DATA_STRING;
			//	midDataList[1000 + index] = midData;
			//}
		}

		if (midCode == "MID0004")
		{
			USHORT mid = atoi(midDataList[1].data.c_str());
			USHORT txtErrorIdx = atoi(midDataList[2].data.c_str());
			//ajout du texte correspondant au code erreur pour la MID0004
			MidValue& midData = midDataList[boost::numeric_cast<int>(midDataList.size() + 1)] = MidValue();
			midData.type = DEVIO_DATA_STRING;
			MidDataDescriptionList miDErrorCodes;
			Equipment::fcBrnData("MID0000", miDErrorCodes);
			if (txtErrorIdx <= miDErrorCodes.size())
				midData.data = miDErrorCodes[txtErrorIdx].strValueDescr;

			m_nDataLength += boost::numeric_cast<USHORT>(midData.data.length());
			//ajout de la fonction correspondante au mid pour la MID0004
			auto it = Interface::global().midFunctionMap().find(mid);
			if (it != Interface::global().midFunctionMap().end())
			{
				MidValue& midFunction = midDataList[boost::numeric_cast<int>(midDataList.size() + 1)] = MidValue();
				midFunction.type = DEVIO_DATA_STRING;
				midFunction.data = it->second;
				m_nDataLength += boost::numeric_cast<USHORT>(midFunction.data.length());
			}
		}

		if (midCode == "MID0005" && m_messageAck)
		{
			USHORT mid = atoi(midDataList[1].data.c_str());
			//ajout de la fonction correspondante au mid pour la MID0005
			auto it = Interface::global().midFunctionMap().find(mid);
			if (it != Interface::global().midFunctionMap().end())
			{
				MidValue& midFunction = midDataList[boost::numeric_cast<int>(midDataList.size() + 1)] = MidValue();
				midFunction.type = DEVIO_DATA_STRING;
				midFunction.data = it->second;
				m_nDataLength += boost::numeric_cast<USHORT>(midFunction.data.length());
			}
		}

		if (midCode == "MID0061" && revision == 1)
		{
			m_tighteningParameters.id = atoi(midDataList[22].data.c_str());//tightening ID
			m_tighteningParameters.timestamp = midDataList[19].data;			  //Tightening Time stamp
			if (revision >= 2)									  //donnée non présente en rev 1
				m_tighteningParameters.toolSN = midDataList[45].data;	  //Tool serial number
		}

		m_MidValues.swap(midDataList);
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing MID(%s) => %s") % midCode % e.what();
	}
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nError while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::timerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipment(id, evnt));
}

void Equipment::processEvent(const EventTimerEquipmentInactivity & evnt)
{
	// Inactivity => keep alive
	strcpy((PSZ)m_taskFlagsObject.aucAddress, "MID9999");
	startAction(new ActionReadOneData(*this, m_taskFlagsObject, true));
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentInactivity(id, evnt)
		);
}

void Equipment::startInactivityTimer(int src)
{
	if (m_inactivityTimeout != 0)
	{
		if (!m_inactivityTimer)
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		ULARGE_INTEGER before, after;
		GetSystemTimeAsFileTime((PFILETIME)&before.QuadPart);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s) : Start inactivity timer (%d:%d)") % id % src % m_inactivityTimeout;
		GetSystemTimeAsFileTime((PFILETIME)&after.QuadPart);
		if ((after.QuadPart - before.QuadPart) > 10000000ULL)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Inactivity timer stalled more than 1 second (console paused ?)") % id;
		}

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer(int src)
{
	if (m_inactivityTimer)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s) : Stop inactivity timer (%d:%d)") % id % src % m_inactivityTimeout;
		m_inactivityTimer->stop();
		//delete m_inactivityTimer;
		//m_inactivityTimer = 0;
	}
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;

	if (Interface::global().parameters[Interface::ParamIeEqInactivityTimeout].in(equipParameters.c_str()).isSet())
		Interface::global().parameters[Interface::ParamIeEqInactivityTimeout].in(equipParameters.c_str()).getValue(m_inactivityTimeout);

	m_useBlmStreaming = Interface::global().parameters[Interface::ParamIeEqUseBlmStreaming].in(equipParameters.c_str()).isSet();

	return true;
}

void Equipment::processDataDessouter()
{
	float timeValCoef;
	std::vector<float> dataPoints;
	if(convertdataDesoutter(timeValCoef, dataPoints) != DEVIO_OK)
		return;

	sendDataHistoDesoutter(timeValCoef, dataPoints);
}

USHORT Equipment::convertdataDesoutter(float& timeValCoef, std::vector<float>& dataPoints)
{
	std::stringstream  ss;
	std::string tmpD;

	USHORT nbHeader = atoi(m_tighteningParameters.curveData.substr(85,2).c_str());
	//*** coef Time Torque Angle ...

	timeValCoef = (float) atof (m_tighteningParameters.curveData.substr(31,14).c_str());
	float trqValCoef = (float) atof (m_tighteningParameters.curveData.substr(47,14).c_str());
	float angValCoef = (float) atof (m_tighteningParameters.curveData.substr(63,14).c_str());
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : timeValCoef = %s - trqValCoef = %f - angValCoef = %f") % id % timeValCoef % trqValCoef % angValCoef;

	const unsigned char* tempBuf = (const unsigned char*)m_tighteningParameters.curveData.c_str() + 91;
	const unsigned char* it = tempBuf;
    const unsigned char* end = tempBuf + m_tighteningParameters.curveData.length() - 91;

	for (; it != end; )
	{
#pragma pack(push)
#pragma pack(1)
		union {
			struct {
				USHORT torque;
				ULONG angle;
			} s;
			unsigned char c[6];
		} u;
#pragma pack(pop)
		for (int k = 0; k < 6 && it != end; ++it, ++k)
		{
			if (it[0] == 0xff && it[1] == 0xfe)
			{
				u.c[k] = '\xff';
				it += 1;
			}
			else if (it[0] == 0xff && it[1] == 0xff)
			{
				u.c[k] = '\xfe';
				it += 1;
			}
			else
				u.c[k] = it[0] - 1;
		}

		dataPoints.push_back((float)u.s.torque * trqValCoef);
		dataPoints.push_back((float)u.s.angle * angValCoef);
		//DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : %d : %f %f") % id % (dataPoints.size() / 2) % dataPoints[dataPoints.size() - 2] % dataPoints[dataPoints.size() - 1];
	}

	return DEVIO_OK;
}

USHORT Equipment::sendDataCurveDesoutter(float timeValCoef, const std::vector<float>& dataPoints)
{
	std::vector<float> torqueData, angleData;
	bool torqueIsValid = false, angleIsValid = false;
	for (int i = 0; i < dataPoints.size(); ++i)
	{
		if ((i % 2) == 0)
		{
			torqueData.push_back(dataPoints[i]);
			torqueIsValid = torqueIsValid || (dataPoints[i] != 0.f);
		}
		else
		{
			angleData.push_back(dataPoints[i]);
			angleIsValid = angleIsValid || (dataPoints[i] != 0.f);
		}
	}

	size_t ulLen = sizeof(DEVIO_SRV_READ) + 2 * sizeof(DEVIO_SRV_OBJECT) + dataPoints.size() * sizeof(float);

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
	memset(pSrvRead.get(), 0, ulLen);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = 3;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	std::ostringstream oss;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "MID7410");
	unsigned __int64 ms = timeValCoef * 1000;
	unsigned __int64 msa = ms * dataPoints.size() / 2;
	DevIODuration step(ms / 1000, ms % 1000);
	DevIOTime horodate = DevIOTime(convertTsDesoutter(m_tighteningParameters.timestamp)) - DevIODuration(msa / 1000, msa % 1000);

	if (true)
	{ // Time constant
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[0];
		strcpy((PSZ)object.aucAddress, "TIMECOEF");
		object.sTime = horodate;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_FLOAT;
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << timeValCoef;
	}
	if (/*torqueIsValid*/ true)
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[1];
		strcpy((PSZ)object.aucAddress, "TORQUE");
		object.sTime = horodate;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>((dataPoints.size() / 2) * sizeof(float));
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>((dataPoints.size() / 2) * sizeof(float));
		object.sValue.sBuffer.pvData = &pSrvRead->sObject[3];
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << torqueData;
	}
	if (/*angleIsValid*/ true)
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[2];
		strcpy((PSZ)object.aucAddress, "ANGLE");
		object.sTime = horodate;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>((dataPoints.size() / 2) * sizeof(float));
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>((dataPoints.size() / 2) * sizeof(float));
		object.sValue.sBuffer.pvData = (float*)&pSrvRead->sObject[3] + (dataPoints.size() / 2);
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << angleData;
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		boost::numeric_cast<ULONG>(ulLen),
		DEVIO_PRIORITY_MIDDLE_HIGH);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	return DEVIO_OK;
}

USHORT Equipment::sendDataHistoDesoutter(float timeValCoef, const std::vector<float>& dataPoints)
{
	if (!Interface::global().curveHistory())
		return sendDataCurveDesoutter(timeValCoef, dataPoints);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\nTightening %d - %s - %s") % m_tighteningParameters.id % m_tighteningParameters.timestamp % m_tighteningParameters.toolSN;
	DEVIO_SRV_HISTORICAL historicalRequest;
	_DEVIO_HISTO_RECORD sRecordT;
	HANDLE historicalHandle;
	std::string ADR_BLOC = "H_CURVE";

	std::vector<std::string> AddData;
	AddData.resize(2);
	AddData[0] = "H_TORQUE";
	AddData[1] = "H_ANGLE";
	USHORT j = 0;


	memset(&historicalRequest,0,sizeof(historicalRequest));
	historicalRequest.sHeader.sPassport.sId.hObjectHandle = DEVIO_NO_HANDLE;
	strcpy((PSZ)historicalRequest.aucEquipmentCallAddress, id.equipmentCallAddress.c_str() );
	strcpy((PSZ)historicalRequest.aucBlocAddress, ADR_BLOC.c_str());
	strcpy((PSZ)historicalRequest.aucEquipmentAddress, id.equipmentAddress.c_str());
	historicalRequest.hEquipmentHandle = handle();
	historicalRequest.hHandle = DEVIO_NO_HANDLE;
	strcpy( (PSZ) historicalRequest.sHistorical.aucDirFileEquipment, "CURVE_H" );

	DevIOStartHistoricalRecord(&historicalRequest, &historicalHandle);

	unsigned __int64 ms = timeValCoef * 1000;
	unsigned __int64 msa = ms * dataPoints.size() / 2;
	DevIODuration step(ms / 1000, ms % 1000);
	DevIOTime horodate = DevIOTime(convertTsDesoutter(m_tighteningParameters.timestamp)) - DevIODuration(msa / 1000, msa % 1000);
	if(historicalHandle)
	{
		if ( dataPoints.size() )
		{
			float timInc = 0.;
			for (size_t i = 0; i <= dataPoints.size()-1; ++i)
			{
				memset(&sRecordT,0,sizeof(_DEVIO_HISTO_RECORD));
				strcpy(reinterpret_cast<char*>(sRecordT.aucDataAddress), AddData[j].c_str());
				
				strcpy((PSZ)sRecordT.aucBlocAddress,ADR_BLOC.c_str());
				sRecordT.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecordT.usObjectType = DEVIO_DATA_FLOAT;

				DevIO::kit::RefValue dValue( static_cast<e_DEVIO_Objects>(DEVIO_DATA_FLOAT),sRecordT.sValue );
				USHORT status = dValue << dataPoints[i];
					
				if (status == DEVIO_OK)
					sRecordT.usState = dValue << dataPoints[i];
						
				sRecordT.sTime = horodate;
				DevIOSetHistoricalRecord(historicalHandle, sRecordT);

				j = 1 - j; // Ping pong
				if (j == 0)
					horodate = horodate + step;
			}

			DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
		}
		else
		{
			DevIOStopHistoricalRecord(historicalHandle, DEVIO_NO_DATA);
			return DEVIO_NO_DATA;
		}
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle, DEVIO_SYSTEM_ERROR);
		return DEVIO_NO_OK;
	}
	return DEVIO_OK;
}

ULONG Equipment::convertTsDesoutter(const std::string &ts)
{
	if(ts.size() != 19)
		return DEVIO_NO_OK;

	struct tm when = {0};
	ULONG ulTime = 0;
	int year = atoi(ts.substr(0,4).c_str());	when.tm_year = year-1900;
	int month = atoi(ts.substr(5,2).c_str());	when.tm_mon = month-1;
	int day = atoi(ts.substr(8,2).c_str());		when.tm_mday = day;
	int hh = atoi(ts.substr(11,2).c_str());		when.tm_hour = hh-1;
	int mm = atoi(ts.substr(14,2).c_str());		when.tm_min = mm;
	int ss = atoi(ts.substr(17,2).c_str());		when.tm_sec = ss;

	TIME_ZONE_INFORMATION timeZoneInfos;
	GetTimeZoneInformation(&timeZoneInfos);
	ulTime = mktime(&when);// - timeZoneInfos.Bias * 60;
	
	return ulTime;
}

} }

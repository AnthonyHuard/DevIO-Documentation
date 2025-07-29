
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
#pragma warning( disable : 4275 4251 4996)
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadOneData.h"
#include "ActionSubscriptions.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

namespace DevIO { namespace IEOpenProtocol {

typedef	std::string(*ExtraDataFct)(ActionSubscription::Data const& d);

std::string Mid900ExtraData(ActionSubscription::Data const& d) {
	auto lg = std::string(d.options.size(), '-');
	auto r = std::string(30, '0') + ActionData::lrZeropadd(lg, 2, false);
	for (auto o : d.options)
		r += ActionData::lrZeropadd(o, 3, true);
	return r;
}

std::map<std::string, ExtraDataFct> mid0008mids = {
	{"0014", nullptr}, {"0017", nullptr}, {"0021", nullptr}, {"0024", nullptr}, {"0034", nullptr}, {"0037", nullptr}, {"0051", nullptr}, {"0054", nullptr},
	{"0060", nullptr}, {"0063", nullptr}, {"0070", nullptr}, {"0073", nullptr}, {"0090", nullptr}, {"0093", nullptr}, {"0100", nullptr}, {"0103", nullptr},
	{"0105", nullptr}, {"0109", nullptr}, {"0120", nullptr}, {"0126", nullptr}, {"0151", nullptr}, {"0154", nullptr}, {"0210", nullptr}, {"0213", nullptr},
	{"0216", nullptr}, {"0219", nullptr}, {"0220", nullptr}, {"0223", nullptr}, {"0241", nullptr}, {"0244", nullptr}, {"0250", nullptr}, {"0253", nullptr},
	{"0261", nullptr}, {"0264", nullptr}, {"0400", nullptr}, {"0403", nullptr}, {"0420", nullptr}, {"0423", nullptr}, {"0500", nullptr}, {"0503", nullptr},
	{"0900", &Mid900ExtraData}};

std::map<std::string, std::string> mid0008extradata = {
	{"0900", ""}
};

ActionSubscription::ActionSubscription(Equipment& equipment, Data const& data, bool connecting)
	: Action(equipment)
	, m_connecting(connecting)
	, m_requestedRevision(data.rev.empty() ? "1" : data.rev)
{
	std::ostringstream oss;
	oss << "MID" << std::setfill('0') << std::setw(4) << data.mid;
	m_midToSubscribe = oss.str();
	if (m_requestedRevision.empty())
		m_requestedRevision = "1";

	decltype(mid0008mids)::const_iterator mii;
	if ((mii = mid0008mids.find(m_midToSubscribe.substr(3, 4))) != mid0008mids.end() && mii->second != nullptr)
	{
		m_midToSubscribe = "MID0008";
		m_parameters = ActionData::lrZeropadd(data.mid, 4, true) + ActionData::lrZeropadd(data.rev, 3, true);
		std::string extraData = mii->second != nullptr ? (*mii->second)(data) : "";
		m_parameters += ActionData::lrZeropadd(extraData, 2, false) + extraData;
	}
	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_USHORT;
}

std::string ActionSubscription::traceName() const
{
	return "Data / Events subscription";
}

void ActionSubscription::clean()
{
	Action::clean();
}



Action::Result ActionSubscription::start()
{
	if (m_connecting || m_equipment.connected())
	{
		strcpy((PSZ)m_object.aucAddress, m_midToSubscribe.c_str()); //Code MID
		if (m_parameters.empty())
			m_parameters = "1";

		DevIO::kit::RefValue devioValue((e_DEVIO_Objects)m_object.usType, m_object.sValue);
		devioValue << m_requestedRevision;
		return startSubAction(new ActionReadOneData(m_equipment, m_object, m_parameters), this, &ActionSubscription::subActionReadObjectCompleted);
	}

	return Failed;
}

Action::Result ActionSubscription::subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) ==> %s : failed") % m_equipment.id %m_midToSubscribe;
		return Failed;
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s) ==> %s : success") % m_equipment.id %m_midToSubscribe;
	m_equipment.setSubscribed(m_midToSubscribe);

	return Completed;
}

} }


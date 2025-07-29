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
#include "Action.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OPCUAClientIE {
// class Action
Action::Action(Equipment & equipment)
	: m_equipment(equipment)
{
}

Action::~Action()
{
}

Action::Result Action::doStart()
{
	traceStart();
	return start();
}

void Action::cleanRecursively()
{
	if (m_pendingSubAction.get())
	{
		m_pendingSubAction->subAction().cleanRecursively();
		m_pendingSubAction.reset();
	}

	clean();

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Canceling %s")
		% m_equipment.id
		% traceName();
}

void Action::traceStart() const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Beginning %s")
		% m_equipment.id
		% traceName();
}

void Action::traceEnd(Result result) const
{
	if (result == Completed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Ending %s with success")
			% m_equipment.id
			% traceName();
	}
	else // result == Failed
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Ending %s with error")
			% m_equipment.id
			% traceName();
	}
}

Action::Result Action::startSubActionImpl(PendingSubActionBase * pendingSubAction)
{
	PendingSubActionBase::Ptr newSubAction(pendingSubAction);

	if (m_pendingSubAction.get())
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_pendingSubAction->subAction().cleanRecursively();
	}

	m_pendingSubAction = newSubAction;
	newSubAction.reset();

	// Démarrer la sous-action
	Result result = m_pendingSubAction->subAction().doStart();
	if (result == StillActive)
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return StillActive;
	}

	// La sous-action est terminée.
	PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
	m_pendingSubAction.reset();
	completedSubAction->subAction().traceEnd(result);
	return completedSubAction->notifyCompletion(result);
}
bool Action::checkEquipmentConnected()
{
	if (m_equipment.connected()) return true;

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) disconnected")
		% m_equipment.id;
	return false;
}
void Action::replaceAll(std::string& str, const std::string& from, const std::string& to)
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
std::string Action::equipmentNodeName()
{
	std::string nodeName = "";
	std::string equipmentIndex = m_equipment.getEquipmentIndex();
	std::string equipmentAddress(m_equipment.equipmentBranch());

	if (equipmentIndex.length() == 0)
	{
		nodeName = "/" + Interface::global().getNamespaceIndex() + ":";
		nodeName += equipmentAddress;
	}
	else
	{
		nodeName = "/" + equipmentIndex + ":";
		replaceAll(equipmentAddress, Interface::global().getSeparator(), "/" + equipmentIndex + ":");
		nodeName += equipmentAddress;
	}

	return nodeName;
}

std::string Action::blocNodeName(const std::string& blocAddress, const std::string& blocParameters, std::string& blocIndex)
{
	std::string nodeName = equipmentNodeName();
	std::string equipmentIndex = m_equipment.getEquipmentIndex();
	if (!Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)blocParameters.c_str()).isSet())
	{
		if (equipmentIndex.length() == 0)
		{
			nodeName += "/" + Interface::global().getNamespaceIndex() + ":";
			nodeName += blocAddress;
		}
		else
		{
			nodeName += "/" + equipmentIndex + ":";
			std::string nodeAddress = blocAddress;
			replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + equipmentIndex + ":");
			nodeName += nodeAddress;
		}
	}
	else
	{
		Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)blocParameters.c_str()).getValue(blocIndex);
		nodeName += "/" + blocIndex + ":";
		std::string nodeAddress = blocAddress;
		replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + blocIndex + ":");
		nodeName += nodeAddress;
	}

	return nodeName;
}

std::string Action::getNodeNameDefaultBloc(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters)
{
	std::string nodeName = equipmentNodeName();
	std::string equipmentIndex = m_equipment.getEquipmentIndex();
	if (!Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)object.aucParameters).isSet())
	{
		if (equipmentIndex.length() == 0)
		{
			nodeName += "/" + Interface::global().getNamespaceIndex() + ":";
			nodeName += dataAddress;
		}
		else
		{
			nodeName += "/" + equipmentIndex + ":";
			std::string nodeAddress = dataAddress;
			replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + equipmentIndex + ":");
			nodeName += nodeAddress;
		}
	}
	else
	{
		std::string dataIndex = "";
		Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)object.aucParameters).getValue(dataIndex);
		nodeName += "/" + dataIndex + ":";
		std::string nodeAddress = dataAddress;
		replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + dataIndex + ":");
		nodeName += nodeAddress;
	}

	return nodeName;
}

std::string Action::getNodeNameUABloc(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters)
{
	std::string blocIndex = "";
	std::string equipmentIndex = m_equipment.getEquipmentIndex();
	std::string nodeName = blocNodeName(blocAddress, blocParameters, blocIndex);
	if (!Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)object.aucParameters).isSet())
	{
		if (blocIndex.length() == 0)
		{
			if (equipmentIndex.length() == 0)
			{
				nodeName += "/" + Interface::global().getNamespaceIndex() + ":";
				nodeName += dataAddress;
			}
			else
			{
				nodeName += "/" + equipmentIndex + ":";
				std::string nodeAddress = dataAddress;
				replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + equipmentIndex + ":");
				nodeName += nodeAddress;
			}
		}
		else
		{
			nodeName += "/" + blocIndex + ":";
			std::string nodeAddress = dataAddress;
			replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + blocIndex + ":");
			nodeName += nodeAddress;
		}
	}
	else
	{
		std::string dataIndex = "";
		Interface::global().parameters[Interface::ParamIeEqNamespaceIndex].in((PCSTR)object.aucParameters).getValue(dataIndex);
		nodeName += "/" + dataIndex + ":";
		std::string nodeAddress = dataAddress;
		replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + dataIndex + ":");
		nodeName += nodeAddress;
	}

	return nodeName;
}

std::string Action::getNodeName(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters)
{
	std::string nodeName = "";
	if (Interface::global().addressID() || m_equipment.nodeID())
	{
		nodeName = dataAddress;
	}
	else
	{
		if (blocAddress == DEFAULT_BLOC_NAME_ADDRESS) //Item dans la branche équipement
			nodeName = getNodeNameDefaultBloc(object, dataAddress, blocAddress, blocParameters);
		else
			nodeName = getNodeNameUABloc(object, dataAddress, blocAddress, blocParameters);
	}

	return nodeName;
}
}}
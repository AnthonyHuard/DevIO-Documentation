//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Action.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


// class Action

Action::Action(Equipment & equipment)
	: m_equipment( equipment )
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
	if ( m_pendingSubAction.get() )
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
	if ( result == Completed )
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
	PendingSubActionBase::Ptr newSubAction( pendingSubAction );

	if ( m_pendingSubAction.get() )
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_pendingSubAction->subAction().cleanRecursively();
	}

	m_pendingSubAction = newSubAction;
	newSubAction.reset();

	// Démarrer la sous-action
	Result result = m_pendingSubAction->subAction().doStart();
	if ( result == StillActive )
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return StillActive;
	}

	// La sous-action est terminée.
	PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
	m_pendingSubAction.reset();
	completedSubAction->subAction().traceEnd( result );
	return completedSubAction->notifyCompletion( result );
}

Action::Result Action::checkXmlError(xmlDocPtr pXmlDoc, std::string& xmlError)
{
	if (pXmlDoc == NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No XML document recorded");
		return Failed;
	}

	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(pXmlDoc);

	if (pXmlRootNode == NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error XML Get Root");
		xmlFreeDoc(pXmlDoc);
		return Failed;
	}

	if (pXmlRootNode->type != XML_ELEMENT_NODE)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error Node XML Get Root");
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	if (pXmlRootNode->name != DevIO::kit::isolat1ToUTF8(XML_NODE_RESPONSE) || xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ERROR) == NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n pXmlRootNode->name (%s)") % DevIO::kit::UTF8Toisolat1(pXmlRootNode->name);
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	xmlError = DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ERROR));

	if (xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION) == NULL)
	{
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	if (xmlErrorToDevioErro(xmlError) != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error in XML Response ! (%s) (%s)") % xmlError % DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(pXmlRootNode));
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	xmlCleanupParser();
	return Completed;
}


bool Action::checkEquipmentConnected()
{
	if ( m_equipment.connected() ) return true;

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) disconnected")
		% m_equipment.id;
	return false;
}

USHORT Action::httpStatusToDevioStatus(long httpStatus)
{
	USHORT usError=DEVIO_MAX_ECHANGES;

	if(httpStatus == 200)
		usError=DEVIO_OK;
	else if(httpStatus == 400)
		usError=DEVIO_BAD_PARAMETERS;
	else if(httpStatus == 401)
		usError=DEVIO_AUTHENTICATION_FAILURE;
	else if(httpStatus == 403)
		usError=DEVIO_ACCES_DENIED;
	else if(httpStatus >= 300 && httpStatus <= 310) //redirection erreur pour SIGFOX
		usError=DEVIO_NOT_FOUND;
	else if(httpStatus == 404)
		usError=DEVIO_NOT_FOUND;
	else if(httpStatus == 500)
		usError=DEVIO_ILLEGAL;

	return usError;
}

USHORT Action::xmlErrorToDevioErro(const std::string& xmlError)
{
	USHORT xmlErrorCode = 0;

	if (StringToValue<USHORT>(xmlError.c_str(), xmlErrorCode))
	{
		if (xmlErrorCode == 0)
			return DEVIO_OK;
		else
			return DEVIO_NO_OK;
	}

	return DEVIO_NOT_SUPPORTED;
}

void Action::tokenize(std::vector<std::string> &Field, std::string text, std::string  delim)
{
	while (text.size() != 0)
	{
		std::string::size_type p = text.find(delim);
		if (p == std::string::npos)
		{
			Field.push_back(text);
			text = "";
		}
		else
		{
			if (p == 0)
			{
				Field.push_back("");
				text.erase(0, p + 1);
			}
			else
			{
				Field.push_back(text.substr(0, p));
				text.erase(0, p + 1);
			}
		}
	}
}

} }
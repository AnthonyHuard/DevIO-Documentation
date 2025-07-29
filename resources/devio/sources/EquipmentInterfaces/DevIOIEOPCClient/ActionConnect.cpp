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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace IEOpcClient {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) : Connection Processing ........") % m_equipment.id;

	size_t retry = 0;

	while( !Interface::global().isServerInitialized() &&  retry <= Interface::global().defaultMaxRetry() )
	{
		Interface::global().restartAllOpc();
		retry += 1;
	}

	if( Interface::global().isServerInitialized() )
	{
		if( m_equipment.serverConnected() )
		{
			if( parseEquipment() )
			{
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				m_equipment.setConnected(true);
				m_equipment.wantToStop(false);
				return Completed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Branch (address equipment) not found or doesnt exist") % m_equipment.id;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);

				if( ! Interface::global().isDisconnectAllEquipments() )
				{
					Interface::global().disconnectServer();
					Interface::global().terminateEntry();
				}

				return Failed;
			}
		}
	}

	if( ! Interface::global().isDisconnectAllEquipments() )
	{
		Interface::global().disconnectServer();
		Interface::global().terminateEntry();
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Server not connected or doesnt exist") % m_equipment.id;
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);
	return Failed;
}
//************************** ParseEquipement Nveau 0 ************************************************************************
//Trouver l'équipement dans le serveur OPC
bool ActionConnect::parseEquipment()
{
	StringList vBranch;
	if (Interface::global().getSeparator().empty())
		vBranch.push_back(m_equipment.getAddress());
	else
		DecodeTools::tokenize( vBranch, m_equipment.getAddress(), Interface::global().getSeparator() );

	SOCmnPointer<SOCltBrowseObject> pBrowser = Interface::global().getServer()->getNameSpaceBrowser();
	pBrowser.addRef();

	if( pBrowser.isNotNull() )
	{
		if( pBrowser->isExpandable() )
		{
			SOCmnList<SOCltBrowseObject> objectList;
			pBrowser->expand(SOCMNOBJECT_TYPE_NODE, objectList);
			SOCmnListPosition pos = objectList.getStartPosition();

			while(pos)
			{
				SOCmnPointer<SOCltBrowseObject> pNext = objectList.getNext(pos);
				pNext.addRef();

				if( pNext.isNotNull() )
				{
					SOCmnString soCmnName = pNext->getDisplayName();
					SOCmnString soCmnPath = pNext->getPath();

					if( soCmnName.isEmpty() || soCmnPath.isEmpty() )
					{
						return false;
					}

					std::string name = (const char*)soCmnName;
					std::string path = (const char*)soCmnPath;
					
					if( pNext->getObjectType() == SOCMNOBJECT_TYPE_NODE)
					{
						if( name == vBranch[0] )
						{
							if( vBranch.size() == 1 )
							{
								m_equipment.setBranchEquip(pNext);
								return true;
							}
							else
							{
								return parseEquipment(vBranch, pNext, 1);
							}
						}
					}
				}
			}
			objectList.destroy();
		}
	}
	return false;
}
//******************* Parse Branche2 Niveau N ********************************************************************************
bool ActionConnect::parseEquipment(StringList &vBranch, SOCmnPointer<SOCltBrowseObject> &pBrowser, int index)
{	
	if( pBrowser->isExpandable() )
	{
		SOCmnList<SOCltBrowseObject> objectList;
		pBrowser->expand(SOCMNOBJECT_TYPE_NODE, objectList);
		SOCmnListPosition pos = objectList.getStartPosition();

		while(pos)
		{
			SOCmnPointer<SOCltBrowseObject> pNext = objectList.getNext(pos);
			pNext.addRef();

			if( pNext.isNotNull() )
			{
				SOCmnString soCmnName = pNext->getDisplayName();
				SOCmnString soCmnPath = pNext->getPath();

				if( soCmnName.isEmpty() || soCmnPath.isEmpty() )
				{
					return false;
				}

				std::string name = (const char*)soCmnName;
				std::string path = (const char*)soCmnPath;

				if( pNext->getObjectType() == SOCMNOBJECT_TYPE_NODE)
				{
					if( index < vBranch.size() )
					{
						if( name == vBranch[index] )
						{
							if( vBranch.size() - index  == 1)
							{
								m_equipment.setBranchEquip(pNext);
								return true;
							}
							else
							{
								index++;
								return parseEquipment(vBranch, pNext, index);
							}
						}
					}
				}
			}
		}
		objectList.destroy();
	}
	return false;
}

} }

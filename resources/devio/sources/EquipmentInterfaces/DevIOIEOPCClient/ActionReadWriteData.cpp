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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "Interface.h"
#include "ActionReadWriteData.h"
#include "Equipment.h"
#include "DevIoKitTime.h"
#include "DevIOKitTrace.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace IEOpcClient {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_DISCONNECTION );
}

bool ActionReadWriteData::setup()
{
	return true;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}
//********************* CONNECT GROUP *****************************
bool ActionReadWriteData::connectGroup(std::string &groupName)
{
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()) && !pNext->isStarted() )
		{
			if( pNext->start() )
				return true;
			
		}
	}

	return false;
}
//************* TEST CONNECTION GROUP *******************************
bool ActionReadWriteData::isGroupConnected(std::string &groupName)
{
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()) && pNext->isStarted())
		{
			return true;
		}
	}

	return false;
}
//************* ADD GROUP *******************************************
bool ActionReadWriteData::addGroup(std::string &groupName, std::string &sBloc, USHORT updateRate)
{
	SOCmnPointer<Group> group = (Group*)Interface::global().getServer()->addGroup(_T(groupName.c_str()), updateRate);
	group.addRef();

	if ( group.isNotNull() )
	{
		group->setDataRetrieval((ClientGroup::dataRetrieval)SODAC_CFG_DATA_RETRIEVAL_ASYNCADVISE);
		group->setBlocAddress(sBloc);
		m_equipment.addGroup(group);
		return true;
	}
		
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n ActionReadWriteData:: Cannot add Group (%s)" )%groupName;
	return false;
}
//*********** TEST GROUP ADDED **************************************
bool ActionReadWriteData::isGroupAdded(std::string &groupName)
{
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()))
		{
			return true;
		}
	}

	return false;
}


//**************** ADD ITEMS TO GROUP ****************************************
void ActionReadWriteData::addDataItems(std::string &groupName, size_t blocNo)
{
	std::ostringstream data;
	std::string sData;
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()))
		{
			for(int usCmp = 0 ; usCmp < m_readWriteRequest->usNumberOfData ; usCmp++)
			{
				SOCmnPointer<Item> item;
				SOCmnPointer<Item> itemTemp;
				int index = -1;
				std::string dataAddress,itemAddress, blocAddress;
				data.str("");

				data << m_readWriteRequest->sObject[usCmp].aucAddress;
				dataAddress = data.str();
				itemAddress = dataAddress;

				if( Interface::global().getArrayParam() )
				{
					index = decodeElementArrayAddress(dataAddress, itemAddress);
				}

				if (Interface::global().addressID())
				{
					sData = itemAddress;
				}
				else
				{
					data.str("");
					data << m_readWriteRequest->aucBlocAddress;
					blocAddress = data.str();

					if( data.str() == DEFAULT_BLOC_NAME_ADDRESS )//Item dans la branche équipement (pas de sous-branche)
					{
						data.str("");
						data << m_equipment.getAddress() << Interface::global().getSeparator() << itemAddress ;
					}
					else
					{
						data.str("");
						data << m_equipment.getAddress() << Interface::global().getSeparator() 
							 << m_readWriteRequest->aucBlocAddress << Interface::global().getSeparator() 
							 << itemAddress ;
					}

					sData = data.str();
				}

				isItemAdded(pNext, sData, itemTemp);
	
				if( itemTemp.isNotNull() )
				{
					itemTemp.addRef();

					if( Interface::global().getArrayParam() && index >= 0)
						itemTemp->setMapArray(index, dataAddress);
				}
				else
				{
					item = (Item *)( pNext->addItem(_T(sData.c_str())) );

					if( item.isNotNull() )
					{
						item.addRef();
						item->setBlocAddressAndHandle(blocAddress, m_readWriteRequest->hBlocHandle, blocNo); //sauvegarder l'adresse bloc
						item->setDevioAddressAndHandle(itemAddress, m_readWriteRequest->sObject[usCmp].hHandle); //sauvegarder l'adresse data
						item->setDevioValue(m_readWriteRequest->sObject[usCmp].usType, &m_readWriteRequest->sObject[usCmp].sValue); //sauvegarder la valeur et son type
						item->setEquipmentAddressAndHandle(m_equipment.getFullAddress(), m_readWriteRequest->hEquipmentHandle); //sauvegarder l'adresse équipment
						item->setIndex(usCmp); // Sauvegarder l'index
						if( Interface::global().getArrayParam() && index >= 0)
							item->setMapArray(index, dataAddress);
					}
					else
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n ActionReadWriteData:: Cannot add Item (%s)" )%sData;
					}
				}
			}
		}
	}	
}
//*******************************************************************************
void ActionReadWriteData::setStateDataRead(std::string &groupName, USHORT state)
{
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()))
		{
			SOCmnList<Item>* listItems = reinterpret_cast< SOCmnList<Item>* >( pNext->getLeafList());
			SOCmnListPosition pos2 = listItems->getStartPosition();

			while(pos2) 
			{
				Item* pNext2 = listItems->getNext(pos2);
				USHORT devioTypeIO = DEVIO_MAX_IOTYPE;
				DecodeTools::OpcToDevioTypeIO( pNext2->getAccessRights(), devioTypeIO);

				if( !pNext2->isStarted() )
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = DEVIO_DISCONNECTION;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();
				}
				else if( devioTypeIO == DEVIO_MAX_IOTYPE || devioTypeIO == DEVIO_OUTPUT )
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = DEVIO_BAD_CONFIG;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();	
				}
				else
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = state;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();	
				}
			}
		}
	}
}

void ActionReadWriteData::setStateDataWrite(std::string &groupName, USHORT state)
{
	SOCmnListPosition pos = m_equipment.getGroupObject().getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_equipment.getGroupObject().getNext(pos);
		pNext.addRef();

		if( pNext->getName() == _T(groupName.c_str()))
		{
			SOCmnList<Item>* listItems = reinterpret_cast< SOCmnList<Item>* >( pNext->getLeafList());
			SOCmnListPosition pos2 = listItems->getStartPosition();

			while(pos) 
			{
				Item* pNext2 = listItems->getNext(pos2);
				USHORT devioTypeIO = DEVIO_MAX_IOTYPE;
				DecodeTools::OpcToDevioTypeIO( pNext2->getAccessRights(), devioTypeIO);

				if( !pNext2->isStarted() )
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = DEVIO_DISCONNECTION;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();
				}
				else if( devioTypeIO == DEVIO_MAX_IOTYPE || devioTypeIO == DEVIO_INPUT )
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = DEVIO_BAD_CONFIG;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();	
				}
				else
				{
					m_readWriteRequest->sObject[pNext2->getIndex()].usState = state;
					m_readWriteRequest->sObject[pNext2->getIndex()].sTime = DevIOTime::now();	
				}
			}
		}
	}
}

void ActionReadWriteData::isItemAdded(SOCmnPointer<Group>& pGroup, const std::string &itemAddress, SOCmnPointer<Item>& item)
{
	SOCmnList<SOCmnElement> itemList = *(pGroup->getLeafList());
	SOCmnListPosition pos = itemList.getStartPosition();

	while(pos)
	{
		SOCmnPointer<Item> pNext = (Item*)itemList.getNext(pos);
		pNext.addRef();
		std::string path = (const char*)pNext->getItemID();

		if( path == itemAddress )
		{
			item = pNext;
			return;
		}
	}
}

int ActionReadWriteData::decodeElementArrayAddress(const std::string &address, std::string &itemAddress)
{
	size_t pos = address.rfind("[");

	if( pos != std::string::npos )
	{
		size_t pos2 = address.rfind("]");

		if( pos2 != std::string::npos )
		{
			std::string sIndex = address.substr(pos+1, pos2-pos-1);

			if(sIndex.length() != 0 )
			{
				if( isDigit(sIndex) )
				{
					itemAddress = address.substr(0, pos);
					return atoi(sIndex.c_str());
				}
			}
		}
	}
	return -1;
}

bool ActionReadWriteData::isDigit(const std::string& s)
{
    std::string::const_iterator it = s.begin();

    while (it != s.end() && isdigit(*it) ) ++it;

    return !s.empty() && it == s.end();
}

} }

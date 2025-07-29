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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionWriteData.h"
#include "Interface.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"
#include <string>
#include <iostream>

namespace DevIO { namespace IEOpcClient {

// class ActionReadData
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest ) 
{
}

std::string ActionWriteData::traceName() const
{
	return "Writing Data";
}

Action::Result ActionWriteData::start()
{
	if (m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") 
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}


	if( !m_equipment.connected() || m_equipment.disconnectionWaiting() )
	{
		
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Not connected") % m_equipment.id;	
		setAllDataState(DEVIO_DISCONNECTION);
		return Failed;
	}

	if (! m_equipment.serverConnected() ) // Si le Serveur n'est pas Connecté -----> envoyer une déconnexion non sollicitée aux équipements
	{
		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									"",
									"" ,
									(PSZ)m_equipment.getFullAddress().c_str(),
									"");

		setAllDataState(DEVIO_DISCONNECTION);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Server not connected") % m_equipment.id;
		return Failed;
	}
	
	std::ostringstream bloc;
	std::string sBloc, groupName;

	Interface::global().parameters[ Interface::ParamBlocUpdateRate ].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(m_updateRate);

	bloc << m_equipment.getFullAddress() << "_" << m_readWriteRequest->aucBlocAddress; // Unique Group Name
	groupName = bloc.str();
	bloc.str("");
	bloc <<  m_readWriteRequest->aucBlocAddress;
	sBloc = bloc.str();

	if ( isGroupAdded(groupName) ) // Si le bloc (Group) est ajouté deja et connecté
	{
		if( isGroupConnected(groupName) )
		{
			setWriteValue(groupName);
			return Completed;
		}
		else
		{
			connectGroup(groupName); //Essayer de connecter le groupe (bloc)

			if( isGroupConnected(groupName) )
			{
				setWriteValue(groupName);
				return Completed;
			}
			else
			{
				setStateDataWrite(groupName, DEVIO_DISCONNECTION);
				return Failed;;
			}
		}
	}
	else if( addGroup(groupName, sBloc, m_updateRate) ) //Essayer de connecter les groupes (blocs)
	{
		size_t blocNo = m_equipment.registerBloc(m_readWriteRequest.data());
		addDataItems(groupName, blocNo); //Ajout du bloc et ses items(data)
		connectGroup(groupName); //Essayer de connecter le groupe (bloc)

		if( isGroupConnected(groupName) )
		{
			setWriteValue(groupName);
			return Completed;
		}
		else
		{
			setStateDataWrite(groupName, DEVIO_DISCONNECTION);
			return Failed;
		}
	}

	setAllDataState(DEVIO_NO_OK);
	return Failed;
}

VOID ActionWriteData::setWriteValue(std::string &groupName)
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
				SOCmnPointer<Item>	item;
				int index = -1;
				SOCmnVariant		variant, currentVal;
				VARTYPE varType	  = VT_EMPTY;
				_PDEVIO_VALUE		psValue;
				USHORT				usDevIOObjectType;
				std::string dataAddress,itemAddress;
				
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

				item = (Item *)( pNext->getItem(_T(sData.c_str())) );

				if ( item.isNotNull() )
				{
					item.addRef();

					if( index >= 0)
						item->setMapArray(index, dataAddress);

					usDevIOObjectType = m_readWriteRequest->sObject[usCmp].usType;
					psValue = &m_readWriteRequest->sObject[usCmp].sValue;
					varType = item->getNativeDatatype();
					currentVal = item->getValOpc();

					variant.init(varType);
					if( DecodeTools::DevioToOpcValue(usDevIOObjectType, *psValue, variant, currentVal, Interface::global().getArrayParam(), index) != VT_EMPTY )
					{
						if( item->setWriteValue((LPCVARIANT)variant))
						{
							if (item->write() != S_OK )
							{
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n The value Failed to be written has not been wrote in Item");
								m_readWriteRequest->sObject[usCmp].usState = DEVIO_NO_OK;
								m_readWriteRequest->sObject[usCmp].sTime = DevIOTime::now();
							}
							else
							{
								m_readWriteRequest->sObject[usCmp].usState = DEVIO_OK;
								m_readWriteRequest->sObject[usCmp].sTime = DevIOTime::now();
							}
						}
						else
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n The value to be written has not been set in Item");
							m_readWriteRequest->sObject[usCmp].usState = DEVIO_NO_OK;
							m_readWriteRequest->sObject[usCmp].sTime = DevIOTime::now();
						}
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n The value type doesn't match DevIO-OPC in Item");
						m_readWriteRequest->sObject[usCmp].usState = DEVIO_ILLEGAL;
						m_readWriteRequest->sObject[usCmp].sTime = DevIOTime::now();
					}
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n The Item doesn't exist");
					m_readWriteRequest->sObject[usCmp].usState = DEVIO_DISCONNECTION;
					m_readWriteRequest->sObject[usCmp].sTime = DevIOTime::now();
				}
			}
		}
	}
}
}}

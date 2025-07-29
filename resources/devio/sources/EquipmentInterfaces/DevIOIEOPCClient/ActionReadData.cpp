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

#include "ActionReadData.h"
#include "Interface.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"
#include <string>
#include <iostream>

namespace DevIO { namespace IEOpcClient {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest ) 
{
}

std::string ActionReadData::traceName() const
{
	return "Reading Data";
}

Action::Result ActionReadData::start()
{
	if (m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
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

	bloc << m_equipment.getFullAddress() << "_" << m_readWriteRequest->aucBlocAddress;
	groupName = bloc.str();
	bloc.str("");
	bloc <<  m_readWriteRequest->aucBlocAddress;
	sBloc = bloc.str();

	if ( isGroupAdded(groupName) ) // Si le bloc (Group) est ajouté deja et connecté
	{
		if( isGroupConnected(groupName) )
		{
			setStateDataRead(groupName, DEVIO_NO_BD_REFRESH);
			return Completed;
		}
		else
		{
			connectGroup(groupName); //Essayer de connecter le groupe (bloc)

			if( isGroupConnected(groupName) )
			{
				setStateDataRead(groupName, DEVIO_NO_BD_REFRESH);
				return Completed;
			}
			else
			{
				setStateDataRead(groupName, DEVIO_NO_OK);
				return Completed;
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
			setStateDataRead(groupName, DEVIO_NO_BD_REFRESH);
			return Completed;
		}
		else
		{
			setStateDataRead(groupName, DEVIO_NO_OK);
			return Completed;
		}
	}
	
	setAllDataState(DEVIO_NO_OK);
	return Failed;
}

}}

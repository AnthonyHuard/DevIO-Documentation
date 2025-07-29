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

#ifndef _opcclient_actionreadwritedata_h_
#define _opcclient_actionreadwritedata_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "ActionDiscovery.h"

namespace DevIO { namespace IEOpcClient
{

	class ActionReadWriteData : public Action
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void	clean();
			virtual bool	setup();
			virtual void	setAllDataState( USHORT usState );
			virtual bool	connectGroup( std::string &groupName );
			virtual bool	isGroupConnected( std::string &groupName );
			virtual bool	isGroupAdded( std::string &groupName );
			virtual bool	addGroup( std::string &groupName, std::string &sBloc, USHORT updateRate );
			virtual void	addDataItems( std::string &groupName, size_t blocNo);
			virtual void	setStateDataRead(std::string &groupName, USHORT state);
			virtual void	setStateDataWrite(std::string &groupName, USHORT state);
			virtual void	isItemAdded(SOCmnPointer<Group>& pGroup, const std::string &itemAddress, SOCmnPointer<Item>& item);
			virtual int		decodeElementArrayAddress(const std::string &address, std::string &itemAddress);
			virtual bool	isDigit(const std::string& s);


			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif

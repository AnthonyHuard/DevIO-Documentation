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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "Interface.h"
#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "EventTimerEquipment.h"
#include "EventUnsollicitedRead.h"


using namespace std;

namespace DevIO { namespace IEOpcClient {

Equipment::AllBlocList Equipment::m_allBlocList;
DevIOMutex Equipment::m_allBlocListMutex;


typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return ;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	:id(aId),
	m_connected(false),
	m_wantToStop(false),
	m_address(aId.equipmentAddress)
{
	m_vGroup.create(SOCMNLIST_TYPE_ORG_LIST | SOCMNLIST_TYPE_KEY_NO | SOCMNLIST_TYPE_OBJ_OBJECT);
	m_timer.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	m_timer.stop();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}

	disconnectAllGroups();
	eraseAllGroups();

	DevIOScopedLock sl(m_allBlocListMutex);
	m_allBlocList.erase(id);
}

bool Equipment::serverConnected()
{
	if ( Interface::global().getServer().isNotNull() && Interface::global().getServer()->isStarted() )
	{
		return true;
	}

	return false;
}

bool Equipment::connected()
{
	return m_connected;
}

void Equipment::eraseAllGroups()
{ 
	if (!m_vGroup.isInit())
		return;

	SOCmnListPosition pos = m_vGroup.getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_vGroup.getNext(pos);
		pNext.addRef();

		if( pNext.isNotNull() )
		{
			Interface::global().getServer()->removeBranch(pNext);
			pNext->removeAllAdditionalElements();
			pNext->removeAllLeaves();
			pNext->removeAllBranches();
		}
	}

	m_vGroup.destroy();
}

void Equipment::disconnectAllGroups()
{ 
	if (!m_vGroup.isInit())
		return;

	SOCmnListPosition pos = m_vGroup.getStartPosition();

	while(pos)
	{
		SOCmnPointer<Group> pNext = m_vGroup.getNext(pos);
		pNext.addRef();

		if(pNext.isNotNull() && pNext->isConnected() )
		{
			if( !pNext->disconnect() )
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n disonnectAllGroup :: cannot disconnect Group" );
			}
		}
	}
}

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timer.stop();
	m_connected = connected;
}


void Equipment::cancelAllActions()
{
	m_timer.stop();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop(bool bWantToStop)
{
	m_wantToStop = bWantToStop;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timer.start(delay);
}

bool Equipment::isRunning()
{
	return m_timer.isRunning();
}

void Equipment::stopTimer()
{
	m_timer.stop();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );	
}


void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				//m_actions.front()->doStart();
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::setEquipmentAdress( PUCHAR  pszAddress )
{
	m_address = (PCSTR)pszAddress;
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timer )) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(EventUnsollicitedRead & evnt)
{
	try
	{
		// DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Item (%s) :: Processing EventUnsollicitedRead ") % evnt.m_id ;

		int usCmp = 0;

		BlocPtr bloc;
		{
			DevIOScopedLock sl(m_allBlocListMutex);
			bloc = m_allBlocList[id][evnt.m_blocNo];
		}
		BlocDescPtr blocDesc;
		if (bloc.get() == 0)
		{
			DevIOScopedLock sl(m_blocListMutex);
			blocDesc = m_blocList[evnt.m_blocNo];
		}
		if (bloc.get() == 0 && blocDesc.get() != 0)
		{
			bloc.reset(new Bloc);
			bloc->request.reset(reinterpret_cast<PDEVIO_SRV_READ>(new char[sizeof(DEVIO_SRV_READ) + (blocDesc->totalNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT) + blocDesc->totalAdditionalLength]));
			memset(bloc->request.get(), 0, sizeof(DEVIO_SRV_READ)); // header only
			bloc->currentAdditionalLength = 0;
			bloc->blocDesc = blocDesc;

			ReadRequestPtr pSrvRead = bloc->request;
			pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
			pSrvRead->hEquipmentHandle						= evnt.m_hEquipmentHandle;
			pSrvRead->hBlocHandle							= evnt.m_hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress),evnt.m_equipmentAddress.c_str() );
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), "");
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),evnt.m_blocAdress.c_str());

			DevIOScopedLock sl(m_allBlocListMutex);
			m_allBlocList[id][evnt.m_blocNo] = bloc;
		}

		if (bloc.get() == 0)
		{
			ULONG usLen = 0;
			ULONG usPvDataPos = 0;
			if( evnt.m_mapArray.size() != 0 && Interface::global().getArrayParam() )
			{
				usLen = sizeof(DEVIO_SRV_READ) + evnt.m_val.sBuffer.usLengthMax + (evnt.m_mapArray.size()) * sizeof( DEVIO_SRV_OBJECT );
				usPvDataPos = sizeof(DEVIO_SRV_READ) +  (evnt.m_mapArray.size()) * sizeof( DEVIO_SRV_OBJECT );
			}
			else
			{
				if( evnt.m_typeVal == DEVIO_DATA_ARRAY || evnt.m_typeVal == DEVIO_DATA_STRING )
				{
					if( evnt.m_val.sBuffer.usLength != 0 && evnt.m_val.sBuffer.usLength <=  evnt.m_val.sBuffer.usLengthMax )
					{
						usLen = sizeof(DEVIO_SRV_READ) + evnt.m_val.sBuffer.usLengthMax;
						usPvDataPos = sizeof(DEVIO_SRV_READ);
					}
					else
						throw ErrorTypeUnsupported("\n UnsollicitedRead:: Size Error !!!!");
				}
				else
					usLen = sizeof(DEVIO_SRV_READ);
			}

			DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead;			
			pSrvRead.reset((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
			memset(pSrvRead.get(),0,usLen);

			pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
			pSrvRead->hEquipmentHandle						= evnt.m_hEquipmentHandle;
			pSrvRead->hBlocHandle							= evnt.m_hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

			if( evnt.m_mapArray.size() != 0 && Interface::global().getArrayParam() )
				pSrvRead->usNumberOfData = evnt.m_mapArray.size() + 1;
			else
				pSrvRead->usNumberOfData = 1;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress),evnt.m_equipmentAddress.c_str() );
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), "");
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),evnt.m_blocAdress.c_str());

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			usPvDataPos = 0;
			if (setObjectValue(object, evnt, (PCHAR)(pSrvRead.get() + 1), usPvDataPos))
			{
				DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_READ,
								pSrvRead.get(),
								usLen,
								DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
			}

			return;
		}

		DEVIO_SRV_READ& request = *bloc->request;
		DataPresence::iterator already = bloc->presence.find(evnt.m_index);
		if (already != bloc->presence.end())
		{
			while (!sendBloc(bloc))
			{
				DevIOScopedLock sl(m_blocListMutex);
				blocDesc = m_blocList[evnt.m_blocNo];
				if (blocDesc.get() == 0)
					break;
			}
		}

		usCmp = request.usNumberOfData;
		DEVIO_SRV_OBJECT& object = request.sObject[usCmp];

		bool first = true;
		while (blocDesc.get() == 0)
		{
			blocDesc = bloc->blocDesc.lock();
			if (blocDesc.get() == 0 && first)
			{
				DevIOScopedLock sl(m_blocListMutex);
				bloc->blocDesc = m_blocList[evnt.m_blocNo];
				first = false;
			}
			else if (!first)
				break;
		}
		if (blocDesc.get() != 0 && setObjectValue(object, evnt, (PCHAR)&request.sObject[blocDesc->totalNumberOfData], bloc->currentAdditionalLength))
		{
			bloc->presence.insert(evnt.m_index);
			request.usNumberOfData += 1;
		}
	}
	catch( ErrorTypeUnsupported &e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n (%s)") % e;
	}
	catch(...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UnsollicitedRead: Erreur !!");
	}
}

bool Equipment::setObjectValue(DEVIO_SRV_OBJECT& object, EventUnsollicitedRead & evnt, PCHAR requestTail, ULONG& currentAdditionalLength)
{
	USHORT devioTypeIO = DEVIO_MAX_IOTYPE;
	DecodeTools::OpcToDevioTypeIO( evnt.m_accessRights, devioTypeIO);

	if( devioTypeIO != DEVIO_MAX_IOTYPE && devioTypeIO != DEVIO_OUTPUT )
	{
		memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
		strcpy(reinterpret_cast<char*>(object.aucAddress), evnt.m_address.c_str());
		object.usType = evnt.m_typeVal;
		object.usTypeIO = devioTypeIO;
		object.sTime = evnt.m_devioTime;
		object.usState = DEVIO_OK;
		object.hHandle = evnt.m_hHandle;

		if( object.usType == DEVIO_DATA_ARRAY )
		{
			USHORT typeObject = evnt.m_val.sBuffer.usObjectType;

			switch(typeObject )
			{
			case DEVIO_DATA_BYTE :
			case DEVIO_DATA_UCHAR :
			case DEVIO_DATA_CHAR :
			case DEVIO_DATA_USHORT : 
			case DEVIO_DATA_SHORT :       
			case DEVIO_DATA_UINT :
			case DEVIO_DATA_BOOL :
			case DEVIO_DATA_INT :
			case DEVIO_DATA_ULONG :
			case DEVIO_DATA_LONG :
			case DEVIO_DATA_FLOAT :
			case DEVIO_DATA_DOUBLE :
				evnt.setPvData(object, requestTail + currentAdditionalLength);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				throw ErrorTypeUnsupported("\nUnsollicitedRead Item (%s) :: Type Unsupported (%i)") %evnt.m_id %typeObject;
				break;
			}
/* TODO
			if( evnt.m_mapArray.size() != 0 && Interface::global().getArrayParam() )
			{
				mapArrayAddress arrayMap = evnt.m_mapArray;
				mapArrayAddress::iterator it;

				for( it= arrayMap.begin(); it != arrayMap.end(); it++ )
				{	
					usCmp += 1;	
					evnt.sendElementArray(object, (*it).first, (*it).second, devioTypeIO );	
				}	
			}
*/
		}
		else if( object.usType == DEVIO_DATA_STRING ) 
		{
			USHORT typeObject = evnt.m_val.sBuffer.usObjectType;

			switch(typeObject )
			{
			case DEVIO_DATA_USHORT:
				evnt.setPvData(object, requestTail + currentAdditionalLength);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				throw ErrorTypeUnsupported("\nUnsollicitedRead Item (%s) :: Type Unsupported (%i)") %evnt.m_id %typeObject;
				break;
			}
		}
		else
		{
			object.sValue = evnt.m_val;
		}
		return true;
	}
	return false;
}

bool Equipment::sendBloc(BlocPtr bloc)
{
	BlocDescPtr blocDesc = bloc->blocDesc.lock();
	if (blocDesc.get() == 0)
		false;

	DEVIO_SRV_READ& request = *bloc->request;
	ULONG ulLength0 = sizeof(DEVIO_SRV_READ) + (blocDesc->totalNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulLength = sizeof(DEVIO_SRV_READ) + (request.usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	memmove((PCHAR)(&request) + ulLength, (PCHAR)(&request) + ulLength0, bloc->currentAdditionalLength);
	ulLength += bloc->currentAdditionalLength;

	DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					&request,
					ulLength,
					DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &request);

	request.usNumberOfData = 0;
	bloc->currentAdditionalLength = 0;
	bloc->presence.clear();
	return true;
}

size_t Equipment::registerBloc(PDEVIO_SRV_READ readRequest)
{
	BlocDescPtr bloc(new BlocDesc);
	bloc->totalNumberOfData = readRequest->usNumberOfData;
	bloc->totalAdditionalLength = 0;
	for (USHORT usCmp = 0; usCmp < readRequest->usNumberOfData; ++usCmp)
	{
		if (readRequest->sObject[usCmp].usType == DEVIO_DATA_STRING || readRequest->sObject[usCmp].usType == DEVIO_DATA_ARRAY)
			bloc->totalAdditionalLength += readRequest->sObject[usCmp].sValue.sBuffer.usLengthMax;
	}

	DevIOScopedLock sl(m_blocListMutex);

	size_t blocNo = m_blocList.size();
	m_blocList.push_back(bloc);

	return blocNo;
}

void Equipment::getAllBlocList(AllBlocList& newList)
{
	DevIOScopedLock sl(m_allBlocListMutex);
	std::swap(m_allBlocList, newList);
}

} }

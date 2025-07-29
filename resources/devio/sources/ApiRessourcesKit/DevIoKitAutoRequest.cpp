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
   #pragma warning( disable : 4275 4251 )
#endif

#define _DEVIO_KIT_

#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"

static
void SetTime(USHORT usRid, _PDEVIO_TIME psTime)
{
	switch (usRid)
	{
	case DEVIO_RID_EVENT_CHANNEL:
	case DEVIO_RID_EVENT_CHANNEL_TIME:
	case DEVIO_RID_SEND_WITH_NO_ACK:
	case DEVIO_RID_SEND_WITH_NO_ACK_TIME:
	case DEVIO_RID_SEND_WITH_ACK:
	case DEVIO_RID_SEND_WITH_ACK_TIME:
	case DEVIO_RID_EVENT_CHANNEL_INFO:
		break;
	default:
		*psTime = DevIOTime::now();
	}
}

//-----------------------------------------------------------------------------
// class DevIOAutoRequestGeneric
//-----------------------------------------------------------------------------
DevIOAutoRequestGeneric::DevIOAutoRequestGeneric(	const char * szServerName,
													const char * szSource,
													USHORT usRid,
													PVOID pData,
													ULONG ulLength,
													USHORT usPriority,
													ULONG ulId,
													bool trace )
: m_refCount(0)
, m_trace(trace)
, m_dontSendAck(false)
, m_szServerName(szServerName)
, m_szSource(szSource)
, m_usRid(usRid)
, m_ulLength(ulLength)
, m_usPriority(usPriority)
, m_ulId(ulId)
, m_pData(pData)
{
	SetTime(usRid, &((PDEVIO_SRV_HEADER)m_pData)->sTimeRecept);

	if ( m_trace && !m_szServerName.empty() )
	{
		// dump de la demande du serveur
		DevIOScreenReq(DEVIO_REQUEST, m_usRid, m_pData);
	}
}

DevIOAutoRequestGeneric::DevIOAutoRequestGeneric(USHORT usRid, ULONG ulLength)
: m_refCount(0)
, m_trace(false)
, m_dontSendAck(false)
, m_usRid(usRid)
, m_ulLength(ulLength)
, m_usPriority(0)
, m_ulId(0)
, m_pData(0)
{
	// on alloue la taille
	m_pData = DevIOMemAlloc(m_ulLength);
	memset(m_pData, 0, m_ulLength);
	((PDEVIO_SRV_HEADER)m_pData)->sTimeRecept = ((PDEVIO_SRV_HEADER)m_pData)->sTimeResponse = DevIOTime::now();
}

DevIOAutoRequestGeneric::~DevIOAutoRequestGeneric()
{
	if ( m_pData )
	{
		if ( !m_dontSendAck && !m_szServerName.empty() )
		{
			SetTime(m_usRid, &((PDEVIO_SRV_HEADER)m_pData)->sTimeResponse);

			// on émet le compte rendu
			DevIOReqSendL(	(PSZ)m_szServerName.c_str(), m_usRid, m_pData,
							m_ulLength, m_usPriority );

			if ( m_trace )
			{
				// dump de la réponse
				DevIOScreenReq(DEVIO_RESPONSE, m_usRid, m_pData);
			}
		}

		// on libère le service
		DevIOMemFree( (PCHAR)m_pData );
	}
}

DevIOAutoRequestGeneric * DevIOAutoRequestGeneric::waitForRequest(	const char * szInternalName,
																	const char * szServerName,
																	e_DEVIO_Status & usErreur,
																	USHORT usWaitMode,
																	bool trace )
{
	// on se place à l'écoute de demandes issues du serveur
	CHAR	pszSource[DEVIO_NAME_LAYER + 1];
	USHORT	usRid;
	ULONG	ulLength;
	USHORT	usPriority;
	ULONG	ulId;

	usErreur = (e_DEVIO_Status) DevIOReqWaitL(	(PSZ)szInternalName,
												pszSource, &usRid, &ulLength,
												&usPriority, &ulId,
												usWaitMode );

	std::string msg;
	if (usErreur != 6)
	msg = (boost::format("<%s> DevIOReqWaitL(%s, %s, %s, %s, %s, %s, %s) => %s") % GetCurrentThreadId() % szInternalName % pszSource % usRid % ulLength % usPriority % ulId % usWaitMode % usErreur).str();
	OutputDebugString(msg.c_str());

	if ( usErreur != DEVIO_OK )
	{
		return 0;
	}

	// on alloue la taille
	PVOID pData;
	pData = DevIOMemAlloc(ulLength);
	if ( !pData )
	{
		usErreur = DEVIO_SYSTEM_ERROR;
		return 0;
	}

	// une requête reçue: on la lit
	usErreur = (e_DEVIO_Status) DevIOReqReceiveIdL(	(PSZ)szInternalName,
													pszSource, &usRid, pData,
													&ulLength, &usPriority, ulId );
	if ( usErreur != DEVIO_OK )
	{
		DevIOMemFree( (PCHAR)pData );
		return 0;
	}

	DevIOAutoRequestGeneric * result = new DevIOAutoRequestGeneric(	szServerName,
																	pszSource,
																	usRid,
																	pData,
																	ulLength,
																	usPriority,
																	ulId,
																	trace );

	return result;
}

DevIOAutoRequestGeneric * DevIOAutoRequestGeneric::createEmptyRequest(USHORT usRid, ULONG ulLength)
{
	return new DevIOAutoRequestGeneric(usRid, ulLength);
}

void DevIOAutoRequestGeneric::incrementRefCount()
{
	DevIOScopedLock lock(m_refCountMutex);
	++m_refCount;
}

UINT DevIOAutoRequestGeneric::decrementRefCount()
{
	DevIOScopedLock lock(m_refCountMutex);
	--m_refCount;
	return m_refCount;
}

void DevIOAutoRequestGeneric::sendUnsolicited(USHORT rid)
{
	USHORT usTypeAccess = ((PDEVIO_SRV_HEADER)m_pData)->usAcces;

	((PDEVIO_SRV_HEADER)m_pData)->usAcces = DEVIO_ASYNCHRONE;

	if ( m_trace )
		DevIOScreenReq(DEVIO_UNSOLLICITED, rid, m_pData);

	DevIOReqSendL(	(PSZ)m_szServerName.c_str(), rid, m_pData, m_ulLength, m_usPriority );
	
	((PDEVIO_SRV_HEADER)m_pData)->usAcces = usTypeAccess;
}


//-----------------------------------------------------------------------------
// class DevIOAutoRequestBase
//-----------------------------------------------------------------------------
DevIOAutoRequestBase::DevIOAutoRequestBase()
: m_pGenericRequest(0)
{
}

DevIOAutoRequestBase::DevIOAutoRequestBase(DevIOAutoRequestGeneric * pGenericRequest)
: m_pGenericRequest(pGenericRequest)
{
	if ( m_pGenericRequest )
	{
		m_pGenericRequest->incrementRefCount();
	}
}

DevIOAutoRequestBase::DevIOAutoRequestBase(const DevIOAutoRequestBase & rhs)
: m_pGenericRequest(rhs.m_pGenericRequest)
{
	if ( m_pGenericRequest )
	{
		m_pGenericRequest->incrementRefCount();
	}
}

DevIOAutoRequestBase::~DevIOAutoRequestBase()
{
	clear();
}

DevIOAutoRequestBase & DevIOAutoRequestBase::operator=(const DevIOAutoRequestBase & rhs)
{
	if ( rhs.m_pGenericRequest )
	{
		rhs.m_pGenericRequest->incrementRefCount();
	}

	clear();

	m_pGenericRequest = rhs.m_pGenericRequest;
	return *this;
}

BOOL DevIOAutoRequestBase::valid() const
{
	return m_pGenericRequest != 0;
}

void DevIOAutoRequestBase::clear()
{
	if ( m_pGenericRequest )
	{
		if ( m_pGenericRequest->decrementRefCount() == 0 )
		{
			delete m_pGenericRequest;
		}

		m_pGenericRequest = 0;
	}
}

USHORT DevIOAutoRequestBase::rid() const
{
	return m_pGenericRequest->m_usRid;
}

USHORT DevIOAutoRequestBase::priority() const
{
	return m_pGenericRequest->m_usPriority;
}

ULONG DevIOAutoRequestBase::length() const
{
	return m_pGenericRequest->m_ulLength;
}

const char * DevIOAutoRequestBase::source() const
{
	return m_pGenericRequest->m_szSource.c_str();
}

void DevIOAutoRequestBase::dontSendAck()
{
	m_pGenericRequest->m_dontSendAck = true;
}

void DevIOAutoRequestBase::sendUnsolicited(USHORT rid)
{
	m_pGenericRequest->sendUnsolicited(rid);
}

PVOID DevIOAutoRequestBase::data() const
{
	return m_pGenericRequest->m_pData;
}

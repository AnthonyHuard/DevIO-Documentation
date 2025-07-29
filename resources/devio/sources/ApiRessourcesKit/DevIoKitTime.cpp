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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#define _DEVIO_KIT_

#include "DevIoKitTime.h"
#include "DevIOKitTrace.h"


//-----------------------------------------------------------------------------
// class DevIOTime

DevIOTime::DevIOTime(time_t seconds, USHORT milliSeconds)
{
	ulTimeT = seconds;
	usMs = milliSeconds;
}

DevIOTime::DevIOTime(const _DEVIO_TIME & rhs)
	: _DEVIO_TIME(rhs)
{
}

DevIOTime & DevIOTime::operator=(const _DEVIO_TIME & rhs)
{
	ulTimeT = rhs.ulTimeT;
	usMs = rhs.usMs;
	return *this;
}

bool DevIOTime::operator==(const _DEVIO_TIME & rhs) const
{
	return ulTimeT == rhs.ulTimeT && usMs == rhs.usMs;
}

bool DevIOTime::operator<(const _DEVIO_TIME & rhs) const
{
	if ( ulTimeT < rhs.ulTimeT ) return true;
	if ( ulTimeT > rhs.ulTimeT ) return false;

	if ( usMs < rhs.usMs ) return true;
	return false;
}

bool DevIOTime::operator>(const _DEVIO_TIME & rhs) const
{
	if ( ulTimeT > rhs.ulTimeT ) return true;
	if ( ulTimeT < rhs.ulTimeT ) return false;

	if ( usMs > rhs.usMs ) return true;
	return false;
}

DevIOTime DevIOTime::operator+(const DevIODuration & rhs) const
{
	time_t resultSeconds = ulTimeT + rhs.lTimeT;
	SHORT resultMilliSeconds = usMs + rhs.sMs;

	if ( resultMilliSeconds >= 1000 )
	{
		resultSeconds += 1;
		resultMilliSeconds -= 1000;
	}
	else if ( resultMilliSeconds < 0 )
	{
		resultSeconds -= 1;
		resultMilliSeconds += 1000;
	}

	return DevIOTime(resultSeconds, resultMilliSeconds);
}

DevIOTime DevIOTime::operator-(const DevIODuration & rhs) const
{
	return *this + -rhs;
}

DevIODuration DevIOTime::operator-(const _DEVIO_TIME & rhs) const
{
	return DevIODuration(ulTimeT - rhs.ulTimeT, usMs - rhs.usMs);
}

DevIOTime DevIOTime::now()
{
	DevIOTime now;
	DevIOGetTime( &now );
	return now;
}


//-----------------------------------------------------------------------------
// class DevIODuration

DevIODuration::DevIODuration(time_t seconds, SHORT milliSeconds)
{
	lTimeT = seconds;
	sMs = milliSeconds;

	if ( lTimeT >= 1 && sMs < 0 )
	{
		lTimeT -= 1;
		sMs += 1000;
	}
	else if ( lTimeT <= -1 && sMs > 0 )
	{
		lTimeT += 1;
		sMs -= 1000;
	}
}

DevIODuration::DevIODuration(const DevIODuration & rhs)
	: lTimeT(rhs.lTimeT), sMs(rhs.sMs)
{
}

DevIODuration & DevIODuration::operator=(const DevIODuration & rhs)
{
	lTimeT = rhs.lTimeT;
	sMs = rhs.sMs;
	return *this;
}

bool DevIODuration::operator==(const DevIODuration & rhs) const
{
	return lTimeT == rhs.lTimeT && sMs == rhs.sMs;
}

bool DevIODuration::operator<(const DevIODuration & rhs) const
{
	if ( lTimeT < rhs.lTimeT ) return true;
	if ( lTimeT > rhs.lTimeT ) return false;

	if ( sMs < rhs.sMs ) return true;
	return false;
}

bool DevIODuration::operator>(const DevIODuration & rhs) const
{
	if ( lTimeT > rhs.lTimeT ) return true;
	if ( lTimeT < rhs.lTimeT ) return false;

	if ( sMs > rhs.sMs ) return true;
	return false;
}

DevIODuration DevIODuration::operator-() const
{
	return DevIODuration(-lTimeT, -sMs);
}

DevIODuration DevIODuration::operator+(const DevIODuration & rhs) const
{
	return DevIODuration(lTimeT + rhs.lTimeT, sMs + rhs.sMs);
}

DevIODuration DevIODuration::operator-(const DevIODuration & rhs) const
{
	return DevIODuration(lTimeT - rhs.lTimeT, sMs - rhs.sMs);
}

DevIODuration abs(const DevIODuration & duration)
{
	return DevIODuration( abs(duration.lTimeT), abs(duration.sMs) );
}


//-----------------------------------------------------------------------------
// class DevIOTimerBase

DevIOTimerBase::DevIOTimerBase()
	: m_callBackInvocator(0)
	, m_warningCallBackInvocator(0)

{
	USHORT usErreur = DevIOTimerAlloc2(internalCallback, &m_idxTimer, this);

	if (usErreur != DEVIO_OK)
	{
		DevIOTimerErrorStatus devIOTimerErrorStatus = DevIOTimerErrorStatus::create( usErreur, "DevIOTimerAlloc2" );
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n%s") % devIOTimerErrorStatus.why();
		throw devIOTimerErrorStatus;
	}
}

DevIOTimerBase::~DevIOTimerBase()
{
	DevIOTimerDesalloc(m_idxTimer);
}

void DevIOTimerBase::start(unsigned long delai, bool periodique)
{
	DevIOTimerStart(m_idxTimer, periodique, delai);
}

void DevIOTimerBase::restart()
{
	DevIOTimerRestart(m_idxTimer);
}

void DevIOTimerBase::stop()
{
	DevIOTimerStop(m_idxTimer);
}

bool DevIOTimerBase::isRunning() const
{
	return DevIOTimerIsRunning(m_idxTimer) != 0;
}

ULONG DevIOTimerBase::value() const
{	
	return DevIOTimerValue(m_idxTimer);
}

ULONG DevIOTimerBase::startId() const
{
	return DevIOTimerStartId(m_idxTimer);
}

void DevIOTimerBase::setCallBack(BaseCallBackInvocator * callBackInvocator)
{
	deleteCallBack();
	m_callBackInvocator = callBackInvocator;
}

void DevIOTimerBase::setWarningCallBack(BaseCallBackInvocator * callBackInvocator,ULONG ulWarningDelai)
{
	DevIOTimerSetWarningCallBack(m_idxTimer, NULL,ulWarningDelai);
	deleteWarningCallBack();
	m_warningCallBackInvocator = callBackInvocator;
	DevIOTimerSetWarningCallBack2(m_idxTimer, internalWarningCallback,ulWarningDelai);
}

VOID DevIOTimerBase::internalCallback(USHORT unused, PVOID pvCtxt, ULONG ulStartId)
{
	DevIOTimerBase & self = *reinterpret_cast<DevIOTimerBase *>(pvCtxt);

	if ( self.m_callBackInvocator )
	{
		self.m_callBackInvocator->call( DevIOTimerEvent(self.m_idxTimer, ulStartId) );
	}
}

VOID DevIOTimerBase::internalWarningCallback(USHORT unused, PVOID pvCtxt, ULONG ulStartId)
{
	DevIOTimerBase & self = *reinterpret_cast<DevIOTimerBase *>(pvCtxt);

	if ( self.m_warningCallBackInvocator )
	{
		self.m_warningCallBackInvocator->call( DevIOTimerEvent(self.m_idxTimer, ulStartId) );
	}
}


//-----------------------------------------------------------------------------
// class DevIOTimerEvent

DevIOTimerEvent::DevIOTimerEvent()
	: m_idxTimer( 0 )
	, m_startId( 0 )
{
}

DevIOTimerEvent::DevIOTimerEvent(USHORT idxTimer, ULONG startId)
	: m_idxTimer( idxTimer )
	, m_startId( startId )
{
}

bool DevIOTimerEvent::isGeneratedBy(const DevIOTimerBase & timer) const
{
	return m_idxTimer == timer.m_idxTimer && m_startId == timer.startId();
}


//-----------------------------------------------------------------------------
// class DevIOTimerEvent

DevIOTimerInitializer::DevIOTimerInitializer(BOOL bProtectedCallback)
{
	DevIOTimerInit(bProtectedCallback);
}

DevIOTimerInitializer::~DevIOTimerInitializer()
{
	DevIOTimerUninit();
}

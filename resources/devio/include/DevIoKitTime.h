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

#ifndef DevIoKitTime_h
#define DevIoKitTime_h

#include "DevIoKitNonCopiable.h"
#include "DevIOKit.h"
#include "DevIoKitError.h"

class DevIODuration;

//-----------------------------------------------------------------------------
/// @brief Représente un temps absolu
/// ATTENTION: milliSeconds doit toujours être < 1000
class DEVIO_KIT DevIOTime : public _DEVIO_TIME
{
	public:
		DevIOTime(time_t seconds = 0, USHORT milliSeconds = 0);
		DevIOTime(const _DEVIO_TIME & rhs);

		DevIOTime & operator=(const _DEVIO_TIME & rhs);

		bool operator==(const _DEVIO_TIME & rhs) const;
		bool operator<(const _DEVIO_TIME & rhs) const;
		bool operator>(const _DEVIO_TIME & rhs) const;

		DevIOTime operator+(const DevIODuration & rhs) const;
		DevIOTime operator-(const DevIODuration & rhs) const;
		DevIODuration operator-(const _DEVIO_TIME & rhs) const;

		static DevIOTime now();
};

//-----------------------------------------------------------------------------
/// @brief Représente une durée entre 2 temps absolus
/// ATTENTION: seconds et milliSeconds doivent toujours être du même signe
/// et la valeur absolue de milliSeconds doit toujours être < 1000
class DEVIO_KIT DevIODuration
{
	public:
		DevIODuration(time_t seconds = 0, SHORT milliSeconds = 0);
		DevIODuration(const DevIODuration & rhs);

		DevIODuration & operator=(const DevIODuration & rhs);

		bool operator==(const DevIODuration & rhs) const;
		bool operator<(const DevIODuration & rhs) const;
		bool operator>(const DevIODuration & rhs) const;

		DevIODuration operator-() const;
		DevIODuration operator+(const DevIODuration & rhs) const;
		DevIODuration operator-(const DevIODuration & rhs) const;

		friend DevIODuration abs(const DevIODuration & duration);

		time_t	lTimeT;	///< Time T Langage C
		SHORT	sMs;	///< Milliseconds
};

//-----------------------------------------------------------------------------
/// @brief Représente une erreur de timer.
class DEVIO_KIT DevIOTimerErrorStatus : public DevIO::kit::ErrorStatus<DevIOTimerErrorStatus> {};

//-----------------------------------------------------------------------------
/// @brief Représente un timer. Ne pas utiliser directement, utiliser la classe DevIOTimer.
class DEVIO_KIT DevIOTimerBase : private DevIONonCopiable
{
	friend class DevIOTimerEvent;

	private:
		class BaseCallBackInvocator : private DevIONonCopiable
		{
			public:
				virtual ~BaseCallBackInvocator() {}
				virtual void call(const DevIOTimerEvent & event) = 0;
		};

		template <class CallBack>
		class CallBackInvocator : public BaseCallBackInvocator
		{
			public:
				CallBackInvocator(CallBack callBack)
					: m_callBack(callBack) {}

				virtual void call(const DevIOTimerEvent & event)
					{ m_callBack(event); }

			private:
				CallBack m_callBack;
		};

		template <class ObjectType, class MemberCallBack>
		class MemberCallBackInvocator : public BaseCallBackInvocator
		{
			public:
				MemberCallBackInvocator(ObjectType * object, MemberCallBack callBack)
					: m_object(object), m_callBack(callBack) {}

				virtual void call(const DevIOTimerEvent & event)
					{ (m_object->*m_callBack)(event); }

			private:
				ObjectType * m_object;
				MemberCallBack m_callBack;
		};

	public:
		virtual ~DevIOTimerBase();

		void start(ULONG delai, bool periodique = false);
		void restart();
		void stop();
		bool isRunning() const;
		ULONG value() const;
		ULONG startId() const;

	protected:
		DevIOTimerBase();
		void setCallBack(BaseCallBackInvocator * callBackInvocator);
		void setWarningCallBack(BaseCallBackInvocator * callBackInvocator,ULONG ulWarningDelai);
		virtual void deleteCallBack() = 0;
		virtual void deleteWarningCallBack() = 0;

		BaseCallBackInvocator * m_callBackInvocator;
		BaseCallBackInvocator * m_warningCallBackInvocator;

	private:
		static VOID internalCallback(USHORT unused, PVOID pvCtxt, ULONG ulStartId);
		static VOID internalWarningCallback(USHORT unused, PVOID pvCtxt, ULONG ulStartId);

		USHORT m_idxTimer;
};

/// @brief Cette classe est un template pour permettre l'export du constructeur template sous VC6
template <class Unused>
class DevIOTimerVC6Hack : public DevIOTimerBase
{
	public:
		DevIOTimerVC6Hack()
		{
		}

		virtual ~DevIOTimerVC6Hack()
		{
			stop();
			deleteCallBack();
			deleteWarningCallBack();
		}

		template <class CallBack>
		DevIOTimerVC6Hack(CallBack callBack)
		{
			setCallBack(callBack);
		}

		template <class ObjectType, class MemberCallBack>
		DevIOTimerVC6Hack(ObjectType * object, MemberCallBack callBack)
		{
			setCallBack(object, callBack);
		}

		template <class CallBack>
		void setCallBack(CallBack callBack)
		{
			DevIOTimerBase::setCallBack( new CallBackInvocator<CallBack>(callBack) );
		}

		template <class ObjectType, class MemberCallBack>
		void setCallBack(ObjectType * object, MemberCallBack callBack)
		{
			DevIOTimerBase::setCallBack( new MemberCallBackInvocator<ObjectType, MemberCallBack>(object, callBack) );
		}

		template <class CallBack>
		void setWarningCallBack(CallBack callBack,ULONG ulWarningDelai)
		{
			DevIOTimerBase::setWarningCallBack( new CallBackInvocator<CallBack>(callBack), ulWarningDelai );
		}

		template <class ObjectType, class MemberCallBack>
		void setWarningCallBack(ObjectType * object, MemberCallBack callBack, ULONG ulWarningDelai)
		{
			DevIOTimerBase::setWarningCallBack( new MemberCallBackInvocator<ObjectType, MemberCallBack>(object, callBack), ulWarningDelai );
		}

	private:
		virtual void deleteCallBack()
		{
			if ( m_callBackInvocator ) delete m_callBackInvocator;
		}

		virtual void deleteWarningCallBack()
		{
			if ( m_warningCallBackInvocator ) delete m_warningCallBackInvocator;
		}
};

/// @brief Représente un timer
typedef DevIOTimerVC6Hack<int> DevIOTimer;

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de timer
class DEVIO_KIT DevIOTimerEvent
{
	friend class DevIOTimerBase;

	public:
		DevIOTimerEvent();
		bool isGeneratedBy(const DevIOTimerBase & timer) const;
		
	private:
		DevIOTimerEvent(USHORT idxTimer, ULONG startId);

		USHORT m_idxTimer;
		ULONG m_startId;
};

//-----------------------------------------------------------------------------
/// @brief Permet d'initialiser les timers du kit DevIO
class DEVIO_KIT DevIOTimerInitializer : private DevIONonCopiable
{
	public:
		DevIOTimerInitializer(BOOL bProtectedCallback);
		~DevIOTimerInitializer();
};

#endif // DevIoKitTime_h

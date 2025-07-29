//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef _DEVIOKIT_THREADS_H_
#define _DEVIOKIT_THREADS_H_

#include "DevIoKitMutex.h"

namespace DevIO { namespace kit {

	/// @brief Représente un thread. Ne pas utiliser directement, utiliser la classe Thread.
	class DEVIO_KIT ThreadBase : public DevIONonCopiable
	{
		public:
			class DEVIO_KIT Error {};
			class DEVIO_KIT ErrorStart : public Error {};
			class DEVIO_KIT ErrorWait : public Error {};

		private:
			class BaseCallBackInvocator : private DevIONonCopiable
			{
				public:
					virtual ~BaseCallBackInvocator() {}
					virtual DWORD call() = 0;
			};

			template <class CallBack>
			class CallBackInvocator : public BaseCallBackInvocator
			{
				public:
					CallBackInvocator(CallBack callBack, LPVOID pUserData)
						: m_callBack(callBack), m_pUserData(pUserData) {}

					virtual DWORD call()
						{ return m_callBack(m_pUserData); }

				private:
					CallBack m_callBack;
					LPVOID m_pUserData;
			};

			template <class ObjectType, class MemberCallBack>
			class MemberCallBackInvocator : public BaseCallBackInvocator
			{
				public:
					MemberCallBackInvocator(ObjectType * object, MemberCallBack callBack, LPVOID pUserData)
						: m_object(object), m_callBack(callBack), m_pUserData(pUserData) {}

					virtual DWORD call()
						{ return (m_object->*m_callBack)(m_pUserData); }

				private:
					ObjectType * m_object;
					MemberCallBack m_callBack;
					LPVOID m_pUserData;
			};

		public:
			~ThreadBase();
			volatile DevIOMutex & mutex() volatile;
			bool wait( unsigned long milliseconds = INFINITE ) volatile;

		protected:
			ThreadBase() : m_handle( 0 ) {}
			void start(BaseCallBackInvocator * callBackInvocator) volatile;

		private:
			static DWORD WINAPI internalCallback(LPVOID pParameter);
			
			volatile DevIOMutex m_mutex;
			HANDLE m_handle;
	};

	/// @brief Cette classe est un template pour permettre l'export des fonctions membres template sous VC6
	template <class Unused>
	class ThreadVC6Hack : public ThreadBase
	{
		public:
			template <class CallBack>
			void start(CallBack callBack, LPVOID pUserData = 0) volatile
			{
				ThreadBase::start( new CallBackInvocator<CallBack>(callBack, pUserData) );
			}

			template <class ObjectType, class MemberCallBack>
			void start(ObjectType * object, MemberCallBack callBack, LPVOID pUserData = 0) volatile
			{
				ThreadBase::start( new MemberCallBackInvocator<ObjectType, MemberCallBack>(object, callBack, pUserData) );
			}
	};

	/// @brief Représente un Thread
	typedef ThreadVC6Hack<int> Thread;
} }

#endif

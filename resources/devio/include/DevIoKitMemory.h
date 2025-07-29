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

#ifndef DevIoKitMemory_h
#define DevIoKitMemory_h

#include "DevIOKit.h"

enum DevIOSharedPtrDeleter { DevIOSharedPtrDelete, DevIOSharedPtrFree };

template <class T, DevIOSharedPtrDeleter deleter>
class DevIOSharedPtrConverter;

template <class T, DevIOSharedPtrDeleter deleter = DevIOSharedPtrDelete>
class DevIOSharedPtr
{
	public:
		typedef T Element_type;

		DevIOSharedPtr()
			: m_pRefCount(0)
			, m_pT(0)
		{
		}
		
		explicit DevIOSharedPtr(T * pT)
			: m_pRefCount( pT ? new int(1) : 0 )
			, m_pT( pT )
		{
		}

		DevIOSharedPtr(const DevIOSharedPtr & rhs)
			: m_pRefCount( rhs.refCount() )
			, m_pT( rhs.get() )
		{
			if ( m_pRefCount ) ++*m_pRefCount;
		}

		template <class U>
		DevIOSharedPtr(const DevIOSharedPtrConverter<U, deleter> & rhs)
			: m_pRefCount( rhs.sharedPtr.refCount() )
			, m_pT( rhs.sharedPtr.get() )
		{
			if ( m_pRefCount ) ++*m_pRefCount;
		}

		~DevIOSharedPtr()
		{
			clear();
		}

		DevIOSharedPtr & operator=(const DevIOSharedPtr & rhs)
		{
			if ( m_pRefCount != rhs.refCount() )
			{
				clear();
				m_pRefCount = rhs.refCount();
				m_pT = rhs.get();
				if ( m_pRefCount ) ++*m_pRefCount;
			}

			return *this;
		}

		template <class U>
		DevIOSharedPtr & operator=(const DevIOSharedPtrConverter<U, deleter> & rhs)
		{
			if ( m_pRefCount != rhs.sharedPtr.refCount() )
			{
				clear();
				m_pRefCount = rhs.sharedPtr.refCount();
				m_pT = rhs.sharedPtr.get();
				if ( m_pRefCount ) ++*m_pRefCount;
			}

			return *this;
		}

		void reset(T * pT = 0)
		{
			clear();
			m_pRefCount = ( pT ? new int(1) : 0 );
			m_pT = pT;
		}

		T & operator*() const
		{
			return *m_pT;
		}

		T * operator->() const
		{
			return m_pT;
		}

		T * get() const
		{
			return m_pT;
		}

		T * & put()
		{
			clear();
			m_pRefCount = new int(1);
			m_pT = 0;
			return m_pT;
		}

		int * refCount() const
		{
			return m_pRefCount;
		}


	private:
		void clear()
		{
			if ( m_pRefCount )
			{
				--*m_pRefCount;

				if ( *m_pRefCount == 0 )
				{
					delete m_pRefCount;

					if ( m_pT )
					{
						switch ( deleter )
						{
							case DevIOSharedPtrDelete:
							{
								delete m_pT;
								break;
							}

							case DevIOSharedPtrFree:
							{
								DevIOMemFree( (PCHAR)m_pT );
								break;
							}
						}
					}
				}
			}
		}


		int * m_pRefCount;
		T * m_pT;
};

template <class T, DevIOSharedPtrDeleter deleter>
class DevIOSharedPtrConverter
{
	public:
		DevIOSharedPtrConverter( DevIOSharedPtr<T, deleter> & rhs )
			: sharedPtr( rhs )
		{
		}

		DevIOSharedPtr<T, deleter> & sharedPtr;
};

template <class T, DevIOSharedPtrDeleter deleter>
DevIOSharedPtrConverter<T, deleter> castDevIOSharedPtr( DevIOSharedPtr<T, deleter> & rhs )
{
	return DevIOSharedPtrConverter<T, deleter>( rhs );
}

#endif // DevIoKitMemory_h

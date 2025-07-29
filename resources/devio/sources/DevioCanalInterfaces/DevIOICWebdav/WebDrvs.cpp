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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "WebDrvs.h"

namespace DevIO { namespace ICWebd {


// class WebDrvInListPtr

WebDrvInListPtr::WebDrvInListPtr(WebDrvs & aList, Webdavdrv::Ptr webdrv)
	: BaseClass( webdrv )
	, list( aList )
{
}

void WebDrvInListPtr::operator=(WebDrvInListPtr &rhs)
{
	list = rhs.list;
	this->BaseClass::operator=( rhs );
}


// class WebDrvs

WebDrvInListPtr WebDrvs::findOrCreate(const WebdavdrvId & id)
{
	typedef std::pair<WebdrvMap::iterator, bool> InsertResult;

	InsertResult result = m_webdrvs.insert( WebdrvMap::value_type( id, Webdavdrv::Ptr() ) );
		
	if ( result.second )
	{
		// Si l'WebDrvs n'existe pas, on l'ajoute
		result.first->second.reset( new Webdavdrv(id) );
	}

	return WebDrvInListPtr( *this, result.first->second );
}

WebDrvInListPtr WebDrvs::find(const WebdavdrvId & id)
{
	WebdrvMap::const_iterator it = m_webdrvs.find(id);
	if ( it != m_webdrvs.end() )
	{
		return WebDrvInListPtr( *this, it->second );
	}
	return WebDrvInListPtr( *this, Webdavdrv::Ptr() );
}

bool WebDrvs::exist()  // Verifier si il ya  au mois un webdrv connecté
{
	WebdrvMap::const_iterator it = m_webdrvs.begin();
	for ( it = m_webdrvs.begin() ;it != m_webdrvs.end() ; it++ )
	{
		WebDrvAutoErasePtr webdrv = WebDrvInListPtr( *this, it->second );
		if(webdrv->connected())
			return false;
	}
	return true;
}


void WebDrvs::erase(const WebdavdrvId & id)
{
	m_webdrvs.erase( id );
}

void WebDrvs::clear()
{
	m_webdrvs.clear();
}

WebDrvInListPtr WebDrvs::rename(const WebdavdrvId & id1, const WebdavdrvId & id2)
{
	WebdrvMap::const_iterator it = m_webdrvs.find(id1);
	if ( it != m_webdrvs.end() )
	{
		Webdavdrv::Ptr eq = it->second;
		m_webdrvs.erase( id1 );
		typedef std::pair<WebdrvMap::iterator, bool> InsertResult;
		InsertResult result = m_webdrvs.insert( WebdrvMap::value_type( id2, eq ) );
		return WebDrvInListPtr( *this, result.first->second );
	}
	return WebDrvInListPtr( *this, Webdavdrv::Ptr() );
}

WebDrvs::iterator WebDrvs::begin()
{
	return m_webdrvs.begin();
}

WebDrvs::iterator WebDrvs::end()
{
	return m_webdrvs.end();
}


// class WebDrvAutoErasePtr

WebDrvAutoErasePtr::WebDrvAutoErasePtr(WebDrvInListPtr webdrv)
	: m_webdrv( webdrv )
{
}

WebDrvAutoErasePtr::~WebDrvAutoErasePtr()
{
	if ( !m_webdrv.get() ) return;

	if ( m_webdrv->isUnneeded() )
	{
		m_webdrv.list.erase( m_webdrv->id );
	}
}

WebDrvAutoErasePtr::operator bool() const
{
	return m_webdrv.get() != 0;
}

Webdavdrv & WebDrvAutoErasePtr::operator*() const
{
	return *m_webdrv;
}

Webdavdrv * WebDrvAutoErasePtr::operator->() const
{
	return m_webdrv.get();
}

void WebDrvAutoErasePtr::operator=(WebDrvInListPtr webdrv)
{
	m_webdrv = webdrv;
}

} }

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

#include "TBoxIE/hFileAlternateChannels.h"

namespace DevIO { namespace TBoxIE {


// class FileAlternateChannelInListPtr

FileAlternateChannelInListPtr::FileAlternateChannelInListPtr(FileAlternateChannels & aList, FileAlternateChannel::Ptr alternateChannel)
	: BaseClass( alternateChannel )
	, list( aList )
{
}


// class FileAlternateChannels

FileAlternateChannelInListPtr FileAlternateChannels::findOrCreate(const FileAlternateChannelId & id)
{
	typedef std::pair<FileAlternateChannelIDMap::iterator, bool> InsertResult;

	InsertResult result = m_channelIdMap.insert( FileAlternateChannelIDMap::value_type( id, FileAlternateChannel::Ptr() ) );
		
	if ( result.second )
	{
		FileAlternateChannel::Ptr & ptr = result.first->second;

		// Si l'FileAlternateChannel n'existe pas, on l'ajoute
		ptr.reset( new FileAlternateChannel(id) );

		m_channelHandleMap[ (int) ptr->m_hFile ] = ptr;
	}
	else
	{
		FileAlternateChannel::Ptr & ptr = result.first->second; 
		ptr->m_timer.stop();
	}
	
	return FileAlternateChannelInListPtr( *this, result.first->second );
}

FileAlternateChannelInListPtr FileAlternateChannels::find(const FileAlternateChannelId & id)
{
	FileAlternateChannelIDMap::const_iterator it = m_channelIdMap.find(id);
	if ( it != m_channelIdMap.end() )
	{
		return FileAlternateChannelInListPtr( *this, it->second );
	}
	return FileAlternateChannelInListPtr( *this, FileAlternateChannel::Ptr() );
}

FileAlternateChannelInListPtr FileAlternateChannels::find(HANDLE hFile)
{
	FileAlternateChannelHandleMap::const_iterator it = m_channelHandleMap.find((int) hFile);
	if ( it != m_channelHandleMap.end() )
	{
		return FileAlternateChannelInListPtr( *this, it->second );
	}
	return FileAlternateChannelInListPtr( *this, FileAlternateChannel::Ptr() );
}

void FileAlternateChannels::erase(HANDLE hFile)
{
	FileAlternateChannelHandleMap::const_iterator it = m_channelHandleMap.find((int) hFile);
	if ( it == m_channelHandleMap.end() )
		return;

	m_channelIdMap.erase( it->second->m_id );
	m_channelHandleMap.erase( (int) hFile );
}

void FileAlternateChannels::clear()
{
	m_channelIdMap.clear();
	m_channelHandleMap.clear();
}



// class FileAlternateChannelAutoErasePtr

FileAlternateChannelAutoErasePtr::FileAlternateChannelAutoErasePtr(FileAlternateChannelInListPtr alternateChannel)
	: m_alternateChannel( alternateChannel )
{
}

FileAlternateChannelAutoErasePtr::~FileAlternateChannelAutoErasePtr()
{
	if ( !m_alternateChannel.get() ) return;

	if ( m_alternateChannel->isUnneeded() )
	{
		m_alternateChannel.list.erase( m_alternateChannel->m_hFile );
	}
}

FileAlternateChannelAutoErasePtr::operator bool() const
{
	return m_alternateChannel.get() != 0;
}

FileAlternateChannel & FileAlternateChannelAutoErasePtr::operator*() const
{
	return *m_alternateChannel;
}

FileAlternateChannel * FileAlternateChannelAutoErasePtr::operator->() const
{
	return m_alternateChannel.get();
}

} }

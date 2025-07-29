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

#ifndef _TBoxie_hFileAlternateChannels_h_
#define _TBoxie_hFileAlternateChannels_h_

#include "TBoxIE/hFileAlternateChannel.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace TBoxIE
{

	class FileAlternateChannels;

	class FileAlternateChannelInListPtr : public FileAlternateChannel::Ptr
	{
		typedef FileAlternateChannel::Ptr BaseClass;

		public:
			FileAlternateChannelInListPtr(FileAlternateChannels & aList, FileAlternateChannel::Ptr alternateChannel);

			FileAlternateChannels & list;
	};

	class FileAlternateChannels
	{
		private:
			typedef std::map<FileAlternateChannelId, FileAlternateChannel::Ptr> FileAlternateChannelIDMap;
			typedef std::map<int, FileAlternateChannel::Ptr> FileAlternateChannelHandleMap;

		public:

			FileAlternateChannelInListPtr findOrCreate(const FileAlternateChannelId & id);
			FileAlternateChannelInListPtr find(const FileAlternateChannelId & id);
			FileAlternateChannelInListPtr find(HANDLE hFile);
			void erase(HANDLE hFile);
			void clear();

		private:
			FileAlternateChannelIDMap m_channelIdMap;
			FileAlternateChannelHandleMap m_channelHandleMap;

	};

	class FileAlternateChannelAutoErasePtr : private DevIONonCopiable
	{
		public:
			FileAlternateChannelAutoErasePtr(FileAlternateChannelInListPtr alternateChannel);
			~FileAlternateChannelAutoErasePtr();

			operator bool() const;
			FileAlternateChannel & operator*() const;
			FileAlternateChannel * operator->() const;

		private:
			FileAlternateChannelInListPtr m_alternateChannel;
	};

} }

#endif // _TBoxie_hFileAlternateChannels_h_

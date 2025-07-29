//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionReadWriteFile_h_
#define _opcuaclient_ActionReadWriteFile_h_

#include "Action.h"
namespace DevIO { namespace OPCUAClientIE
{
	enum fileMethods
	{
		open = 1,
		close,
		read,
		write,
		createFile,
		createDirectory,
		deleteFile
	};

	// part programs (mpf.dir), sub programs (spf.dir) and work pieces (wks.dir) 
	enum sinumerikDir
	{
		mpf = 1,
		spf,
		wks
	};

	class ActionReadWriteFile : public Action
	{
		public:
			typedef std::unordered_map<std::string, sinumerikDir> mapOfsinumerikDir;
			typedef std::unordered_map<std::string, sinumerikDir>::const_iterator mapOfsinumerikDirIt;
			ActionReadWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		
			mapOfsinumerikDir mapSinumerikDir() { return m_mapOfsinumerikDir; }
			bool objectNodeName(const std::string& path, std::string& file, std::string& objectNodeName, USHORT failureReason, std::string& wksDir);
			bool objectNodeNameSinumeric(const std::string& path, std::string& file, std::string& objectNodeName, USHORT failureReason, std::string& wksDir);

		protected:
			virtual void clean();
			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;

		private:
			static const mapOfsinumerikDir m_mapOfsinumerikDir;
	};
}}
#endif 
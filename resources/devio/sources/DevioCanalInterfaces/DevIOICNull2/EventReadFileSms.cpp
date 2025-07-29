//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventReadFileSms.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "devio.h"
#include "ActionConnect.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventReadFileSms::EventReadFileSms()
{
}

void EventReadFileSms::process()
{
	_DEVIO_STATUS sDevioStatus;
	bool quit = FALSE;
	FILE  *file=NULL;
	std::string pathFile;
	char line[1000], pathFileChar[MAX_PATH];
	std::vector<std::string> trames;

	memset(line,0,sizeof(line));

	pathFile = Interface::global().dataBasePath();
	pathFile += "\\sms.txt";
	strcpy(pathFileChar, pathFile.c_str());

	if( (file = fopen( pathFile.c_str(), "r" )) == NULL )
	{
		DevIOAnalyserInformations(0,"Erreur lors de l'obtention de la position du fichier (%s)", pathFileChar);
		return;
	}
	else
	{
		if( fseek( file, 0, SEEK_SET) != 0 )
		{
			DevIOAnalyserInformations(0,"Erreur lors de l'obtention de la position du fichier (%s)", pathFileChar);
			return;
		}
		else
		{
			do
			{	
				if( fgets(line, sizeof(line), file) != 0 )
				{	
					if( (ftell(file)) == -1 )
					{	
						DevIOAnalyserInformations(0,"Erreur lors de l'obtention de la position du fichier (%s)", pathFileChar);
						quit=TRUE;
						return;
					}
					else
					{
						sDevioStatus.usChannel = DEVIO_OK;
						sDevioStatus.usChannelInterface = DEVIO_OK;
						std::string data = std::string(line);
						std::string byte;
						std::ostringstream oss;

						for (size_t i=0; (i+2) <= data.length(); i+=2)
						{
							byte = data.substr(i,2);
							oss << (char) (int)strtol(byte.c_str(),NULL,16);
						}

						trames.push_back(oss.str());
					}
				}
				else
				{
					quit=TRUE;
				}

			}while(!quit);
		}

		Interface::global().setTrameToReceiveSms( trames );
		fclose(file);
	}
}

} }

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventReadFile.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "devio.h"
#include "ActionConnect.h"
#include <fstream>
#include <iostream>
#include <string>


namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventReadFile::EventReadFile()
{
}

void EventReadFile::process()
{
	std::string pathFile;
	pathFile = Interface::global().dataBasePath();
	pathFile += "\\simulation.txt";
	readFile(pathFile);	
}


void EventReadFile::readFile( std:: string path )
{
	bool receive(false), send(false);
	std::string path2;
	path2 = Interface::global().dataBasePath();
	path2 += "\\mySimulation.txt";
	std::ifstream importFile( path.c_str() );
	std::ostringstream ossR, ossS;
	while ( importFile.good() )
	{
		std::string line;
		std::getline(importFile, line);

		if (!importFile.good())
			return;

		if( strstr(line.c_str(), "Send started") )
		{
			ossS.str("");
		}
		else if( strstr(line.c_str(), "SEND:") )
		{
			if( receive )
			{
				writeFile(path2, ossR.str());
			}

			ossS.str("");
			receive = false;
			send = true;
			ossS << line;
			writeFile(path2, ossS.str());
		}
		else if( strstr(line.c_str(), "RECEIVE:") )
		{
			if( send)
			{
				ossR.str("");
			}

			if ( receive)
			{
				line = line.substr(line.find_first_of(":")+1);
			}
			receive = true;
			send = false;
			ossR << line;	
		}
	}
	importFile.close();
}

void EventReadFile::writeFile( std::string path, std::string input )
{
	FILE  *file = NULL;

	std::ostringstream oss;
	if( (file = fopen( path.c_str(), "a" )) == NULL )
	{
		return;
	}
	else
	{
		oss <<"\n" << input ;
		fputs(oss.str().c_str(), file);
		fclose(file);
	}
}

}}
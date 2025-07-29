

#pragma warning( disable:4996 4244 4101 4503)

#include "ArchivesThWorx.h"



extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
}
#include "devio.h"

using namespace std;
//***********************************************************************************************************************************************************
Exception::Exception(const string &e)
: runtime_error(string("Error: ") + e)
{
}

string GetTimeText(time_t ulTime, int mode)
{
	ostringstream oss;
	struct tm* psTime = localtime(&ulTime);
	//	SYSTEMTIME st;GetSystemTime(&st);

	if (!psTime)
		return "";
	switch (mode){
	case 0:
		oss << psTime->tm_year + 1900 << "-"
			<< setw(2) << setfill('0') << psTime->tm_mon + 1 << "-" << setw(2) << setfill('0') << psTime->tm_mday << " "
			<< setw(2) << setfill('0') << psTime->tm_hour << ":" << setw(2) << setfill('0') << psTime->tm_min << ":"
			<< setw(2) << setfill('0') << psTime->tm_sec;// << "-" << setw(3) << setfill('0') << st.wMilliseconds;
		break;
	case 1:
		oss << psTime->tm_year + 1900
			<< setw(2) << setfill('0') << psTime->tm_mon + 1 << setw(2) << setfill('0') << psTime->tm_mday
			<< setw(2) << setfill('0') << psTime->tm_hour << setw(2) << setfill('0') << psTime->tm_min
			<< setw(2) << setfill('0') << psTime->tm_sec;
		break;
	}

	return oss.str();
}

string fChangeTS(s_DEVIO_TIME sDevioTime){
	string NewTS;
	time_t time = sDevioTime.ulTimeT;
	time_t tms = sDevioTime.usMs;
	int tm = time * 1000 + tms;
	NewTS = to_string(tm);
	return NewTS;
}

bool appendToLogFile(char* cat, int len, OPTIONAL bool header = false)
{
	time_t ulTime = 0;
	time(&ulTime);
	struct tm *psTime = localtime(&ulTime);
	if (len)
	{
		if (!cfgDevio.g_logFile.is_open())
			return false;
		cfgDevio.g_logFile << GetTimeText(ulTime, 0) << " " << cat << " ";

		if (!header)
			cfgDevio.g_logFile << achLogMsg;
		else
			cfgDevio.g_logFile << LogHeader;

		cfgDevio.g_logFile << "\n";
		cfgDevio.g_logFile.flush();
		return true;
	}
	return false;
}

bool OpenOrCreateFile(IN const string& filePath, OUT fstream& file, int mode = fstream::in | fstream::out | fstream::app)
{
	if (filePath.length() == 0)
		return false;

	file.open(filePath.c_str(), mode);

	if (file.good() && file.is_open())
		cfgDevio.g_loglenght = cfgDevio.g_nbloglines - 1;

	return true;

	return false;
}

bool AddLineToLogFile(char* cat, int len)
{
	if (!cfgDevio.g_logFile.is_open()){
		stringstream oss;
		time_t	lTime = 0;
		time(&lTime);
		oss << cfgDevio.g_PathLogDirectory << "\\log\\" << NAME_ARCHIVE << GetTimeText(lTime, 1) << ".log";
		cfgDevio.g_PathLogFile = oss.str();

		if (OpenOrCreateFile(cfgDevio.g_PathLogFile, cfgDevio.g_logFile)){
			appendToLogFile(LOG_INFO, _snprintf(LogHeader, LEN_LOG_MSG, "Log File Created"), true);
		}
		else{
			return false;
		}
	}
	appendToLogFile(cat, len);
	cfgDevio.g_loglenght--;

	if (cfgDevio.g_loglenght <= 0){ cfgDevio.g_logFile.close(); }
	return true;
}

bool ParseLocalSetupSection(const boost::property_tree::ptree& pt)
{
	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{

		if (v.first == "param"){
			string NameParam = v.second.get<string>("name");
			string ValueParam = v.second.get<string>("value");
			if (ValueParam == ""){ XmlOk = false; }

			if (NameParam == "SpoolDirectory"){ paramFiles.m_sFileSpoolDirectory = ValueParam; }
			if (NameParam == "ArchiveDirectory"){ paramFiles.m_sFileSentDirectory = ValueParam; }
			if (NameParam == "KeepSentFiles"){
				if (ValueParam == "true")paramFiles.m_blnkeepSentFiles = true;
				else paramFiles.m_blnkeepSentFiles = false;
			}
			if (NameParam == "NbLogLine"){ cfgDevio.g_nbloglines = atoi(ValueParam.c_str()); }

	
			if (!XmlOk)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file LocalSetup section: unexpected XML node <%s>", NameParam.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseFilesOptionsSection(const boost::property_tree::ptree& pt)
{
	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{
		if (v.first == "param"){
			string NameParam = v.second.get<string>("name");
			string ValueParam = v.second.get<string>("value");
			if (ValueParam == ""){ XmlOk = false; }
			if (NameParam == "EncodeType"){ paramFiles.m_encodingType = ValueParam;}
			if (!XmlOk)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: unexpected XML node <%s>", NameParam.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseThingWorxOptionsSection(const boost::property_tree::ptree& pt)
{

	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{

		if (v.first == "param"){
			string NameParam = v.second.get<string>("name");
			string ValueParam = v.second.get<string>("value");
			if (ValueParam == ""){ XmlOk = false; }
			
			if (NameParam == "URL"){ urlParam.strURL = ValueParam; }
			if (NameParam == "Login"){ urlParam.strLogin = ValueParam; }
			if (NameParam == "Path"){ urlParam.strPath = ValueParam; }
		
			if (!XmlOk)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfsOptions section: unexpected XML node <%s>", NameParam.c_str()));
				return false;
			}
		}
	}
	return true;
}
USHORT Gmanager::startProcessingFiles(const string csFileName, const string EquipName)
{
	//les trig de l'ie ne sont pas traitées !
	thread iniscan(fcinitThread);
	iniscan.detach();
	return DEVIO_OK;
}

void fcinitThread(){
	if (!sendstop){
		m_threadHndsd[0] = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)&PostJSON, 0, 0, &m_threadIdsd);
	}
	if (!scanstop){
		m_threadHndsd[1] = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)&fcScanForFailed, 0, 0, &m_threadIdsc);
	}
	WaitForMultipleObjects(2, m_threadHndsd, TRUE, INFINITE);
}
bool ParseConfigFile(const string &pathXmlFile)
{

	ifstream xmlFile(pathXmlFile);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt.get_child("config"))
	{
		if (v.first == "LocalSetup")
		{
			if (!ParseLocalSetupSection(v.second))
				return false;
		}
	
		else if (v.first == "FilesOptions")
		{
			if (!ParseFilesOptionsSection(v.second))
				return false;
		}
		else if (v.first == "ThingWorxOptions")
		{
			if (!ParseThingWorxOptionsSection(v.second))
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>");
			
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse ArchivesThWorks.xml file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}
	initcritsec();
	g_manager.startProcessingFiles("","");
	return true;
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin, PSZ pszDevIOPathFileDvo, PSZ pcArguments){

	USHORT usError = DEVIO_OK;
	time_t lTime = 0;
	stringstream oss;

	time(&lTime);
	cfgDevio.g_PathBin = pszDevIOPathFileBin;
	cfgDevio.g_PathDbBin = pszDevIOPathFileDvo;

	size_t found = cfgDevio.g_PathBin.rfind("\\");
	if (found == cfgDevio.g_PathBin.length() - 1)
	{
		cfgDevio.g_PathBin.erase(found);
		found = cfgDevio.g_PathBin.rfind('\\');
	}
	cfgDevio.g_PathLogDirectory = cfgDevio.g_PathBin.substr(0, found);
	
	size_t bfound = cfgDevio.g_PathDbBin.rfind('\\');
	if (found == cfgDevio.g_PathDbBin.length() - 1)
	{
		cfgDevio.g_PathDbBin.erase(found);
		bfound = cfgDevio.g_PathDbBin.rfind('\\');
	}
	string strtmp = cfgDevio.g_PathDbBin.substr(0, bfound);
	cfgDevio.g_PathDbBin = strtmp;

	if (found == string::npos)
		return DEVIO_NO_OK;
	
	cfgDevio.g_nbloglines = 5;// config xml pas encore lue
	

	oss.str("");
	oss << cfgDevio.g_PathBin << "\\" << NAME_ARCHIVE << ".xml";
	cfgDevio.g_PathXMLFile = oss.str();

	if (!ParseConfigFile(cfgDevio.g_PathXMLFile))
	{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read Parameters from <%s> Error", cfgDevio.g_PathXMLFile.c_str()));
			usError = DEVIO_NO_OK;
		
	}
	else{

			usError = DEVIO_OK;
	}

	if (usError == DEVIO_OK){
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Configuration file loaded <%s> ", cfgDevio.g_PathXMLFile.c_str()));
		cfgDevio.g_loglenght = cfgDevio.g_nbloglines;
		found = cfgDevio.g_PathDbBin.rfind('\\');
		if (found == cfgDevio.g_PathDbBin.length() - 1)
		{
			cfgDevio.g_PathDbBin.erase(found);
		}
	}
	return usError;

}

//***********************************************************************************************************************************************************
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesTrigger(PSZ Sfilename, PSZ EquipName)
{
	USHORT Qsize = g_manager.GetqryCount();
	if (Qsize == MAX_QUEUE){//L'IE RECOIT DEVIO_BUSY et renomme les fichiers reçus en ''BUSY_XXXX'
		return DEVIO_BUSY;
	}

//	g_manager.startProcessingFiles(Sfilename, EquipName);
	
	return DEVIO_OK;
}

string Base64::encodeData(const string & data)
{
	const size_t dbuf = data.size() % 3;
	size_t sz = data.size() / 3 * 4;
	sz += (dbuf != 0) ? 4 : 0;
	un32 b64;
	string out,b64tbl;
	if (paramFiles.m_encodingType == "B64")
	{
		b64tbl = b64table;
	}
		
		if (paramFiles.m_encodingType == "B64U")
		{
			b64tbl = b64urltable;
		}

	out.resize(sz);
	size_t i = 0, k = 0;
	while (i < data.size() - dbuf)
	{
		b64.c[3] = data[i++];
		b64.c[2] = data[i++];
		b64.c[1] = data[i++];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask1) >> 26)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask2) >> 20)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask3) >> 14)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask4) >> 8)];
	}
	b64.l = 0;
	switch (dbuf)
	{
	case 1:
		b64.c[3] = data[i++];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask1) >> 26)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask2) >> 20)];
		out[k++] = fillchar;
		out[k++] = fillchar;
		break;
	case 2:
		b64.c[3] = data[i++];
		b64.c[2] = data[i++];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask1) >> 26)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask2) >> 20)];
		out[k++] = b64tbl[static_cast <int> ((b64.l & mask3) >> 14)];
		out[k++] = fillchar;
		break;
	}
	return out;
}

string freadfile(const string &fileFullName)
{
	//Ajouter Try/Catch !
	string ligne,sData;
	ifstream fichier(fileFullName, ios::in);
	if (fichier.is_open()){
		while (!fichier.eof())
		{
			getline(fichier, ligne);
			sData += ligne + "\n";
		}
		fichier.close();
	}
	return sData;
}

json_spirit::Value chkJson(const string &datas, const string &filename)
{
	string strDataJson("{\"content\":\"" + datas + "\", \"path\":\"" + urlParam.strPath + filename + "\"}");
	json_spirit::Value result;
	auto ok = json_spirit::read_string(strDataJson, result);
	if (!ok) {
		throw runtime_error{ "invalid json" };
	}
	return result;
}
void fcScanForFailed()
{
	g_manager.StartRunningScan();
	WIN32_FIND_DATA File;
	HANDLE hSearch;
	Gmanager::datatosend strd;
	string ShortFileName, oldFileName, QueueName;
	string stwdfile = paramFiles.m_sFileSpoolDirectory + "\\*.xls";;
	int Didx = 0; int nbFiles = 0;
	do{
		LPCSTR sSearchCrit = stwdfile.c_str();
		hSearch = FindFirstFile(sSearchCrit, &File);
		if (hSearch != INVALID_HANDLE_VALUE)
				{
					do {
						ShortFileName = File.cFileName;
						size_t found = ShortFileName.rfind("FAIL_");//Echec transmission
						size_t found2 = ShortFileName.rfind("BUSY_");//File attente pleine
						size_t found3 = ShortFileName.rfind("ERROR_");//Fichier doublon ou autre erreur
						size_t found4 = ShortFileName.rfind("SENDING_");//fichier présent dans la pile
						if (found3 <= ShortFileName.size() || found4 <= ShortFileName.size()){
							//--> fichiers en erreur ou deja dans la pile
						}
						else{
							//Sleep(300);
							if (found <= ShortFileName.size() || found2 <= ShortFileName.size())//Traitement fichiers FAIL_ ou BUSY_
							{
								Sleep(250);
								oldFileName = paramFiles.m_sFileSpoolDirectory + ("\\") + ShortFileName;
								ShortFileName.erase(0, 5);
								QueueName = paramFiles.m_sFileSpoolDirectory + ("\\SENDING_") + ShortFileName;
								int rname = rename(oldFileName.c_str(), QueueName.c_str());
								Sleep(150);
								if (rname != 0){
									string ErrTime = fcUtimeStamp();
									string ErrName = paramFiles.m_sFileSpoolDirectory + "\\ERROR_" + ErrTime + "_" + ShortFileName;
									rename(oldFileName.c_str(), ErrName.c_str());
								}
								else{
									strd.fname = ShortFileName;	strd.b64data = "";
									g_manager.AddToQueue(strd);	//ajout du fichier dans la pile
									g_manager.IncqryCount();	//incremente le compteur de la pile
								}
							}
							else{//--> fichiers copiés manuellement dans le spool
								Sleep(250);
								oldFileName = paramFiles.m_sFileSpoolDirectory + ("\\") + ShortFileName;
								QueueName = paramFiles.m_sFileSpoolDirectory + ("\\SENDING_") + ShortFileName;
								int rname = rename(oldFileName.c_str(), QueueName.c_str());
								Sleep(150);
								if (rname != 0){
									string ErrTime = fcUtimeStamp();
									string ErrName = paramFiles.m_sFileSpoolDirectory + "\\ERROR_" + ErrTime + "_" + ShortFileName;
									rename(oldFileName.c_str(), ErrName.c_str());
								}
								else{
									strd.fname = ShortFileName;	strd.b64data = "";
									g_manager.AddToQueue(strd);		//ajout du fichier dans la pile
									g_manager.IncqryCount();		//incremente le compteur de la pile
								}
							}
						}
								

						} while (FindNextFile(hSearch, &File));
				}
			
				FindClose(hSearch);
				Sleep(3000);
	} while (!scanstop);
	g_manager.StopRunningScan();
	g_manager.ResEventScan();
}

string fcUtimeStamp(){
	time_t curTime = time(nullptr);
	string Tstamp = to_string(curTime);
	return Tstamp;
}

USHORT PostJSON()
{
	EnterCriticalSection(&CriticalSection);
	g_manager.StartRunningSend();
	
	USHORT usError = DEVIO_OK;
	
	while (!sendstop){
		int Qsize = g_manager.GetqryCount();
		if (Qsize > 0){
			Gmanager::datatosend strd;
			strd = g_manager.readFromQueue();
			g_manager.remFromQueue();//depile le fichier
			CURL *curl = curl_easy_init();;
			char errbuf[CURL_ERROR_SIZE] = { 0, };
			struct curl_slist *headers = NULL;
			shared_ptr<curl_slist> activeHttpHeaders;
			char agent[1024] = { 0, };

			if (!curl) {
				fprintf(stderr, "Error: curl_easy_init failed.\n");
				curl_slist_free_all(headers);
				curl_easy_cleanup(curl);
			}

			curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0);
			curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0);

			snprintf(agent, sizeof agent, "libcurl/%s", curl_version_info(CURLVERSION_NOW)->version);

			agent[sizeof agent - 1] = 0;

			curl_easy_setopt(curl, CURLOPT_USERAGENT, agent);

			curl_easy_setopt(curl, CURLOPT_HTTPHEADER, nullptr);
			headers = curl_slist_append(headers, "Content-Type: application/json");
			headers = curl_slist_append(headers, "Accept: application/json ");
			string strapk = "appKey: " + urlParam.strLogin;
			headers = curl_slist_append(headers, strapk.c_str());
			activeHttpHeaders.reset(headers, curl_slist_free_all);

			string filePath = paramFiles.m_sFileSpoolDirectory + "\\SENDING_";
			string fullName = filePath + strd.fname;
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "B64 encoding File : <%s> ", fullName.c_str()));
			string B64data = B64FileEncode.encodeData(freadfile(fullName));

			json_spirit::Value json = chkJson(B64data, strd.fname);
			string strJson(json_spirit::write_string(json));
			curl_off_t length_of_data = (long)strlen(strJson.c_str());

			curl_easy_setopt(curl, CURLOPT_HTTPHEADER, activeHttpHeaders.get());
			curl_easy_setopt(curl, CURLOPT_POSTFIELDS, strJson.c_str());
			curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, length_of_data);
			curl_easy_setopt(curl, CURLOPT_URL, urlParam.strURL.c_str());
			//curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

			try {
				auto curlCode = curl_easy_perform(curl);
				if (curlCode == CURLE_OK){

					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, " File : <%s> sent ", strd.fname.c_str()));
					usError = DEVIO_OK;
				}
				else{

					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Sending Error : <%s> ", strd.fname.c_str()));
					usError = DEVIO_NO_OK;
				}

				curl_easy_cleanup(curl);
				g_manager.DecqryCount();//décrémente le compteur de pile
				Qsize = g_manager.GetqryCount();//refresh nombre de fichiers dans la pile
			}

			catch (const exception &e){

				curl_easy_cleanup(curl);
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Error in CURL module <%s>", e.what()));
				usError = DEVIO_NO_OK;
			}

			string fichName = paramFiles.m_sFileSpoolDirectory + "\\SENDING_" + strd.fname;
			string archName = paramFiles.m_sFileSentDirectory + "\\" + strd.fname;

			if (usError == DEVIO_OK)
			{
				if (!paramFiles.m_blnkeepSentFiles)
				{
					DeleteFile(fichName.c_str());//effacement du fichier
				}
				else
				{
					USHORT moverror = MoveFile(fichName.c_str(), archName.c_str());//mise en archivage local
					if (moverror!=1){
						DeleteFile(fichName.c_str());
					}

				}
			}
			else{
				string FailName = paramFiles.m_sFileSpoolDirectory + "\\FAIL_" + strd.fname;
				int chkRename = rename(fichName.c_str(), FailName.c_str());//echec transmission on renomme le fichier FAIL_XXXXX.xls
				if (chkRename != 0){
					string ErrTime = fcUtimeStamp();
					string FailName = paramFiles.m_sFileSpoolDirectory + "\\ERROR_" + ErrTime + "_" + strd.fname;
					rename(fichName.c_str(), FailName.c_str());
				}
			}
		}
		Sleep(2000);
	}//while !sendstop


	g_manager.ResEventSend();
	g_manager.StopRunningSend();
	LeaveCriticalSection(&CriticalSection);
	return usError;
}


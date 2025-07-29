//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "interface.h"
#include "EventManager.h"
#include "EventChannel.h"
#include "DevIOKitTrace.h"
#include "EventDiscovery.h"
#include "EventConnect.h"
#include "Error.h"
#include "sms.h"
#include <boost/tokenizer.hpp>
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <memory>

namespace DevIO { namespace IESMS {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeSendLateSms,				"-SENDSMS",			DevIOParameterDescription::NoValue },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeItemHistoricalDataCreate,	DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE, DevIOParameterDescription::NoValue },
	{ ParamIeTimeToWait,				"-TIMESMS"},
	{ ParamIeOldSummary,				"-OLDS",			DevIOParameterDescription::NoValue },
	{ ParamIeHistLastValue,				"-HLV",				DevIOParameterDescription::NoValue },

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopChannelProcessing( false )
	, m_oldSummary(FALSE)
	, m_hlv(FALSE)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 2015 SMS %s" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIeNumber].in(argc, argv).getValue(m_usNumber) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_bIHDC = parameters[ParamIeItemHistoricalDataCreate].in(argc, argv).isSet();
		m_bSendLateSms = parameters[ParamIeSendLateSms].in(argc, argv).isSet();
	
		m_bTimeToWaitSms = parameters[ ParamIeTimeToWait ].in( argc, argv ).getValue(m_timeToWaitSms);
		m_oldSummary = parameters[ ParamIeOldSummary ].in( argc, argv ).isSet();
		m_hlv = parameters[ ParamIeHistLastValue ].in( argc, argv ).isSet();

		m_timer = std::auto_ptr<DevIOTimer>(new DevIOTimer);
		m_timer->setCallBack(this, &Interface::timerTimeout);
		
		// Démarrer les threads
		DevIOTimerInit(TRUE);
		eventManager.startEventProcessing();
		m_channelProcessingThread.start(this, &Interface::channelProcessing);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
						// initialisation de l'interface equipement
						setup(request);
						break;
					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						eventManager.pushEvent( new EventDiscovery( request ) );
						break;

					case DEVIO_RID_EQUIPMENT:
						connectOrDisconnect( request );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 

						//autoReq permet l'acq après la fin des messages
						stopRequest = request;
						break;
						
					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}
				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );

		m_timer->stop();
		m_timer.release();
		eventManager.stopEventProcessing();
		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();
		equipments.clear();
		DevIOTimerUninit();
	}
	catch (const InitError &) 
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
	catch(ErrorStructFile &e)
	{
		// en erreur d'entete de fichier de sauvegarde !!	
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
		Beep(1000,1000);
		Sleep(5000);
	}

}
//*******************************************************************************************
void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}
//******************************	SETUP	*******************************************
VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	if (m_bTimeToWaitSms)
	{
		std::string firstLine1 = readFirstLineFileSavedSMS(PATH_FILE_SAVE_SMS); // Entete fichier sauvegarde principal
		std::string firstLine2 = readFirstLineFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);//Entete fichier sauvegarde (Backup)
	
		if (firstLine1.find(":") != std::string::npos 
			&& firstLine2.find(":") != std::string::npos ) //NombreLigne : temps de modif du fichier(s)
		{
			firstLine1 = firstLine1.substr(firstLine1.find(":")+1);
			firstLine2 = firstLine2.substr(firstLine2.find(":")+1);
			unsigned long time1 = atol ( static_cast<const char *> (firstLine1.c_str()));
			unsigned long time2 = atol ( static_cast<const char *> (firstLine2.c_str()));

			//Ouvrir le fichier le plus récent
			if (time1 < time2)
				readFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);
			else
				readFileSavedSMS(PATH_FILE_SAVE_SMS);
		}
		else if (firstLine1.find(":") != std::string::npos )
		{
			readFileSavedSMS(PATH_FILE_SAVE_SMS);
		}
		else if (firstLine2.find(":") != std::string::npos )
		{
			readFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);
		}
		else// Les fichiers sont vides ou érronés
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Warning::  Fichier Vide ou érroné");
			return ;
		}

		std::map<std::string, waitSMS> waitSmsMap = Interface::global().getWaitingSMS();
		Interface::global().rechercheNextSms(waitSmsMap);
		Interface::global().setWaitingSMS(waitSmsMap);
		Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);
	}
}

void Interface::rechercheNextSms(std::map<std::string, waitSMS> &waitSmsMap)
{
	std::map<std::string, waitSMS>::iterator it;
	std::ostringstream oss;
	std::string strPdu;

	for( it= waitSmsMap.begin(); it != waitSmsMap.end(); it++)
	{
		std::ostringstream oss;
		oss << (*it).second.getNextSms();
		
		if( (*it).second.rechercheSms(oss.str(), false) )
		{
			(*it).second.setSmsAttente((*it).second.getNextSms()); // Si le Sms attendu existe deja dans la file d'attente ==>  decoder et l'envoyer
			(*it).second += 1; // On attend le sms suivant +1
			Interface::global().rechercheNextSms(waitSmsMap);
			return;
		}
		else 
		{
			if( (*it).second.getListSms().size() > 0)
			{
				if( !Interface::global().isSetSendLateSms() )
				{	
					(*it).second.supprimSmsV3((*it).second.getNextSms()); // supprimer les sms non réceptionnés
				}
				else
				{
					(*it).second.sendLateSms((*it).second.getNextSms());
				}
			}
		}		
	}

	//Interface::global().setWaitingSMS(waitSmsMap);

	for( it= waitSmsMap.begin(); it != waitSmsMap.end(); it++)
	{
		if( (*it).second.getListSms().size() > 0) // rechercher si il ya des sms en attentte ==> on lance le timer 
		{
			Interface::global().startTimer(Interface::global().getTimeToWait());
			return;
		}
	}
}
//***********************************************************************************
DWORD Interface::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do
	{
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			eventManager.pushEvent( new EventChannel(channelData) );
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError();
}

Interface::Initializer::~Initializer()
{
	// Arrêter les threads
	if (Interface::global().isSetTimeToWait())
		Interface::global().writeFileSavedSMS(PATH_FILE_SAVE_SMS);

	DevIOClose();
}
//********************		TIMER	****************************
void Interface::timerTimeout(const DevIOTimerEvent & event)
{
	this->eventManager.pushEvent( new EventTimerInterface(event) );
}

void Interface::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n TIMER::Waiting  %d s in INTERFACE")
		% (delay/1000);

	m_timer->start(delay);
}
//*****
void Interface::stopTimer()
{
	if( m_timer->isRunning())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop Timer s in INTERFACE");
		m_timer->stop();
	}
}

//****************	Calcule le nombres de lignes nécessaires pour sauvegarder les infos ds un fichier	*************************
size_t Interface::calculNbrLine()
{
	std::map<std::string, waitSMS>::iterator it;
	size_t count = 1;

	for(it = m_waitingSMS.begin(); it != m_waitingSMS.end(); it++)
	{
		count += (*it).second.getListSms().size();
		count += 1;
	}
	return count;
}

//******************					Ecriture Fichier			*************************************************************************
void Interface::writeFileSavedSMS(std::string nameFile)
{
/****************** Structure Fichier **************************************************************
*	Nombre_de_lignes:Temps_Modif_Fichier\n              		//Entéte Fichier					*
*	Num_Site;Num_SMS;Temps_Recep_Dernier_SMS;SMS_PDU;Call_Adr   // Sauvegarde d'un SMS en attente	*
*	NNum_Site;Num_SMS;Temps_Recep_Dernier_SMS;/;/         		//Sauvegarde Du SMS attendu			*
*****************************************************************************************************/
	std::map<std::string, waitSMS>::iterator it;
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n Write File SMS Saved" );
	FILE  *file = NULL;
	std::string pathFile;
	std::string sep = ";";
	infosSMS infos;
	std::ostringstream oss;
	time_t timeNow;
	time (&timeNow);

	pathFile = Interface::global().dataBasePath();
	pathFile += nameFile;

	if( (file = fopen( pathFile.c_str(), "w+" )) == NULL )
	{
		DevIOAnalyserInformations(0,"writeFileSavedSMS::Erreur lors de l'ouverture du fichier %s", pathFile);
		return;
	}
	else
	{
		oss << Interface::global().calculNbrLine() << ":" << timeNow ;//<< "\n";
		fputs(oss.str().c_str(), file);

		for(it = m_waitingSMS.begin(); it != m_waitingSMS.end(); it++)
		{
			oss.str("");
			oss << "\n" << (*it).first << ";" << (*it).second.getNextSms() << ";" << (*it).second.getTimeLastSms()
				<< ";" << "/" << ";" << "/";
			fputs(oss.str().c_str(), file);

			std::vector<infosSMS> listSms = (*it).second.getListSms();

			for(size_t i=0; i< listSms.size(); ++i)
			{
				oss.str("");
				oss	 << "\n" << listSms[i].numSite	<< ";"
					 << listSms[i].numSMS		<< ";"
					 << listSms[i].timeReceive	<< ";"
					 << listSms[i].smsPdu		<< ";";
				if ( listSms[i].callAdress != "\n")
					 oss << listSms[i].callAdress;

				fputs(oss.str().c_str(), file);
			}
		}
		fputs("\n", file);
		fclose(file);
	}
	return;
}

//*****************************************************************
void Interface::readFileSavedSMS(std::string fileName)
{
/****************** Structure Fichier **************************************************************
*	Nombre_de_lignes:Temps_Modif_Fichier\n              		//Entéte Fichier					*
*	Num_Site;Num_SMS;Temps_Recep_Dernier_SMS;SMS_PDU;Call_Adr   // Sauvegarde d'un SMS en attente	*
*	NNum_Site;Num_SMS;Temps_Recep_Dernier_SMS;/;/         		//Sauvegarde Du SMS attendu			*
*****************************************************************************************************/
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n readFileSavedSMS::READ File SMS Saved" );
	bool quit, firstLine = true;
	USHORT lineCounter = 0, nbrLines = 0;
	FILE  *file=NULL, *fileBackup=NULL;
	std::string pathFile;
	char line[1000];
	std::string sep=";", FirstLine;
	infosSMS infos;
	std::map<std::string, waitSMS>::iterator it2;

	pathFile = Interface::global().dataBasePath();
	pathFile += fileName;

	if( (file = fopen( pathFile.c_str(), "r" )) == NULL )
	{
		DevIOAnalyserInformations(0,"readFileSavedSMS::Erreur lors de l'ouverture du fichier %s", pathFile);
		return;
	}
	else
	{
		if( fseek( file, 0, SEEK_SET) != 0 )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n readFileSavedSMS::SEEK" );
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
						quit=TRUE;
						return;
					}
					else
					{
						lineCounter++;
						quit=FALSE; // Lire plusieurs lignes de sms
						if( firstLine)
						{
							FirstLine = std::string(line);
							std::string lineTmp = std::string(line);
							if( lineTmp.find(":") != std::string::npos)
							{
								lineTmp = lineTmp.substr(0, lineTmp.find(":"));
								nbrLines = atoi(static_cast<const char *>(lineTmp.c_str()));
								firstLine = false;
							}
							else
							{
								m_waitingSMS.clear();
								throw ErrorStructFile (" \n  //!\\ readFileSavedSMS::Fichier Erroné //!\\ ");
							}
						}
						else
						{
							waitSMS waitSms;
							std::string data2 = std::string(line);
							std::vector<std::string> field;
							tokenize( field, data2, sep );
							
							if( field.size() < 5 )
							{
								m_waitingSMS.clear();
								throw ErrorStructFile (" \n  //!\\ readFileSavedSMS::Fichier Erroné //!\\ ");
							}
							else
							{
								infos.numSite = field[0];
								infos.numSMS = field[1];
								infos.timeReceive = field[2];	
								infos.smsPdu = field[3];
								infos.callAdress = field[4];

								if(infos.smsPdu == "/") // c'est la ligne du SMS Attendu
								{
									it2 = m_waitingSMS.find(infos.numSite);
									if( it2 == m_waitingSMS.end())
									{
										m_waitingSMS.insert(std::pair<std::string, waitSMS>(infos.numSite, waitSms));
									}
									std::istringstream iss(infos.numSMS);
									unsigned short numSms; time_t time;
									iss >> numSms;
									iss.str(infos.timeReceive.c_str());
									iss >> time;
									
									m_waitingSMS[infos.numSite].setSmsAttente(numSms);
									m_waitingSMS[infos.numSite].setTimeLastSms(time);
									m_waitingSMS[infos.numSite].setFirstReceive(false);

								}
								else
								{
									it2 = m_waitingSMS.find(infos.numSite);
									if( it2 == m_waitingSMS.end())
									{
										m_waitingSMS.insert(std::pair<std::string, waitSMS>(infos.numSite, waitSms));
									}
									m_waitingSMS[infos.numSite].addSms(infos);
									m_waitingSMS[infos.numSite].setFirstReceive(false);
								}
							}
						}
					}
				}
				else
				{
					quit=TRUE;
				}

			}while(!quit);

		}
		fclose(file);
	}

	if (nbrLines != lineCounter && lineCounter != 0)
	{
		m_waitingSMS.clear();
	    throw ErrorStructFile (" \n  //!\\ readFileSavedSMS::Fichier Erroné //!\\ ");
	}
}
//*******************************************************************
std::string Interface::readFirstLineFileSavedSMS(std::string fileName)
{
/****************** Structure Fichier **************************************************************
*	Nombre_de_lignes:Temps_Modif_Fichier\n              		//Entéte Fichier					*
*	Num_Site;Num_SMS;Temps_Recep_Dernier_SMS;SMS_PDU;Call_Adr\n  // Sauvegarde d'un SMS en attente	*
*	NNum_Site;Num_SMS;Temps_Recep_Dernier_SMS;/;/\n         		//Sauvegarde Du SMS attendu		*
*****************************************************************************************************/
	bool quit, firstLine = true;
	USHORT nbrLines = 0;
	FILE  *file=NULL;
	std::string pathFile;
	char line[1000];
	std::string sep=";", FirstLine;

	pathFile = Interface::global().dataBasePath();
	pathFile += fileName;

	if( (file = fopen( pathFile.c_str(), "r" )) == NULL )
	{
		DevIOAnalyserInformations(0,"FirstLineFile::Erreur lors de l'ouverture du fichier %s", pathFile);
		return"";
	}
	else
	{
		if( fseek( file, 0, SEEK_SET) != 0 )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n FirstLineFile::SEEK" );
			return"";
		}
		else
		{
			do
			{	
				if( fgets(line, sizeof(line), file) != 0 )
				{	
					if( (ftell(file)) == -1 )
					{	
						quit=TRUE;
						return "";
					}
					else
					{
						quit=TRUE; // Lire plusieurs lignes de sms
						FirstLine = std::string(line);
						return FirstLine;
					}
				}
				else
				{
					quit=TRUE;
				}

			}while(!quit);
		}
		fclose(file);
	}
	return "";
}
					
//**************************************************************************************************
void Interface::tokenize( std::vector<std::string> &output, std::string line, std::string & delim )
{
	while (line.size() != 0)
	{
		std::string::size_type p = line.find( delim );
		if (p == std::string::npos)
		{
			output.push_back(line);
			line = "";
		}
		else
		{
			output.push_back(line.substr( 0, p )) ;
			line.erase( 0, p + 1 );
		}
	}
}

ULONG Interface::getLocalTime(time_t timeT)
{
	struct tm * timeinfo = gmtime ( &timeT );
	time_t utc = mktime( timeinfo );
	long offset = (long)(utc - timeT);
	return (static_cast<ULONG>(timeT + offset));
}

}}
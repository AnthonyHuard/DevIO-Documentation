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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionSendSms.h"
#include "Equipment.h"
#include "Interface.h"
#include "smsIjinus.h"
#include "EventChannel.h"
#include "DevIOKitTrace.h"
#include "EventTimerEquipment.h"
namespace DevIO { namespace IESMS {

// ************************ Savegarder les infos du SMS dans la structure infoSMS ******************************
void ActionSendSms::saveSms(infosSMS &infos, std::string const &pdu, std::string callAdr, unsigned short const &m_numSite, unsigned short const &m_numSms, time_t const &m_timeNow)
{
	std::ostringstream oss;

	oss << m_numSite;
	infos.numSite = oss.str() ;

	oss.str("");
	oss << m_numSms;
	infos.numSMS = oss.str();

	oss.str("");
	oss << m_timeNow;
	infos.timeReceive = oss.str() ;

	infos.smsPdu = pdu ;
	infos.callAdress =callAdr ;
}
//*************** Convertir de Hex en ASCII *************
std::string CharToHex (std::string const &string)
{
	std::ostringstream oss;

	for (size_t i = 0; i < string.length(); i++ )
	{
		oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << USHORT( static_cast<unsigned char>(string[i]) );
	}
	oss << std::ends;
	return oss.str();

}

std::string HexToChar (std::string const &hex )
{
	const char *c = hex.c_str();
	std::string string;
	unsigned int x;

	while(*c != 0) 
	{
		sscanf(c, "%2X", &x);
		string += x;
		c += 2;
	}
	return string;
}
//************************************************************************************
bool checkNexDay(const time_t &timelastSms, const time_t &timeNow)
{
	if( timelastSms == 0)
		return true;

	struct tm  *ptm ;
	USHORT dayNow, monthNow, yearNow;
	
	ptm = localtime (&timeNow);

	dayNow = ptm->tm_mday;
	monthNow = ptm->tm_mon;
	yearNow = ptm->tm_year;

	ptm = localtime (&timelastSms);
	

	if( dayNow > ptm->tm_mday || monthNow > ptm->tm_mon || yearNow > ptm->tm_year)
	{
		return false;
	}
	return true;
}
//**********************************************************************

// class ActionSendSms
ActionSendSms::ActionSendSms(Equipment & equipment, std::string &sms)
	: Action( equipment ),
	m_smsPdu(sms)
{
	m_smsHex = CharToHex(m_smsPdu);
}

std::string ActionSendSms::traceName() const
{
	return "Sending Sms";
}

void ActionSendSms::clean()
{
	Action::clean();
}

Action::Result ActionSendSms::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Sending in Equipement (%s)") %m_equipment.id;
	time (&m_timeNow);
	getConstructeur( m_smsPdu );

	try
	{
		infosSMS smsInfos;
		waitSMS waitSms;
		std::map<std::string, waitSMS> waitSmsMap = Interface::global().getWaitingSMS();
		std::map<std::string, waitSMS>::iterator it;

		it = waitSmsMap.find(m_equipment.getAddress());

		if(it != waitSmsMap.end())
		{
			
			PduIterator pdu( m_smsPdu );

			if((checkNexDay(it->second.getTimeLastSms(), m_timeNow) && m_constructeur == IJINUS )|| m_constructeur != IJINUS) // 86400 secondes == 1 jour (Ijinus)
			{	
				//******** c'est le SMS attendu/ ou Sms numéro 1 (début) ********
				if((*it).second.getNextSms() == m_numSms)
				{
					decodeSmsAndWaitNext((*it).second, pdu);
					rechercheNextSms(waitSmsMap, 3);
					Interface::global().setWaitingSMS(waitSmsMap);
					Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);// Sauvegarder tout les Sms en attente
					return Completed;
				}
				//******** Si c'est la premiére réception des SMS (fichier de sauvegarde VIDES) ****
				//*******  Si le num SMS reçu est au début du compteru alors que le num SMS attendu est au fin du compteur*************
				else if( ((*it).second.getFirstReceive()) || (((*it).second.getNextSms() > BEGIN_END_CONTER) && (m_numSms < NUM_MAX)) 
						 || (m_numSms > (*it).second.getNextSms()) )
				{
					saveSmsForWaiting((*it).second);
					Interface::global().setWaitingSMS(waitSmsMap);
					Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);

					if((*it).second.getFirstReceive())
						m_equipment.startTimerBegininig(DEFAULT_TIMER_BEGINNING);// Sauvegarder tout les Sms en attente
					else if( ((*it).second.getNextSms() > BEGIN_END_CONTER) && (m_numSms < NUM_MAX) )
						m_equipment.startTimerResetCounter(DEFAULT_TIMER_END_COUNTER);// Sauvegarder tout les Sms en attente
					else if(m_numSms > (*it).second.getNextSms())
						m_equipment.startTimerWaitSms(Interface::global().getTimeToWait());
					else
						return Failed;

					return StillActive;
				}
				//********* Si "-SENDSMS" en envoie méme les SMS reçus en retard*******************
				else if( Interface::global().isSetSendLateSms() )
				{
					decodeSms(m_constructeur, pdu, m_equipment.equipmentCallAddress());
					return Completed;
				}
				else
				{
					saveSms(smsInfos, m_smsHex, m_equipment.equipmentCallAddress(), m_numSite, m_numSms, m_timeNow);
					(*it).second.traceSms(TAG_SMS_DELETED, smsInfos.numSMS, smsInfos.smsPdu, smsInfos.numSite);
					return Completed;
				}	
			}
			//******** Remise Compteur a Zéro (IJINUS)*************************
			else
			{
				//(*it).second.reset(); // Chaque jour le compteur de Ijinus se remet à Zero

				if((*it).second.getNextSms() == m_numSms)
				{
					decodeSmsAndWaitNext((*it).second, pdu);
					rechercheNextSms(waitSmsMap, 3);
					Interface::global().setWaitingSMS(waitSmsMap);
					Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);// Sauvegarder tout les Sms en attente*
					return Completed;
				}
				else
				{
					saveSmsForWaiting((*it).second);
					m_equipment.startTimerResetCounter(DEFAULT_TIMER_END_COUNTER);
					Interface::global().setWaitingSMS(waitSmsMap);
					Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);// Sauvegarder tout les Sms en attente*
					return StillActive;
				}
				
			}
		}
		//******* Premier SMS reçu *****************
		else
		{
			saveSmsForWaiting(waitSms);
			waitSmsMap[m_equipment.getAddress()] = waitSms;
			m_equipment.startTimerBegininig(DEFAULT_TIMER_BEGINNING); 
			Interface::global().setWaitingSMS(waitSmsMap);
			Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);// Sauvegarder tout les Sms en attente
			return StillActive;
		}
	}
	catch( ErrorEndOfPdu &e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ErrorType &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ErrorUnsupported &e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
	}
	catch( ... )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "EventChannel::process: Erreur !!");
	}

	return Completed;;	
}
//************************ EVENT TIMER *********************************************
Action::Result ActionSendSms::processEvent(const EventTimerEquipment & event)
{
	std::map<std::string, waitSMS> waitSmsMap = Interface::global().getWaitingSMS();
	bool result = rechercheNextSms(waitSmsMap, event.getKind());
	time (&m_timeNow);
	Interface::global().setWaitingSMS(waitSmsMap);
	Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);

	if (result == true)
		return StillActive;
	else
		return Completed;
}
//**************************EVENT CHANNEL ****************************************
Action::Result ActionSendSms::processEvent(const EventChannel & event)
{
	m_smsPdu = event.getSms();
	m_smsHex = CharToHex(m_smsPdu);

	if(m_equipment.isRunning())
	{
		start();
		return Action::StillActive;
	}
	else
		return start();

}
//***************************** Decodage SMS ***************************************************
void ActionSendSms::decodeSms( unsigned short const constructeur, PduIterator &pdu, std::string callAdr )
{
	BaseSmsPtr msgSms;
	if (constructeur == IJINUS)
	{
		msgSms = BaseSmsPtr( new smsIjinus() );
	}
	else
	{
		msgSms = BaseSmsPtr( new sms() );
	}
	msgSms->decodePdu( pdu );
	msgSms->unsolicitedSend( callAdr );
}

//*************** Décodage infos SMS ********************************
void ActionSendSms::getConstructeur(const std::string &strPdu)
{
	try
	{
		PduIterator pduTmp( strPdu );
		int version;
		pduTmp.get(version, 4);

		switch (version)
		{
		case 0:
			break;
		case 1:
		case 2:
		case 3:
			pduTmp.decal(6);
			break;
		default:
			throw ErrorType("EventChannel::getConstructeur. Erreur de version %i ") %version; 
			break;
		}

		pduTmp.get(m_constructeur, 4);
		pduTmp.get(m_numSms, 8);

		switch (version)
		{
		case 0:
			pduTmp.get(m_numSite,12);
			break;
		case 1:
		case 2:
		case 3:
			pduTmp.get(m_numSite,16);
			break;
		default:
			throw ErrorType("EventChannel::getConstructeur. Erreur de version %i ") %version; 
			break;
		}
	}
	catch( ... )
	{
		throw;
	}
}
//****************** Rechercher les SMS a attendre ou/et Envoyer ****************************
bool ActionSendSms::rechercheNextSms(std::map<std::string, waitSMS> &waitSmsMap, USHORT kind)
{
	std::map<std::string, waitSMS>::iterator it;
	std::ostringstream oss;
	std::string strPdu;

	it = waitSmsMap.find(m_equipment.getAddress());

	if(it != waitSmsMap.end())
	{
		if ( (*it).second.getFirstReceive() )
		{
			(*it).second.setSmsAttente((*it).second.getFirstSmsToSend());
		}
		std::ostringstream oss;
		oss << (*it).second.getNextSms();

		if( (*it).second.rechercheSms(oss.str(), false) )
		{
			(*it).second.setSmsAttente((*it).second.getNextSms());
			(*it).second += 1;
			return rechercheNextSms(waitSmsMap, kind);
		}
		else 
		{
			if( (*it).second.getListSms().size() > 0) //Rechercher dans les sms en attente
			{
				if( !Interface::global().isSetSendLateSms() )
				{
					(*it).second.setSmsAttente((*it).second.getNextSms());
					(*it).second.supprimSmsV3((*it).second.getNextSms());
				}
				else
				{
					(*it).second.setSmsAttente((*it).second.getNextSms());
					(*it).second.sendLateSms((*it).second.getNextSms());
				}
				 //Supprimer les Sms avec des timeOut
				if( kind == 1)
				{
					if( !(*it).second.getFirstReceive() )
					{
						(*it).second.setSmsAttente((*it).second.getFirstSmsToSend());
						oss.str("");
						oss << (*it).second.getNextSms();
						while( (*it).second.rechercheSms(oss.str(), false) )
						{
							(*it).second.setSmsAttente((*it).second.getNextSms());
							(*it).second += 1;
							oss.str("");
							oss << (*it).second.getNextSms();
						}
					}
				}
				else if( kind == 2)
				{
					while ( (*it).second.getNextSms() <= MAX_NUMSMS && (*it).second.getNextSms() >= BEGIN_END_CONTER )
					{
						(*it).second.rechercheSms(oss.str(), false);
						(*it).second.setSmsAttente((*it).second.getNextSms());
						(*it).second += 1;
						oss.str("");
						oss << (*it).second.getNextSms();
					}
					(*it).second.reset();
					return rechercheNextSms(waitSmsMap, 3); // Reset Compteur Ijinus aprés un TIMER_END_COUNTER
				}

				if( (*it).second.getListSms().size() > 0)
				{
					m_equipment.startTimerWaitSms(Interface::global().getTimeToWait());
					return true;
				}
				
			}
		}
	}

	return false;
}
//**************************
void ActionSendSms::decodeSmsAndWaitNext(waitSMS &waitSms, PduIterator &pdu)
{
	std::ostringstream oss;
	oss << m_numSms;
	waitSms.setSmsAttente(m_numSms);
	waitSms += 1;
	waitSms.supprimSmsV1(oss.str());
	waitSms.setTimeLastSms(m_timeNow);
	decodeSms(m_constructeur, pdu, m_equipment.equipmentCallAddress());
}
void ActionSendSms::saveSmsForWaiting(waitSMS &waitSms)
{
	infosSMS smsInfos;
	saveSms(smsInfos, m_smsHex, m_equipment.equipmentCallAddress(), m_numSite, m_numSms, m_timeNow);
	waitSms.traceSms(TAG_SMS_SAVED, smsInfos.numSMS, smsInfos.smsPdu, smsInfos.numSite);
	waitSms.addSms(smsInfos);// Save Sms
}

} }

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

#include "DevIOKitTrace.h"
#include "interface.h"
#include "pduIterator.h"
#include "Kapta.h"
#include "sms.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IESMS {

std::string getNameData(std::string adrData)
{
	std::string name;

	if( adrData == TENSION)
		name = "Voltage";
	else if( adrData == ENCRASS)
		name = "Fouling";	
	else if( adrData == CSQ)
		name = "RSSI";
	else if( adrData == MODE)
		name = "Mode";
	else if( adrData == FREQ)
		name = "Emission_Frequency";
	else if( adrData == CHL1)
		name = "Chlore_1";
	else if (adrData == CHL2)
		name = "Chlore_2";
	else if( adrData == TEMP)
		name = "Temperature";
	else if( adrData == CONDUC)
		name = "Conductivity";
	else if( adrData == PRESS)
		name = "Pressure";
	else if( adrData == TGSM)
		name = "Voltage_GSM";
	else
		name = "";

	return name;
}
void EtatCourantKapta::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{
	unsigned short val=0;
	try
	{
		m_horo.decodePdu(pdu, constructeur, MSG_ARCHIV );
		
		pdu.decal(13); //decaler 13 === ((32(4 octets) - 27 (horodatage)) + 4 (numInfo) + 4 (Format) 
		pdu.get(val,4); //tension 

		if(version == 1)
			m_mapInfos[TENSION] = static_cast< double > (3.20+val*0.64);
		else if( version ==2 || version == 3)
			m_mapInfos[TENSION] = static_cast< double > (2.3+val*0.1);

		m_mapInfosBrut[TENSION] = val;


		pdu.get(val,4); //Encrassement

		m_mapInfos[ENCRASS] = static_cast< unsigned short > (val*10);
		m_mapInfosBrut[ENCRASS] = val;

		pdu.get(val,8);// CSQ

		m_mapInfos[CSQ] =static_cast< unsigned short > (val);
		m_mapInfosBrut[CSQ] = val;

		pdu.get(val,4); // Mode

		m_mapInfos[MODE]=static_cast<unsigned short > (val);
		m_mapInfosBrut[MODE] = val;

		pdu.get(val,8); // Fréquence Emission

		m_mapInfos[FREQ]=static_cast<unsigned short > (val);
		m_mapInfosBrut[FREQ] = val;

		pdu.decal(4);
		pdu.decal(8);
		pdu.get(val,8); // Chlore 1

		m_mapInfos[CHL1] = static_cast< double > (val*0.01);
		m_mapInfosBrut[CHL1] = val;

		pdu.get(val,8); // Chlore 2

		m_mapInfos[CHL2] = static_cast< double > (val*0.01);
		m_mapInfosBrut[CHL2] = val;

		pdu.get(val,8); // Temperature

		m_mapInfos[TEMP] = static_cast< double > (val*0.3);
		m_mapInfosBrut[TEMP] = val;

		pdu.get(val,8); // Conductivité

		m_mapInfosBrut[CONDUC] = val;
		if(version == 1)
			m_mapInfos[CONDUC] = static_cast<unsigned short > (val*5+100);
		else if( version ==2 || version == 3)
			m_mapInfos[CONDUC] = static_cast<unsigned short> (val*5+30);

		pdu.get(val,8); // Pression

		m_mapInfos[PRESS] = static_cast< double > (val*0.05);
		m_mapInfosBrut[PRESS] = val;

		pdu.decal(8);

		pdu.get(val,10); // Tension Batterie GTM

		m_mapInfos[TGSM]=static_cast< double > (val*0.014);
		m_mapInfosBrut[TGSM] = val;

		pdu.decal(22);
	}
	catch( ErrorEndOfPdu )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n EtatsCourants::decodePdu. Fin Pdu.");//Cadrage ou manque infos
	}
}

void EtatCourantKapta::trace( const unsigned short constructeur )
{
	std::map<std::string, unsigned short>::iterator it;
	it = m_mapInfosBrut.begin();	
	if( it == m_mapInfosBrut.end() )
	{
		ErrorUnsupported("EtatCourantKapta::Trace. Erreur No Data to Trace" );
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++ Corps SMS Etat-Courant +++++++++++++");
	m_horo.trace();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre d'Informations: %i\n") %m_mapInfosBrut.size();

	for(it=m_mapInfosBrut.begin(); it!=m_mapInfosBrut.end(); ++it)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %-20s(Valeur Brut) == %03hu ") %getNameData((*it).first) %(*it).second;		
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n \n");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void EtatCourantKapta::unsolicitedSend(unsigned short numSite, std::string callAdr)//EnTeteSmsPtr &tutu)
{
	PDEVIO_SRV_READ pSrvRead;
	time_t t1, timeT;
	std::ostringstream oss;
	int i=0;
	std::map<std::string, double>::iterator it  = m_mapInfos.begin();

	time(&t1);   // get time now
	struct tm * now = gmtime( & t1 );

	if( (m_horo.getHeure()*60+m_horo.getMin()) > (now->tm_hour*60 + now->tm_min))
		now->tm_mday = now->tm_mday-1;

	now->tm_hour = m_horo.getHeure();
	now->tm_min = m_horo.getMin();
	now->tm_isdst = -1;
	timeT = mktime( now ) - m_horo.getBias()*60;

	try
	{
		if( Interface::global().histoLastValue() )
		{
			if( it == m_mapInfos.end() )
			{
				ErrorUnsupported("EtatCourantKapta::UnsolicitedSend. Erreur No Data to Send" );
			}

			for(it=m_mapInfos.begin(); it!=m_mapInfos.end(); ++it)
			{
				Data data;
				data.time = timeT;

				if( (*it).first == CHL1|| (*it).first == CHL2 || (*it).first == TEMP  || (*it).first == TENSION || (*it).first == TGSM ||(*it).first == PRESS)
				{
					data.usType = DEVIO_DATA_DOUBLE;
					data.val.d = (*it).second;
				}
				else
				{
					data.usType = DEVIO_DATA_USHORT;
					data.val.d = static_cast<unsigned short> ((*it).second);
				}

				data.address = (*it).first.c_str();

				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
		else
		{
			unsigned short usLen = static_cast<unsigned short>(sizeof(DEVIO_SRV_READ) + (m_mapInfos.size()-1) * sizeof(DEVIO_SRV_OBJECT));

			pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
			memset(pSrvRead,0,usLen);
			
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), callAdr.c_str());
			pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),ADR_BLOC_INFO);
			pSrvRead->usBlocTypeIO = DEVIO_INPUT;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;

			pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
			pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

			if( it == m_mapInfos.end() )
			{
				ErrorUnsupported("EtatCourantKapta::UnsolicitedSend. Erreur No Data to Send" );
			}

			for(it=m_mapInfos.begin(); it!=m_mapInfos.end(); ++it)
			{

				if( (*it).first == CHL1|| (*it).first == CHL2 || (*it).first == TEMP  || (*it).first == TENSION || (*it).first == TGSM ||(*it).first == PRESS)
				{
					pSrvRead->sObject[i].usType = DEVIO_DATA_DOUBLE;
					pSrvRead->sObject[i].sValue.d = (*it).second;
				}
				else
				{
					pSrvRead->sObject[i].usType = DEVIO_DATA_USHORT;
					pSrvRead->sObject[i].sValue.us = static_cast<unsigned short> ((*it).second);
				}

				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), (*it).first.c_str());
				pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[i].sTime.ulTimeT = static_cast<ULONG>(timeT) ;
				pSrvRead->sObject[i].usState = DEVIO_OK;
				++i;
			}

			pSrvRead->usNumberOfData = static_cast<USHORT>(m_mapInfos.size());

			oss.str("");
			oss<<numSite;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), oss.str().c_str() );
			oss.str("");

			DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
							DEVIO_RID_UNSOLLICITED_READ,
							pSrvRead,
							usLen,
							DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
		}
		}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("EtatsCourants::unsolicitedSend. Erreur fin Pdu" );
	}
}

void MesureKapta::decodePdu( PduIterator &pdu, const size_t constructeur, const unsigned short version )
{
	unsigned short val;
	unsigned short i = 0;
	try
	{
		while( ! pdu.endOfPdu() )
		{
			// Chlore 1
			pdu.get(val, 8);

			m_mapMesures[i][CHL1]= static_cast< double > (val*0.01);
			m_mapMesuresBrut[i][CHL1]= val;

			//Chlore 2
			pdu.get(val, 8);

			m_mapMesures[i][CHL2]= static_cast< double > (val*0.01);
			m_mapMesuresBrut[i][CHL2]= val;


			//Température
			pdu.get(val, 8);

			m_mapMesures[i][TEMP] = static_cast< double > (val*0.3);
			m_mapMesuresBrut[i][TEMP]= val;

			// Conductivité 
			pdu.get(val, 8);

			if(version == 1)
				m_mapMesures[i][CONDUC] = static_cast< unsigned short > (val*5+100);
			else if( version ==2 || version == 3)
				m_mapMesures[i][CONDUC] = static_cast< unsigned short > (val*5+30);

			m_mapMesuresBrut[i][CONDUC]= val;

			// Pression
			pdu.get(val, 8);

			m_mapMesures[i][PRESS] = static_cast< double > (val*0.05);
			m_mapMesuresBrut[i][PRESS]= val;
			++i;
		}
	}

	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("archivFixeMesure::decodePdu. Erreur fin Pdu" );
	}
}

void MesureKapta::trace(const EnteteArch &enteteArch)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre d'Enregistrement: %i\t Format Echantillon: %i \n") %enteteArch.m_nbEchantillon %enteteArch.m_format;

//////////////////////////////////////////////////
	time_t timeT;
	time(&timeT);   // get time now  ///
	struct tm * now = gmtime( & timeT );    ///UTC
	now->tm_hour= enteteArch.m_horo.getHeure(); /// C'est pas "Now" mais on est ds l'horodatage du SMS
	now->tm_min = enteteArch.m_horo.getMin();  ///  Pour l'afiichage de l'heure:Minute de chaque échaantillon
	now->tm_sec = 0;                           ///
	now->tm_isdst = -1;                        ///
	timeT= mktime( now )- enteteArch.m_horo.getBias()*60-(m_mapMesuresBrut.size()-1)*enteteArch.m_periodArchiv*60;   /// LOCAL
//////////////////////////////////////////////////

	for(size_t i=0; i != m_mapMesuresBrut.size(); ++i)
	{
		now = localtime(& timeT);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " \nTime: %02hu:%02hu\t")%now->tm_hour %now->tm_min;

		std::map<std::string, unsigned short>::iterator it;
		it = m_mapMesuresBrut[i].begin();

		if( it == m_mapMesuresBrut[i].end() )
		{
			throw ErrorUnsupported("Mesure Fixe::Trace. Erreur No Data to Trace" );
		}

		while(it!=m_mapMesuresBrut[i].end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "%s(BRUT) == %03hu\t ") %getNameData((*it).first) %(*it).second; // Exemple : TEMP (BRUT) == 25 
			++it;
		}

		timeT+= enteteArch.m_periodArchiv*60;   // l'heure des 5 échantillon suivants
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n");
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void MesureKapta::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_HISTO_H);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		time_t t1, timeT;
		time(&t1);   // get time now
		struct tm * now = gmtime( & t1 );//UTC
		
		// Si l'heure de la derniere mesure est superieure a l'heure actuelle -----> la mesure a été prise  (J-1) (UTC)
		if(( enteteArch.m_horo.getHeure()*60+enteteArch.m_horo.getMin()) > (now->tm_hour*60+now->tm_min) )
		{
			now->tm_mday = now->tm_mday-1;
		}

		now->tm_hour= enteteArch.m_horo.getHeure(); //On est pas dans "Now" mais dans l'horodatage du SMS en UTC
		now->tm_min = enteteArch.m_horo.getMin();
		now->tm_sec = 0;
		now->tm_isdst = -1;
		timeT= mktime( now ) - enteteArch.m_horo.getBias()*60 - (m_mapMesures.size()-1)*enteteArch.m_periodArchiv*60;//LOCAL de la première mesure

		for(size_t i=0; i != m_mapMesures.size(); ++i)
		{
			std::map<std::string, double>::iterator it;
			it = m_mapMesures[i].begin();	
			if( it == m_mapMesures[i].end() )
			{
				throw ErrorUnsupported("Mesure fixe::unsolicitedSend. Erreur No Data to Send" );
			}

			while(it!=m_mapMesures[i].end())
			{
				memset(&sRecord,0,sizeof(sRecord));
			
				strcpy((PSZ)sRecord.aucBlocAddress,ADR_HISTO_H);				
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), (*it).first.c_str());			
				sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);

				if((*it).first == CONDUC)
				{
					sRecord.usObjectType = DEVIO_DATA_USHORT;
					sRecord.sValue.us= static_cast< unsigned short >((*it).second);
				}
				else
				{
					sRecord.usObjectType = DEVIO_DATA_DOUBLE;
					sRecord.sValue.d = static_cast< double >((*it).second);
				}

				DevIOSetHistoricalRecord(historicalHandle,sRecord);

				if( Interface::global().histoLastValue() && i == m_mapMesures.size()-1 )
				{
					Data data;
					data.address = (*it).first.c_str();
					data.usType = sRecord.usObjectType;
					data.time = sRecord.sTime.ulTimeT;
					data.val = sRecord.sValue;
					Interface::global().AddOrUpdateToHistoMap(numSite, data);
				}
				++it;
			}
				
			timeT+=enteteArch.m_periodArchiv*60;
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}

	}
	else
		throw ErrorHisto("archivFixeMesure::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

}}
// Entete Kapta
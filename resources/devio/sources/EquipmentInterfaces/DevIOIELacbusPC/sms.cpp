#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "stdafx.h"
#include <windows.h>
#include <time.h>
#include <sstream>
#include <boost/lexical_cast.hpp>
#include "Interface.h"


namespace DevIO { namespace LacbusPCIE {

/*static bool findIdInMap(const InfosId &id)
{
	return true;
}*/
//* Entete v0
enTeteSms::enTeteSms(unsigned short version)
	:m_version(version)
{
}
void enTeteSms::decodePdu( PduIterator &pdu )
{
	try
	{
		//0 à 15
		pdu.get( m_constructeur, 4);
		//de 0 à 255
		pdu.get( m_numSms, 8);
		//de 1 à 1000
		pdu.get( m_numSite, 12);
		//de 0 à 15
		pdu.get( m_typeMsg, 4);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSms::decodePdu. Error End Pdu" );
	}
}


void enTeteSms::getNomContruct(unsigned short num, std::string &nom )
{
	switch(num)
	{
	case 0:
		nom="SOFREL";
		break;
	case 1:
		nom="PERAX";
		break;
	case 2:
		nom = "KAPTA";
		break;
	default:
		nom="UNKNOWN";
		break;
	}
}

void enTeteSms::getNomTypeMsg(unsigned short num, std::string &nom )
{
	switch(num)
	{
	case 0:
		nom="Current State";
		break;
	case 1:
		nom=" Measure, Counter or Counter/Flow Archive";
		break;
	case 2:
		nom="Balance Archive";
		break;
	case 3:
		nom="PC Configuration";
		break;
	default:
		nom="UNKNOWN";
		break;
	}
}

void enTeteSms::trace( )
{
	std::ostringstream oss;
	std::string nom, typeMsg;
	getNomContruct(m_constructeur, nom);
	getNomTypeMsg(m_typeMsg, typeMsg);
	oss << "\nConstructor: " << m_constructeur << " ---> " << nom << "\t"
		<< "SMS Number: " << m_numSms <<" \t"
		<< "SITE Number: " << m_numSite <<" \t"
		<< "SMS Type: " << m_typeMsg << " ---> " << typeMsg <<" \t";

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n SMS HEADER:: \n%s")%oss.str();
}
// Entete v0

//* Entete v1
enTeteSmsV1::enTeteSmsV1(unsigned short version)
:enTeteSms(version)
{
}
void enTeteSmsV1::decodePduDebut( PduIterator &pdu )
{
	try
	{
		//0 à 15
		pdu.get( m_tailleEnTete, 6);
		//0:SOFREL 1:PERAX
		pdu.get( m_constructeur, 4);
		//0 à 255
		pdu.get( m_numSms, 8);
		//1 à 65535
		pdu.get( m_numSite, 16);
		//0 à 15
		//0:Etat courant 1:Archive (mesure ou compteur)
		pdu.get( m_typeMsg, 4);

	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSmsV1::decodePdu. Error End Pdu" );
	}
}

void enTeteSmsV1::decodePdu( PduIterator &pdu )
{
	try
	{
		decodePduDebut(pdu);
		pdu.decal(6);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSmsV1::decodePdu. Error End Pdu" );
	}
}

// Entete v1

//* Entete v2
enTeteSmsV2::enTeteSmsV2(unsigned short version)
	:enTeteSmsV1(version)
{
}
void enTeteSmsV2::decodePdu( PduIterator &pdu )
{
	try
	{
		enTeteSmsV1::decodePduDebut(pdu);

		if(m_constructeur != KAPTA)
		{
			pdu.get( m_vProduit, 7);
			//0 à 999
			pdu.get( m_typeProduit, 10);
			//1 à 99999
			pdu.get( m_numOrdre, 17);
			//0 à 7
			pdu.get( m_typePile, 3);
			//cadrage de 1bit
			pdu.decal(1);
		}
		else
		{
			pdu.decal(6);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSmsV2::decodePdu. Error End Pdu" );
	}
}

void enTeteSmsV2::trace( )
{
	std::ostringstream oss;
	std::string nom, typeMsg;
	getNomContruct(m_constructeur, nom);
	getNomTypeMsg(m_typeMsg, typeMsg);

	oss << "\nConstructor: " << m_constructeur << " ---> " << nom << "\t"
		<< "SMS Number: " << m_numSms <<" \t"
		<< "SITE Number: " << m_numSite <<" \t"
		<< "SMS Type: " << m_typeMsg << " ---> " << typeMsg <<" \t"
		<< "\nProduct Version: " << m_vProduit <<" \t"
		<< "Product Type: " << m_typeProduit <<" \t"
		<< "Order Number: " << m_numOrdre <<" \t"
		<< "Stack Type: " << m_typePile <<" \t";

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n SMS HEADER :: %s") %oss.str();
}
// Entete v2

//* horodatage
void horodat::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t typeMsg)
{
	setBias();
	//1 à 31
	pdu.get( m_jour, 5);
	
	if( m_jour<1 || m_jour>32)
		throw ErrorType("horodat::decodePdu. Day Value Error %i ") %m_jour;
	//1 à 12
	pdu.get( m_mois, 4);
	
	if( m_mois<1 || m_mois>12)
		throw ErrorType("horodat::decodePdu. Month Value Error %i ") %m_mois;
	//0 à 99
	pdu.get( m_annee, 7);

	if( m_annee > 99)
		throw ErrorType("horodat::decodePdu. Year Value Error %i ") %m_annee;
	//0 à 23
	pdu.get( m_heure, 5);
	if( m_heure > 23)
		throw ErrorType("horodat::decodePdu. Hour Value Error %i ") %m_heure;
	//0 à 59
	pdu.get( m_min, 6);
	if( m_min > 59)
		throw ErrorType("horodat::decodePdu. Minute Value Error %i ") %m_min;

	if( constructeur == SOFREL && typeMsg == MSG_ETAT_COURANT)
		pdu.decal(5);
}

std::string horodat::trace()
{
	std::ostringstream horo;
	horo<< std::setw(2)<<std::setfill('0')<<m_heure<<":"<< std::setw(2)<<std::setfill('0')<<m_min<<" "<< std::setw(2)<<std::setfill('0')<<m_jour<<"/" << std::setw(2)<<std::setfill('0') <<m_mois<<"/"<< std::setw(4)<<std::setfill('0')<<m_annee+2000;
	return horo.str();
}

unsigned long horodat::getUlTime() const
{
	struct tm sTime;

	memset( &sTime, 0, sizeof( sTime ));

	sTime.tm_year = (m_annee+2000)-1900;
	sTime.tm_mon = m_mois-1;
	sTime.tm_mday = m_jour;
	sTime.tm_hour = m_heure;
	sTime.tm_min = m_min;
	sTime.tm_isdst = -1;

	return mktime( &sTime );
}
// horodatage

//* Data
//*Etats courants
void etatsCourants::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{
	try
	{
		m_horo.decodePdu(pdu, constructeur, MSG_ETAT_COURANT );

		InfoEtatCourant infos;
		while( ! pdu.endOfPdu() )
		{
			//SOFREL:0 à 1000 PERAX:1 à 1000
			pdu.get(infos.numInfo, 10);
			pdu.get(infos.format, 3);
			switch( infos.format )
			{
			case 0:
				infos.nbBit=1;
				break;
			case 1:
				infos.nbBit=8;
				break;
			case 2:
				infos.nbBit=10;
				break;
			case 3:
				infos.nbBit=12;
				break;
			case 4:
				infos.nbBit=16;
				break;
			case 5:
			case 6://6:SOFREL V2(lacbus) float.
				infos.nbBit=32;
				break;
			default:
				throw ErrorType("EtatsCourants::decodePdu. Format Error %i of Information Number: %i ") %infos.format %infos.numInfo;
				break;
			}
			//SOFREL V2
			if( infos.format == 6 )
			{
				if( constructeur != SOFREL || version != 2 )
					throw ErrorType("EtatsCourants::decodePdu. Format Error %i of Information Number: %i of Constructor: %i") %infos.format %infos.numInfo %constructeur;

				float val;
				pdu.get(val, infos.nbBit);
				infos.val=*reinterpret_cast<unsigned long *>( &val );
			}
			else
				pdu.get(infos.val, infos.nbBit);

			m_vecInfo.push_back(infos);
		}
	}
	catch( ErrorEndOfPdu )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n EtatsCourants::decodePdu. Fin Pdu.");//Cadrage ou manque infos
	}
}

void etatsCourants::trace( const unsigned short constructeur )
{
	time_t timeT = m_horo.getUlTime();
	struct tm timeinfo;
	std::ostringstream oss, oss1;

	oss1 << m_horo.trace() << "\t "
		 << "Number of Informations:" <<  m_vecInfo.size();

	if( !localtime_s( &timeinfo,&timeT ))
	{
		for(int i=0; i!=m_vecInfo.size(); ++i)
		{
			oss << "\nInformation Number :" << std::setw(4) << m_vecInfo[i].numInfo << " \t";
			oss <<  m_horo.trace() << "\t ";
			oss << "Format :" << m_vecInfo[i].format << " \t";

			if(m_vecInfo[i].format == 6)
			{
				oss << "Value :"<< std::setprecision(15) << m_vecInfo[i].val;
			}
			else
			{
				oss << "Value :"<< m_vecInfo[i].val;			
			}
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nSMS DATA (Current State) : \n%s\n%s")%oss1.str() %oss.str();
}

void etatsCourants::unsolicitedSend(unsigned short numSite)//EnTeteSmsPtr &tutu)
{
	PDEVIO_SRV_READ pSrvRead;

	try
	{
		unsigned short usLen = sizeof(DEVIO_SRV_READ) + (m_vecInfo.size()-1) * sizeof(DEVIO_SRV_OBJECT);
		pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
		memset(pSrvRead,0,usLen);
		pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),AD_BLOC_REALTIME);
		pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
		pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

		unsigned long timeT=m_horo.getUlTime();
		std::ostringstream oss;

		for(int i=0; i!=m_vecInfo.size(); ++i)
		{
			oss.str("");

			if( m_vecInfo[i].format == 0 )
			{
				oss<<AD_DI;
				pSrvRead->sObject[i].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[i].sValue.b = m_vecInfo[i].val;
					
			}
			else
			{
				oss<<AD_AI;
				pSrvRead->sObject[i].usType = DEVIO_DATA_DOUBLE;
				if( m_vecInfo[i].format != 6 )
					pSrvRead->sObject[i].sValue.d = m_vecInfo[i].val;
				else
					pSrvRead->sObject[i].sValue.d = *reinterpret_cast<float *>( &m_vecInfo[i].val );
			}

			oss<<m_vecInfo[i].numInfo;

			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), oss.str().c_str());
			pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[i].sTime.ulTimeT = timeT;
			pSrvRead->sObject[i].usState = DEVIO_OK;
		}

		pSrvRead->usNumberOfData = m_vecInfo.size();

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
		DevIOMemFree((PCHAR)pSrvRead);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("EtatsCourants::unsolicitedSend. Erreur fin Pdu" );
	}
}

//Etats courants

//*Archive
void EnteteArch::decodePdu( PduIterator &pdu, const size_t constructeur )
{
	try
	{
		m_horo.decodePdu( pdu, constructeur, MSG_ARCHIV );
		//0 à 1000
		pdu.get(m_numInfo, 10);
		
		//SOFREL période arch 1 à 99
		//PERAX : INCRÉMENTAL (COMPTEURS) : periode arch : 2 à 99.
		//		: INCRÉMENTAL (CHANGEMENTS D'ÉTATS) Bit de poid fort : 0:tous les états sont mémorisés 1:seuls les états identiques à l'état inital sont mémorisés
		//										    Bit de poid faible : Etat initial.
		pdu.get(m_periodArchiv, 8);

		//1 à 255
		pdu.get(m_nbEchantillon, 8);
		//0:incremental(compteur) 1:fixe(mesure) V1 V2
		//2:incrémental compteur/débit 3:incrémental débit V2
		//PERAX 2:incrémental réinitialisé
		pdu.get(m_typeArchiv, 3);
		if( constructeur == KAPTA)
		{
			pdu.decal(2);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("HeadrerArchiv::decodePdu. Error End Pdu" );
	}
}

void EnteteArch::trace( const unsigned short constructeur )
{
	std::string typeArch;
	switch( m_typeArchiv )
	{
	case 0:
		typeArch="Incremental Counter";		
		break;
	case 1:
		typeArch="Fixed Measure";
		break;
	case 2:
		typeArch="Incremental Flow/Counter";
		break;
	case 3:
		typeArch="";
		break;
	default:
		typeArch="Unknown";
		break;
	}
}

void archivage::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{
	m_enteteArch.decodePdu( pdu, constructeur );

	switch( m_enteteArch.m_typeArchiv )
	{
	case ARCHIV_INCREMENT:
		m_data = TypeArchivagePtr( new archivIncrementCpt );
		break;
	case ARCHIV_FIXE:
			m_data = TypeArchivagePtr( new archivFixeMesure );
		break;
	//case ARCHIV_INCRE_REINIT valeur : 2 PERAX
	case ARCHIV_INCRE_CPT_DEBIT:
	case ARCHIV_INCREMENT_DEBIT:
		if( constructeur == SOFREL && (m_enteteArch.m_typeArchiv == ARCHIV_INCRE_CPT_DEBIT || m_enteteArch.m_typeArchiv == ARCHIV_INCREMENT_DEBIT) && version == 2 )
		{
			m_data = TypeArchivagePtr( new archivIncrementCmpDebit);
			break;
		}
		//break;
	default:
		throw ErrorType("Archive::decodePdu. Archive Type Error : %i of Constructor: %i") %m_enteteArch.m_typeArchiv %constructeur;
		break;
	}
	m_data->decodePdu( pdu, constructeur, m_enteteArch.m_nbEchantillon );
	

}

void archivage::trace( const unsigned short constructeur )
{
	m_enteteArch.trace( constructeur );
	if(m_data.get())
		m_data->trace(m_enteteArch);
}

void archivage::unsolicitedSend(unsigned short numSite)
{
	m_data->unsolicitedSend( numSite, m_enteteArch);
}

//*Archive incrémental (compteur)
void archivIncrementCpt::decodePdu( PduIterator &pdu, const size_t constructeur, const unsigned short nbInfos )
{
	try
	{
		pdu.get( m_valInit, 32);
		
		if( constructeur == SOFREL )
			pdu.decal( 2 );
		
		infoIncrementCpt info;

		for(int i = 0; i != nbInfos-1; ++i)//nb info - une val init
		{
			pdu.get( info.m_tailleIncrement, 2 );
			switch( info.m_tailleIncrement )
			{
			case 0:
				info.m_nbBit=0;
				break;
			case 1:
				info.m_nbBit=6;
				break;
			case 2:
				info.m_nbBit=14;
				break;
			case 3:
				info.m_nbBit=22;
				break;
			default:
				throw ErrorType("Counter Increment Archive::decodePdu. Format Error %i ") %info.m_tailleIncrement;
				break;
			}
			pdu.get( info.m_increment, info.m_nbBit );

			m_vecInfo.push_back( info );
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("Counter Increment Archive::decodePdu. Error End Pdu" );
	}
}

void archivIncrementCpt::trace(const EnteteArch &enteteArch)
{
	time_t timeT = enteteArch.m_horo.getUlTime();
	unsigned long val = m_valInit;
	struct tm timeinfo;
	std::ostringstream oss, oss1;
	if( !localtime_s( &timeinfo,&timeT ))
	{
		oss1<<"\n Information Number: "<< enteteArch.m_numInfo << "Period: " <<enteteArch.m_periodArchiv
			<< "\ndate :" << std::setw(2) << std::setfill( '0' ) << timeinfo.tm_hour << ":" <<std::setw(2) << std::setfill( '0' ) <<  timeinfo.tm_min << ":00 "<< std::setw(2) << std::setfill( '0' ) << timeinfo.tm_mday  << "/" << std::setw(2) << std::setfill( '0' ) << (timeinfo.tm_mon+1) << "/"<< std::setw(4) << std::setfill( '0' ) << (timeinfo.tm_year+1900) << " \t"
			<< "First Counter Value :" << m_valInit << " \t"
			<< "Number of Record :" << enteteArch.m_nbEchantillon << " \t";
	}

	for(int i=0; i != m_vecInfo.size(); ++i)
	{
		timeT+=enteteArch.m_periodArchiv*60;

		if( !localtime_s( &timeinfo,&timeT ))
		{
			val   += m_vecInfo[i].m_increment;
			oss << "\nSample :" << i << " \t"
				<< "date :" << std::setw(2) << std::setfill( '0' ) << timeinfo.tm_hour << ":" <<std::setw(2) << std::setfill( '0' ) <<  timeinfo.tm_min << ":00 "<< std::setw(2) << std::setfill( '0' ) << timeinfo.tm_mday  << "/" << std::setw(2) << std::setfill( '0' ) << (timeinfo.tm_mon+1) << "/"<< std::setw(4) << std::setfill( '0' ) << (timeinfo.tm_year+1900) << " \t"
				<< "Format :" << m_vecInfo[i].m_tailleIncrement << " \t\t"
				<< "Increment :" << m_vecInfo[i].m_increment << " \t\t"
				<< "Counter Value :" << std::setprecision(15) << (double)val  << " \t";	
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "SMS DATA (Counter Archive) : \n%s\n%s" )%oss1.str() %oss.str();
}

void archivIncrementCpt::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, AD_HISTO_DEVICE);
	strcpy((PSZ)histoRecord.aucBlocAddress, Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		unsigned long timeT;
		timeT=enteteArch.m_horo.getUlTime();

		//Adr info
		oss.str("");
		oss<<AD_AI<<enteteArch.m_numInfo;

		memset(&sRecord,0,sizeof(sRecord));
		//val init
		strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);				
		sRecord.usState = DEVIO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		sRecord.sValue.d = m_valInit;
		sRecord.sTime.ulTimeT = timeT;

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		unsigned long val = m_valInit;
		
		for(int i=0; i != m_vecInfo.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));

			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);		
			sRecord.sTime.ulTimeT = timeT+=(enteteArch.m_periodArchiv*60);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usState = DEVIO_OK;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = val + m_vecInfo[i].m_increment;

			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( enteteArch.m_typeArchiv != ARCHIV_INCRE_REINIT ) //ARCHIV_INCRE_REINIT (2)->perax
				val=sRecord.sValue.d;
			else if( m_valInit == 0 ) //SMS perax reinitialisé
				val=0;
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

	}
	else
		throw ErrorHisto("ArchivIncrementCpt::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archive Fixe Mesure
void archivFixeMesure::decodePdu( PduIterator &pdu, const size_t constructeur, const unsigned short nbInfos )
{
	try
	{
		pdu.get( m_tailleEchantillon, 8 );

		if( m_tailleEchantillon > 3 )
		{	//Error
			throw ErrorType("Measurement Fix Archive::decodePdu. Format Error %i ") %m_tailleEchantillon;
		}
		else
		{
	static int taillesEnBits[] = { 8, 10, 12, 16 };
			unsigned short info;

			for(int i=0; i != nbInfos; ++i)
			{
				pdu.get( info, taillesEnBits[m_tailleEchantillon] );
				m_vecInfo.push_back( info );
			}
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("Measurement Fix Archive::decodePdu. Error End Pdu" );
	}
}

void archivFixeMesure::trace(const EnteteArch &enteteArch)
{
	time_t timeT = enteteArch.m_horo.getUlTime();
	struct tm timeinfo;
	std::ostringstream oss, oss1;

	oss1 <<"\nInformation Number: "<< enteteArch.m_numInfo << " \t"
		 << "Period: " <<enteteArch.m_periodArchiv
		 << "\nNumber of Record: "	<< enteteArch.m_nbEchantillon << " \t"
		 << "Sample Format: "		<< m_tailleEchantillon << " \t";

	for(int i=0; i != m_vecInfo.size(); ++i)
	{
		if( !localtime_s( &timeinfo,&timeT ))
		{
			oss << "\nSample: " << i << " \t"
				<< "date: " << std::setw(2) << std::setfill( '0' ) << timeinfo.tm_hour << ":" <<std::setw(2) << std::setfill( '0' ) <<  timeinfo.tm_min << ":00 "<< std::setw(2) << std::setfill( '0' ) << timeinfo.tm_mday  << "/" << std::setw(2) << std::setfill( '0' ) << (timeinfo.tm_mon+1) << "/"<< std::setw(4) << std::setfill( '0' ) << (timeinfo.tm_year+1900) << " \t"
				<< "Information Number: " << enteteArch.m_numInfo << " \t"
				<< "Value: " << std::setprecision(15) << m_vecInfo[i] << " \t";
			timeT+=enteteArch.m_periodArchiv*60;
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "SMS DATA (Archive Fix Mesure):: \n%s\n%s" )%oss1.str() %oss.str();
}

void archivFixeMesure::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, AD_HISTO_DEVICE);
	strcpy((PSZ)histoRecord.aucBlocAddress, Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		unsigned long timeT;
		timeT=enteteArch.m_horo.getUlTime();

		//Adr info
		oss.str("");
		oss<<AD_AI<<enteteArch.m_numInfo;

		for(int i=0; i != m_vecInfo.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);				
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());			
			sRecord.sTime.ulTimeT = timeT;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_vecInfo[i];	

			DevIOSetHistoricalRecord(historicalHandle,sRecord);
			
			timeT+=enteteArch.m_periodArchiv*60;
		}
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
	}
	else
		throw ErrorHisto("ArchivFixeMesure::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archive incrémental compteur/débit et incrémental débit
void archivIncrementCmpDebit::decodePdu( PduIterator &pdu, const size_t constructeur, const unsigned short nbInfos )
{
unsigned short taille, tailleIncre;

	try
	{
		//1 à 1000
		pdu.get(m_numInfoDebit, 10);
		pdu.get(m_coefCalcul, 32);	
		pdu.get(m_valInitCpt, 32);
		pdu.get(tailleIncre, 2);

		switch( tailleIncre )
		{
		case 0:
			taille=0;
			break;
		case 1:
			taille=6;
			break;
		case 2:
			taille=14;
			break;
		case 3:
			taille=22;
			break;
		default:
			throw ErrorType("ArchivIncrementCmpDebit::decodePdu. Error. Initial Increment Format : %i ") %tailleIncre;
			break;
		}
		
		pdu.get(m_incrementInit, taille);

		unsigned long info;

		for(int i=0; i != nbInfos-1; ++i)
		{
			pdu.get( tailleIncre, 2 );
			switch( tailleIncre )
			{
			case 0:
				taille=0;
				break;
			case 1:
				taille=6;
				break;
			case 2:
				taille=14;
				break;
			case 3:
				taille=22;
				break;
			default:
				throw ErrorType("ArchivIncrementCmpDebit::decodePdu. Error. Increment Format : %i ") %tailleIncre;
				break;
			}
			pdu.get( info, taille );

			m_vecInfo.push_back( info );
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivIncrementCmpDebit::decodePdu. Error End Pdu" );
	}
}

void archivIncrementCmpDebit::trace(const EnteteArch &enteteArch)
{
	time_t timeT=enteteArch.m_horo.getUlTime();
	struct tm timeinfo;
	std::ostringstream oss, oss1;

	if( !localtime_s( &timeinfo,&timeT ))
	{
		oss1<<"\nInformation Number: "<< enteteArch.m_numInfo << " \t"
			<< "Period: " <<enteteArch.m_periodArchiv
			<< "\ndate: " << std::setw(2) << std::setfill( '0' ) << timeinfo.tm_hour << ":" <<std::setw(2) << std::setfill( '0' ) <<  timeinfo.tm_min << ":00 "<< std::setw(2) << std::setfill( '0' ) << timeinfo.tm_mday  << "/" << std::setw(2) << std::setfill( '0' ) << (timeinfo.tm_mon+1) << "/"<< std::setw(4) << std::setfill( '0' ) << (timeinfo.tm_year+1900) << " \t"
			<< "Flow Information Number: "  << m_numInfoDebit << " \t"
			<< "Rate Calculation Coefficient: " << m_coefCalcul << " \t"
			<< "First Incrrement Value: " << std::setprecision(15) << m_incrementInit <<" \t"
			<< "First Counter Value: " << std::setprecision(15) << m_valInitCpt << " \t";
	}

	unsigned long val = m_valInitCpt;
	
	for(int i=0; i!=m_vecInfo.size(); ++i)
	{
		timeT += enteteArch.m_periodArchiv*60;
		val += m_vecInfo[i];

		if( !localtime_s( &timeinfo,&timeT ))
		{
			oss << "\nSample: " << i << " \t"
				<< "date: " << std::setw(2) << std::setfill( '0' ) << timeinfo.tm_hour << ":" <<std::setw(2) << std::setfill( '0' ) <<  timeinfo.tm_min << ":00 "<< std::setw(2) << std::setfill( '0' ) << timeinfo.tm_mday  << "/" << std::setw(2) << std::setfill( '0' ) << (timeinfo.tm_mon+1) << "/"<< std::setw(4) << std::setfill( '0' ) << (timeinfo.tm_year+1900) << " \t"
				<< "Increment: " << m_vecInfo[i] << " \t\t"
				<< "Flow Value: "<< std::setprecision(15) << ((double)m_vecInfo[i]*(double)m_coefCalcul)  << " \t\t"
				<< "Counter Value: " << std::setprecision(15) << (double)val  << " \t";
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DATA SMS (Counter&Flow Archive):: %s\n%s") %oss1.str() %oss.str() ;}

void archivIncrementCmpDebit::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch )
{
/*
#define ARCHIV_INCRE_CPT_DEBIT 2
#define ARCHIV_INCREMENT_DEBIT 3

/!\ pour le sms archivage incrémental débit, les champs "numéro d'info" de l'entête et "valeur init compteur" de l'échantillon 1 sont à 0 !!!
*/
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, AD_HISTO_DEVICE);
	strcpy((PSZ)histoRecord.aucBlocAddress, Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		unsigned long timeT;
		timeT=enteteArch.m_horo.getUlTime();

		//Infos Débit
		{
			oss.str("");
			oss<<AD_AI<<m_numInfoDebit;

			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);		
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.sTime.ulTimeT = timeT;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_incrementInit*m_coefCalcul;
			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			
			for(int i=0; i != m_vecInfo.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);		
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;								
				sRecord.sTime.ulTimeT = timeT += enteteArch.m_periodArchiv*60;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sValue.d = m_vecInfo[i]*m_coefCalcul;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);

			}
		}

		//Infos compteur
		timeT=enteteArch.m_horo.getUlTime();
		if( enteteArch.m_typeArchiv == ARCHIV_INCRE_CPT_DEBIT )
		{		
			oss.str("");
			oss<<AD_AI<<enteteArch.m_numInfo;

			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);		
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.sTime.ulTimeT = timeT;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_valInitCpt;
			DevIOSetHistoricalRecord(historicalHandle,sRecord);


			unsigned long val = m_valInitCpt;

			for(int i=0; i != m_vecInfo.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc()? AD_BLOC_HISTO:AD_BLOC_REALTIME);	
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.sTime.ulTimeT = timeT+=(enteteArch.m_periodArchiv*60);				
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usState = DEVIO_OK;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sValue.d = m_vecInfo[i] + val;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);

				val = sRecord.sValue.d;
			}
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
	}
	else
		throw ErrorHisto("ArchivIncrementCmpDebit::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}


//*Archive bilans
void EnteteArchBilan::decodePdu( PduIterator &pdu )
{
	try
	{
		//1 à 31
		pdu.get(m_nbBlocs, 5);
		//1 à 63
		pdu.get(m_tailleEntete, 6);
		//1 à 31
		pdu.get(m_jour, 5);
		//1 à 12
		pdu.get(m_mois, 4);
		//1 à 99
		pdu.get(m_annee, 7);
		//0 à 7
		pdu.get(m_nbInfoDiag, 3);

		InfoBilan infos;
		unsigned short taille;
		unsigned short nbrBit=0;
		for(int i=0; i!=m_nbInfoDiag; ++i)
		{
			pdu.get(infos.m_numInfo, 7);
			nbrBit+=7;
			pdu.get(infos.m_format, 2);
			nbrBit+=2;
			switch( infos.m_format )
			{
			case 0:
				taille = 8;
				break;
			case 1:
				taille = 16;
				break;
			default:
				throw ErrorType("Archive Balance Header::decodePdu. Error. Format:  %i\t Info Number : %i") %infos.m_format %(i+1);
				break;
			}
			nbrBit+=taille;
			pdu.get(infos.m_val, taille);
		
			m_vecInfoDiag.push_back(infos);
		}
		//cadrage éventuel: octet plein
		//Nombre de bits totals - nb bits jusqu'aux infos
		if( (m_tailleEntete*8-30)-nbrBit )
			pdu.decal((m_tailleEntete*8-30)-nbrBit);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("Archive Balance Header::decodePdu. Error End Pdu" );
	}
}

void archivageBilans::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{

	m_enteteArchBilan.decodePdu( pdu );

	try
	{
		//pour chaque bloc
		//BlocArchBilan bloc;
		for(int i=0; i != m_enteteArchBilan.m_nbBlocs; ++i )
		{
			BlocArchBilan bloc;
			bloc.m_horo.decodePdu( pdu, SOFREL, MSG_ARCHIV_BILAN);
			
			//1 à 31
			pdu.get(bloc.m_nbInfos, 5);

			//chaque info du bloc
			InfoBilan info;
			for(int u=0; u != bloc.m_nbInfos; ++u)
			{
				//1 à 127
				pdu.get(info.m_numInfo, 7);
				pdu.get(info.m_format, 2);
				if( info.m_format == 0 )
				{
					pdu.get(info.m_val, 32);
				}
				else if( info.m_format == 1 )
				{
					float val;
					pdu.get(val, 32);
					info.m_val = *reinterpret_cast<unsigned long*>(&val);
				}
				else
					throw ErrorType("Archive Balance::decodePdu. Error. format %i") %info.m_format;

				bloc.m_vecInfoBloc.push_back(info);
			}
			m_blocArchBilan.push_back(bloc);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("Archive Balance::decodePdu. Error End Pdu" );
	}
}

void archivageBilans::trace( const unsigned short constructeur )
{
	std::ostringstream oss, oss1;
	oss1 << "00::00 " << std::setw(2) << std::setfill( '0' ) << m_enteteArchBilan.m_jour
		 << "/" << std::setw(2) << std::setfill( '0' ) << m_enteteArchBilan.m_mois
		 << "/" << std::setw(2) << std::setfill( '0' ) << (m_enteteArchBilan.m_annee+2000) << "\t "
		 << "Number of blocks: " << m_enteteArchBilan.m_nbBlocs << "\t "
		 << "Number of informations: " << m_enteteArchBilan.m_nbInfoDiag << "\t ";
	//info diag
	for(int i=0; i!=m_enteteArchBilan.m_vecInfoDiag.size(); ++i)
	{
		oss1 << "\n Information Number: " << m_enteteArchBilan.m_vecInfoDiag[i].m_numInfo << "\t "
			 << "Format: " << m_enteteArchBilan.m_vecInfoDiag[i].m_format << "\t "
			 << "Value: " << m_enteteArchBilan.m_vecInfoDiag[i].m_val << "\t ";	
		}
	//bloc
	for(int i=0; i!=m_blocArchBilan.size(); ++i)
	{
		oss	 << "\n Block Number:"  << (i+1) <<  "\t "
			 << m_blocArchBilan[i].m_horo.trace() <<  "\t "
			 << "Number of Informations:"  << m_blocArchBilan[i].m_vecInfoBloc.size();
		//DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Number of Informations: %i") %m_blocArchBilan[i].m_vecInfoBloc.size();
		for(int u=0; u!=m_blocArchBilan[i].m_vecInfoBloc.size(); ++u)
		{
			oss << "\n Information Number: " << m_blocArchBilan[i].m_vecInfoBloc[u].m_numInfo << "\t "
				<< "Format: " << m_blocArchBilan[i].m_vecInfoBloc[u].m_format << "\t "
				<< "Value: " << std::setprecision(15) << (double)m_blocArchBilan[i].m_vecInfoBloc[u].m_val << "\t ";	
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n SMS DATA (Report):: %s\n%s") %oss1.str()%oss.str();
}

void archivageBilans::unsolicitedSend(unsigned short numSite )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, AD_HISTO_DEVICE);
	strcpy((PSZ)histoRecord.aucBlocAddress, Interface::global().ihdc() ? AD_BLOC_HISTO : AD_BLOC_REALTIME );
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		struct tm sTime;
		memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_year = (m_enteteArchBilan.m_annee+2000)-1900;
		sTime.tm_mon = m_enteteArchBilan.m_mois-1;
		sTime.tm_mday = m_enteteArchBilan.m_jour;
		sTime.tm_hour = 0;
		sTime.tm_min = 0;
		sTime.tm_isdst = -1;
		unsigned long timeT=mktime( &sTime );
		//Infos Diag
		for(int i=0; i!=m_enteteArchBilan.m_vecInfoDiag.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));	
			oss.str("");
			oss<<AD_AI<<m_enteteArchBilan.m_vecInfoDiag[i].m_numInfo;
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());			
			sRecord.sTime.ulTimeT = timeT;
			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc() ? AD_BLOC_HISTO : AD_BLOC_REALTIME);				
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_enteteArchBilan.m_vecInfoDiag[i].m_val;

			DevIOSetHistoricalRecord(historicalHandle,sRecord);	
		}	
		std::string adrInfo;
		//Blocs de données
		for(int i=0; i!=m_blocArchBilan.size(); ++i)
		{
			timeT=m_blocArchBilan[i].m_horo.getUlTime();
			//infos
			for(int u=0; u!=m_blocArchBilan[i].m_vecInfoBloc.size(); ++u)
			{
				memset(&sRecord,0,sizeof(sRecord));
				sRecord.sTime.ulTimeT = timeT;
				strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().ihdc() ? AD_BLOC_HISTO : AD_BLOC_REALTIME);	

				if( m_blocArchBilan[i].m_vecInfoBloc[u].m_format == 0 )
					sRecord.sValue.d=m_blocArchBilan[i].m_vecInfoBloc[u].m_val;
				else//1
					sRecord.sValue.d=*reinterpret_cast<float*>(&m_blocArchBilan[i].m_vecInfoBloc[u].m_val);

				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				oss.str("");
				oss<<AD_AI<<m_blocArchBilan[i].m_vecInfoBloc[u].m_numInfo;
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);		
			}	
		}
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
	}
	else
		throw ErrorHisto("ArchivageBilans::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

void sms::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get( m_version, 4);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n SMS Version : %i") %m_version;

		switch(m_version)
		{
		case 0:
			m_enTete = EnTeteSmsPtr( new enTeteSms(m_version) );
			break;
		case 1:
			m_enTete = EnTeteSmsPtr( new enTeteSmsV1(m_version) );
			break;
		case 2:
			m_enTete = EnTeteSmsPtr( new enTeteSmsV2(m_version) );
			break;
		case 3:
			m_enTete = EnTeteSmsPtr( new enTeteSmsV1(m_version) );
			break;

		default:
			throw ErrorType("SMS::decodePdu. SMS Version Error : %i ") %m_version;
			break;
		}
		
		m_enTete->decodePdu( pdu );
		
		//vérif du type de constructeur
		if( m_enTete->getConstructeur() != SOFREL)
			throw ErrorType("SMS::decodePdu. Error Constructor Number : %i ") %m_enTete->getConstructeur();

		switch( m_enTete->getTypeMsg() )
		{
		case MSG_ETAT_COURANT:
				m_data = MsgDataPtr( new etatsCourants );
			break;
		case MSG_ARCHIV:
			m_data = MsgDataPtr( new archivage );
			break;
		case MSG_ARCHIV_BILAN:
			if( m_version != 2 )
				throw ErrorType("SMS::decodePdu. Error. SMS Version : %i\t SMS type : Archive Balance ") %m_version;
			m_data = MsgDataPtr( new archivageBilans );
			break;
		default:
			throw ErrorType("SMS::decodePdu. Error. SMS type : %i ") %m_enTete->getTypeMsg();
			break;
		}

		m_data->decodePdu( pdu, m_enTete->getConstructeur(), m_version );
	}
	catch( ... )
	{
		throw;
	}
	
}

void sms::unsolicitedSend( void )
{
	try
	{	
		if(m_enTete.get())
			m_enTete->trace();
		if(m_data.get())
			m_data->trace(m_enTete->getConstructeur());

 		m_data->unsolicitedSend( m_enTete->getNumSite());
	}
	catch( ... )
	{
		throw;
	}
}

sms::~sms()
{
}

}}
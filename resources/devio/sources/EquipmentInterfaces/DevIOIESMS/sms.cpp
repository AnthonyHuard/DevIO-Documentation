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


void unsolicitedSendHistLastValue(unsigned short numSite, std::string callAdr)
{
	PDEVIO_SRV_READ pSrvRead;

	try
	{
		std::vector<Data> vData;

		if( Interface::global().getDataFromHistoMap(numSite,vData) )
		{

			unsigned short usLen = static_cast<unsigned short>(sizeof(DEVIO_SRV_READ) + (vData.size()-1) * sizeof(DEVIO_SRV_OBJECT));

			pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
			memset(pSrvRead,0,usLen);
			
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), callAdr.c_str());
			pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),ADR_BLOC_INFO);
			pSrvRead->usBlocTypeIO = DEVIO_INPUT;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
			pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

			for(size_t i=0; i!=vData.size(); ++i)
			{
				pSrvRead->sObject[i].usType = vData[i].usType;
				pSrvRead->sObject[i].sValue = vData[i].val;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), vData[i].address.c_str());
				pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[i].sTime.ulTimeT = static_cast<ULONG>(vData[i].time);
				pSrvRead->sObject[i].usState = DEVIO_OK;
			}

			pSrvRead->usNumberOfData = static_cast<USHORT>(vData.size());

			std::ostringstream oss;
			oss<<numSite;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), oss.str().c_str() );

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
		throw ErrorEndOfPdu("HistoAsReadData::unsolicitedSend. Erreur fin Pdu" );
	}
}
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
		throw ErrorEndOfPdu("enTeteSms::decodePdu. Erreur fin Pdu" );
	}
}

void enTeteSms::unsolicitedSendControlTable( std::string callAdr )
{
	m_nbData = 3;
	m_snpl = 0;
	if ( allocControlTable() )
	{
		commonData(callAdr);		

		sendControlTable();
	}
	else
		throw ErrorType("enTeteSms::unsolicitedSendControlTable. Erreur allocControleTable");
}

bool enTeteSms::allocControlTable( )
{
	m_allocSize = sizeof( DEVIO_SRV_READ ) + ((m_nbData - 1) * sizeof(DEVIO_SRV_OBJECT)) + m_snpl;
	if( m_unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( m_allocSize ) )
	{
		memset(m_unsolicitedData,0,sizeof(m_allocSize));
		return true;
	}
	else
		return false;
}

void enTeteSms::commonData( std::string callAdr )
{
	m_unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
	m_unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
	m_unsolicitedData->usNumberOfData = m_nbData;
	
	std::ostringstream oss; oss.str("");	
	oss << getNumSite();
	strcpy((PSZ)m_unsolicitedData->aucEquipmentAddress, oss.str().c_str());
	strcpy((PSZ)m_unsolicitedData->aucBlocAddress,"INFO");
	strcpy((PSZ)m_unsolicitedData->aucEquipmentCallAddress, callAdr.c_str() );
	m_unsolicitedData->usBlocTypeIO = DEVIO_INPUT;

	time_t ltime;
	time( &ltime );
	for (int i = 0; i < m_nbData; ++i )
	{
		m_unsolicitedData->sObject[i].usTypeIO = DEVIO_INPUT;
		m_unsolicitedData->sObject[i].sTime.ulTimeT = static_cast<ULONG>(ltime);
	}
	
	m_nData = 0;
	strcpy((PSZ)m_unsolicitedData->sObject[m_nData].aucAddress , "VERS");
	m_unsolicitedData->sObject[m_nData].usType = DEVIO_DATA_USHORT;
	m_unsolicitedData->sObject[m_nData].sValue.us = getVersion();
	++m_nData;
	
	strcpy((PSZ)m_unsolicitedData->sObject[m_nData].aucAddress , "CONST");
	m_unsolicitedData->sObject[m_nData].usType = DEVIO_DATA_USHORT;
	m_unsolicitedData->sObject[m_nData].sValue.us = getConstructeur();
	++m_nData;

	strcpy((PSZ)m_unsolicitedData->sObject[m_nData].aucAddress , "N_SMS");
	m_unsolicitedData->sObject[m_nData].usType = DEVIO_DATA_USHORT;
	m_unsolicitedData->sObject[m_nData].sValue.us = getNumSms();
	++m_nData;
}

void enTeteSms::sendControlTable()
{
	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)m_unsolicitedData,
							m_allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
		
	DevIOMemFree((PCHAR)m_unsolicitedData);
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
		nom="INCONNU";
		break;
	}
}

void enTeteSms::getNomTypeMsg(unsigned short num, std::string &nom )
{
	switch(num)
	{
	case 0:
		nom="Etat Courant";
		break;
	case 1:
		nom="Archivage Mesure, Compteur ou Compteur/Débit";
		break;
	case 2:
		nom="Archivage Bilan";
		break;
	case 3:
		nom="Configuration PC/Non Supporté";
		break;
	default:
		nom="INCONNU";
		break;
	}
}

void enTeteSms::trace( )
{
	std::string nom, typeMsg;
	getNomContruct(m_constructeur, nom);
	getNomTypeMsg(m_typeMsg, typeMsg);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************************** Entête SMS ********************************");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Constructeur: %i--->%s\t Numéro SMS: %i\t Numéro Site: %i\t Type SMS: %i --> %s.\n")
						%m_constructeur %nom %m_numSms %m_numSite %m_typeMsg %typeMsg;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ****************************************************************************");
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
		//0:Etat courant 1:Archivage (mesure ou compteur)
		pdu.get( m_typeMsg, 4);

	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSmsV1::decodePdu. Erreur fin Pdu" );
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
		throw ErrorEndOfPdu("enTeteSmsV1::decodePdu. Erreur fin Pdu" );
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
		throw ErrorEndOfPdu("enTeteSmsV2::decodePdu. Erreur fin Pdu" );
	}
}

void enTeteSmsV2::unsolicitedSendControlTable( std::string callAdr )
{
	m_nbData = 5;
	m_snpl = 24;
	if( enTeteSmsV1::allocControlTable() )
	{
		enTeteSmsV1::commonData(callAdr);

		strcpy((PSZ)m_unsolicitedData->sObject[m_nData].aucAddress , "T_PILE");
		m_unsolicitedData->sObject[m_nData].usType = DEVIO_DATA_USHORT;
		m_unsolicitedData->sObject[m_nData].sValue.us = getTypePile();
		++m_nData;

		strcpy((PSZ)m_unsolicitedData->sObject[m_nData].aucAddress , "SNPL");
		m_unsolicitedData->sObject[m_nData].usType = DEVIO_DATA_STRING;
		m_unsolicitedData->sObject[m_nData].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		m_unsolicitedData->sObject[m_nData].sValue.sBuffer.usLength = 24; //12 wchar
		++m_nData;
	
		std::ostringstream osSNPL;
		osSNPL << std::setfill('0') << std::setw(2) << getVProduit() 
				<< '-' 
				<< std::setfill('0') << std::setw(3) << getTypeProduit() 
				<< '-' 
				<< std::setfill('0') << std::setw(4) << getNumOrdre();

		std::string sSNPL = osSNPL.str();

		PUSHORT pusData = (PUSHORT) ((PBYTE)m_unsolicitedData + sizeof( DEVIO_SRV_READ ) + ((m_nbData - 1) * sizeof(DEVIO_SRV_OBJECT)));
		*pusData++ = (USHORT)sSNPL[0];
		*pusData++ = (USHORT)sSNPL[1];
		*pusData++ = (USHORT)sSNPL[2];
		*pusData++ = (USHORT)sSNPL[3];
		*pusData++ = (USHORT)sSNPL[4];
		*pusData++ = (USHORT)sSNPL[5];
		*pusData++ = (USHORT)sSNPL[6];
		*pusData++ = (USHORT)sSNPL[7];
		*pusData++ = (USHORT)sSNPL[8];
		*pusData++ = (USHORT)sSNPL[9];
		*pusData++ = (USHORT)sSNPL[10];
		*pusData = (USHORT)sSNPL[11];

		enTeteSmsV1::sendControlTable();
	}
	else
		throw ErrorType("enTeteSmsV2::unsolicitedSendControlTable. Erreur allocControleTable");
}

void enTeteSmsV2::trace( )
{
	std::string nom, typeMsg;
	getNomContruct(m_constructeur, nom);
	getNomTypeMsg(m_typeMsg, typeMsg);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ******************************** Entête SMS ********************************");
	if(m_constructeur != KAPTA)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Constructeur: %i--->%s\t Numéro SMS: %i\t Numéro Site: %i\t Type SMS: %i--->%s\t Version Produit: %i\t Type Produit: %i\t Numéro d'ordre: %i\t Type Pile: %i.\n")
						%m_constructeur %nom %m_numSms %m_numSite %m_typeMsg %typeMsg %m_vProduit %m_typeProduit %m_numOrdre %m_typePile;
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Constructeur: %i--->%s\t Numéro SMS: %i\t Numéro Site: %i\t Type SMS: %i--->%s.\n")
						%m_constructeur %nom %m_numSms %m_numSite %m_typeMsg %typeMsg ;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ****************************************************************************");

}
// Entete v2

//* horodatage
void horodat::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t typeMsg)
{
	setBias();
	//1 à 31
	pdu.get( m_jour, 5);
	if ( constructeur !=KAPTA)
	{
		if( m_jour<1 || m_jour>32)
			throw ErrorType("horodat::decodePdu. Erreur Valeur Jour %i ") %m_jour;
	}
	//1 à 12
	pdu.get( m_mois, 4);
	if ( constructeur !=KAPTA)
	{
		if( m_mois<1 || m_mois>12)
			throw ErrorType("horodat::decodePdu. Erreur Valeur Mois %i ") %m_mois;
	}
	//0 à 99
	pdu.get( m_annee, 7);
	if ( constructeur !=KAPTA)
	{
		if( m_annee > 99)
			throw ErrorType("horodat::decodePdu. Erreur Valeur Année %i ") %m_annee;
	}
	//0 à 23
	pdu.get( m_heure, 5);
	if( m_heure > 23)
		throw ErrorType("horodat::decodePdu. Erreur Valeur Heure %i ") %m_heure;
	//0 à 59
	pdu.get( m_min, 6);
	if( m_min > 59)
		throw ErrorType("horodat::decodePdu. Erreur Valeur Minute %i ") %m_min;

	if( constructeur == SOFREL && typeMsg == MSG_ETAT_COURANT)
		pdu.decal(5);
}

void horodat::trace()
{
	std::ostringstream horo;
	horo<<m_heure<<":"<<m_min<<" "<<m_jour<<"/"<<m_mois<<"/"<<m_annee+2000;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n %s") %horo.str();
}

time_t horodat::getUlTime() const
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

		if(constructeur == PERAX)
			pdu.get(m_voieEnAlrmPerax, 5);//0 à 8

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
				throw ErrorType("EtatsCourants::decodePdu. Erreur Format %i de l'Info Num: %i ") %infos.format %infos.numInfo;
				break;
			}
			//SOFREL V2
			if( infos.format == 6 )
			{
				if( constructeur != SOFREL || version != 2 )
					throw ErrorType("EtatsCourants::decodePdu. Erreur Format %i de l'Info Num: %i du Constructeur: %i") %infos.format %infos.numInfo %constructeur;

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
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++ Corps SMS Etat-Courant +++++++++++++");
	m_horo.trace();
	if(constructeur==PERAX)
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Voie En Alarme: %i") %m_voieEnAlrmPerax;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre d'Informations: %i") %m_vecInfo.size();
	for(size_t i=0; i!=m_vecInfo.size(); ++i)
	{
		if(m_vecInfo[i].format == 6)
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro: %i\t Valeur: %f\t Format: %i") %m_vecInfo[i].numInfo %(*reinterpret_cast<float *>( &m_vecInfo[i].val)) %m_vecInfo[i].format;
		
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro: %i\t Valeur: %lu\t Format: %i") %m_vecInfo[i].numInfo %m_vecInfo[i].val %m_vecInfo[i].format;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n \n");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void etatsCourants::unsolicitedSend(unsigned short numSite, std::string callAdr)//EnTeteSmsPtr &tutu)
{
	PDEVIO_SRV_READ pSrvRead;

	try
	{
		if( Interface::global().histoLastValue() )
		{
			time_t timeT = m_horo.getUlTime();
			std::ostringstream oss;

			for(size_t i=0; i!=m_vecInfo.size(); ++i)
			{
				oss.str("");
				Data data;
				data.time = timeT;

				if( m_vecInfo[i].format == 0 )
				{
					data.usType = DEVIO_DATA_BOOL;
					oss<<PREFIX_INFO_LOG;
					data.val.b = m_vecInfo[i].val == 0 ? false : true ;
				}
				else
				{
					data.usType = DEVIO_DATA_DOUBLE;
					oss<<PREFIX_INFO_ANA;
					data.val.d = m_vecInfo[i].val;
				}

				oss<<m_vecInfo[i].numInfo;
				data.address = oss.str();

				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
		else
		{
			unsigned short usLen = static_cast<unsigned short>(sizeof(DEVIO_SRV_READ) + (m_vecInfo.size()-1) * sizeof(DEVIO_SRV_OBJECT));
			pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
			memset(pSrvRead,0,usLen);
			
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), callAdr.c_str());
			pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),ADR_BLOC_INFO);
			pSrvRead->usBlocTypeIO = DEVIO_INPUT;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
			pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

			time_t timeT = m_horo.getUlTime();
			std::ostringstream oss;

			for(size_t i=0; i!=m_vecInfo.size(); ++i)
			{
				oss.str("");

				if( m_vecInfo[i].format == 0 )
				{
					oss<<PREFIX_INFO_LOG;
					pSrvRead->sObject[i].usType = DEVIO_DATA_BOOL;
					pSrvRead->sObject[i].sValue.b = m_vecInfo[i].val;
					
				}
				else
				{
					oss<<PREFIX_INFO_ANA;
					pSrvRead->sObject[i].usType = DEVIO_DATA_DOUBLE;
					if( m_vecInfo[i].format != 6 )
						pSrvRead->sObject[i].sValue.d = m_vecInfo[i].val;
					else
						pSrvRead->sObject[i].sValue.d = *reinterpret_cast<float *>( &m_vecInfo[i].val );
				}

				oss<<m_vecInfo[i].numInfo;

				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), oss.str().c_str());
				pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[i].sTime.ulTimeT = static_cast<ULONG>(timeT);
				pSrvRead->sObject[i].usState = DEVIO_OK;
			}

			pSrvRead->usNumberOfData = static_cast<USHORT>(m_vecInfo.size());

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

//Etats courants

//*Archivage
void EnteteArch::decodePdu( PduIterator &pdu, const size_t constructeur )
{
	try
	{
		m_horo.decodePdu( pdu, constructeur, MSG_ARCHIV );
		//0 à 1000
		if( constructeur == KAPTA)
		{
			pdu.get(m_numInfo, 4);
			pdu.get(m_format, 4);
		}
		else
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
		throw ErrorEndOfPdu("EnteteArch::decodePdu. Erreur fin Pdu" );
	}
}

void EnteteArch::trace( const unsigned short constructeur )
{
	std::string typeArch;
	switch( m_typeArchiv )
	{
	case 0:
		if( constructeur == PERAX )
			typeArch="Archivage Incrémental (Changements d'Etats)";
		else
			typeArch="Incrémental Compteur";		
		break;
	case 1:
		typeArch="Fixe (mesure)";
		break;
	case 2:
		if( constructeur == PERAX )
			typeArch="Archivage Incrémental Réinitialisé (Compteurs)";
		else
			typeArch="Incrémental compteur/débit";
		break;
	case 3:
		typeArch="Incrémental Débit";
		break;
	default:
		typeArch="Inconnu";
		break;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++ Corps SMS Archive %s +++++++++++++") %typeArch;
	m_horo.trace();
	std::ostringstream oss;
	if( constructeur == PERAX && m_typeArchiv == 0)
		oss<<"\n Numéro Information: "<<m_numInfo;
	else
		oss<<"\n Numéro Information: "<<m_numInfo<<" ; Periode d'Archivage: "<<m_periodArchiv;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, oss.str().c_str());
}

void archivage::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{
	m_enteteArch.decodePdu( pdu, constructeur );

	switch( m_enteteArch.m_typeArchiv )
	{
	case ARCHIV_INCREMENT:
		if( constructeur == PERAX )
			m_data = TypeArchivagePtr( new archivIncrementChangEtatPerax );
		else
			m_data = TypeArchivagePtr( new archivIncrementCpt );
		break;
	case ARCHIV_FIXE:
		if( constructeur == KAPTA)
			m_data = TypeArchivagePtr( new MesureKapta);
		else
			m_data = TypeArchivagePtr( new archivFixeMesure );
		break;
	//case ARCHIV_INCRE_REINIT valeur : 2 PERAX
	case ARCHIV_INCRE_CPT_DEBIT:
	case ARCHIV_INCREMENT_DEBIT:
		if( constructeur == PERAX && m_enteteArch.m_typeArchiv == ARCHIV_INCRE_REINIT )
		{
			m_data = TypeArchivagePtr( new archivIncrementCpt);
			break;
		}
		else if( constructeur == SOFREL && (m_enteteArch.m_typeArchiv == ARCHIV_INCRE_CPT_DEBIT || m_enteteArch.m_typeArchiv == ARCHIV_INCREMENT_DEBIT) && version == 2 )
		{
			m_data = TypeArchivagePtr( new archivIncrementCmpDebit);
			break;
		}
		//break;
	default:
		throw ErrorType("Archivage::decodePdu. Erreur Type d'Archive: %i du Constructeur: %i") %m_enteteArch.m_typeArchiv %constructeur;
		break;
	}
	if (constructeur != KAPTA)
		m_data->decodePdu( pdu, constructeur, m_enteteArch.m_nbEchantillon );
	else
		m_data->decodePdu( pdu, constructeur, version ); // Pas besoin du nbr d'echantiollons dans KAPTA par contre on aura besoin de la version pour le calcul

}

void archivage::trace( const unsigned short constructeur )
{
	m_enteteArch.trace( constructeur );
	if(m_data.get())
		m_data->trace(m_enteteArch);
}

void archivage::unsolicitedSend(unsigned short numSite, std::string callAdr)
{
	m_data->unsolicitedSend( numSite, m_enteteArch, callAdr );
}

//*Archivage incrémental (compteur)
void archivIncrementCpt::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos )
{
	try
	{
		pdu.get( m_valInit, 32);
		
		if( constructeur == SOFREL )
			pdu.decal( 2 );
		
		infoIncrementCpt info;

		for(size_t i = 0; i != nbInfos-1; ++i)//nb info - une val init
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
				throw ErrorType("ArchivIncrementCpt::decodePdu. Erreur format %i ") %info.m_tailleIncrement;
				break;
			}
			pdu.get( info.m_increment, info.m_nbBit );

			m_vecInfo.push_back( info );
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivIncrementCpt::decodePdu. Erreur fin Pdu" );
	}
}

void archivIncrementCpt::trace(const EnteteArch &enteteArch)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Valeur initiale: %lu\t Nombre d'Enregistrement: %i") %m_valInit %enteteArch.m_nbEchantillon;
	for(size_t i=0; i != m_vecInfo.size(); ++i)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Format: %i\t Incrément: %lu") %m_vecInfo[i].m_tailleIncrement %m_vecInfo[i].m_increment;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n++++++++++++++++++++++++++++++++++++++++++++++++++\n");

}

void archivIncrementCpt::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		time_t timeT = enteteArch.m_horo.getUlTime();

		//Adr info
		oss.str("");
		oss<<PREFIX_INFO_ANA<<enteteArch.m_numInfo;

		memset(&sRecord,0,sizeof(sRecord));
		//val init
		strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);				
		sRecord.usState = DEVIO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
		sRecord.sValue.d = m_valInit;
		sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);

		DevIOSetHistoricalRecord(historicalHandle,sRecord);

		if( Interface::global().histoLastValue() )
		{
			Data data;
			data.address = oss.str();
			data.usType = sRecord.usObjectType;
			data.time = sRecord.sTime.ulTimeT;
			data.val = sRecord.sValue;
			Interface::global().AddOrUpdateToHistoMap(numSite, data);
		}

		double val = m_valInit;
		
		for(size_t i=0; i != m_vecInfo.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));

			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);		
			sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT+=(enteteArch.m_periodArchiv*60));
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usState = DEVIO_OK;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = val + m_vecInfo[i].m_increment;

			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue() && i == m_vecInfo.size()-1 )
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			if( enteteArch.m_typeArchiv != ARCHIV_INCRE_REINIT ) //ARCHIV_INCRE_REINIT (2)->perax
				val=sRecord.sValue.d;
			else if( m_valInit == 0 ) //SMS perax reinitialisé
				val=0;
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("ArchivIncrementCpt::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archivage Fixe Mesure
void archivFixeMesure::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos )
{
	try
	{
		pdu.get( m_tailleEchantillon, 8 );

		if( m_tailleEchantillon > 3 )
		{	//Erreur
			throw ErrorType("ArchivFixeMesure::decodePdu. Erreur format %i ") %m_tailleEchantillon;
		}
		else
		{
			static int taillesEnBits[] = { 8, 10, 12, 16 };
			unsigned short info;

			for(size_t i=0; i != nbInfos; ++i)
			{
				pdu.get( info, taillesEnBits[m_tailleEchantillon] );
				m_vecInfo.push_back( info );
			}
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivFixeMesure::decodePdu. Erreur fin Pdu" );
	}
}

void archivFixeMesure::trace(const EnteteArch &enteteArch)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre d'Enregistrement: %i\t Format Echantillon: %i") %enteteArch.m_nbEchantillon %m_tailleEchantillon;
	for(size_t i=0; i != m_vecInfo.size(); ++i)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Valeur: %i") %m_vecInfo[i];
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void archivFixeMesure::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		time_t timeT = enteteArch.m_horo.getUlTime();

		//Adr info
		oss.str("");
		oss<<PREFIX_INFO_ANA<<enteteArch.m_numInfo;

		for(size_t i=0; i != m_vecInfo.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);				
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());			
			sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_vecInfo[i];

			if( Interface::global().histoLastValue() && i == m_vecInfo.size()-1 )
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			DevIOSetHistoricalRecord(historicalHandle,sRecord);
			
			timeT+=enteteArch.m_periodArchiv*60;
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("ArchivFixeMesure::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archivage incrémental compteur/débit et incrémental débit
void archivIncrementCmpDebit::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos )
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
			throw ErrorType("ArchivIncrementCmpDebit::decodePdu. Erreur. format incrément init %i ") %tailleIncre;
			break;
		}
		
		pdu.get(m_incrementInit, taille);

		unsigned long info;

		for(size_t i=0; i != nbInfos-1; ++i)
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
				throw ErrorType("ArchivIncrementCmpDebit::decodePdu. Erreur. format incrément %i ") %tailleIncre;
				break;
			}
			pdu.get( info, taille );

			m_vecInfo.push_back( info );
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivIncrementCmpDebit::decodePdu. Erreur fin Pdu" );
	}
}

void archivIncrementCmpDebit::trace(const EnteteArch &enteteArch)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro Info Débit: %i\t Coef Calcul Débit: %f\t Incrément Initial Débit: %f") %m_numInfoDebit %m_coefCalcul %m_incrementInit;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Valeur Init Compteur: %lu") %m_valInitCpt;
	for(size_t i=0; i!=m_vecInfo.size(); ++i)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Incrément: %lu") %m_vecInfo[i];
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void archivIncrementCmpDebit::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr )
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
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		time_t timeT = enteteArch.m_horo.getUlTime();

		//Infos Débit
		{
			oss.str("");
			oss<<PREFIX_INFO_ANA<<m_numInfoDebit;

			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);		
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_incrementInit*m_coefCalcul;
			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue())
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			
			for(size_t i=0; i != m_vecInfo.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);		
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;								
				sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT += enteteArch.m_periodArchiv*60);
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sValue.d = m_vecInfo[i]*m_coefCalcul;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);
				
				if( Interface::global().histoLastValue() && i == m_vecInfo.size()-1 )
				{
					Data data;
					data.address = oss.str();
					data.usType = sRecord.usObjectType;
					data.time = sRecord.sTime.ulTimeT;
					data.val = sRecord.sValue;
					Interface::global().AddOrUpdateToHistoMap(numSite, data);
				}

			}
		}

		//Infos compteur
		timeT=enteteArch.m_horo.getUlTime();

		if( enteteArch.m_typeArchiv == ARCHIV_INCRE_CPT_DEBIT )
		{		
			oss.str("");
			oss<<PREFIX_INFO_ANA<<enteteArch.m_numInfo;

			memset(&sRecord,0,sizeof(sRecord));

			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);		
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_valInitCpt;
			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue() )
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			double val = m_valInitCpt;

			for(size_t i=0; i != m_vecInfo.size(); ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);	
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT+=(enteteArch.m_periodArchiv*60));
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usState = DEVIO_OK;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				sRecord.sValue.d = m_vecInfo[i] + val;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);

				if( Interface::global().histoLastValue() && i == m_vecInfo.size()-1 )
				{
					Data data;
					data.address = oss.str();
					data.usType = sRecord.usObjectType;
					data.time = sRecord.sTime.ulTimeT;
					data.val = sRecord.sValue;
					Interface::global().AddOrUpdateToHistoMap(numSite, data);
				}

				val = sRecord.sValue.d;
			}
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("ArchivIncrementCmpDebit::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archivage incrémental changement d'état perax 
void archivIncrementChangEtatPerax::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos )
{
	try
	{
		long val;
		pdu.get( val, 32 );
		m_vecHeure.push_back( val );
			
		short tailleIncrement,nbBit;
		for(size_t i = 0; i != nbInfos-1; ++i)//nb info - une val init
		{
			pdu.get( tailleIncrement, 2 );
			switch( tailleIncrement )
			{
			case 0:
				nbBit=0;
				break;
			case 1:
				nbBit=6;
				break;
			case 2:
				nbBit=14;
				break;
			case 3:
				nbBit=22;
				break;
			default:
				throw ErrorType("ArchivIncrementChangEtatPerax::decodePdu. Erreur format %i ") %tailleIncrement;
				break;
			}
			pdu.get( val, nbBit );

			m_vecHeure.push_back( val );
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivIncrementCpt::decodePdu. Erreur fin Pdu" );
	}
}
void archivIncrementChangEtatPerax::trace(const EnteteArch &enteteArch)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Valeur Initiale : %i\t Etat : %i\t Heure initiale : %lu\t Nombre d'Enregistrement: %i") %((enteteArch.m_periodArchiv&0x01) ? 1 : 0) %((enteteArch.m_periodArchiv&0x80) ? 1 : 0) %m_vecHeure[0] %enteteArch.m_nbEchantillon;
	for(size_t i=1; i != m_vecHeure.size(); ++i)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Incrément: %lu") %m_vecHeure[i];
	}
}
void archivIncrementChangEtatPerax::unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_HISTO);
	oss.str("");
	oss<<numSite;
	strcpy((PSZ)histoRecord.aucEquipmentAddress, oss.str().c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		time_t timeT_DI = m_vecHeure[0];
		time_t timeT_AI = enteteArch.m_horo.getUlTime();
		//Adr info
		std::string address_DI, address_AI;

		oss.str("");
		oss << PREFIX_INFO_LOG << enteteArch.m_numInfo;
		address_DI = oss.str();

		oss.str("");
		oss << PREFIX_INFO_ANA << enteteArch.m_numInfo;
		address_AI = oss.str();

		//pf:val init ; PF:etat des vals: 0:tous les états sont mémo 1:état identique à état init mémo
		bool	valInit_DI = (enteteArch.m_periodArchiv) & 0x01 ? 1 : 0,
				etatVal = (enteteArch.m_periodArchiv & 0x80) ? 1 : 0;
		ULONG	valInit_AI = static_cast<ULONG>(m_vecHeure[0]);
		double  val_AI = valInit_AI;

		//val init DI
		memset(&sRecord,0,sizeof(sRecord));

		strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);
		sRecord.usState = DEVIO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_BOOL;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address_DI.c_str());
		sRecord.sValue.b = valInit_DI;
		sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT_DI);

		DevIOSetHistoricalRecord(historicalHandle, sRecord);

		if( Interface::global().histoLastValue() )
		{
			Data data;
			data.address = address_DI.c_str();
			data.usType = sRecord.usObjectType;
			data.time = sRecord.sTime.ulTimeT;
			data.val = sRecord.sValue;
			Interface::global().AddOrUpdateToHistoMap(numSite, data);
		}


		//val init AI
		memset(&sRecord,0,sizeof(sRecord));

		strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);
		sRecord.usState = DEVIO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		sRecord.usObjectType = DEVIO_DATA_DOUBLE;
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address_AI.c_str());
		sRecord.sValue.d = valInit_AI;
		sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT_AI);

		DevIOSetHistoricalRecord(historicalHandle, sRecord);

		if( Interface::global().histoLastValue() )
		{
			Data data;
			data.address = address_DI.c_str();
			data.usType = sRecord.usObjectType;
			data.time = sRecord.sTime.ulTimeT;
			data.val = sRecord.sValue;
			Interface::global().AddOrUpdateToHistoMap(numSite, data);
		}
	
		for(size_t i=1; i != m_vecHeure.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));

			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address_DI.c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);
			sRecord.sTime.ulTimeT = static_cast<ULONG>( timeT_DI += m_vecHeure[i] );
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usState = DEVIO_OK;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			sRecord.sValue.b = etatVal == true ? valInit_DI:(i%2==0 ? valInit_DI:!valInit_DI);

			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue() && i == m_vecHeure.size()-1 )
			{
				Data data;
				data.address = address_DI.c_str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			memset(&sRecord,0,sizeof(sRecord));

			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address_AI.c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);
			sRecord.sTime.ulTimeT = static_cast<ULONG>( timeT_AI += (enteteArch.m_periodArchiv * 60) );
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usState = DEVIO_OK;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = val_AI + m_vecHeure[i];

			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue() && i == m_vecHeure.size()-1 )
			{
				Data data;
				data.address = address_AI.c_str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			if( enteteArch.m_typeArchiv != ARCHIV_INCRE_REINIT ) //ARCHIV_INCRE_REINIT (2)->perax
				val_AI = sRecord.sValue.d;
			else if( m_vecHeure[0] == 0 ) //SMS perax reinitialisé
				val_AI = 0;
		}
		
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("ArchivIncrementCpt::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

//*Archivage bilans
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
		for(size_t i=0; i!=m_nbInfoDiag; ++i)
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
				throw ErrorType("EnteteArchBilan::decodePdu. Erreur. Format:  %i\t Info Num : %i") %infos.m_format %(i+1);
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
		throw ErrorEndOfPdu("EnteteArchBilan::decodePdu. Erreur fin Pdu" );
	}
}

void archivageBilans::decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version )
{

	m_enteteArchBilan.decodePdu( pdu );

	try
	{
		//pour chaque bloc
		//BlocArchBilan bloc;
		for(size_t i=0; i != m_enteteArchBilan.m_nbBlocs; ++i )
		{
			BlocArchBilan bloc;
			bloc.m_horo.decodePdu( pdu, SOFREL, MSG_ARCHIV_BILAN);
			
			//1 à 31
			pdu.get(bloc.m_nbInfos, 5);

			//chaque info du bloc
			InfoBilan info;
			for(size_t u=0; u != bloc.m_nbInfos; ++u)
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
					throw ErrorType("ArchivageBilans::decodePdu. Erreur. format %i") %info.m_format;

				bloc.m_vecInfoBloc.push_back(info);
			}
			m_blocArchBilan.push_back(bloc);
		}
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ArchivageBilans::decodePdu. Erreur fin Pdu" );
	}
}

void archivageBilans::trace( const unsigned short constructeur )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n +++++++++++++ Corps message Bilans +++++++++++++");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n 00:00 %i/%i/%i") %m_enteteArchBilan.m_jour %m_enteteArchBilan.m_mois %(m_enteteArchBilan.m_annee+2000);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre Blocs: %i\t Nombre d'Infos Diag: %i") %m_enteteArchBilan.m_nbBlocs %m_enteteArchBilan.m_nbInfoDiag;
	//info diag
	for(size_t i=0; i!=m_enteteArchBilan.m_vecInfoDiag.size(); ++i)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro Info diag: %i\t Format: %i\t Valeur: %lu") %m_enteteArchBilan.m_vecInfoDiag[i].m_numInfo %m_enteteArchBilan.m_vecInfoDiag[i].m_format %m_enteteArchBilan.m_vecInfoDiag[i].m_val;
	}
	//bloc
	for(size_t j=0; j!=m_blocArchBilan.size(); ++j)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Bloc Numéro: %i") %(j+1);
		m_blocArchBilan[j].m_horo.trace();
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Nombre d'Infos: %j") %m_blocArchBilan[j].m_vecInfoBloc.size();
		for(size_t u=0; u!=m_blocArchBilan[j].m_vecInfoBloc.size(); ++u)
		{
			if( ! m_blocArchBilan[j].m_vecInfoBloc[u].m_format )
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro info: %i\t Format: %i\t Valeur: %lu") %m_blocArchBilan[j].m_vecInfoBloc[u].m_numInfo %m_blocArchBilan[j].m_vecInfoBloc[u].m_format %m_blocArchBilan[j].m_vecInfoBloc[u].m_val;
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Numéro info: %i\t Format: %i\t Valeur: %f") %m_blocArchBilan[j].m_vecInfoBloc[u].m_numInfo %m_blocArchBilan[j].m_vecInfoBloc[u].m_format %(*reinterpret_cast<float*>(&m_blocArchBilan[j].m_vecInfoBloc[u].m_val));
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n++++++++++++++++++++++++++++++++++++++++++++++++++\n");
}

void archivageBilans::unsolicitedSend(unsigned short numSite, std::string callAdr )
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, Interface::global().oldSummary() ? ADR_HISTO_B : ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, Interface::global().oldSummary() ? ADR_BLOC_BILAN : ADR_BLOC_HISTO );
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
		time_t timeT=mktime( &sTime );

		//Infos Diag
		for(size_t i=0; i!=m_enteteArchBilan.m_vecInfoDiag.size(); ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));
			
			oss.str("");
			oss<<PREFIX_INFO_ANA<<m_enteteArchBilan.m_vecInfoDiag[i].m_numInfo;
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());			
			sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);
			strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().oldSummary() ? ADR_BLOC_BILAN : ADR_BLOC_HISTO);				
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			sRecord.sValue.d = m_enteteArchBilan.m_vecInfoDiag[i].m_val;

			DevIOSetHistoricalRecord(historicalHandle,sRecord);

			if( Interface::global().histoLastValue())
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.time = sRecord.sTime.ulTimeT;
				data.val = sRecord.sValue;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}
		}
		
		std::string adrInfo;
		//Blocs de données
		for(size_t j=0; j!=m_blocArchBilan.size(); ++j)
		{
			timeT=m_blocArchBilan[j].m_horo.getUlTime();
			//infos
			for(size_t u=0; u!=m_blocArchBilan[j].m_vecInfoBloc.size(); ++u)
			{
				memset(&sRecord,0,sizeof(sRecord));
				sRecord.sTime.ulTimeT = static_cast<ULONG>(timeT);
				strcpy((PSZ)sRecord.aucBlocAddress,Interface::global().oldSummary() ? ADR_BLOC_BILAN : ADR_BLOC_HISTO);	

				if( m_blocArchBilan[j].m_vecInfoBloc[u].m_format == 0 )
					sRecord.sValue.d=m_blocArchBilan[j].m_vecInfoBloc[u].m_val;
				else//1
					sRecord.sValue.d=*reinterpret_cast<float*>(&m_blocArchBilan[j].m_vecInfoBloc[u].m_val);

				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				oss.str("");
				oss<<PREFIX_INFO_ANA<<m_blocArchBilan[j].m_vecInfoBloc[u].m_numInfo;
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

				DevIOSetHistoricalRecord(historicalHandle,sRecord);

				if( Interface::global().histoLastValue())
				{
					Data data;
					data.address = oss.str();
					data.usType = sRecord.usObjectType;
					data.time = sRecord.sTime.ulTimeT;
					data.val = sRecord.sValue;
					Interface::global().AddOrUpdateToHistoMap(numSite, data);
				}
			}	
		}


		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("ArchivageBilans::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}

// Data

//* sms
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
			throw ErrorType("SMS::decodePdu. Erreur de version %i ") %m_version;
			break;
		}
		
		m_enTete->decodePdu( pdu );
		
		//vérif du type de constructeur
		if( m_enTete->getConstructeur() > KAPTA)
			throw ErrorType("SMS::decodePdu. Erreur du Numéro Constructeur %i ") %m_enTete->getConstructeur();

		switch( m_enTete->getTypeMsg() )
		{
		case MSG_ETAT_COURANT:
			if(m_enTete->getConstructeur() == KAPTA)
				m_data = MsgDataPtr( new EtatCourantKapta);
			else
				m_data = MsgDataPtr( new etatsCourants );
			break;
		case MSG_ARCHIV:
			m_data = MsgDataPtr( new archivage );
			break;
		case MSG_ARCHIV_BILAN:
			if( m_version != 2 )
				throw ErrorType("SMS::decodePdu. Erreur. Version sms %i\t Type de message Archive Bilan ") %m_version;
			m_data = MsgDataPtr( new archivageBilans );
			break;
		default:
			throw ErrorType("SMS::decodePdu. Erreur. Type de message %i ") %m_enTete->getTypeMsg();
			break;
		}

		m_data->decodePdu( pdu, m_enTete->getConstructeur(), m_version );
	}
	catch( ... )
	{
		throw;
	}
	
}

void sms::unsolicitedSend( std::string callAdr )
{
	try
	{	
		if(m_enTete.get())
			m_enTete->trace();
		if(m_data.get())
			m_data->trace(m_enTete->getConstructeur());

		m_enTete->unsolicitedSendControlTable( callAdr );
 		m_data->unsolicitedSend( m_enTete->getNumSite(), callAdr );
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
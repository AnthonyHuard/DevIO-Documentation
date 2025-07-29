#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOKitTrace.h"
#include "interface.h"
#include "smsIjinus.h"
#include "pduIterator.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IESMS {
//***************************************
int decodeTools::tailleDonnee(int idTaille)
{
	int taille;
	switch(idTaille)
	{
	case 0:
		taille = 1;
		break;
	case 1:
		taille = 4;
		break;
	case 2:
		taille = 5;
		break;
	case 3:
		taille = 6;
		break;
	case 4:
		taille = 7;
		break;
	case 5:
		taille = 8;
		break;
	case 6:
		taille = 9;
		break;
	case 7:
		taille = 10;
		break;
	case 8:
		taille = 12;
		break;
	case 9:
		taille = 14;
		break;
	case 10:
		taille = 16;
		break;
	case 11:
		taille = 20;
		break;
	case 12:
		taille = 24;
		break;
	case 13:
		taille = 28;
		break;
	case 14:
		taille = 32;
		break;
	default:
		taille = -1;
		break;
	}
return taille;
}
//***********************************
int decodeTools::getAddress(int idAdr)
{
	int adr;
	if(idAdr >= 0 && idAdr <= 40)
	{
		switch(idAdr)
		{		
		case 5:
		case 6:
		case 7:
			adr=5;
			break;
		case 8:
		case 9:
		case 10:
			adr=8;
			break;
		case 12:
		case 13:
			adr=12;
			break;
		case 14:
		case 15:
			adr=15;
			break;
		default:
			adr=idAdr;
			break;
		}
	}
	else
		adr =-1;
	return adr;
}

//********************  Entete v1 ***************************
enTeteSmsIjinusV1::enTeteSmsIjinusV1(unsigned short version)
	:enTeteSmsIjinus(version)
{
}
void enTeteSmsIjinusV1::unsolicitedSendControlTable( std::string callAdr )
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

bool enTeteSmsIjinusV1::allocControlTable( )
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

void enTeteSmsIjinusV1::commonData( std::string callAdr )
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

void enTeteSmsIjinusV1::sendControlTable()
{
	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)m_unsolicitedData,
							m_allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
		
	DevIOMemFree((PCHAR)m_unsolicitedData);
}

void enTeteSmsIjinusV1::decodePdu( PduIterator &pdu )
{
	try
	{		
		//5 à 63
		pdu.get( m_tailleEnTete, 6);
		//0 à 15
		pdu.get( m_constructeur, 4);
		//de 0 à 255
		pdu.get( m_numSms, 8);
		//de 0 à 65535
		pdu.get( m_numSite, 16);
		//cadrage = 2
		pdu.decal(2);

		//décalage du surplus entete
		if( m_tailleEnTete > 5 )		
			pdu.decal( (m_tailleEnTete-5)*8 );
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteSmsIjinusV1::decodePdu. Erreur fin Pdu" );
	}
}

void enTeteSmsIjinusV1::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n ******* Entête sms *******");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Constructeur: Ijinus \t Numéro SMS: %i \t Numéro Site: %i \t Taille En-Tête: %i\n") %m_numSms %m_numSite %m_tailleEnTete;
}

// ************* Entete Val Etat ******************************
void enTeteValEtat::decodePdu( PduIterator &pdu )
{
	try
	{	//47 1081
		pdu.get( m_tailleBloc, 11 );
		m_tailleInfos = m_tailleBloc-51;
		//
		ULONG date = 0;
		pdu.get(date, 32 );
		m_date = date;
		//0 15
		pdu.get( m_IdPeriph, 4 );
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("ValEtat::decodeEnTete. Erreur fin Pdu" );
	}
}

void enTeteValEtat::trace()
{
	ULONG timeT = Interface::global().getLocalTime(m_date);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\\n *** Entête Bloc Val-Etat ***");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Taille Bloc: %i \t Id Périph: %i\t Date: %i - %s ") %m_tailleBloc %m_IdPeriph %m_date %ctime((const time_t*)&timeT) ;
}

// ************* Entete Val Synch  **************************
void enTeteValSynch::decodePdu( PduIterator &pdu )
{
	try
	{
		//47 1081
		pdu.get( m_tailleBloc, 11 );
		m_tailleInfos = m_tailleBloc-77;
		//
		ULONG date = 0;
		pdu.get( date, 32 );
		m_date = date;
		//0 15
		pdu.get( m_IdPeriph, 4 );
		//0 63
		pdu.get( m_idVal, 6 );
		//1 32
		pdu.get( m_tailleValId, 4);
		m_tailleValBit = decodeTools::tailleDonnee(m_tailleValId);
		//
		pdu.get( m_pas, 16 );
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("Val-Etat::decodeEnTete. Erreur fin Pdu" );
	}
}

void enTeteValSynch::trace()
{
	ULONG timeT = Interface::global().getLocalTime(m_date);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n *** Entête Bloc Val-Synch ***");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Taille Bloc: %i\t")%m_tailleBloc;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Date: %i -%s\t") %m_date %ctime((const time_t*)&timeT);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,	"Id périph: %i\t Id-Val: %i\t Taille-Val: %i bit\t Pas: %i \n") %m_IdPeriph %m_idVal %m_tailleValBit %m_pas;
}

// * ******************** Entete Val Asynch *********************
void enTeteValAsynch::decodePdu( PduIterator &pdu )
{
	try
	{	//47 1081
		pdu.get( m_tailleBloc, 11 );
		m_tailleInfos = m_tailleBloc-61;
		//
		ULONG date = 0;
		pdu.get( date, 32 );
		m_date = date;
		//0 15
		pdu.get( m_IdPeriph, 4 );
		//0 63
		pdu.get( m_idVal, 6 );
		//1 32
		pdu.get( m_tailleValId, 4);
		m_tailleValBit = decodeTools::tailleDonnee(m_tailleValId);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("enTeteValAsynch::decodeEnTete. Erreur fin Pdu" );
	}
}

void enTeteValAsynch::trace( )
{
	ULONG timeT = Interface::global().getLocalTime(m_date);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n *** Entête Bloc Val-Asynch ***");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Taille Bloc: %i\t")%m_tailleBloc;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "Date: %i -%s\t") %m_date %ctime((const time_t*)&timeT);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,	"Id périph: %i\t Id-Val: %i\t Taille-Val: %i bit\n") %m_IdPeriph %m_idVal %m_tailleValBit;
							 
}

// ****************************** Bloc Valeur  ******************************************************************************
void blocVal::setValueBrut( PduIterator &pdu )
{
	memset(&m_valueBrut,0,sizeof(_DEVIO_VALUE));
	switch( m_idVal)
	{
	case 0:
	case 20:
		{
			unsigned long val=0;
			pdu.get(val, m_tailleValBit);
			m_devioTypeBrut = DEVIO_DATA_BOOL;
			m_valueBrut.b=*reinterpret_cast<bool *>( &val );
		}
		break;
	case 1:
		{
			unsigned long val=0;
			pdu.get(val, m_tailleValBit);
			m_devioTypeBrut = DEVIO_DATA_CHAR;
			m_valueBrut.c=*reinterpret_cast<char *>( &val );
		}
		break;
	case 2:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 14:
	case 16:
	case 17:
	case 18:
	case 21:
	case 22:
	case 23:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 32:
	case 33:
	case 35:
	case 36:
	case 38:
	case 40:
		{
			unsigned long val=0;
			pdu.get(val, m_tailleValBit);
			if(m_tailleValBit<=16)
			{
				
				m_devioTypeBrut = DEVIO_DATA_USHORT;
				m_valueBrut.us=*reinterpret_cast<USHORT *>( &val );
			}
			else if(m_tailleValBit<=32)
			{
				m_devioTypeBrut = DEVIO_DATA_ULONG;
				m_valueBrut.ul=*reinterpret_cast<ULONG *>( &val );
			}
		}
		break;
	case 3:
	case 11:
	case 12:
	case 13:
	case 15:
	case 24:
	case 31:
	case 34:
	case 37:
	case 39:
		{
			long val=0;
			pdu.get(val, m_tailleValBit);
			if(m_tailleValBit<=16)
			{
				m_devioTypeBrut = DEVIO_DATA_SHORT;
				m_valueBrut.s=*reinterpret_cast<SHORT *>( &val );
			}
			else if(m_tailleValBit<=32)
			{
				m_devioTypeBrut = DEVIO_DATA_LONG;
				m_valueBrut.l=*reinterpret_cast<LONG *>( &val );
			}
		}
		break;
	case 4:
		{
			float val=0;
			pdu.get(val, m_tailleValBit);
			m_devioTypeBrut = DEVIO_DATA_FLOAT;
			m_valueBrut.f=*reinterpret_cast<float *>( &val );
		}
		break;
	case 19:
		{
			unsigned long val=0;
			pdu.get(val, m_tailleValBit);
			m_devioTypeBrut = DEVIO_DATA_DAY_TIME;
			m_valueBrut.sTime.ulTimeT=*reinterpret_cast<ULONG *>( &val );
		}
		break;

	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n BlocVal:: Id-Val Inconnu : %i ")%m_idVal;
		break;
	}
}
//*****************************
void blocVal::setValueCalcule()
{
	memset(&m_valueCalcule,0,sizeof(_DEVIO_VALUE));
	
	m_valueCalcule = m_valueBrut;
	m_devioType = m_devioTypeBrut;

	if( m_tailleValBit <= 16 )
	{
		switch( m_idVal)
		{
		case 5:
		case 8:
		case 32:
		case 33:
		case 35:
			m_valueCalcule.d = 0.1*m_valueBrut.us;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 6:
		case 9:
			m_valueCalcule.d = m_valueBrut.us*0.05;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 7:
		case 10:
		case 26:
		case 27:
		case 28:
		case 29:
		case 30:
		case 37:
			m_valueCalcule.d = m_valueBrut.us*0.01;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 39:
			m_valueCalcule.d = m_valueBrut.s*0.001;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 12:
			m_valueCalcule.d = m_valueBrut.s*0.1;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 13:
			m_valueCalcule.d = m_valueBrut.s*0.0625;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 17:
			m_devioType = DEVIO_DATA_SHORT;
			m_valueCalcule.s = m_valueBrut.us-120;
			break;
		case 18:
			m_devioType = DEVIO_DATA_DOUBLE;
			m_valueCalcule.d = m_valueBrut.us*0.5-140;
			break;
		case 34:
			m_devioType = DEVIO_DATA_DOUBLE;
			m_valueCalcule.d = m_valueBrut.s*0.000001;
			break;
		default:
			break;
		}
	}
	else if( m_tailleValBit <= 32 )
	{
		switch( m_idVal)
		{
		case 5:
		case 8:
		case 32:
		case 33:
		case 35:
			m_valueCalcule.d = m_valueBrut.ul*0.1;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 6:
		case 9:
			m_valueCalcule.d = m_valueBrut.ul*0.05;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 7:
		case 10:
		case 26:
		case 27:
		case 28:
		case 29:
		case 30:
		case 37:
			m_valueCalcule.d = m_valueBrut.ul*0.01;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 39:
			m_valueCalcule.d = m_valueBrut.l*0.001;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 12:
			m_valueCalcule.d = m_valueBrut.l*0.1;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 13:
			m_valueCalcule.d = m_valueBrut.l*0.0625;
			m_devioType = DEVIO_DATA_DOUBLE;
			break;
		case 17:
			m_valueCalcule.l = m_valueBrut.ul - 120;
			break;
		case 18:
			m_valueCalcule.l = m_valueBrut.ul - 140;
			break;
		case 34:
			m_devioType = DEVIO_DATA_DOUBLE;
			m_valueCalcule.d = m_valueBrut.l*0.000001;
			break;
		default:
			break;
		}
	}
}
//**********************
void blocVal::traceVal()
{
	switch(m_devioTypeBrut)
	{
	case DEVIO_DATA_BOOL:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %i") %m_valueBrut.b;
		break;
	case DEVIO_DATA_CHAR:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %c") %m_valueBrut.c;
		break;
	case DEVIO_DATA_USHORT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %i") %m_valueBrut.us;
		break;
	case DEVIO_DATA_SHORT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %i") %m_valueBrut.s;
		break;
	case DEVIO_DATA_ULONG:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %l") %m_valueBrut.ul;
		break;
	case DEVIO_DATA_LONG:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %l") %m_valueBrut.l;
		break;
	case DEVIO_DATA_FLOAT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %f") %m_valueBrut.f;
		break;
	case DEVIO_DATA_DOUBLE:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %d") %m_valueBrut.d;
		break;
	case DEVIO_DATA_DAY_TIME:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Valeur: %l") %m_valueBrut.sTime.ulTimeT;
		break;
	}
}

// ******************  Bloc Etat  *******************************
void blocValEtat::decodePdu( PduIterator &pdu )
{
	try
	{	//0 63
		pdu.get( m_idVal, 6 );
		//1 32
		pdu.get( m_tailleValId, 4 );
		m_tailleValBit = decodeTools::tailleDonnee(m_tailleValId);
		//valeur
		setValue(pdu);		
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("blocValEtat::decodePdu. Erreur fin Pdu" );
	}	
}
//******************************************
void blocValEtat::setValue( PduIterator &pdu )
{
	setValueBrut(pdu);
	setValueCalcule();
}
//******************************
void blocValEtat::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n ** Bloc Val-Etat **");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Id-Val: %i\t Taille-Val: %i\t Taille bits: %i\t") %m_idVal %m_tailleValId %m_tailleValBit;

	traceVal();
}
//bloc etat

// *********************** Bloc Synch *************************************************************
void blocValSynch::decodePdu( PduIterator &pdu )
{
	try
	{
		//valeur
		setValue(pdu);		
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("blocValSynch::decodePdu. Erreur fin Pdu" );
	}
}
//***********
void blocValSynch::setValue( PduIterator &pdu )
{
	setValueBrut(pdu);
	setValueCalcule();
}
//***********
void blocValSynch::trace()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n ** Bloc Val-Synch **");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Id-Val: %i\t Taille-Val: %i\t Taille bits: %i\t") %m_idVal %m_tailleValId %m_tailleValBit;
	if( m_useNumVoie )
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Voie: %i\t") %m_nVoie;

	traceVal();
}

// ******************* Bloc Asynch ********************************************************************************************
void blocValAsynch::decodePdu( PduIterator &pdu )
{
	try
	{		
		//valeur
		setValue(pdu);
	}
	catch( ErrorEndOfPdu )
	{
		throw ErrorEndOfPdu("blocValAsynch::decodePdu. Erreur fin Pdu" );
	}
}
//****************
void blocValAsynch::setValue( PduIterator &pdu )
{
	setValueBrut(pdu);
	setValueCalcule();
}
//****************
void blocValAsynch::trace()
{
	ULONG timeT = Interface::global().getLocalTime(m_timeT);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n ** Bloc Val-Asynch **");
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Id-Val: %i\t Taille-Val: %i\t Taille bits: %i\t") %m_idVal %m_tailleValId %m_tailleValBit;
	if( m_useNumVoie )
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Voie: %i\t") %m_nVoie;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " Taille-Inc: %i\t Incrément en sec: %l\t Date: %s\t") %m_tInc %m_inc %ctime((const time_t*)&timeT);

	traceVal();
}

// *********************** VAL ETAT ************************************************
void valEtat::decodePdu( PduIterator &pdu )
{
	try
	{
		m_enTeteValPtr = EnTeteValPtr( new enTeteValEtat() );

		m_enTeteValPtr->decodePdu( pdu );

		m_nbValParReleve = 1;

		SHORT tailleInfos = m_enTeteValPtr->getTailleInfos();
		while( tailleInfos > 0 )
		{
			BlocValPtr val = BlocValPtr( new blocValEtat() );
			val->decodePdu( pdu );

			val->setTimeT( m_enTeteValPtr->getDate() );

			m_vecBlocValPtr.push_back( val );

			USHORT decalBit = val->getTailleValBit();
			tailleInfos -= 6+4+decalBit;
		}
	}
	catch( ... )
	{
		throw;
	}
}
//****************
void valEtat::trace()
{
	m_enTeteValPtr->trace();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n <<< Valeur Etat >>>");
	std::vector< BlocValPtr >::iterator it;
	for( it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it)
	{
		(*it)->trace();
	}
}
//*************************************************************************
void valEtat::unsolicitedSend( unsigned short numSite, std::string callAdr )
{
	PDEVIO_SRV_READ pSrvRead;

	try
	{
		if( Interface::global().histoLastValue() )
		{
			std::ostringstream oss;
			std::vector< BlocValPtr >::iterator it;

			for( it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it)
			{
				oss.str("");
				oss << m_enTeteValPtr->getIdPeriph() << "_" << decodeTools::getAddress( (*it)->getIdVal() );

				Data data;
				data.address = oss.str();
				data.usType = (*it)->getDevioType();
				data.val = (*it)->getDevioValueCalcule();
				data.time = Interface::global().getLocalTime(m_enTeteValPtr->getDate());
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

			unsolicitedSendHistLastValue(numSite, callAdr);
		}
		else
		{
			unsigned short usLen = static_cast<unsigned short>(sizeof(DEVIO_SRV_READ) + (m_vecBlocValPtr.size()-1) * sizeof(DEVIO_SRV_OBJECT));

			pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
			memset(pSrvRead,0,usLen);
			
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), callAdr.c_str());
			pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), ADR_BLOC_INFO);
			pSrvRead->usBlocTypeIO = DEVIO_INPUT;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;

			pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
			pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

			std::ostringstream oss;
			size_t i=0;
			std::vector< BlocValPtr >::iterator it;
			for( i=0, it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it, ++i)
			{
				pSrvRead->sObject[i].usType = (*it)->getDevioType();
				pSrvRead->sObject[i].sValue = (*it)->getDevioValueCalcule();
				pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[i].sTime.ulTimeT = Interface::global().getLocalTime(m_enTeteValPtr->getDate());
				pSrvRead->sObject[i].usState = DEVIO_OK;

				//idPeriph_numInfo_(voie)
				oss.str("");
				oss << m_enTeteValPtr->getIdPeriph() << "_" << decodeTools::getAddress( (*it)->getIdVal() );
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), oss.str().c_str());

				pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[i].usState = DEVIO_OK;
			}

			pSrvRead->usNumberOfData = static_cast<USHORT>(m_vecBlocValPtr.size());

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
		throw ErrorEndOfPdu("Val-Etat::unsolicitedSend. Erreur fin Pdu" );
	}
}

// *********************** VAL SYNCHRONE  **************************************************
void valSynch::decodePdu( PduIterator &pdu )
{
	try
	{
		m_enTeteValPtr = EnTeteValPtr( new enTeteValSynch() );

		m_enTeteValPtr->decodePdu( pdu );

		USHORT valId = m_enTeteValPtr->getIdVal();

		USHORT tailleInfos = m_enTeteValPtr->getTailleInfos();

		std::vector<USHORT> lId,lVoie,lTaille;
		if( valId != 62 && valId != 63 )
		{
			m_nbValParReleve = 1;
		}
		else
		{
			m_nbValParReleve = m_enTeteValPtr->getTailleValId();

			for(size_t i=0; i != m_nbValParReleve; ++i )
			{
				USHORT val;
				pdu.get(val, 6);
				lId.push_back(val);
				
				tailleInfos -= 6;

				if(valId == 62)
				{
					pdu.get(val, 3);
					lVoie.push_back(val);

					tailleInfos -= 3;
				}
				pdu.get(val, 4);
				lTaille.push_back(val);

				tailleInfos -= 4;
			}
		}
		int pas=0;
		while( tailleInfos > 0 )
		{
			for(size_t i=0; i != m_nbValParReleve && tailleInfos > 0; ++i )
			{
				BlocValPtr val = BlocValPtr( new blocValSynch() );

				if( valId != 62 && valId != 63 )
				{
					val->setTailleValId( m_enTeteValPtr->getTailleValId() );
					val->setTailleValBit( m_enTeteValPtr->getTailleValBit() );
					val->setIdVal( m_enTeteValPtr->getIdVal() );
					val->setTimeT( m_enTeteValPtr->getDate()+pas );
					val->useNumVoie(false);
				}
				else
				{
					val->setTailleValId( lTaille[i] );
					val->setTailleValBit( decodeTools::tailleDonnee( lTaille[i] ) );
					val->useNumVoie(false);

					if(valId == 62)
					{
						val->useNumVoie(true);
						val->setNVoie( lVoie[i] );
					}
					val->setIdVal( lId[i] );
					val->setTimeT( m_enTeteValPtr->getDate()+pas );
				}	
				
				val->decodePdu( pdu );
				m_vecBlocValPtr.push_back( val );

				USHORT decalBit = val->getTailleValBit();
				tailleInfos -= decalBit;
			}
			pas += m_enTeteValPtr->getPas();
		}
	}
	catch( ... )
	{
		throw;
	}
}
//*******************
void valSynch::trace()
{
	m_enTeteValPtr->trace();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n <<< Valeur Synchrone >>>");
	std::vector< BlocValPtr >::iterator it;
	for( it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it)
	{
		(*it)->trace();
	}
}
//******************************************************************************
void valSynch::unsolicitedSend( unsigned short numSite, std::string callAdr )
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
		int pas=m_enTeteValPtr->getPas();
		size_t i=0;
		std::vector< BlocValPtr >::iterator it;
		for( i=0, it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it, ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));
			
			//Adr info - idPeriph_numInfo_(voie)
			oss.str("");
			oss << m_enTeteValPtr->getIdPeriph() << "_" << decodeTools::getAddress( (*it)->getIdVal() );
			if( (*it)->isUseNumVoie())
				oss << "-" << (*it)->getNVoie();
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);	
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = (*it)->getDevioType();
			sRecord.sValue = (*it)->getDevioValueCalcule();
			sRecord.sTime.ulTimeT = Interface::global().getLocalTime((*it)->getTimeT());
			//timeT += pas;

			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			if( Interface::global().histoLastValue()  )
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.val = sRecord.sValue;
				data.time = sRecord.sTime.ulTimeT;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}

		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}


	}
	else
		throw ErrorHisto("Val-Synch::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}
//val synchrone

// *********************  VAL ASYNCHRONE **********************************************************
void valAsynch::decodePdu( PduIterator &pdu )
{
	try
	{
		m_enTeteValPtr = EnTeteValPtr( new enTeteValAsynch() );

		m_enTeteValPtr->decodePdu( pdu );

		USHORT valId = m_enTeteValPtr->getIdVal();

		USHORT tailleInfos = m_enTeteValPtr->getTailleInfos();

		std::vector<USHORT> lId,lVoie,lTaille;
		if( valId != 62 && valId != 63 )
		{
			m_nbValParReleve = 1;
		}
		else
		{
			m_nbValParReleve = m_enTeteValPtr->getTailleValId();

			for(size_t i=0; i != m_nbValParReleve; ++i )
			{
				USHORT val;
				pdu.get(val, 6);
				lId.push_back(val);
				
				tailleInfos -= 6;

				if(valId == 62)
				{
					pdu.get(val, 3);
					lVoie.push_back(val);

					tailleInfos -= 3;
				}
				pdu.get(val, 4);
				lTaille.push_back(val);

				tailleInfos -= 4;
			}
		}
		
		time_t incinc=m_enTeteValPtr->getDate();
		while( tailleInfos > 0 )
		{
			//incrément tmp
			USHORT tInc;
			pdu.get(tInc,2);
			switch(tInc)
			{
			case 0:
				tInc=0;
				break;
			case 1:
				tInc=6;
				break;
			case 2:
				tInc=14;
				break;
			case 3:
				tInc=22;
				break;
			default:
				throw ErrorEndOfPdu("BlocValAsynch::decodePdu. Erreur taille incréments" );
				break;
			}
			ULONG inc;
			pdu.get(inc, tInc);

			tailleInfos -= 2+tInc;

			incinc += inc;
			for(size_t i=0; i != m_nbValParReleve && tailleInfos > 0; ++i )
			{
				BlocValPtr val = BlocValPtr( new blocValAsynch() );

				val->setTailleIncAsynch(tInc);
				val->setIncAsynch(inc);

				if( valId != 62 && valId != 63 )
				{
					val->setTailleValId( m_enTeteValPtr->getTailleValId() );
					val->setTailleValBit( m_enTeteValPtr->getTailleValBit() );
					val->setIdVal( m_enTeteValPtr->getIdVal() );
					val->setTimeT( incinc );
					val->useNumVoie(false);
				}
				else
				{
					val->setTailleValId( lTaille[i] );
					val->setTailleValBit( decodeTools::tailleDonnee( lTaille[i] ) );
					val->useNumVoie(false);

					if(valId == 62)
					{
						val->setNVoie( lVoie[i]);
						val->useNumVoie(true);
					}
					val->setIdVal( lId[i] );
					val->setTimeT( incinc );
				}
				

				val->decodePdu( pdu );

				m_vecBlocValPtr.push_back( val );

				USHORT decalBit = val->getTailleValBit();
				tailleInfos -= decalBit;
			}
		}
	}
	catch( ... )
	{
		throw;
	}		
}
//*******************
void valAsynch::trace()
{
	m_enTeteValPtr->trace();
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n\n <<< Valeur Asynchrone >>>");
	std::vector< BlocValPtr >::iterator it;
	for( it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it)
	{
		(*it)->trace();
	}
}
//**************************************************************************
void valAsynch::unsolicitedSend( unsigned short numSite, std::string callAdr )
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
		size_t i=0;
		std::vector< BlocValPtr >::iterator it;
		for( i=0, it=m_vecBlocValPtr.begin(); it != m_vecBlocValPtr.end(); ++it, ++i)
		{
			memset(&sRecord,0,sizeof(sRecord));
			
			//Adr info - idPeriph_numInfo_(voie)
			oss.str("");
			oss << m_enTeteValPtr->getIdPeriph() << "_" << decodeTools::getAddress( (*it)->getIdVal() );
			if( (*it)->isUseNumVoie() )
				oss << "-" << (*it)->getNVoie();
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
			strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_HISTO);	
			sRecord.usState = DEVIO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = (*it)->getDevioType();
			sRecord.sValue = (*it)->getDevioValueCalcule();
			//val déjà incrémentée dans le decode
			sRecord.sTime.ulTimeT = Interface::global().getLocalTime((*it)->getTimeT());

			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			if( Interface::global().histoLastValue() )
			{
				Data data;
				data.address = oss.str();
				data.usType = sRecord.usObjectType;
				data.val = sRecord.sValue;
				data.time = sRecord.sTime.ulTimeT;
				Interface::global().AddOrUpdateToHistoMap(numSite, data);
			}
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);

		if( Interface::global().histoLastValue() )
		{
			unsolicitedSendHistLastValue(numSite, callAdr);
		}
	}
	else
		throw ErrorHisto("Val-Asynch::unsolicitedSend. Erreur. DevIOStartHistoricalRecord");
}


//**********************       smsIjinus               ******************
void smsIjinus::decodePdu( PduIterator &pdu )
{
	try
	{
		pdu.get( m_version, 4);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n SMS-Ijinus Version : %i") %m_version;

		switch(m_version)
		{
		case 1:
			m_enTete = EnTeteSmsIjinusPtr( new enTeteSmsIjinusV1(m_version) );
			break;
		default:
			throw ErrorType("SMS-Ijinus::decodePdu. Erreur de Version %i ") %m_version;
			break;
		}
		
		m_enTete->decodePdu( pdu );
		
		// Gerer plusieurs Blocs dans un seul SMS
		while(pdu.getRemainingSize() > 6) //Taille minimale d'un Bloc est de 51 bits ( >  6*8 bits)
		{
			pdu.get( m_idBloc, 4);
			
			switch(m_idBloc)
			{
			case BLOC_ETAT:
				m_valeur.push_back( ValPtr( new valEtat() ));
				break;
			case BLOC_RELEVE_SYNCH:
				m_valeur.push_back(ValPtr( new valSynch() ));
				break;
			case BLOC_RELEVE_ASYNCH:
				m_valeur.push_back(ValPtr( new valAsynch() ));
				break;
			default:
				throw ErrorType("SMS-Ijinus::decodePdu. Erreur de Bloc %i ") %m_idBloc;
				break;
			}

			m_valeur.back()->decodePdu( pdu );
		}
	}
	catch( ... )
	{
		throw;
	}
	
}

//**************************************************
void smsIjinus::unsolicitedSend( std::string callAdr )
{
	try
	{
		if( m_enTete.get() )
		{
			m_enTete->trace();
			m_enTete->unsolicitedSendControlTable( callAdr );
		}

		for (size_t i=0; i < m_valeur.size(); ++i)
		{
			if( m_valeur[i].get() )
			{
				m_valeur[i]->trace();
				m_valeur[i]->unsolicitedSend(m_enTete->getNumSite(), callAdr);
			}
		}
		
	}
	catch( ... )
	{
		throw;
	}
}
//*********************
smsIjinus::~smsIjinus()
{
}

}}
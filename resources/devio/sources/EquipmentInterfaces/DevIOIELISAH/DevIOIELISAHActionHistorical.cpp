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
   #pragma warning( disable : 4786 4275 4251)
#endif

//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOIELISAHActionHistorical.h"
#include "DevIOIELISAHEquipments.h"

#include "DevIOIELISAH.h"
#include "DevIOIELISAHInterface.h"

#include <fstream>
#include <time.h>

VOID decomposeHoro(const std::string &val, _DEVIO_HISTO_RECORD &histoRecord);

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionHistorical
//-----------------------------------------------------------------------------
DevIOIELISAHActionHistorical::DevIOIELISAHActionHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
	BOOL getOnlyRecordStruct
	)
	: m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
{
	// adresses recues sous la forme: "[adr bloc][adr data]"
	for( int i = 0; i < m_historicalRequest->usNumberOfData; i++ )
	{
		std::string str = (char*)m_historicalRequest->sObject[i].aucAddress;
		size_t p = str.rfind( "[" );
		if( p )
		{
			str.erase( 0, p + 1 );
			if( str.length() )
			{
				str.erase( str.length() - 1 );
				m_addressHisto[str] = i;
			}
		}
	}
}

DevIOIELISAHActionHistorical::~DevIOIELISAHActionHistorical()
{
	DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
}

BOOL DevIOIELISAHActionHistorical::active()
{
	return m_active;
}

VOID DevIOIELISAHActionHistorical::clean( DevIOIELISAHEquipment & equipment, USHORT state )
{
	RaccrocherStation(equipment.getPort(), (long)NULL);

	if( DevIOTimerIsRunning( equipment.getTimerId() ) )
		equipment.timerStop();

	setState( state );
}

VOID DevIOIELISAHActionHistorical::start( DevIOIELISAHEquipment & equipment )
{
USHORT usErreur = DEVIO_OK;
	
	m_active = FALSE;

	usErreur = DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle );
	if(usErreur == DEVIO_OK)
	{
		if( equipment.connected() )
		{
			if( equipment.testPort( ) )
			{
				equipment.timerStart( );

				//appel de la dll
				equipment.collecte(GLISSANT, equipment.equipmentAddress(), m_historicalRequest->sHistorical.achIEContext, (char *)m_historicalRequest->aucParameters );

				m_active = TRUE;
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n COM Allready used !");
				usErreur = DEVIO_LINE_BUSY;
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical (equipment not connected)");
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}
	}
}

VOID DevIOIELISAHActionHistorical::processEvent( DevIOIELISAHEquipment & equipment, DevIOIELISAHEventHwnd & event )
{
USHORT usErreur=DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_RED, "\n processEvent " );

	DevIOScreenMsg(DEVIO_SCR_RED, "\n msg : %i ; param : %i ", event.getMessage(), event.getParam() );

	equipment.timerStop();

	switch( event.getMessage() )
	{
	case WM_COLLECT_FINISH:		
		switch( event.getParam() )
		{
		case ERROR_OK:	
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n readFile");
			readFile( equipment );
			setState(usErreur);
			break;
		case ERROR_APPEL_RTC:
		case ERROR_RTC_BLACKLISTED:
		case ERROR_FILEEXCEPTION:
		case ERROR_CPPEXCEPTION:
		case ERROR_SYSTEMEXCEPTION:
		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Erreur retour dll " );
			setState(DEVIO_NO_OK);
			break;
		}
		break;
	default:
		break;
	}

	m_active = FALSE;
}

VOID DevIOIELISAHActionHistorical::processEvent( DevIOIELISAHEquipment & equipment )
{		
}

VOID DevIOIELISAHActionHistorical::setState( USHORT usState )
{
	m_historicalRequest->usState = usState;
	DevIOGetTime( &m_historicalRequest->sTime );
}

VOID DevIOIELISAHActionHistorical::readFile( DevIOIELISAHEquipment & equipment )
{
std::string line,file,val,tmpDate,adr;
_DEVIO_HISTO_RECORD histoRecord;
BOOL b=FALSE;

	file = ".\\MESURES\\";
	file += equipment.getNomFic();
	file += ".RES";
	std::ifstream fichier( file.c_str() );
	if (fichier.good() )
	{
		int i;
		std::string::size_type curpos,endpos;
		while (std::getline(fichier, line))
		{
			memset( &histoRecord, 0, sizeof( _DEVIO_HISTO_RECORD ));
			curpos=0; i=0;
			do
			{
				endpos = line.find('\t', curpos);
				val=line.substr(curpos, endpos-curpos);
				switch(i)
				{
				case 0:
					//id info
					memset( &histoRecord.aucDataAddress, 0, DEVIO_LEN_ADDRESS + 1 );
					val.copy( (char*)histoRecord.aucDataAddress, DEVIO_LEN_ADDRESS );
					adr=val;
					break;
				case 1:
					//horo sous forme "2009-09-11 05:30:00"
					tmpDate=val;
					decomposeHoro(val, histoRecord);
					
					if(!b)
					{
						//On enregistre la dernière date (1er du fichier) dans les params d'histo pour la prochaine demande.
						val.replace(val.find_first_of(' '),1,"|");
						strncpy(m_historicalRequest->sHistorical.achIEContext, val.c_str(), sizeof(m_historicalRequest->sHistorical.achIEContext) );
						b=TRUE;
					}
					break;
				case 2:
					//val
					MapAddressHisto::iterator ii = m_addressHisto.find( adr );

					if( ii != m_addressHisto.end() )
					{
						switch( m_historicalRequest->sObject[ii->second].usType )
						{
						case DEVIO_DATA_BOOL:
							histoRecord.sValue.b = (BOOL)atoi( (char*)val.c_str() );
							break;
						case DEVIO_DATA_BYTE:
							histoRecord.sValue.by = (BYTE)val.c_str();
							break;
						case DEVIO_DATA_UCHAR:
							histoRecord.sValue.uc = (UCHAR)val.c_str();
							break;
						case DEVIO_DATA_CHAR:
							histoRecord.sValue.c = (CHAR)val.c_str();
							break;
						case DEVIO_DATA_USHORT:
							histoRecord.sValue.us = atoi( (char*)val.c_str() );
							break;
						case DEVIO_DATA_SHORT:
							histoRecord.sValue.s = atoi( (char*)val.c_str() );
							break;
						case DEVIO_DATA_UINT:
							histoRecord.sValue.ui = atol( (char*)val.c_str() );
							break;
						case DEVIO_DATA_INT:
							histoRecord.sValue.i = atol( (char*)val.c_str() );
							break;
						case DEVIO_DATA_ULONG:
							histoRecord.sValue.ul = atol( (char*)val.c_str() );
							break;
						case DEVIO_DATA_LONG:
							histoRecord.sValue.l = atol( (char*)val.c_str() );
							break;
						case DEVIO_DATA_FLOAT:
							histoRecord.sValue.f = atof( (char*)val.c_str() );
							break;
						case DEVIO_DATA_DOUBLE:
							histoRecord.sValue.d = (DOUBLE)atof( (char*)val.c_str() );
							break;
						default:
							break;
						}
					}
					break;
				}
				curpos = endpos + 1;
			} while (++i<3);
			DevIOSetHistoricalRecord( m_historicalHandle, histoRecord );
		}
	}
}

VOID decomposeHoro(const std::string &val, _DEVIO_HISTO_RECORD &histoRecord)
{
struct tm sTime;
std::string token,horo;
USHORT nbParam=0;
enum e_Horo{
e_annee,
e_mois,
e_jour,
e_heure,
e_min,
e_sec
};

	horo=val;
	memset( &sTime, 0, sizeof( sTime ));
	//horo sous forme "2009-09-11 05:30:00"
	char cars[] = {'-',' ',':'};
	while ( !horo.empty() )
	{
	  size_t pos = horo.find_first_of(cars);
	  if ( pos == std::string::npos )
	  {
		token = horo;
		horo = "";
	  }
	  else
	  {
		token = horo.substr( 0, pos );
		horo.erase( 0, pos + 1 );
		switch(nbParam++)
		{
		case e_annee:
			sTime.tm_year = atoi( (char*)token.c_str() ) - 1900;
		  break;
		case e_mois:
			sTime.tm_mon = atoi( (char*)token.c_str() ) - 1;
		  break;
		case e_jour:
			sTime.tm_mday = atoi( (char*)token.c_str() );
		  break;
		case e_heure:
			sTime.tm_hour = atoi( (char*)token.c_str() );
		  break;
		case e_min:
			sTime.tm_min = atoi( (char*)token.c_str() );
		  break;
		case e_sec:
			sTime.tm_sec = atoi( (char*)token.c_str() );
		  break;
		}
	  } 
	}
	histoRecord.sTime.ulTimeT = mktime( &sTime );
}
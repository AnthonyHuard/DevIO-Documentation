//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 4996)
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionHistorical.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOIEVT.h"
#include <time.h>
#include <fstream>

#if defined(HAS_DYNAZIP)
// Dynazip
#include "dunzdll.h"	// Fonction de décompression d'un fichier
#endif

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEVTActionHistorical
//-----------------------------------------------------------------------------
DevIOIEVTActionHistorical::DevIOIEVTActionHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
	BOOL getOnlyRecordStruct
	)
	: m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_numberOfHistoricalRecord( 0 )
	, m_udcnxHistorical( false )

{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::DevIOIEVTActionHistorical" );
	// adresses recues sous la forme: "[adr bloc][adr data]"
	for( int i = 0; i < m_historicalRequest->usNumberOfData; i++ )
	{
		std::string str = (char*)m_historicalRequest->sObject[i].aucAddress;
		size_t p = str.rfind( "][" );
		if( p > 1 && p + 3 < str.length() )
		{
			std::string s1 = str.substr(p + 2, str.length() - p - 3),
						s2 = str.substr(1, p - 1);
			m_addressHisto[str.substr(p + 2, str.length() - p - 3)] = std::make_pair(i, str.substr(1, p - 1));
		}
	}
}

DevIOIEVTActionHistorical::~DevIOIEVTActionHistorical()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::~DevIOIEVTActionHistorical" );
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, m_historicalRequest->usState );
	}

	m_addressHisto.clear();

	if( DevIOIEVTInterface::global().historicalUDCNX() )
	{
		// provoquer la deconnexion de l'equipement si demandé
		if( m_udcnxHistorical )
		{
			DevIOReqUnsollicitedCall( (PSZ)DevIOIEVTInterface::global().serverName().c_str(),
									  DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									  (PSZ)m_historicalRequest->sHeader.aucChannelInterface,
									  (PSZ)m_historicalRequest->sHeader.aucChannelAddress,
									  (PSZ)m_historicalRequest->aucEquipmentAddress,
									  (PSZ)m_historicalRequest->aucEquipmentCallAddress );
		}
	}
}

BOOL DevIOIEVTActionHistorical::active()
{
	return m_active;
}

VOID DevIOIEVTActionHistorical::clean()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::clean" );
	setState( DEVIO_EQUIPMENT_DISCONNECTION );

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, DEVIO_EQUIPMENT_DISCONNECTION);
	}

}
VOID DevIOIEVTActionHistorical::start( DevIOIEVTEquipment & equipment )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::start(%s)", equipment.equipmentAddress().c_str() );
	if( DevIOIEVTInterface::global().vtType() != VTTYPE_TAIGA
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_EWON
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_VTXML
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_LERNE
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_SCHNEIDER
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_MANG
		&& DevIOIEVTInterface::global().vtType() != VTTYPE_DTU2)
	{
		setState( DEVIO_NO_BD_REFRESH );
		m_active = FALSE;
		return ;
	}
	if( DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA)
	{
		m_csvFile=equipment.fileName();
		std::string strb  =(char*)m_historicalRequest->sHistorical.aucDirFileEquipment;
		size_t pos = m_csvFile.rfind("_")-1;
		size_t pos2 = m_csvFile.find_last_of("\\")+1;
		size_t sLen = (pos - pos2)+1;
		std::string F_Type = m_csvFile.substr(pos2,sLen);
		std::string CodeB =F_Type + "_H";
		
		if(F_Type != "A2" && F_Type != "ST" && F_Type != "PRES2" && F_Type != "APRES2" && F_Type !="LPRES2")
		{
			renameFileTaiga(m_csvFile, EXT_BAD);
			setState( DEVIO_NO_DATA );
			m_active = FALSE;
			return; 
		}	

		if(CodeB != strb)
		{
			setState( DEVIO_NO_BD_REFRESH );
			m_active = FALSE;
			return; 
		}
	}


	USHORT usErreur = DEVIO_OK;

	usErreur = DevIOStartHistoricalRecord( m_historicalRequest.data(), &m_historicalHandle );
	if(usErreur == DEVIO_OK)
	{
		if( equipment.connected() )
		{
			switch( DevIOIEVTInterface::global().vtType() )
			{
			case VTTYPE_EWON:
				usErreur = proceedEwon( equipment );
				break;
			case VTTYPE_SCHNEIDER:
				usErreur = proceedSchneider( equipment );
				break;
			case VTTYPE_TAIGA:
//				usErreur = proceedTaiga( equipment );
				break;
			case VTTYPE_MANG:
				usErreur = proceedMang( equipment );
				break;
			case VTTYPE_DTU2:
				usErreur = proceedDTU2( equipment );
				break;
			default:
				usErreur = proceedVTxml( equipment );
				break;
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical (equipment not connected)");
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}

	}

	if( usErreur != DEVIO_OK && DevIOIEVTInterface::global().vtType() !=VTTYPE_SCHNEIDER)
	{
		setState( usErreur );

		if( usErreur == DEVIO_ERROR_LOAD )
		{
			std::string renameFile = equipment.fileName();

			renameFile.erase( renameFile.length() - strlen( EXT_BUSY ));
			renameFile += EXT_ERROR;

			if( rename( equipment.fileName().c_str(), renameFile.c_str() ))
				DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 5: %s -> %s", equipment.fileName().c_str(), renameFile.c_str() );
			else
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 5: %s -> %s", equipment.fileName().c_str(), renameFile.c_str() );
			
			equipment.fileName( "" );
		}
	}

	m_active = FALSE;
}

VOID DevIOIEVTActionHistorical::proceedEwonHoro( std::string horo, time_t& ulTime )
{

	if( horo.substr( 2, 1 ) == "/" && horo.substr( 5, 1 ) == "/" && horo.substr( 10, 1 ) == " " &&
		horo.substr( 13, 1 ) == ":" && horo.substr( 16, 1 ) == ":" && horo.length() == 19)
	{
		struct tm sTime;
		memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = atoi( horo.substr( 0, 2 ).c_str());
		sTime.tm_mon = atoi( horo.substr( 3, 2 ).c_str()) - 1;
		sTime.tm_year = atoi( horo.substr( 6, 4 ).c_str()) - 1900;
		sTime.tm_hour = atoi( horo.substr( 11, 2 ).c_str());
		sTime.tm_min = atoi( horo.substr( 14, 2 ).c_str());
		sTime.tm_sec = atoi( horo.substr( 17, 2 ).c_str());
		sTime.tm_isdst = -1;
		ulTime = mktime( &sTime );
	}
	else
		ulTime = 0;

}

VOID DevIOIEVTActionHistorical::proceedEwonAlarm( DevIOIEVTEquipment & equipment, PUSHORT pusError )
{
bool firstLine = true;
_DEVIO_HISTO_RECORD histoRecord;

	// format fichier alarmes
	// "EventDate";"TagName";"Status";"Type";"UserAck";"Description"
	// ex: "24/10/2013 14:51:25";"ADSL";"ALM";"LVL";"";"Alarme ADSL"

	std::ifstream inputFile( equipment.fileName().c_str() );
	if( inputFile)
	{
		while( !inputFile.eof() )
		{
			char buf[255];
			inputFile.getline( buf, 255, '\n' );
			std::string line = buf;
			
			if( !firstLine )
			{
				if( line.length())
				{
					std::string list[6];
					int i = 0;
					size_t p = 0;

					while( p >= 0 && i < 5)
					{
						p = line.find( ";" );
						if( p > 0 )
						{
							list[i++] = line.substr( 0, p );
							line = line.substr( p + 1 );
						}
					}

					// verif si changement de valeur: l'acquittement ne change pas la valeur de l'alarme
					if( list[2].find( "ACK" ) <= list[2].length())
					{
						// ce ne sont pas des changement de valeur mais juste un status
					}
					else
					{
						memset( &histoRecord, 0, sizeof( _DEVIO_HISTO_RECORD ));
						histoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						strcpy( (char*)histoRecord.aucBlocAddress, "Histo" );
						//list[1].erase( 0, 1 ).erase( list[1].length() - 1);
						strcpy( (char*)histoRecord.aucDataAddress, list[1].substr( 1, list[1].length() - 2 ).c_str());
						proceedEwonHoro( list[0].substr(1, list[0].length() - 2), histoRecord.sTime.ulTimeT );
						histoRecord.usObjectType = DEVIO_DATA_BOOL;

						if( list[2].find( "RTN" ) <= list[2].length() || list[2].find( "END" ) <= list[2].length())
							histoRecord.sValue.b = false;
						else
							histoRecord.sValue.b = true; // "ALM"

						if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
							m_numberOfHistoricalRecord++;
					}
				}
			}
			else
				firstLine = false;

		}

		// termine: positionnement statut sur le nb d' enregistrements envoyes
		if( m_numberOfHistoricalRecord )
			setState( DEVIO_OK );
		else
			setState( DEVIO_NO_DATA);

	}
}

VOID DevIOIEVTActionHistorical::proceedEwonHisto( DevIOIEVTEquipment & equipment, PUSHORT pusError, std::string data )
{
bool firstLine = true;
_DEVIO_HISTO_RECORD histoRecord;

	// format fichier historiques (échantillons ou evenements)
	// "TimeInt";"TimeStr";"IsInitValue";"Value";"IQuality"
	// ex: 1383664565;"05/11/2013 15:16:05";0;1;3

	std::ifstream inputFile( equipment.fileName().c_str() );
	if( inputFile)
	{
		while( !inputFile.eof() )
		{
			char buf[255];
			inputFile.getline( buf, 255, '\n' );
			std::string line = buf;
			
			if( !firstLine )
			{
				if( line.length())
				{
					std::string list[5];
					int i = 0;
					size_t p = 0;

					while( p >= 0 && i < 5)
					{
						p = line.find( ";" );
						if( p > 0 )
						{
							list[i++] = line.substr( 0, p );
							line = line.substr( p + 1 );
						}
					}
					memset( &histoRecord, 0, sizeof( _DEVIO_HISTO_RECORD ));
					histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					strcpy( (char*)histoRecord.aucBlocAddress, "Histo" );
					strcpy( (char*)histoRecord.aucDataAddress, data.c_str() );
					proceedEwonHoro( list[1].substr(1, list[1].length() - 2), histoRecord.sTime.ulTimeT );
					histoRecord.usObjectType = DEVIO_DATA_USHORT;
					histoRecord.sValue.us = (USHORT)atoi( list[3].c_str());
					if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
						m_numberOfHistoricalRecord++;
				}
			}
			else
				firstLine = false;
		}
		// termine: positionnement statut sur le nb d' enregistrements envoyes
		if( m_numberOfHistoricalRecord )
			setState( DEVIO_OK );
		else
			setState( DEVIO_NO_DATA);
	}
}

USHORT DevIOIEVTActionHistorical::proceedEwon( DevIOIEVTEquipment & equipment )
{
USHORT usError = DEVIO_OK;

	// nom des fichiers historiques: Histo_<adresse>_<nom entité>_<timeT>.eWON.txt
	// nom des fichiers alarmes: Alarm_<adresse>_<timeT>.eWON.txt
	// determine le type de fichier
	std::string name = equipment.fileName().c_str();
	size_t p =  name.rfind( "Histo_" );
	if( p < name.length())
	{
		if( strcmp( (char*)m_historicalRequest->sHistorical.aucDirFileEquipment, "Histo" ) == 0 )
		{
			name.erase( 0, p + strlen( "Histo_" ));
			p = name.find( "_" );
			if( p < name.length())
			{
				name.erase( 0, p + 1 );
				p = name.rfind( "_" );
				if( p < name.length())
				{
					name.erase( p );
					proceedEwonHisto( equipment, &usError, name );
				}
			}

			// demande deconnexion a la fin
			m_udcnxHistorical = true;
		}
		else
			setState( DEVIO_NO_DATA);
	}
	else
	{
		p = name.rfind( "Alarm_" );
		if( p < name.length())
		{
			if( strcmp( (char*)m_historicalRequest->sHistorical.aucDirFileEquipment, "Alarm" ) == 0 )
			{
				proceedEwonAlarm( equipment, &usError );
				
				// demande deconnexion a la fin
				m_udcnxHistorical = true;
			}

			else
				setState( DEVIO_NO_DATA);
		}
		else
		{
			//fichier qui ne nous concerne pas
			usError = DEVIO_ILLEGAL;
		}
	}


return usError;
}

USHORT DevIOIEVTActionHistorical::proceedTaiga( DevIOIEVTEquipment & equipment )
{
	USHORT usError = DEVIO_OK;
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::proceedTaiga(%s)", equipment.equipmentAddress().c_str() );	
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process csv file: %s", m_csvFile.c_str());

	try
	{
		readCSVFileTaiga(m_csvFile);
		proceedTaigaHisto(m_csvFile);
		usError = DEVIO_OK;
		m_active =false;
	
	}
	catch( taigaReadFileError &e)
	{
		renameFileTaiga(m_csvFile, EXT_ERROR);//EXT_ERREAD
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
		usError = DEVIO_NO_OK;
		m_active =false;
		
	}
	catch( ErrorHisto &e)
	{
		renameFileTaiga(m_csvFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
		usError = DEVIO_NO_OK;
		m_active =false;
	
	}
	catch( ... )
	{
		renameFileTaiga(m_csvFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ProcessDecodingFile:: Erreur : %s !!") %m_csvFile;
		usError = DEVIO_NO_OK;
		m_active =false;
		
	}

	setState( usError );

	return usError;
}

USHORT DevIOIEVTActionHistorical::proceedSchneider( DevIOIEVTEquipment & equipment )
{
USHORT usError = DEVIO_OK;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::proceedSchneider(%s)", equipment.equipmentAddress().c_str() );	
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process csv file: %s", m_csvFile.c_str());
	std::string name = equipment.fileName().c_str();
	std::string m_zipFile = name;
	if( decodeFileNameSchneider(name))
	{
		if(FileUNZipEXternal(const_cast<char*>(m_zipFile.c_str()), const_cast<char*>(m_exctractDirectory.c_str()) ))
#if defined(HAS_DYNAZIP)
			usError = FileUNZip(pszZipFile, pszDestination);
#else
			usError = DEVIO_SYSTEM_ERROR;
#endif

		if (usError == DEVIO_OK)
		{
			try
			{
				readCSVFileSchneider(m_csvFile);
				proceedSchneiderHisto(m_zipFile);
				usError = DEVIO_OK;
			}
			catch( DecodeErrorSchneider &e)
			{
				renameFileSchneider(m_csvFile, EXT_ERROR);
				renameFileSchneider(m_zipFile, EXT_ERROR);
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
				usError = DEVIO_NO_OK;
				// demande deconnexion a la fin
				m_udcnxHistorical = true;
			}
			catch( ReadFileErrorSchneider &e)
			{
				renameFileSchneider(m_csvFile, EXT_ERROR);
				renameFileSchneider(m_zipFile, EXT_ERROR);
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
				usError = DEVIO_NO_OK;
				// demande deconnexion a la fin
				m_udcnxHistorical = true;
			}
			catch( ErrorHisto &e)
			{
				renameFileSchneider(m_csvFile, EXT_ERROR);
				renameFileSchneider(m_zipFile, EXT_ERROR);
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
				usError = DEVIO_NO_OK;
				// demande deconnexion a la fin
				m_udcnxHistorical = true;
			}
			catch( ... )
			{
				renameFileSchneider(m_csvFile, EXT_ERROR);
				renameFileSchneider(m_zipFile, EXT_ERROR);
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ProcessDecodingFile:: Erreur : %s !!") %m_csvFile;
				usError = DEVIO_NO_OK;
				// demande deconnexion a la fin
				m_udcnxHistorical = true;
			}
		}
	}

return usError;
}
VOID DevIOIEVTActionHistorical::proceedSchneiderHisto(std::string m_zipFile)
{
	_DEVIO_HISTO_RECORD histoRecord;
	recordMap lastValues;	

	for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
	{
		std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
		size_t p = str.rfind( "][" );
		if( p > 1 && p + 3 < str.length() )
		{
			std::string DataAddress = str.substr(p + 2, str.length() - p - 3),
						BlocAddress = str.substr(1, p - 1);
			if(DataAddress.find(":")!= std::string::npos)
			{	
				if (m_histData.size() == 0 )
				{
					throw ErrorHisto("\n proceedSchneiderHisto: Error No Data");
					return;
				}

				if(BlocAddress!="BLOC_H")
				{
					throw ErrorHisto("\n proceedSchneiderHisto: Bloc address invalid (%s). ")%BlocAddress.c_str();
					return;
				}
					
				for( size_t i=0; i < m_histData.size(); ++i)
				{
					for( std::map<std::string, DataSchneider>::iterator it=m_histData[i].begin(); it!=m_histData[i].end(); ++it)
					{
						std::string dataAdr = it->first.c_str();
						std::vector<std::string> vAdresseData;
						DevIOIEVTInterface::global().tokenize( vAdresseData, DataAddress, ":" );
						if(vAdresseData[0]!=dataAdr)
							continue;
						
						memset(&histoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
						strcpy(reinterpret_cast<char*>(histoRecord.aucDataAddress), DataAddress.c_str());
						strcpy((PSZ)histoRecord.aucBlocAddress,BlocAddress.c_str());	
						histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;
						bool ok = false;

						if (!ok)
						{
							DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_LONG));
							USHORT status = test << it->second.value;
							if (status == DEVIO_OK)
							{
								DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(histoRecord.usObjectType), histoRecord.sValue);
								histoRecord.usState = devioValue << binary_Schneider(test.value().l, vAdresseData[1]);
								if (histoRecord.usState == DEVIO_OK)
								{				
									ok = true;
								}
							}
							
							if(!ok)
							{
								histoRecord.sValue.l = 0;
								histoRecord.usState = DEVIO_NO_OK;
							}

							histoRecord.sTime.ulTimeT = static_cast<ULONG>(it->second.ulTimeT);
							if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
							{
								m_numberOfHistoricalRecord++;
								lastValues[DataAddress].usState = histoRecord.usState;
								lastValues[DataAddress].sValue = histoRecord.sValue;
								lastValues[DataAddress].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
							}
						}
					}
				}
			}
			else
			{
				if (m_histData.size() == 0 )
				{
					throw ErrorHisto("\n proceedSchneiderHisto: Error No Data");
					return;
				}

				if(BlocAddress!="BLOC_H")
				{
					throw ErrorHisto("\n proceedSchneiderHisto: Bloc address invalid (%s). ")%BlocAddress.c_str();
					return;
				}

				for( size_t i=0; i < m_histData.size(); ++i)
				{
					for( std::map<std::string, DataSchneider>::iterator it=m_histData[i].begin(); it!=m_histData[i].end(); ++it)
					{
						std::string dataAdr = it->first.c_str();
						if(DataAddress!=dataAdr)
							continue;

						memset(&histoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
						strcpy(reinterpret_cast<char*>(histoRecord.aucDataAddress), DataAddress.c_str());
						strcpy((PSZ)histoRecord.aucBlocAddress,BlocAddress.c_str());	
						histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;

						DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(histoRecord.usObjectType), histoRecord.sValue);
						histoRecord.usState = devioValue << it->second.value;

						histoRecord.sTime.ulTimeT = static_cast<ULONG>(it->second.ulTimeT);
						if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
						{
							m_numberOfHistoricalRecord++;
							lastValues[DataAddress].usState = histoRecord.usState;
							lastValues[DataAddress].sValue = histoRecord.sValue;
							lastValues[DataAddress].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
						}		
					}
				}
			}
		}	
	}

	if(!lastValues.empty())
	{	
		for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string DataAddress = str.substr(p + 2, str.length() - p - 3),
							BlocAddress = str.substr(1, p - 1);
					m_historicalRequest->sObject[j].sValue = lastValues[DataAddress].sValue;
					m_historicalRequest->sObject[j].sTime.ulTimeT= lastValues[DataAddress].sTime.ulTimeT;
					m_historicalRequest->sObject[j].usState=lastValues[DataAddress].usState; 	
			}				
		}
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
		setState( DEVIO_OK );
	else
		setState( DEVIO_NO_DATA);

	// termine: Rename file
	renameFileSchneider(m_csvFile, EXT_END);
	renameFileSchneider(m_zipFile, EXT_END);
}

USHORT DevIOIEVTActionHistorical::proceedMang( DevIOIEVTEquipment & equipment )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::proceedMang(%s)", equipment.equipmentAddress().c_str() );
	m_csvFile = equipment.fileName().c_str();
	if(!DevIOIEVTFileMang::decodeFileName(m_csvFile, m_equipmentAdress))
	{
		DevIOIEVTFileMang::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	}
	
	if(!DevIOIEVTFileMang::readCSVFile(m_csvFile, m_historicalMangData, equipment))
	{
		DevIOIEVTFileMang::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	
	}

	if(!proceedMangHisto())
	{
		DevIOIEVTFileMang::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}

bool DevIOIEVTActionHistorical::proceedMangHisto()
{
	_DEVIO_HISTO_RECORD histoRecord;
	recordMap lastValues;	

	if (m_historicalRequest->usNumberOfData == 0)
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,"\nNo Data");
		return false;
	}
			
	for (DevIOIEVTFileMang::vfileData::iterator i = m_historicalMangData.begin(); i != m_historicalMangData.end(); i++)
	{	
		for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string dataAddress = str.substr(p + 2, str.length() - p - 3),
							blocAddress = str.substr(1, p - 1);
					
				if(i->address != dataAddress)
					continue;

				memset(&histoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
				strcpy(reinterpret_cast<char*>(histoRecord.aucDataAddress), dataAddress.c_str());
				strcpy((PSZ)histoRecord.aucBlocAddress,blocAddress.c_str());	
				histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;
				histoRecord.sTime.ulTimeT = static_cast<ULONG>(i->ulTimeT);

				USHORT usLengthMax = 0, usObjectType = 0;
				if (histoRecord.usObjectType == DEVIO_DATA_STRING)
				{
					usLengthMax = m_historicalRequest->sObject[j].sValue.sBuffer.usLengthMax;
					usObjectType = m_historicalRequest->sObject[j].sValue.sBuffer.usObjectType;
				}

				if(!DevIOIEVTFileMang::stringToDevioValue(i->value, histoRecord.usObjectType, usLengthMax, usObjectType, histoRecord.sValue, histoRecord.usState, m_arrayMemory))
					return false;

				if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
				{
					m_numberOfHistoricalRecord++;
					lastValues[dataAddress].usState = histoRecord.usState;
					lastValues[dataAddress].sValue = histoRecord.sValue;
					lastValues[dataAddress].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
				}
			}
		}
	}

	if(!lastValues.empty())
	{	
		for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string DataAddress = str.substr(p + 2, str.length() - p - 3),
							BlocAddress = str.substr(1, p - 1);
					m_historicalRequest->sObject[j].sValue = lastValues[DataAddress].sValue;
					m_historicalRequest->sObject[j].sTime.ulTimeT= lastValues[DataAddress].sTime.ulTimeT;
					m_historicalRequest->sObject[j].usState=lastValues[DataAddress].usState; 	
			}	
						
		}
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
		setState( DEVIO_OK );
	else
		setState( DEVIO_NO_DATA);

	// termine: Rename file
	DevIOIEVTFileMang::renameFile(m_csvFile, EXT_END);
	return true;
}

USHORT DevIOIEVTActionHistorical::proceedDTU2( DevIOIEVTEquipment & equipment )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::proceedDTU2(%s)", equipment.equipmentAddress().c_str() );
	m_csvFile = equipment.fileName().c_str();
	std::string siteName = "";
	if(!DevIOIEVTFileDTU2::decodeFileName(m_csvFile, m_equipmentAdress, siteName))
	{
		DevIOIEVTFileDTU2::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	}
	
	if(!DevIOIEVTFileDTU2::readCSVFile(m_csvFile, m_historicalDTU2Data, m_equipmentAdress, siteName))
	{
		DevIOIEVTFileDTU2::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	
	}

	if(!proceedDTU2Histo())
	{
		DevIOIEVTFileDTU2::renameFile(m_csvFile, EXT_ERROR);
		// demande deconnexion a la fin
		m_udcnxHistorical = true;
		return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}

bool DevIOIEVTActionHistorical::proceedDTU2Histo()
{
	_DEVIO_HISTO_RECORD histoRecord;
	recordMap lastValues;	
	if (m_historicalRequest->usNumberOfData == 0)
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,"\nNo Data");
		return false;
	}
			
	for (DevIOIEVTFileDTU2::vfileData::iterator i = m_historicalDTU2Data.begin(); i != m_historicalDTU2Data.end(); i++)
	{	
		for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string dataAddress = str.substr(p + 2, str.length() - p - 3),
							blocAddress = str.substr(1, p - 1);
					
				if(i->address != dataAddress)
					continue;

				memset(&histoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
				strcpy(reinterpret_cast<char*>(histoRecord.aucDataAddress), dataAddress.c_str());
				strcpy((PSZ)histoRecord.aucBlocAddress,blocAddress.c_str());	
				histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				histoRecord.usObjectType = m_historicalRequest->sObject[j].usType;
				histoRecord.sTime.ulTimeT = static_cast<ULONG>(i->ulTimeT);

				USHORT usLengthMax = 0, usObjectType = 0;
				if (histoRecord.usObjectType == DEVIO_DATA_STRING)
				{
					usLengthMax = m_historicalRequest->sObject[j].sValue.sBuffer.usLengthMax;
					usObjectType = m_historicalRequest->sObject[j].sValue.sBuffer.usObjectType;
				}

				if(!DevIOIEVTFileMang::stringToDevioValue(i->value, histoRecord.usObjectType, usLengthMax, usObjectType, histoRecord.sValue, histoRecord.usState, m_arrayMemory))
					return false;

				if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
				{
					m_numberOfHistoricalRecord++;
					lastValues[dataAddress].usState = histoRecord.usState;
					lastValues[dataAddress].sValue = histoRecord.sValue;
					lastValues[dataAddress].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
				}
			}
		}
	}

	if(!lastValues.empty())
	{	
		for( int j = 0; j < m_historicalRequest->usNumberOfData; j++ )
		{
			std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
			size_t p = str.rfind( "][" );
			if( p > 1 && p + 3 < str.length() )
			{
				std::string DataAddress = str.substr(p + 2, str.length() - p - 3),
							BlocAddress = str.substr(1, p - 1);
					m_historicalRequest->sObject[j].sValue = lastValues[DataAddress].sValue;
					m_historicalRequest->sObject[j].sTime.ulTimeT= lastValues[DataAddress].sTime.ulTimeT;
					m_historicalRequest->sObject[j].usState=lastValues[DataAddress].usState; 	
			}					
		}
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
		setState( DEVIO_OK );
	else
		setState( DEVIO_NO_DATA);

	// termine: Rename file
	DevIOIEVTFileDTU2::renameFile(m_csvFile, EXT_END);
	return true;
}

USHORT DevIOIEVTActionHistorical::proceedVTxml( DevIOIEVTEquipment & equipment )
{
	USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::proceedVTxml(%s)", equipment.equipmentAddress().c_str() );
	xmlNode *pXmlRootNode = equipment.getRootNode();

	if( pXmlRootNode )
	{
		usErreur = xmlParseTransmitter( equipment, pXmlRootNode );

		// termine: positionnement statut sur le nb d' enregistrements envoyes
		if( usErreur != DEVIO_OK )
			setState( usErreur );
		else if( m_numberOfHistoricalRecord != 0 )
			setState( DEVIO_OK );
		else
			setState( DEVIO_NO_DATA);
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error XML Get Root Element in file: %s", equipment.fileName().c_str() );
		usErreur = DEVIO_ERROR_LOAD;
	}

	return usErreur;
}
//*************************** READ FILE CSV ************************************************************************
void DevIOIEVTActionHistorical::readCSVFileSchneider(const std::string &filePath)
{
/*	Exemple du fichier CSV:

Linge 1		Gateway Name;Gateway SN;Gateway IP Address;Gateway MAC Address;Device Name;Device Local ID;Device Type ID;Device Type Name;Logging Interval;Historical Intervals
Linge 2		ComX200_F951A8;DN15075SE000078;10.159.204.83;00:00:00:00:00:00;ATV12;Resource-3;CustomModel_2;CustomModel_2;1;22
Linge 3		
Linge 4		;;;Topic ID1;Topic ID2;Topic ID3;Topic ID4;Topic ID5;Topic ID6;Topic ID7
Linge 5		;;;;;;;;;
Linge 6	
Linge 7		Error;UTC Offset (minutes);Local Time Stamp;customId_Total drive operating time (h);customId_Estimated motor current (A);customId_Output velocity (rpm);customId_Main voltage (V);customId_Estimated motor frequency (Hz);customId_Output power monitoring (%);customId_ETA ()
Linge 8		0;0;03-03-2016 10:38:00;995;0,30000000000000004;1500;234;50;8;1079
Linge 9		0;0;03-03-2016 10:39:00;995;0,30000000000000004;1500;234;50;7;1079
Linge 10	0;0;03-03-2016 10:40:00;995;0,30000000000000004;1050;233;35;4;1079
Linge 11	0;0;03-03-2016 10:41:00;995;0,30000000000000004;1050;235;35;5;1079
Linge 12	0;0;03-03-2016 10:42:00;995;0,30000000000000004;1050;234;35;5;1079
Linge 13	0;0;03-03-2016 10:43:00;995;0;0;235;0;0;51
Linge 14	0;0;03-03-2016 10:44:00;995;0;0;234;0;0;51
Linge 15	0;0;03-03-2016 10:45:00;995;0;0;235;0;0;51 */

	size_t numLine = 0;
	std::vector<std::string> vDataAddress;
	std::vector<std::string> vTopicId;
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Read CSV file: %s", filePath.c_str());
	std::ifstream inputFile( filePath.c_str(),std::ifstream::in);
	
	if( inputFile.good() )
	{
		while (inputFile.good() )
		{
			std::string line;
			std::getline(inputFile, line);
			numLine += 1;

			if (!inputFile.good())
				return;
			// Ligne des Topic Ids
			if( numLine == 7 )
			{
				std::replace(line.begin(), line.end(), ' ', '_');
				DevIOIEVTInterface::global().tokenize( vTopicId, line, ";" );
				for( size_t i=0; i<vTopicId.size(); ++i )
				{
					std::string sName = vTopicId[i];

					size_t found = sName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_");

					while(found != std::string::npos)
					{
						sName.replace(found,1,"_");
						found = sName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_");
					}

					sName.erase(0, sName.find_first_not_of('_')); //Supprimer les "_" du début
					sName.erase(sName.find_last_not_of('_')+1);  // Supprimer les "_" de la fin
					vDataAddress.push_back(sName);
				}		
			}

			//Lignes des historiques 
			if( numLine >= 8 )
			{
				std::map<std::string, DataSchneider> mapData;
				std::vector<std::string> vFields;
				DevIOIEVTInterface::global().tokenize( vFields, line, ";" );
				getData(vDataAddress, vFields, mapData);
				m_histData.push_back(mapData);

			}
		}
	}
	else
		throw ReadFileErrorSchneider("\n Read CSV file Error in: (%s)") % filePath.c_str();
}

VOID DevIOIEVTActionHistorical::processEvent( DevIOIEVTEquipment & equipment )
{		
	// Rien, pas d'action vers l'équipement
}

VOID DevIOIEVTActionHistorical::setState( USHORT usState )
{
	m_historicalRequest->usState = usState;
	DevIOGetTime( &m_historicalRequest->sTime );
}

USHORT DevIOIEVTActionHistorical::xmlParseTransmitter(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeTransmitter)
{
//	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::xmlParseTransmitter(%s)", equipment.equipmentAddress().c_str() );
	USHORT usError = DEVIO_NO_OK;
	if (pXmlNodeTransmitter->type != XML_ELEMENT_NODE || pXmlNodeTransmitter->name != DevIO::kit::isolat1ToUTF8( XML_NODE_TRANSMITTER ))
		return DEVIO_NO_OK;

	for( xmlNode *psNode = pXmlNodeTransmitter->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		usError = xmlParseHistory(equipment, psNode);
		/*if (usError != DEVIO_NOT_FOUND)
			return usError;*/
	}

	return usError;
}

USHORT DevIOIEVTActionHistorical::xmlParseHistory(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeHistory)
{
	//DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::xmlParseHistory(%s)", equipment.equipmentAddress().c_str() );
	if (pXmlNodeHistory->type != XML_ELEMENT_NODE || pXmlNodeHistory->name != DevIO::kit::isolat1ToUTF8( XML_NODE_HISTORIC ))
		return DEVIO_NO_OK;

	xmlChar* prop = xmlGetProp( pXmlNodeHistory, BAD_CAST XML_ATTRIBUT_H_ADDRESS );
	if (prop == 0)
		return DEVIO_NOT_FOUND;

	DevIO::kit::XmlString xmlAddress = prop;
	xmlFree( prop );
	/*if( xmlAddress != m_historicalRequest->sHistorical.aucDirFileEquipment )
		return DEVIO_NOT_FOUND;*/

	prop = xmlGetProp( pXmlNodeHistory, BAD_CAST XML_ATTRIBUT_H_TYPE );
	DevIO::kit::XmlString xmlType = prop;
	xmlFree( prop );

	USHORT usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE_ALARM;
	if( xmlType == BAD_CAST HISTO_TYPE_VT_MEASURE_ALARM )
		usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE_ALARM;
	else if( xmlType == BAD_CAST HISTO_TYPE_VT_MEASURE )
		usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	else if( xmlType == BAD_CAST HISTO_TYPE_VT_ALARM )
		usRecordType = HISTO_RECORD_TYPE_ALARM;

	for( xmlNode *psNode = pXmlNodeHistory->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		USHORT usError = xmlParseData(equipment, psNode, usRecordType);
		if (usError != DEVIO_OK)
			return usError;
	}

	return DEVIO_OK;
}

USHORT DevIOIEVTActionHistorical::xmlParseData(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeData, USHORT usRecordType)
{
//	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTActionHistorical::xmlParseData(%s)", equipment.equipmentAddress().c_str() );
	if (pXmlNodeData->type != XML_ELEMENT_NODE || pXmlNodeData->name != DevIO::kit::isolat1ToUTF8( XML_NODE_DATA ))
		return DEVIO_NO_OK;

	// adresse
	xmlChar* prop = xmlGetProp( pXmlNodeData, BAD_CAST XML_ATTRIBUT_D_ADDRESS );
	std::string xmlAddress = (char*)prop;
	xmlFree( prop );

	_DEVIO_HISTO_RECORD histoRecord;
	memset(&histoRecord, 0, sizeof _DEVIO_HISTO_RECORD);

	histoRecord.usRecordType = usRecordType;
	histoRecord.usState = DEVIO_OK;

	xmlAddress.copy( (char*)histoRecord.aucDataAddress, DEVIO_LEN_ADDRESS );

	// horodatage
	prop = xmlGetProp( pXmlNodeData, (PUCHAR)XML_ATTRIBUT_D_TIMESTAMP );
	DevIO::kit::XmlString xmlString = prop;
	xmlFree( prop );

	char achHistoTimestampFormat[] = HISTO_TIMESTAMP_FORMAT;
	
	if( xmlString.length() == strlen( achHistoTimestampFormat ))
	{
		if(( xmlString[HISTO_OFFSET_MONTH] == achHistoTimestampFormat[HISTO_OFFSET_MONTH] )
		&& ( xmlString[HISTO_OFFSET_DAY] == achHistoTimestampFormat[HISTO_OFFSET_DAY] )
		&& ( xmlString[HISTO_OFFSET_HOUR] == achHistoTimestampFormat[HISTO_OFFSET_HOUR] )
		&& ( xmlString[HISTO_OFFSET_MINUTE] == achHistoTimestampFormat[HISTO_OFFSET_MINUTE] )
		&& ( xmlString[HISTO_OFFSET_SECOND] == achHistoTimestampFormat[HISTO_OFFSET_SECOND] ))
		{
			struct tm	sTime;
			memset( &sTime, 0, sizeof( sTime ));
			sTime.tm_year = atoi( (char*)xmlString.c_str() ) - 1900;
			sTime.tm_mon = atoi( (char*)&xmlString[HISTO_OFFSET_MONTH + 1] ) - 1;
			sTime.tm_mday = atoi( (char*)&xmlString[HISTO_OFFSET_DAY + 1] );
			sTime.tm_hour = atoi( (char*)&xmlString[HISTO_OFFSET_HOUR + 1] );
			sTime.tm_min = atoi( (char*)&xmlString[HISTO_OFFSET_MINUTE + 1] );
			sTime.tm_sec = atoi( (char*)&xmlString[HISTO_OFFSET_SECOND + 1] );
			sTime.tm_isdst = -1;
			histoRecord.sTime.ulTimeT = static_cast<ULONG>(mktime( &sTime ));
		}
		else
			histoRecord.sTime.ulTimeT = 0;
	}

	// type de donnee (xml)
	prop = xmlGetProp( pXmlNodeData, (PUCHAR)XML_ATTRIBUT_D_TYPE );
	xmlString = prop;
	xmlFree( prop );
	USHORT usObjectTypeXml = DEVIO_DATA_STRING;

	if( xmlString == BAD_CAST DATA_TYPE_VT_BOOL )
		usObjectTypeXml = DEVIO_DATA_BOOL;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_INT8 )
		usObjectTypeXml = DEVIO_DATA_CHAR;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_UINT8 )
		usObjectTypeXml = DEVIO_DATA_UCHAR;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_INT16 )
		usObjectTypeXml = DEVIO_DATA_SHORT;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_UINT16 )
		usObjectTypeXml = DEVIO_DATA_USHORT;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_INT32 )
		usObjectTypeXml = DEVIO_DATA_LONG;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_UINT32 )
		usObjectTypeXml = DEVIO_DATA_ULONG;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_FLOAT32 )
		usObjectTypeXml = DEVIO_DATA_FLOAT;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_FLOAT64 )
		usObjectTypeXml = DEVIO_DATA_DOUBLE;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_CHAR )
		usObjectTypeXml = DEVIO_DATA_CHAR;
	else if( xmlString == BAD_CAST DATA_TYPE_VT_STRING )
		usObjectTypeXml = DEVIO_DATA_STRING;

	xmlString = DevIO::kit::isolat1ToUTF8( (char*)xmlNodeGetContent( pXmlNodeData ));

	MapAddressHisto::iterator ii = m_addressHisto.find( xmlAddress );

	if( ii != m_addressHisto.end() )
	{
		strcpy( (char*)histoRecord.aucBlocAddress, ii->second.second.c_str() );

		switch( m_historicalRequest->sObject[ii->second.first].usType )
		{
		case DEVIO_DATA_BOOL:
			histoRecord.sValue.b = (BOOL)atoi( (char*)xmlString.c_str() );
			break;
		case DEVIO_DATA_BYTE:
			histoRecord.sValue.by = (BYTE)xmlString.c_str();
			break;
		case DEVIO_DATA_UCHAR:
			histoRecord.sValue.uc = (UCHAR)xmlString.c_str();
			break;
		case DEVIO_DATA_CHAR:
			histoRecord.sValue.c = (CHAR)xmlString.c_str();
			break;
		case DEVIO_DATA_USHORT:
			histoRecord.sValue.us = static_cast<USHORT>(atoi( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_SHORT:
			histoRecord.sValue.s = static_cast<SHORT>(atoi( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_UINT:
			histoRecord.sValue.ui = static_cast<UINT>(atol( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_INT:
			histoRecord.sValue.i = static_cast<INT>(atol( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_ULONG:
			histoRecord.sValue.ul = static_cast<ULONG>(atol( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_LONG:
			histoRecord.sValue.l = atol( (char*)xmlString.c_str() );
			break;
		case DEVIO_DATA_FLOAT:
			histoRecord.sValue.f = static_cast<FLOAT>(atof( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_DOUBLE:
			histoRecord.sValue.d = static_cast<DOUBLE>(atof( (char*)xmlString.c_str() ));
			break;
		case DEVIO_DATA_ARRAY:
			histoRecord.sValue.sBuffer.usLengthMax = m_historicalRequest->sObject[ii->second.first].sValue.sBuffer.usLengthMax;
			histoRecord.sValue.sBuffer.pvData = const_cast<unsigned char *>(xmlString.c_str());
			histoRecord.sValue.sBuffer.usLength = static_cast<USHORT>(xmlString.length());
			histoRecord.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			break;
		case DEVIO_DATA_STRING:
			{
				std::string sValue = DevIO::kit::UTF8Toisolat1(xmlString);
				size_t wLength = MultiByteToWideChar(CP_UTF8, 0, sValue.c_str(), (int)sValue.length(), 0, 0);
				std::wstring wBuf(wLength, L'\0');
				MultiByteToWideChar(CP_UTF8, 0, sValue.c_str(), (int)sValue.length(), &wBuf[0], (int)wBuf.length());

				histoRecord.sValue.sBuffer.usLengthMax = m_historicalRequest->sObject[ii->second.first].sValue.sBuffer.usLengthMax;
				histoRecord.sValue.sBuffer.usLength = wcslen(wBuf.c_str())*sizeof(USHORT);
				histoRecord.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				histoRecord.sValue.sBuffer.pvData = m_historicalRequest->sObject[ii->second.first].sValue.sBuffer.pvData;
				memcpy ( histoRecord.sValue.sBuffer.pvData, wBuf.c_str(), histoRecord.sValue.sBuffer.usLength);
			}
			break;
		default:
			break;
		}

		histoRecord.usObjectType = m_historicalRequest->sObject[ii->second.first].usType;

		USHORT usError = DevIOSetHistoricalRecord( m_historicalHandle, histoRecord );
		if( usError == DEVIO_OK )
			m_numberOfHistoricalRecord++;
	}

	return DEVIO_OK;
}
time_t DevIOIEVTActionHistorical::proceedSchneiderHoro(IN const std::string &date, IN int localOffset)
{
	// Format	: dd-mm-yy hh:mm:ss 
	// Exemple	: 03-03-2016 10:38:00

	if( date.length() != 19 )
		throw DecodeErrorSchneider("\n Unknown date format in : (%s)") % m_csvFile.c_str();

	int year, month, day, hh, mm, ss;
	struct tm when = {0};
	struct tm gm = {0};
	time_t ulTime = 0;
	int offset = 0;

	sscanf(date.c_str(), "%d-%d-%d %d:%d:%d", &day, &month, &year, &hh, &mm, &ss);

	when.tm_year = year -1900;
	when.tm_mon = month-1;
	when.tm_mday = day;
	when.tm_hour = hh;
	when.tm_min = mm;
	when.tm_sec = ss;

	TIME_ZONE_INFORMATION timeZoneInfos;
	GetTimeZoneInformation(&timeZoneInfos);


	ulTime = mktime(&when) - localOffset*60 - timeZoneInfos.Bias*60;
	return ulTime;
}

void DevIOIEVTActionHistorical::getData(IN const std::vector<std::string>& vTopicId, IN const std::vector<std::string>& Fields,OUT std::map<std::string, DataSchneider>& mapData)
{

	if( vTopicId.size() != Fields.size() )
		throw DecodeErrorSchneider("\n Size headers Error in : (%s)") % m_csvFile.c_str();

	USHORT Error = 0;;
	time_t ulTimeT = 0;
	int offset = 0;

	for( size_t i = 0; i<vTopicId.size(); ++i )
	{
		//colonne du code d'erreur
		if( i == 0 )
		{
			if(!StringToValueSchneider<USHORT>(Fields[i].c_str(), Error) )
				throw DecodeErrorSchneider("\n Impossible to get Error header in : (%s)") % m_csvFile.c_str();

		}

		// colonne de l'offset de la date
		if( i == 1 )
		{
			if(!StringToValueSchneider<int>(Fields[i].c_str(), offset) )
				throw DecodeErrorSchneider("\n Impossible to get Offset header in : (%s)") % m_csvFile.c_str();
		}

		// colonne de la date dd-mm-yy hh:mm:ss 
		if( i == 2 )
		{
			ulTimeT = proceedSchneiderHoro(Fields[i], offset);
		}
		
		// colonnes des valeurs
		if( i >= 3 )
		{
			DataSchneider data;
			data.error = Error;
			data.ulTimeT = ulTimeT;
			data.address = vTopicId[i];
			data.value = Fields[i];
			std::replace(data.value.begin(), data.value.end(), ',', '.'); // Remplacer les "," par des "." Exemple : 12,6 ---> 12.6
			mapData.insert(std::pair<std::string, DataSchneider>(vTopicId[i], data));
			
		}
	}
}

void DevIOIEVTActionHistorical::renameFileSchneider(const std::string &pathFile, std::string extension)
{
	std::string renameFile;
	renameFile = pathFile;
	renameFile.erase( pathFile.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(pathFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
	else
	{
		if( extension != EXT_END )
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
	}
}
bool DevIOIEVTActionHistorical::decodeFileNameSchneider(std::string m_zipFile)
{
	std::string fileName;
	std::size_t found = m_zipFile.rfind("\\");

	if( found != std::string::npos )
	{
		fileName = m_zipFile.substr(found+1);
		m_exctractDirectory = m_zipFile.substr(0,found);
		m_exctractDirectory += "\\";
		m_exctractDirectory += TEMP_DIRECTORY;
	}
	else
		return false;

	found = fileName.rfind("_");

	if( found != std::string::npos )
	{
		m_equipmentAdress = fileName.substr(0,found);
	}

	found = fileName.find(EXT_BUSY);

	if( found != std::string::npos )
	{
		fileName.replace(found, strlen( EXT_BUSY ), EXT_CSV);
		m_csvFile = m_exctractDirectory;
		m_csvFile += "\\";
		m_csvFile += fileName;
		return true;
	}

	return  false;
}
#if defined(HAS_DYNAZIP)
USHORT DevIOIEVTActionHistorical::FileUNZip( PSZ pszZipFile, PSZ pszDestination )
{
USHORT usError = DEVIO_OK;
UNZIPCMDSTRUCT  ucs;
int result = 0;
DWORD dwTickCount;

	ucs.unzipStructSize = sizeof(UNZIPCMDSTRUCT);	//(int) Size of the UNZIPCMDSTRUCT structure, in bytes.
	ucs.function = UNZIP_EXTRACT;	//(int) Operation you want dunzip() to perform. Values can be:
									// 0 - NO_OPERATION - No operation performed. 	
									// 1 - UNZIP_COUNTALLZIPMEMBERS  - Returns total number of items in the ZIP file.                    
									// 2 - UNZIP_GETNEXTZIPINFO - Retrieves information about the next item in a ZIP file and places it in a ZIPINFO structure.     
									// 3 - UNZIP_COUNTNAMEDZIPMEMBERS -  Retrieves the number of items in a ZIP file that match one of the file specifications in lpszFilespec.
									// 4 - UNZIP_GETNEXTNAMEDZIPINFO - Retrieves information about the next item in a ZIP file that matches lpszFilespec and places it in a ZIPINFO structure.       
									// 5 - UNZIP_GETCOMMENTSIZE - Retrieves the number of characters in the comment of a ZIP file.  
									// 6 - UNZIP_GETCOMMENT - Retrieves a comment string from a ZIP file.            
									// 7 - UNZIP_GETINDEXEDZIPINFO - Retrieves information about an item in a ZIP file.
									// 8 - UNZIP_EXTRACT - Extracts selected items from a ZIP file to the directory specified by lpszDestination.
									// 9 - UNZIP_FILETOMEM - Extracts a portion of the selected item and writes it to memory.
									// 10 - UNZIP_MEMTOMEM – Uncompresses a stream of data in memory and provides the uncompress data to your application as a stream in memory.
									// 11 - UNZIP_FILETOMEM_STREAM - Extracts an item (or portion of an item) from a ZIP file and provides the uncompressed data to your application as a stream in memory. 
	ucs.lpszZIPFile = (LPSTR)pszZipFile;	//(LPSTR)  Points to string containing full file spec of ZIP file (eg. C:\SPORTS\RUN.ZIP).
	ucs.zInfo = (ZIPINFO FAR *)NULL;	//(FAR *)  Application-provided far pointer to an instance of a ZIPINFO structure. 
	ucs.lpszFilespec = (LPSTR)"*.*";	//(LPSTR)  Points to zero-terminated string containing list of filespecs to match for extraction, each separated by one space.  You can include wildcards in filename or extension,  eg., ABC\JOG.* "SPORTS FANS\RUN.PCX" *.HLP. (Don't use with index.)  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	ucs.index = -1;	//(int) Integer identifying unique item in ZIP file (0  to n-1).  (Don't use with lpszFilespec.)
	ucs.lpszDestination = (LPSTR)pszDestination;	//(LPSTR)  Points to zero-terminated string specifying the destination drive and path for extraction   (eg. C:\SPORTS\). 
	ucs.freshenFlag = (BOOL)FALSE;	//(BOOL)  True - only select items modified more recently than their corresponding files in  destination directory (lpszDestination); False - select any item.  (Don't use with updateFlag.)
	ucs.updateFlag = (BOOL)FALSE;	//(BOOL)  True - only select new items or items more recent than their corresponding files in the destination directory (lpszDestination).   False - select any item.  (Don't use with freshenFlag.)
	ucs.overWriteFlag = (BOOL)TRUE;	//(BOOL)  True - OK to overwrite files w/o warning;   False - confirm before overwriting. 
	ucs.quietFlag = (BOOL)TRUE;	//(BOOL)  True - suppress most messages displayed by DLL; False  - show messages.
	ucs.testFlag = (BOOL)FALSE;	//(BOOL)  True - test mode (like extraction, but files not written);  False  - normal mode.
	ucs.noDirectoryNamesFlag = (BOOL)FALSE;	//(BOOL)  True - ignore stored path information;   False - append any stored path information to the destination subdirectory, followed by the filename.
	ucs.recurseFlag = (BOOL)TRUE;	//(BOOL)  True - recurse down directory path;  False - no recurse.
	ucs.noDirectoryItemsFlag = (BOOL)FALSE;	//(BOOL)  True - if an item is a directory (instead of a file), don't select it,   False - can select any item, even directory items.
	ucs.lpMinorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Minor Status Callback procedure which DLL calls at regular intervals during extraction of each item.  Allows progress indicator for each item.
	ucs.lpMinorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Minor Status Callback procedure.
	ucs.lpMajorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Major Status Callback Procedure which DLL calls as extraction of each item begins.   Allows progress indicator during multiple item extraction.
	ucs.lpMajorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Major Status Callback procedure.
	ucs.returnCount = 0;	//(int)  Value returned corresponds to counted number of zip items or string chars.
	ucs.lpszReturnString = (LPSTR)NULL;	//(LPSTR)  Application provided pointer to string in which DLL will place ZIP file comment.
	ucs.bDiagnostic = (BOOL)FALSE;	//(BOOL)  True - record operations to log file (DYNAZIP.LOG ); False - no log file. 
	ucs.bLF2CRLFFlag = (BOOL)FALSE;	//(BOOL)  True - each lone line feed character (LF) is changed to a carriage return/line feed (CRLF) when file is extracted;  False - no changes made during extraction.
	ucs.decryptFlag = (BOOL)FALSE;	//(BOOL)  True - Decrypt selected items using password pointed to by lpszDecryptCode;  False -  no decryption attempted. 
	ucs.lpszDecryptCode = (LPSTR)NULL;	//(LPSTR)  Points to string containing password (up to 65 chars) used if decryptFlag is True.
	ucs.lpMessageDisplay = (FARPROC)NULL;	//(FARPROC)  Far address of Message Display callback procedure that DLL calls when a message will be displayed or an event requires operator intervention.  
	ucs.lpMessageDisplayData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Message Display callback procedure.
	ucs.wUnzipSubOptions = USO_OVERWRITE_RO;	//(WORD) "OR" any of the following suboptions:
												// USO_OVERWRITE_RO
												// USO_MINORCANCEL
												// USO_EXTERNALPROG
												// USO_EXTPROGCANCEL
												// USO_IGNORELONGNAMES
												// USO_MANGLELONGNAMES
												// USO_FORCEREMOVEABLE 
												// USO_LOGZIPRESULTS 
	ucs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;	//
	ucs.lResv2 = 0;	//(long)  Reserved for future use.  Set to zero (0).
	ucs.lpRenameProc = (FARPROC)NULL;	//(FARPROC)  Far address of Rename callback procedure that DLL calls when it is about to unzip an item to a file.  Allows changes to filename, date, time, & attributes.
	ucs.lpRenameUserData = (void FAR *)NULL;	//(void FAR *)  Long value to be passed unmodified to Rename callback procedure.
	ucs.lpszExtProgTitle = (LPSTR)NULL;	//(LPSTR)  Points to string containing custom title for external progress monitor window.
	ucs.lpMemBlock = (void FAR *)NULL;	//(void FAR *)  Points to beginning location of block of memory for extracting item to memory.
	ucs.lMemBlockSize = 0;	//(long)  Size of block of memory (starting at lpMemBlock) to which an item is extracted.
	ucs.lStartingOffset = 0;	//(long)  Offset, in bytes, within ZIP file item from which file-to-memory extract begins.

	dwTickCount = GetTickCount();
	result = dunzip( (UNZIPCMDSTRUCT FAR *)&ucs );
	dwTickCount = GetTickCount() - dwTickCount;

	if( result)
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nERROR UNZipping files %d (INternal)", result );
		usError = DEVIO_SYSTEM_ERROR;
	}

return( usError );
}
#endif
int DevIOIEVTActionHistorical::FileUNZipEXternal(PSZ pszZipFile, PSZ pszDestination)
{
	int error = -1;

	// la commande externe est elle parametree ?
	std::string commande = DevIOIEVTInterface::global().cmd();
	if (!commande.length())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\nERROR UNZipping command not found");
		return error;
	}

	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	CHAR achCmd[1000];
	DWORD dw;
	DWORD dwTickCount;

	sprintf(achCmd, commande.c_str(), pszZipFile, pszDestination);
	DevIOScreenMsg(DEVIO_SCR_GREEN, "\nCommand line: '%s'", achCmd);

	memset(&si, 0, sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);

	DevIOScreenMsg(DEVIO_SCR_GREEN, "\nStart UNZipping files %s", pszZipFile);
	dwTickCount = GetTickCount();
	if (CreateProcess(NULL, achCmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi))
	{
		DWORD dwReturn = WaitForSingleObject(pi.hProcess, INFINITE);
		dwTickCount = GetTickCount() - dwTickCount;

		switch (dwReturn)
		{
		case WAIT_OBJECT_0:
			if (GetExitCodeProcess(pi.hProcess, &dw))
			{
				error = dw;
			}
			else
			{
				dw = GetLastError();
			}
			break;

		case WAIT_ABANDONED:
		default:
			dw = dwReturn;
			break;
		}

		if (error)
			DevIOScreenMsg(DEVIO_SCR_RED, "\nERROR UNZipping files %lu (EXternal)", dw);
		else
			DevIOScreenMsg(DEVIO_SCR_GREEN, "\nUNZipping files in %lu ms %s", dwTickCount, pszZipFile);
	}
	else
	{
		dw = GetLastError();
	}
	
	return error;
}

std::string fErrtimeStamp(){
	std::ostringstream ostr;
	time_t errTs = time(NULL);
	ostr << errTs; 
    std::string Tstamp = ostr.str(); 
	return Tstamp;
}
//***************************** rename fichier TAIGA ********************************************************

void DevIOIEVTActionHistorical::renameFileTaiga(std::string &pathFile, std::string extension)
{
	std::string renameFile,ErrRename;
	renameFile = pathFile;
	renameFile.erase( pathFile.length() - strlen( EXT_BUSY ));
	ErrRename = renameFile;
	renameFile += extension;

	//if(!MoveFileEx(pathFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	if(rename(pathFile.c_str(),renameFile.c_str()))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
		if( extension == EXT_END )
		{
			ErrRename += "-";
			ErrRename += fErrtimeStamp();
			ErrRename += EXT_END;
			rename(pathFile.c_str(),ErrRename.c_str());
		}
	
	}	
	else
	{
		if( extension == EXT_END )
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
		else
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
	}
}
//***************************** reformate l'horodatage TAIGA -> ISO *******************************************
time_t DevIOIEVTActionHistorical::formatDTtaiga(const std::string &datep1, const std::string &datep2)
{
	//format brut :[yyyymmdd][hh:mm:ss]
	std::string date = datep1+datep2;
	struct tm when = {0};
	time_t ulTime = 0;
	int year = atoi(datep1.substr(0,4).c_str());	when.tm_year = year-1900;
	int month = atoi(datep1.substr(4,2).c_str());	when.tm_mon = month-1;
	int day = atoi(datep1.substr(6,2).c_str());		when.tm_mday = day;
	int hh = atoi(datep2.substr(0,2).c_str());		when.tm_hour = hh;
	int mm = atoi(datep2.substr(3,2).c_str());		when.tm_min = mm;
	int ss = atoi(datep2.substr(6,2).c_str());		when.tm_sec = ss;

	TIME_ZONE_INFORMATION timeZoneInfos;
	GetTimeZoneInformation(&timeZoneInfos);

	ulTime = mktime(&when) - timeZoneInfos.Bias * 60;
	return ulTime;
}

//*************************** READ FILE CSV TAIGA *************************************************************
void DevIOIEVTActionHistorical::readCSVFileTaiga(const std::string &filePath)
{
	std::vector<std::string> FieldDatas;
	USHORT pos,pos2;
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Read CSV file: %s", filePath.c_str());
	std::ifstream inputFile( filePath.c_str(),std::ifstream::in);
	std::string strdat;
	
	if( inputFile.good() )
	{
		while (!inputFile.eof() )
		{
			std::string line;
			std::getline(inputFile, line);
			line += ";";
			if(line.size()<=2)
				return;							
			while (line.size()>1)
			{
				pos = line.find_first_of(";");
				strdat=line.substr(0,pos);
				pos2 = strdat.find_first_not_of(" ");
				if(pos2>=0 && pos2< strdat.size())
				{
					strdat.erase(0,pos2);
				}
				FieldDatas.push_back(strdat);
				line.erase(0,pos+1);
			}
			m_histDataTaiga.push_back(FieldDatas);
			FieldDatas.clear();
		}
		inputFile.close();		
	}
	else
		throw taigaReadFileError("\n Read CSV file Taiga Error in: (%s)") % filePath.c_str();
}

//********************************** Strings Header	& datatype TAIGA ***************************************************************
void DevIOIEVTActionHistorical::getdataHdr(std::string &filetype)
{
	m_HeaderData.clear();m_dataTypes.clear();
	m_CodeBlocHisto="BAD_FILE";m_NbCols=0;m_Blocname="";m_pd=0;m_pt=0;
	if(filetype=="APRES2")
	{
		m_HeaderData.push_back("Code_Equ");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Code_Al_Pres");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Etat_Alarme_Pres");
		m_dataTypes.push_back(DEVIO_DATA_BOOL);
		m_HeaderData.push_back("Date");
		m_dataTypes.push_back(DEVIO_DATA_LONG);
		m_HeaderData.push_back("Heure");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_NbCols = 4;	
		m_CodeBlocHisto = "APRES2_H";
		m_Blocname = "Histo_Alarm_Pression";
		m_pd = 3; m_pt = 4;
	}
	if(filetype=="PRES2")
	{
		m_HeaderData.push_back("Code_Equ");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Date");
		m_dataTypes.push_back(DEVIO_DATA_LONG);
		m_HeaderData.push_back("Time");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("P_Moy_bar");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("P_Max_bar");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("P_Min_bar");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_NbCols = 5;
		m_CodeBlocHisto = "PRES2_H";
		m_Blocname = "Histo_Pressions";
		m_pd = 1; m_pt = 2;
	}
	if(filetype=="LPRES2")
	{
		m_HeaderData.push_back("Code_Equ");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Date");
		m_dataTypes.push_back(DEVIO_DATA_LONG);
		m_HeaderData.push_back("Time");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Press_bar");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_NbCols = 3;
		m_CodeBlocHisto = "LPRES2_H";
		m_Blocname = "Histo_Val_Pressions";
		m_pd = 1; m_pt = 2;
	}
	if(filetype=="A2")
	{
		m_HeaderData.push_back("Code_Equ");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Code_Origine");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Etat_Alarme");
		m_dataTypes.push_back(DEVIO_DATA_BOOL);
		m_HeaderData.push_back("Date");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Heure");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_NbCols = 4;
		m_CodeBlocHisto = "A2_H";
		m_Blocname = "Histo_Evenements";
		m_pd = 3;  m_pt = 4;
	}
	if(filetype=="ST")
	{	
		m_HeaderData.push_back("Code_Equ");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Soft_Version");
		m_dataTypes.push_back(DEVIO_DATA_STRING);
		m_HeaderData.push_back("Energie_restante");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("Tension_Pile");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("Niveau_Max_dbm");
		m_dataTypes.push_back(DEVIO_DATA_SHORT);
		m_HeaderData.push_back("Niveau_Qual_ASU");
		m_dataTypes.push_back(DEVIO_DATA_SHORT);
		m_HeaderData.push_back("Periode_Aquisition_sec");
		m_dataTypes.push_back(DEVIO_DATA_USHORT);
		m_HeaderData.push_back("Seuil_Haut");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("Seuil_Bas");
		m_dataTypes.push_back(DEVIO_DATA_DOUBLE);
		m_HeaderData.push_back("Pression_de_service");
		m_dataTypes.push_back(DEVIO_DATA_USHORT);
		m_NbCols = 9;
		m_CodeBlocHisto = "ST_H";
		m_Blocname = "Histo_Status";
		m_pd = 0;  m_pt = 0;
	}
		
}
VOID DevIOIEVTActionHistorical::proceedTaigaHisto(std::string m_csvFile)
{
	_DEVIO_HISTO_RECORD histoRecord;
	DevIOTime now = DevIOTime::now();
	recordMap lastValues;
	size_t pos = m_csvFile.rfind("_")-1;
	size_t pos2 = m_csvFile.find_last_of("\\")+1;
	size_t sLen = (pos - pos2)+1;
	std::string F_Type = m_csvFile.substr(pos2,sLen);
	getdataHdr(F_Type);
	DEVIO_OBJECT_NUMBER ReqDataNumber = m_historicalRequest->usNumberOfData;
	size_t fd = 0;
	bool ad = false;
	USHORT pT;
	std::string AdresseData;

	if (m_histDataTaiga.size() )
	{

		USHORT hisSize = m_histDataTaiga.size()-1;
		for( size_t i=0; i <= hisSize; ++i)
		{
			std::vector<std::string> strData;
			strData = m_histDataTaiga[i];
			
			for( unsigned short k=1; k<=m_NbCols; ++k)
			{	
				if(k!=m_pd && k!=m_pt)
				{
					ad = false;
					
					for(size_t j = 0; j<= ReqDataNumber ; ++j)
					{
						std::string str = (char*)m_historicalRequest->sObject[j].aucAddress;
						if(m_CodeBlocHisto == "A2_H" || m_CodeBlocHisto == "APRES2_H"){
							 fd = str.find(strData[1]);
						}else{
							 fd = str.find(m_HeaderData[k]);
						}
						if(fd>0 && fd < str.size()){ad = true;j= ReqDataNumber;}
						
					}
					if(ad == true)
					{
						if(m_CodeBlocHisto == "A2_H" || m_CodeBlocHisto == "APRES2_H")
						{
							AdresseData = strData[1];
							pT = 2;
						}
						else
						{
							AdresseData = m_HeaderData[k];
							pT = k;
						}	
								
						char buffer [100];
						memset(&histoRecord,0,sizeof(_DEVIO_HISTO_RECORD));
						strcpy(reinterpret_cast<char*>(histoRecord.aucDataAddress), AdresseData.c_str());
						strcpy((PSZ)histoRecord.aucBlocAddress,m_CodeBlocHisto.c_str());
						if(m_dataTypes[k]==DEVIO_DATA_BOOL)
						{
							histoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
						else
						{
							histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						}
						histoRecord.usObjectType = m_dataTypes[pT];
						DevIO::kit::RefValue dValue( static_cast<e_DEVIO_Objects>(m_dataTypes[pT]),histoRecord.sValue );
						USHORT status = dValue << strData[pT];
						
						if(m_dataTypes[pT] == DEVIO_DATA_STRING)
						{
							histoRecord.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
							histoRecord.sValue.sBuffer.usLength = 0 ;
							histoRecord.sValue.sBuffer.usLengthMax = 100;
							histoRecord.sValue.sBuffer.pvData =  buffer;
						}
						
						histoRecord.usState = dValue<<strData[pT];
		
						if(m_pd==1)
						{
							histoRecord.sTime.ulTimeT= formatDTtaiga(strData[1],strData[2]);
						}
						if(m_pd==3)
						{
							histoRecord.sTime.ulTimeT =formatDTtaiga(strData[3],strData[4]);
						}
						if(m_pd==0)
						{
							histoRecord.sTime = now;
						}

						if( DevIOSetHistoricalRecord( m_historicalHandle, histoRecord ) == DEVIO_OK )
						{
							m_numberOfHistoricalRecord++;
							lastValues[AdresseData].usState = histoRecord.usState;
							lastValues[AdresseData].sValue = histoRecord.sValue;
							lastValues[AdresseData].sTime.ulTimeT = histoRecord.sTime.ulTimeT;
						}
					}//	if(ad == true)
				}//if(k!=m_pd && k!=m_pt)

				if(m_CodeBlocHisto == "A2_H" || m_CodeBlocHisto == "APRES2_H")
				{
					k =	m_NbCols;	
				}

			}//for( unsigned short k=1; k<=m_NbCols; ++k)
		}//for( size_t i=0; i <= hisSize; ++i)
	}//if (m_histDataTaiga.size() )
	else
	{
		throw ErrorHisto("\n SendHistory. Error No Data");
	}
	// termine: positionnement statut sur le nb d' enregistrements envoyes
	if( m_numberOfHistoricalRecord )
	{
		setState( DEVIO_OK );
	}
	else
	{
		setState( DEVIO_NO_DATA);
	}
	renameFileTaiga(m_csvFile, EXT_END);
}

}}
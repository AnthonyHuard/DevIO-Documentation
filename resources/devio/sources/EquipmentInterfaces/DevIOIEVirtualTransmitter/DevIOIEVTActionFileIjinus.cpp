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

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionFileIjinus.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTActionConnect class
//-----------------------------------------------------------------------------
DevIOIEVTActionFileIjinus::DevIOIEVTActionFileIjinus( std::string ijinusFile, std::string &equipmentAdresse )
	: m_ijinusFile( ijinusFile ),
	m_equipmentAdress( equipmentAdresse),
	m_active( TRUE ),
	m_http(false)
{

}

DevIOIEVTActionFileIjinus::DevIOIEVTActionFileIjinus(std::map<std::string, std::string> query)
	: m_query(query),
	m_equipmentAdress(query["name"]),
	m_active(TRUE),
	m_http(true)
{
	std::stringstream id(query["requestId"]);
	id >> m_requestId;
}

BOOL DevIOIEVTActionFileIjinus::active()
{
	return m_active;	
}

void IjinusToTime(_DEVIO_TIME& dt)
{
	time_t ulTime = dt.ulTimeT;
	struct tm* ts = gmtime(&ulTime), t;
	if (ts != 0)
	{
		t = *ts;
		t.tm_isdst = -1; // La version 64bit ajuste l'heure si tm_isdst == 0
		ulTime = mktime(&t);
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Illegal timestamp : %lu (corrected : %lu)") % dt.ulTimeT% ulTime;

	dt.ulTimeT = ulTime;
}

VOID DevIOIEVTActionFileIjinus::start (DevIOIEVTEquipment & equipment )
{
	equipment.connected( TRUE );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process Ijinus file: %s", m_ijinusFile.c_str());
	std::string trame = getPduFromeFile();
	PduIterator pdu(trame);
	try
	{
		pdu.get( m_idFile, 1);

		switch(m_idFile)
			{
			// ***********                FILE TYPE = 5 ou FILE TYPE = 7               *******************
			case 5:
			case 7:
				{
					//*************** Id Periph << Prefix(5 octet)-Suffix(3cotets) >> **********************
					std::string prefixIdPeriph;															//**
					unsigned short suffixIdPeriph;														//**
					std::ostringstream oss;		// C'est écrit nulle part dans la doc j'ai deviné ^^	//**
																										//**
					pdu.get( prefixIdPeriph, 5); //Prefix												//**
					pdu.get( suffixIdPeriph, 3); // Suffix												//**
					oss << prefixIdPeriph << "-" << std::setfill('0') << std::setw(8) << suffixIdPeriph;//**
					m_idPeriph = oss.str();
					m_equipmentAdress =m_idPeriph;	
					//**************************************************************************************

					pdu.get( m_nbrData, 1); // Nombre de données par Relevé
					pdu.get( m_delai, 4); // Delai entre chaque relevé
					pdu.get( m_nbrMaxReleve, 4); // Nombre Maximum de Relevé
					pdu.get( m_nbrReleve, 4); // Nombre de Relevé présents dans le fichier
					pdu.get( m_indiceReleve, 4); // L'indice de Relevé
					pdu.get( m_decalageReleve, 4); //Décalage entre les Relevés
					pdu.get( m_dateFile, 4); //Date de création de fichier

					unsigned short nbData =0;
					unsigned short j=0;
					unsigned short k =0;
					unsigned long tailleDate = 0;
					unsigned long dateVal = m_dateFile;
					std::vector<USHORT> idVal, tailleVal, nVoie;
					std::vector<ULONG> timeVal;

					while ( nbData < m_nbrData )
					{	
						USHORT idData, sizeData, numVoie;
						pdu.get(idData,1);

						//NumVoie pour les fichiers de type 7
						if( m_idFile == 7)
						{
							pdu.get(numVoie, 1);	
						}

						pdu.get(sizeData, 2);
		
						if( nbData == 0 && m_delai == 0) // 1ére donnée est une date
						{
							tailleDate = sizeData;
						}
						else
						{
							idVal.push_back(idData);
							tailleVal.push_back(sizeData);

							if ( m_indiceReleve != 0)
								timeVal.push_back( m_dateFile + ((m_decalageReleve)*(m_delai/1000)) );
							else
								timeVal.push_back( m_dateFile );

							if( m_idFile == 7 )
								nVoie.push_back(numVoie);
						}
						nbData++;
					}

					do
					{
						m_timeVal.insert(m_timeVal.begin(), timeVal.begin(), timeVal.end());
						m_idVal.insert(m_idVal.begin(), idVal.begin(), idVal.end());
						m_tailleValId.insert(m_tailleValId.begin(), tailleVal.begin(), tailleVal.end());

						if( m_idFile == 7)
						{
							m_nVoie.insert(m_nVoie.begin(), nVoie.begin(), nVoie.end());
						}
						j++;	
					}while(j < m_nbrReleve);

					for ( j=0; j < m_nbrReleve*m_nbrData ; j++)
					{
						if ( m_delai != 0 )
						{
							if( (j) % m_nbrData == 0 && j != 0 )
							{
								dateVal += m_delai/1000;
							}
							m_timeVal[j] = dateVal;
							decodeTools::setValueBrut( pdu, m_idVal[j], m_tailleValId[j], m_devioTypeBrut , m_valueBrut );	
						}
						else
						{
							if( (j) % m_nbrData == 0 || j == 0 )
							{
								k++;
								pdu.get(dateVal, tailleDate);
							}
							else
							{
								m_timeVal[j-k] = dateVal;
								decodeTools::setValueBrut( pdu, m_idVal[j-k], m_tailleValId[j-k], m_devioTypeBrut , m_valueBrut );
							}	
						}	
					}
					if( strcmp(m_equipmentAdress.c_str(), equipment.equipmentAddress().c_str()) != 0 )
					{
						throw ErrorType("\nFILE-Ijinus::IdPeriph (%s) dont match with equipment Directory (%s)") %m_equipmentAdress %equipment.equipmentAddress() ;
					}
					else
					{
						decodeTools::setValueCalcule(m_devioTypeBrut, m_valueBrut, m_tailleValId, m_idVal, m_devioType , m_valueCalcule);
						trace();
						unsolicitedSendHistory();//Send History
						unsolicitedWrite();
					}
				}
				break;
			// ***********                FILE TYPE = 5 ou FILE TYPE = 7               *******************
			case 6:
			case 8:
				{	// IdPeriph seulement fichier type 6
					if(  m_idFile == 6 )
					{
						//********************* Id Periph Prefix(5 octet)-Suffix(3cotets) **********************
						std::string prefixIdPeriph;															//**
						unsigned short suffixIdPeriph;														//**
						std::ostringstream oss;		// C'est écrit nulle part dans la doc j'ai deviné ^^	//**
																											//**
						pdu.get( prefixIdPeriph, 5); //Prefix												//**
						pdu.get( suffixIdPeriph, 3); // Suffix												//**
						oss << prefixIdPeriph << "-" << std::setfill('0') << std::setw(8) << suffixIdPeriph;//**
						m_idPeriph = oss.str();
						m_equipmentAdress =m_idPeriph;
						//equipment.updateEquipmentAddress( const_cast<unsigned char*>(reinterpret_cast<const unsigned char *>(m_equipmentAdress.c_str())));//**
						//**************************************************************************************
					}
					//Date
					pdu.get( m_dateFile, 4);

					while ( !pdu.endOfPdu())
					{
						USHORT idData, sizeData;

						pdu.get(idData,1);
						pdu.get(sizeData, 2);

						//NumVoie seulement fichier type 8
						if( m_idFile == 8)
						{
							USHORT numVoie=0;
							numVoie = sizeData >> 5;
							sizeData = sizeData & 0x001F;
						}

						decodeTools::setValueBrut( pdu, idData, sizeData, m_devioTypeBrut , m_valueBrut );
						m_idVal.push_back(idData);
						m_tailleValId.push_back(sizeData);
					}

					if( strcmp(m_equipmentAdress.c_str(), equipment.equipmentAddress().c_str()) != 0 )
					{
						throw ErrorType("\nFILE-Ijinus::IdPeriph (%s) dont match with equipment Directory (%s)") %m_equipmentAdress %equipment.equipmentAddress() ;
					}
					else
					{
						decodeTools::setValueCalcule(m_devioTypeBrut, m_valueBrut, m_tailleValId, m_idVal, m_devioType , m_valueCalcule);
						trace();
						unsolicitedSend();//Send Data
						unsolicitedWrite();
					}
					
				}
				break;
			/*case 9:
				break;*/
				
			default:
				throw ErrorType("\nFILE-Ijinus::decodePdu. Erreur IdFile %i ") %m_idFile;
				break;
			}
			m_active = FALSE;
	}
	catch( ErrorEndOfPdu &e )
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			e.why()) : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-IJINUS : %s") % e %m_ijinusFile;
		m_active =FALSE;
	}
	catch( ErrorType &e)
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			e.why()) : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-IJINUS : %s") % e %m_ijinusFile;
		m_active =FALSE;
	}
	catch( ErrorHisto &e)
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			e.why()) : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File-IJINUS : %s") % e %m_ijinusFile;
		m_active =FALSE;
	}
	catch( ... )
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			"Error while process decoding file") : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ProcessDecodingFile-Ijinus:: Erreur : %s !!") %m_ijinusFile;
		m_active =FALSE;
	}
}
//************************ SEND DATA UI_I *********************************************************************
void DevIOIEVTActionFileIjinus::unsolicitedSend()
{
	PDEVIO_SRV_READ pSrvRead;
	std::string callAdr ="";
	unsigned short usLen = static_cast<unsigned short>(sizeof(DEVIO_SRV_READ) + (m_valueCalcule.size()-1) * sizeof(DEVIO_SRV_OBJECT));

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
	
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), callAdr.c_str());
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), ADR_BLOC_INPUT);
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;

	pSrvRead->sHeader.sStatus.usEquipmentInterface=DEVIO_OK;
	pSrvRead->sHeader.sStatus.usEquipment=DEVIO_OK;

	std::ostringstream oss;

	if ( m_valueCalcule.size() == m_devioType.size() &&  m_valueCalcule.size() == m_idVal.size())
	{
		for( unsigned short i=0; i < m_valueCalcule.size() && i < m_devioType.size() && i < m_idVal.size() ; ++i)
		{
			pSrvRead->sObject[i].usType = m_devioType[i];
			pSrvRead->sObject[i].sValue = m_valueCalcule[i];
			pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[i].sTime.ulTimeT = m_dateFile;
			if(DevIOIEVTInterface::global().isLocalTime()) IjinusToTime(pSrvRead->sObject[i].sTime);
			pSrvRead->sObject[i].usState = DEVIO_OK;

			//idPeriph_numInfo_(voie)
			oss.str("");
			oss << decodeTools::getAddress( m_idVal[i] );
			if( m_nVoie.size() == m_idVal.size() && m_idFile == 8 )
			{
				if (m_nVoie[i] != 0) // si le numéro de Voie =0 on le met pas dans l'adresse
					oss << "-" << m_nVoie[i];
			}
			else if( m_nVoie.size() != m_idVal.size() && m_idFile == 8 )
			{
				throw ErrorHisto("\n unsolicitedSend. Erreur. VectorSize");
			}

			strcpy(reinterpret_cast<char*>(pSrvRead->sObject[i].aucAddress), oss.str().c_str());

			pSrvRead->sObject[i].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[i].usState = DEVIO_OK;
		}

		pSrvRead->usNumberOfData = static_cast<USHORT>(m_valueCalcule.size());

		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipmentAdress.c_str() );
		oss.str("");

		DevIOReqSendL( (char*)DevIOIEVTInterface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						pSrvRead,
						usLen,
						DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			202,
			"Accepted",
			"") : renameFile(EXT_END);
	}
	else
	{
		throw ErrorHisto("\n unsolicitedSend. Erreur. VectorSize");
	}
}
///********************************* Send History Data ************************************************************************
void DevIOIEVTActionFileIjinus::unsolicitedSendHistory()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, m_equipmentAdress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		if ( m_valueCalcule.size() == m_devioType.size() && m_valueCalcule.size() == m_idVal.size() && m_valueCalcule.size() == m_timeVal.size())
		{
			for( unsigned short i=0; i < m_valueCalcule.size() && i < m_devioType.size() && i < m_idVal.size() ; ++i)
			{
				memset(&sRecord,0,sizeof(sRecord));
				
				//Adr info - idPeriph_numInfo_(voie)
				oss.str("");
				oss << decodeTools::getAddress(m_idVal[i]);

				if( m_nVoie.size() == m_idVal.size() && m_idFile == 7 )
				{
					if (m_nVoie[i] != 0) // si le numéro de Voie =0 on le met pas dans l'adresse
						oss << "-" << m_nVoie[i];
				}
				else if (m_nVoie.size() != m_idVal.size() && m_idFile == 7)
					throw ErrorHisto("\n unsolicitedSendHistory. Erreur. VectorSize");

				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), oss.str().c_str());
				strcpy((PSZ)sRecord.aucBlocAddress,ADR_HISTO_H);	
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = m_devioType[i];
				sRecord.sValue = m_valueCalcule[i];
				sRecord.sTime.ulTimeT = m_timeVal[i];
				if (DevIOIEVTInterface::global().isLocalTime()) IjinusToTime(sRecord.sTime);

				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
			m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				m_requestId,
				202,
				"Accepted",
				"") : renameFile(EXT_END);
		}
		else
		{
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
			throw ErrorHisto("\n unsolicitedSendHistory. Erreur. VectorSize");
		}
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		throw ErrorHisto("\n unsolicitedSendHistory. Erreur. DevIOStartHistoricalRecord");
	}
}
//*************************** READ FILE IJINUS ************************************************************************
std::string DevIOIEVTActionFileIjinus::getPduFromeFile()
{
	if (m_http)
		return m_query["content"];

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Read Ijinus file: %s", m_ijinusFile.c_str());
	std::ifstream inputFile( m_ijinusFile.c_str(),std::ifstream::binary);
	
	if(inputFile)
	{	
		inputFile.seekg (0, inputFile.end);
		int length = static_cast<int>(inputFile.tellg());
		inputFile.seekg (0, inputFile.beg);
		std::auto_ptr<char> buffer( new char [length] );
		inputFile.read (buffer.get(),length);
		if( inputFile)
		{
			std::string pdu(buffer.get(),length);
			return pdu;
		}
	}
	return "";
}
///******************** RENAME FILE IJINUS *********************************************************************************
void DevIOIEVTActionFileIjinus::renameFile(std::string extension)
{
	std::string renameFile;
	renameFile = m_ijinusFile;
	renameFile.erase( m_ijinusFile.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(m_ijinusFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file Ijinus: %s -> %s", m_ijinusFile.c_str(), renameFile.c_str() );
	else
	{
		if( extension == EXT_END )
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file Ijinus: %s -> %s", m_ijinusFile.c_str(), renameFile.c_str() );
		else
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Rename file Ijinus: %s -> %s", m_ijinusFile.c_str(), renameFile.c_str() );
	}
}

//**************************************  TRACE FILE IJINUS ****************************************************************************
void DevIOIEVTActionFileIjinus::trace()
{
	switch(m_idFile)
	{
		// ***********  FILE TYPE = 5 ou FILE TYPE = 7 **********************************************
	case 5:
	case 7:
		{
			time_t dateFile = m_dateFile;
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ************* FILE IJINUS TYPE : %i \t IdPeriph : %s *************") % m_idFile % m_idPeriph;
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n NbrData: %i\t\t\t Delai : %i\tNbrMaxReleve : %i\t NbrReleve : %i") % m_nbrData % m_delai % m_nbrMaxReleve % m_nbrReleve;
			auto pt = ctime(&dateFile);
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IndiceReleve : %i\t DecalageReleve : %i\t DateFile : %i - <%s> \n") % m_indiceReleve % m_decalageReleve % m_dateFile % (pt != nullptr ? pt : "");

			if ( m_valueBrut.size() == m_devioTypeBrut.size() && m_valueBrut.size() == m_idVal.size() && m_valueBrut.size() == m_timeVal.size())
			{
				for( unsigned short i=0; i < m_valueBrut.size()  && i < m_idVal.size() ; ++i)
				{
					if( m_idFile == 5)
					{
						traceVal(m_devioTypeBrut[i], m_valueBrut[i], m_idVal[i], -1);
					}
					else
					{
						traceVal(m_devioTypeBrut[i], m_valueBrut[i], m_idVal[i], m_nVoie[i]);
					}
				}
			}
		}
		break;
		// ***********  FILE TYPE = 6 ou FILE TYPE = 8 **********************************************
	case 6:
	case 8:
		{
			if( m_idFile == 6)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n *** FILE IJINUS TYPE : %i \t IdPeriph : %s ***") %m_idFile %m_idPeriph;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n *** FILE IJINUS TYPE : %i \t IdPeriph : %s ***") %m_idFile %m_equipmentAdress;
			}

			if ( m_valueBrut.size() == m_devioTypeBrut.size() && m_valueBrut.size() == m_idVal.size())
			{
				for( unsigned short i=0; i < m_valueBrut.size()  && i < m_idVal.size() ; ++i)
				{
					if( m_idFile == 6)
					{
						traceVal(m_devioTypeBrut[i], m_valueBrut[i], m_idVal[i], -1);
					}
					else
					{
						traceVal(m_devioTypeBrut[i], m_valueBrut[i], m_idVal[i], m_nVoie[i]);
					}
				}
			}
		}
		break;
	default:
		return;
	}
}
//************************************* TRACE VALEURS **********************************************************
void DevIOIEVTActionFileIjinus::traceVal(USHORT &devioTypeBrut, _DEVIO_VALUE &val, USHORT &valId, int numVoie)
{ 
	switch(devioTypeBrut)
	{
	case DEVIO_DATA_BOOL:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %i") %valId %val.b;
		break;
	case DEVIO_DATA_CHAR:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %c") %valId %val.c;
		break;
	case DEVIO_DATA_USHORT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %i") %valId %val.us;
		break;
	case DEVIO_DATA_SHORT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %i") %valId %val.s;
		break;
	case DEVIO_DATA_ULONG:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %l") %valId %val.ul;
		break;
	case DEVIO_DATA_LONG:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %l") %valId %val.l;
		break;
	case DEVIO_DATA_FLOAT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %f") %valId %val.f;
		break;
	case DEVIO_DATA_DOUBLE:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %d") %valId %val.d;
		break;
	case DEVIO_DATA_DAY_TIME:
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n IDVal : %i \t Valeur: %l") %valId %val.sTime.ulTimeT;
		break;
	}
	if( numVoie >= 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, " \t NumVoie : %i ") %numVoie;
	}
}

//************************* UNSOLICITED WRITE ***********************************
void DevIOIEVTActionFileIjinus::unsolicitedWrite()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UNSOLICITED WRITE");

	DEVIO_SRV_WRITE sSrvWrite;
	memset( &sSrvWrite, 0, sizeof(sSrvWrite) );

	sSrvWrite.sHeader.usAcces				= DEVIO_ASYNCHRONE;
	sSrvWrite.sHeader.sStatus.usEquipment	= DEVIO_OK;
	sSrvWrite.hEquipmentHandle				= DEVIO_NO_HANDLE;
	sSrvWrite.hBlocHandle					= DEVIO_NO_HANDLE;
	sSrvWrite.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
	strcpy( (PSZ)sSrvWrite.aucEquipmentAddress, m_equipmentAdress.c_str() );
	strcpy( reinterpret_cast<char*>(sSrvWrite.aucBlocAddress), ADR_BLOC_INFO);
	sSrvWrite.usBlocTypeIO = DEVIO_INPUT_OUTPUT;

	DevIOReqSendL( (PSZ) DevIOIEVTInterface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_WRITE,
				&sSrvWrite,
				sizeof(DEVIO_SRV_WRITE),
				DEVIO_PRIORITY_HIGHT );
}
// ************************ PRCESS EVENT ***************************************
VOID DevIOIEVTActionFileIjinus::processEvent( DevIOIEVTEquipment & equipment )
{
	if(equipment.getNumFile() < 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n NumFile Incorrect !!!!!!!! ");
	}
	m_active =FALSE;
}

}}
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionReadHistorical.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "Tex.h"
#include <DevIOKitValue.h>

#define CAR_CROCHET_OUVERT	0x5B
#define CAR_CROCHET_FERME	0x5D

namespace DevIO { namespace TexIE {

class MissingData {};

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, char &ch )
{	
	if(bytes.size() < 1)
		throw MissingData();

	ch = (CHAR) bytes[0];

	bytes.erase(bytes.begin());

	return bytes;
}

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, unsigned char &by )
{	
	if(bytes.size() < 1)
		throw MissingData();

	by = bytes[0];

	bytes.erase(bytes.begin());

	return bytes;
}
std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, unsigned short &us )
{	
	if(bytes.size() < 2)
		throw MissingData();
	
	((unsigned char *)&us)[0] = bytes[0];
	((unsigned char *)&us)[1] = bytes[1];

	bytes.erase(bytes.begin(),bytes.begin()+2);

	return bytes;
}
std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, short &s )
{	
	USHORT us;
	
	bytes >> us;
	s = us;

	return bytes;
}


std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, unsigned long &ul )
{	
	if(bytes.size() < 2)
		throw MissingData();
	
	((unsigned char *)&ul)[0] = bytes[0];
	((unsigned char *)&ul)[1] = bytes[1];
	((unsigned char *)&ul)[2] = bytes[2];
	((unsigned char *)&ul)[3] = bytes[3];

	bytes.erase(bytes.begin(),bytes.begin()+4);

	return bytes;
}

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordPressure &rP )
{	
	
	bytes >> rP.typeRecord
		  >> rP.recordNumber
		  >> rP.Timefirst
		  >> rP.timeOffset
		  >> rP.field
		  >> rP.numberField;
	
	for(USHORT i=0;i < rP.numberField;i++)
	{
		if(rP.upstreamPressure)
		{
			USHORT value;
			bytes >> value;
			rP.upstreamPressureValues.push_back(value);
		}
		if(rP.downstreamPressure)
		{
			USHORT value;
			bytes >> value;
			rP.downstreamPressureValues.push_back(value);
		}
	}	

	return bytes;
}

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordStaticPressure &rSp )
{	
	
	bytes >> rSp.typeRecord
		  >> rSp.recordNumber
		  >> rSp.Timefirst
		  >> rSp.timeOffset
		  >> rSp.field
		  >> rSp.numberField;
	
	for(USHORT i=0;i < rSp.numberField;i++)
	{
		if(rSp.upstreamPressure)
		{
			USHORT value;
			bytes >> value;
			rSp.upstreamPressureValuesMin.push_back(value);
			bytes >> value;
			rSp.upstreamPressureValuesMax.push_back(value);
			bytes >> value;
			rSp.upstreamPressureValuesMean.push_back(value);

		}
		if(rSp.downstreamPressure)
		{
			USHORT value;
			bytes >> value;
			rSp.downstreamPressureValuesMin.push_back(value);
			bytes >> value;
			rSp.downstreamPressureValuesMax.push_back(value);
			bytes >> value;
			rSp.downstreamPressureValuesMean.push_back(value);
		}
	}	

	return bytes;
}


std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordInputs &rI )
{	
	
	bytes >> rI.typeRecord
		  >> rI.recordNumber
		  >> rI.Timefirst
		  >> rI.timeOffset
		  >> rI.field
		  >> rI.numberField;
	
	for(USHORT i=0;i < rI.numberField;i++)
	{
		RecordInput Record;

		bytes >> Record.time;
		bytes >> Record.state;
		bytes >> Record.change;

		rI.Records.push_back(Record);
	}	

	return bytes;
}

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordVolume &rV )
{	
	
	bytes >> rV.typeRecord
		  >> rV.recordNumber
		  >> rV.Timefirst
		  >> rV.timeOffset
		  >> rV.field
		  >> rV.numberField;
	
	for(USHORT i=0;i < rV.numberField;i++)
	{
		ULONG value;
		bytes >> value;
		rV.volumeValues.push_back(value);
	}	

	return bytes;
}

std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordTLVs &rTlv )
{	
	
	bytes >> rTlv.typeRecord
		  >> rTlv.recordNumber
		  >> rTlv.Timefirst
		  >> rTlv.timeOffset
		  >> rTlv.field
		  >> rTlv.numberField;
	
	for(USHORT i=0;i < rTlv.numberField;i++)
	{
		TLV tlv;

		bytes >> tlv.tag
			  >> tlv.length;
		for(UCHAR j=0;j < tlv.length;j++)
		{
			BYTE value;
			bytes >> value;
			tlv.value.push_back(value);
		}

		rTlv.tlvValues.push_back(tlv);
	}	

	return bytes;
}



DecodeTLV &operator<<( DecodeTLV &decode, TLV &tlv )
{
	decode.tag = (0x7F & tlv.tag);
	decode.bValue = ((0x80 & tlv.tag)==0x80 ) ? false : true;

	if(		(	(decode.tag >= 1 && decode.tag <= 32)||
				decode.tag == 43 ||
				decode.tag == 45 ||
				decode.tag == 49 ||
			    (decode.tag >= 51 && decode.tag < 54)||
				decode.tag == 56 ||
				decode.tag == 61 							)&& tlv.length == 4)
	{
		((unsigned char *)&decode.time)[0] = tlv.value[0];
		((unsigned char *)&decode.time)[1] = tlv.value[1];
		((unsigned char *)&decode.time)[2] = tlv.value[2];
		((unsigned char *)&decode.time)[3] = tlv.value[3];
	}
	else if(	( decode.tag == 41 ||
				  decode.tag == 42 ||
				  decode.tag == 44 ||
				  decode.tag == 46 ||
				  decode.tag == 47 ||
				  decode.tag == 48 		)&& tlv.length >= 4)
	{
		((unsigned char *)&decode.time)[0] = tlv.value[0];
		((unsigned char *)&decode.time)[1] = tlv.value[1];
		((unsigned char *)&decode.time)[2] = tlv.value[2];
		((unsigned char *)&decode.time)[3] = tlv.value[3];
		for(int i=4; i < tlv.length; i++)
		{
			decode.value += (char) tlv.value[i];
		}
	}
	else if(	( decode.tag == 50 ||
				  decode.tag == 55 	  )&& tlv.length >= 6)
	{
		((unsigned char *)&decode.time)[0] = tlv.value[0];
		((unsigned char *)&decode.time)[1] = tlv.value[1];
		((unsigned char *)&decode.time)[2] = tlv.value[2];
		((unsigned char *)&decode.time)[3] = tlv.value[3];
		((unsigned char *)&decode.usValue)[0] = tlv.value[4];
		((unsigned char *)&decode.usValue)[1] = tlv.value[5];
		
	}
	else if(	(	decode.tag == 57 ||
					decode.tag == 58 	  )&& tlv.length > 6)
	{
		((unsigned char *)&decode.time)[0] = tlv.value[0];
		((unsigned char *)&decode.time)[1] = tlv.value[1];
		((unsigned char *)&decode.time)[2] = tlv.value[2];
		((unsigned char *)&decode.time)[3] = tlv.value[3];
		USHORT usAdresse;
		((unsigned char *)&usAdresse)[0] = tlv.value[4];
		((unsigned char *)&usAdresse)[1] = tlv.value[5];
		std::ostringstream oss;
		oss << "address(0x" << std::hex << usAdresse << ") last(0x";
		UCHAR lenparameter = (tlv.length - 6)/2;
		for(int i=6; i < 6 + lenparameter; i++)
		{
			oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << tlv.value[i];
		}
		oss << ") new(0x";
		for(i=6+lenparameter; i < tlv.length; i++)
		{
			oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << tlv.value[i];
		}
		oss << ")";
		decode.value = oss.str();
	}
	else if( decode.tag == 59 && tlv.length == 8)
	{
		ULONG lastTime;
		ULONG newTime;
		((unsigned char *)&lastTime)[0] = tlv.value[4];
		((unsigned char *)&lastTime)[1] = tlv.value[5];
		((unsigned char *)&lastTime)[2] = tlv.value[6];
		((unsigned char *)&lastTime)[3] = tlv.value[7];

		((unsigned char *)&newTime)[0] = tlv.value[4];
		((unsigned char *)&newTime)[1] = tlv.value[5];
		((unsigned char *)&newTime)[2] = tlv.value[6];
		((unsigned char *)&newTime)[3] = tlv.value[7];

		decode.time = newTime;//!!!!!!!!!
		
		long lastseconds1970  = lastTime + OFFSET_TIME;
		long newseconds1970 = newTime + OFFSET_TIME;
		std::ostringstream oss;
		oss << "UPDATETIME last(" << asctime(localtime(&lastseconds1970));
		oss << ") new(" << asctime(localtime(&newseconds1970)) << ")";
		decode.value = oss.str(); 
	}
	else if( decode.tag == 60 && tlv.length > 4)
	{
	
		((unsigned char *)&decode.time)[0] = tlv.value[4];
		((unsigned char *)&decode.time)[1] = tlv.value[5];
		((unsigned char *)&decode.time)[2] = tlv.value[6];
		((unsigned char *)&decode.time)[3] = tlv.value[7];

		std::string str1="";
		std::string str2="";
		for(int i=4; i < tlv.length; i++)
		{
			str1 += (char) tlv.value[i];
			if(tlv.value[i] == 0)
				break;
		}
		i++;
		for(;i < tlv.length; i++)
		{
			str2 += (char) tlv.value[i];
			if(tlv.value[i] == 0)
				break;
		}

		
		std::ostringstream oss;
		oss << "UPDATE FIRMWARE last(" << str1 << ") new(" << str2 << ")";
		decode.value = oss.str(); 
	}


	return decode;
}



ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_readEveryThing( false )
	, m_bCmdRead( false )
	, m_usNbRetry( 0 )
{
	
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();

	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( !getParameters() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	
	if( !getHistoricalType())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Historical Address")
			% m_equipment.id;
		setState( DEVIO_NOT_SUPPORTED );
		return Failed;
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	if(m_equipment.station().SMSCall)
	{
		m_actionSendType.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_CHOICE, m_Type + 0x200 ));
		return startSubAction( castDevIOSharedPtr(m_actionSendType) );
	}
	else if(m_bCmdRead)
	{
		std::vector<USHORT> value;
		value.push_back((m_Type + 0x200));
		value.push_back( ((unsigned short*)&m_datedebut )[1]);
		value.push_back( ((unsigned short*)&m_datedebut)[0] );
		value.push_back( ((unsigned short*)&m_dateFin)[1]);
		value.push_back( ((unsigned short*)&m_dateFin)[0]);
		
		m_actionSendTypeAndDate.reset( new ActionWriteMultipleRegisters(m_equipment,HISTORY_CHOICE,value));
		return startSubAction( castDevIOSharedPtr(m_actionSendTypeAndDate) );
	}
	else if(m_Type == 1)
	{
		if(m_equipment.station().postalarmCall)
		{	
			m_actionSendType.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_CHOICE, m_Type + 0x200  ));
			return startSubAction( castDevIOSharedPtr(m_actionSendType) );	
		}
		else if(m_equipment.station().alarmCall && 
								(	m_equipment.station().alarmMaxUpstreamPressure ||
								    m_equipment.station().alarmMinUpstreamPressure ||
									m_equipment.station().alarmMaxDownstreamPressure||
									m_equipment.station().alarmMinDownstreamPressure )	)
		{
			m_actionGet2003.reset( new ActionGetRegister( m_equipment, PRESSURE_NB_RECORD_PREVIOUS_ALARM, 1  ) );
			return startSubAction( castDevIOSharedPtr(m_actionGet2003) );
		}
		setState(DEVIO_NO_DATA);
		return Completed;
	}
	
	m_actionGetNewHistos.reset( new ActionGetRegister( m_equipment, HISTORY_STATE, 1  ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetNewHistos) );
}

Action::Result ActionReadHistorical::processEvent(const EventEndSubAction & event)
{

	if ( event.result == Failed )
	{
		setState( DEVIO_NO_OK );
		return Failed;
	}
	if ( m_actionGetNewHistos.get() )
	{
		ActionGetRegister::Ptr actionGetNewHistos = m_actionGetNewHistos;
		m_actionGetNewHistos.reset();
		m_newHisto = actionGetNewHistos->receiveRegisters[0];
		bool bNewHisto=false;
		switch( m_Type )
		{
			case 1:
				if( (m_newHisto & MASK_HISTORY_PRESSURE_RECORDS)  == MASK_HISTORY_PRESSURE_RECORDS  )
					bNewHisto = true;
				break;
			case 2:
				if( (m_newHisto & MASK_HISTORY_PRESSURE_STATISTIC_RECORDS) == MASK_HISTORY_PRESSURE_STATISTIC_RECORDS  )
					bNewHisto = true;
				break;
			case 3:
				if( (m_newHisto & MASK_HISTORY_DIGITAL_INTPUTS) == MASK_HISTORY_DIGITAL_INTPUTS  )
					bNewHisto = true;
				break;
			case 4:
				if( (m_newHisto & MASK_HISTORY_VOLUME) == MASK_HISTORY_VOLUME  )
					bNewHisto = true;
				break;
			case 5:
				if( (m_newHisto & MASK_HISTORY_EVENT) == MASK_HISTORY_EVENT  )
					bNewHisto = true;
				break;
			default:
				break;
		}
		if(!bNewHisto)
		{
			setState(DEVIO_NO_DATA);
			return Completed;
		}
		m_actionSendType.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_CHOICE, (m_Type + 0x100) ));
		return startSubAction( castDevIOSharedPtr(m_actionSendType) );	
	}
	if ( m_actionGet2003.get() )
	{
		ActionGetRegister::Ptr actionGet2003 = m_actionGet2003;
		m_actionGet2003.reset();
		USHORT nbHours = actionGet2003->receiveRegisters[0];
		if(nbHours == 0)
			nbHours = 24;
		m_datedebut = m_dateFin - (nbHours * 3600);
		std::vector<USHORT> value;
		value.push_back((m_Type + 0x200));
		value.push_back( ((unsigned short*)&m_datedebut )[1]);
		value.push_back( ((unsigned short*)&m_datedebut)[0] );
		value.push_back( ((unsigned short*)&m_dateFin)[1]);
		value.push_back( ((unsigned short*)&m_dateFin)[0]);
		
		m_actionSendTypeAndDate.reset( new ActionWriteMultipleRegisters(m_equipment,HISTORY_CHOICE,value));
		return startSubAction( castDevIOSharedPtr(m_actionSendTypeAndDate) );
	}
	if( m_actionSendType.get())
	{
		m_actionSendType.reset();

		m_actionGetInfoZoneLecture.reset(new ActionGetRegister( m_equipment, HISTORY_CURRENT_RECORD, 123  ) );
		return startSubAction( castDevIOSharedPtr(m_actionGetInfoZoneLecture) );
		
	}
	if( m_actionSendTypeAndDate.get())
	{
		m_actionSendTypeAndDate.reset();

		m_actionGetInfoZoneLecture.reset(new ActionGetRegister( m_equipment, HISTORY_CURRENT_RECORD, 123  ) );
		return startSubAction( castDevIOSharedPtr(m_actionGetInfoZoneLecture) );	
	}
	if( m_actionGetInfoZoneLecture.get() )
	{
		ActionGetRegister::Ptr actionGetInfoZoneLecture = m_actionGetInfoZoneLecture;
		m_actionGetInfoZoneLecture.reset();
		RecordNumber = actionGetInfoZoneLecture->currentRecord;
		PageNumber =	actionGetInfoZoneLecture->currentPage;
		NumberOfByteToRead = actionGetInfoZoneLecture->nbBytetoRead;

		for(int i=0;i < min(NumberOfByteToRead,240);i++)
		{
			receiveRecord.push_back(actionGetInfoZoneLecture->receiveBytes[i]);
		}
		if( PageNumber < 0 )
		{
			if(!decodeHisto(receiveRecord))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): error to decode histo type(%d) table (%d) record (%d)") % m_equipment.id % m_Type %  PageNumber %  RecordNumber ;
				if(m_usNbRetry > 2)
				{
					setState( DEVIO_NO_OK );
					return Failed;
				}
				m_usNbRetry++;
				//*****************************************
				if(m_equipment.station().SMSCall)
				{
					m_actionSendType.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_CHOICE, m_Type + 0x200 ));
					return startSubAction( castDevIOSharedPtr(m_actionSendType) );
				}
				else if(m_bCmdRead)
				{
					std::vector<USHORT> value;
					value.push_back((m_Type + 0x200));
					value.push_back( ((unsigned short*)&m_datedebut )[1]);
					value.push_back( ((unsigned short*)&m_datedebut)[0] );
					value.push_back( ((unsigned short*)&m_dateFin)[1]);
					value.push_back( ((unsigned short*)&m_dateFin)[0]);
					
					m_actionSendTypeAndDate.reset( new ActionWriteMultipleRegisters(m_equipment,HISTORY_CHOICE,value));
					return startSubAction( castDevIOSharedPtr(m_actionSendTypeAndDate) );
				}
				else if(m_Type == 1)
				{
					if(m_equipment.station().postalarmCall)
					{	
						m_actionSendType.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_CHOICE, m_Type + 0x200  ));
						return startSubAction( castDevIOSharedPtr(m_actionSendType) );	
					}
					else if(m_equipment.station().alarmCall && 
											(	m_equipment.station().alarmMaxUpstreamPressure ||
												m_equipment.station().alarmMinUpstreamPressure ||
												m_equipment.station().alarmMaxDownstreamPressure||
												m_equipment.station().alarmMinDownstreamPressure )	)
					{
						m_actionGet2003.reset( new ActionGetRegister( m_equipment, PRESSURE_NB_RECORD_PREVIOUS_ALARM, 1  ) );
						return startSubAction( castDevIOSharedPtr(m_actionGet2003) );
					}
					setState(DEVIO_NO_DATA);
					return Completed;
				}
				
				m_actionGetNewHistos.reset( new ActionGetRegister( m_equipment, HISTORY_STATE, 1  ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetNewHistos) );
				//*****************************************

			}
			else
			{
				m_usNbRetry = 0;
				receiveRecord.clear();
			}
			if((m_bCmdRead)||(m_equipment.station().SMSCall))
			{
				if( RecordNumber < 0 )
				{
					if(m_readEveryThing)
						setState( DEVIO_OK );
					else
						setState( DEVIO_NO_DATA);
					if(m_bCmdRead)
					{	
						PDEVIO_SRV_OBJECT pObject = &m_historicalRequest->sObject[m_indexCmdRead];
						pObject->usState = DEVIO_OK;
						pObject->sTime = DevIOTime::now();
						pObject->sValue.b = FALSE;
						m_equipment.sendUnsolicitedResultCmdHistory(m_Type);
					}
					return Completed;
				}
				m_actionGetInfoZoneLecture.reset(new ActionGetRegister( m_equipment, HISTORY_CURRENT_RECORD, 123  ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetInfoZoneLecture) );
			}

			if(RecordNumber > 0)
			{
				m_actionSendAck.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_ACK, RecordNumber ));
				return startSubAction( castDevIOSharedPtr(m_actionSendAck) );
			}
			else
			{
				m_actionSendAck.reset( new ActionWriteSingleRegister( m_equipment, HISTORY_ACK, m_numLastRecord ));
				return startSubAction( castDevIOSharedPtr(m_actionSendAck) );
			}
		}
		else if (NumberOfByteToRead > 0)
		{
			m_actionGetInfoZoneLecture.reset(new ActionGetRegister( m_equipment, HISTORY_CURRENT_RECORD, 123  ) );
			return startSubAction( castDevIOSharedPtr(m_actionGetInfoZoneLecture) );
		}	

		if(!NumberOfByteToRead)
		{
			if(m_readEveryThing)
				setState( DEVIO_OK );
			else
				setState( DEVIO_NO_DATA);
			return Completed;	

		}
		
	}
	if( m_actionSendAck.get())
	{
		m_actionSendAck.reset();
		if( RecordNumber < 0 )
		{
			//Si c'etait le dernier record 
			setState( DEVIO_OK );
			return Completed;
		}
		m_actionGetInfoZoneLecture.reset(new ActionGetRegister( m_equipment, HISTORY_CURRENT_RECORD, 123  ) );
		return startSubAction( castDevIOSharedPtr(m_actionGetInfoZoneLecture) );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id;
	setState( DEVIO_NO_OK );
	return Failed;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       AnalyseAdresseLienHisto()
//
//    DESCRIPTION :
//		Recupere l'adresse bloc et l'adresse donnee du lien histo
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//----------------------------------------------------------------------------
BOOL AnalyseAdresseLienHisto(PCHAR pchChaineAdr, PCHAR pchAdrBloc,PCHAR pchAdrDonnee)
{
	BOOL	bRetour = TRUE;
	BOOL	bDebutAdrBloc = FALSE;
	BOOL	bDebutAdrDonnee = FALSE;
	BOOL	bToggleOuv = FALSE;
	BOOL	bToggleFerm = FALSE;
	USHORT  usLng,i, usIndAdrBloc,usIndAdrDonnee;

	// securite
	if((pchAdrBloc) && (pchAdrDonnee) && (pchChaineAdr))
	{
		usLng = strlen(pchChaineAdr);
		usIndAdrDonnee = 0;
		usIndAdrBloc = 0;

		// pour chaque caractere
		for(i=0; i<usLng ; i++)
		{
			// si debut adresse
			if(pchChaineAdr[i] == CAR_CROCHET_OUVERT)
			{
				if(bToggleOuv)
				{
					bDebutAdrDonnee = TRUE ;
					bToggleOuv = FALSE;
				}
				else
				{
					bDebutAdrBloc = TRUE ;
					bToggleOuv = TRUE;
				}
			}
			else if(pchChaineAdr[i] == CAR_CROCHET_FERME)
			{
				if(bToggleFerm)
				{
					bDebutAdrDonnee = FALSE;
					bToggleFerm = FALSE;
				}
				else
				{
					bDebutAdrBloc = FALSE;
					bToggleFerm = TRUE;
				}
			}
			else if(bDebutAdrBloc)
			{
				pchAdrBloc[usIndAdrBloc] = pchChaineAdr[i];
				usIndAdrBloc++;
			}
			else if(bDebutAdrDonnee)
			{
				pchAdrDonnee[usIndAdrDonnee] = pchChaineAdr[i];
				usIndAdrDonnee++;
			}
		}
	}
	else
	{
		bRetour = FALSE;
	}
	return(bRetour);
}

bool ActionReadHistorical::findObject(USHORT ad,PUSHORT pindex,_PDEVIO_HISTO_RECORD pRecord,USHORT usBit)
{
	bool bfound=false;
	std::ostringstream TexAddress;
	if(ad < 61)
	{
		TexAddress << "TAG" << std::dec << ad;
	}
	else
	{
		if(usBit >= 16)
			TexAddress << std::hex << ad;
		else
			TexAddress << std::hex << ad << '/' << std::dec << usBit;
	}

	for( *pindex = 0; *pindex < m_historicalRequest->usNumberOfData; (*pindex)++)
	{
		std::string Address = std::string((PSZ) m_historicalRequest->sObject[*pindex].aucAddress);
		std::size_t found = Address.find(TexAddress.str());
		if (found!=std::string::npos)
		{
			bfound = true;
			break;
		}
	}
	if(bfound)
	{
		memset(pRecord,0,sizeof(_DEVIO_HISTO_RECORD));
		AnalyseAdresseLienHisto((PSZ) m_historicalRequest->sObject[*pindex].aucAddress,(PSZ) pRecord->aucBlocAddress,(PSZ) pRecord->aucDataAddress);
		pRecord->usObjectType = m_historicalRequest->sObject[*pindex ].usType;
		if(pRecord->usObjectType == DEVIO_DATA_ARRAY)
		{
			pRecord->sValue.sBuffer.usObjectType = m_historicalRequest->sObject[*pindex ].sValue.sBuffer.usObjectType;
			pRecord->sValue.sBuffer.usLengthMax = m_historicalRequest->sObject[*pindex ].sValue.sBuffer.usLengthMax;	
		}
	}
	

	return bfound;
}

void ActionReadHistorical::SendRecordsPressure(std::list<RecordPressure> RecordsPressures)
{
	USHORT usIndexObject;
	_DEVIO_HISTO_RECORD devioRecord;
	while(RecordsPressures.size())
	{
		RecordPressure record =  RecordsPressures.front();
		m_numLastRecord = record.recordNumber;
		
		for(USHORT i=0; i < record.numberField; i++ )
		{
			if(record.upstreamPressure)
			{
				if(findObject(UPSTREAM_PRESSURE+OFFSET_PRESSURE_VALUE,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.upstreamPressureValues[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.downstreamPressure)
			{	
				memset( &devioRecord, 0, sizeof devioRecord );
				if(findObject(DOWNSTREAM_PRESSURE+OFFSET_PRESSURE_VALUE,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.downstreamPressureValues[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
		}
		RecordsPressures.pop_front();
	}
}


void ActionReadHistorical::SendRecordsStaticPressure(std::list<RecordStaticPressure> RecordsStaticPressures)
{
	USHORT usIndexObject;
	_DEVIO_HISTO_RECORD devioRecord;
	while(RecordsStaticPressures.size())
	{
		RecordStaticPressure record =  RecordsStaticPressures.front();
		m_numLastRecord = record.recordNumber;
		
		for(USHORT i=0; i < record.numberField; i++ )
		{
			if(record.upstreamPressure)
			{
				if(findObject(UPSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MIN,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.upstreamPressureValuesMin[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
				if(findObject(UPSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MAX,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.upstreamPressureValuesMax[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
				if(findObject(UPSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MEAN,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.upstreamPressureValuesMean[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.downstreamPressure)
			{	
				memset( &devioRecord, 0, sizeof devioRecord );
				if(findObject(DOWNSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MIN,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.downstreamPressureValuesMin[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
				if(findObject(DOWNSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MAX,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.downstreamPressureValuesMax[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
				if(findObject(DOWNSTREAM_PRESSURE+OFFSET_PRESSURE_STATISTIC_MEAN,&usIndexObject,&devioRecord))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.downstreamPressureValuesMean[i];
					ULONG texTime = record.Timefirst + (i * record.timeOffset );
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
		}
		RecordsStaticPressures.pop_front();
	}
}

void ActionReadHistorical::SendRecordsInputs(std::list<RecordInputs> RecordsInputs)
{
	USHORT usIndexObject;
	_DEVIO_HISTO_RECORD devioRecord;
	while(RecordsInputs.size())
	{
		RecordInputs record =  RecordsInputs.front();
		m_numLastRecord = record.recordNumber;
		
		for(USHORT i=0; i < record.numberField; i++ )
		{
			if(record.Records[i].changeTOR1)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_1))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR1;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR2)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_2))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR2;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR3)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_3))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR3;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR4)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_4))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR4;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR5)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_5))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR5;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR6)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_6))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR6;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR7)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_7))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR7;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			if(record.Records[i].changeTOR8)
			{
				if(findObject(DIGITAL_INPUT_VALUE,&usIndexObject,&devioRecord,BIT_DI_8))
				{
					//MAJ Object et du RECORD
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
					m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.Records[i].stateTOR8;
					devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(record.Records[i].time);
					devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					devioRecord.usState = devioValue >> devioRecord.sValue.us;
					DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
				}
			}
			
		}
		RecordsInputs.pop_front();
	}
}


void ActionReadHistorical::SendRecordsVolume(std::list<RecordVolume> RecordsVolumes)
{
	USHORT usIndexObject;
	_DEVIO_HISTO_RECORD devioRecord;
	while(RecordsVolumes.size())
	{
		RecordVolume record =  RecordsVolumes.front();
		m_numLastRecord = record.recordNumber;
		
		for(USHORT i=0; i < record.numberField; i++ )
		{
			if(findObject(VOLUME_VALUE,&usIndexObject,&devioRecord))
			{
				//MAJ Object et du RECORD
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
				m_historicalRequest->sObject[usIndexObject].usState = devioValue << record.volumeValues[i];
				ULONG texTime = record.Timefirst + (i * record.timeOffset );
				devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(texTime);
				devioRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				devioRecord.usState = devioValue >> devioRecord.sValue.ul;
				DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
			}
		}
		RecordsVolumes.pop_front();
	}
}

void ActionReadHistorical::SendRecordsTLV(std::list<RecordTLVs> RecordsTLVs)
{
	USHORT usIndexObject;
	_DEVIO_HISTO_RECORD devioRecord;
	while(RecordsTLVs.size())
	{
		RecordTLVs record =  RecordsTLVs.front();
		m_numLastRecord = record.recordNumber;
		
		for(USHORT i=0; i < record.numberField; i++ )
		{	
			DecodeTLV dTlv;
			dTlv << record.tlvValues[i];	
			if(findObject((USHORT) dTlv.tag,&usIndexObject,&devioRecord))
			{
				//MAJ Object et du RECORD
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_historicalRequest->sObject[usIndexObject].usType), m_historicalRequest->sObject[usIndexObject].sValue );
				devioRecord.sTime = m_historicalRequest->sObject[usIndexObject].sTime = m_equipment.getTexTime(dTlv.time);
				switch( devioRecord.usObjectType)
				{
					case DEVIO_DATA_BOOL:
						m_historicalRequest->sObject[usIndexObject].usState = devioValue <<  dTlv.bValue;
						devioRecord.usState = devioValue >> devioRecord.sValue.b;
						DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
					break;
					case DEVIO_DATA_USHORT:
						m_historicalRequest->sObject[usIndexObject].usState = devioValue <<  dTlv.usValue;
						devioRecord.usState = devioValue >> devioRecord.sValue.us;
						DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
					break;
					case DEVIO_DATA_ARRAY:
						{
							m_historicalRequest->sObject[usIndexObject].usState = devioValue <<  dTlv.value;
							DevIO::kit::AutoValue allocation( static_cast<e_DEVIO_Objects>(DEVIO_DATA_ARRAY), devioRecord.sValue.sBuffer.usLengthMax, (e_DEVIO_Objects) devioRecord.sValue.sBuffer.usObjectType ); 
							allocation << dTlv.value;
							devioRecord.sValue.sBuffer.pvData = allocation.value().sBuffer.pvData;
							devioRecord.sValue.sBuffer.usLength = allocation.value().sBuffer.usLength;
							DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
						}
					break;
					default:
						m_historicalRequest->sObject[usIndexObject].usState = devioRecord.usState = DEVIO_NO_OK;
						DevIOSetHistoricalRecord( m_historicalHandle, devioRecord );
					break;
				}			

			}
		}
		RecordsTLVs.pop_front();
	}
}

bool ActionReadHistorical::decodeHisto(std::vector<BYTE> Data)
{
	m_readEveryThing = true;

	std::list<RecordPressure> RecordsPressures;
	std::list<RecordStaticPressure> RecordsStaticPressures;
	std::list<RecordInputs> RecordsInputs;
	std::list<RecordVolume> RecordsVolumes;
	std::list<RecordTLVs> RecordsTLVs;

//!!problème le champs est faux
//Etant donné qu'il n'y peut y avoir qu'un seul enregistrement on y va!  
	if(Data.size() > 2) 
	{
		BYTE type = Data[1];

		switch(type)
		{
			case 0x01:
				{
				RecordPressure record;
				try{
					Data >> record;
				}
				catch ( MissingData & )
				{
					return false;
				}
				RecordsPressures.push_back(record);
				}
				break;
			case 0x02:
				{
				RecordStaticPressure record;
				try{
					Data >> record;
				}
				catch ( MissingData & )
				{
					return false;
				}
				RecordsStaticPressures.push_back(record);
				}
				break;
			case 0x03:
				{
				RecordInputs record;
				try{
					Data >> record;
				}
				catch ( MissingData & )
				{
					return false;
				}
				RecordsInputs.push_back(record);
				}
				break;
			case 0x04:
				{
				RecordVolume record;
				try{
					Data >> record;
				}
				catch ( MissingData & )
				{
					return false;
				}
				RecordsVolumes.push_back(record);
				}
				break;
			case 0x05:
				{
				RecordTLVs record;
				try{
					Data >> record;
				}
				catch ( MissingData & )
				{
					return false;
				}
				RecordsTLVs.push_back(record);
				}
				break;			
			default:
				return false;
			break;
		}
	}

	switch( m_Type )
	{
		case 0x01:
			SendRecordsPressure(RecordsPressures);
			break;
		case 0x02:
			SendRecordsStaticPressure(RecordsStaticPressures);
			break;
		case 0x03:
			SendRecordsInputs(RecordsInputs);
			break;
		case 0x04:
			SendRecordsVolume(RecordsVolumes);
			break;
		case 0x05:
			SendRecordsTLV(RecordsTLVs);
			break;
		default:
			return false;
			break;
	}

	return true;
}
void ActionReadHistorical::getDataCmdLecture()
{
	bool bfound=false;
	for( m_indexCmdRead = 0; m_indexCmdRead < m_historicalRequest->usNumberOfData; m_indexCmdRead++)
	{
		std::string Address = std::string((PSZ) m_historicalRequest->sObject[m_indexCmdRead].aucAddress);
		std::size_t found = Address.find("Lecture");
		if (found!=std::string::npos)
		{
			bfound = true;
			break;
		}
	}
	if(bfound)
	{
		PDEVIO_SRV_OBJECT pObject = &m_historicalRequest->sObject[m_indexCmdRead];
		pObject->usState = DEVIO_OK;
		pObject->sTime = DevIOTime::now();
		if(pObject->sValue.b != FALSE)
			m_bCmdRead = true;
	}


}
void ActionReadHistorical::getDataProfondeur()
{
	USHORT usProfondeur = 0;
	bool bfound=false;

	m_dateFin = m_equipment.station().time;

	for( int index = 0; index < m_historicalRequest->usNumberOfData; index++)
	{
		std::string Address = std::string((PSZ) m_historicalRequest->sObject[index].aucAddress);
		std::size_t found = Address.find("Profondeur");
		if (found!=std::string::npos)
		{
			bfound = true;
			break;
		}
	}
	PDEVIO_SRV_OBJECT pObject;
	if(bfound)
	{
		pObject = &m_historicalRequest->sObject[index];
		pObject->usState = DEVIO_OK;
		pObject->sTime = DevIOTime::now();
		usProfondeur = pObject->sValue.us; 
	}

	if(m_Type == 1)
	{
		if((usProfondeur == 0)||(usProfondeur > 48)) 
			usProfondeur = 48;		
	}
	else
	{
		if((usProfondeur == 0)||(usProfondeur > 30)) 
			usProfondeur = 30;	
	}
	if(bfound)
		pObject->sValue.us = usProfondeur;


	if(m_Type == 1)
		m_datedebut = m_dateFin - (usProfondeur * 3600);
	else
		m_datedebut = m_dateFin - (usProfondeur * 24 * 3600);

}

bool ActionReadHistorical::getHistoricalType()
{


	std::istringstream iss (std::string((PSZ) m_historicalRequest->sHistorical.aucDirFileEquipment));
	try{
		iss >> std::dec >> m_Type; 
		if((m_Type > 0)&&(m_Type < 6))
		{
			getDataCmdLecture();
			getDataProfondeur();
			return true;
		}
	}
	catch(exception e)
	{

	}
	return false;
}


bool ActionReadHistorical::getParameters()
{
	return true;
}

bool ActionReadHistorical::getItemParameters(const DEVIO_SRV_OBJECT & historicalItem)
{
	return true;
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}


} }

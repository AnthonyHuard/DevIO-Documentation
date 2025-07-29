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
   #pragma warning( disable : 4786 4503 4250 4275 4251)
#endif

#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionHistorical.h"
#include "DevIOIEPeraxEquipments.h"

#include <sstream>
#include <fstream>
#include <time.h>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionHistorical
//-----------------------------------------------------------------------------
DevIOIEPeraxActionHistorical::DevIOIEPeraxActionHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
	BOOL getOnlyRecordStruct
	)
	: m_historicalRequest(historicalRequest)
	, m_historicalHandle(0)
	, m_numberOfHistoricalRecord(0)
	, m_firstLineHistoTable(0)
	, m_lastLineHistoTable(0)
	, m_lastLineReaded(0)
	, m_totalNumberOfLinesToRead(0)
	, m_numberOfLinesToRead(0)
	, m_logBook(false)
	, m_state(e_ReadyToStart)
	, m_active(TRUE)

{
	m_logBookFrame.clear();
	m_histoDataList.clear();
}

std::string DevIOIEPeraxActionHistorical::traceName() const
{
	return "reading historical";
}

DevIOIEPeraxActionHistorical::~DevIOIEPeraxActionHistorical()
{
	DevIOStopHistoricalRecord(m_historicalHandle,m_historicalRequest->usState);
}

BOOL DevIOIEPeraxActionHistorical::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionHistorical::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIEPeraxActionHistorical::start(DevIOIEPeraxEquipment & equipment)
{
	USHORT usErreur = DEVIO_OK;
	USHORT numberOfData;


	usErreur = DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
	if(usErreur == DEVIO_OK)
	{
		// Verifier que les conditions de lecture sont remplies
		equipment.connected(true);

		if (equipment.connected())
		{
			// Historial : log book or storing file
			if(_stricmp((char*)m_historicalRequest.data()->sHistorical.aucDirFileEquipment, "LB") == 0)
			{
				//
				// LOG BOOK
				//

				// Create the data list (datas inside the histo request)
				usErreur = createHistoDataList(equipment.peraxDeviceType(), numberOfData);
				 
				if(usErreur == DEVIO_OK && numberOfData > 0)
				{
					m_logBook = true;
					m_channelAddress = 0x0001;
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical Log Book (no data in request, or invalid data)");		
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				// Storing File (for one channel)

				// What is the channel ?
				s_HistoDataAddress histoAddress;
				histoAddress.infoAddress = (char*)m_historicalRequest.data()->sHistorical.aucDirFileEquipment;
				if(decodeAddressPerax(equipment.peraxDeviceType(), (PUCHAR)histoAddress.infoAddress.c_str(), 
									   histoAddress.jbusAddress, histoAddress.channelType))
				{
					// This historical must contain only one data (with the same address)
					usErreur = createHistoDataList(equipment.peraxDeviceType(), numberOfData);
					if(usErreur == DEVIO_OK && numberOfData == 1)
					{
						if(histoAddress.jbusAddress == m_histoDataList[0].jbusAddress)
						{
							m_channelAddress = histoAddress.jbusAddress;
						}
						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical Storing File (address data and address historical are inconsistent)");		
							usErreur = DEVIO_BAD_CONFIG;
						}
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical Storing File (must contain only one data)");		
						usErreur = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical (address incompatible)");		
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical (equipment not connected)");
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}


		if(usErreur == DEVIO_OK)
		{
			//Write value channel address to address $0100 to request writing data
			USHORT usErreur;
    		DEVIOIEDLLSENDRECEIVE sSend;

			setReqHeader(equipment, sSend);
			sSend.byModbusAddress = equipment.modbusAddress();
			sSend.byModbusFunction = 0x06;

			*(PUSHORT)&sSend.abyPDU[0] = 0x0100;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			*(PUSHORT)&sSend.abyPDU[2] = m_channelAddress; // Log Book or Store File
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

			sSend.usPDULen = 4;
			usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );		
			 
			if ( usErreur == DEVIO_OK )
			{			
				m_state = e_WaitingReadHistoricalHeader;			
			}	
		}
	}

	if(usErreur != DEVIO_OK)
	{
		m_state = e_ErrorHistorical;
		m_active = FALSE; // End of treatment
		setState( usErreur );
	}
}

VOID DevIOIEPeraxActionHistorical::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{		
	USHORT usErreur=DEVIO_OK;
    DEVIOIEDLLSENDRECEIVE sSend;
	if(m_state == e_WaitingReadHistoricalHeader)
	{
	//Verify that Writing value 0x0001 to address $0100 is successful
		if(pModbusEvent->byModbusFunction == 6)
		{
			//Read 16 words from address 0x102
			setReqHeader(equipment, sSend);	
			
			//Modbus address of device in which channel
			sSend.byModbusAddress = equipment.modbusAddress();	      	
			//Function code 3 for reading register
			sSend.byModbusFunction = 3;						
			
			//Starting Address at 0x102 for reading header of the logbook for
			      //  information to continue reading data
			*(PUSHORT)&sSend.abyPDU[0] = 0x0102;   
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			//Quantity = 16, because header contains 16 words in the register
			*(PUSHORT)&sSend.abyPDU[2] = 16;  
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

			sSend.usPDULen = 4;  //Pdu len always contains only 4 for every reading
			// Send request frame to to device
			usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
			m_state = e_WaitingReadHistoricalData;    //State of waiting to read data at the next step
			m_active = TRUE;
		}
		else
		{
			if(pModbusEvent->byModbusFunction == 0x86)
				usErreur = DEVIO_NO_DATA;

			m_state = e_HistoricalDone; //Error occur			
		}		
	}

//=======================
	else if(m_state == e_WaitingReadHistoricalData)
	{
	//verify that reading header responds correctly with no error	
		if(pModbusEvent->usPDULen == (16*2 +1) && pModbusEvent->byModbusFunction == 3)
		{
		//Store Header value to variable m_pHHeader of structure DEVIO_HITORICAL_HEADER
			//Word $102
			m_pHHeader.usAddresValue = pModbusEvent->abyPDU[1]*256 + pModbusEvent->abyPDU[2];

			//Word $103
			m_pHHeader.usCodeLineFormat = pModbusEvent->abyPDU[3]*256 + pModbusEvent->abyPDU[4];
			if(equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4 && m_pHHeader.usCodeLineFormat == 1)
				m_pHHeader.usCodeLineFormat = 0x0011;
			if(equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4 && m_pHHeader.usCodeLineFormat == 3)
				m_pHHeader.usCodeLineFormat = 0x0013;

			if(m_pHHeader.usCodeLineFormat != 0x0011 && m_pHHeader.usCodeLineFormat != 0x0013 && m_pHHeader.usCodeLineFormat != 0x0014)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : code line format must be 0x0011, 0x0013 or 0x0014 (not 0x%x)\n", m_pHHeader.usCodeLineFormat);		
				m_state = e_ErrorHistorical;
			}

			//Word $104
			m_pHHeader.usManageShiftRegister = pModbusEvent->abyPDU[5]*256 + pModbusEvent->abyPDU[6];
			if(m_pHHeader.usManageShiftRegister != 0x0001 && m_pHHeader.usManageShiftRegister != 0xFFFF)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : unknown shift register type (0x%x)\n", m_pHHeader.usManageShiftRegister);		
				m_state = e_ErrorHistorical;
			}
			//Word $105   =>lm
			m_pHHeader.lm = pModbusEvent->abyPDU[7]*256 + pModbusEvent->abyPDU[8];
			if(m_pHHeader.lm == 0)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : the max number of lines must not be null\n");		
				m_state = e_ErrorHistorical;
			}

			//Word $106   =>nm
			m_pHHeader.nm = pModbusEvent->abyPDU[9]*256 + pModbusEvent->abyPDU[10];
			if( (m_pHHeader.usCodeLineFormat == 0x0011 && m_pHHeader.nm != 5) || (m_pHHeader.usCodeLineFormat != 0x0011 && m_pHHeader.nm != 4) )
			{
				if(m_pHHeader.usCodeLineFormat == 0x0011)
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : for log book, the number of words in a line must be 5 (not %d)\n", m_pHHeader.nm);		
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : for memorizing file, the number of words in a line must be 4 (not %d)\n", m_pHHeader.nm);		
				}
				m_state = e_ErrorHistorical;
			}

			//Word $107   =>nl
			m_pHHeader.nl = pModbusEvent->abyPDU[11]*256 + pModbusEvent->abyPDU[12];
			if(m_pHHeader.nl > m_pHHeader.lm)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : the number of significant lines must be less than the max number of lines\n");		
				m_state = e_ErrorHistorical;
			}

			//Word $108   =>dl
			m_pHHeader.dl = pModbusEvent->abyPDU[13]*256 + pModbusEvent->abyPDU[14];
			if(m_pHHeader.dl > m_pHHeader.lm || (m_pHHeader.dl > m_pHHeader.nl && m_pHHeader.nl > 0))
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n ERROR in historical record : the last significant line number must be less than the max number of lines and than the number of significant lines\n");		
				m_state = e_ErrorHistorical;
			}

			//Word $109   =>usTimeStamp
			m_pHHeader.usTimeStamp = pModbusEvent->abyPDU[15]*256 + pModbusEvent->abyPDU[16];

			//Word $10A   =>a
			m_pHHeader.a = pModbusEvent->abyPDU[17]*256 + pModbusEvent->abyPDU[18];

			//...     =>for reserve register

			if(m_state != e_ErrorHistorical)
			{
			//Request to read Log Data
			//Step1
				setReqHeader(equipment, sSend);								
				// Process of organizing frame to read Log Data at the First time 
				// Return new state to m_state
				m_lastLineHistoTable = m_pHHeader.dl;

				if(m_pHHeader.nl)
				{
					// there is at least one significant line

					if(m_pHHeader.usManageShiftRegister == 0xFFFF)
					{
						// Not rotating buffer : starting at the beginning of the buffer
						m_firstLineHistoTable = 1;
					}
					else
					{
						// Rotating buffer

						m_firstLineHistoTable = ( (m_pHHeader.dl - m_pHHeader.nl + m_pHHeader.lm) % m_pHHeader.lm ) + 1;
					}

					// Maybe it's not the first reading for this history
					std::istringstream histoContext(m_historicalRequest.data()->sHistorical.achIEContext);
					std::string context(m_historicalRequest.data()->sHistorical.achIEContext);
					size_t pos;

					pos = context.find(CONTEXT_LAST_LINE_READED);
					if(pos != string::npos)
					{
						histoContext.clear();
						histoContext.seekg(pos+strlen(CONTEXT_LAST_LINE_READED));
						histoContext >> m_lastLineReaded;

						if(m_lastLineReaded == m_lastLineHistoTable)
						{
							// All lines already readed
							DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Historical : no new lines !!!");

							// Request to acknowledge
							setReqHeader(equipment, sSend);
							m_state = acknowledge(sSend, equipment);
						}
					}
					else
					{
						// No line already readed
						m_lastLineReaded = 0;
					}
				}
				else
				{
					// Historical is empty
					DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Historical : the table is empty !!!");

					// Request to acknowledge
					setReqHeader(equipment, sSend);
					m_state = acknowledge(sSend, equipment);
				}

				if(m_state != e_ErrorHistorical && m_state != e_WaitingAckHistorical)
				{
					// the number of lines to read
					if(m_lastLineReaded)
					{
						m_totalNumberOfLinesToRead = (m_lastLineHistoTable - m_lastLineReaded + m_pHHeader.lm) % m_pHHeader.lm;
					}
					else
					{
						m_totalNumberOfLinesToRead = m_pHHeader.nl;
					}

					if(m_lastLineReaded)
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Historical : start reading line %d to line %d", (m_lastLineReaded+1)%m_pHHeader.lm,  m_lastLineHistoTable);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Historical : start reading line %d to line %d", m_firstLineHistoTable,  m_lastLineHistoTable);
					}

					m_state = readLogData(sSend, equipment);
				}
			}
		
		}
		else
		{
			m_state = e_ErrorHistorical; //Error occur
		}			
	}	
//=======================
	else if(m_state == e_WaitingEndReadingHistoricalData || m_state == e_WaitingReadNextHistoricalData)
	{

	//verify that the frame respond return with no error
		if(pModbusEvent->byModbusFunction == 3)
		{			
			// store the block of maximun of 120 words
			if (m_logBookFrame.size()< (int)pModbusEvent->abyPDU[0])
			{
				m_logBookFrame.resize((int)pModbusEvent->abyPDU[0]);
			}
			int numberBytesReaded = 0;
			for(int i=0; i<(int)pModbusEvent->abyPDU[0]; i++)
			{
				m_logBookFrame[i] = pModbusEvent->abyPDU[i+1];
				numberBytesReaded++;
			}

			//-----------
			//foreach data bloc received from modbus ( you should have (bloc_size / nm) records in the response frame.	

			if(numberBytesReaded == 2 * m_pHHeader.nm * m_numberOfLinesToRead) 
			{
				// The number of bytes readed is consistent

				_DEVIO_HISTO_RECORD	histoRecord;
				std::string strRecord = "";

				USHORT		word;
				struct tm	horodate;

				// For each record
				for(int i = 0; i < numberBytesReaded; i += m_pHHeader.nm * 2)
				{
					strRecord.clear();
					memset(&horodate,0,sizeof(horodate));

					if (m_logBook) // Alarm Book
						histoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					else
						histoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

					histoRecord.usState = histoRecord.usFreeState = DEVIO_OK;

					//
					// Word1 = Date
					//
					word = m_logBookFrame[i] * 256 + m_logBookFrame[i+1];
					// The day (1 to 31) : bit 8 to 12 
					horodate.tm_mday = (word >> 8) & 0x001F;
					// The month (1 ti 12) : bit 4 to 7
					horodate.tm_mon = ((word >> 4) & 0x000F ) - 1;
					// The year (number of years since 1990 modulo 16) : bit 0 to 3
					time_t now;
					time(&now);
					struct tm * currentTime = localtime(&now);
					if (equipment.yearOffset() != 0)
						horodate.tm_year = (word & 0x000F) + 90 + equipment.yearOffset();
					else
						horodate.tm_year = (word & 0x000F) + ((((currentTime->tm_year + 1900) - 1990) / 16) * 16 + 1990) - 1900;
					if(horodate.tm_year > currentTime->tm_year)  horodate.tm_year -= 16;

					//
					// Word2 = Time
					//
					word = m_logBookFrame[i+2] * 256 + m_logBookFrame[i+3];
					// The hours (0 to 23) : bit 11 to 15 
					horodate.tm_hour = (word >> 11) & 0x001F;
					// The minutes (0 ti 59) : bit 5 to 10
					horodate.tm_min = (word >> 5) & 0x003F;
					// The seconds (divided by 2) : bit 0 to 4
					horodate.tm_sec = (word & 0x001F ) * 2;

					// Standard time or daylight saving time is in effect
					horodate.tm_isdst = -1;

					histoRecord.sTime.ulTimeT = (ULONG)mktime(&horodate);
					histoRecord.sTime.usMs = 0;	
					
					// for Log Book, Word3 = jbus address
					// for Storing File, there is just one data (index 0)
					int index = m_logBook ? findJBusAddressInHistoDataList(m_logBookFrame[i+4] * 256 + m_logBookFrame[i+5]) : 0;
					int offset = m_logBook ? 6 : 4;

					if(index != -1)
					{
						// This data is in the list

						memset(histoRecord.aucBlocAddress, 0, sizeof(histoRecord.aucBlocAddress));
						m_histoDataList[index].blockAddress.copy((char*)histoRecord.aucBlocAddress, m_histoDataList[index].blockAddress.length());

						memset(histoRecord.aucDataAddress, 0, sizeof(histoRecord.aucDataAddress));
						m_histoDataList[index].infoAddress.copy((char*)histoRecord.aucDataAddress, m_histoDataList[index].infoAddress.length());
						
						histoRecord.usObjectType = m_historicalRequest.data()->sObject[index].usType;

						//
						// Word4 and Word5 = value
						//
						switch (m_histoDataList[index].channelType)
						{
							case e_CHANNEL_TOR: // W4 W5 = 00 00 00 XX, b0 of XX 
								if (equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4)
									histoRecord.sValue.b = m_logBookFrame[i+offset+2] & 0x01;
								else
									histoRecord.sValue.b = m_logBookFrame[i+offset+3] & 0x01;
								strRecord.append(appendString(horodate.tm_year+1900 , horodate.tm_mon+1 , horodate.tm_mday , horodate.tm_hour , horodate.tm_min , horodate.tm_sec , m_histoDataList[index].jbusAddress , (ULONG)histoRecord.sValue.b));
								break;
							case e_CHANNEL_WORD: // W4 W5 = ?? ?? XX YY
								if (equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4)
									histoRecord.sValue.us = m_logBookFrame[i+offset+2];
								else
									histoRecord.sValue.us = m_logBookFrame[i+offset+2] * 256 + m_logBookFrame[i+offset+3];
								strRecord.append(appendString(horodate.tm_year+1900 , horodate.tm_mon+1 , horodate.tm_mday , horodate.tm_hour , horodate.tm_min , horodate.tm_sec , m_histoDataList[index].jbusAddress , (ULONG)histoRecord.sValue.us));
								break;
							case e_CHANNEL_DWORD: // W4 W5 = TT ZZ XX YY
								if (equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4)
									histoRecord.sValue.ul = m_logBookFrame[i+offset] * 0x10000 + m_logBookFrame[i+offset+1] * 0x100 + m_logBookFrame[i+offset+2];
								else
									histoRecord.sValue.ul = m_logBookFrame[i+offset] * 0x1000000 + m_logBookFrame[i+offset+1] * 0x10000 + 
																								  m_logBookFrame[i+offset+2] * 256 + m_logBookFrame[i+offset+3];
								strRecord.append(appendString(horodate.tm_year+1900 , horodate.tm_mon+1 , horodate.tm_mday , horodate.tm_hour , horodate.tm_min , horodate.tm_sec , m_histoDataList[index].jbusAddress , (ULONG)histoRecord.sValue.ul));
								break;
						}

						usErreur = DevIOSetHistoricalRecord(m_historicalHandle, histoRecord);
						if(usErreur == DEVIO_OK) m_numberOfHistoricalRecord++;
					}
					else
					{
						strRecord.append("*** ? *** ");
						strRecord.append(appendString(horodate.tm_year+1900 , horodate.tm_mon+1 , horodate.tm_mday , horodate.tm_hour , horodate.tm_min , horodate.tm_sec , m_logBookFrame[i+4] * 256 + m_logBookFrame[i+5] , (ULONG)0));
					}
				}
			}
			else
			{
				if(usErreur == DEVIO_OK) usErreur = DEVIO_NO_OK;
				m_state = e_ErrorHistorical;
			}

			if(m_state == e_WaitingReadNextHistoricalData)
			{
				//Request to read Log Data
				//Next Step
				setReqHeader(equipment, sSend);								
				// Process of organizing frame to read Log Data at the First time 
				// Return new state to m_state
				m_state = readLogData(sSend, equipment);
			}
			else if (m_state == e_WaitingEndReadingHistoricalData)
			{
				// Request to acknowledge
				setReqHeader(equipment, sSend);
				m_state = acknowledge(sSend, equipment);
			}
		}
		else
		{
			m_state = e_ErrorHistorical;  //error occur
		}
	}	
	else if (m_state == e_WaitingAckHistorical)
	{
		//verify that the frame respond return with no error
		if(pModbusEvent->byModbusFunction == 5 && m_logBook || pModbusEvent->byModbusFunction == 6 && !m_logBook)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN, "\n Acknoledge successful");
			m_state = e_HistoricalDone;
		}
		else
		{
			m_state = e_ErrorHistorical;
		}
	}
	else
	{
		m_state = e_ErrorHistorical;  //error occur
	}		

	if ( usErreur != DEVIO_OK || m_state == e_ErrorHistorical) 
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Reading historical");		
		m_active = FALSE; //Breaking logbook
		if(usErreur == DEVIO_OK) usErreur = DEVIO_NO_OK;
		setState( usErreur );
	}
	else if ( m_state == e_HistoricalDone)
	{
		//finish
		DevIOScreenMsg(DEVIO_SCR_GREEN, "\n ==== LogBook is successful ====");
		sprintf(m_historicalRequest.data()->sHistorical.achIEContext, "%s%d", CONTEXT_LAST_LINE_READED, m_lastLineReaded);
		m_active = FALSE;  //Finish all action or reading Logbook or file storage
		if(m_numberOfHistoricalRecord)
			setState( DEVIO_OK );
		else
			setState( DEVIO_NO_DATA );
	}
// Indiquer que l'action est terminée
	
}

VOID DevIOIEPeraxActionHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	DevIOGetTime( &m_historicalRequest->sTime );
}

std::string DevIOIEPeraxActionHistorical::appendString(ULONG day, ULONG month, ULONG year,ULONG hour,ULONG minute, ULONG second, USHORT startingAddress,ULONG data){	
	
	std::string content="";
	CHAR tmp[20];
	_itoa(day,tmp,10);
	content.append(tmp);	
	content.append("/");

	_itoa(month,tmp,10);
	content.append(tmp);	
	content.append("/");	

	_itoa(year,tmp,10);
	content.append(tmp);	
	content.append(" ; ");	
	
	_itoa(hour,tmp,10);
	content.append(tmp);	
	content.append(":");	
		
	_itoa(minute,tmp,10);
	content.append(tmp);	
	content.append(":");	

	_itoa(second,tmp,10);
	content.append(tmp);		

	content += " ; STARTINGADDRESS=$";	
	_itoa(startingAddress,tmp,16);
	content.append(tmp);	
	
	content += " ; DATA=$";		
	_itoa(data,tmp,16);
	content.append(tmp);
	content += "\n";

	return content;

}


VOID DevIOIEPeraxActionHistorical::WriteRecordToFile (PUCHAR desPath,std::string records) {
		ofstream myfile;	//Create object of out put file stream
		//Open file as output and append content
		myfile.open ((PCHAR)desPath, std::ios::out | std::ios::app);				
		//Append Records to file
		myfile << records.c_str();
		//Close file after write
		myfile.close();
}

HistoricalState DevIOIEPeraxActionHistorical::readLogData (DEVIOIEDLLSENDRECEIVE sSend, DevIOIEPeraxEquipment equipment)
{
	if(m_firstLineHistoTable > m_pHHeader.lm || m_lastLineHistoTable > m_pHHeader.lm || m_lastLineReaded > m_pHHeader.lm)
	{
		// inconsistent arguments
		return e_ErrorHistorical;
	}

	// The first line to read (if the last line number readed is 0, it's the first reading)
	USHORT startingLine = (m_lastLineReaded == 0) ? m_firstLineHistoTable : (m_lastLineReaded % m_pHHeader.lm) + 1;
	if (startingLine <= m_lastLineHistoTable)
	{
		// the buffer is not turned
		m_numberOfLinesToRead = min(m_lastLineHistoTable - startingLine + 1, 120/m_pHHeader.nm); 
	}
	else
	{
		// the buffer is turned
		m_numberOfLinesToRead = min(m_pHHeader.lm - startingLine + 1, 120/m_pHHeader.nm); 
	}

	//Create Frame Request to read from the 
	sSend.byModbusAddress = equipment.modbusAddress();	      	
	sSend.byModbusFunction = 0x3;
	//Starting Address (Attention, is a table of lines, not a table of words)
	*(PUSHORT)&sSend.abyPDU[0] = m_pHHeader.a + startingLine-1;  
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1]);						

	//Quantity
	*(PUSHORT)&sSend.abyPDU[2] = m_numberOfLinesToRead * m_pHHeader.nm;
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );													

	//PDU len = 4 for reading
	sSend.usPDULen = 4;		

	DevIOScreenMsg(DEVIO_SCR_GREEN, "\n --- read line %d to line %d", startingLine,  startingLine + m_numberOfLinesToRead - 1);

	//Send Frame
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
		
	//Verify that the frame has been successful sent
	if(usErreur !=DEVIO_OK)
	{
		return e_ErrorHistorical;  //error while sending frame
	}

	// Update the last line number readed
	m_lastLineReaded = startingLine + m_numberOfLinesToRead - 1;

	if(m_lastLineReaded == m_lastLineHistoTable)
	{
		// Reading file is finish
		return e_WaitingEndReadingHistoricalData;
	}
	else
	{
		return e_WaitingReadNextHistoricalData;
	}
}


HistoricalState DevIOIEPeraxActionHistorical::acknowledge (DEVIOIEDLLSENDRECEIVE sSend, DevIOIEPeraxEquipment equipment)
{
	if (equipment.peraxDeviceType() == DevIOIEPeraxEquipment::e_P200V4)
		return e_HistoricalDone;

	// Ack : writing 1 (0xFFF00) in the bit 0x040A for Log Book or 0xFFFF in the word 0x0100
	sSend.byModbusAddress = equipment.modbusAddress();
	sSend.byModbusFunction = m_logBook ? 0x05 : 0x06;

	*(PUSHORT)&sSend.abyPDU[0] = m_logBook ? 0x040A : 0x0100;
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

	*(PUSHORT)&sSend.abyPDU[2] = m_logBook ? 0xFF00 : 0xFFFF; 
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

	sSend.usPDULen = 4;

	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );		
	 
	if ( usErreur == DEVIO_OK )
	{			
		return e_WaitingAckHistorical;			
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error Acknoledge");
		return e_ErrorHistorical;
	}
}


USHORT DevIOIEPeraxActionHistorical::createHistoDataList(UINT peraxDeviceType, USHORT &numberOfData)
{
	USHORT usError = DEVIO_OK;

	try
	{
		// Init the list
		numberOfData = 0;
		m_histoDataList.clear();

		// For each data in histo request
		PDEVIO_SRV_HISTORICAL  histoRequest = m_historicalRequest.data();
		for(int i=0; i<(int)histoRequest->usNumberOfData; i++)
		{
			// In request, for each data, the address is like : [block address][info address]
			// So, we extract the block address and the info address
			std::string	address = (char*)histoRequest->sObject[i].aucAddress;
			size_t startBlockAdd, endBlockAdd, startInfoAdd, endInfoAdd;

			startBlockAdd = address.find('[');
			if(startBlockAdd != -1) 
			{
				startBlockAdd += 1;
				endBlockAdd = address.find("][", startBlockAdd);
				if(endBlockAdd != -1) 
				{
					endBlockAdd -= 1;
					startInfoAdd = endBlockAdd + 3;
				}
			}

			if(startBlockAdd != -1 && endBlockAdd != -1)
			{
				m_histoDataList.resize(++numberOfData);

				m_histoDataList[numberOfData-1].blockAddress.append(address, startBlockAdd, endBlockAdd-startBlockAdd+1);

				if(address[address.length()-1] == ']')
				{
					endInfoAdd = address.length() - 2;
					m_histoDataList[numberOfData-1].infoAddress.append(address, startInfoAdd, endInfoAdd-startInfoAdd+1);
				}
				else
				{
					usError =  DEVIO_BAD_CONFIG;
					break;
				}
			}
			else
			{
				usError =  DEVIO_BAD_CONFIG;
				break;
			}

			if(!decodeAddressPerax(peraxDeviceType, (PUCHAR)m_histoDataList[numberOfData-1].infoAddress.c_str(), 
				                   m_histoDataList[numberOfData-1].jbusAddress, m_histoDataList[numberOfData-1].channelType))
			{
				usError =  DEVIO_BAD_CONFIG;
				break;
			}
		}

		if(usError != DEVIO_OK)
		{
			m_histoDataList.clear();
			numberOfData = 0;
		}
	}

	catch ( ... )
	{
		m_histoDataList.clear();
		numberOfData = 0;
		usError = DEVIO_NO_OK;
	}

	return usError;
}

int DevIOIEPeraxActionHistorical::findJBusAddressInHistoDataList(USHORT addressJBus)
{
	int index = -1;

	for(int i=0; i<(int)m_histoDataList.size(); i++)
	{
		if(m_histoDataList[i].jbusAddress == addressJBus)
		{
			index = i;
			break;
		}
	}

	return index;
}


bool DevIOIEPeraxActionHistorical::decodeAddressPerax(UINT peraxDeviceType, const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	try 
	{
		//P400XI and P200XM
		if(peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI || peraxDeviceType == DevIOIEPeraxEquipment::e_P200XM || peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4)
		{
			return decodeAddressP400XI_P200XM(peraxDeviceType, address, startingAddress, channelType) ;
		}
		else if(peraxDeviceType == DevIOIEPeraxEquipment::e_P16XT)
		{
			return decodeAddressP16XT(address, startingAddress, channelType); 
		}
		else
		{
			// Perax Device Type not supported
			return false;
		}
	} 

	catch ( ... )
	{
		return false;
	}
}

bool DevIOIEPeraxActionHistorical::decodeAddressP400XI_P200XM(UINT peraxDeviceType, const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	char c1, c2;
	USHORT startingChannel;
	USHORT numberChannel;
	USHORT minChannel;
	USHORT maxChannel;

	std::string sAddress((char*)address);
	
	try 
	{
		// Possibles Address :
		// B<number> W<number> D<number> R<number> WSP<number> RSP<number> for a single data
		// B<number>/<quantity> W<number>/<quantity> D<number>/<quantity> R<number>/<quantity> WSP<number>/<quantity> RSP<number>/<quantity> for a bloc

		if(isdigit(sAddress[1]))
		{
			// The second char is a digit

			// Possibles Address :
			// B<number> W<number> D<number> R<number> for a single data
			// B<number>/<quantity> W<number>/<quantity> D<number>/<quantity> R<number>/<quantity> for a bloc
			blocAddress.clear();
			blocAddress.seekg(0);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> c1 >> startingChannel;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> c1 >> startingChannel >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 1500 : 400;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			switch(c1)
			{
			case 'B':
				startingAddress = (peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ? 0x0500 : 0x1000) + startingChannel -1;
				channelType = e_CHANNEL_TOR;
				break;
			case 'W':
				// start address is different between P400XI and P200X
				startingAddress = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 
										(0x1600 + startingChannel -1) :
										peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ?
											(0x0600 + startingChannel -1) :
											(0x1400 + startingChannel -1);
				channelType = e_CHANNEL_WORD;
				break;
			case 'D':
				// start address is different between P400XI and P200X
				startingAddress = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ?
										(0x3000 + (startingChannel -1) * 2) :
										peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ?
											(0x0700 + (startingChannel -1) * 2) :
											(0x1800 + (startingChannel -1) * 2);
				channelType = e_CHANNEL_DWORD;
				break;
			default:
				return false;
			}
		}
		else
		{
			if(sAddress.find("B$") == 0)
			{
				// Free Bits

				// Possibles Address :
				// B$<starting address>/<number of bits> or B$<starting address> (for just 1 bit)
				blocAddress.clear();
				blocAddress.seekg(2);
				if(sAddress.find('/') == string::npos)
				{
					blocAddress >> std::hex >> startingAddress >> std::dec; // jbus address in hexa
					numberChannel = 1;
					channelType = e_CHANNEL_TOR;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> numberChannel;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(numberChannel < 1) 
						return false;

					channelType = e_CHANNEL_TOR;
				}

				if(!blocAddress.eof())
					return false;

				if( ( peraxDeviceType != DevIOIEPeraxEquipment::e_P400XI ||
					  (startingAddress < 0x1000 || (startingAddress + numberChannel - 1) > 0x15DB)
					) &&
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P200XM ||
					  (startingAddress < 0x1000 || (startingAddress + numberChannel - 1) > 0x118F)
					)
				  )
				{
					return false;
				}
			}
			else if(sAddress.find("W$") == 0)
			{
				// Free Words

				// Possibles Address :
				// W$<starting address>/<number of words> or W$<starting address> (for just 1 word)
				blocAddress.clear();
				blocAddress.seekg(2);
				if(sAddress.find('/') == string::npos)
				{
					blocAddress >> std::hex >> startingAddress >> std::dec;  // jbus address in hexa
					numberChannel = 1;
					channelType = e_CHANNEL_WORD;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> numberChannel;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(numberChannel < 1) 
						return false;

					channelType = e_CHANNEL_WORD;
				}

				if(!blocAddress.eof())
					return false;

				// The jbus address must be consistent
				if( 
					// Address range for P400XI
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P400XI ||
					  (startingAddress < 0x1600 || (startingAddress + numberChannel - 1) > 0x1BDB) &&
					  (startingAddress < 0x3000 || (startingAddress + numberChannel - 1) > 0x3BB6)
					) &&
					// Address range for P200XM
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P200XM ||
					 (startingAddress < 0x1400 || (startingAddress + numberChannel - 1) > 0x158F) &&
					 (startingAddress < 0x1800 || (startingAddress + numberChannel - 1) > 0x1B1F)
					)
				  )
					return false;
			}
			else
			{
				// Bad address
				return false;
			}
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}

bool DevIOIEPeraxActionHistorical::decodeAddressP16XT(const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	try 
	{
		//////////
		// BITS //
		//////////
		if(!decodeAddressP16XT_Bits(address, startingAddress, channelType))
		{
			///////////
			// WORDS //
			///////////
			if(!decodeAddressP16XT_Words(address, startingAddress, channelType))
			{
				//////////////////
				// DOUBLE WORDS //
				//////////////////
				if(!decodeAddressP16XT_Doubles(address, startingAddress, channelType))
				{
					//////////////////
					// FREE ADDRESS //
					//////////////////
					if(!decodeAddressP16XT_FreeAddress(address, startingAddress, channelType))
					{
						return false;
					}
				}
			}
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}


bool DevIOIEPeraxActionHistorical::decodeAddressP16XT_Bits(const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	char c2;
	USHORT startingChannel;
	USHORT numberChannel;
	USHORT minChannel;
	USHORT maxChannel;

	std::string sAddress;
	blocAddress >> sAddress;

	
	try 
	{
		channelType = e_CHANNEL_TOR;
		std::string str;

		//////////
		// BITS //
		//////////
		if(sAddress.find("B") == 0 && isdigit(sAddress[1]))
		{
			// Possibles Address :
			// B1 to B8 for a single data
			// B<number>/<quantity> for a bloc (number= 1..8, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 0x49;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1000 + startingChannel - 1; // 0x1000 to 0x1049
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_SD") != string::npos)
		{
			// Possibles Address :
			// W9_SD to W10_SD for a single data
			// W<number>_SD/<quantity> for a bloc (number= 9..10, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_SD"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1000 + startingChannel -1; // 0x1008 to 0x1009
		}
		else if(!sAddress.compare("BD"))
		{
			// Battery defect Address :

			startingAddress = 0x100A;
		}
		else if(sAddress.find("FR") == 0 && sAddress.find("_H") != string::npos)
		{
			// Possibles Address :
			// FR1_H to FR8_H for a single data
			// FR<number>_H/<quantity> for a bloc (number= 1..8, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(2);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_H"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1010 + startingChannel -1; // 0x1010 to 0x1017
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_H") != string::npos)
		{
			// Possibles Address :
			// W9_H to W10_H for a single data
			// W<number>_H/<quantity> for a bloc (number= 9..10, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_H"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1010 + startingChannel -1; // 0x1018 to 0x1019
		}
		else if(sAddress.find("FR") == 0 && sAddress.find("_L") != string::npos)
		{
			// Possibles Address :
			// FR1_L to FR8_L for a single data
			// FR<number>_L/<quantity> for a bloc (number= 1..8, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(2);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_L"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1020 + startingChannel -1; // 0x1020 to 0x1027
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_L") != string::npos)
		{
			// Possibles Address :
			// W9_L to W10_L for a single data
			// W<number>_L/<quantity> for a bloc (number= 9..10, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_L"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1020 + startingChannel -1; // 0x1028 to 0x1029
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_FL") != string::npos)
		{
			// Possibles Address :
			// W9_FL to W10_FL for a single data
			// W<number>_FL/<quantity> for a bloc (number= 9..10, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_FL"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1030 + startingChannel -1; // 0x1038 to 0x1039
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_NV") != string::npos)
		{
			// Possibles Address :
			// W9_NV to W10_NV for a single data
			// W<number>_NV/<quantity> for a bloc (number= 9..10, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
				return false;
			}

			if(str.compare("_NV"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1040 + startingChannel -1; // 0x1048 to 0x1049
		}
		else
		{
			// Bad address
			return false;
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}

bool DevIOIEPeraxActionHistorical::decodeAddressP16XT_Words(const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	char c2;
	USHORT startingChannel;
	USHORT numberChannel;
	USHORT minChannel;
	USHORT maxChannel;

	std::string sAddress;
	blocAddress >> sAddress;

	
	try 
	{
		channelType = e_CHANNEL_WORD;
		std::string str;

		///////////
		// WORDS //
		///////////
		if(sAddress.find("W") == 0 && isdigit(sAddress[1]) && (sAddress.length() <= 4 || sAddress.find('/') <= 3))
		{
			// Possibles Address :
			// W1 to W10 for a single data
			// W<number>/<quantity> for a bloc (number= 1..10, quantity <= 10) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 0xC9;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1400 + startingChannel - 1; // 0x1400 to 0x14C9
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_MIN") != string::npos)
		{
			// Possibles Address :
			// W1_MIN0 to W10_MIN0, W1_MIN1 to W10_MIN1, W1_MIN2 to W10_MIN2, W1_MIN3 to W10_MIN3, for a single data
			// W<number>_MIN<z>/<quantity> for a bloc (number= 1..10, z = 0..3, quantity <= 10) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(str.compare("_MIN0") && str.compare("_MIN1") && str.compare("_MIN2") && str.compare("_MIN3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			if(!str.compare("_MIN0"))
			{
				startingAddress = 0x1410 + startingChannel -1; // 0x1410 to 0x1419
			}
			else if(!str.compare("_MIN1"))
			{
				startingAddress = 0x1420 + startingChannel -1; // 0x1420 to 0x1429
			}
			else if(!str.compare("_MIN2"))
			{
				startingAddress = 0x1430 + startingChannel -1; // 0x1430 to 0x1439
			}
			else if(!str.compare("_MIN3"))
			{
				startingAddress = 0x1440 + startingChannel -1; // 0x1440 to 0x1449
			}
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_MAX") != string::npos)
		{
			// Possibles Address :
			// W1_MAX0 to W10_MAX0, W1_MAX1 to W10_MAX1, W1_MAX2 to W10_MAX2, W1_MAX3 to W10_MAX3, for a single data
			// W<number>_MAX<z>/<quantity> for a bloc (number= 1..10, z = 0..3, quantity <= 10) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(str.compare("_MAX0") && str.compare("_MAX1") && str.compare("_MAX2") && str.compare("_MAX3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			if(!str.compare("_MAX0"))
			{
				startingAddress = 0x1450 + startingChannel -1; // 0x1450 to 0x1459
			}
			else if(!str.compare("_MAX1"))
			{
				startingAddress = 0x1460 + startingChannel -1; // 0x1460 to 0x1469
			}
			else if(!str.compare("_MAX2"))
			{
				startingAddress = 0x1470 + startingChannel -1; // 0x1470 to 0x1479
			}
			else if(!str.compare("_MAX3"))
			{
				startingAddress = 0x1480 + startingChannel -1; // 0x1480 to 0x1489
			}
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_AVG") != string::npos)
		{
			// Possibles Address :
			// W1_AVG9 to W10_AVG0, W9_AVG1 to W10_AVG1, W9_AVG2 to W10_AVG2, W9_AVG3 to W10_AVG3, for a single data
			// W<number>_AVG<z>/<quantity> for a bloc (number= 9..10, z = 0..3, quantity <= 2) 
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(str.compare("_AVG0") && str.compare("_AVG1") && str.compare("_AVG2") && str.compare("_AVG3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			if(!str.compare("_AVG0"))
			{
				startingAddress = 0x1490 + startingChannel -1; // 0x1498 to 0x1499
			}
			else if(!str.compare("_AVG1"))
			{
				startingAddress = 0x14A0 + startingChannel -1; // 0x14A8 to 0x14A9
			}
			else if(!str.compare("_AVG2"))
			{
				startingAddress = 0x14B0 + startingChannel -1; // 0x14B8 to 0x14B9
			}
			else if(!str.compare("_AVG3"))
			{
				startingAddress = 0x14C0 + startingChannel -1; // 0x14C8 to 0x14C9
			}
		}
		else if(!sAddress.compare("BAT"))
		{
			// Battery current Address :

			startingAddress = 0x140A;
		}
		else
		{
			// Bad address
			return false;
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}

bool DevIOIEPeraxActionHistorical::decodeAddressP16XT_Doubles(const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	char c2;
	USHORT startingChannel;
	USHORT numberChannel;
	USHORT minChannel;
	USHORT maxChannel;

	std::string sAddress;
	blocAddress >> sAddress;

	
	try 
	{
		channelType = e_CHANNEL_DWORD;
		std::string str;

		//////////////////
		// DOUBLE WORDS //
		//////////////////
		if(sAddress.find("D") == 0 && isdigit(sAddress[1]))
		{
			blocAddress.clear();
			blocAddress.seekg(1);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = (0x5f + 1) / 2;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1800 + (startingChannel -1) * 2; // 0x1800 to 0x185F
		}
		else if(sAddress.find("DW") == 0 && isdigit(sAddress[2]) && (sAddress.length() == 3 || sAddress.find("/") == 3))
		{
			// Possibles Address :
			// DW1 to DW8 for a single data
			// DW<number>/<quantity> for a bloc (number= 1..8, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(2);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			startingAddress = 0x1800 + 2 * startingChannel - 2; // 0x1800 to 0x180F
		}
		else if(sAddress.find("DW") == 0 && sAddress.find("_") != string::npos)
		{
			// Possibles Address :
			// DW1_T to DW8_T, DW1_0 to DW8_0, DW1_1 to DW8_1, DW1_2 to DW8_2, DW1_3 to DW8_3 for a single data
			// DW<number>_<z>/<quantity> for a bloc (number= 1..8, z = T,0..3, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(2);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingChannel >> str;
				numberChannel =  1; // Single data
			}
			else
			{
				blocAddress >> startingChannel >> str >> c2 >> numberChannel;

				if(c2 != '/')
					return false;

				if(numberChannel < 1) 
					return false;
			}

			if(str.compare("_T") && str.compare("_0") && str.compare("_1") && str.compare("_2") && str.compare("_3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			if(!str.compare("_T"))
			{
				startingAddress = 0x1810 + 2*startingChannel -2; // 0x1810 to 0x181F
			}
			else if(!str.compare("_0"))
			{
				startingAddress = 0x1820 + 2*startingChannel -2; // 0x1820 to 0x182F
			}
			else if(!str.compare("_1"))
			{
				startingAddress = 0x1830 + 2*startingChannel -2; // 0x1830 to 0x183F
			}
			else if(!str.compare("_2"))
			{
				startingAddress = 0x1840 + 2*startingChannel -2; // 0x1840 to 0x184F
			}
			else if(!str.compare("_3"))
			{
				startingAddress = 0x1850 + 2*startingChannel -2; // 0x1850 to 0x185F
			}
		}
		else
		{
			// Bad address
			return false;
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}

bool DevIOIEPeraxActionHistorical::decodeAddressP16XT_FreeAddress(const PUCHAR address, USHORT &startingAddress, enum e_PeraxChannelType &channelType) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	std::string sAddress;
	blocAddress >> sAddress;

	char c1;
	USHORT numberChannel;

	try 
	{
		// Minimum 2 characters and the first char does not be a digit
		if(sAddress.length() < 2 || isdigit(sAddress[0]))
		{
			return false;
		}
		else
		{
			std::string str;

			if(sAddress.find("B$") == 0)
			{
				// Free Bits

				// Possibles Address :
				// B$<starting address>/<number of bits> or B$<starting address> (for just 1 bit)
				blocAddress.clear();
				blocAddress.seekg(2);
				if(sAddress.find('/') == string::npos)
				{
					blocAddress >> std::hex >> startingAddress >> std::dec;  // jbus address in hexa
					numberChannel = 1;
					channelType = e_CHANNEL_TOR;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> numberChannel;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(numberChannel < 1) 
						return false;

					channelType = e_CHANNEL_TOR;
				}

				if(!blocAddress.eof())
					return false;

				if( (startingAddress < 0x1000 || (startingAddress + numberChannel - 1) > 0x100A) &&
					(startingAddress < 0x1010 || (startingAddress + numberChannel - 1) > 0x1019) &&
					(startingAddress < 0x1020 || (startingAddress + numberChannel - 1) > 0x1029) &&
					(startingAddress < 0x1038 || (startingAddress + numberChannel - 1) > 0x1039) &&
					(startingAddress < 0x1048 || (startingAddress + numberChannel - 1) > 0x1049)
				  )
					return false;
			}
			else if(sAddress.find("W$") == 0)
			{
				// Free Bits

				// Possibles Address :
				// W$<starting address>/<number of words> or W$<starting address> (for just 1 word)
				blocAddress.clear();
				blocAddress.seekg(2);
				if(sAddress.find('/') == string::npos)
				{
					blocAddress >> std::hex >> startingAddress >> std::dec;  // jbus address in hexa
					numberChannel = 1;
					channelType = e_CHANNEL_WORD;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> numberChannel;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(numberChannel < 1) 
						return false;

					channelType = e_CHANNEL_WORD;
				}

				if(!blocAddress.eof())
					return false;

				// The jbus address must be consistent
				if( (startingAddress < 0x1400 || (startingAddress + numberChannel - 1) > 0x140A) &&
					(startingAddress < 0x1410 || (startingAddress + numberChannel - 1) > 0x1419) &&
					(startingAddress < 0x1420 || (startingAddress + numberChannel - 1) > 0x1429) &&
					(startingAddress < 0x1430 || (startingAddress + numberChannel - 1) > 0x1439) &&
					(startingAddress < 0x1440 || (startingAddress + numberChannel - 1) > 0x1449) &&
					(startingAddress < 0x1450 || (startingAddress + numberChannel - 1) > 0x1459) &&
					(startingAddress < 0x1460 || (startingAddress + numberChannel - 1) > 0x1469) &&
					(startingAddress < 0x1470 || (startingAddress + numberChannel - 1) > 0x1479) &&
					(startingAddress < 0x1480 || (startingAddress + numberChannel - 1) > 0x1489) &&
					(startingAddress < 0x1498 || (startingAddress + numberChannel - 1) > 0x1499) &&
					(startingAddress < 0x14A8 || (startingAddress + numberChannel - 1) > 0x14A9) &&
					(startingAddress < 0x14B8 || (startingAddress + numberChannel - 1) > 0x14B9) &&
					(startingAddress < 0x14C8 || (startingAddress + numberChannel - 1) > 0x14C9) &&

					(startingAddress < 0x1800 || (startingAddress + numberChannel - 1) > 0x185F ) 
				  )
					return false;
			}
			else
			{
				// Bad address
				return false;
			}
		}
	} 

	catch ( ... )
	{
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}



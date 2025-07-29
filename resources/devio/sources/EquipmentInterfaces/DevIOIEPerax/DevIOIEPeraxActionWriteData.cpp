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
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxActionWriteData.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
//#include "DevIOIEPeraxPduValue.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionWriteData
//-----------------------------------------------------------------------------
DevIOIEPeraxActionWriteData::DevIOIEPeraxActionWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIEPeraxActionReadWriteData(readWriteRequest)
{
}

std::string DevIOIEPeraxActionWriteData::traceName() const
{
	return "writing data";
}

VOID DevIOIEPeraxActionWriteData::start(DevIOIEPeraxEquipment & equipment)
{
	//Verify that the equipment is connected to make transaction
	// Verifier que les conditions d'écriture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		( ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			 m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) ||
			( m_readWriteRequest->aucBlocAddress[0] == '\0' &&
				m_readWriteRequest->usNumberOfData >= 1 &&
				m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) ) )
	{
		for ( USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
		}
		setAllDataState( DEVIO_OK );
		return;
	}

	// Créer la trame d'écriture de table de données
	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);

	UCHAR ucFunctionCode;
	USHORT usStartingAddress, usQuantity = -1;
	enum PeraxDataFormat format;
	BOOL addressOk = FALSE;
	USHORT usErreur;

	std::string blocAdd = (char*)m_readWriteRequest->aucBlocAddress;
	std::string blocParam = (char*)m_readWriteRequest->aucBlocParameters;

	if ( (m_readWriteRequest->aucBlocAddress[0]  == '\0' || strstr((char*)m_readWriteRequest->aucBlocParameters, "-SINGLEWRITE")) &&
		 m_readWriteRequest->usNumberOfData == 1 &&
		 (	m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT ||
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		//
		// SINGLE DATA (NO BLOCK) or BLOC WITH -SINGLEWRITE OPTION
		//

		if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}

		if(m_readWriteRequest->aucBlocAddress[0]  == '\0' || !strstr((char*)m_readWriteRequest->aucBlocParameters, "-MODBUSFORMATBLOC")) 
		{
			//
			// SINGLE DATA (NO BLOCK) or BLOCK without MODBUS FORMAT and -SINGLEWRITE option
			//

			// Write single data -> function 5, 6 or 16
			addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax( equipment.peraxDeviceType(),
																			 m_readWriteRequest->sObject[0].aucAddress, 
																			 false, // No read (write)
																			 ucFunctionCode, usStartingAddress, usQuantity, format );	
		}
		else
		{
			// BLOC with -SINGLEWRITE option

			// Write just one data (object 0) of the bloc
			addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax( equipment.peraxDeviceType(),
																			 m_readWriteRequest->aucBlocAddress, 
																			 false, // No read (write)
																			 ucFunctionCode, usStartingAddress, usQuantity, format );	

			if(addressOk)
			{
				std::istringstream object0Add((char*)m_readWriteRequest->sObject[0].aucAddress);
				object0Add.exceptions( std::ios::failbit | std::ios::badbit );
				object0Add.clear();
				object0Add.seekg(0);

				char c1, c2, c3, c4;

				try 
				{
					if(ucFunctionCode == 5 || ucFunctionCode == 15)
					{
						// Write one bit
						usQuantity = 1;

						if(ucFunctionCode == 15)
							ucFunctionCode = 5;

						// Object 0 address must be : [B<byte number>/<bit number (0 to 7)>]
						USHORT usByteNumber, usBitNumber;
						object0Add >> c1 >> c2 >> usByteNumber >> c3 >> usBitNumber >> c4;

						if(c1 == '[' && c2 == 'B' && c3 == '/' && c4 == ']' && usByteNumber < 246 && usBitNumber < 8)
						{
							usStartingAddress +=  (usByteNumber * 8 + usBitNumber);
						}
						else
						{
							addressOk = false;
						}
							
					}
					else if(ucFunctionCode == 6)
					{
						// Write one word (2 bytes)
						usQuantity = 1;

						// Object 0 address must be : [W<word number>]
						USHORT usWordNumber;
						object0Add >> c1 >> c2 >> usWordNumber >> c3;

						if(c1 == '[' && c2 == 'W' && c3 == ']' && usWordNumber < 123)
						{
							usStartingAddress +=  usWordNumber;
						}
						else
						{
							addressOk = false;
						}
					}
					else if(ucFunctionCode == 16)
					{
						// Object 0 address must be : [D<double word number>] or [W<word number>]
						USHORT usDWordNumber;
						object0Add >> c1 >> c2 >> usDWordNumber >> c3;

						if(c1 == '[' && c2 == 'W' && c3 == ']' && usDWordNumber < 123)
						{
							// Write one word (2 bytes)
							usQuantity = 1;
							ucFunctionCode = 6;

							usStartingAddress +=  usDWordNumber;
						}
						else if(c1 == '[' && c2 == 'D' && c3 == ']' && usDWordNumber < 61)
						{
							// Write one double word (2 words = 4 bytes)
							usQuantity = 2;

							usStartingAddress +=  (usDWordNumber * 2);
						}
						else
						{
							addressOk = false;
						}
					}
					else
					{
						addressOk = false;
					}
				}

				catch ( ... )
				{
					addressOk = false;
				}
			}

		}

		// Original Condition
		if ( addressOk)
		{
			// if fct=5, type=bool and quantity=1
			// if fct=5, type=array of bool  and quantity=1
			// if fct=15, type=array of bool
			// if fct=6, type=short or ushort and quantity=1 
			// if fct=16, type=short or ushort and quantity=1 
			// if fct=16, type=long or ulong or float and quantity=2 (2 words)
			// if fct=16, type=array of char, uchar, byte, short or ushort
			// if fct=16, type=string
			if( (ucFunctionCode != 5 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_BOOL || usQuantity != 1) &&
				(ucFunctionCode != 5 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ARRAY 
				                     || m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_BOOL || usQuantity != 1) &&
				(ucFunctionCode != 15 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ARRAY 
				                      || m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_BOOL) &&
				(ucFunctionCode != 6 || (m_readWriteRequest->sObject[0].usType != DEVIO_DATA_SHORT && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_USHORT) 
				                     || usQuantity != 1) &&
				(ucFunctionCode != 16 || (m_readWriteRequest->sObject[0].usType != DEVIO_DATA_SHORT && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_USHORT) 
				                      || usQuantity != 1) &&
				(ucFunctionCode != 16 || (m_readWriteRequest->sObject[0].usType != DEVIO_DATA_LONG && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ULONG && 
										  m_readWriteRequest->sObject[0].usType != DEVIO_DATA_FLOAT) 
				                      || usQuantity != 2) &&
				(ucFunctionCode != 16 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ARRAY || 
				                         (m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_CHAR &&
										  m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_UCHAR &&
										  m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_BYTE &&
										  m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_SHORT &&
										  m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_USHORT))   &&
				(ucFunctionCode != 16 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_STRING)
			  )
			{	
				addressOk = FALSE;		
			}
		}

		if ( addressOk )
		{
			// Trame standard
			sSend.byModbusAddress = equipment.modbusAddress();
			sSend.byModbusFunction = ucFunctionCode;

			*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			if ( ucFunctionCode == 5 ) // write a single coil
			{
				if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
				{
					if(m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BOOL)
					{
						// Array of boolean elements (just one)
						*(PUSHORT)&sSend.abyPDU[2] = ( ((BOOL*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0] ? 0xFF00 : 0x0000 );				
					}
					else
					{
						setAllDataState( DEVIO_BAD_CONFIG );
						return;
					}
				}
				else
				{				
					*(PUSHORT)&sSend.abyPDU[2] = ( m_readWriteRequest->sObject[0].sValue.b ? 0xFF00 : 0x0000 );				
				}

				// Big endian
				std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
				sSend.usPDULen = 4;
			}
			else if ( ucFunctionCode == 15 ) // write multiple coils
			{
				// Must be an array of booleans
				if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_ARRAY && 
				   m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BOOL &&
				   m_readWriteRequest->sObject[0].sValue.sBuffer.usLength > 0 &&
				   m_readWriteRequest->sObject[0].sValue.sBuffer.usLength/sizeof(BOOL) <= 1968)
				{
					// number of coils (number of bytes / 4)
					USHORT numberOfCoils = m_readWriteRequest->sObject[0].sValue.sBuffer.usLength/sizeof(BOOL);

					*(PUSHORT)&sSend.abyPDU[2] = numberOfCoils; 
					std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

					*(PUSHORT)&sSend.abyPDU[4] = numberOfCoils / 8 + (numberOfCoils % 8 ? 1 : 0);

					int numByte=5, numBit=0;
					for (int i = 0; i < numberOfCoils; i++)
					{
						if (numBit == 0) sSend.abyPDU[numByte] = 0;
						if (((BOOL*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[i])
							sSend.abyPDU[numByte] |= 1 << numBit;
						numBit = (numBit + 1) % 8;
						if(numBit == 0)
							numByte++;
					}
					sSend.usPDULen = 5 + sSend.abyPDU[4];
				}
				else
				{
					setAllDataState( DEVIO_BAD_CONFIG );
					return;
				}
			}
			else // function 6 or 16 (write single or multiple words)
			{
				if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
				{
					if((m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR ||
					    m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
					    m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE) && 
					    m_readWriteRequest->sObject[0].sValue.sBuffer.usLength > 0 &&
					    m_readWriteRequest->sObject[0].sValue.sBuffer.usLength <= 246)
					{
						if(ucFunctionCode == 6)
						{
							// Array with just one or two elements (max 2 bytes = 1 word)
							sSend.abyPDU[2] = ((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0];
							sSend.abyPDU[3] = m_readWriteRequest->sObject[0].sValue.sBuffer.usLength > 1 ? 
								                ((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[1] : 0;
							sSend.usPDULen = 4;
						}
						else // function 16
						{
							// Array with more than two elements 

							// number of words (number of bytes / 2)
							USHORT numberOfWords = (m_readWriteRequest->sObject[0].sValue.sBuffer.usLength / 2) + 
														 (m_readWriteRequest->sObject[0].sValue.sBuffer.usLength % 2);
							*(PUSHORT)&sSend.abyPDU[2] = numberOfWords; 
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );						

							//Byte count											
							sSend.abyPDU[4] = numberOfWords * 2;	

							memcpy(&sSend.abyPDU[5], 
								   &((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0], 
								   m_readWriteRequest->sObject[0].sValue.sBuffer.usLength);

							if(m_readWriteRequest->sObject[0].sValue.sBuffer.usLength % 2 != 0)
							{
								sSend.abyPDU[5 + m_readWriteRequest->sObject[0].sValue.sBuffer.usLength + 1] = 0;
							}

							sSend.usPDULen = 5 + sSend.abyPDU[4];
						}
					}
					else if((m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_SHORT ||
					         m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT) &&
							 m_readWriteRequest->sObject[0].sValue.sBuffer.usLength > 0 &&
							 m_readWriteRequest->sObject[0].sValue.sBuffer.usLength <= 246)
					{
						if(ucFunctionCode == 6)
						{
							// Array with just one element (1 word)
							*(USHORT*)&sSend.abyPDU[2] = ((USHORT*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0];
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );						
							sSend.usPDULen = 4;
						}
						else
						{
							// Array with more than two elements 

							// number of words (number of bytes / 2)
							USHORT numberOfWords = m_readWriteRequest->sObject[0].sValue.sBuffer.usLength / 2;
							*(PUSHORT)&sSend.abyPDU[2] = m_readWriteRequest->sObject[0].sValue.sBuffer.usLength / 2; 
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );						

							//Byte count											
							sSend.abyPDU[4] = (BYTE)m_readWriteRequest->sObject[0].sValue.sBuffer.usLength;	

							for (int i = 0, j = 0; i <= m_readWriteRequest->sObject[0].sValue.sBuffer.usLength; i+=2, j++)
							{
								*(USHORT*)&sSend.abyPDU[5+i] = ((USHORT*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[j];
								std::swap( sSend.abyPDU[5+i], sSend.abyPDU[5+i+1] );
							}

							sSend.usPDULen = 5 + sSend.abyPDU[4];
						}
					}
					else
					{
						setAllDataState( DEVIO_BAD_CONFIG );
						return;
					}
				}
				else if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_STRING)
				{
					if(m_readWriteRequest->sObject[0].sValue.sBuffer.usLength > 0 &&
					   m_readWriteRequest->sObject[0].sValue.sBuffer.usLength <= 246)
					{
						if(ucFunctionCode == 6)
						{
							// String with just one wchar (max 2 bytes = 1 word)
							sSend.abyPDU[2] = ((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0];
							sSend.abyPDU[3] = ((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[1];
							sSend.usPDULen = 4;
						}
						else
						{
							// String with more than one wchar

							// number of words (number of bytes / 2)
							USHORT numberOfWords = (m_readWriteRequest->sObject[0].sValue.sBuffer.usLength / 2) + 
														 (m_readWriteRequest->sObject[0].sValue.sBuffer.usLength % 2);
							*(PUSHORT)&sSend.abyPDU[2] = numberOfWords; 
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );						

							//Byte count											
							sSend.abyPDU[4] = numberOfWords * 2;	

							for (int i = 0, j = 0; i <= m_readWriteRequest->sObject[0].sValue.sBuffer.usLength; i+=2, j++)
							{
								sSend.abyPDU[5+j] = ((BYTE*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[i];
							}
							sSend.usPDULen = 5 + sSend.abyPDU[4];
						}
					}
					else
					{
						setAllDataState( DEVIO_BAD_CONFIG );
						return;
					}
				}
				else // Single data (not array or string)
				{
					switch (ucFunctionCode)
					{
						case 6 :   //In case of write single word
							*(PUSHORT)&sSend.abyPDU[2] = m_readWriteRequest->sObject[0].sValue.us;
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
							sSend.usPDULen = 4;
							break;
						case 16:    //In case of write single word (quantity = 1) or double words (quantity = 2)
							*(PUSHORT)&sSend.abyPDU[2] = usQuantity; 
							std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );						
							//Byte count = quantity * 2
							sSend.abyPDU[4] = usQuantity * 2;	
							if(usQuantity == 1)
							{
								// one word
								*(PULONG)&sSend.abyPDU[5] = m_readWriteRequest->sObject[0].sValue.us;
								std::swap( sSend.abyPDU[5], sSend.abyPDU[6] );
							}
							else // quantity = 2
							{
								//word1 an 2   => big-endian double word   
								*(PULONG)&sSend.abyPDU[5] = m_readWriteRequest->sObject[0].sValue.ul;
								std::swap( sSend.abyPDU[5], sSend.abyPDU[8] );
								std::swap( sSend.abyPDU[6], sSend.abyPDU[7] );
							}
							// PDU len
							sSend.usPDULen = 5 + sSend.abyPDU[4];  //5 of header + 4 bytes of data(2words)						
							break;
						default: 
							setAllDataState( DEVIO_BAD_CONFIG );
							return;
					}
				}
			}
		}
	}
	else if ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			m_readWriteRequest->usNumberOfData >= 1 &&
			( m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
				m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		//
		// BLOCK OF DATA
		//

		if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT )
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}
		
		// Ecriture de bloc -> fonctions 5, 15, 6 ou 16	
		addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax( equipment.peraxDeviceType(),
			                                                             m_readWriteRequest->aucBlocAddress, 
																	     false, // No read (write)
																		 ucFunctionCode, usStartingAddress, usQuantity, format );	
		if(ucFunctionCode == 5)
		{
			// A bloc with just one Coil
			// Using Write Multiple Coils function with just one Coil
			ucFunctionCode = 15;
		}
		else if(ucFunctionCode == 6)
		{
			// A bloc with just one Register
			// Using Write Multiple Registers function with just one Register
			ucFunctionCode = 16;
		}

		// Number of data
		USHORT usNumberOfData;
		USHORT usLenDataPdu;
		switch (format)
		{
			case e_FORMAT_TOR :
			case e_FORMAT_TOR_ARRAY :
				{
					// One bit per data (quantity = number of bits)
					usNumberOfData = usQuantity;
					// 8 bits per byte
					usLenDataPdu = usNumberOfData / 8 + (usNumberOfData % 8 ? 1 : 0);
				}
				break;
			case e_FORMAT_WORD :
			case e_FORMAT_WORD_ARRAY :
				{
					// One word per data (quantity = number of words)
					usNumberOfData = usQuantity;
					// 1 word = 2 bytes
					usLenDataPdu = usNumberOfData * 2;
				}
				break;
			case e_FORMAT_DWORD :
			case e_FORMAT_REAL :
				{
					// 2 words per data (quantity = number of words)
					usNumberOfData = usQuantity / 2;
					// 2 words (4 bytes) per data
					usLenDataPdu = usNumberOfData * 4;
				}
				break;
			default :
				setAllDataState( DEVIO_BAD_CONFIG );
				return;
		}
		if(format == e_FORMAT_DWORD || format == e_FORMAT_REAL)
		{
			// Two words per data
			usNumberOfData = usQuantity / 2;
		}
		else
		{
			// One bit or one word per data
			usNumberOfData = usQuantity;
		}

		USHORT usNumberOfDataInRequest = 0;
		for (int i = 0; i < m_readWriteRequest->usNumberOfData; i++)
		{
			if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_ARRAY)
			{
				switch (m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType)
				{
					case DEVIO_DATA_BOOL :
						// Array of boolean
						usNumberOfDataInRequest += (m_readWriteRequest->sObject[i].sValue.sBuffer.usLength/sizeof(BOOL));
						break;
					case DEVIO_DATA_BYTE :
					case DEVIO_DATA_CHAR :
					case DEVIO_DATA_UCHAR :
						// Array of boolean
						usNumberOfDataInRequest += m_readWriteRequest->sObject[i].sValue.sBuffer.usLength;
						break;
					case DEVIO_DATA_SHORT :
					case DEVIO_DATA_USHORT :
						// Array of boolean
						usNumberOfDataInRequest += (m_readWriteRequest->sObject[i].sValue.sBuffer.usLength / 2);
						break;
				}
			}
			else if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_STRING)
			{
				usNumberOfDataInRequest += (m_readWriteRequest->sObject[i].sValue.sBuffer.usLength / 4);
			}
			else
			{
				// Not Array -> just one data
				usNumberOfDataInRequest += 1;
			}
		}

		if (addressOk && usNumberOfData == usNumberOfDataInRequest)
		{
			sSend.byModbusAddress = equipment.modbusAddress();
			sSend.byModbusFunction = ucFunctionCode;

			*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			// Muliple Coils or Registers

			*(PUSHORT)&sSend.abyPDU[2] = usQuantity;
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

			if (strstr((char*)m_readWriteRequest->aucBlocParameters, "-MODBUSFORMATBLOC"))
			{
				usErreur = DevIOPDUCommonEncoding(	DEVIO_PDU_MOTOROLA_CODING,
													DEVIO_MAX_IOTYPE,
													m_readWriteRequest.data(),
													m_modbusDataMaxPDUSize - 5,
													&sSend.abyPDU[5],
													&usLenDataPdu );		
			}
			else
			{
				USHORT usDataAddress, usDataQuantity;	
				enum PeraxDataFormat dataFormat;

				for (int i = 0; i < m_readWriteRequest->usNumberOfData; i++)
				{
					addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
																					 m_readWriteRequest->sObject[i].aucAddress, 
																					 false, // write
																					 ucFunctionCode,usDataAddress,usDataQuantity,dataFormat);

					if (addressOk && format == dataFormat && usDataAddress >=  usStartingAddress && usDataAddress < usStartingAddress + usQuantity)
					{
						switch (format)
						{
							case e_FORMAT_TOR :
								{
									USHORT usByteNumber = (usDataAddress - usStartingAddress) / 8;
									USHORT usBitNumber = (usDataAddress - usStartingAddress) % 8;
									sSend.abyPDU[5 + usByteNumber] |= (m_readWriteRequest->sObject[i].sValue.b ? 1 : 0) << usBitNumber;
								}
								break;
							case e_FORMAT_WORD :
								{
									USHORT usWordNumber = usDataAddress - usStartingAddress;
									*(PUSHORT)&sSend.abyPDU[5 + usWordNumber*2] = m_readWriteRequest->sObject[i].sValue.us;
									std::swap(sSend.abyPDU[5 + usWordNumber*2], sSend.abyPDU[5 + usWordNumber*2 + 1]);
								}
								break;
							case e_FORMAT_DWORD :
							case e_FORMAT_REAL :
								{
									USHORT usDWordNumber = (usDataAddress - usStartingAddress) / 2;
									*(PULONG)&sSend.abyPDU[5 + usDWordNumber*4] = m_readWriteRequest->sObject[i].sValue.ul;
									std::swap(sSend.abyPDU[5 + usDWordNumber*4], sSend.abyPDU[5 + usDWordNumber*4 + 3]);
									std::swap(sSend.abyPDU[5 + usDWordNumber*4 + 1], sSend.abyPDU[5 + usDWordNumber*4 + 2]);
								}
								break;
							case e_FORMAT_TOR_ARRAY :
								{
									if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_ARRAY && 
									   m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_BOOL &&
									   m_readWriteRequest->sObject[i].sValue.sBuffer.usLength > 0 &&
									   m_readWriteRequest->sObject[i].sValue.sBuffer.usLength/sizeof(BOOL) <= 1968)
									{
										USHORT usByteNumber, usBitNumber;
										for (int j = 0; j < usDataQuantity; j++)
										{
											usByteNumber = (usDataAddress + j - usStartingAddress) / 8;
											usBitNumber = (usDataAddress + j - usStartingAddress) % 8;
											sSend.abyPDU[5 + usByteNumber] |= (((BOOL*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[j] ? 1 : 0) << usBitNumber;
										}
									}
									else
									{
										setAllDataState( DEVIO_BAD_CONFIG );
										return;
									}
								}
								break;
							case e_FORMAT_WORD_ARRAY :
								{
									if((m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_SHORT ||
									    m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT) &&
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLength > 0 &&
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLength <= 246)
									{
										USHORT usWordNumber;
										for (int j = 0; j < usDataQuantity; j++)
										{
											usWordNumber = usDataAddress + j - usStartingAddress;
											*(PUSHORT)&sSend.abyPDU[5 + usWordNumber*2] = ((USHORT*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[j];
											std::swap(sSend.abyPDU[5 + usWordNumber*2], sSend.abyPDU[5 + usWordNumber*2 + 1]);
										}
									}
									else
									{
										setAllDataState( DEVIO_BAD_CONFIG );
										return;
									}
								}
								break;
							default :
								setAllDataState( DEVIO_BAD_CONFIG );
								return;
						}
					}
					else
					{
						setAllDataState( DEVIO_BAD_CONFIG );
						return;
					}
				}
			}

			sSend.abyPDU[4] = (BYTE)usLenDataPdu;
			sSend.usPDULen = usLenDataPdu + 5;
		}
		else
		{
			setAllDataState( DEVIO_BAD_CONFIG );
			return;
		}
	}
	else
	{
		// Erreur BAD_CONFIG
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	if ( addressOk )
	{
		// Envoyer la trame d'écriture de table de données
		USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
		if ( usErreur != DEVIO_OK )
		{
			setAllDataState( usErreur );
			return;
		}

		// Indiquer que l'action n'est pas terminée
		m_active = TRUE;
		
	}

	if ( !m_active )
	{
		setAllDataState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIEPeraxActionWriteData::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée = 
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setAllDataState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	// Valider l'écriture
	setAllDataState( DEVIO_OK );
}

USHORT DevIOIEPeraxActionWriteData::encodeDataPdu(
	const DevIOIEPeraxEquipment & equipment,
	USHORT usDataIndex,
	DEVIOIEDLLSENDRECEIVE & sSend
	)
{
	return 0;
}

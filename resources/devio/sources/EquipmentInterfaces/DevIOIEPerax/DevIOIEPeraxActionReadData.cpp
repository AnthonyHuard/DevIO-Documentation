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

#include "DevIOIEPeraxActionReadData.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionReadData
//-----------------------------------------------------------------------------
DevIOIEPeraxActionReadData::DevIOIEPeraxActionReadData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIEPeraxActionReadWriteData(readWriteRequest)
{
}

std::string DevIOIEPeraxActionReadData::traceName() const
{
	return "reading data";
}

VOID DevIOIEPeraxActionReadData::start(DevIOIEPeraxEquipment & equipment)
{
	
	//Verify that the equipment is connected to make transaction
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}
	UCHAR ucFunctionCode;
	USHORT usStartingAddress, usQuantity = -1;
	enum PeraxDataFormat format;
	BOOL addressOk = FALSE;
		
	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' &&
		 m_readWriteRequest->usNumberOfData == 1 &&
		 (	m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT ||
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		//
		// SINGLE DATA (NO BLOCK)
		//

		// remote reading of variables -> functions 1, 3
		addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
			                                                            m_readWriteRequest->sObject[0].aucAddress, 
																		true, // read
																		ucFunctionCode,usStartingAddress,usQuantity,format);

		// Original Condition
		if ( addressOk )
		{
			// if fct=1, type=bool and quantity=1
			// if fct=1, type=array of bool
			// if fct=3, type=short or ushort and quantity=1 
			// if fct=3, type=long or ulong or float and quantity=2 (2 words)
			// if fct=3, type=array of char, uchar, byte, short or ushort
			// if fct=3, type=string
			if( (ucFunctionCode != 1 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_BOOL || usQuantity != 1) &&
				(ucFunctionCode != 1 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ARRAY || m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_BOOL) &&
				(ucFunctionCode != 3 || (m_readWriteRequest->sObject[0].usType != DEVIO_DATA_SHORT && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_USHORT) 
				 || usQuantity != 1) &&
				(ucFunctionCode != 3 || (m_readWriteRequest->sObject[0].usType != DEVIO_DATA_LONG && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ULONG && m_readWriteRequest->sObject[0].usType != DEVIO_DATA_FLOAT) 
				 || usQuantity != 2) && 
				(ucFunctionCode != 3 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_ARRAY || 
				                        (m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_CHAR &&
										 m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_UCHAR &&
										 m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_BYTE &&
										 m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_SHORT &&
										 m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType != DEVIO_DATA_USHORT))    &&
				(ucFunctionCode != 3 || m_readWriteRequest->sObject[0].usType != DEVIO_DATA_STRING)
			  )
			{	
				addressOk = FALSE;		
			}
		}

	}
	else if ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			m_readWriteRequest->usNumberOfData >= 1 &&
			( m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT ||
				m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) )
	{

		//
		// BLOCK OF DATA
		//

		// reading block -> functions 1, 2, 3, 4		
		addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
			                                                            m_readWriteRequest->aucBlocAddress, 
																		true, // read
																		ucFunctionCode,usStartingAddress,usQuantity,format);
	}
	else
	{
		// error BAD_CONFIG
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	// create the fabric of reading data table
	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);
	
	if ( addressOk ) 
	{
		// Standard 
		sSend.byModbusAddress = equipment.modbusAddress();		
		sSend.byModbusFunction = ucFunctionCode;			
		
			*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			*(PUSHORT)&sSend.abyPDU[2] = usQuantity;
			std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

		sSend.usPDULen = 4; 	

		USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
	
		if ( usErreur != DEVIO_OK )
		{
			setAllDataState( usErreur );
			return;
		}

		// indicate that action is not over
		m_active = TRUE;
	}
	else
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		m_active = FALSE;
	}
}


VOID DevIOIEPeraxActionReadData::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{	
	// 	indicate that the action is over
	m_active = FALSE;

	// error in the lower layer modbus (already drawn)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{	
		setAllDataState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// error in the remote equipment = Error in the remote equipment
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	USHORT usErreur = DEVIO_OK;
	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' )
	{
		//
		// SINGLE DATA (NO BLOCK)
		//

		UCHAR ucFunctionCode;
		USHORT usStartingAddress, usQuantity = -1;	
		enum PeraxDataFormat format;
		
		BOOL addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
			                                                                 m_readWriteRequest->sObject[0].aucAddress, 
																		     true, // read
																		     ucFunctionCode,usStartingAddress,usQuantity,format);
		
		// Consistency already tested (addressOk is true)

		if ( ucFunctionCode == 1)
		{
			if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
			{
				if(m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BOOL)
				{
					// Array of boolean elements

					if (m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax / sizeof(BOOL) >= usQuantity) 
					{
						// (the config is inconsistent)
						
						USHORT usByteNumber = 0;
						USHORT usBitNumber = 0;
						m_readWriteRequest->sObject[0].sValue.sBuffer.usLength = 0;
						for (int i = 0; i < int(m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax / sizeof(BOOL)); i++)
						{
							if (pModbusEvent->abyPDU[0] > usByteNumber)
							{
								((BOOL*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[i] = (pModbusEvent->abyPDU[usByteNumber + 1] & (1 << usBitNumber) ? TRUE : FALSE);
								m_readWriteRequest->sObject[0].sValue.sBuffer.usLength += sizeof(BOOL);

								usBitNumber = (usBitNumber + 1) % 8;
								if(usBitNumber == 0)
									usByteNumber++;
							}
							else
							{
								// The frame is too small (the config is inconsistent)
								usErreur = DEVIO_BAD_CONFIG;
								break;
							}
						}
						m_readWriteRequest->sObject[0].sValue.sBuffer.usLength = min(pModbusEvent->abyPDU[0]*8*sizeof(BOOL), m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);
					}
					else
					{
						// The array is too small
						usErreur = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					// Element type is inconsistent
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				m_readWriteRequest->sObject[0].sValue.b = pModbusEvent->abyPDU[ 1 ];			
			}
		}
		else
		{	
			// Array or String
			if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_ARRAY)
			{
				memset(m_readWriteRequest->sObject[0].sValue.sBuffer.pvData, 0, m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);

				if (m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax >= usQuantity * 2) 
				{
					if(pModbusEvent->abyPDU[0] >= usQuantity * 2)
					{
						if(m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR ||
						   m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
						   m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)
						{
							// Array of 8 bits elements
							memcpy(&((char*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[0],
								   &pModbusEvent->abyPDU[1],
								   min(pModbusEvent->abyPDU[ 0 ], m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax));

							m_readWriteRequest->sObject[0].sValue.sBuffer.usLength = min(pModbusEvent->abyPDU[ 0 ], 
																						 m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);
						}
						else if(m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_SHORT ||
								m_readWriteRequest->sObject[0].sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT)
						{
							// Array of 16 bits elements
							for (int i = 1, j = 0; i <= pModbusEvent->abyPDU[ 0 ] && j < m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax/2; i+=2, j++)
							{
								// Big endian
								((USHORT*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[j] =
											pModbusEvent->abyPDU[i]*256 + pModbusEvent->abyPDU[i+1];			
							}
							m_readWriteRequest->sObject[0].sValue.sBuffer.usLength = min(pModbusEvent->abyPDU[ 0 ], 
																						 m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);
						}
						else
						{
							// Element type is inconsistent
							usErreur = DEVIO_BAD_CONFIG;
						}
					}
					else
					{
						// The frame is too small (the config is inconsistent)
						usErreur = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					// The array is too small
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
			else if(m_readWriteRequest->sObject[0].usType == DEVIO_DATA_STRING)
			{
				if (m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax >= usQuantity * 2)
				{
					if(pModbusEvent->abyPDU[0] >= usQuantity * 2)
					{
						memset(m_readWriteRequest->sObject[0].sValue.sBuffer.pvData, 0, m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);

						for (int i = 1; i <= pModbusEvent->abyPDU[ 0 ] && i <= m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax/2; i++)
						{
							((char*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[2*(i-1)] = pModbusEvent->abyPDU[i];
							((char*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[2*i - 1] = 0;
						}
						m_readWriteRequest->sObject[0].sValue.sBuffer.usLength = min(pModbusEvent->abyPDU[ 0 ] * 2, 
																					 m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax);

						// the string must be terminated by zero 
						if(((char*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax - 2] != 0)
						{
							((char*)m_readWriteRequest->sObject[0].sValue.sBuffer.pvData)[m_readWriteRequest->sObject[0].sValue.sBuffer.usLengthMax - 2] = 0;
						}
					}
					else
					{
						// The frame is too small (the config is inconsistent)
						usErreur = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					// The array is too small
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				// There are 2 cases for reading a data: Single word and Double words
				switch (pModbusEvent->abyPDU[ 0 ] )
				{
					case 2:   //Byte Receive = 2bytes = 1 word 
						// Big-endian aka Motorola			
						m_readWriteRequest->sObject[0].sValue.us =
									pModbusEvent->abyPDU[ 1 ]*256 + pModbusEvent->abyPDU[ 2 ];			
						break;
					case 4:	//Byte Receive = 4bytes = 2 words 
						//Big-endian words
						m_readWriteRequest->sObject[0].sValue.ul =
							  //Big-endian word multiplier = 256 * 256						  
									256 * 256 * (pModbusEvent->abyPDU[ 1 ]*256 + pModbusEvent->abyPDU[ 2 ]);							
						//Little-endian words
						m_readWriteRequest->sObject[0].sValue.ul +=
									pModbusEvent->abyPDU[ 3 ]*256 + pModbusEvent->abyPDU[ 4 ];		
						break;	
					default: // Array
						usErreur = DEVIO_BAD_CONFIG;
						break;
				}
			}
		}
	}
	else
	{
		//
		// BLOCK OF DATA
		//

		if(strstr((char*)m_readWriteRequest->aucBlocParameters, "-MODBUSFORMATBLOC"))
		{
			//Reading multi-Words or multi-bits
			usErreur = DevIOPDUCommonDecoding( DEVIO_PDU_MOTOROLA_CODING, DEVIO_MAX_IOTYPE,
	  										pModbusEvent->usPDULen - 1,
											pModbusEvent->abyPDU + 1, 
											m_readWriteRequest.data() );
		}
		else
		{

			UCHAR ucFunctionCode;
			USHORT usBlocStartingAddress, usDataAddress, usBlocQuantity, usDataQuantity;	
			enum PeraxDataFormat blocFormat, dataFormat;

			// We need block informations (using bloc address)
			BOOL addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
																				 m_readWriteRequest->aucBlocAddress, 
																				 true, // read
																				 ucFunctionCode,usBlocStartingAddress,usBlocQuantity,blocFormat);
			// Consistency already tested for the block address (addressOk is true)

			for (int i = 0; i < m_readWriteRequest->usNumberOfData && usErreur == DEVIO_OK; i++)
			{

				addressOk = DevIOIEPeraxActionReadWriteData::decodeAddressPerax(equipment.peraxDeviceType(), 
																				 m_readWriteRequest->sObject[i].aucAddress, 
																				 true, // read
																				 ucFunctionCode,usDataAddress,usDataQuantity,dataFormat);

				if (addressOk && blocFormat == dataFormat && usDataAddress >=  usBlocStartingAddress && usDataAddress < usBlocStartingAddress + usBlocQuantity)
				{
					// the data address is consistent with the block address (bloc format = data format and data address is in the range of address block)

					switch (dataFormat)
					{
						case e_FORMAT_TOR:
							{
								USHORT usByteNumber = (usDataAddress - usBlocStartingAddress) / 8;
								USHORT usBitNumber = (usDataAddress - usBlocStartingAddress) % 8;
								m_readWriteRequest->sObject[i].sValue.b = (pModbusEvent->abyPDU[usByteNumber + 1] & (1 <<usBitNumber ) ? TRUE : FALSE);
							}
							break;
						case e_FORMAT_WORD:
							{
								USHORT usWordNumber = usDataAddress - usBlocStartingAddress;
								m_readWriteRequest->sObject[i].sValue.us = pModbusEvent->abyPDU[usWordNumber*2 + 1] * 256 + 
																		   pModbusEvent->abyPDU[usWordNumber*2 + 2];
							}
							break;
						case e_FORMAT_DWORD:
						case e_FORMAT_REAL:
							{
								USHORT usDWordNumber = (usDataAddress - usBlocStartingAddress) / 2;
								m_readWriteRequest->sObject[i].sValue.ul =
											256 * 256 * (pModbusEvent->abyPDU[usDWordNumber*4 + 1]*256 + pModbusEvent->abyPDU[usDWordNumber*4 + 2]);							
								m_readWriteRequest->sObject[i].sValue.ul +=
											pModbusEvent->abyPDU[usDWordNumber*4 + 3]*256 + pModbusEvent->abyPDU[usDWordNumber*4 + 4];		
							}
							break;
						case e_FORMAT_TOR_ARRAY:
							{
								if (m_readWriteRequest->sObject[i].usType == DEVIO_DATA_ARRAY && 
									m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_BOOL)
								{
									// the object type is consistent (array of bool)

									if (usDataAddress + usDataQuantity - 1 < usBlocStartingAddress + usBlocQuantity && 
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax / sizeof(BOOL) >=  usDataQuantity)
									{
										// the number of TOR in the array is consistent with the block address

										USHORT usByteNumber = (usDataAddress - usBlocStartingAddress) / 8;
										USHORT usBitNumber = (usDataAddress - usBlocStartingAddress) % 8;
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLength = 0;
										for (int j = 0; j < usDataQuantity; j++)
										{
											if (pModbusEvent->abyPDU[0] > usByteNumber)
											{
												((BOOL*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[j] = (pModbusEvent->abyPDU[usByteNumber + 1] & (1 <<usBitNumber) ? TRUE : FALSE);
												m_readWriteRequest->sObject[i].sValue.sBuffer.usLength += sizeof(BOOL);

												usBitNumber = (usBitNumber + 1) % 8;
												if (usBitNumber == 0)
													usByteNumber++;
											}
											else
											{
												// The frame is too small (the config is inconsistent)
												usErreur = DEVIO_BAD_CONFIG;
												break;
											}
										}
									}
									else
									{
										// The array is too small or the number of TOR in the array is inconsistent
										usErreur = DEVIO_BAD_CONFIG;
									}
								}
								else
								{
									// Type is inconsistent
									usErreur = DEVIO_BAD_CONFIG;
								}
							}
							break;
						case e_FORMAT_WORD_ARRAY:
							{
								USHORT usWordNumber = usDataAddress - usBlocStartingAddress;

								if (m_readWriteRequest->sObject[i].usType == DEVIO_DATA_ARRAY && 
									(m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR ||
									 m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
									 m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE ||
									 m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_SHORT ||
									 m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT))
								{
									// the object type is consistent

									if (usDataAddress + usDataQuantity - 1 < usBlocStartingAddress + usBlocQuantity && 
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax >=  usDataQuantity * 2)
									{
										// the number of WORD in the array is consistent with the block address
										
										if(pModbusEvent->abyPDU[0] >= (usWordNumber + usDataQuantity) * 2)
										{
											memcpy(&((char*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[0],
												   &pModbusEvent->abyPDU[usWordNumber*2 + 1],
												   usDataQuantity * 2);

											if (m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_SHORT ||
												m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT)
											{
												for (int j = 0; j < usDataQuantity*2; j+=2)
												{
													// Big endian
													std::swap(((CHAR*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[j], 
															  ((CHAR*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[j+1]);
												}
											}
											m_readWriteRequest->sObject[i].sValue.sBuffer.usLength = usDataQuantity*2;
										}
										else
										{
											// The frame is too small (the config is inconsistent)
											usErreur = DEVIO_BAD_CONFIG;
										}
									}
									else
									{
										// The array is too small or the number of WORD in the array is inconsistent
										usErreur = DEVIO_BAD_CONFIG;
									}
								}
								else if (m_readWriteRequest->sObject[i].usType == DEVIO_DATA_STRING)
								{
									USHORT usWordNumber = usDataAddress - usBlocStartingAddress;

									if (usDataAddress + usDataQuantity - 1 < usBlocStartingAddress + usBlocQuantity && 
										m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax >=  usDataQuantity * 2)
									{
										// the number of WORD in the array is consistent with the block address
										
										if(pModbusEvent->abyPDU[0] >= (usWordNumber + usDataQuantity) * 2)
										{
											memset(m_readWriteRequest->sObject[i].sValue.sBuffer.pvData, 0, m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax);

											for (int j = 1; j <= pModbusEvent->abyPDU[ 0 ] && j <= m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax/2; j++)
											{
												((char*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[2*(j-1)] = pModbusEvent->abyPDU[j];
												((char*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[2*j - 1] = 0;
											}
											m_readWriteRequest->sObject[i].sValue.sBuffer.usLength = min(pModbusEvent->abyPDU[i] * 2, 
																										 m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax);

											// the string must be terminated by zero 
											if(((char*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax - 2] != 0)
											{
												((char*)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData)[m_readWriteRequest->sObject[i].sValue.sBuffer.usLengthMax - 2] = 0;
											}
										}
										else
										{
											// The frame is too small (the config is inconsistent)
											usErreur = DEVIO_BAD_CONFIG;
										}
									}
									else
									{
										// The array is too small or the number of WORD in the array is inconsistent
										usErreur = DEVIO_BAD_CONFIG;
									}
								}
								else
								{
									// Element type is inconsistent
									usErreur = DEVIO_BAD_CONFIG;
								}
							}
							break;
						default:
							usErreur = DEVIO_BAD_CONFIG;
							break;
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
		}
	}	
	setAllDataState( usErreur );
}

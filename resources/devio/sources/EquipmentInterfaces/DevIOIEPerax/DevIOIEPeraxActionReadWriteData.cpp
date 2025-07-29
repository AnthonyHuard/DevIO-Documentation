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

#include "DevIOIEPeraxActionReadWriteData.h"
#include "DevIOIEPeraxInterface.h"

//#include "DevIOIEPeraxDeviceInfo.h"
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionReadWriteData
//-----------------------------------------------------------------------------
DevIOIEPeraxActionReadWriteData::DevIOIEPeraxActionReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
	, m_active(FALSE)
	, m_modbusFrameSize(MODBUS_RTU_LEN_MAX_PDU)
{
}

BOOL DevIOIEPeraxActionReadWriteData::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionReadWriteData::setAllDataState(USHORT usState)
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}

bool DevIOIEPeraxActionReadWriteData::decodeAddressPerax(UINT peraxDeviceType, const PUCHAR address, bool read, UCHAR &functionCode, 
														 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
{
	bool result;
	try 
	{
		//P400XI and P200XM
		if(peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI || peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 || peraxDeviceType == DevIOIEPeraxEquipment::e_P200XM)
		{
			result = decodeAddressP400XI_P200XM(peraxDeviceType, address, read, functionCode, startingAddress, quantity, format) ;
		}
		else if(peraxDeviceType == DevIOIEPeraxEquipment::e_P16XT)
		{
			result = decodeAddressP16XT(address, read, functionCode, startingAddress,  quantity, format); 
		}
		else
		{
			// Perax Device Type not supported
			result = false;
		}

		// 2000 bits max for function 1, 1968 bits max for function 15, 125 words max for function 3 and 123 words max for function 16
		if(result && (functionCode == 1  && quantity > 2000 || 
			          functionCode == 15 && quantity > 1968 ||
					  functionCode == 3  && quantity > 125  ||
					  functionCode == 16 && quantity > 123)) 
			result = false;

		return result;
	} 

	catch ( ... )
	{
		return false;
	}
}

bool DevIOIEPeraxActionReadWriteData::decodeAddressP400XI_P200XM(UINT peraxDeviceType, const PUCHAR address, bool read, UCHAR &functionCode, 
																 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	char c1, c2;
	USHORT startingChannel;
	USHORT numberChannel;
	USHORT minChannel;
	USHORT maxChannel;

	std::string sAddress;
	blocAddress >> sAddress;

	
	try 
	{
		// Possibles Address :
		// B<number> W<number> D<number> R<number> WSP<number> RSP<number> B$<Modbus Add> W$<Modbus Add> for a single data
		// B<number>/<quantity> W<number>/<quantity> D<number>/<quantity> R<number>/<quantity> WSP<number>/<quantity> 
		// RSP<number>/<quantity> B$<Modbus Add>/<quantity> W$<Modbus Add>/<quantity> for a bloc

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
				functionCode = read == true ? 1 : numberChannel == 1 ? 5 : 15;
				quantity = numberChannel;
				format = e_FORMAT_TOR;
				startingAddress = (peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ? 0x0500 : 0x1000) + startingChannel -1;
				break;
			case 'W':
				functionCode = read == true ? 3 : numberChannel == 1 ? 6 : 16;
				quantity = numberChannel;
				format = e_FORMAT_WORD;
				// start address is different between P400XI and P200X
				startingAddress = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 
										(0x1600 + startingChannel -1) :
										peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ?
											(0x0600 + startingChannel -1) :
											(0x1400 + startingChannel -1);
				break;
			case 'D':
				functionCode = read == true ? 3 : 16;
				quantity = 2 * numberChannel; // double = 2 words
				format = e_FORMAT_DWORD;
				// start address is different between P400XI and P200X
				startingAddress = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ?
										(0x3000 + (startingChannel -1) * 2) :
										peraxDeviceType == DevIOIEPeraxEquipment::e_P200V4 ?
											(0x0700 + (startingChannel -1) * 2) :
											(0x1800 + (startingChannel -1) * 2);
				break;
			case 'R':
				functionCode = read == true ? 3 : 16;
				quantity = 2 * numberChannel; // reel = 2 words
				format = e_FORMAT_REAL;
				startingAddress = 0x5000 + (startingChannel -1) * 2;
				break;
			default:
				return false;
			}
		}
		else
		{
			// WSP<number> RSP<number> B$<Modbus Add> W$<Modbus Add> for a single data
			// WSP<number>/<quantity> RSP<number>/<quantity> B$<Modbus Add>/<quantity> W$<Modbus Add>/<quantity> for a bloc
			if(sAddress.find("WSP") == 0 || sAddress.find("RSP") == 0)
			{
				blocAddress.clear();
				blocAddress.seekg(3);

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
				maxChannel = sAddress.find("WSP") == 0 ? (peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 128 : 100) : (peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 64 : 50);

				// starting channel and number of channels must be consistent depending on the equipment
				if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
					return false;

				if(sAddress.find("WSP") == 0)
				{
					functionCode = read == true ? 3 : numberChannel == 1 ? 6 : 16;
					quantity = numberChannel;
					format = e_FORMAT_WORD;
					startingAddress = 0x2000 + startingChannel -1;
				}
				else if(sAddress.find("RSP") == 0)
				{
					functionCode = read == true ? 3 : 16;
					quantity = 2 * numberChannel; // reel = 2 words
					format = e_FORMAT_REAL;
					// start address is different between P400XI and P200X
					startingAddress = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? (0x2080 + (startingChannel -1) * 2) : (0x2100 + (startingChannel -1) * 2);
				}
			}
			else if(sAddress.compare("ST_NAME") == 0)
			{
				// Station name : single data only (no block)

				// Read only
				if(!read)
					return false;

				functionCode = 3;

				// The station name : 24 characters (12 words) for P400XI, 22 characters (11 words) for P200XM
				quantity = peraxDeviceType == DevIOIEPeraxEquipment::e_P400XI ? 12 : 11;
				format = e_FORMAT_WORD_ARRAY;

				startingAddress = 0x2D00;
				
			}
			else if(sAddress.find("B$") == 0)
			{
				// Free Bits

				// Possibles Address :
				// B$<starting address>/<number of bits> or B$<starting address> (for just 1 bit)
				blocAddress.clear();
				blocAddress.seekg(2);
				if(sAddress.find('/') == string::npos)
				{
					blocAddress >> std::hex >> startingAddress >> std::dec; // jbus address in hexa
					quantity = 1;
					format = e_FORMAT_TOR;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> quantity;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(quantity < 1) 
						return false;

					format = e_FORMAT_TOR_ARRAY;
				}

				if(!blocAddress.eof())
					return false;

				if( ( peraxDeviceType != DevIOIEPeraxEquipment::e_P400XI ||
					  (startingAddress < 0x1000 || (startingAddress + quantity - 1) > 0x15DB)
					) &&
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P200XM ||
					  (startingAddress < 0x1000 || (startingAddress + quantity - 1) > 0x118F)
					)
				  )
					return false;

				functionCode = read == true ? 1 : quantity == 1 ? 5 : 15;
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
					quantity = 1;
					format = e_FORMAT_WORD;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c1 >> quantity;  // jbus address in hexa

					if(c1 != '/')
						return false;

					if(quantity < 1) 
						return false;

					format = e_FORMAT_WORD_ARRAY;
				}

				if(!blocAddress.eof())
					return false;

				// The jbus address must be consistent
				if( 
					// Address range for P400XI
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P400XI ||
					  (startingAddress < 0x1600 || (startingAddress + quantity - 1) > 0x1BDB) &&
					  (startingAddress < 0x3000 || (startingAddress + quantity - 1) > 0x3BB6) &&
					  (startingAddress < 0x5000 || (startingAddress + quantity - 1) > 0x5BB6) &&
					  (startingAddress < 0x2000 || (startingAddress + quantity - 1) > 0x207F) &&
					  (startingAddress < 0x0001 || (startingAddress + quantity - 1) > 0x0004) &&
					  (startingAddress < 0x2D00 || (startingAddress + quantity - 1) > 0x2D0B || read == false)
					) &&
					// Address range for P200XM
					( peraxDeviceType != DevIOIEPeraxEquipment::e_P200XM ||
					 (startingAddress < 0x1400 || (startingAddress + quantity - 1) > 0x158F) &&
					 (startingAddress < 0x1800 || (startingAddress + quantity - 1) > 0x1B1F) &&
					 (startingAddress < 0x5000 || (startingAddress + quantity - 1) > 0x531E) &&
					 (startingAddress < 0x2000 || (startingAddress + quantity - 1) > 0x2063) &&
					 (startingAddress < 0x2100 || (startingAddress + quantity - 1) > 0x2163) &&
					 (startingAddress < 0x2D00 || (startingAddress + quantity - 1) > 0x2D0A || read == false) &&
					 (startingAddress < 0x2700 || (startingAddress + quantity - 1) > 0x2777) &&
					 (startingAddress < 0x2800 || (startingAddress + quantity - 1) > 0x280F) &&
					 (startingAddress < 0x2850 || (startingAddress + quantity - 1) > 0x285F) &&
					 (startingAddress < 0x2900 || (startingAddress + quantity - 1) > 0x293F)
					)
				  )
					return false;

				functionCode = read == true ? 3 : quantity == 1 ? 6 : 16;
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT(const PUCHAR address, bool read, UCHAR &functionCode, 
														 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
{
	try 
	{
		//////////
		// BITS //
		//////////
		if(!decodeAddressP16XT_Bits(address, read, functionCode, startingAddress, quantity, format))
		{
			///////////
			// WORDS //
			///////////
			if(!decodeAddressP16XT_Words(address, read, functionCode, startingAddress, quantity, format))
			{
				//////////////////
				// DOUBLE WORDS //
				//////////////////
				if(!decodeAddressP16XT_Doubles(address, read, functionCode, startingAddress, quantity, format))
				{
					/////////////////////
					// WORD SET POINTS //
					/////////////////////
					if(!decodeAddressP16XT_WordSetPoints(address, read, functionCode, startingAddress, quantity, format))
					{
						///////////////////////
						// DOUBLE SET POINTS //
						///////////////////////
						if(!decodeAddressP16XT_DoubleSetPoints(address, read, functionCode, startingAddress, quantity, format))
						{
							/////////////////////
							// REAL SET POINTS //
							/////////////////////
							if(!decodeAddressP16XT_RealSetPoints(address, read, functionCode, startingAddress, quantity, format))
							{
								///////////////////////
								// TELEPHONE / CYCLE //
								///////////////////////
								if(!decodeAddressP16XT_TelCycle(address, read, functionCode, startingAddress, quantity, format))
								{
									//////////////////
									// FREE ADDRESS //
									//////////////////
									if(!decodeAddressP16XT_FreeAddress(address, read, functionCode, startingAddress, quantity, format))
									{
										return false;
									}
								}
							}
						}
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


bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_Bits(const PUCHAR address, bool read, UCHAR &functionCode, 
															  USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	format = e_FORMAT_TOR;

	try 
	{
		std::string str;

		//////////
		// BITS //
		//////////
		if(sAddress.find("B") == 0 && isdigit(sAddress[1]))
		{
			// Possibles Address :
			// B1 to B8 for a single data
			// B<number>/<quantity> for a bloc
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
			startingAddress = 0x1000 + startingChannel -1; // 0x1008 to 0x1009
		}
		else if(!sAddress.compare("BD"))
		{
			// Battery defect Address :

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = 1;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 1;
			quantity = numberChannel;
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_Words(const PUCHAR address, bool read, UCHAR &functionCode, 
															   USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	
	format = e_FORMAT_WORD;

	try 
	{
		std::string str;

		///////////
		// WORDS //
		///////////
		if(sAddress.find("W") == 0 && isdigit(sAddress[1]))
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
			maxChannel = 0xc9 + 1;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = numberChannel;
			startingAddress = 0x1400 + startingChannel -1; // 0x1400 to 0x14C9
		}
		else if(!sAddress.compare("BAT"))
		{
			// Battery current Address :

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = 1;
			startingAddress = 0x140A;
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = numberChannel;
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = numberChannel;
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_Doubles(const PUCHAR address, bool read, UCHAR &functionCode, 
																 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	
	format = e_FORMAT_DWORD;

	try 
	{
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = numberChannel * 2;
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = 2*numberChannel; // 2 words for a double
			startingAddress = 0x1800 + 2*startingChannel -2; // 0x1800 to 0x180F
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

			// Read only
			if(!read)
				return false;

			functionCode = 3;
			quantity = 2*numberChannel; // 2 words for a double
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_WordSetPoints(const PUCHAR address, bool read, UCHAR &functionCode, 
																	   USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	
	format = e_FORMAT_WORD;

	try 
	{
		std::string str;

		/////////////////////
		// WORD SET POINTS //
		/////////////////////
		if(sAddress.find("W") == 0 && sAddress.find("_TCP") != string::npos)
		{
			// Possibles Address :
			// W1_TCP0 to W8_TCP0, W1_TCP1 to W8_TCP1, W1_TCP2 to W8_TCP2, W1_TCP3 to W8_TCP3 for a single data
			// W<number>_TCP<z>/<quantity> for a bloc (number= 1..8, z = 0..3, quantity <= 8) 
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

			if(str.compare("_TCP0") && str.compare("_TCP1") && str.compare("_TCP2") && str.compare("_TCP3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = numberChannel;
			if(!str.compare("_TCP0"))
			{
				startingAddress = 0x2000 + startingChannel -1; // 0x2000 to 0x2007
			}
			else if(!str.compare("_TCP1"))
			{
				startingAddress = 0x2030 + startingChannel -1; // 0x2030 to 0x2037
			}
			else if(!str.compare("_TCP2"))
			{
				startingAddress = 0x2060 + startingChannel -1; // 0x2060 to 0x2067
			}
			else if(!str.compare("_TCP3"))
			{
				startingAddress = 0x2090 + startingChannel -1; // 0x2090 to 0x2097
			}
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_TMI") != string::npos)
		{
			// Possibles Address :
			// W1_TMI0 to W10_TMI0, W1_TMI1 to W10_TMI1, W1_TMI2 to W10_TMI2, W1_TMI3 to W0_TMI3 for a single data
			// W<number>_TMI<z>/<quantity> for a bloc (number= 1..10, z = 0..3, quantity <= 10) 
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

			if(str.compare("_TMI0") && str.compare("_TMI1") && str.compare("_TMI2") && str.compare("_TMI3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = numberChannel;
			if(!str.compare("_TMI0"))
			{
				startingAddress = 0x2010 + startingChannel -1; // 0x2010 to 0x2019
			}
			else if(!str.compare("_TMI1"))
			{
				startingAddress = 0x2040 + startingChannel -1; // 0x2040 to 0x2049
			}
			else if(!str.compare("_TMI2"))
			{
				startingAddress = 0x2070 + startingChannel -1; // 0x2070 to 0x2079
			}
			else if(!str.compare("_TMI3"))
			{
				startingAddress = 0x20A0 + startingChannel -1; // 0x20A0 to 0x20A9
			}
		}
		else if(!sAddress.compare("BAT_TMI0"))
		{
			// Battery current Address :

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 1;
			startingAddress = 0x201A;
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_TMA") != string::npos)
		{
			// Possibles Address :
			// W1_TMA0 to W10_TMA0, W1_TMA1 to W10_TMA1, W1_TMA2 to W10_TMA2, W1_TMA3 to W0_TMA3 for a single data
			// W<number>_TMA<z>/<quantity> for a bloc (number= 1..10, z = 0..3, quantity <= 10) 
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

			if(str.compare("_TMA0") && str.compare("_TMA1") && str.compare("_TMA2") && str.compare("_TMA3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = numberChannel;
			if(!str.compare("_TMA0"))
			{
				startingAddress = 0x2020 + startingChannel -1; // 0x2020 to 0x2029
			}
			else if(!str.compare("_TMA1"))
			{
				startingAddress = 0x2050 + startingChannel -1; // 0x2050 to 0x2049
			}
			else if(!str.compare("_TMA2"))
			{
				startingAddress = 0x2080 + startingChannel -1; // 0x2080 to 0x2079
			}
			else if(!str.compare("_TMA3"))
			{
				startingAddress = 0x20B0 + startingChannel -1; // 0x20B0 to 0x20B9
			}
		}
		else if((sAddress.find("WSTS") == 0 || sAddress.find("WETS") == 0) && sAddress.find("_") == 5 && isdigit(sAddress[4]) && isdigit(sAddress[6]))
		{
			// Possibles Address :
			// WSTS1_1 to WSTS4_1, WSTS1_2 to WSTS4_2, WSTS1_3 to WSTS4_3, WETS1_1 to WETS4_1, WETS1_2 to WETS4_2, WETS1_3 to WETS4_3 for a single data
			// WSTS<x>_<z>/<quantity> for a bloc (x= 1..4, z = 1..3, quantity <= 8) 
			USHORT startingSlot, numberHours, minSlot, maxSlot;
			blocAddress.clear();
			blocAddress.seekg(4);
			if(sAddress.find('/') == string::npos)
			{
				blocAddress >> startingSlot >> str;
				numberHours =  1; // Single data
			}
			else
			{
				blocAddress >> startingSlot >> str >> c2 >> numberHours;

				if(c2 != '/')
					return false;

				if(numberHours < 1) 
					return false;
			}

			if(str.compare("_1") && str.compare("_2") && str.compare("_3"))
				return false;

			if(!blocAddress.eof())
				return false;

			minSlot = 1;
			maxSlot = 4;

			// starting slot and number of slots must be consistent depending on the equipment
			if(startingSlot < minSlot || startingSlot > maxSlot || (2 * (startingSlot - 1) + numberHours) > 2 * maxSlot - ((sAddress.find("WSTS") == 0) ? 0 : 1))
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = numberHours;

			if(!str.compare("_1"))
			{
				startingAddress = 0x2100 + 2 * (startingSlot -1) + ((sAddress.find("WSTS") == 0) ? 0 : 1); // 0x2100 to 0x2107
			}
			else if(!str.compare("_2"))
			{
				startingAddress = 0x2110 + 2 * (startingSlot -1) + ((sAddress.find("WSTS") == 0) ? 0 : 1); // 0x2110 to 0x2117
			}
			else if(!str.compare("_3"))
			{
				startingAddress = 0x2120 + 2 * (startingSlot -1) + ((sAddress.find("WSTS") == 0) ? 0 : 1); // 0x2120 to 0x2127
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_DoubleSetPoints(const PUCHAR address, bool read, UCHAR &functionCode, 
																		 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	
	format = e_FORMAT_DWORD;

	try 
	{
		std::string str;

		///////////////////////
		// DOUBLE SET POINTS //
		///////////////////////
		if(sAddress.find("DSP") == 0 && isdigit(sAddress[3]))
		{
			// Possibles Address :
			// DSP1 to DSP8 for a single data
			// DSP<number>/<quantity> for a bloc (number= 1..8, quantity <= 8) 
			blocAddress.clear();
			blocAddress.seekg(3);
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

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 2*numberChannel; // 2 words for a double
			startingAddress = 0x2200 + 2*startingChannel -2; // 0x2200 to 0x220F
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_RealSetPoints(const PUCHAR address, bool read, UCHAR &functionCode, 
																	   USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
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

	
	format = e_FORMAT_REAL;

	try 
	{
		std::string str;

		///////////////////////
		// REAL SET POINTS //
		///////////////////////
		if(sAddress.find("W") == 0 && sAddress.find("_WG") != string::npos)
		{
			// Possibles Address :
			// W1_WG to W8_WG for a single data
			// W<number>_WG/<quantity> for a bloc (number= 1..8, quantity <= 8) 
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

			if(str.compare("_WG"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 1;
			maxChannel = 8;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || (startingChannel + numberChannel - 1) > maxChannel)
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 2*numberChannel; // 2 words for a real
			startingAddress = 0x2210 + 2*startingChannel -2; // 0x2210 to 0x221F
		}
		else if(sAddress.find("W") == 0 && sAddress.find("_PM") != string::npos)
		{
			// Possibles Address :
			// W9_PMI to W10_PMI, W9_PMA to W10_PMA for a single data
			// W<number>_PM<z>/<quantity> for a bloc (number= 9..10, z = [I,A], quantity <= 2) 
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

			if(str.compare("_PMI") && str.compare("_PMA"))
				return false;

			if(!blocAddress.eof())
				return false;

			minChannel = 9;
			maxChannel = 10;

			// starting channel and number of channels must be consistent depending on the equipment
			if(startingChannel < minChannel || startingChannel > maxChannel)
				return false;

			if( (!sAddress.compare("W9_PMI") && numberChannel > 4) ||
				(!sAddress.compare("W9_PMA") && numberChannel > 3) ||
				(!sAddress.compare("W10_PMI") && numberChannel > 2) ||
				(!sAddress.compare("W10_PMA") && numberChannel > 1) )
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 2*numberChannel;
			if(!str.compare("W9_PMI"))
			{
				startingAddress = 0x2220;
			}
			else if(!str.compare("W9_PMA"))
			{
				startingAddress = 0x2222;
			}
			else if(!str.compare("W10_PMI"))
			{
				startingAddress = 0x2224;
			}
			else if(!str.compare("W10_PMA"))
			{
				startingAddress = 0x2226;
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



bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_TelCycle(const PUCHAR address, bool read, UCHAR &functionCode, 
																  USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	std::string sAddress;
	blocAddress >> sAddress;

	
	format = e_FORMAT_WORD_ARRAY;

	try 
	{
		std::string str;

		///////////////////////
		// TELEPHONE / CYCLE //
		///////////////////////

		if(sAddress.find("TEL_") == 0 && sAddress.length() == 5 && !isdigit(sAddress[4]))
		{
			// Possibles Address :
			// TEL_A to TEL_E for a single data (only)
			blocAddress.clear();
			blocAddress.seekg(4);
			blocAddress >> str;

			if(str < "A" || str > "E")
				return false;

			if(!blocAddress.eof())
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 10; // Telephone number on 20 characters (10 words)
			startingAddress = 0x2130 + ((str.c_str())[0] - 'A') * 0x10; // 0x2130 to 0x2170
		}
		else if(sAddress.find("STEL_") == 0 && sAddress.length() == 6 && isdigit(sAddress[5]))
		{
			// Possibles Address :
			// STEL_1 or STEL_2 for a single data (only)
			blocAddress.clear();
			blocAddress.seekg(5);
			blocAddress >> str;

			if(str < "1" || str > "2")
				return false;

			if(!blocAddress.eof())
				return false;

			// Read or Write
			functionCode = read == true ? 3 : 16;
			quantity = 16; // Script on 32 characters (16 words)
			startingAddress = 0x2180 + ((str.c_str())[0] - '1') * 0x10; // 0x2180 or 0x2190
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

bool DevIOIEPeraxActionReadWriteData::decodeAddressP16XT_FreeAddress(const PUCHAR address, bool read, UCHAR &functionCode, 
																	 USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format) 
{
	std::istringstream blocAddress((char*)address);
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );

	std::string sAddress;
	blocAddress >> sAddress;

	char c2;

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
					quantity = 1;
					format = e_FORMAT_TOR;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c2 >> quantity;  // jbus address in hexa

					if(c2 != '/')
						return false;

					if(quantity < 1) 
						return false;

					format = e_FORMAT_TOR_ARRAY;
				}

				if(!blocAddress.eof())
					return false;

				if( (startingAddress < 0x1000 || (startingAddress + quantity - 1) > 0x100A || read == false) &&
					(startingAddress < 0x1010 || (startingAddress + quantity - 1) > 0x1019 || read == false) &&
					(startingAddress < 0x1020 || (startingAddress + quantity - 1) > 0x1029 || read == false) &&
					(startingAddress < 0x1038 || (startingAddress + quantity - 1) > 0x1039 || read == false) &&
					(startingAddress < 0x1048 || (startingAddress + quantity - 1) > 0x1049 || read == false)
				  )
					return false;

				functionCode = read == true ? 1 : quantity == 1 ? 5 : 15;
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
					quantity = 1;
					format = e_FORMAT_WORD;
				}
				else
				{
					blocAddress >> std::hex >> startingAddress >> std::dec >> c2 >> quantity;  // jbus address in hexa

					if(c2 != '/')
						return false;

					if(quantity < 1) 
						return false;

					format = e_FORMAT_WORD_ARRAY;
				}

				if(!blocAddress.eof())
					return false;

				// The jbus address must be consistent
				if( (startingAddress < 0x1400 || (startingAddress + quantity - 1) > 0x140A || read == false) &&
					(startingAddress < 0x1410 || (startingAddress + quantity - 1) > 0x1419 || read == false) &&
					(startingAddress < 0x1420 || (startingAddress + quantity - 1) > 0x1429 || read == false) &&
					(startingAddress < 0x1430 || (startingAddress + quantity - 1) > 0x1439 || read == false) &&
					(startingAddress < 0x1440 || (startingAddress + quantity - 1) > 0x1449 || read == false) &&
					(startingAddress < 0x1450 || (startingAddress + quantity - 1) > 0x1459 || read == false) &&
					(startingAddress < 0x1460 || (startingAddress + quantity - 1) > 0x1469 || read == false) &&
					(startingAddress < 0x1470 || (startingAddress + quantity - 1) > 0x1479 || read == false) &&
					(startingAddress < 0x1480 || (startingAddress + quantity - 1) > 0x1489 || read == false) &&
					(startingAddress < 0x1498 || (startingAddress + quantity - 1) > 0x1499 || read == false) &&
					(startingAddress < 0x14A8 || (startingAddress + quantity - 1) > 0x14A9 || read == false) &&
					(startingAddress < 0x14B8 || (startingAddress + quantity - 1) > 0x14B9 || read == false) &&
					(startingAddress < 0x14C8 || (startingAddress + quantity - 1) > 0x14C9 || read == false) &&

					(startingAddress < 0x1800 || (startingAddress + quantity - 1) > 0x185F || read == false) &&

					(startingAddress < 0x2000 || (startingAddress + quantity - 1) > 0x2007) &&
					(startingAddress < 0x2010 || (startingAddress + quantity - 1) > 0x201A) &&
					(startingAddress < 0x2020 || (startingAddress + quantity - 1) > 0x2029) &&
					(startingAddress < 0x2030 || (startingAddress + quantity - 1) > 0x2037) &&
					(startingAddress < 0x2040 || (startingAddress + quantity - 1) > 0x2049) &&
					(startingAddress < 0x2050 || (startingAddress + quantity - 1) > 0x2059) &&
					(startingAddress < 0x2060 || (startingAddress + quantity - 1) > 0x2067) &&
					(startingAddress < 0x2070 || (startingAddress + quantity - 1) > 0x2079) &&
					(startingAddress < 0x2080 || (startingAddress + quantity - 1) > 0x2089) &&
					(startingAddress < 0x2090 || (startingAddress + quantity - 1) > 0x2097) &&
					(startingAddress < 0x20A0 || (startingAddress + quantity - 1) > 0x20A9) &&
					(startingAddress < 0x20B0 || (startingAddress + quantity - 1) > 0x20B9) &&
					(startingAddress < 0x2100 || (startingAddress + quantity - 1) > 0x2107) &&
					(startingAddress < 0x2110 || (startingAddress + quantity - 1) > 0x2117) &&
					(startingAddress < 0x2120 || (startingAddress + quantity - 1) > 0x2127) &&

					(startingAddress < 0x2130 || (startingAddress + quantity - 1) > 0x2139) &&
					(startingAddress < 0x2140 || (startingAddress + quantity - 1) > 0x2149) &&
					(startingAddress < 0x2150 || (startingAddress + quantity - 1) > 0x2159) &&
					(startingAddress < 0x2160 || (startingAddress + quantity - 1) > 0x2169) &&
					(startingAddress < 0x2170 || (startingAddress + quantity - 1) > 0x2179) &&
					(startingAddress < 0x2180 || (startingAddress + quantity - 1) > 0x219F) &&

					(startingAddress < 0x2200 || (startingAddress + quantity - 1) > 0x220F) &&

					(startingAddress < 0x2210 || (startingAddress + quantity - 1) > 0x2227)
				  )
					return false;

				functionCode = read == true ? 3 : quantity == 1 ? 6 : 16; 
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

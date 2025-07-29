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
   #pragma warning( disable : 4275 4786 )
#endif

#include "ActionWriteData.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {


ActionWriteData::ActionWriteData(Equipment & equipment, PDEVIO_SRV_READWRITE pReadWriteRequest)
: Action(equipment)
, m_pReadWriteRequest(pReadWriteRequest)
, m_bitsValue( 0x0000)
, m_AckValue( 0x0000)
{

}

std::string ActionWriteData::traceName() const
{
	std::string msg = "writing Application Update data's of bloc " + std::string((PSZ)m_pReadWriteRequest->aucBlocAddress);
	
	return msg;
}


Action::Result ActionWriteData::start()
{
	for(int i=0;i < m_pReadWriteRequest->usNumberOfData;i++)
	{
		PDEVIO_SRV_OBJECT pObject = &m_pReadWriteRequest->sObject[i];

		if(	(pObject->usTypeIO == DEVIO_INPUT_OUTPUT || pObject->usTypeIO == DEVIO_OUTPUT)&&
			pObject->usState == DEVIO_TEMPORIZE	)
			m_pObjectsWrite.push_back(pObject);

		USHORT usByte;
		if(m_equipment.decodeAddress(std::string((PSZ) pObject->aucAddress),&m_usStartAddress,&usByte))
		{
			if(m_usStartAddress == STATION_ALARMS)
			{
				if(pObject->sValue.b != FALSE)
				{
					switch(usByte)
					{
						case BIT_ALARM_HIGHT_UPSTREAM_PRESSURE:
								m_AckValue += 0x0001;
								break;
						case BIT_ALARM_LOW_UPSTREAM_PRESSURE:
								m_AckValue += 0x0002;
								break;
						case BIT_ALARM_HIGHT_DOWNSTREAM_PRESSURE:
								m_AckValue += 0x0004;
								break;
						case BIT_ALARM_LOW_DOWNSTREAM_PRESSURE:
								m_AckValue += 0x0008;
								break;
						case BIT_ALARM_DI_1:
								m_AckValue += 0x0010;
								break;
						case BIT_ALARM_DI_2:
								m_AckValue += 0x0020;
								break;
						case BIT_ALARM_DI_3:
								m_AckValue += 0x0040;
								break;
						case BIT_ALARM_DI_4:
								m_AckValue += 0x0080;
								break;
						case BIT_ALARM_DI_5:
								m_AckValue += 0x0100;
								break;
						case BIT_ALARM_DI_6:
								m_AckValue += 0x0200;
								break;
						case BIT_ALARM_DI_7:
								m_AckValue += 0x0400;
								break;
						case BIT_ALARM_DI_8:
								m_AckValue += 0x0800;
								break;
						case BIT_ALARM_TIMEOUT_OPERATOR:
								m_AckValue += 0x1000;
								break;
						default:
							break;
					}
				}
			}
		}
	}
	return WhatToDo();
}

std::vector<USHORT> &operator<<( std::vector<USHORT> &lv, std::string &rv )
{	
	for ( int i = 0; i < rv.length(); i=i+2 )
	{
		USHORT us;

		((unsigned char *)&us)[1] = rv[i];

		if( (i + 2) == rv.length() )
			((unsigned char *)&us)[0] =  0x00; 
		else
			((unsigned char *)&us)[0] = rv[i+1]; 
		
		lv.push_back(us);
	}
	return lv;
}


Action::Result ActionWriteData::WhatToDo()
{
	if(!m_pObjectsWrite.size())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): no data to write in bloc(%s)") % m_equipment.id % std::string((PSZ)m_pReadWriteRequest->aucBlocAddress);
		return Completed;
	}
	m_pCurrentObject = m_pObjectsWrite.front();
	m_pObjectsWrite.pop_front();

	USHORT usByte;
	if(!m_equipment.decodeAddress(std::string((PSZ) m_pCurrentObject->aucAddress),&m_usStartAddress,&usByte))
	{
		if((std::string((PSZ)m_pCurrentObject->aucAddress) != "REFRESH")&&
		   (std::string((PSZ)m_pCurrentObject->aucAddress) != "UPDATE"))
			return Failed;
	}
	m_usMaskforBitsValue = m_equipment.GetBitMask(usByte);
	switch(m_pCurrentObject->usType)
	{
		case DEVIO_DATA_BOOL:

			if(std::string((PSZ) m_pCurrentObject->aucAddress) == "UPDATE")
			{
				m_pCurrentObject->usState = DEVIO_OK;
				m_pCurrentObject->sTime = DevIOTime::now();
				
				return WhatToDo();	

			}
			else if(std::string((PSZ) m_pCurrentObject->aucAddress) == "REFRESH")
			{
				m_pCurrentObject->usState = DEVIO_OK;
				m_pCurrentObject->sTime = DevIOTime::now();
				if(m_pCurrentObject->sValue.b != FALSE)
					return WhatToDo();	
				
				m_actionWriteSingleRegister.reset( new ActionWriteSingleRegister( m_equipment, STATION_ACQ_ALARMS, m_AckValue ));
				return startSubAction( castDevIOSharedPtr(m_actionWriteSingleRegister) );
			}
			else if(m_usStartAddress == REBOOT_STATION)
			{
				
				if(m_pCurrentObject->sValue.b == FALSE)
				{
					m_pCurrentObject->usState = DEVIO_OK;
					m_pCurrentObject->sTime = DevIOTime::now();

					return WhatToDo();	
				}
				USHORT usRebootValue;

				((unsigned char *)&usRebootValue)[1] = (BYTE) m_equipment.station().identifiant[0];
				((unsigned char *)&usRebootValue)[0] = (BYTE) m_equipment.station().identifiant[1];
					
				m_actionWriteSingleRegister.reset( new ActionWriteSingleRegister( m_equipment, m_usStartAddress, usRebootValue));
				return startSubAction( castDevIOSharedPtr(m_actionWriteSingleRegister) );

			}
			else
			{
				m_usLen = 1;
				m_actionGetBitsValue.reset( new ActionGetRegister( m_equipment, m_usStartAddress, m_usLen) );
				return startSubAction( castDevIOSharedPtr(m_actionGetBitsValue) );
			}
			
		case DEVIO_DATA_USHORT:
			m_actionWriteSingleRegister.reset( new ActionWriteSingleRegister( m_equipment, m_usStartAddress, m_pCurrentObject->sValue.us ));
			return startSubAction( castDevIOSharedPtr(m_actionWriteSingleRegister) );
		case DEVIO_DATA_ARRAY:
			{
				std::vector<USHORT> value;
				std::string strValue = std::string((PSZ) m_pCurrentObject->sValue.sBuffer.pvData );
				strValue.resize( m_pCurrentObject->sValue.sBuffer.usLengthMax+1  );
				value << strValue;
				m_actionWriteMultipleRegisters.reset( new ActionWriteMultipleRegisters( m_equipment, m_usStartAddress, value ));
				return startSubAction( castDevIOSharedPtr(m_actionWriteMultipleRegisters) );
			}
			break;
		default:
			break;
	}
	return Failed;
}


Action::Result ActionWriteData::processEvent(const EventEndSubAction & event)
{
	if ( event.result == Failed )
	{
		return Failed;
	}
	if ( m_actionGetBitsValue.get() )
	{
		ActionGetRegister::Ptr actionGetBitsValue = m_actionGetBitsValue;
		m_actionGetBitsValue.reset();
		m_bitsValue = actionGetBitsValue->receiveRegisters[0];
		std::ostringstream value;
		value << "0x" << std::hex << m_bitsValue;
		if(m_pCurrentObject->sValue.b != FALSE)
		{
			if((m_bitsValue & m_usMaskforBitsValue) != m_usMaskforBitsValue)
			{
				m_bitsValue |= m_usMaskforBitsValue;
				m_actionWriteSingleRegister.reset( new ActionWriteSingleRegister( m_equipment, m_usStartAddress, m_bitsValue ));
				return startSubAction( castDevIOSharedPtr(m_actionWriteSingleRegister) );
			}
			else
			{	
				m_equipment.MakeWrite = true;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): data(%s) is allready TRUE value(%s)") % m_equipment.id % std::string((PSZ) m_pCurrentObject->aucAddress) % value.str();
			}		  
		}
		else
		{
			if( (m_bitsValue & m_usMaskforBitsValue ) != m_usMaskforBitsValue)
			{
				m_equipment.MakeWrite = true;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): data(%s) is allready FALSE value(%s)") % m_equipment.id % std::string((PSZ) m_pCurrentObject->aucAddress) % value.str();
			}
			else
			{
				m_bitsValue &= ~m_usMaskforBitsValue;
				m_actionWriteSingleRegister.reset( new ActionWriteSingleRegister( m_equipment, m_usStartAddress, m_bitsValue ));
				return startSubAction( castDevIOSharedPtr(m_actionWriteSingleRegister) );
			}
		}
	}
	else if(m_actionWriteSingleRegister.get())
	{
		m_actionWriteSingleRegister.reset();
		m_equipment.MakeWrite = true;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): End of write data(%s)") % m_equipment.id % std::string((PSZ) m_pCurrentObject->aucAddress) ;
		if( m_usStartAddress == REBOOT_STATION)
		{
			m_pCurrentObject->sValue.b = FALSE;
			m_pCurrentObject->usState = DEVIO_OK;
			m_pCurrentObject->sTime = DevIOTime::now();
		}
		else if(m_usStartAddress == STATION_ACQ_ALARMS)
		{
			m_pCurrentObject->usState = DEVIO_OK;
			m_pCurrentObject->sTime = DevIOTime::now();
		}
	}
	else if(m_actionWriteMultipleRegisters.get())
	{
		m_actionWriteMultipleRegisters.reset();
		m_equipment.MakeWrite = true;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): End of write data(%s)") % m_equipment.id % std::string((PSZ) m_pCurrentObject->aucAddress) ;
	}

	return WhatToDo();
}


} }
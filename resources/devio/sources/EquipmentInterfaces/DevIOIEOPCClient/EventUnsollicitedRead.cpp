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

#include "Interface.h"
#include "EventUnsollicitedRead.h"
#include "ActionReadData.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace IEOpcClient {

//****************************************************************************************************************

EventUnsollicitedRead::EventUnsollicitedRead(const ItemInfos& itemInfos)
	:	ItemInfos(itemInfos)
{
}
void EventUnsollicitedRead::clean()
{
}

void EventUnsollicitedRead::process()
{
	EquipmentId equipmentId(m_equipmentAddress);	
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventUnsollicitedRead :: Equipment (%s) Error" ) % equipmentId;
		return;
	}

	if( !equipment->connected() )
	{
		//DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventUnsollicitedRead :: Equipment (%s) Not Connected" ) % equipmentId;
		return;
	}

	equipment->processEvent(*this);
}

//************************** SEND ARRAY ELEMENTS **************************************
void EventUnsollicitedRead::sendElementArray(DEVIO_SRV_OBJECT& object, int index, const std::string &dataAddress, USHORT devioTypeIO)
{
	if( index>=0 )
	{
		strcpy(reinterpret_cast<char*>(object.aucAddress), dataAddress.c_str());
		object.sTime = m_devioTime;
		object.usType = m_val.sBuffer.usObjectType;
		object.usTypeIO = devioTypeIO;
		object.usState = DEVIO_OK;
	
		switch(object.usType )
		{
		case DEVIO_DATA_BYTE :
			if( index*sizeof(BYTE) < m_val.sBuffer.usLength )
				object.sValue.by = PBYTE(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_UCHAR :
			if( index*sizeof(UCHAR) < m_val.sBuffer.usLength )
				object.sValue.uc = PUCHAR(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_CHAR :
			if( index*sizeof(CHAR) < m_val.sBuffer.usLength )
				object.sValue.c = PCHAR(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_USHORT :
			if( index*sizeof(USHORT) < m_val.sBuffer.usLength )
				object.sValue.us = PUSHORT(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_SHORT : 
			if( index*sizeof(SHORT) < m_val.sBuffer.usLength )
				object.sValue.s = PSHORT(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_UINT :
			if( index*sizeof(UINT) < m_val.sBuffer.usLength )
				object.sValue.ui = PUINT(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_BOOL :
			if( index*sizeof(BOOL) < m_val.sBuffer.usLength )
				object.sValue.b = PBOOL(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_INT :
			if( index*sizeof(INT) < m_val.sBuffer.usLength )
				object.sValue.i = PINT(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_ULONG :
			if( index*sizeof(ULONG) < m_val.sBuffer.usLength )
				object.sValue.ul = PULONG(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_LONG :
			if( index*sizeof(LONG) < m_val.sBuffer.usLength )
				object.sValue.l = PLONG(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_FLOAT :
			if( index*sizeof(FLOAT) < m_val.sBuffer.usLength )
				object.sValue.f = PFLOAT(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		case DEVIO_DATA_DOUBLE :
			if( index*sizeof(DOUBLE) < m_val.sBuffer.usLength )
				object.sValue.d = reinterpret_cast<PDOUBLE>(m_val.sBuffer.pvData)[index];
			else
				object.usState = DEVIO_NO_OK;
			break;

		default:
			throw ErrorTypeUnsupported("\nUnsollicitedRead Item (%s) :: Type Unsupported (%i)") %m_id %m_val.sBuffer.usObjectType;
			break;
		}	
	}
	else
		throw ErrorTypeUnsupported("\nUnsollicitedRead:: Index Error !!!!");
}

	//************************************************************************************************************
VOID EventUnsollicitedRead::setPvData(DEVIO_SRV_OBJECT& object, PCHAR data)
{
	object.sValue.sBuffer.usObjectType = m_val.sBuffer.usObjectType;
	object.sValue.sBuffer.usLengthMax =  m_val.sBuffer.usLengthMax;
	object.sValue.sBuffer.usLength = m_val.sBuffer.usLength;
	object.sValue.sBuffer.pvData = data;
	memcpy(object.sValue.sBuffer.pvData, m_val.sBuffer.pvData, object.sValue.sBuffer.usLength);
}

} }

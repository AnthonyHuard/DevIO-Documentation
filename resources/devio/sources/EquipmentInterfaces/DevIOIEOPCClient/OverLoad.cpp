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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "OverLoad.h"
#include "Interface.h"
#include "EventUnsollicitedRead.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>


namespace DevIO { namespace IEOpcClient {
//***************************************************************************************************************
template<class T> 
VOID  putArrayElement2(IN SOCmnVariant currentVal,IN T data, IN int &index, OUT SOCmnVariant &Val)
{
	SOCmnString outputValue;
	long lBound(0), uBound(0), lDim(0);

	SafeArrayGetLBound(currentVal.parray, 1, &lBound);
	SafeArrayGetUBound(currentVal.parray, 1, &uBound);
	lDim = (uBound - lBound + 1);
	
	if ( SUCCEEDED (VariantCopy(Val, currentVal ) ))
	{
		if( index < lDim )
		{
			::SafeArrayPutElement(Val.parray, (long*)&index, &data );
		}
		else
			throw ErrorTypeUnsupported("SafeArrayPutElement2 :: Index Error !!");
	}
	else
		throw ErrorTypeUnsupported("SafeArrayPutElement2 :: Cant copy arrays !!");

}
//*****************************************************************************************************
template<class T> 
VOID  putArrayElement(IN VARTYPE &opcType, IN USHORT &usLength, IN USHORT &usObjectSize, IN void* pvData, OUT SOCmnVariant &Val)
{
	LONG i=0;
	SAFEARRAYBOUND dim;
	dim.lLbound = 0;
	dim.cElements = usLength/usObjectSize;
	Val.parray = ::SafeArrayCreate(opcType & ~VT_ARRAY, 1, &dim);
	T* pData = (T*)pvData;

	for(long usCmp=0;usCmp < (usLength/usObjectSize);usCmp++)
	{
		SOCmnVariant value(pData[usCmp]);

		if (!value.changeDatatype(opcType & (~VT_ARRAY)))
			throw ErrorTypeUnsupported("Change Value Type OPC :: Type not found");

		switch(opcType & (~VT_ARRAY))
		{
			case VT_BOOL: 
				::SafeArrayPutElement(Val.parray, &usCmp, (VARIANT_BOOL*)&value.boolVal );
				break;
			//BYTE
			case VT_UI1:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.bVal );
				break;	
			//CHAR
			case VT_I1:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.cVal );
				break;
			//SHORT
			case VT_I2: 
				::SafeArrayPutElement(Val.parray, &usCmp, &value.iVal );
				break;
			//USHORT
			case VT_UI2:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.uiVal );
				break;
			//INT
			case VT_INT: 
				::SafeArrayPutElement(Val.parray, &usCmp, &value.intVal );
				break;
			//UINT
			case VT_UINT:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.uintVal );
				break;
			//LONG
			case VT_I4: 
				::SafeArrayPutElement(Val.parray, &usCmp, &value.lVal );
				break;
			//ULONG
			case VT_UI4: 
				::SafeArrayPutElement(Val.parray, &usCmp, &value.ulVal );
				break;
			//FLOAT
			case VT_R4:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.fltVal );
				break;
			//DOUBLE
			case VT_R8:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.dblVal );
				break;
			case VT_CY:
				::SafeArrayPutElement(Val.parray, &usCmp, &value.cyVal.int64 );
				break;
			default:
				throw ErrorTypeUnsupported("SafeArrayPutElement :: Type not found");
				break;
		}		
	}
}

//*************************************************************************************************************
	SOCmnString g_szServerState, g_szMessage;

	//*************************   CREATOR *********************************************************************

	SODaCServer* Creator::createServer(IN SODaCEntry *parent)
	{ return new Server(); }

	SODaCGroup* Creator::createGroup(IN SODaCServer *parent)
	{ return new Group(); }

	SODaCItem* Creator::createItem(IN SODaCGroup *parent)
	{ return new Item(reinterpret_cast<Group *>(parent)->getBlocAddress()); }

	//**************************** SERVER ************************************************************************
	void Server::onError(IN HRESULT res, IN DWORD errorcode)
	{
		SOCmnString et;
		getErrorDescription(errorcode, et, 0x0800);
		g_szMessage.format(_T("ERROR Server: [0x%8.8X , 0x%8.8X]\n %s"), res, errorcode, et);	
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(%s)")%(const char *)g_szMessage ;

	}

	void Server::onSetObjectState(void)
	{
		SOCmnString g_szServerState, g_szServerName;
		BYTE state = getObjectState();
		g_szServerName = getServerName();
		switch (state)
		{
			case SOCltElement::disconnected:
				g_szServerState = _T("Disconnected");
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Server : (%s) is (%s)")%(const char *)g_szServerName %(const char *)g_szServerState ;
				setTargetObjectState(SOCltElement::disconnected);
				disconnect();
				Interface::global().disconnectAllEquipments();
				break;
			case SOCltElement::connected:
				g_szServerState = _T("Connected");
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Server : (%s) is (%s)")%(const char *)g_szServerName %(const char *)g_szServerState ;
				break;
			case SOCltElement::started:
				g_szServerState = _T("Active");	
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n Server : (%s) is (%s)")%(const char *)g_szServerName %(const char *)g_szServerState ;
				break;
		}	
	}

	void Server::onShutdown(void)
	{
		SOCmnString g_szServerName = getServerName();
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Server : (%s) is (ShutDown)")%(const char *)g_szServerName ;
	}

	//****************************  GROUP *****************************************************************************
	void Group::onError(IN HRESULT res, IN DWORD errorcode)
	{
		SOCmnString et;
		getErrorDescription(errorcode, et, 0x0800);
		g_szMessage.format(_T("ERROR Group: [0x%8.8X , 0x%8.8X]\n %s"), res, errorcode, et);	
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(%s)(%s)")%(const char *)this->getName() %(const char *)g_szMessage ;
	}

	void Group::onSetObjectState(void)
	{
		SOCmnString g_szGroupState, g_szGroupName;
		BYTE state = getObjectState();
		g_szGroupName = getName();

		switch (state)
		{
			case SOCltElement::disconnected:
				setTargetObjectState(SOCltElement::disconnected);
				g_szGroupState = _T("Disconnected");
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Group : (%s) is (%s)")%(const char *)g_szGroupName %(const char *)g_szGroupState ;
				break;
			case SOCltElement::connected:
				g_szGroupState = _T("Connected");
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Group : (%s) is (%s)")%(const char *)g_szGroupName %(const char *)g_szGroupState ;
				break;
			case SOCltElement::started:
				g_szGroupState = _T("Active");
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n Group : (%s) is (%s)")%(const char *)g_szGroupName %(const char *)g_szGroupState ;
				break;
		}	
	}


	//****************************** ITEM *******************************************************************************
	ItemInfos::ItemInfos()
	{
		m_typeOpc =  VT_EMPTY;
		m_index = 0;
		m_typeVal = DEVIO_MAX_OBJECTS;
		m_state = DEVIO_NO_DATA;
		m_address = "";
		m_equipmentAddress= "";

	}

	ItemInfos::ItemInfos( const ItemInfos& r )
	{
		m_blocAdress = r.m_blocAdress;
		m_hBlocHandle = r.m_hBlocHandle;
		m_blocNo = r.m_blocNo;
		m_address = r.m_address;
		m_hHandle = r.m_hHandle;
		m_equipmentAddress = r.m_equipmentAddress;
		m_hEquipmentHandle = r.m_hEquipmentHandle;
		m_id = r.m_id;
		m_devioTime = r.m_devioTime;
		m_typeVal = r.m_typeVal;
		m_index = r.m_index;
		m_state = r.m_state;
		m_val = r.m_val;
		m_valOpc = r.m_valOpc;
		m_typeOpc =  r.m_typeOpc;
		m_accessRights = r.m_accessRights;
		m_mapArray = r.m_mapArray;
		if (r.m_arrayMemory.get() && (m_typeVal == DEVIO_DATA_ARRAY || m_typeVal == DEVIO_DATA_STRING))
		{
			m_arrayMemory.reset(new BYTE[m_val.sBuffer.usLengthMax]);
			m_val.sBuffer.pvData = m_arrayMemory.get();
			memcpy(m_arrayMemory.get(), r.m_arrayMemory.get(), m_val.sBuffer.usLengthMax);
		}
	}

	Item::Item(const std::string& blocAddress) 
	{
		m_itemInfos.m_blocAdress = blocAddress;
		m_quality = OPC_QUALITY_BAD;
	}


	void Item::onError(IN HRESULT res, IN DWORD errorcode)
	{
		SOCmnString et;
		getErrorDescription(errorcode, et, 0x0800);
		g_szMessage.format(_T("ERROR Item(%s): [0x%8.8X , 0x%8.8X]\n %s"), getItemID(), res, errorcode, et);	
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(%s)")%(const char *)g_szMessage ;
	}

	///****** Value Change CALLBACK *******************************************************************************************
	void Item::onSetReadValue(void)
	{
		try
		{
			//SOCmnString outputValue, outputTimestamp, outputTimeZone;
			USHORT sizeObject = 0;
			m_itemInfos.m_id = (const char *)getItemID();

			if( !getReadValue(m_itemInfos.m_valOpc) )	//Value OPC
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nItem(%s)	::: The Last Value has not been set")%(const char *)getItemID() ;
				return;
			}

			if( ! getReadTimeStamp(&m_timeStamp) ) //TIME OPC
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nItem(%s)	::: The Value Time has not been supplied")%(const char *)getItemID() ;
				return;
			}

			m_itemInfos.m_devioTime = DecodeTools::OpcToDevioTime(m_timeStamp); //TimeDevIO
			m_quality = getReadQuality();
			m_itemInfos.m_state = DecodeTools::OpcToDevioState(m_quality); //Quality ---> State
			//variant2string(&outputValue, m_itemInfos.m_valOpc);  //TRACE DevIO
			//filetime2string(&outputTimestamp, &m_timeStamp);
			
			if(  /*!outputValue.isEmpty() && */ m_itemInfos.m_valOpc.vt != VT_EMPTY && m_itemInfos.m_valOpc.vt != VT_NULL && m_itemInfos.m_state == DEVIO_OK )
			{
				m_itemInfos.m_accessRights = getAccessRights();
				m_itemInfos.m_typeOpc = getNativeDatatype(); //Type OPC

				if( m_itemInfos.m_typeVal !=  DEVIO_MAX_OBJECTS)
				{
					// DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\nItem(%s) ::: Value = (%s) at (%s)")%(const char *)getItemID() %(const char *)outputValue %(const char *)outputTimestamp ;
					//DecodeTools::OpcToDevioValue(m_itemInfos.m_valOpc, m_itemInfos.m_typeOpc, m_itemInfos.m_typeVal, &m_itemInfos.m_val); //Value DevIO
					DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_itemInfos.m_typeVal), m_itemInfos.m_val);
					m_itemInfos.m_state = devioValue << m_itemInfos.m_valOpc;

					Interface::global().queueDelayedWrite(Event::Ptr(new EventUnsollicitedRead(m_itemInfos))); //Unsollicited ReadData
				}
			}
		}
		catch( Error &e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nItem(%s)	:::  %s") %(const char *)getItemID() % e;
		}
		catch(...)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nItem(%s)	::: onSetReadValue: Erreur !!") %(const char *)getItemID();
		}
		
	}
	///****** Time Change CALLBACK *******************************************************************************************

	void Item::onSetWriteValue(void)
	{
	}
	///****** Quality Change CALLBACK *******************************************************************************************

	void Item::onSetReadQuality(void)
	{
	}
	///****** State Change CALLBACK *******************************************************************************************

	void Item::onSetObjectState(void)
	{
		SOCmnString g_szItemState, g_szItemName;
		BYTE state = getObjectState();
		g_szItemName = getItemID();

		switch (state)
		{
			case SOCltElement::disconnected:
				g_szItemState = _T("Disconnected");	
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Item(%s) ::: is (%s)")%(const char *)g_szItemName %(const char *)g_szItemState ;
			break;
			case SOCltElement::connected:
				g_szItemState = _T("Connected");
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Item(%s) ::: is (%s)")%(const char *)g_szItemName %(const char *)g_szItemState ;
			break;
			case SOCltElement::started:
				g_szItemState = _T("Active");
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n Item(%s) ::: is (%s)")%(const char *)g_szItemName %(const char *)g_szItemState ;
			break;
		}	
	}

	//*********************************  TRACE **********************************************************************************
	void OPCTraceHandler::onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text) 
	{
		std::string trc = traceString;
		std::string::size_type p = trc.length() - 1;
		while ( p > 0 && ( trc[ p ] == ' ' || trc[ p ] == '\r' || trc[p ] == '\n' ) )
			p -= 1;
		trc.erase( p + 1 );
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n OPCTraceHandler : %s") %trc;
	}

	//******************************** DECODETOOLS *****************************************************************************
	USHORT DecodeTools::OpcToDevioState(IN WORD quality)
	{
		USHORT usDevIOState = DEVIO_BAD_PARAMETERS;

		switch(quality)
		{
		case OPC_QUALITY_GOOD :
		case OPC_QUALITY_LOCAL_OVERRIDE:
			usDevIOState = DEVIO_OK;
			break;
		case OPC_QUALITY_LAST_USABLE:
		case OPC_QUALITY_UNCERTAIN :
			usDevIOState = DEVIO_BAD_PARAMETERS;
			break;
		case OPC_QUALITY_CONFIG_ERROR:
		case OPC_QUALITY_OUT_OF_SERVICE :
			usDevIOState = DEVIO_BAD_CONFIG;
			break;
		case OPC_QUALITY_SUB_NORMAL :
		case OPC_QUALITY_EGU_EXCEEDED:
		case OPC_QUALITY_SENSOR_CAL :
			usDevIOState = DEVIO_NOT_SUPPORTED;
			break;
		case OPC_QUALITY_BAD:
			usDevIOState = DEVIO_NO_OK;
			break;
		case OPC_QUALITY_NOT_CONNECTED :
		case OPC_QUALITY_LAST_KNOWN :
		case OPC_QUALITY_DEVICE_FAILURE:
		case OPC_QUALITY_SENSOR_FAILURE :
		case OPC_QUALITY_COMM_FAILURE :
			usDevIOState = DEVIO_DISCONNECTION;
			break;
		default:
			break;		
		};

		return usDevIOState;// usDevIOState;
	}


	//************** TYPE VALUE OPC ---------> DevIO*****************
	VOID DecodeTools::OpcToDevioType(IN VARTYPE OpcType, OUT USHORT &usDevIOType, OUT USHORT& size)
	{
		usDevIOType = DEVIO_MAX_OBJECTS;
		size = 0;

		switch(OpcType)
		{
		//String
		case VT_BSTR: 
			usDevIOType = DEVIO_DATA_STRING;
			size = sizeof(USHORT);
			break;

		//BOOL
		case VT_BOOL: 
			usDevIOType = DEVIO_DATA_BOOL;
			break;

		//BYTE
		case VT_UI1:
			usDevIOType = DEVIO_DATA_BYTE;
			break;
		
		//CHAR
		case VT_I1:
			usDevIOType = DEVIO_DATA_CHAR;
			break;

		//SHORT
		case VT_I2: 
			usDevIOType = DEVIO_DATA_SHORT;
			break;

		//USHORT
		case VT_UI2:
			usDevIOType = DEVIO_DATA_USHORT;
			break;

		//INT
		case VT_INT: 
			usDevIOType = DEVIO_DATA_INT;
			break;

		//UINT
		case VT_UINT:
			usDevIOType = DEVIO_DATA_UINT;
			break;

		//LONG
		case VT_I4:
			usDevIOType = DEVIO_DATA_LONG;
			break;

		//ULONG
		case VT_UI4:
		case VT_DATE:
			usDevIOType = DEVIO_DATA_ULONG;
			break;

		//FLOAT
		case VT_R4:
			usDevIOType = DEVIO_DATA_FLOAT;
			break;

		//DOUBLE
		case VT_R8:
		case VT_CY:
		case VT_I8:
		case VT_UI8:
			usDevIOType = DEVIO_DATA_DOUBLE;
			break;

		case (VT_CY		| VT_ARRAY):
		case (VT_R8		| VT_ARRAY):
		case (VT_I8		| VT_ARRAY):
		case (VT_UI8	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(DOUBLE);
			break;

		case (VT_R4		| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(FLOAT);
			break;

		case (VT_I4		| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(LONG);
			break;

		case (VT_UI4	| VT_ARRAY):
		case (VT_DATE	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(ULONG);
			break;

		case (VT_INT	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(INT);
			break;

		case (VT_UINT	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(UINT);
			break;
			break;
		
		case (VT_I2		| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(SHORT);
			break;

		case (VT_UI2	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(USHORT);
			break;

		case (VT_BOOL	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(BOOL);
			break;

		case (VT_I1		| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(CHAR);

		case (VT_UI1	| VT_ARRAY):
			usDevIOType = DEVIO_DATA_ARRAY;
			size = sizeof(UCHAR);
			break;
			
		default:
			return;
		}
	}

/*
	//********************************** Value OPC ---------> DevIO ***********************************************
	VOID DecodeTools::OpcToDevioValue(IN const SOCmnVariant &Val, IN VARTYPE OpcType, IN USHORT usDevIOObjectType, OUT _PDEVIO_VALUE psValue)
	{



		USHORT usObjectSize = 0;

		switch(usDevIOObjectType)
		{
		case DEVIO_DATA_BOOL :
			psValue->b = Val.boolVal ;
			break;

		case DEVIO_DATA_BYTE :
			psValue->by = Val.bVal;
			break;

		case DEVIO_DATA_UCHAR :
			psValue->uc = Val.bVal;
			break;

		case DEVIO_DATA_CHAR :
			psValue->c = Val.cVal ;
			break;

		case DEVIO_DATA_USHORT : 
			psValue->us = Val.uiVal ;
			break;

		case DEVIO_DATA_SHORT :       
			psValue->s = Val.iVal ;
			break;

		case DEVIO_DATA_UINT :
			psValue->ui = Val.uintVal;
			break;

		case DEVIO_DATA_INT :
			psValue->i = Val.intVal ;
			break;

		case DEVIO_DATA_ULONG :
			if( OpcType == VT_UI4 )
			{
				psValue->ul = Val.ulVal;
			}
			else if( OpcType == VT_DATE )
			{
				if( FAILED(DecodeTools::VariantTimeToTime(Val, psValue->ul)) )
					throw ErrorTypeUnsupported("\nOPC Value To DevIO Value ::  Date Unsupported !!") ;
			}
			break;

		case DEVIO_DATA_LONG :
			psValue->l = Val.lVal;
			break;

		case DEVIO_DATA_FLOAT :
			psValue->f = Val.fltVal;
			break;

		case DEVIO_DATA_DOUBLE :
			switch(OpcType)
			{
			case VT_CY:
				VarR8FromCy(Val.cyVal, &psValue->d);
				break;
			case VT_UI8:
				VarR8FromUI8(Val.ullVal, &psValue->d);
				break;
			case VT_I8:
				VarR8FromI8(Val.llVal, &psValue->d);
				break;
			case VT_R8:
				psValue->d = Val.dblVal;
				break;
			}	
			break;

		case DEVIO_DATA_STRING:
		{
			size_t len = wcslen(Val.bstrVal);
			
			if( len * sizeof(USHORT) > psValue->sBuffer.usLengthMax )
				len = psValue->sBuffer.usLengthMax / sizeof(USHORT);

			if( len != 0 && len * sizeof(USHORT) <= psValue->sBuffer.usLengthMax )
			{
				wcsncpy((wchar_t*)psValue->sBuffer.pvData, Val.bstrVal, len);
			}
			psValue->sBuffer.usLength = len * sizeof(USHORT);
			break;
		}
		case DEVIO_DATA_ARRAY:
		{
			switch(psValue->sBuffer.usObjectType)
			{
				case DEVIO_DATA_DOUBLE:
					if (usObjectSize == 0) usObjectSize = sizeof(DOUBLE);
					break;

				case DEVIO_DATA_LONG:
					if (usObjectSize == 0) usObjectSize = sizeof(LONG);
					break;

				case DEVIO_DATA_ULONG:
					if (usObjectSize == 0) usObjectSize = sizeof(ULONG);
					break;

				case DEVIO_DATA_INT:
					if (usObjectSize == 0) usObjectSize = sizeof(INT);
					break;

				case DEVIO_DATA_BOOL:
					if (usObjectSize == 0) usObjectSize = sizeof(BOOL);
					break;

				case DEVIO_DATA_UINT:
					if (usObjectSize == 0) usObjectSize = sizeof(UINT);
					break;

				case DEVIO_DATA_FLOAT:
					if (usObjectSize == 0) usObjectSize = sizeof(FLOAT);
					break;

				case DEVIO_DATA_SHORT:
					if (usObjectSize == 0) usObjectSize = sizeof(SHORT);
					break;

				case DEVIO_DATA_USHORT:
					if (usObjectSize == 0) usObjectSize = sizeof(USHORT);
					break;	

				case DEVIO_DATA_CHAR:
					if (usObjectSize == 0) usObjectSize = sizeof(CHAR);
					break;

				case DEVIO_DATA_UCHAR:
					if (usObjectSize == 0) usObjectSize = sizeof(UCHAR);
					break;

				case DEVIO_DATA_BYTE:
					if (usObjectSize == 0) usObjectSize = sizeof(BYTE);
					break;

				default:
					throw ErrorTypeUnsupported("\nOPC Value To DevIO Value :: Type Unsupported (%i)") %OpcType;
					break;
			}
		
			long lBound(0), uBound(0), lDim(0);
			void* data;

			SafeArrayGetLBound(Val.parray, 1, &lBound);
			SafeArrayGetUBound(Val.parray, 1, &uBound);
			lDim = (uBound - lBound + 1);

			SafeArrayAccessData(Val.parray, (void **)&data);

			if( OpcType == (VT_DATE | VT_ARRAY ) && psValue->sBuffer.usObjectType == DEVIO_DATA_ULONG )
			{
				PULONG tabTime = (PULONG)psValue->sBuffer.pvData;

				int i;
				for( i = 0; i < lDim && i < psValue->sBuffer.usLengthMax / usObjectSize; ++i )
				{
					VARIANT var;
					var.vt = VT_DATE;
					var.date = static_cast<DATE*>(data)[i];
					SOCmnVariant Val2(var);

					VariantTimeToTime( Val2, tabTime[i]);
				}
				psValue->sBuffer.usLength = i * usObjectSize;
			}
			else if( OpcType == (VT_BOOL | VT_ARRAY ) && psValue->sBuffer.usObjectType == DEVIO_DATA_BOOL )
			{
				PBOOL tabBool = (PBOOL)psValue->sBuffer.pvData;

				int i;
				for( i = 0; i < lDim && i < psValue->sBuffer.usLengthMax / usObjectSize; ++i )
				{
					tabBool[i] = static_cast<VARIANT_BOOL*>(data)[i];
				}
				psValue->sBuffer.usLength = i * usObjectSize;
			}
			else if( OpcType == (VT_CY | VT_ARRAY ) && psValue->sBuffer.usObjectType == DEVIO_DATA_DOUBLE )
			{
				PDOUBLE tabDouble = (PDOUBLE)psValue->sBuffer.pvData;

				int i;
				for( i = 0; i < lDim && i < psValue->sBuffer.usLengthMax / usObjectSize; ++i )
				{
					VarR8FromCy(static_cast<LPCY>(data)[i], &tabDouble[i] );
				}
				psValue->sBuffer.usLength = i * usObjectSize;
			}
			else
			{
				if (lDim * usObjectSize >= psValue->sBuffer.usLengthMax)
					lDim = psValue->sBuffer.usLengthMax / usObjectSize;

				memcpy(psValue->sBuffer.pvData, data, lDim * usObjectSize);
				psValue->sBuffer.usLength = lDim * usObjectSize;
			}

			SafeArrayUnaccessData(Val.parray); // Libérer le vecteur
			break;
		}

		default:
			throw ErrorTypeUnsupported("\nOPC Value To DevIO Value :: Type not found (%i)") %usDevIOObjectType;
			break;
		}
}
		*/

	//************** VALUE DevIO ----> OPC ********************************
VARTYPE DecodeTools::DevioToOpcValue( IN USHORT &usDevIOObjectType, IN _DEVIO_VALUE &sValue, OUT SOCmnVariant &Val, IN SOCmnVariant &currentVal, IN bool elementArray = false, IN int index = -1 )
{
	VARTYPE testTypeOpc = VT_EMPTY;
	USHORT usObjectSize = 0;

	switch(usDevIOObjectType)
	{
	case DEVIO_DATA_BOOL :
		if( Val.vt == VT_BOOL)
		{
			testTypeOpc = Val.vt;
			Val.boolVal = sValue.b;
		}
		else if( Val.vt == (VT_BOOL | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<BOOL>(currentVal, sValue.b, index, Val);
		}
		break;

	case DEVIO_DATA_BYTE :
		if( Val.vt == VT_UI1)
		{
			testTypeOpc = Val.vt;
			Val.bVal = sValue.by;
		}
		else if( Val.vt == (VT_UI1 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<UCHAR>(currentVal, sValue.uc, index, Val);
		}
		break;

	case DEVIO_DATA_UCHAR :
		if( Val.vt == VT_UI1)
		{
			testTypeOpc = Val.vt;
			Val.bVal = sValue.uc;
		}
		else if( Val.vt == (VT_UI1 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<UCHAR>(currentVal, sValue.uc, index, Val);
		}
		break;

	case DEVIO_DATA_CHAR :
		if( Val.vt == VT_I1)
		{
			testTypeOpc = Val.vt;
			Val.cVal = sValue.c;
		}
		else if( Val.vt == (VT_I1 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<CHAR>(currentVal, sValue.c, index, Val);
		}
		break;

	case DEVIO_DATA_USHORT : 
		if( Val.vt == VT_UI2)
		{
			testTypeOpc = Val.vt;
			Val.uiVal = sValue.us;
		}
		else if( Val.vt == (VT_UI2 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<USHORT>(currentVal, sValue.us, index, Val);
		}
		break;


	case DEVIO_DATA_SHORT :       
		if( Val.vt == VT_I2)
		{
			testTypeOpc = Val.vt;
			Val.iVal = sValue.s;
		}
		else if( Val.vt == (VT_I2 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<SHORT>(currentVal, sValue.s, index, Val);
		}
		break;

	case DEVIO_DATA_UINT :
		if( Val.vt == VT_UINT)
		{
			testTypeOpc = Val.vt;
			Val.uintVal = sValue.ui;
		}
		else if( Val.vt == (VT_UINT | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<ULONG>(currentVal, sValue.ui, index, Val);
		}
		break;

	case DEVIO_DATA_INT :
		if( Val.vt == VT_INT)
		{
			testTypeOpc = Val.vt;
			Val.intVal = sValue.i;
		}
		else if( Val.vt == (VT_INT | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<LONG>(currentVal, sValue.i, index, Val);
		}
		break;

	case DEVIO_DATA_ULONG :
		if( Val.vt == VT_UI4)
		{
			testTypeOpc = Val.vt;
			Val.ulVal = sValue.ul;
		}
		else if( Val.vt == VT_DATE)
		{
			time_t ulTime = Val.lVal;
			if( SUCCEEDED(DecodeTools::TimeToVariantTime(ulTime, Val)) )
			{
				testTypeOpc = Val.vt;	
			}
			else
			{
				throw ErrorTypeUnsupported("\nOPC Value To DevIO Value ::  Date Unsupported !!") ;
			}	
		}
		else if( Val.vt == (VT_UI4 | VT_ARRAY) && elementArray && index >=0 )
		{
			putArrayElement2<ULONG>(currentVal, sValue.ul, index, Val);
		}
		break;

	case DEVIO_DATA_LONG :
		{
			if( Val.vt == VT_I4)
			{
				testTypeOpc = Val.vt;
				Val.lVal = sValue.l;
			}
			else if( Val.vt == (VT_I4 | VT_ARRAY) && elementArray && index >=0 )
			{
				testTypeOpc = Val.vt;
				putArrayElement2<LONG>(currentVal, sValue.l, index, Val);
			}
		}
		break;

	case DEVIO_DATA_FLOAT :
		if( Val.vt == VT_R4)
		{
			testTypeOpc = Val.vt;
			Val.fltVal = sValue.f;
		}
		else if( Val.vt == (VT_R4 | VT_ARRAY) && elementArray && index >=0 )
		{
			testTypeOpc = Val.vt;
			putArrayElement2<FLOAT>(currentVal, sValue.f, index, Val);
		}
		break;

	case DEVIO_DATA_DOUBLE :

		if( (Val.vt == (VT_R8 | VT_ARRAY) || Val.vt == (VT_CY | VT_ARRAY) || Val.vt == (VT_UI8 | VT_ARRAY) || Val.vt == (VT_I8 | VT_ARRAY) ) && elementArray && index >=0 )
		{
			testTypeOpc = Val.vt;
			putArrayElement2<DOUBLE>(currentVal, sValue.d, index, Val);
		}
		else
		{
			switch(Val.vt)
			{
			case VT_CY:
				VarCyFromR8(sValue.d, &Val.cyVal);
				testTypeOpc = Val.vt;
				break;
			case VT_UI8:
				VarUI8FromR8(sValue.d, &Val.ullVal);
				testTypeOpc = Val.vt;
				break;
			case VT_I8:
				VarI8FromR8(sValue.d, &Val.llVal);

				testTypeOpc = Val.vt;
				break;
			case VT_R8:
				Val.dblVal = sValue.d;
				testTypeOpc = Val.vt;
				break;
			default:
				throw ErrorTypeUnsupported("\nDevio Value To OPC Value :: Type Double Unsupported (%i)") %Val.vt;
				break;
			}
		}
		break;

	case DEVIO_DATA_STRING:
		if( Val.vt == VT_BSTR)
		{
			BYTE *bstr ;
			bstr = (BYTE *)malloc(sValue.sBuffer.usLength+2);
			memset(bstr,0,sValue.sBuffer.usLength+2);
			memcpy(bstr, (PCHAR)sValue.sBuffer.pvData, sValue.sBuffer.usLength);
			Val.bstrVal = ::SysAllocString(reinterpret_cast<OLECHAR*>(bstr));
			testTypeOpc = Val.vt;
		}
		break;
	case DEVIO_DATA_ARRAY:
		{
			switch(Val.vt)
			{
				case (VT_R8		| VT_ARRAY):
				case (VT_CY		| VT_ARRAY):
				case (VT_UI8	| VT_ARRAY):
				case (VT_I8		| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_DOUBLE )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(DOUBLE);
						testTypeOpc = Val.vt;
						putArrayElement<DOUBLE>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_I4		| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_LONG )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(LONG);
						testTypeOpc = Val.vt;
						putArrayElement<LONG>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_UI4	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(ULONG);
						testTypeOpc = Val.vt;
						putArrayElement<ULONG>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_INT	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_INT )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(INT);
						testTypeOpc = Val.vt;
						putArrayElement<LONG>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_UINT	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_UINT )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(UINT);
						testTypeOpc = Val.vt;
						putArrayElement<ULONG>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_R4		| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(FLOAT);
						testTypeOpc = Val.vt;
						putArrayElement<FLOAT>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_I2		| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_SHORT )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(SHORT);
						testTypeOpc = Val.vt;
						putArrayElement<SHORT>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_UI2	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(USHORT);
						testTypeOpc = Val.vt;
						putArrayElement<USHORT>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_BOOL	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_BOOL )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(BOOL);
						testTypeOpc = Val.vt;
						putArrayElement<BOOL>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);

					}
					break;

				case (VT_I1		| VT_ARRAY):
					if( sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(CHAR);
						testTypeOpc = Val.vt;
						putArrayElement<CHAR>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				case (VT_UI1	| VT_ARRAY):
					if( sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
						sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE )
					{
						if (usObjectSize == 0) usObjectSize = sizeof(UCHAR);
						testTypeOpc = Val.vt;
						putArrayElement<UCHAR>(Val.vt, sValue.sBuffer.usLength, usObjectSize, sValue.sBuffer.pvData, Val);
					}
					break;

				default:
					throw ErrorTypeUnsupported("\nDevio Value To OPC Value :: Type Array Unsupported (%i)") %Val.vt;
					break;
			}
		}
		break;

	default:
		throw ErrorTypeUnsupported("\nDevio Value To OPC Value :: Type not found (%i)") %usDevIOObjectType;
		break;

	}
	Val.vt = testTypeOpc;

	return testTypeOpc;
}		

//************** TIME OPC----> DevIO ****************

_DEVIO_TIME  DecodeTools::OpcToDevioTime(const FILETIME &ft)
{
	_DEVIO_TIME devioTime;
	ULARGE_INTEGER uli;
	ULONGLONG timeInSeconds;
	ULONGLONG timeInMiliSeconds;

	uli.LowPart = ft.dwLowDateTime;
	uli.HighPart = ft.dwHighDateTime;
	timeInSeconds = uli.QuadPart/TICKS_PER_SECOND - EPOCH_DIFFERENCE ;
	timeInMiliSeconds = (uli.QuadPart/10000 - EPOCH_DIFFERENCE*1000) -  timeInSeconds*1000;
	devioTime.ulTimeT = static_cast<unsigned long>(timeInSeconds);
	devioTime.usMs = static_cast<unsigned short>(timeInMiliSeconds);
	return devioTime;
}

//*************************************************************************
VOID DecodeTools::OpcToDevioTypeIO( IN DWORD accessRights, OUT USHORT &devioTypeIO)
{
	devioTypeIO = DEVIO_MAX_IOTYPE;

	switch(accessRights)
	{
	case OPC_READABLE:
		devioTypeIO = DEVIO_INPUT;
		break;
	case OPC_WRITEABLE:
		devioTypeIO = DEVIO_OUTPUT;
		break;
	case OPC_READABLE | OPC_WRITEABLE:
		devioTypeIO = DEVIO_INPUT_OUTPUT;
		break;
	default:
		break;
	}
}

HRESULT DecodeTools::TimeToVariantTime( IN time_t& time, OUT SOCmnVariant &Val )
{
	SYSTEMTIME SystemTime;

	struct tm* tm;
	memset(&tm, 0, sizeof(tm));
	time_t t = Val.lVal;
	tm=localtime(&t);

	SystemTime.wYear = tm->tm_year;
	SystemTime.wMonth = tm->tm_mon + 1;
	SystemTime.wDay = tm->tm_mday;

	SystemTime.wHour = tm->tm_hour;
	SystemTime.wMinute = tm->tm_min;
	SystemTime.wSecond = tm->tm_sec;

	return SystemTimeToVariantTime(&SystemTime, &Val.date);
}


HRESULT DecodeTools::VariantTimeToTime( IN const SOCmnVariant &Val, OUT ULONG &value)
{
	HRESULT RESULT = -1;
	SYSTEMTIME SystemTime;

	if( SUCCEEDED(RESULT = VariantTimeToSystemTime(Val.date, &SystemTime)) )
	{
		struct tm tm;
		memset(&tm, 0, sizeof(tm));

		tm.tm_year = SystemTime.wYear;
		tm.tm_mon  = SystemTime.wMonth - 1;
		tm.tm_mday = SystemTime.wDay;

		tm.tm_hour = SystemTime.wHour;
		tm.tm_min  = SystemTime.wMinute;
		tm.tm_sec  = SystemTime.wSecond;

		value = mktime(&tm);
	}
	return RESULT;
}

//***********************************************************************************************
void DecodeTools::tokenize( OUT StringList &idField, IN std::string idString, IN std::string sep )
{
	while (idString.size() != 0)
	{
		std::string::size_type p = idString.find( sep );
		if (p == std::string::npos)
		{
			idField.push_back(idString);
			idString = "";
		}
		else
		{
			if(p == 0)
			{
				idField.push_back("");
				idString.erase( 0, p + 1 );
			}
			else
			{
				idField.push_back(idString.substr( 0, p )) ;
				idString.erase( 0, p + 1 );
			}
		}
	}
}


}}
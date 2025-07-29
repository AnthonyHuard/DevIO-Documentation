//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcclient_overload_h_
#define _opcclient_overload_h_


#include <windows.h>
#include <memory>
#include <DevIo.h>
#include <DevIoKitThreads.h>
#include "Error.h"
#include <stdio.h>
#include <stdarg.h>
#include <tchar.h>
#include <conio.h>
#include <malloc.h>
#include <time.h>
#include <stdlib.h>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <iostream>
#include <map>
#include "SODaC.h"

#define TICKS_PER_SECOND 10000000
#define EPOCH_DIFFERENCE 11644473600

namespace DevIO { namespace IEOpcClient {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorServer )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorGroup )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorItem )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorTypeUnsupported )


	typedef std::map<int, std::string> mapArrayAddress;
	//***************  CREATOR *************************************************
	class Creator : public SODaCCreator
	{
	// The creator class is responsible for creating application specific objects
	// derived from SODaC classes
	public:
		virtual SODaCServer* createServer(IN SODaCEntry *parent);
		virtual SODaCGroup* createGroup(IN SODaCServer *parent);
		virtual SODaCItem* createItem(IN SODaCGroup *parent);
	};

	//************** SERVER *****************************************************
	class Server : public SODaCServerDefault
	{
	protected:
		virtual void onError(IN HRESULT res, IN DWORD errorcode);
		virtual void onSetObjectState(void);
		virtual void onShutdown(void);
	private:
		std::string m_trace;
	}; 

	//************* GROUP ******************************************************

	class Group : public SODaCGroupDefault
	{
	public:
		std::string		getBlocAddress()		const		{ return m_blocAddress;						}
		VOID setBlocAddress( std::string &sBloc)			{ m_blocAddress = sBloc;					}

	protected:
		virtual void onError(IN HRESULT res, IN DWORD errorcode);
		virtual void onSetObjectState(void);
	private:
		std::string		m_trace;
		std::string		m_blocAddress;
		
	}; 
	//******************* ITEM ************************************************

	struct ItemInfos
	{
		ItemInfos();
		ItemInfos(const ItemInfos& itemInfos);

		std::string		m_blocAdress;
		_DEVIO_OBJECT_HANDLE m_hBlocHandle;
		size_t			m_blocNo;
		std::string		m_address;
		_DEVIO_OBJECT_HANDLE m_hHandle;
		std::string		m_equipmentAddress;
		_DEVIO_OBJECT_HANDLE m_hEquipmentHandle;
		std::string		m_id;
		_DEVIO_TIME		m_devioTime;
		USHORT			m_typeVal;
		USHORT			m_index;
		USHORT			m_state;
		_DEVIO_VALUE	m_val;
		SOCmnVariant	m_valOpc;
		VARTYPE			m_typeOpc;
		FILETIME		m_timeStamp;
		DWORD			m_accessRights;
		mapArrayAddress m_mapArray;
		boost::shared_array<BYTE> m_arrayMemory;
	};

	class Item : public SODaCItemDefault
	{
	public:
		Item(const std::string& blocAdress);
/*
		std::string getBlocAddress() const {
			return m_itemInfos.m_blocAdress;
		}
		_DEVIO_OBJECT_HANDLE getBlocHandle() const {
			return m_itemInfos.m_hBlocHandle;
		}
		std::string getDevioAddress() const {
			return m_itemInfos.m_address;
		}
		_DEVIO_OBJECT_HANDLE getDevioHandle() const {
			return m_itemInfos.m_hHandle;
		}
		std::string getEquipmentAddress() const {
			return m_itemInfos.m_equipmentAddress;
		}
		_DEVIO_OBJECT_HANDLE getEquipmentHandle() const {
			return m_itemInfos.m_hEquipmentHandle;
		}
		std::string getId() const {
			return m_itemInfos.m_id;
		}
		_DEVIO_VALUE getVal() const {
			return m_itemInfos.m_val;
		}
*/		SOCmnVariant getValOpc() const {
			return m_itemInfos.m_valOpc;
		}
/*		USHORT getType() const {
			return m_itemInfos.m_typeVal;
		}
		VARTYPE getTypeOpc() const {
			return m_itemInfos.m_typeOpc;
		}
		USHORT getState() const {
			return m_itemInfos.m_state;
		}
*/		USHORT getIndex() const {
			return m_itemInfos.m_index;
		}
/*		_DEVIO_TIME getDevioTime() const {
			return m_itemInfos.m_devioTime;
		}
		DWORD getAccessRight() const {
			return m_itemInfos.m_accessRights;
		}
		mapArrayAddress getMapArray() const {
			return m_itemInfos.m_mapArray;
		}

		VOID ArrayUnaccessData() const {
			SafeArrayUnaccessData(m_itemInfos.m_valOpc.parray);
		}
*/		VOID setBlocAddressAndHandle(std::string address, _DEVIO_OBJECT_HANDLE handle, size_t blocNo) {
			m_itemInfos.m_blocAdress = address;
			m_itemInfos.m_hBlocHandle = handle;
			m_itemInfos.m_blocNo = blocNo;
		}
		VOID setDevioAddressAndHandle(std::string address, _DEVIO_OBJECT_HANDLE handle) {
			m_itemInfos.m_address = address;
			m_itemInfos.m_hHandle = handle;
		}
		VOID setDevioValue(USHORT usObjectType, const _PDEVIO_VALUE psValue) {
			m_itemInfos.m_typeVal = usObjectType;
			m_itemInfos.m_val = *psValue;
			if (usObjectType == DEVIO_DATA_ARRAY || usObjectType == DEVIO_DATA_STRING) {
				m_itemInfos.m_arrayMemory.reset(new BYTE[psValue->sBuffer.usLengthMax]);
				m_itemInfos.m_val.sBuffer.pvData = m_itemInfos.m_arrayMemory.get();
			}
		}
		VOID setIndex( USHORT index ) {
			m_itemInfos.m_index = index;
		}
		VOID setEquipmentAddressAndHandle( std::string &address, _DEVIO_OBJECT_HANDLE handle) {
			m_itemInfos.m_equipmentAddress = address;
			m_itemInfos.m_hEquipmentHandle = handle;
		}
		VOID setMapArray(int index, const std::string &address) {
			m_itemInfos.m_mapArray[index] = address;
		}

	protected:
		virtual void onSetReadValue(void);
		virtual void onSetWriteValue(void);
		virtual void onSetReadQuality(void);
		virtual void onError(IN HRESULT res, IN DWORD errorcode);
		virtual void onSetObjectState(void);

	private:
		std::string		m_trace;
		WORD			m_quality;
		FILETIME		m_timeStamp;
		ItemInfos		m_itemInfos;
	};

	//*********************** TRACE ***************************************************

	class OPCTraceHandler : public SOCmnTraceHandler 
	{
	public:
		virtual void onTrace(IN LPCTSTR traceString, IN USHORT level, IN DWORD mask, IN LPCTSTR objId, IN LPCTSTR text);
	};

	class DecodeTools
	{
	public:
		static USHORT		OpcToDevioState		( WORD quality );
		static VOID			OpcToDevioType		( VARTYPE OpcType, USHORT &usDevIOType, USHORT& size);
		static VARTYPE		DevioToOpcValue		( USHORT &usDevIOObjectType, _DEVIO_VALUE &psValue, SOCmnVariant &variant, SOCmnVariant &currentVal, bool elementArray, int index );
		static _DEVIO_TIME	OpcToDevioTime		( const FILETIME &ft);
		static VOID			OpcToDevioTypeIO	( DWORD accessRights, USHORT &devioTypeIO);
		static VOID			tokenize			( std::vector<std::string> &idField, std::string idString, std::string sep );
		static HRESULT		TimeToVariantTime	( time_t& time, SOCmnVariant &Val );
		static HRESULT		VariantTimeToTime	( IN const SOCmnVariant &Val, OUT ULONG &sValue);

	};


}}
#endif
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _S7_actionreadwritedata_h_
#define _S7_actionreadwritedata_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace S7IE
{

	class ActionReadWriteData : public Action
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void	clean();
			virtual bool	setup();
			virtual void	setAllDataState( USHORT usState );
			virtual void	setDataState(USHORT usDataIndex,USHORT usState);
			virtual std::string getId() const { return id; }

			bool decodeDataBool(DEVIO_SRV_OBJECT& object);
			bool decodeAddressDataBlockBool(DEVIO_SRV_OBJECT& object,int& Area, int& DBNumber,int& DataType,int& Offset,int& Bit,int& Long);
			bool decodeAddressDataBlock(DEVIO_SRV_OBJECT& object, int& Area, int& DBNumber,int& DataType,int& Offset,std::string& Type,int& Long,bool& isarray,int& ArrayLong);
			bool decodeAddressTimer(DEVIO_SRV_OBJECT& object, int& Area,int& offset,int& DataType,int& Long);
			bool decodeAddressCounter(DEVIO_SRV_OBJECT& object, int& Area,int& offset,int& DataType,int& Long);
			bool decodeAddressAEMBool(DEVIO_SRV_OBJECT& object,int& Area,int& DataType,int& Offset,int& Bit,int& Long);
			bool decodeAddressAEM(DEVIO_SRV_OBJECT& object,int& Area,int& DataType,int& Offset,std::string& Type,int &Long,bool& isarray,int& ArrayLong);
	
			int WordSize(int Amount, int WordLength);
			bool S7DataType(const std::string& type, int& dataType);
			bool S7Area(const std::string& area, int& s7Area);

			bool getAddressByteNumber(USHORT& usByteNumber, USHORT& usBitNumber, DEVIO_SRV_OBJECT & sObject);


			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};
} }

#endif

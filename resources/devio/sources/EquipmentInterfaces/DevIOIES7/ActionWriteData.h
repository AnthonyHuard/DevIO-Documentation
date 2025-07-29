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

#ifndef _S7_ActionWriteData_h_
#define _S7_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include"ActionWriteS7.h"
#include "Interface.h"
#include "Equipment.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE{

	class ActionWriteSubAction : public ActionWriteS7
	{
	public:
		typedef DevIOSharedPtr<ActionWriteSubAction> Ptr;
		ActionWriteSubAction(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum,
					int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int index, bool isarray, int arrayLong, bool commonEncoding = false);
	protected:
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		virtual std::string getId() const { return id; }
	};

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionWriteData();

			void setClient(S7Object client) { m_client = client; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);


		private:
			Result startCliWriteAction();
			Result startCliWriteBlocAction();

			void getSizeStringParameters(DEVIO_SRV_OBJECT sObject, USHORT& usObjectSizeEncoded, std::string& sDataType, 
									USHORT& usByteNumber, int& wlen);
			
			ActionWriteSubAction::Ptr m_actionWriteSubAction;

			S7Object m_client;
			int m_currentData;
			int m_blocArea;
			int m_blocDBNum;
			bool m_udcnxWriteData;
			bool m_blocDecoding;
			USHORT m_blocByteNumber;
	};
} }

#endif // _S7_ActionWriteData_h_
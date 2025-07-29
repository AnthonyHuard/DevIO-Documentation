//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _S7_actionreaddata_h_
#define _S7_actionreaddata_h_

#include "ActionReadWriteData.h"
#include "Interface.h"
#include "ActionReadS7.h"
#include "Equipment.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE
{
	//Classe ReadSubAction
	class ActionReadSubAction : public ActionReadS7
	{
		public:
			typedef DevIOSharedPtr<ActionReadSubAction> Ptr;
			ActionReadSubAction(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum, int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit,
						int index, bool isarray, int ArrayLong, bool commonDecoding = false);
			USHORT status() const { return m_status; }
		protected:
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
			virtual std::string getId() const { return id; }
	};

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionReadData();

			void setClient(S7Object client) { m_client = client; }

		protected:
			S7Object m_client;
			int m_currentData;
			bool m_udcnxReadData;
			bool m_commonDecoding;
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			Result startCliReadAction();
			Result startCliReadCommonDecodingAction(int Start, int Area, int DBNum = 0);
			
			ActionReadSubAction::Ptr m_actionReadSubAction;
	};
} }

#endif 

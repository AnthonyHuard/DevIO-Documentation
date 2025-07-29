//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionReadWriteData_h_
#define _jsonmqttie_ActionReadWriteData_h_

#include "Action.h"

namespace DevIO { namespace JsonMQTTIE
{

	class ActionReadWriteData : public Action
	{
	public:
		static const std::set<std::string> systemNames;
		bool objectsTime(std::string& timestamp, DEVIO_SRV_OBJECT& object);

		static ActionReadWriteData & global(){ return *pActionReadWriteData; }

	protected:
		ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		virtual void clean();

		void setAllDataState(USHORT usState);
		void setDataState(USHORT usState, USHORT usDataIndex);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

	private:
		static ActionReadWriteData * pActionReadWriteData;
	};

} }

#endif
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

#ifndef _texie_ActionReadData_h_
#define _texie_ActionReadData_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "Station.h"
#include "ActionReadWriteData.h"
#include "ActionGetStation.h"
#include "ActionGetCommunication.h"
#include "ActionGetPressureParam.h"
#include "ActionGetPressure.h"
#include "ActionGetInputs.h"
#include "ActionGetInputParam.h"
#include "ActionGetCounter.h"
#include "ActionWriteData.h"



namespace DevIO { namespace TexIE
{

	class ActionReadData : public ActionReadWriteData
	{
		public:
			typedef DevIOSharedPtr<ActionReadData> Ptr;

			ActionReadData( Equipment & equipment,DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest );		


		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			void decodeStation();
			void decodeCommunication();
			void decodePressureParam();
			void decodePressure();
			void decodeInputs();
			void decodeInputParam();
			void decodeCounter();
	
			ActionGetStation::Ptr m_actionGetStation;
			ActionGetCommunication::Ptr m_actionGetCommunication;
			ActionGetPressureParam::Ptr m_actionGetPressureParam;
			ActionGetPressure::Ptr m_actionGetPressure;
			ActionGetInputs::Ptr m_actionGetInputs;
			ActionGetInputParam::Ptr m_actionGetInputParam;
			ActionGetCounter::Ptr m_actionGetCounter;
			ActionWriteData::Ptr m_actionWriteData;

			Station m_station;
			Communication m_communication;
			PressureParam m_pressureParam;
			Pressure m_pressure;
			Inputs m_inputs;
			InputParam m_inputParam;
			Counting m_counting;

			USHORT m_startRegister;
	};

} }

#endif // _texie_ActionGetStation_h_

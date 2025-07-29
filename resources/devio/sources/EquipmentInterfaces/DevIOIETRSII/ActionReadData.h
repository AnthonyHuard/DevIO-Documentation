//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _trsiiie_ActionReadData_h_
#define _trsiiie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionEtat.h"
#include "Data.h"
#include "ActionReadDataWit.h"



namespace DevIO { namespace TrsIIIE
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			ActionEtatLecture::Ptr m_actionEtatLecture;
			ActionReadDataWit::Ptr m_actionReadDataWit;
						
			virtual Action::Result StartSubActionReadDataWit(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> &readWriteRequest);
			virtual Action::Result StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr );

			void readDataOptimi(DataOptimi &data, unsigned short Adr, unsigned short NumData);
			void readDataCourbeChauff(Data &data, unsigned short Adr, unsigned short NumData);
			void readDataPID(Data &data, unsigned short Adr, unsigned short NumData);
			void saveData(DataMap const& data);

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
		private:
			DataMap m_data;
			int m_nbVal;
			unsigned short m_ifirstval;
			int m_ilastVal;
			bool m_bMin;
			bool m_bMax;
	};

} }

#endif //

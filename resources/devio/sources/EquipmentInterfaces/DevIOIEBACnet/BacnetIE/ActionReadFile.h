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

#ifndef _bacnetie_ActionReadFile_h_
#define _bacnetie_ActionReadFile_h_

#include "BACnetIE/ActionReadWriteFile.h"
#include "BACnetIE/ActionGetTopology.h"
#include "BACnetIE/ActionReadPlanning.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadFile : public ActionReadWriteFile
	{
		public:
			ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionGetTopologyCompleted(Result subActionResult, ActionGetTopology & subAction);
			Result subActionReadPlanningCompleted(Result subActionResult, ActionReadPlanning & subAction);

			ActionReadPlanning::Ptr m_actionReadPlanning;
	};

} }

#endif // _bacnetie_ActionReadFile_h_

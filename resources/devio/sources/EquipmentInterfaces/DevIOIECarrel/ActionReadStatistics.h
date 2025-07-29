//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AK255IE_ActionReadStatistics_h_
#define _AK255IE_ActionReadStatistics_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace CarelIE {

	class ActionReadStatistics : public ActionReadWriteData
	{
	public:
		ActionReadStatistics(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

	private:
	};

} }

#endif


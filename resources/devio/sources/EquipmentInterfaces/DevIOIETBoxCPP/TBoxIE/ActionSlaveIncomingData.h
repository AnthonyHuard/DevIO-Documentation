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

#ifndef _TBoxie_ActionSlaveIncomingData_h_
#define _TBoxie_ActionSlaveIncomingData_h_

#include "TBoxIE/Action.h"


namespace DevIO { namespace TBoxIE
{
	class ActionSlaveIncomingData : public Action
	{
		public:
	
			ActionSlaveIncomingData(Equipment & equipment,DWORD adwNumber,PCHAR a_pszData,std::string channelInterface );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			std::string m_channelInterface;
			std::string m_strBuffer; 
			void AnalyseTrame(std::string stream);
	};

} }

#endif // _TBoxie_ActionConnect_h_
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

#ifndef _texie_ActionWriteMultipleRegisters_h_
#define _texie_ActionWriteMultipleRegisters_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "Station.h"
#include<vector>

namespace DevIO { namespace TexIE
{

	class ActionWriteMultipleRegisters : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWriteMultipleRegisters> Ptr;

			ActionWriteMultipleRegisters( Equipment & equipment , USHORT adresse, std::vector<USHORT> value);
			USHORT status() const { return m_status; }

			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			bool m_first;
			USHORT m_status;
			USHORT m_address;
			USHORT m_wordQuantity;
			BYTE   m_byteQuantity;
			std::vector<USHORT> m_value;
	};



} }

#endif // _texie_ActionWriteMultipleRegisters_h_

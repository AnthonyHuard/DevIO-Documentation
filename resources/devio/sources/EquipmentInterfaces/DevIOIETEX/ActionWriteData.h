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

#ifndef _texie_ActionWriteData_h_
#define _texie_ActionWriteData_h_



#include "DevIoKitAutoRequest.h"

#include "Equipment.h"
#include "ActionGetRegister.h"
#include "ActionWriteSingleRegister.h"
#include "ActionWriteMultipleRegisters.h"

#include <list>

namespace DevIO { namespace TexIE
{

	class ActionWriteData : public Action
	{
		public:
			ActionWriteData(Equipment & equipment, PDEVIO_SRV_READWRITE pReadWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			PDEVIO_SRV_READWRITE m_pReadWriteRequest;
			USHORT	m_bitsValue;
			USHORT	m_usMaskforBitsValue;	
			USHORT  m_usStartAddress;
			USHORT	m_usLen;
			
			PDEVIO_SRV_OBJECT m_pCurrentObject;
			std::list<PDEVIO_SRV_OBJECT> m_pObjectsWrite;
			Result WhatToDo();

			ActionGetRegister::Ptr m_actionGetBitsValue;
			ActionWriteSingleRegister::Ptr m_actionWriteSingleRegister;
			ActionWriteMultipleRegisters::Ptr m_actionWriteMultipleRegisters;

			USHORT m_AckValue;
	};

} }

#endif // _texie_ActionWriteData_h_
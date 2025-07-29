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

#ifndef _trsiie_Send_h_
#define _trsiie_Send_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include "Equipment.h"

namespace DevIO { namespace TrsIIIE {

class Equipment;

class Send {

	public:

		Send( const Equipment& equipment );

		USHORT sendTrame(const std::string & trame, bool envoi_checksum=true);
	

	protected:
		virtual std::string traceName() const;

	private:	
		const Equipment & m_equipment;
		BYTE checkSum(const std::string & trame);
		BYTE getCheckSum(const std::string & trame);
};

} }

#endif

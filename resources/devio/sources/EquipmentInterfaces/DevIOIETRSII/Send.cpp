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

#pragma warning( disable: 4275 4786 4251)

#include "Equipment.h"
#include "Interface.h"
#include "Send.h"

#include "DevIOKit.h"
#include "DevIOKitTrace.h"

#include <iostream>

namespace DevIO { namespace TrsIIIE {

Send::Send( const Equipment& equipment )
	:m_equipment(equipment)
{

}

std::string Send::traceName() const
{
	return "sending trame";
}

BYTE Send::checkSum(const std::string & str)
{
	USHORT dec=0;
	for(size_t i=0; i<str.size(); ++i)
		dec+=(USHORT)str[i];
	
	BYTE by=(BYTE)((64-(dec%64))+64);
	
	if (by == 128) 
		by=64;

	return by;
}

BYTE Send::getCheckSum(const std::string & str)
{
	if( m_equipment.isCheckSum() )
		return checkSum(str);
	else
		return 0x20;//espace
}

USHORT Send::sendTrame(const std::string & trame, bool envoi_checksum)
{
	std::string trame2 = trame;
	
	if(envoi_checksum)
	{
		trame2 += getCheckSum(trame);
		trame2 += m_equipment.getFinTrame();
	}
	

	USHORT usError = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.equipmentCallAddress().c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(trame2.size()),
		(PBYTE)trame2.data(),
		m_equipment.equipmentControlFlag());
	
  
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s)::sendTrame (usError = %d): %s") % m_equipment.id % usError % m_equipment.printTrame(trame2).c_str();

	return usError;
}

} }

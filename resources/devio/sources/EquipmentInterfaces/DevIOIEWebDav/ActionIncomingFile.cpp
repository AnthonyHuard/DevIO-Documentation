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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4996)
#endif

#include "ActionIncomingFile.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace IEWdav {

ActionIncomingFile::ActionIncomingFile(Equipment & equipment,std::string sdata)
	: Action( equipment )
	, m_data(sdata)
{
}

std::string ActionIncomingFile::traceName() const
{
	return "Incomming File";
}

void ActionIncomingFile::clean()
{
	Action::clean();
}

Action::Result ActionIncomingFile::start()
{
	USHORT usError;
	std::string eqCalladd=this->m_equipment.id.equipmentCallAddress;
    int brn = eqCalladd.length()-7;
	//equipment
	eqName += eqCalladd.substr(7 ,brn);
	size_t found = eqName.rfind(" ");
	eqName.erase(found);
	//fichier
	flName=this->m_data;
	found=flName.rfind("\\");
	flName.erase(0,found+1);
	
	usError = Interface::global().SetDllTrigger(flName,eqName);
	
	return Completed;
}

} }
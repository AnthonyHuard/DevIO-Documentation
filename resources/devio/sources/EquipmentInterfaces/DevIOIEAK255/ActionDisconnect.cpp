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

#include "stdafx.h"
#include "ActionDisconnect.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id;
	}
	else
	{
		std::set<std::string> historical = m_equipment.getHistorical();
		std::set<std::string>::iterator it;

		for (it = historical.begin(); it != historical.end(); it++)
		{
			std::vector<std::string> vFields;
			tokenize(vFields, *it, ";");

			if (vFields.size() == 4)
			{
				DEVIO_SRV_HISTORICAL histoRecord;
				HANDLE historicalHandle;

				memset(&histoRecord, 0, sizeof(histoRecord));

				strcpy((PSZ)histoRecord.aucEquipmentCallAddress, vFields[0].c_str());
				strcpy((PSZ)histoRecord.aucEquipmentAddress, vFields[1].c_str());
				strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, vFields[2].c_str());
				strcpy((PSZ)histoRecord.aucBlocAddress, vFields[3].c_str());
				histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
				histoRecord.hHandle = DEVIO_NO_HANDLE;

				DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

				time_t ulTime = time(NULL);

				if (m_equipment.getDayLight())
				{
					ulTime = ulTime + (INT)(m_equipment.getTimeZone() / 100) * 3600 + (m_equipment.getTimeZone() % 100) * 60 + 3600;
				}
				else
				{
					ulTime = ulTime + (INT)(m_equipment.getTimeZone() / 100) * 3600 + (m_equipment.getTimeZone() % 100) * 60;
				}

				strcpy(((PDEVIO_SRV_HISTORICAL_RECORD)historicalHandle)->sHistoricalRequest.sHistorical.achIEContext, ValueToString<time_t>(ulTime).c_str());

				DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
			}
		}
		m_equipment.setConnected(false);
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

} }

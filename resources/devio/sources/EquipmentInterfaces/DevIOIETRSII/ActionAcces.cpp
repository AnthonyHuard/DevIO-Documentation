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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "ActionAcces.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include <boost/tokenizer.hpp>
#include "Interface.h"

namespace DevIO { namespace TrsIIIE {

ActionAcces::ActionAcces( Equipment &equipment )
	: ActionTRSII( equipment )
{
	m_equipment.resetRetry();
}

std::string ActionAcces::traceName() const
{
	return "sending Acces Code";
}

Action::Result ActionAcces::start()
{
	Send send(m_equipment);
	std::string trame;	

	trame=ADR_ACCES;
	trame += m_equipment.getSeparateur();
	trame += m_equipment.getCode();
	trame += m_equipment.getSeparateur();

	if( send.sendTrame(trame) != DEVIO_OK )
	{	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Incorrect Password   ");	
		return Failed;
	}	

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer( m_equipment.timeout() );

return StillActive;
}

Action::Result ActionAcces::processEvent(const EventChannel & event)
{
	m_equipment.stopTimer();
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	if( Completed == decodeTrame(trame) )
	{
		PDEVIO_SRV_READ psSrvRead;
		USHORT len = static_cast<USHORT>(sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT)) + (m_strResult.size()+1) + (m_zones.size()+1));

		psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(len);
		if( psSrvRead )
		{
			memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE;
			psSrvRead->hEquipmentHandle	= DEVIO_NO_HANDLE;
			psSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
			psSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			memcpy(psSrvRead->aucBlocAddress, ADR_STATUT, sizeof(ADR_STATUT));
			psSrvRead->usBlocTypeIO = DEVIO_INPUT;

			USHORT cptData = 0;

			//code STATUT
			memcpy(psSrvRead->sObject[cptData].aucAddress, ADR_STATUT_CODE, sizeof(ADR_STATUT_CODE));
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_USHORT;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			std::istringstream iss(m_codeResult);
			USHORT statut;
			iss >> std::dec >> statut;
			psSrvRead->sObject[cptData].sValue.us = statut;

			ULONG lenData = sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT));
			PUCHAR dataBuffer = (PUCHAR)(psSrvRead) + lenData;

			cptData++;
			//code str
			memcpy(psSrvRead->sObject[cptData].aucAddress, ADR_STATUT_CODE_STR, sizeof(ADR_STATUT_CODE_STR));
			psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax = static_cast<USHORT>(m_strResult.size()+1);
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_ARRAY;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT_OUTPUT;
			psSrvRead->sObject[cptData].sValue.sBuffer.pvData  = dataBuffer;
			memcpy( (PCHAR)psSrvRead->sObject[cptData].sValue.sBuffer.pvData, m_strResult.c_str(), m_strResult.size());
			psSrvRead->sObject[cptData].sValue.sBuffer.usLength = static_cast<USHORT>(m_strResult.size());
			psSrvRead->sObject[cptData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			dataBuffer += psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;

			cptData++;
			//niveau
			memcpy(psSrvRead->sObject[cptData].aucAddress, ADR_STATUT_NIVEAU, sizeof(ADR_STATUT_NIVEAU));
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_USHORT;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			iss.str("");iss.str(m_niveau);
			USHORT us;
			iss >> std::dec >> us;
			psSrvRead->sObject[cptData].sValue.us = us;

			cptData++;
			//zones
			memcpy(psSrvRead->sObject[cptData].aucAddress, ADR_STATUT_ZONES, sizeof(ADR_STATUT_ZONES));
			psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax = static_cast<USHORT>(m_zones.size()+1);
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_ARRAY;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT_OUTPUT;
			psSrvRead->sObject[cptData].sValue.sBuffer.pvData  = dataBuffer;
			memcpy( (PCHAR)psSrvRead->sObject[cptData].sValue.sBuffer.pvData, m_zones.c_str(), m_zones.size());
			psSrvRead->sObject[cptData].sValue.sBuffer.usLength = static_cast<USHORT>(m_zones.size());
			psSrvRead->sObject[cptData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			cptData++;

			psSrvRead->usNumberOfData = cptData; 

			memcpy(psSrvRead->aucEquipmentAddress, m_equipment.id.equipmentAddress.c_str(), m_equipment.id.equipmentAddress.size());
			
			DevIOTime now = DevIOTime::now();
			for(int i=0; i<cptData; ++i)
			{
				psSrvRead->sObject[i].sTime = now;
			}

			// transmision des données vers le serveur
			DevIOReqSend((PSZ)Interface::global().serverName().c_str(),
								(USHORT)DEVIO_RID_UNSOLLICITED_READ,
								(PVOID)psSrvRead,
								len,
								(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOMemFree((PCHAR)psSrvRead);

			m_equipment.m_createTrame.clear();

			if(statut != 0)
				return Failed;
		}
		else
			return Failed;
	}
	else
		return Failed;

	return Completed;	
}

Action::Result ActionAcces::decodeTrame(const std::string & trame)
{
	//STATUT 000 OK 4 ABCDEFGH
	//STATUT 132 Accès interdit.
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if(trameField[0] == ADR_STATUT )
	{
		m_codeResult = trameField[1];

		if( m_codeResult == "000" )
		{
			m_strResult = trameField[2];

			if( m_strResult  == "OK" || m_strResult  == "Ok")
			{
				if(trameField.size() > 3)
				{
					m_niveau = trameField.at(3);
					m_zones = trameField.at(4);
				}
				return Completed;
			}
			else
				return Failed;
		}
		else
			return Failed;
	}
	else
		return Failed;
}


} }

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

#include "ActionIdent.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "EventTimerEquipment.h"
#include "AdressTrsii.h"
#include <string.h>
#include <boost/tokenizer.hpp>
#include "Interface.h"
#include "ActionTRSII.h"

namespace DevIO { namespace TrsIIIE { 

ActionIdent::ActionIdent( Equipment &equipment, bool incomingCall )
	: ActionTRSII(equipment)
	  ,m_incomingCall( incomingCall )
{
}

std::string ActionIdent::traceName() const
{
	return "sending Ident";
}

Action::Result ActionIdent::start()
{
	std::string trame ;

	trame = ADR_IDENT;
	trame += "?";
	trame += m_equipment.getSeparateur();

	if(m_incomingCall)
	{   
		m_equipment.setCheckSum(true);
		m_equipment.setEquipmentRetryMaxAndTimeout( Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout() );
	}

	Send send(m_equipment);	
	
	if( send.sendTrame(trame) != DEVIO_OK)
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_IDENT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionIdent::processEvent(const EventChannel & event)
{
	m_equipment.stopTimer();
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	Result res = decodeTrame(trame);

	if (m_incomingCall)
		return Completed;
	else if( Completed == res )
	{
		PDEVIO_SRV_READ psSrvRead;
		// DEVIO_SRV_READ + 4
		// caracteres pour l'id : m_identApp.size()+1
		// caracteres pour la version logiciel : m_versLog.size() +1
		// caracteres pour le type appareil sous forme libelle : m_typeAppNom.size()+1
		USHORT len = static_cast<USHORT>(sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT)) + (m_identApp.size()-1) + m_versLog.size() + m_typeAppNom.size());
	
		psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(len);
		if( psSrvRead )
		{
			memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));
			memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;
		
			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE;
			psSrvRead->hEquipmentHandle	= DEVIO_NO_HANDLE;
			psSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
			psSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			memcpy(psSrvRead->aucBlocAddress, ADR_IDENT, sizeof(ADR_IDENT));
			psSrvRead->usBlocTypeIO = DEVIO_INPUT;

			USHORT cptData = 0;
			ULONG lenData = sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT));
			PUCHAR dataBuffer = (PUCHAR)(psSrvRead) + lenData;

			//id appareil
			strcpy((PSZ)psSrvRead->sObject[cptData].aucAddress, ADR_IDENT_APP);
			psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax = static_cast<USHORT>(m_identApp.size() - 1);
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_ARRAY;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT_OUTPUT;
			psSrvRead->sObject[cptData].sValue.sBuffer.pvData  = dataBuffer;
			memcpy( (PCHAR)psSrvRead->sObject[cptData].sValue.sBuffer.pvData, m_identApp.c_str(), psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax); //sans=
			psSrvRead->sObject[cptData].sValue.sBuffer.usLength = psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			psSrvRead->sObject[cptData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			dataBuffer += psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			cptData++;

			//version log
			strcpy( (PSZ)psSrvRead->sObject[cptData].aucAddress, ADR_VERSION_LOG);
			psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax = static_cast<USHORT>(m_versLog.size());
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_ARRAY;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT;			
			psSrvRead->sObject[cptData].sValue.sBuffer.pvData  = dataBuffer;
			memcpy( (PCHAR)psSrvRead->sObject[cptData].sValue.sBuffer.pvData, m_versLog.c_str(), psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax);
			psSrvRead->sObject[cptData].sValue.sBuffer.usLength = psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			psSrvRead->sObject[cptData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;			
			
			dataBuffer += psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			cptData++;
			
			//type d'appareil numéro
			strcpy( (PCHAR)psSrvRead->sObject[cptData].aucAddress, ADR_TYPE_APP);
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_USHORT;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT;			
			std::istringstream iss(m_typeApp);
			USHORT type;
			iss >> type;
			psSrvRead->sObject[cptData].sValue.us = type;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;
			
			cptData++;

			//type d'appareil nom
			strcpy((PSZ)psSrvRead->sObject[cptData].aucAddress, ADR_TYPE_APP_LIB);
			psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax = static_cast<USHORT>(m_typeAppNom.size());
			psSrvRead->sObject[cptData].usType = DEVIO_DATA_ARRAY;
			psSrvRead->sObject[cptData].usTypeIO =  DEVIO_INPUT;
			psSrvRead->sObject[cptData].sValue.sBuffer.pvData  = dataBuffer;
			memcpy( (PCHAR)psSrvRead->sObject[cptData].sValue.sBuffer.pvData, m_typeAppNom.c_str(), psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax);
			psSrvRead->sObject[cptData].sValue.sBuffer.usLength = psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			psSrvRead->sObject[cptData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			psSrvRead->sObject[cptData].usState = DEVIO_OK;

			dataBuffer += psSrvRead->sObject[cptData].sValue.sBuffer.usLengthMax;
			cptData++;

			psSrvRead->usNumberOfData = cptData; 

			memcpy(psSrvRead->aucEquipmentAddress, m_equipment.id.equipmentAddress.c_str(), m_equipment.id.equipmentAddress.size());
			
			_DEVIO_TIME		sDevIOTime;
			DevIOGetTime(&sDevIOTime);
			for(int i=0; i<cptData; ++i)
			{
				psSrvRead->sObject[i].sTime = sDevIOTime;
			}

			// transmision des données vers le serveur
			DevIOReqSend((PSZ)Interface::global().serverName().c_str(),
								(USHORT)DEVIO_RID_UNSOLLICITED_READ,
								(PVOID)psSrvRead,
								len,
								(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOMemFree((PCHAR)psSrvRead);

			m_equipment.m_createTrame.clear();

			// Tester que l'adresse est la bonne
			if( m_identApp != m_equipment.id.equipmentAddress && cleanEndSpace(m_identApp) != cleanEndSpace(m_equipment.id.equipmentAddress) )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Incorrect Address <%s>, Should be <%s> ")  % m_equipment.id.equipmentAddress % m_identApp;
				return Failed;
			}
		}
		else
			return Failed;
	}
	else	
		return Failed;

	return Completed;
}

std::string nomEquipement(std::string typeApp)
{
	std::string nom;

	std::istringstream iss(typeApp);
	int i;
	iss >> std::hex >> i;

	switch(i)
	{
		case 10:
			nom= "MONET II";
			break;
		case 12:
			nom="BIMONET";
			break;
		case 20:
			nom="FORCE 100";
			break;
		case 24:
			nom="FORCE X (0 à 16)";
			break;
		case 25:
			nom="FORCE Bi-Modem";
			break;
		case 26:
			nom="FORCE MINI";
			break;
		case 27:
			nom="FORCE PLUS";
			break;
		case 28:
			nom="FORCE ECO";
			break;
		case 42:
			nom="CLIP";
			break;
		case 29:
			nom="CLIP NANO";
			break;
		case 30:
			nom="MODEM RTC";
			break;
		case 31:
			nom="MODEM BUS LS";
			break;
		case 32:
			nom="MODEM RADIO";
			break;
		case 33:
			nom="MODEM LS";
			break;
		default:
			nom="INCONNU";
			break;
	}
	return nom;
}

Action::Result ActionIdent::decodeTrame(const std::string & trame)
{
	std::vector<std::string> trameField;
	tokenize( trameField, trame, m_equipment.getSeparateur());

	if (trameField.size() != 4 || trameField[0] != ADR_IDENT "=")
		return Failed;
	
	//IDENT=<09>STATION-SUD<09>30a<09>2A<09>
	m_identApp = trameField[1];
	m_versLog = trameField[2];
	m_equipment.setVersion(m_versLog);
	m_typeApp = trameField[3];
	m_equipment.setUcTypeEquip(m_typeApp);
	m_typeAppNom = nomEquipement(m_typeApp);
	return Completed;
}


std::string ActionIdent::cleanEndSpace(std::string const& id)
{
	size_t ii = id.length();
	for (; ii != 0 && id[ii - 1] == ' '; --ii)
		;
	return id.substr(0, ii);
}

} }

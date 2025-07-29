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
   #pragma warning( disable : 4786 4275 4251 )
#endif


#include "DevIOIEVTInterface.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOIEVTEvents.h"
#include "DevIOIEVTActionQuit.h"
#include "DevIOIEVTActionConnect.h"
#include "DevIOIEVTActionDisconnect.h"
#include "DevIOIEVTActionIncomingCall.h"
#include "DevIOIEVTActionHistorical.h"
#include "DevIOIEVTActionReadData.h"
#include "DevIOIEVTActionWriteData.h"
#include "DevIOIEVTActionDiscovery.h"
#include "DevIOIEVTActionFileIjinus.h"
#include "DevIOIEVTActionFileXilog.h"
#include "DevIOIEVTActionFileSchneider.h"
#include "DevIOIEVTActionFileNitrolog.h"
#include "DevIOIEVTActionFileCasip.h"
#include "ActionFileProtight.h"
#include "DevIOKitXmlTimeZone.h"

#include "DevIOIEVT.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

#include <fstream>
#include <List>
#include <iterator>
#include <sstream>
#include <iostream>
#include <cctype>
#include <clocale>
#include <time.h>

#if defined(HAS_DYNAZIP)
// Dynazip
#include "dunzdll.h"	// Fonction de décompression d'un fichier
#endif
// booos
#include <boost/regex.hpp>

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// class DevIOIEVTEvent
//-----------------------------------------------------------------------------
DevIOIEVTEvent::DevIOIEVTEvent()
{
}

DevIOIEVTEvent::~DevIOIEVTEvent()
{
}
VOID DevIOIEVTEvent::renameFile(std::string &filePath, std::string extension)
{
	std::string renameFile;
	renameFile = filePath;
	renameFile.erase( filePath.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(filePath.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file Ijinus: %s ---> %s", filePath.c_str(), renameFile.c_str() );
	}
	else
	{
		if( extension == EXT_END)
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file: %s ---> %s", filePath.c_str(), renameFile.c_str() );
		else 
			DevIOScreenMsg( DEVIO_SCR_BLUE, "\n Rename file: %s ---> %s", filePath.c_str(), renameFile.c_str() );
	}
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventQuit
//-----------------------------------------------------------------------------
DevIOIEVTEventQuit::DevIOIEVTEventQuit()
{
}

VOID DevIOIEVTEventQuit::process( DevIOIEVTEquipments & equipments )
{
	// Pour chaque équipement connecté
	DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while( equipmentIt != equipments.end() )
	{
		// Commencer une action d'arret de l'interface équipement
		equipmentIt->second.startAction( new DevIOIEVTActionQuit() );

		if( equipmentIt->second.mustBeDeleted() )
		{
			// Retirer l'équipement de la liste et passer au suivant
			equipmentIt = equipments.erase( equipmentIt );
		}
		else
		{
			// Passer à l'équipement suivant
			++equipmentIt;
		}
	}

	// Positionner l'indicateur de demande d'arret du thread eventProcessing
	equipments.quit();
}


//-----------------------------------------------------------------------------
// class DevIOIEVTEventConnectDisconnect
//-----------------------------------------------------------------------------
DevIOIEVTEventConnectDisconnect::DevIOIEVTEventConnectDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest( connectRequest )
{
}

VOID DevIOIEVTEventConnectDisconnect::clean()
{
	for( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
}

VOID DevIOIEVTEventConnectDisconnect::process( DevIOIEVTEquipments & equipments )
{
	for( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		switch( m_connectRequest->sIoCtrl.usClass )
		{			
		case DEVIO_CNX:
			{
				switch( m_connectRequest->sIoCtrl.usFunction )
				{
					case DEVIO_CNX:
					{
						// Obtenir l'équipement
						EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
							m_connectRequest->sHeader.aucChannelAddress,
							m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
							m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress);


						DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
						DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;			
						if( !getResult.second && equipmentIt->second.incomingConnection() )
						{
							// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
							equipmentIt->second.updateEquipmentAddress( m_connectRequest->sEquipment[usEquipmentIndex].aucAddress );
						}

						equipmentIt->second.setEquipmentParameters(m_connectRequest.data());
						equipmentIt->second.setHandle( m_connectRequest->sEquipment[usEquipmentIndex].hHandle );
							// Start a connection
						equipmentIt->second.startAction( new DevIOIEVTActionConnect( m_connectRequest, usEquipmentIndex ));
						break;
					}

					case DEVIO_CNX_UNSOLLICITED:
					{
						// Trouver l'équipement
						EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
							m_connectRequest->sHeader.aucChannelAddress,
							m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
							m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress);

						DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

						if( equipmentIt == equipments.end() )
						{
							DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment not waiting connection" );
							m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
						}
						else
						{
							equipmentIt->second.setHandle( m_connectRequest->sEquipment[usEquipmentIndex].hHandle );
							equipmentIt->second.timerIncomingCallStop();
							// Start a connection
							equipmentIt->second.startAction( new DevIOIEVTActionConnect( m_connectRequest, usEquipmentIndex ));
						}

						break;
					}

					default:
					{
						DevIOScreenMsg( DEVIO_SCR_RED, "\n unsupported request" );
						m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
						break;
					}
				}

			break;
			}
		case DEVIO_DISCNX:
			{
				// Trouver l'équipement
				EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
					m_connectRequest->sHeader.aucChannelAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress);

				DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

				if( equipmentIt == equipments.end() )
				{
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already disconnected" );
					m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				}
				else
				{
					// Commencer une action de déconnexion
					equipmentIt->second.startAction( new DevIOIEVTActionDisconnect( m_connectRequest, usEquipmentIndex ));

					// Retirer l'équipement de la liste
					if( equipmentIt->second.mustBeDeleted() )
						equipments.erase( equipmentIt );

				}
				break;
			}

		default:
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n unsupported request" );
				m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
				break;
			}
		}
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventDiscovery
//-----------------------------------------------------------------------------
DevIOIEVTEventDiscovery::DevIOIEVTEventDiscovery(
	DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
	)
	: m_discoveryRequest( discoveryRequest )
{
}

VOID DevIOIEVTEventDiscovery::clean()
{
}

VOID DevIOIEVTEventDiscovery::process( DevIOIEVTEquipments & equipments )
{
	EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
		m_discoveryRequest->sHeader.aucChannelAddress,
		m_discoveryRequest->aucEquipmentAddress,
		m_discoveryRequest->aucEquipmentCallAddress);

	DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);

	DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
	
	if( !getResult.second && equipmentIt->second.incomingConnection() )
	{
		// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
		equipmentIt->second.updateEquipmentAddress( m_discoveryRequest->aucEquipmentAddress);
	}

	equipmentIt->second.startAction( new DevIOIEVTActionDiscovery( m_discoveryRequest));
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventHttpCommands
//-----------------------------------------------------------------------------
DevIOIEVTEventHttpCommands::DevIOIEVTEventHttpCommands(const std::string& equipmentAdress, const std::string& requestId)
	: m_equipmentAdress(equipmentAdress),
	m_requestId(requestId)
{

}

VOID DevIOIEVTEventHttpCommands::process(DevIOIEVTEquipments& equipments)
{
	EquipmentId id((PUCHAR)"", //m_readWriteRequest->sHeader.aucChannelInterface,
		(PUCHAR)"",
		(PUCHAR)m_equipmentAdress.c_str(),
		(PUCHAR)"");

	DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);
	if (equipmentIt == equipments.end())
	{
		DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
		equipmentIt = getResult.first;	
	}
	equipmentIt->second.requestId(m_requestId);

	DEVIO_SRV_WRITE sSrvWrite;
	memset(&sSrvWrite, 0, sizeof(sSrvWrite));

	sSrvWrite.sHeader.usAcces = DEVIO_ASYNCHRONE;
	sSrvWrite.sHeader.sStatus.usEquipment = DEVIO_OK;
	sSrvWrite.hEquipmentHandle = DEVIO_NO_HANDLE;
	sSrvWrite.hBlocHandle = DEVIO_NO_HANDLE;
	sSrvWrite.sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	strcpy((PSZ)sSrvWrite.aucEquipmentAddress, m_equipmentAdress.c_str());
	strcpy(reinterpret_cast<char*>(sSrvWrite.aucBlocAddress), ADR_BLOC_COMMANDS);
	sSrvWrite.usBlocTypeIO = DEVIO_OUTPUT;

	USHORT usErreur = DevIOReqSendL((PSZ)DevIOIEVTInterface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_WRITE,
		&sSrvWrite,
		sizeof(DEVIO_SRV_WRITE),
		DEVIO_PRIORITY_HIGHT);

	if (usErreur != DEVIO_OK)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error %s in DevIOReqSendL",
			DevIOStatus2Text((e_DEVIO_Status)usErreur));

		HTTP_REQUEST_ID requestId;
		HTTP_SET_NULL_ID(&requestId);
		std::stringstream id(m_requestId);
		id >> requestId;

		equipmentIt->second.initRequestId();
		DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			requestId,
			400,
			"Bad request",
			"DevIOReqSendL failed");
	}
}

// class DevIOIEVTEventIjnus
//-----------------------------------------------------------------------------
DevIOIEVTEventIjinus::DevIOIEVTEventIjinus( std::string ijinusFile, std::string equipmentAddress )
	: m_ijinusFile( ijinusFile ),
	m_equipmentAddress( equipmentAddress),
	m_http(false)
{

}
DevIOIEVTEventIjinus::DevIOIEVTEventIjinus(std::map<std::string, std::string> query)
	: m_query(query),
	m_equipmentAddress(query["name"]),
	m_http(true)
{

}
VOID DevIOIEVTEventIjinus::clean()
{
}
VOID DevIOIEVTEventIjinus::process( DevIOIEVTEquipments & equipments )
{
	EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
							(PUCHAR)"",
							(PUCHAR)m_equipmentAddress.c_str(),
		(PUCHAR)"");

	DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

	if (m_http)
	{
		if (equipmentIt != equipments.end())
		{
			equipmentIt->second.startAction(new DevIOIEVTActionFileIjinus(m_query));
		}
		else
		{
			DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
			DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
			equipmentIt->second.startAction(new DevIOIEVTActionFileIjinus(m_query));
		}
		return;
	}

	if (equipmentIt != equipments.end())
	{
		equipmentIt->second.startAction( new DevIOIEVTActionFileIjinus( m_ijinusFile, m_equipmentAddress ));			
	}
	else
	{
		DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
		DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
		equipmentIt->second.startAction( new DevIOIEVTActionFileIjinus( m_ijinusFile, m_equipmentAddress ));
	}
	
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventNitrolog
//-----------------------------------------------------------------------------
DevIOIEVTEventNitrolog::DevIOIEVTEventNitrolog(std::string nitrologFile, std::string equipmentAddress)
	: m_nitrologFile(nitrologFile),
	m_equipmentAddress(equipmentAddress),
	m_http(false)
{

}
DevIOIEVTEventNitrolog::DevIOIEVTEventNitrolog(std::map<std::string, std::string> query)
	: m_query(query),
	m_equipmentAddress(query["name"]),
	m_http(true)
{

}
VOID DevIOIEVTEventNitrolog::clean()
{
}
VOID DevIOIEVTEventNitrolog::process(DevIOIEVTEquipments& equipments)
{
	EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
		(PUCHAR)"",
		(PUCHAR)m_equipmentAddress.c_str(),
		(PUCHAR)"");

	DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

	if (m_http)
	{
		if (equipmentIt != equipments.end())
		{
			equipmentIt->second.startAction(new DevIOIEVTActionFileNitrolog(m_query));
		}
		else
		{
			DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
			DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
			equipmentIt->second.startAction(new DevIOIEVTActionFileNitrolog(m_query));
		}
		return;
	}

	if (equipmentIt != equipments.end())
	{
		equipmentIt->second.startAction(new DevIOIEVTActionFileNitrolog(m_nitrologFile, m_equipmentAddress));
	}
	else
	{
		DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
		DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
		equipmentIt->second.startAction(new DevIOIEVTActionFileNitrolog(m_nitrologFile, m_equipmentAddress));
	}

}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventXilog
//-----------------------------------------------------------------------------
DevIOIEVTEventXilog::DevIOIEVTEventXilog( std::string xilogFile, std::string equipmentAddress )
	: m_xilogFile( xilogFile ),
	  m_equipmentAddress( equipmentAddress)
{

}
VOID DevIOIEVTEventXilog::clean()
{
}
VOID DevIOIEVTEventXilog::process( DevIOIEVTEquipments & equipments )
{
	if( decodeFileName() )
	{
		EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
								(PUCHAR)"",
								(PUCHAR)m_equipmentAddress.c_str(),
			(PUCHAR)"");

		DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

		if( equipmentIt != equipments.end() )
		{
			equipmentIt->second.startAction( new DevIOIEVTActionFileXilog( m_xilogFile, m_equipmentAddress, m_typeFile ));			
		}
		else
		{
			DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
			DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
			equipmentIt->second.startAction( new DevIOIEVTActionFileXilog( m_xilogFile, m_equipmentAddress, m_typeFile ));
		}
	}
	else
	{
		std::string renameFile;
		renameFile = m_xilogFile;
		renameFile.erase( m_xilogFile.length() - strlen( EXT_BUSY ));
		renameFile += EXT_ERROR;

		if(!MoveFileEx(m_xilogFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file Xilog: %s -> %s", m_xilogFile.c_str(), renameFile.c_str() );
		else
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Format Name File Xilog Unknown: %s -> %s", m_xilogFile.c_str(), renameFile.c_str() );	
	}	
}

bool DevIOIEVTEventXilog::decodeFileName()
{
	std::vector<std::string> fields;
	std::string fileName;
	std::size_t found = m_xilogFile.rfind("\\");

	if( found != std::string::npos )
		fileName = m_xilogFile.substr(found+1);
	else
		return false;

	DevIOIEVTInterface::global().tokenize( fields, fileName, "_");

	if( fields.size() == 4 )
	{
		if( UpperCase(fields[2]) == "ALARM" || UpperCase(fields[2]) == "ALMCLR" )
		{
			m_equipmentAddress = fields[1];
			m_typeFile = true;
			return true;
		}
	}
	else if( fields.size() == 6 )
	{
		if( UpperCase(fields[2]) == "LOGDATA")
		{
			m_equipmentAddress = fields[1];
			m_typeFile = false;
			return true;
		}
	}
	return  false;
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventCasip
//-----------------------------------------------------------------------------
DevIOIEVTEventCasip::DevIOIEVTEventCasip(std::string nitrologFile)
	: m_casipFile(nitrologFile),
	m_equipmentAddress(""),
	m_http(false)
{

}
DevIOIEVTEventCasip::DevIOIEVTEventCasip(std::map<std::string, std::string> query)
	: m_query(query),
	m_equipmentAddress(query["name"]),
	m_http(true)
{

}
VOID DevIOIEVTEventCasip::clean()
{
}
VOID DevIOIEVTEventCasip::process(DevIOIEVTEquipments& equipments)
{
	if (decodeFileName())
	{
		EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
			(PUCHAR)"",
			(PUCHAR)m_equipmentAddress.c_str(),
			(PUCHAR)"");

		DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

		if (m_http)
		{
			if (equipmentIt != equipments.end())
			{
				equipmentIt->second.startAction(new DevIOIEVTActionFileCasip(m_query));
			}
			else
			{
				DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
				DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
				equipmentIt->second.startAction(new DevIOIEVTActionFileCasip(m_query));
			}
			return;
		}

		if (equipmentIt != equipments.end())
		{
			equipmentIt->second.startAction(new DevIOIEVTActionFileCasip(m_casipFile, m_equipmentAddress));
		}
		else
		{
			DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);
			DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
			equipmentIt->second.startAction(new DevIOIEVTActionFileCasip(m_casipFile, m_equipmentAddress));
		}
	}
	else
	{
		std::string renameFile;
		renameFile = m_casipFile;
		renameFile.erase(m_casipFile.length() - strlen(EXT_BUSY));
		renameFile += EXT_ERROR;

		if (!MoveFileEx(m_casipFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error rename file Casip: %s -> %s", m_casipFile.c_str(), renameFile.c_str());
		else
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Format Name File Casip Unknown: %s -> %s", m_casipFile.c_str(), renameFile.c_str());
	}
}

bool DevIOIEVTEventCasip::decodeFileName()
{
	if (m_http)
		return true;

	std::vector<std::string> fields;
	std::string fileName;
	std::size_t found = m_casipFile.rfind("\\");

	if (found != std::string::npos)
		fileName = m_casipFile.substr(found + 1);
	else
		return false;

	found = fileName.rfind("_");
	if (found != std::string::npos)
		m_equipmentAddress = fileName.substr(0, found);

	return true;
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventSchneider
//-----------------------------------------------------------------------------
DevIOIEVTEventSchneider::DevIOIEVTEventSchneider( std::string schneiderFile)
	: m_zipFile( schneiderFile )
{
}

VOID DevIOIEVTEventSchneider::clean()
{
}

VOID DevIOIEVTEventSchneider::process( DevIOIEVTEquipments & equipments )
{
USHORT usError = DEVIO_OK;

	if( decodeFileName() )
	{
		if (FileUNZipEXternal(const_cast<char*>(m_zipFile.c_str()), const_cast<char*>(m_extractDirectory.c_str())))
#if defined(HAS_DYNAZIP)
			usError = FileUNZip(pszZipFile, pszDestination);
#else
			usError = DEVIO_SYSTEM_ERROR;
#endif
		if (usError == DEVIO_OK)
		{
			std::string renameFile = m_csvFile;
			size_t pos = renameFile.rfind( '.', renameFile.length());

			renameFile.erase( pos );
			renameFile += EXT_BUSY;

			if(MoveFileEx(m_csvFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
			{

				DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(
									EquipmentId(
										(PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
										(PUCHAR)"",
										(PUCHAR)m_equipmentAddress.c_str(),
										(PUCHAR)"" ));

				if( equipmentIt != equipments.end() )
				{
					equipmentIt->second.startAction( new DevIOIEVTActionFileSchneider( m_zipFile, renameFile, m_equipmentAddress));
					
					return;
				}
				else
				{
					DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(
									EquipmentId(
										(PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
										(PUCHAR)"",
										(PUCHAR)m_equipmentAddress.c_str(),
										(PUCHAR)"" ));

					DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
					equipmentIt->second.startAction( new DevIOIEVTActionFileSchneider( m_zipFile, renameFile, m_equipmentAddress));
					
					return ;
				}
			}
			else
			{
				std::string renameFile = m_csvFile;
				renameFile.erase( renameFile.length() - strlen( EXT_BUSY ));
				renameFile += EXT_ERROR;

				if(!MoveFileEx(m_csvFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename csv File: %s -> %s", m_csvFile.c_str(), renameFile.c_str() );
				else
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Error Access to csv File: %s -> %s", m_csvFile.c_str(), renameFile.c_str() );	

			}
		}
	}

	std::string renameFile = m_zipFile;
	renameFile.erase( renameFile.length() - strlen( EXT_BUSY ));
	renameFile += EXT_ERROR;

	if(!MoveFileEx(m_zipFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename zip File: %s -> %s", m_zipFile.c_str(), renameFile.c_str() );
	else
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error Exctract files from zip File : %s -> %s", m_zipFile.c_str(), renameFile.c_str() );	

}

bool DevIOIEVTEventSchneider::decodeFileName()
{
	std::vector<std::string> fields;
	std::string fileName;
	std::size_t found = m_zipFile.rfind("\\");

	if( found != std::string::npos )
	{
		fileName = m_zipFile.substr(found+1);
		m_extractDirectory = m_zipFile.substr(0,found) + "\\" TEMP_DIRECTORY;
	}
	else
		return false;

	found = fileName.rfind("_");

	if( found != std::string::npos )
	{
		m_equipmentAddress = fileName.substr(0,found);
	}

	found = fileName.find(EXT_BUSY);

	if( found != std::string::npos )
	{
		fileName.replace(found, strlen( EXT_BUSY ), EXT_CSV);
		m_csvFile = m_extractDirectory + "\\" + fileName;
		return true;
	}

	return  false;
}
#if defined(HAS_DYNAZIP)
USHORT DevIOIEVTEventSchneider::FileUNZip( PSZ pszZipFile, PSZ pszDestination )
{
USHORT usError = DEVIO_OK;
UNZIPCMDSTRUCT  ucs;
int result = 0;
DWORD dwTickCount;

	ucs.unzipStructSize = sizeof(UNZIPCMDSTRUCT);	//(int) Size of the UNZIPCMDSTRUCT structure, in bytes.
	ucs.function = UNZIP_EXTRACT;	//(int) Operation you want dunzip() to perform. Values can be:
									// 0 - NO_OPERATION - No operation performed. 	
									// 1 - UNZIP_COUNTALLZIPMEMBERS  - Returns total number of items in the ZIP file.                    
									// 2 - UNZIP_GETNEXTZIPINFO - Retrieves information about the next item in a ZIP file and places it in a ZIPINFO structure.     
									// 3 - UNZIP_COUNTNAMEDZIPMEMBERS -  Retrieves the number of items in a ZIP file that match one of the file specifications in lpszFilespec.
									// 4 - UNZIP_GETNEXTNAMEDZIPINFO - Retrieves information about the next item in a ZIP file that matches lpszFilespec and places it in a ZIPINFO structure.       
									// 5 - UNZIP_GETCOMMENTSIZE - Retrieves the number of characters in the comment of a ZIP file.  
									// 6 - UNZIP_GETCOMMENT - Retrieves a comment string from a ZIP file.            
									// 7 - UNZIP_GETINDEXEDZIPINFO - Retrieves information about an item in a ZIP file.
									// 8 - UNZIP_EXTRACT - Extracts selected items from a ZIP file to the directory specified by lpszDestination.
									// 9 - UNZIP_FILETOMEM - Extracts a portion of the selected item and writes it to memory.
									// 10 - UNZIP_MEMTOMEM – Uncompresses a stream of data in memory and provides the uncompress data to your application as a stream in memory.
									// 11 - UNZIP_FILETOMEM_STREAM - Extracts an item (or portion of an item) from a ZIP file and provides the uncompressed data to your application as a stream in memory. 
	ucs.lpszZIPFile = (LPSTR)pszZipFile;	//(LPSTR)  Points to string containing full file spec of ZIP file (eg. C:\SPORTS\RUN.ZIP).
	ucs.zInfo = (ZIPINFO FAR *)NULL;	//(FAR *)  Application-provided far pointer to an instance of a ZIPINFO structure. 
	ucs.lpszFilespec = (LPSTR)"*.*";	//(LPSTR)  Points to zero-terminated string containing list of filespecs to match for extraction, each separated by one space.  You can include wildcards in filename or extension,  eg., ABC\JOG.* "SPORTS FANS\RUN.PCX" *.HLP. (Don't use with index.)  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	ucs.index = -1;	//(int) Integer identifying unique item in ZIP file (0  to n-1).  (Don't use with lpszFilespec.)
	ucs.lpszDestination = (LPSTR)pszDestination;	//(LPSTR)  Points to zero-terminated string specifying the destination drive and path for extraction   (eg. C:\SPORTS\). 
	ucs.freshenFlag = (BOOL)FALSE;	//(BOOL)  True - only select items modified more recently than their corresponding files in  destination directory (lpszDestination); False - select any item.  (Don't use with updateFlag.)
	ucs.updateFlag = (BOOL)FALSE;	//(BOOL)  True - only select new items or items more recent than their corresponding files in the destination directory (lpszDestination).   False - select any item.  (Don't use with freshenFlag.)
	ucs.overWriteFlag = (BOOL)TRUE;	//(BOOL)  True - OK to overwrite files w/o warning;   False - confirm before overwriting. 
	ucs.quietFlag = (BOOL)TRUE;	//(BOOL)  True - suppress most messages displayed by DLL; False  - show messages.
	ucs.testFlag = (BOOL)FALSE;	//(BOOL)  True - test mode (like extraction, but files not written);  False  - normal mode.
	ucs.noDirectoryNamesFlag = (BOOL)FALSE;	//(BOOL)  True - ignore stored path information;   False - append any stored path information to the destination subdirectory, followed by the filename.
	ucs.recurseFlag = (BOOL)TRUE;	//(BOOL)  True - recurse down directory path;  False - no recurse.
	ucs.noDirectoryItemsFlag = (BOOL)FALSE;	//(BOOL)  True - if an item is a directory (instead of a file), don't select it,   False - can select any item, even directory items.
	ucs.lpMinorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Minor Status Callback procedure which DLL calls at regular intervals during extraction of each item.  Allows progress indicator for each item.
	ucs.lpMinorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Minor Status Callback procedure.
	ucs.lpMajorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Major Status Callback Procedure which DLL calls as extraction of each item begins.   Allows progress indicator during multiple item extraction.
	ucs.lpMajorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Major Status Callback procedure.
	ucs.returnCount = 0;	//(int)  Value returned corresponds to counted number of zip items or string chars.
	ucs.lpszReturnString = (LPSTR)NULL;	//(LPSTR)  Application provided pointer to string in which DLL will place ZIP file comment.
	ucs.bDiagnostic = (BOOL)FALSE;	//(BOOL)  True - record operations to log file (DYNAZIP.LOG ); False - no log file. 
	ucs.bLF2CRLFFlag = (BOOL)FALSE;	//(BOOL)  True - each lone line feed character (LF) is changed to a carriage return/line feed (CRLF) when file is extracted;  False - no changes made during extraction.
	ucs.decryptFlag = (BOOL)FALSE;	//(BOOL)  True - Decrypt selected items using password pointed to by lpszDecryptCode;  False -  no decryption attempted. 
	ucs.lpszDecryptCode = (LPSTR)NULL;	//(LPSTR)  Points to string containing password (up to 65 chars) used if decryptFlag is True.
	ucs.lpMessageDisplay = (FARPROC)NULL;	//(FARPROC)  Far address of Message Display callback procedure that DLL calls when a message will be displayed or an event requires operator intervention.  
	ucs.lpMessageDisplayData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Message Display callback procedure.
	ucs.wUnzipSubOptions = USO_OVERWRITE_RO;	//(WORD) "OR" any of the following suboptions:
												// USO_OVERWRITE_RO
												// USO_MINORCANCEL
												// USO_EXTERNALPROG
												// USO_EXTPROGCANCEL
												// USO_IGNORELONGNAMES
												// USO_MANGLELONGNAMES
												// USO_FORCEREMOVEABLE 
												// USO_LOGZIPRESULTS 
	ucs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;	//
	ucs.lResv2 = 0;	//(long)  Reserved for future use.  Set to zero (0).
	ucs.lpRenameProc = (FARPROC)NULL;	//(FARPROC)  Far address of Rename callback procedure that DLL calls when it is about to unzip an item to a file.  Allows changes to filename, date, time, & attributes.
	ucs.lpRenameUserData = (void FAR *)NULL;	//(void FAR *)  Long value to be passed unmodified to Rename callback procedure.
	ucs.lpszExtProgTitle = (LPSTR)NULL;	//(LPSTR)  Points to string containing custom title for external progress monitor window.
	ucs.lpMemBlock = (void FAR *)NULL;	//(void FAR *)  Points to beginning location of block of memory for extracting item to memory.
	ucs.lMemBlockSize = 0;	//(long)  Size of block of memory (starting at lpMemBlock) to which an item is extracted.
	ucs.lStartingOffset = 0;	//(long)  Offset, in bytes, within ZIP file item from which file-to-memory extract begins.

	dwTickCount = GetTickCount();
	result = dunzip( (UNZIPCMDSTRUCT FAR *)&ucs );
	dwTickCount = GetTickCount() - dwTickCount;

	if( result)
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nERROR UNZipping files %d (INternal)", result );
		usError = DEVIO_SYSTEM_ERROR;
	}

return( usError );
}
#endif
int DevIOIEVTEventSchneider::FileUNZipEXternal(PSZ pszZipFile, PSZ pszDestination)
{
	int error = -1;

	// la commande externe est elle parametree ?
	std::string commande = DevIOIEVTInterface::global().cmd();
	if (!commande.length())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\nERROR UNZipping command not found");
		return error;
	}

	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	CHAR achCmd[1000];
	DWORD dw;
	DWORD dwTickCount;

	sprintf(achCmd, commande.c_str(), pszZipFile, pszDestination);
	DevIOScreenMsg(DEVIO_SCR_GREEN, "\nCommand line: '%s'", achCmd);

	memset(&si, 0, sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);

	DevIOScreenMsg(DEVIO_SCR_GREEN, "\nStart UNZipping files %s", pszZipFile);
	dwTickCount = GetTickCount();
	if (CreateProcess(NULL, achCmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi))
	{
		DWORD dwReturn = WaitForSingleObject(pi.hProcess, INFINITE);
		dwTickCount = GetTickCount() - dwTickCount;

		switch (dwReturn)
		{
		case WAIT_OBJECT_0:
			if (GetExitCodeProcess(pi.hProcess, &dw))
			{
				error = dw;
			}
			else
			{
				dw = GetLastError();
			}
			break;

		case WAIT_ABANDONED:
		default:
			dw = dwReturn;
			break;
		}

		if (error)
			DevIOScreenMsg(DEVIO_SCR_RED, "\nERROR UNZipping files %lu (EXternal)", dw);
		else
			DevIOScreenMsg(DEVIO_SCR_GREEN, "\nUNZipping files in %lu ms %s", dwTickCount, pszZipFile);
	}
	else
	{
		dw = GetLastError();
	}

	return error;
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventLerne
//-----------------------------------------------------------------------------
DevIOIEVTEventLerne::DevIOIEVTEventLerne( std::string lerneFile )
	: m_lerneFile( lerneFile )
{

}

VOID DevIOIEVTEventLerne::process( DevIOIEVTEquipments & equipments )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nProcess Lerne file: %s", m_lerneFile.c_str());
	std::ifstream inputFile( m_lerneFile.c_str() );
	if(inputFile)
	{	
		bool bDecod = true;
		while( !inputFile.eof() && bDecod )
		{
			char buf[255];
			inputFile.getline( buf, 255, '\n' );
			std::string line = buf;
			if( line.length())
			{
				bDecod = decodeLine(line);
			}
		}
		inputFile.close();
		std::string renameFile;
		if(!bDecod)
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\nError to decode Lerne file: %s", m_lerneFile.c_str());
			renameFile = m_lerneFile;
			renameFile.erase( m_lerneFile.length() - strlen( EXT_BUSY ));
			renameFile += EXT_ERROR;

			if( rename( m_lerneFile.c_str(), renameFile.c_str() ))
				DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file Lerne: %s -> %s", m_lerneFile.c_str(), renameFile.c_str() );
			else
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file Lerne: %s -> %s", m_lerneFile.c_str(), renameFile.c_str() );
		}
		else
		{
			renameFile = m_lerneFile;
			renameFile.erase( m_lerneFile.length() - strlen( EXT_BUSY ));
			renameFile += EXT_END;

			if( rename( m_lerneFile.c_str(), renameFile.c_str() ))
				DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file Lerne: %s -> %s", m_lerneFile.c_str(), renameFile.c_str() );
			else
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file Lerne: %s -> %s", m_lerneFile.c_str(), renameFile.c_str() );

		}

	}
}

std::string virecotes(std::string instring)
{
	std::string::size_type p= instring.find('\"');
	if ( p != std::string::npos )
	{
		instring.erase(0,p+1);
		p = instring.rfind('\"');
		if ( p != std::string::npos )
			instring.erase(p);
	}
	return instring;
}


bool isNumber( std::string str )
{
	bool bRet = false;
	std::string::iterator it;
	for ( it = str.begin();it!=str.end();it++)
	{
		if (isdigit(*it)|| *it == '-' || *it == '.') 
		{
			bRet = true;
		}
		else  
		{	
			bRet = false;
			break;
		}
	}
	return bRet;
}

bool DevIOIEVTEventLerne::decodeLine(std::string line)
{
	std::string lastline = line;
	std::list<std::string> champs;
	while ( !line.empty() )
	{
		std::string::size_type p = line.find( ':' );
		if ( p != std::string::npos )
		{
			champs.push_back(virecotes(line.substr( 0, p )));
			line.erase( 0, p+1 );
		}
		else
		{
			champs.push_back(virecotes(line));
			line.erase();
		}
	}
	if(champs.size() == 5)
	{
		 std::list<std::string>::iterator range_begin = champs.begin();
		 std::advance(range_begin,1);//on avance au deuxième
		 champs.erase(range_begin);	//on vire le champ "Identifiant propre à l’application tierce"

	}
	if(champs.size() == 4)
	{
		_DEVIO_HISTO_RECORD sRecord;
		DEVIO_SRV_HISTORICAL sHisto;
		HANDLE  hHistoricalHandle=NULL;
		memset(&sHisto,0,sizeof(sHisto));
		memset(&sRecord,0,sizeof(sRecord));

		std::string date = champs.front();
		champs.pop_front();
		std::string::size_type p = champs.front().find( '.' );
		if ( p == std::string::npos )
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n equipment.data don't match with: %s", champs.front().c_str());
			return false;
		}
		std::string equipment = champs.front().substr( 0, p );
		std::string data = champs.front().substr( p+1 );
		champs.pop_front();
		std::string value =	champs.front();
		champs.pop_front();
		std::string unit =	champs.front();
		champs.pop_front();

		if(isNumber(value))
		{
			std::istringstream iss( value );
			
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			iss >> sRecord.sValue.d;
			if(iss.fail())
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n Error to convert value %s to a floating double value", value.c_str());
				return false;
			}
		}
		else
		{
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			sRecord.sValue.b = DevIOIEVTInterface::global().ValueLerneIsTrue(value) ? TRUE : FALSE;
			
		}
		if(date.length() != 14)
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Error to convert time %s to AAAAMMJJhhmmss", date.c_str());
			return false;
		}

		struct tm tmTime;
		tmTime.tm_year = atoi(date.substr(0,4).c_str()) - 1900;
		tmTime.tm_mon = atoi(date.substr(4,2).c_str())-1;
		tmTime.tm_mday = atoi(date.substr(6,2).c_str());
		tmTime.tm_hour = atoi(date.substr(8,2).c_str());
		tmTime.tm_min  = atoi(date.substr(10,2).c_str());
		tmTime.tm_sec  = atoi(date.substr(12,2).c_str());
		
		// -1 pour prendre en compte l'heure d'été quand on est en été.
		tmTime.tm_isdst = -1;

		sRecord.sTime.ulTimeT = (ULONG) mktime(&tmTime);
		sRecord.sTime.usMs = (USHORT) 0;
		
		strcpy((PSZ)sHisto.sHistorical.aucDirFileEquipment,"HistoAlarms");
		strcpy((PSZ)sHisto.aucBlocAddress,"BlocAlarms");	// en accord avec l'import XML
		strcpy((PSZ)sHisto.aucEquipmentAddress,(PSZ)equipment.c_str());
		sHisto.hEquipmentHandle = DEVIO_NO_HANDLE;
		sHisto.hHandle = DEVIO_NO_HANDLE;
		DevIOStartHistoricalRecord(&sHisto,&hHistoricalHandle);
		if(hHistoricalHandle)
		{	
			// tous les historiques sont dans le même bloc.d'adresse "BlocAlarms", en accord avec l'IMPORT XML
			strcpy((PSZ)sRecord.aucBlocAddress,"BlocAlarms");
			strcpy((PSZ)sRecord.aucDataAddress,(PSZ)data.c_str());
			sRecord.usState = sRecord.usFreeState = DEVIO_OK ;
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			
			DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);

			DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_OK);
		}
		return true;	
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nLine format not supported: %s", lastline.c_str());
		return false;
	}
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventIncomingCall
//-----------------------------------------------------------------------------
DevIOIEVTEventIncomingCall::DevIOIEVTEventIncomingCall( std::string xmlFile )
	: m_xmlFile( xmlFile )
{
}

VOID DevIOIEVTEventIncomingCall::clean()
{
}

VOID DevIOIEVTEventIncomingCall::process( DevIOIEVTEquipments & equipments )
{
USHORT usError = DEVIO_OK;

	switch( DevIOIEVTInterface::global().vtType() )
	{
	case VTTYPE_EWON:
		{
			// nom des fichiers historiques: Histo_<adresse>_<nom entité>_<timeT>.eWON.txt
			// nom des fichiers alarmes: Alarm_<adresse>_<timeT>.eWON.txt
			// determine le type de fichier
			std::string address = "";
			std::string name = m_xmlFile.c_str();
			size_t p =  name.rfind( "Histo_" );
			if( p < name.length())
			{
				name.erase( 0, p + strlen( "Histo_" ));
				p = name.find( "_" );
				if( p < name.length())
				{
					name.erase( p );
					address = name;
				}
			}
			else
			{
				p = m_xmlFile.rfind( "Alarm_" );
				if( p < name.length())
				{
					name.erase( 0, p + strlen( "Alarm_" ));
					p = name.find( "_" );
					if( p < name.length())
					{
						name.erase( p );
						address = name;
					}
				}
			}

			if( address.length() > 0 && address.length() <= DEVIO_LEN_ADDRESS )
			{
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound equipment:address: %s", address.c_str());

				// recherche et insert si necessaire cet equipement
				EquipmentId id((PUCHAR)"", (PUCHAR)"", (PUCHAR)address.c_str(), (PUCHAR)"");
				DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);

				DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;

				// si insertion, pas d'action en cours ou
				// pas d'insertion mais ancien fichier abandonner
				if(( getResult.second )
				|| ( !getResult.second && ( equipmentIt->second.fileName() == "" )))
			
				{
					// memo du fichier pour traitement lors de la demande d'historiques
					equipmentIt->second.fileName( m_xmlFile.c_str() );
					equipmentIt->second.startAction( new DevIOIEVTActionIncomingCall() );
				}
				else
				{
					usError = DEVIO_ALREADY;
				}
			}
			else
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\nAddress error in file: %s", m_xmlFile.c_str() );
				usError = DEVIO_NO_OK;
			}

			std::string newExt;
			// selon l'erreur, renomme le fichier
			switch( usError )
			{
			case DEVIO_NO_OK:
				newExt = EXT_ERROR;
				break;
			case DEVIO_ALREADY:
				newExt = ".txt";
				break;
			case DEVIO_OK:
			default:
				// rien
				break;
			}

			if( newExt.length() )
			{
				std::string renameFile = m_xmlFile.c_str();

				renameFile.erase( m_xmlFile.length() - strlen( EXT_BUSY ));
				renameFile += newExt;

				if( rename( m_xmlFile.c_str(), renameFile.c_str() ))
					DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 1: %s -> %s", m_xmlFile.c_str(), renameFile.c_str() );
				else
					DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 1: %s -> %s", m_xmlFile.c_str(), renameFile.c_str() );
			}
		}

		break;
	case VTTYPE_TAIGA:
	case VTTYPE_SCHNEIDER:
	case VTTYPE_MANG:
	case VTTYPE_DTU2:
		{
			std::string address, callAddress;
			std::string fileName;

			std::size_t found = m_xmlFile.rfind("\\");
			if ( found != std::string::npos )
				fileName = m_xmlFile.substr(found + 1);

			if(DevIOIEVTInterface::global().vtType() == VTTYPE_MANG)
			{
				boost::smatch mr;
				if (boost::regex_match(fileName, mr, boost::regex("([A-Za-z0-9]+_[A-Za-z0-9]+)_([^.]*)\\..*")))
				{
					address = mr.str(1);
					callAddress = mr.str(2);
				}
			}
			else if(DevIOIEVTInterface::global().vtType() == VTTYPE_DTU2)
			{
				boost::smatch mr;
				if (boost::regex_match(fileName, mr, boost::regex("[A-Za-z0-9]+_([A-Za-z0-9]+)_.*")))
					address = mr.str(1);
			}
			else
			{
				found = fileName.rfind("_");
				if ( found != std::string::npos )
				{
					if (DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA)
						address = fileName.substr(found + 1, 8);
					else
						address = fileName.substr(0, found);
				}
			}

			if( address.length() > 0 && address.length() <= DEVIO_LEN_ADDRESS )
			{
				DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound equipment:address: %s", address.c_str());

				// recherche et insert si necessaire cet equipement
				EquipmentId id((PUCHAR)"", (PUCHAR)"", (PUCHAR)address.c_str(), (PUCHAR)callAddress.c_str());
				DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);

				DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;

				// si insertion, pas d'action en cours ou
				// pas d'insertion mais ancien fichier abandonner
				if(( getResult.second )
				|| ( !getResult.second && ( equipmentIt->second.fileName() == "" )))
				{
					// memo du fichier pour traitement lors de la demande d'historiques
					equipmentIt->second.fileName( m_xmlFile.c_str() );
					equipmentIt->second.startAction( new DevIOIEVTActionIncomingCall() );
				}
				else
				{
					usError = DEVIO_ALREADY;
				}
			}
			else
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\nAddress error in file: %s", m_xmlFile.c_str() );
				usError = DEVIO_NO_OK;
			}
		
			std::string newExt;
			// selon l'erreur, renomme le fichier
			switch( usError )
			{
			case DEVIO_NO_OK:
				newExt = EXT_ERROR;
				break;
			case DEVIO_ALREADY:
				if (DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA || DevIOIEVTInterface::global().vtType() == VTTYPE_MANG || DevIOIEVTInterface::global().vtType() == VTTYPE_DTU2)
					newExt = ".csv";
				else
					newExt = ".zip";
				break;
			case DEVIO_OK:
			default:
				// rien
				break;
			}

			if( newExt.length() )
			{
				std::string renameFile = m_xmlFile.c_str();

				renameFile.erase( m_xmlFile.length() - strlen( EXT_BUSY ));
				renameFile += newExt;

				if( rename( m_xmlFile.c_str(), renameFile.c_str() ))
					DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file 1: %s -> %s", m_xmlFile.c_str(), renameFile.c_str() );
				else
					DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file 1: %s -> %s", m_xmlFile.c_str(), renameFile.c_str() );
			}
		}
		break;
	default:
		{
			xmlDocPtr pXmlDoc = xmlReadFile( m_xmlFile.c_str(), NULL, 1 );
			if( pXmlDoc )
			{
				xmlNode *pXmlNodeRoot = xmlDocGetRootElement( pXmlDoc );
				if( pXmlNodeRoot )
				{
					std::string newExt, address;
					USHORT usError = getEquipmentAddress( pXmlNodeRoot, address );

					if (usError == DEVIO_OK)
					{
						EquipmentId id((PUCHAR)"", (PUCHAR)"", (PUCHAR)address.c_str(), (PUCHAR)"");

						DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get(id);

						DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;

						// si insertion, pas d'action en cours ou
						// pas d'insertion mais ancien fichier abandonner
						if( getResult.second || ( !getResult.second && equipmentIt->second.fileName() == "" ))
						{
							// memo du fichier pour traitement lors de la demande d'historiques
							equipmentIt->second.fileXML( pXmlDoc, m_xmlFile );
							pXmlDoc = 0;

							equipmentIt->second.startAction( new DevIOIEVTActionIncomingCall() );
						}
						else
						{
							usError = DEVIO_ALREADY;
							newExt = EXT_XML;
						}
					}
					else
					{
						newExt = EXT_ERROR;
					}

					if( newExt.length() )
					{
						std::string renameFile = m_xmlFile.c_str();

						renameFile.erase( m_xmlFile.length() - strlen( EXT_BUSY ));
						renameFile += newExt;

						if( rename( m_xmlFile.c_str(), renameFile.c_str() ))
							DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file: %s", renameFile.c_str() );
						else
							DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file: %s", renameFile.c_str() );
					}
				}
				else
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Error XML Get Root Element in file: %s", m_xmlFile.c_str() );

				if (pXmlDoc != 0)
					xmlFreeDoc( pXmlDoc );
			}
			else
				DevIOScreenMsg( DEVIO_SCR_RED, "\n Error XML Read File: %s", m_xmlFile.c_str() );
		}
		break;
	}
}

USHORT DevIOIEVTEventIncomingCall::getEquipmentAddress( xmlNodePtr pXmlNodeStart, std::string& address )
{
	if( pXmlNodeStart->type == XML_ELEMENT_NODE && pXmlNodeStart->name == DevIO::kit::isolat1ToUTF8( XML_NODE_TRANSMITTER ) )
	{
		xmlChar* pAddress = xmlGetProp( pXmlNodeStart, (PUCHAR)XML_ATTRIBUT_T_ADDRESS );
		if (pAddress != 0 && strlen( (char*)pAddress ) > 0 && strlen( (char*)pAddress ) <= DEVIO_LEN_ADDRESS )
		{
			address = (char*)pAddress;
			xmlFree( pAddress );
			return DEVIO_OK;
		}
	}

	return DEVIO_NO_OK;
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventPcVue
//-----------------------------------------------------------------------------
DevIOIEVTEventPcVue::DevIOIEVTEventPcVue( std::string xmlFile )
	: m_xmlFile( xmlFile )
{
}

VOID DevIOIEVTEventPcVue::clean()
{
	m_infos.clear();
}

VOID DevIOIEVTEventPcVue::process( DevIOIEVTEquipments & equipments )
{
	std::string address = "";
	std::string name = m_xmlFile.c_str();
	size_t p =  name.rfind( "\\" );

	if( p != std::string::npos )
	{
		name = name.substr(p+1);
		p =  name.find( "_" );

		if( p < name.length())
		{
			name = name.substr(p+1);
			p =  name.find( "_" );
			if( p < name.length())
			{
				name = name.substr(0,p);
			}
			else
			{
				renameFile(m_xmlFile, EXT_ERROR);
				return;
			}
		}
		else
		{
			renameFile(m_xmlFile, EXT_ERROR);
			return;
		}
	}
	else
	{
		renameFile(m_xmlFile, EXT_ERROR);
		return;
	}

	xmlDocPtr pXmlDoc;
	xmlNode *pXmlNodeRoot = NULL;

	pXmlDoc = xmlReadFile( m_xmlFile.c_str(), NULL, 1 );
	if( pXmlDoc )
	{
		pXmlNodeRoot = xmlDocGetRootElement( pXmlDoc );
		if( pXmlNodeRoot )
		{
			USHORT usError = parseEquipment( pXmlNodeRoot, name );

			if (usError == DEVIO_OK)
			{
				renameFile(m_xmlFile, EXT_END);
				m_infos.clear();
				return;
			}
		}
	}

	m_infos.clear();
	renameFile(m_xmlFile, EXT_ERROR);
}


//******************* ParseEquipment ******************************************
USHORT DevIOIEVTEventPcVue::parseEquipment( xmlNodePtr pXmlNodeStart, std::string &equipmentAddress )
{
	USHORT usError = DEVIO_NO_OK;
	std::string dataAdress;

	if( pXmlNodeStart->type == XML_ELEMENT_NODE && pXmlNodeStart->name == DevIO::kit::isolat1ToUTF8( XML_NODE_EXPORT_DATA ) )
	{
		for( xmlNode *psNode = pXmlNodeStart->children; psNode != 0; psNode = psNode->next )
		{
			if (psNode->type != XML_ELEMENT_NODE)
				continue;

			if( psNode->name == DevIO::kit::isolat1ToUTF8( XML_NODE_MODULE ) )
			{
				xmlChar* pAddress = xmlGetProp( psNode, (PUCHAR)XML_ATTRIBUT_T_RFID );
				if (pAddress != 0 && strlen( (char*)pAddress ) > 0 && strlen( (char*)pAddress ) <= DEVIO_LEN_ADDRESS )
				{
					m_equipmentAddress = (char*)pAddress;
					xmlFree( pAddress );
					size_t p =  m_equipmentAddress.find( "/" );

					if( p < m_equipmentAddress.length())
					{
						if( m_equipmentAddress.substr(0,p) == equipmentAddress )
						{
							dataAdress = m_equipmentAddress.substr(p+1);
							m_equipmentAddress = m_equipmentAddress.substr(0,p);
							usError = parseHisto(psNode, dataAdress);
						}
					}
				}
			}
		}
	}

	if( usError == DEVIO_OK )
	{
		usError = sendHisto();
		
		if( usError == DEVIO_OK )
		{
			return sendHistoAlarme();
		}
	}
	return DEVIO_NO_OK;
}
//***************************** ParseHisto *****************************************
USHORT DevIOIEVTEventPcVue::parseHisto(xmlNode *pXmlNodeHist, std::string &dataAdress)
{
	DataPcVuePtr Data;
	std::map<std::string, DataPcVuePtr>::iterator it;
	

	if ( m_infos.find(dataAdress) == m_infos.end() )
	{
		Data = DataPcVuePtr( new DataPcVue(dataAdress));
		m_infos.insert( std::pair<std::string, DataPcVuePtr>(dataAdress,Data));

		if( dataAdress.find("Alarme") != std::string::npos)
		{
			m_infos[dataAdress]->setDataAdress(dataAdress.substr(6));
		}
	}
		
	if (pXmlNodeHist->type != XML_ELEMENT_NODE)
		return DEVIO_NO_OK;

	for( xmlNode *psNode = pXmlNodeHist->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if( psNode->type == XML_ELEMENT_NODE && psNode->name == DevIO::kit::isolat1ToUTF8( XML_NODE_INDEX ) )
		{
			std::string date, val;

			xmlChar* prop = xmlGetProp( psNode, BAD_CAST XML_ATTRIBUT_H_TIME );
			date = (char*)prop;
			xmlFree( prop );
			prop = xmlGetProp( psNode, BAD_CAST XML_ATTRIBUT_H_VALEUR );
			val = (char*)prop;
			xmlFree( prop );

			it = m_infos.find(dataAdress);
	
			if ( it != m_infos.end() )
			{
				(*it).second->pushDate(date);
				(*it).second->pushVal(val);
			}
			else
			{
				return DEVIO_NO_OK;
			}
		}
	}
	return DEVIO_OK;
}
//********************** HISTO MESURES *************************
USHORT DevIOIEVTEventPcVue::sendHisto()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	std::ostringstream oss;
	std::map<std::string, DataPcVuePtr>::iterator it;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_BLOC_INPUT_PCVUE);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_INPUT_PCVUE);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, m_equipmentAddress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		for( it = m_infos.begin(); it != m_infos.end(); ++it)
		{
			if( (*it).first.find("Alarme") == std::string::npos )
			{
				std::vector<unsigned long> dateVect = (*it).second->getDateVect();
				std::vector<double> valVect = (*it).second->getValVect();

				for( size_t i = 0; i < dateVect.size() && i < valVect.size(); ++i)
				{
					memset(&sRecord,0,sizeof(sRecord));
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), (*it).second->getDataAdress().c_str());
					strcpy((PSZ)sRecord.aucBlocAddress,ADR_HISTO_PCVUE);	
					sRecord.usState = DEVIO_OK;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usObjectType = DEVIO_DATA_DOUBLE;
					sRecord.sValue.d = valVect[i];
					sRecord.sTime.ulTimeT = dateVect[i];
					DevIOSetHistoricalRecord(historicalHandle, sRecord);
				}
			}
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		return DEVIO_OK;
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		return DEVIO_NO_OK;
	}	
}
//*************** LEs Alarmes *********************
USHORT DevIOIEVTEventPcVue::sendHistoAlarme()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	std::ostringstream oss;
	std::map<std::string, DataPcVuePtr>::iterator it;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_BLOC_ALARM_PCVUE);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_ALARM_PCVUE);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, m_equipmentAddress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		for( it = m_infos.begin(); it != m_infos.end(); ++it)
		{
			if( (*it).first.find("Alarme") != std::string::npos )
			{
				std::vector<unsigned long> dateVect = (*it).second->getDateVect();
				std::vector<double> valVect = (*it).second->getValVect();

				for(size_t i = 0; i < dateVect.size() && i < valVect.size(); ++i)
				{
					memset(&sRecord,0,sizeof(sRecord));
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), (*it).second->getDataAdress().c_str());
					strcpy((PSZ)sRecord.aucBlocAddress,ADR_HISTO_PCVUE);	
					sRecord.usState = DEVIO_OK;
					sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					sRecord.usObjectType = DEVIO_DATA_BOOL;
					sRecord.sValue.b = valVect[i] ? true : false;
					sRecord.sTime.ulTimeT = dateVect[i];
					DevIOSetHistoricalRecord(historicalHandle, sRecord);
				}
			}
		}

		DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
		return DEVIO_OK;
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		return DEVIO_NO_OK;
	}	
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventDataAccess
//-----------------------------------------------------------------------------
VOID DevIOIEVTEventDataAccess::process( DevIOIEVTEquipments & equipments)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEventDataAccess::process" );
	// Trouver l'équipement
	DevIOIEVTEquipments::EquipmentIterator equipmentIt = findEquipment( equipments );

	if( equipmentIt == equipments.end() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment not connected" );
		clean();
		return;
	}

	// Start a data access
	startAction( equipmentIt->second );
	// 	Remove the equipment list

	if ( equipmentIt->second.mustBeDeleted() ) equipments.erase( equipmentIt );
}


//-----------------------------------------------------------------------------
// class DevIOIEVTEventReadWriteData
//-----------------------------------------------------------------------------
DevIOIEVTEventReadWriteData::DevIOIEVTEventReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest( readWriteRequest )
{
}

VOID DevIOIEVTEventReadWriteData::clean()
{
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEventReadWriteData::findEquipment(
	DevIOIEVTEquipments & equipments
	)
{
	if( DevIOIEVTInterface::global().vtType() != VTTYPE_IJINUS || DevIOIEVTInterface::global().vtType() != VTTYPE_XILOG &&  DevIOIEVTInterface::global().vtType() != VTTYPE_SCHNEIDER&&  
		DevIOIEVTInterface::global().vtType() != VTTYPE_TAIGA && DevIOIEVTInterface::global().vtType() != VTTYPE_MANG)
	{
		EquipmentId id((PUCHAR)"", //m_readWriteRequest->sHeader.aucChannelInterface,
			m_readWriteRequest->sHeader.aucChannelAddress,
			m_readWriteRequest->aucEquipmentAddress,
			m_readWriteRequest->aucEquipmentCallAddress);

		return equipments.find(id);
	}
	else
	{
		EquipmentId id((PUCHAR)"", //m_readWriteRequest->sHeader.aucChannelInterface,
			(PUCHAR)"",
			m_readWriteRequest->aucEquipmentAddress,
			(PUCHAR)"");

		return equipments.find(id);
	}

}
VOID DevIOIEVTEventReadWriteData::startAction( DevIOIEVTEquipment & equipment )
{
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	if ((DevIOIEVTInterface::global().http() || DevIOIEVTInterface::global().https()) 
		&& _stricmp(blocAddress.c_str(), ADR_BLOC_COMMANDS) == 0)
	{
		if (equipment.requestId().empty())
			return;

		HTTP_REQUEST_ID requestId;
		HTTP_SET_NULL_ID(&requestId);
		std::stringstream id(equipment.requestId());
		equipment.initRequestId();
		id >> requestId;

		DevIOScreenMsg(DEVIO_SCR_RED, "\n DEVIO_RID_WRITE");

		json_spirit::mArray respArray;
		for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			std::string value;
			devioValue >> value;

			json_spirit::mObject resp;
			resp["name"] = (PSZ)object.aucAddress;
			resp["timestamp"] = (long)object.sTime.ulTimeT;
			resp["value"] = value;
			respArray.push_back(resp);
		}

		std::string response = json_spirit::write_string((const json_spirit::mValue&)respArray);
		DevIOIEVTInterface::global().pHttpFileImportApi->httpGetResponse(
			requestId,
			200,
			"Ok",
			response);

		equipment.processEvent();
		return;
	}

	// Commencer une action de lecture ou d'écriture de données
	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:				
			equipment.startAction( new DevIOIEVTActionReadData( m_readWriteRequest ));
			break;

		case DEVIO_RID_WRITE:
			if( DevIOIEVTInterface::global().vtType() == VTTYPE_IJINUS )
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n DEVIO_RID_WRITE");
				
				if (equipment.getNumFile()<0)
				{
					equipment.setNumFile(m_readWriteRequest->sObject[0].sValue.us);
				}

				m_readWriteRequest->sObject[0].sTime = DevIOTime::now();
				m_readWriteRequest->sObject[0].sValue.us = equipment.getNumFile()+1;
				m_readWriteRequest->sObject[0].usState = DEVIO_OK;
				equipment.setNumFile(m_readWriteRequest->sObject[0].sValue.us);
				equipment.processEvent();
				return;	
			}
			else if( DevIOIEVTInterface::global().vtType() == VTTYPE_TAIGA )
			{
				equipment.startAction( new DevIOIEVTActionWriteData( m_readWriteRequest ));
			}

			break;
	}
}
//-----------------------------------------------------------------------------
// class DevIOIEVTEventTimerInterface
//-----------------------------------------------------------------------------
DevIOIEVTEventTimerInterface::DevIOIEVTEventTimerInterface( const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}


VOID DevIOIEVTEventTimerInterface::process( DevIOIEVTEquipments & equipments )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerInterface ");
	DevIOIEVTInterface::global().autoDeleteFile();
	DevIOIEVTInterface::global().startTimer(DevIOIEVTInterface::global().getDayTimer()*3600*1000);	
}

//-----------------------------------------------------------------------------
// class DevIOIEVTEventHistorical
//-----------------------------------------------------------------------------
DevIOIEVTEventHistorical::DevIOIEVTEventHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_historicalRequest( historicalRequest )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEventHistorical::DevIOIEVTEventHistorical" );
}

VOID DevIOIEVTEventHistorical::clean()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEventHistorical::clean" );
	m_historicalRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_historicalRequest->sTime );
}

DevIOIEVTEquipments::EquipmentIterator DevIOIEVTEventHistorical::findEquipment(
	DevIOIEVTEquipments & equipments )
{
	EquipmentId id((PUCHAR)"", //m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentCallAddress);

	return equipments.find(id);
}

VOID DevIOIEVTEventHistorical::startAction( DevIOIEVTEquipment & equipment )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDevIOIEVTEventHistorical::startAction" );
	// Commencer une action de lecture d'historique
	equipment.startAction( new DevIOIEVTActionHistorical( m_historicalRequest ));
}

//-----------------------------------------------------------------------------
// class EventProtight
//-----------------------------------------------------------------------------
EventProtight::EventProtight( const std::string& protightFile )
	: m_file( protightFile )
{
	xmlDocPtr pXmlDoc = xmlReadFile( m_file.c_str(), NULL, 1 );
	if( pXmlDoc )
	{
		xmlNode *pXmlNodeRoot = xmlDocGetRootElement( pXmlDoc );
		if( pXmlNodeRoot )
		{
			getEquipmentAddressProtight(pXmlNodeRoot, m_equipmentAddress);
		}

		xmlFreeDoc(pXmlDoc);
	}
}

VOID EventProtight::clean()
{
}

VOID EventProtight::process( DevIOIEVTEquipments & equipments )
{
	if (m_equipmentAddress.empty())
	{
		ActionFileProtight::renameFile(m_file, EXT_ERROR);
		return;
	}

	EquipmentId id((PUCHAR)"", //m_connectRequest->sHeader.aucChannelInterface,
							(PUCHAR)"",
							(PUCHAR)m_equipmentAddress.c_str(),
		(PUCHAR)"");

	DevIOIEVTEquipments::EquipmentIterator equipmentIt = equipments.find(id);

	if( equipmentIt != equipments.end() )
	{
		equipmentIt->second.startAction( new ActionFileProtight( m_file, m_equipmentAddress ));			
	}
	else
	{
		DevIOIEVTEquipments::GetEquipmentResult getResult = equipments.get( id );

		DevIOIEVTEquipments::EquipmentIterator equipmentIt = getResult.first;
		equipmentIt->second.startAction( new ActionFileProtight( m_file, m_equipmentAddress ));
	}
}

USHORT EventProtight::getEquipmentAddressProtight( xmlNodePtr pXmlNodeStart, std::string& address )
{
	if( DevIOIEVTInterface::global().vtType() == VTTYPE_PROTIGHT && pXmlNodeStart->type == XML_ELEMENT_NODE && pXmlNodeStart->name == DevIO::kit::isolat1ToUTF8( "TighteningJobResults" ) )
	{
		xmlNodePtr psNode;
		for (psNode = pXmlNodeStart->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type == XML_ELEMENT_NODE && _stricmp((PSZ)psNode->name, "Area") == 0)
				break;
		}
		if (psNode != 0)
		{
			address = (PSZ)xmlNodeGetContent(psNode);
			return DEVIO_OK;
		}
	}
	if( DevIOIEVTInterface::global().vtType() == VTTYPE_PROTIGHT2 && pXmlNodeStart->type == XML_ELEMENT_NODE && pXmlNodeStart->name == DevIO::kit::isolat1ToUTF8( "Responses" ) )
	{
		xmlNodePtr psNode;
		for (psNode = pXmlNodeStart->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type == XML_ELEMENT_NODE && _stricmp((PSZ)psNode->name, "Area") == 0)
				break;
		}
		if (psNode != 0)
		{
			address = (PSZ)xmlNodeGetContent(psNode);
			return DEVIO_OK;
		}
	}

	return DEVIO_NO_OK;
}

}}
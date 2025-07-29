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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionDiscovery.h"
#include "Interface.h"
#include "Equipment.h"

#include <DevIOIdParameters.h>

namespace DevIO { namespace PatliteIE {

// class ActionDiscovery

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

Equipment & ActionDiscovery::equipment() const
{
	return m_equipment;
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
	discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		AckRequestWithError( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	createBlocCurrentValues(); // Polling
	createBlocStatus(); // GRP0
	createBlocTorquing(m_blocLastTorquing, "LAST_TORQUING", "#36/0", "-GRP1", "LT");
	createBlocTorquing(m_blocOldestTorquing, "OLDEST_TORQUING", "#38", "-GRP2", "OT");
	createBlocTorquing(m_blocUnackTorquing, "UNACK_TORQUING", "#39", "-GRP3", "UT");
	createBlocInfos(); // GRP4
	createBlocSettings(); // GRP5
	createBlocCommands();
	AckRequestWithError(DEVIO_OK);

	return Completed;
}

void ActionDiscovery::AckRequestWithError(USHORT usError)
{
	discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

void ActionDiscovery::AckRequestWithFailed()
{
	discoveredEquipment.setState( DEVIO_SYSTEM_ERROR );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

void ActionDiscovery::createBlocCurrentValues()
{
	DevIO::kit::DiscoveredBloc& b = m_blocCurrentValues;
	b.setAddress( "CURRENT_VALUES" ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT;

	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 13 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 25 ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocTorquing(DevIO::kit::DiscoveredBloc& b, const std::string& n, const std::string& a, const std::string& p, const std::string& pfx)
{
	b.setAddress( a );
	b[ DEVIO_ID_PARAMETER_DESCRIPTION ] = n;
	b.setParameters( p ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT;

	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 0 , pfx + "_TorquingId" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 1 , pfx + "_Year" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 2 , pfx + "_Month" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 3 , pfx + "_Day" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 4 , pfx + "_Hours" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 5 , pfx + "_Minutes" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 6 , pfx + "_Seconds" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 7 , pfx + "_Mode" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 8 , pfx + "_InformationFlag" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 9 , pfx + "_TorqueMax" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 10, pfx + "_TorqueSetPoint" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 11, pfx + "_TorquingTime" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 12, pfx + "_AngleSetPoint" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 13, pfx + "_AngleMax" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 14, pfx + "_Angle40_100" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 15, pfx + "_PreloadingSetPoint" ); }
	{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, 16, pfx + "_PreloadingValue" ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocStatus()
{
	DevIO::kit::DiscoveredBloc& b = m_blocStatus;
	b.setAddress( "STATUS" ); 
	b.setParameters( "-GRP0" ); 
	b.sHeaderIO.ulPeriodicity = 10000;
	b.sHeaderIO.usIOType = DEVIO_INPUT;

	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 14 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 15 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 16 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 18 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 19 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 20 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 30 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 31 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 1, "Low battery" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 2, "Temperature variation" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 4, "Fall detection" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 34 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 35 ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocCommands()
{
	DevIO::kit::DiscoveredBloc& b = m_blocCommands;
	b.setAddress( "COMMANDS" ); 
	b.setParameters( "-SINGLEWRITE" ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 4 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 12 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 21 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 29 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 37 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 40 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 41 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 42 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 43 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 44, 200 ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocSettings()
{
	DevIO::kit::DiscoveredBloc& b = m_blocSettings;
	b.setAddress( "SETTINGS" ); 
	b.setParameters( "-SINGLEWRITE -GRP5" ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 5 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 7 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 10 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 22 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 23 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 26 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 27 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 28 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 1, "Low battery" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 2, "Temperature variation" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 4, "Fall detection" ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocInfos()
{
	DevIO::kit::DiscoveredBloc& b = m_blocInfos;
	b.setAddress( "INFOS" ); 
	b.setParameters( "-GRP4" ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 1, 1, "X" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 1, 2, "Y" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 1, 3, "Z" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 2, 1, "X" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 2, 2, "Y" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 2, 3, "Z" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 3 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 6 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 8 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 9 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 11, 1, "X" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 11, 2, "Y" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 11, 3, "Z" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 24 ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::addDataToBloc( DevIO::kit::DiscoveredBloc &devioBloc, DevIO::kit::DiscoveredData &d, size_t noDesc, int param, const std::string& compl )
{/*
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( DEVIO_NO_FLAG );
	std::ostringstream oss;
	oss << "#" << std::dec << noDesc;
	devioData.setAddress( oss.str() );
	devioData.setType( static_cast<e_DEVIO_Objects>(desc.devioType) );
	devioData.sHeaderIO.usIOType = desc.writeCommand.empty() ? DEVIO_INPUT : desc.readCommand.empty() ? DEVIO_OUTPUT : DEVIO_INPUT_OUTPUT;
	if (compl.empty())
		devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = desc.description;
	else
	{
		std::ostringstream oss2;
		oss2 << desc.description << " (" << compl << ")";
		devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss2.str();
	}

	if (desc.devioType == DEVIO_DATA_STRING)
	{
		devioData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		devioData.sElectricalValue.sBuffer.usLength = 0;
		devioData.sElectricalValue.sBuffer.usLengthMax = 20 * sizeof(USHORT);
	}

	devioBloc.add( devioData );*/
}

void ActionDiscovery::addIndexedDataToBloc( DevIO::kit::DiscoveredBloc &devioBloc, DevIO::kit::DiscoveredData &d, size_t index, const std::string& descript )
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( DEVIO_NO_FLAG );
	std::ostringstream oss;
	oss << "[" << std::dec << index << "]";
	devioData.sHeader.usEvenFamilly = 255;
	devioData.setAddress( oss.str() );
//	devioData.setType( static_cast<e_DEVIO_Objects>(ActionData::recordTypes[index]) );
	devioData.sHeaderIO.usIOType = DEVIO_INPUT;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descript;
	devioBloc.add( devioData );
}

} }

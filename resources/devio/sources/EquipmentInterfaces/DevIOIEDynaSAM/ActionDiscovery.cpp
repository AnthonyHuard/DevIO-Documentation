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

namespace DevIO { namespace DynaSAMIE {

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

	createBlocCurrentValues(); // Streaming
	createBlocStatus(); // GRP0
	createBlocTorquing(m_blocLastTorquing, "LAST_TORQUING", "#36/0", "-GRP1", "LT");
	createBlocTorquing(m_blocOldestTorquing, "OLDEST_TORQUING", "#38", "-GRP2", "OT");
	createBlocTorquing(m_blocUnackTorquing, "UNACK_TORQUING", "#39", "-GRP3", "UT");
	createBlocInfos(); // GRP4
	createBlocSettings(); // GRP5
	createBlocCommands();
	createBlocBitArray(m_blocCheckUp, 52, ActionData::checkUpRecordDesc, "-GRP6"); //GRP6
//	{ DevIO::kit::DiscoveredData d; addDataToEquipment( discoveredEquipment, d, 52 ); }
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

	for (size_t i = 0; i < ActionData::torquingRecordDesc.size(); ++i)
		{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, ActionData::torquingRecordDesc[i].index, ActionData::torquingRecordDesc[i].bit, pfx + "_" + ActionData::torquingRecordDesc[i].desc, ActionData::torquingRecordDesc[i].type ); }

	discoveredEquipment.add( b );
}

void ActionDiscovery::createBlocBitArray(DevIO::kit::DiscoveredBloc& b, size_t noDesc, const ActionData::RecordDesc& recordDesc, const std::string& p)
{
	if (noDesc == 0 || noDesc >= ActionData::commandList.size())
		return;

	const ActionData::CommandDesc& desc = ActionData::commandList[noDesc];

	std::ostringstream oss;
	oss << "#" << std::dec << noDesc;
	b.setAddress( oss.str() );
	b[ DEVIO_ID_PARAMETER_DESCRIPTION ] = desc.description;
	b.setParameters( p ); 
	b.sHeaderIO.ulPeriodicity = 0;
	b.sHeaderIO.usIOType = DEVIO_INPUT;

	for (size_t i = 0; i < recordDesc.size(); ++i)
		{ DevIO::kit::DiscoveredData d; addIndexedDataToBloc( b, d, recordDesc[i].index, recordDesc[i].bit, recordDesc[i].desc, recordDesc[i].type ); }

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
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 1, "Low battery" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 2, "Temperature variation" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 32, 4, "Fall detection" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 34 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 35 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 46 ); }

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
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 45 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 47 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 50 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 51 ); }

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
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 30 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 31 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 1, "Low battery" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 2, "Temperature variation" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 33, 4, "Fall detection" ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 48 ); }
	{ DevIO::kit::DiscoveredData d; addDataToBloc( b, d, 49 ); }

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
{
	if (noDesc == 0 || noDesc >= ActionData::commandList.size())
		return;

	const ActionData::CommandDesc& desc = ActionData::commandList[noDesc];
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( DEVIO_NO_FLAG );
	std::ostringstream oss;
	oss << "#" << std::dec << noDesc;
	if (param != -1 && desc.hasParameter)
		oss << "/" << param;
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

	devioBloc.add( devioData );
}

void ActionDiscovery::addIndexedDataToBloc( DevIO::kit::DiscoveredBloc &devioBloc, DevIO::kit::DiscoveredData &d, size_t index, int bit, const std::string& descript, USHORT ty )
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( DEVIO_NO_FLAG );
	std::ostringstream oss;
	oss << "[" << std::dec << index;
	if (bit != -1)
		oss << "/" << std::dec << bit;
	oss << "]";
	devioData.sHeader.usEvenFamilly = 255;
	devioData.setAddress( oss.str() );
	devioData.setType( static_cast<e_DEVIO_Objects>( ty ) );
	devioData.sHeaderIO.usIOType = DEVIO_INPUT;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descript;
	devioBloc.add( devioData );
}

void ActionDiscovery::addDataToEquipment( DevIO::kit::DiscoveredEquipment &devioEquipment, DevIO::kit::DiscoveredData &d, size_t noDesc, int param, const std::string& compl )
{
	if (noDesc == 0 || noDesc >= ActionData::commandList.size())
		return;

	const ActionData::CommandDesc& desc = ActionData::commandList[noDesc];
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( DEVIO_NO_FLAG );
	std::ostringstream oss;
	oss << "#" << std::dec << noDesc;
	if (param != -1 && desc.hasParameter)
		oss << "/" << param;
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

	devioEquipment.add( devioData );
}

} }

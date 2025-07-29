#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "DevIOIEVTActionDiscovery.h"
#include "DevIOIEVTActionFileXilog.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOIdParameters.h"

#include "DevIOKitDiscovery.h"

namespace DevIO { namespace IEVT {


DevIOIEVTActionDiscovery::DevIOIEVTActionDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	:m_discoveryRequest( discoveryRequest )
{
}

BOOL DevIOIEVTActionDiscovery::active()
{
	return m_active;	
}

VOID DevIOIEVTActionDiscovery::start(DevIOIEVTEquipment & equipment)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery Xilog Processing ........");

	if( DevIOIEVTInterface::global().vtType() == VTTYPE_XILOG && equipment.isGoodParameterXilog() )
		discovery(equipment);
	else
	{
		m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Bad Parameters in XILOG Model Equipment");
	}

	m_active = FALSE;
}

void DevIOIEVTActionDiscovery::discovery(DevIOIEVTEquipment & equipment)
{
	unsigned short numberDigitalChannel = equipment.getNumberDigitalChannel();
	unsigned short numberAnalogChannel = equipment.getNumberAnalogChannel();

	DevIO::kit::DiscoveredHistorical discoHistoMesure;
	discoHistoMesure.setAddress( ADR_HISTO );
	discoHistoMesure.setName( "XILOG_HISTO" );
	
	// bloc données Mesure/Archivage
	std::string blockIH = ADR_HISTO;
	DevIO::kit::DiscoveredBloc block_IH;
	block_IH.setAddress( blockIH ); 
	block_IH.sHeaderIO.ulPeriodicity = 0;
	block_IH.sHeaderIO.usIOType = DEVIO_INPUT;

	std::string input;

	for ( int i=1 ; i<= numberDigitalChannel*4 ; i++)
	{
		switch(i)
		{
		case 1:
			input=ADR_D1A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow 1";
			break;
		case 2:
			input=ADR_MAX_D1A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow max day D1A";
			break;
		case 3:
			input=ADR_MIN_D1A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow min day D1A";
			break;
		case 4:
			input=ADR_TOT_D1A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow totaliser D1A";
			break;
		case 5:
			input=ADR_D1B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow reverse 1";
			break;
		case 6:
			input=ADR_MAX_D1B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow max day D1B";
			break;
		case 7:
			input=ADR_MIN_D1B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow min day D1B";
			break;
		case 8:
			input=ADR_TOT_D1B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Total flow reverse 1";
			break;
		case 9:
			input=ADR_D2A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow 2";
			break;
		case 10:
			input=ADR_MAX_D2A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow max day D2A";
			break;
		case 11:
			input=ADR_MIN_D2A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow min day D2A";
			break;
		case 12:
			input=ADR_TOT_D2A;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Total flow 2";
			break;
		case 13:
			input=ADR_D2B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow reverse 2";
			break;
		case 14:
			input=ADR_MAX_D2B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow max day D2B";
			break;
		case 15:
			input=ADR_MIN_D2B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Flow min day D2B";
			break;
		case 16:
			input=ADR_TOT_D2B;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Total flow reverse 2";
			break;
		default:
			input="";
			break;
		}

		DevIO::kit::DiscoveredHistoricalLink hlinkM;

		if( DevIOIEVTInterface::global().isIHDC() )
		{
			{ DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH, m_descreption, input,  m_type, DEVIO_INPUT, d); }
			
			hlinkM.setBlocAddress( blockIH );
			hlinkM.setInfoFlags(DEVIO_FLAG_ALARM+DEVIO_FLAG_HISTORICAL);
		}
		else
		{
			hlinkM.setBlocAddress( blockIH );
			hlinkM.setInfoFlags(DEVIO_NO_FLAG);
		}

		hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = m_descreption;
		hlinkM.setDataLinkAddress( input );
		hlinkM.setDataAddress( input );
		discoHistoMesure.add( hlinkM );

		if( input == ADR_D1A	|| input == ADR_D2A || input == ADR_D1B || input == ADR_D2B )
		{
			hlinkM.setDataLinkAddress( input + "_min" );
			hlinkM.setDataAddress( input + "_min" );
			hlinkM.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
			discoHistoMesure.add( hlinkM );

			hlinkM.setDataLinkAddress( input + "_max" );
			hlinkM.setDataAddress( input + "_max" );
			hlinkM.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
			discoHistoMesure.add( hlinkM );
		}
	}

	for ( int j=1 ; j<= numberAnalogChannel*3 ; j++)
	{
		switch(j)
		{
		case 1:
			input=ADR_A1;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 1";
			break;
		case 2:
			input=ADR_MAX_A1;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 1";
			break;
		case 3:
			input=ADR_MIN_A1;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 1";
			break;
		case 4:
			input=ADR_A2;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 2";
		case 5:
			input=ADR_MAX_A2;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 2";
			break;
		case 6:
			input=ADR_MIN_A2;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 2";
			break;
		case 7:
			input=ADR_A3;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 3";
			break;
		case 8:
			input=ADR_MAX_A3;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 3";
		case 9:
			input=ADR_MIN_A3;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 3";
			break;
		case 10:
			input=ADR_A4;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 4";
			break;
		case 11:
			input=ADR_MAX_A4;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 4";
			break;
		case 12:
			input=ADR_MIN_A4;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 4";
		case 13:
			input=ADR_A5;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 5";
			break;
		case 14:
			input=ADR_MAX_A5;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 5";
			break;
		case 15:
			input=ADR_MIN_A5;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 5";
			break;
		case 16:
			input=ADR_A6;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 6";
		case 17:
			input=ADR_MAX_A6;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 6";
			break;
		case 18:
			input=ADR_MIN_A6;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 6";
			break;
		case 19:
			input=ADR_A7;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog 7";
			break;
		case 20:
			input=ADR_MAX_A7;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog max day 7";
		case 21:
			input=ADR_MIN_A7;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Analog min day 7";
			break;
		default:
			input="";
			break;
		}
		
		// BLOC HISTO
		DevIO::kit::DiscoveredHistoricalLink hlinkM;

		if( DevIOIEVTInterface::global().isIHDC() )
		{
			{ DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH, m_descreption, input,  m_type, DEVIO_INPUT, d); }
			
			hlinkM.setBlocAddress( blockIH );
			hlinkM.setInfoFlags(DEVIO_FLAG_ALARM+DEVIO_FLAG_HISTORICAL);
		}
		else
		{
			hlinkM.setBlocAddress( blockIH );
			hlinkM.setInfoFlags(DEVIO_NO_FLAG);
		}

		hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = m_descreption;
		hlinkM.setDataLinkAddress( input );
		hlinkM.setDataAddress( input );
		discoHistoMesure.add( hlinkM );

		if( input == ADR_A1		|| input == ADR_A2  || input == ADR_A3  || input == ADR_A4  ||
			input == ADR_A5		|| input == ADR_A6  || input == ADR_A7 )
		{
			hlinkM.setDataLinkAddress( input + "_min" );
			hlinkM.setDataAddress( input + "_min" );
			hlinkM.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
			discoHistoMesure.add( hlinkM );

			hlinkM.setDataLinkAddress( input + "_max" );
			hlinkM.setDataAddress( input + "_max" );
			hlinkM.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
			discoHistoMesure.add( hlinkM );
		}
	}
	
	// Sim Card
	input=ADR_SIM;
	m_type = DEVIO_DATA_BOOL;
	m_descreption = "SIM Card";

	DevIO::kit::DiscoveredHistoricalLink hlinkM; 
	
	{ DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH, m_descreption, input,  m_type, DEVIO_INPUT, d); }
		
	hlinkM.setBlocAddress( blockIH );

	if( DevIOIEVTInterface::global().isIHDC() )
	{
		hlinkM.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	}
	else
	{
		hlinkM.setInfoFlags(DEVIO_NO_FLAG);
	}

	hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = m_descreption;
	hlinkM.setDataLinkAddress( input );
	hlinkM.setDataAddress( input );
	discoHistoMesure.add( hlinkM );

	std::ostringstream oss;
	oss << equipment.getTypeEquipXilog() << "_" << m_discoveryRequest->aucEquipmentAddress;

	m_discoveredEquipment[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss.str();
	m_discoveredEquipment.add( block_IH );
	m_discoveredEquipment.add( discoHistoMesure );
	m_discoveredEquipment.setState( DEVIO_OK );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}


// Ajout des données Mesure/Archivage
void DevIOIEVTActionDiscovery::addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo, std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d)
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = 0;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = mnemo;
	devioData.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	devioBloc.add( devioData );

	if( address == ADR_D1A || address == ADR_D2A || address == ADR_D1B || address == ADR_D2B ||
		address == ADR_A1  || address == ADR_A2  || address == ADR_A3  || address == ADR_A4  ||
		address == ADR_A5  || address == ADR_A6  || address == ADR_A7)
	{
		DevIO::kit::DiscoveredData devioDataMin;
		DevIO::kit::DiscoveredData devioDataMax;

		devioDataMin.setAddress( address + "_min" );
		devioDataMin.setType( DEVIO_DATA_BOOL );
		devioDataMin.sHeaderIO.usIOType = DEVIO_INPUT;
		devioDataMin.sHeaderIO.ulPeriodicity = 0;
		devioDataMin[ DEVIO_ID_PARAMETER_DESCRIPTION ] = mnemo;
		devioDataMin.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
		devioBloc.add( devioDataMin );

		devioDataMax.setAddress( address + "_max" );
		devioDataMax.setType( DEVIO_DATA_BOOL );
		devioDataMax.sHeaderIO.usIOType = DEVIO_INPUT;
		devioDataMax.sHeaderIO.ulPeriodicity = 0;
		devioDataMax[ DEVIO_ID_PARAMETER_DESCRIPTION ] = mnemo;
		devioDataMax.setInfoFlags(DevIOIEVTInterface::global().isIHDC() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
		devioBloc.add( devioDataMax );
	}
}

VOID DevIOIEVTActionDiscovery::processEvent( DevIOIEVTEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}

} }
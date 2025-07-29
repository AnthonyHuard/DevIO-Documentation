#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "sms.h"
#include "DevIOKitDiscovery.h"
#include "ActionDiscovery.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOIdParameters.h"
#include "Kapta.h"
#include "sms.h"


namespace DevIO { namespace IESMS {


ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

std::string ActionDiscovery::traceName() const
{
	return "connecting equipment KAPTA";
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery KAPTA Processing ........");
	discovery();
	
	return Completed;	
}

void ActionDiscovery::discovery()
{
	DevIO::kit::DiscoveredHistorical discoHistoMesure;
	discoHistoMesure.setAddress( ADR_HISTO_H );
	discoHistoMesure.setName( "KAPTA_HISTO" );

	// bloc données état courant
	std::string blockIU = ADR_BLOC_INFO;
	DevIO::kit::DiscoveredBloc block_IU;
	block_IU.setAddress( blockIU); 
	block_IU.setParameters( "" );
	block_IU.sHeaderIO.ulPeriodicity = 0;
	block_IU.sHeaderIO.usIOType = DEVIO_INPUT;

	// bloc donnée numSms, version, ....etc
	std::string blockInfo = ADR_BLOC_INFO_KAPTA;
	DevIO::kit::DiscoveredBloc block_Info;
	block_Info.setAddress( blockInfo); 
	block_Info.setParameters( "" );
	block_Info.sHeaderIO.ulPeriodicity = 0;
	block_Info.sHeaderIO.usIOType = DEVIO_INPUT;
	

	// bloc données Mesure/Archivage
	std::string blockIH = ADR_HISTO_H;
	DevIO::kit::DiscoveredBloc block_IH;
	block_IH.setAddress( blockIH ); 
	block_IH.sHeaderIO.ulPeriodicity = 0;
	block_IH.sHeaderIO.usIOType = DEVIO_INPUT;


	std::string input;

	for ( int i=1 ; i<= 11 ; i++)
	{
		switch(i)
		{
		case 1:
			input=TENSION;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Voltage";
			break;
		case 2:
			input=ENCRASS;
			m_type = DEVIO_DATA_USHORT;
			m_descreption = "Fouling";
			break;
		case 3:
			input=CSQ;
			m_type = DEVIO_DATA_USHORT;
			m_descreption = "RSSI";
			break;
		case 4:
			input=MODE;
			m_type = DEVIO_DATA_USHORT;
			m_descreption = "Mode";
			break;
		case 5:
			input=FREQ;
			m_type = DEVIO_DATA_USHORT;
			m_descreption = "Emission Frequency";
			break;
		case 6:
			input=CHL1;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Chlore 1";
			break;
		case 7:
			input=CHL2;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Chlore 2";
			break;
		case 8:
			input=TEMP;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Temperature";
			break;
		case 9:
			input=CONDUC;
			m_type = DEVIO_DATA_USHORT;
			m_descreption = "Conductivity";
			break;
		case 10:
			input=PRESS;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Pressure";
			break;
		case 11:
			input=TGSM;
			m_type = DEVIO_DATA_DOUBLE;
			m_descreption = "Voltage GSM";
			break;
		default:
			input="";
			break;
		}
		//BLOC IU
		{ DevIO::kit::DiscoveredData d; addDataToBlockM( block_IU, m_descreption, input,  m_type, DEVIO_INPUT, d ); }
		
		// BLOC HISTO
		if(i>=6 && i<=10)  // CHL1, CHL2, TEMP , CONDUC, PRESS ----> données qui peuvent etre histrorisées
		{
			{ DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH, m_descreption, input,  m_type, DEVIO_INPUT, d); }
			DevIO::kit::DiscoveredHistoricalLink hlinkM; 
			hlinkM.setBlocAddress( blockIH );
			hlinkM.setInfoFlags(DEVIO_FLAG_HISTORICAL);
			hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = m_descreption;
			hlinkM.setDataLinkAddress( input );
			hlinkM.setDataAddress( input );
			discoHistoMesure.add( hlinkM );
		}
	}
	
	// Bloc "INFO"
	{ DevIO::kit::DiscoveredData d; addDataToBlockM( block_Info, "NumSMS",      "N_SMS",  DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; addDataToBlockM( block_Info, "Constructor", "CONST",  DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; addDataToBlockM( block_Info, "Version",      "VERS",  DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }

	std::ostringstream oss;
	oss << "Station KAPTA " << m_discoveryRequest->aucEquipmentAddress;
	m_discoveredEquipment[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss.str();
	m_discoveredEquipment.add( block_Info );
	m_discoveredEquipment.add( block_IU );
	m_discoveredEquipment.add( block_IH );
	m_discoveredEquipment.add( discoHistoMesure );

	m_discoveredEquipment.setState( DEVIO_OK );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}

// Ajout des données etas courants
void ActionDiscovery::addDataToBlockM( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo,  std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d )
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = 0;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] =mnemo;
	devioData.setInfoFlags(DEVIO_NO_FLAG);
	devioBloc.add( devioData );
}

// Ajout des données Mesure/Archivage
void ActionDiscovery::addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo, std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d)
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = 0;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = mnemo;
	devioData.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	devioBloc.add( devioData );

}

} }
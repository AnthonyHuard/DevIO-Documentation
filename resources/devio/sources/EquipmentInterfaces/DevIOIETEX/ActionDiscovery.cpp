#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif


#include "DevIOKitDiscovery.h"
#include "ActionDiscovery.h"
#include "Tex.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOIdParameters.h"



namespace DevIO { namespace TexIE {


ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

std::string ActionDiscovery::traceName() const
{
	return "Discovering equipment TEX";
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery TEX Processing ........");
	discovery();
	
	return Completed;	
}

std::string TEXAddress(unsigned int HEXaddress, int bitoffset = -1 )
{
	std::ostringstream TexAddress;
	TexAddress << std::setfill('0') << std::setw(4) << std::hex << HEXaddress;	
	if(bitoffset < 0)
		return TexAddress.str();
	TexAddress << '/' << std::dec << bitoffset;
	return TexAddress.str();



}

void ActionDiscovery::InsertStationDatas()
{
	DevIO::kit::DiscoveredData Refresh;
	Refresh.setAddress( "REFRESH" );
	Refresh.setType( DEVIO_DATA_BOOL );
	Refresh.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Refresh.sHeaderIO.ulPeriodicity = 0;
	Refresh[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Rafraichissement Station");
	Refresh.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back( Refresh );

	DevIO::kit::DiscoveredData upDate;
	upDate.setAddress( "UPDATE" );
	upDate.setType( DEVIO_DATA_BOOL );
	upDate.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	upDate.sHeaderIO.ulPeriodicity = 0;
	upDate[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Télé-Ordre/Paramétrage");
	upDate.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back( upDate );

	DevIO::kit::DiscoveredData reboot;
	reboot.setAddress( TEXAddress(REBOOT_STATION) );
	reboot.setType( DEVIO_DATA_BOOL );
	reboot.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	reboot.sHeaderIO.ulPeriodicity = 0;
	reboot[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Redémarrage Station");
	m_stationDatas.push_back(reboot);


	DevIO::kit::DiscoveredData model;
	model.setAddress( TEXAddress(STATION_MODEL) );
	model.setType( DEVIO_DATA_ARRAY );
	model.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	model.sElectricalValue.sBuffer.usLengthMax = STRING31;
	model.sHeaderIO.usIOType = DEVIO_INPUT;
	model.sHeaderIO.ulPeriodicity = 0;
	model[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Modèle");
	model.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(model);

	DevIO::kit::DiscoveredData serialnumber;
	serialnumber.setAddress( TEXAddress(STATION_SERIAL_NUMBER) );
	serialnumber.setType( DEVIO_DATA_ARRAY );
	serialnumber.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	serialnumber.sElectricalValue.sBuffer.usLengthMax = STRING31;
	serialnumber.sHeaderIO.usIOType = DEVIO_INPUT;
	serialnumber.sHeaderIO.ulPeriodicity = 0;
	serialnumber[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Numéro de série");
	serialnumber.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(serialnumber);

	DevIO::kit::DiscoveredData powerType;
	powerType.setAddress( TEXAddress(STATION_POWER_TYPE) );
	powerType.setType( DEVIO_DATA_USHORT );
	powerType.sHeaderIO.usIOType = DEVIO_INPUT;
	powerType.sHeaderIO.ulPeriodicity = 0;
	powerType[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Type d'alimentation");
	powerType.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(powerType);

	DevIO::kit::DiscoveredData firmware;
	firmware.setAddress( TEXAddress(STATION_FIRMWARE) );
	firmware.setType( DEVIO_DATA_ARRAY );
	firmware.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	firmware.sElectricalValue.sBuffer.usLengthMax = STRING7;
	firmware.sHeaderIO.usIOType = DEVIO_INPUT;
	firmware.sHeaderIO.ulPeriodicity = 0;
	firmware[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Firmware");
	firmware.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(firmware);

//Raison d'appel

	DevIO::kit::DiscoveredData distant;
	distant.setAddress( TEXAddress(STATION_CALL_REASON,BIT_DISTANT_INTERROGATION) );
	distant.setType( DEVIO_DATA_BOOL );
	distant.sHeaderIO.usIOType = DEVIO_INPUT;
	distant.sHeaderIO.ulPeriodicity = 0;
	distant[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Interrogation à distance");
	distant.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(distant);

	DevIO::kit::DiscoveredData alarm;
	alarm.setAddress( TEXAddress(STATION_CALL_REASON,BIT_ALARM) );
	alarm.setType( DEVIO_DATA_BOOL );
	alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	alarm.sHeaderIO.ulPeriodicity = 0;
	alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Alarme");
	alarm.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(alarm);

	DevIO::kit::DiscoveredData presenceOP;
	presenceOP.setAddress( TEXAddress(STATION_CALL_REASON,BIT_ACTIVE_OPERATOR) );
	presenceOP.setType( DEVIO_DATA_BOOL );
	presenceOP.sHeaderIO.usIOType = DEVIO_INPUT;
	presenceOP.sHeaderIO.ulPeriodicity = 0;
	presenceOP[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Présence Operateur");
	presenceOP.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(presenceOP);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=presenceOP;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG31");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG31" );
		hlink.setDataAddress( "TAG31" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData disparitionOP;
	disparitionOP.setAddress( TEXAddress(STATION_CALL_REASON,BIT_INACTIVE_OPERATOR) );
	disparitionOP.setType( DEVIO_DATA_BOOL );
	disparitionOP.sHeaderIO.usIOType = DEVIO_INPUT;
	disparitionOP.sHeaderIO.ulPeriodicity = 0;
	disparitionOP[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Fin Présence Operateur");
	disparitionOP.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(disparitionOP);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=disparitionOP;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG32");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG32" );
		hlink.setDataAddress( "TAG32" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData nackAlarm;
	nackAlarm.setAddress( TEXAddress(STATION_CALL_REASON,BIT_NACK_ALARM) );
	nackAlarm.setType( DEVIO_DATA_BOOL );
	nackAlarm.sHeaderIO.usIOType = DEVIO_INPUT;
	nackAlarm.sHeaderIO.ulPeriodicity = 0;
	nackAlarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Alarme non acquittée");
	nackAlarm.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(nackAlarm);

	DevIO::kit::DiscoveredData postAlarm;
	postAlarm.setAddress( TEXAddress(STATION_CALL_REASON,BIT_POST_ALARM) );
	postAlarm.setType( DEVIO_DATA_BOOL );
	postAlarm.sHeaderIO.usIOType = DEVIO_INPUT;
	postAlarm.sHeaderIO.ulPeriodicity = 0;
	postAlarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Appel Postérieures Alarme Pression");
	postAlarm.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(postAlarm);

	DevIO::kit::DiscoveredData specSMS;
	specSMS.setAddress( TEXAddress(STATION_CALL_REASON,BIT_SMS) );
	specSMS.setType( DEVIO_DATA_BOOL );
	specSMS.sHeaderIO.usIOType = DEVIO_INPUT;
	specSMS.sHeaderIO.ulPeriodicity = 0;
	specSMS[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Appel SMS");
	specSMS.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(specSMS);

//DEFAUT

	DevIO::kit::DiscoveredData mainPowerOff;
	mainPowerOff.setAddress( TEXAddress(STATION_DEFAULT,BIT_MAIN_POWER_OFF) );
	mainPowerOff.setType( DEVIO_DATA_BOOL );
	mainPowerOff.sHeaderIO.usIOType = DEVIO_INPUT;
	mainPowerOff.sHeaderIO.ulPeriodicity = 0;
	mainPowerOff[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Coupure Alimentation Secteur");
	mainPowerOff.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(mainPowerOff);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=mainPowerOff;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG21");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG21" );
		hlink.setDataAddress( "TAG21" );
		m_LinkJournal.push_back(hlink);
	}
	

	DevIO::kit::DiscoveredData internalFailure;
	internalFailure.setAddress( TEXAddress(STATION_DEFAULT,BIT_INTERNAL_FAILURE) );
	internalFailure.setType( DEVIO_DATA_BOOL );
	internalFailure.sHeaderIO.usIOType = DEVIO_INPUT;
	internalFailure.sHeaderIO.ulPeriodicity = 0;
	internalFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Défaut Hardware");
	internalFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(internalFailure);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=internalFailure;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG22");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG22" );
		hlink.setDataAddress( "TAG22" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData upStreamPressureFailure;
	upStreamPressureFailure.setAddress( TEXAddress(STATION_DEFAULT,BIT_DEFAULT_PRESSURE_SENSOR_UPSTREAM) );
	upStreamPressureFailure.setType( DEVIO_DATA_BOOL );
	upStreamPressureFailure.sHeaderIO.usIOType = DEVIO_INPUT;
	upStreamPressureFailure.sHeaderIO.ulPeriodicity = 0;
	upStreamPressureFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Défaut Capteur Pression Amont");
	upStreamPressureFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(upStreamPressureFailure);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=upStreamPressureFailure;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG23");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG23" );
		hlink.setDataAddress( "TAG23" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData downStreamPressureFailure;
	downStreamPressureFailure.setAddress( TEXAddress(STATION_DEFAULT,BIT_DEFAULT_PRESSURE_SENSOR_DOWNSTREAM) );
	downStreamPressureFailure.setType( DEVIO_DATA_BOOL );
	downStreamPressureFailure.sHeaderIO.usIOType = DEVIO_INPUT;
	downStreamPressureFailure.sHeaderIO.ulPeriodicity = 0;
	downStreamPressureFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Défaut Capteur Pression Aval");
	downStreamPressureFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(downStreamPressureFailure);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=downStreamPressureFailure;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG24");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG24" );
		hlink.setDataAddress( "TAG24" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData nominalDriverFailure;
	nominalDriverFailure.setAddress( TEXAddress(STATION_DEFAULT,BIT_FAILURE_NOMINAL_DRIVER) );
	nominalDriverFailure.setType( DEVIO_DATA_BOOL );
	nominalDriverFailure.sHeaderIO.usIOType = DEVIO_INPUT;
	nominalDriverFailure.sHeaderIO.ulPeriodicity = 0;
	nominalDriverFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Défaut Driver Nominal");
	nominalDriverFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(nominalDriverFailure);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=nominalDriverFailure;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG25");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG25" );
		hlink.setDataAddress( "TAG25" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData secureDriverFailure;
	secureDriverFailure.setAddress( TEXAddress(STATION_DEFAULT,BIT_FAILURE_REDONDANCY_DRIVER) );
	secureDriverFailure.setType( DEVIO_DATA_BOOL );
	secureDriverFailure.sHeaderIO.usIOType = DEVIO_INPUT;
	secureDriverFailure.sHeaderIO.ulPeriodicity = 0;
	secureDriverFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Défaut Driver Secours");
	secureDriverFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(secureDriverFailure);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=secureDriverFailure;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG26");
		m_BlocJournal.push_back(InfoHisto);
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG26" );
		hlink.setDataAddress( "TAG26" );
		m_LinkJournal.push_back(hlink);
	}

//INHIBITION DEFAUT

	DevIO::kit::DiscoveredData inhibmainPowerOff;
	inhibmainPowerOff.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_MAIN_POWER_OFF) );
	inhibmainPowerOff.setType( DEVIO_DATA_BOOL );
	inhibmainPowerOff.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibmainPowerOff.sHeaderIO.ulPeriodicity = 0;
	inhibmainPowerOff[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Coupure Alimentation Secteur");
	inhibmainPowerOff.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibmainPowerOff);

	DevIO::kit::DiscoveredData inhibinternalFailure;
	inhibinternalFailure.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_INTERNAL_FAILURE) );
	inhibinternalFailure.setType( DEVIO_DATA_BOOL );
	inhibinternalFailure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibinternalFailure.sHeaderIO.ulPeriodicity = 0;
	inhibinternalFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Défaut Hardware");
	inhibinternalFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibinternalFailure);

	DevIO::kit::DiscoveredData inhibupStreamPressureFailure;
	inhibupStreamPressureFailure.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_DEFAULT_PRESSURE_SENSOR_UPSTREAM) );
	inhibupStreamPressureFailure.setType( DEVIO_DATA_BOOL );
	inhibupStreamPressureFailure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibupStreamPressureFailure.sHeaderIO.ulPeriodicity = 0;
	inhibupStreamPressureFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Défaut Capteur Pression Amont");
	inhibupStreamPressureFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibupStreamPressureFailure);

	DevIO::kit::DiscoveredData inhibdownStreamPressureFailure;
	inhibdownStreamPressureFailure.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_DEFAULT_PRESSURE_SENSOR_DOWNSTREAM) );
	inhibdownStreamPressureFailure.setType( DEVIO_DATA_BOOL );
	inhibdownStreamPressureFailure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibdownStreamPressureFailure.sHeaderIO.ulPeriodicity = 0;
	inhibdownStreamPressureFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Défaut Capteur Pression Aval");
	inhibdownStreamPressureFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibdownStreamPressureFailure);

	DevIO::kit::DiscoveredData inhibnominalDriverFailure;
	inhibnominalDriverFailure.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_FAILURE_NOMINAL_DRIVER) );
	inhibnominalDriverFailure.setType( DEVIO_DATA_BOOL );
	inhibnominalDriverFailure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibnominalDriverFailure.sHeaderIO.ulPeriodicity = 0;
	inhibnominalDriverFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Défaut Driver Nominal");
	inhibnominalDriverFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibnominalDriverFailure);
	
	DevIO::kit::DiscoveredData inhibsecureDriverFailure;
	inhibsecureDriverFailure.setAddress( TEXAddress(STATION_DEFAULT_INHIBITION,BIT_FAILURE_REDONDANCY_DRIVER) );
	inhibsecureDriverFailure.setType( DEVIO_DATA_BOOL );
	inhibsecureDriverFailure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	inhibsecureDriverFailure.sHeaderIO.ulPeriodicity = 0;
	inhibsecureDriverFailure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Défaut Driver Secours");
	inhibsecureDriverFailure.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(inhibsecureDriverFailure);
	

//ALARMES

	DevIO::kit::DiscoveredData upStreamPressureAlarmHight;
	upStreamPressureAlarmHight.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_HIGHT_UPSTREAM_PRESSURE) );
	upStreamPressureAlarmHight.setType( DEVIO_DATA_BOOL );
	upStreamPressureAlarmHight.sHeaderIO.usIOType = DEVIO_INPUT;
	upStreamPressureAlarmHight.sHeaderIO.ulPeriodicity = 0;
	upStreamPressureAlarmHight[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Pression Amont");
	upStreamPressureAlarmHight.setInfoFlags(DEVIO_FLAG_AL_MAX);
	m_stationDatas.push_back(upStreamPressureAlarmHight);
//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=upStreamPressureAlarmHight;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MAX);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG1");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MAX);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG1" );
		hlink.setDataAddress( "TAG1" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData upStreamPressureAlarmLow;
	upStreamPressureAlarmLow.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_LOW_UPSTREAM_PRESSURE) );
	upStreamPressureAlarmLow.setType( DEVIO_DATA_BOOL );
	upStreamPressureAlarmLow.sHeaderIO.usIOType = DEVIO_INPUT;
	upStreamPressureAlarmLow.sHeaderIO.ulPeriodicity = 0;
	upStreamPressureAlarmLow[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Pression Amont");
	upStreamPressureAlarmLow.setInfoFlags(DEVIO_FLAG_AL_MIN);
	m_stationDatas.push_back(upStreamPressureAlarmLow);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=upStreamPressureAlarmLow;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MIN);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG2");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MIN);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG2" );
		hlink.setDataAddress( "TAG2" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData downStreamPressureAlarmHight;
	downStreamPressureAlarmHight.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_HIGHT_DOWNSTREAM_PRESSURE) );
	downStreamPressureAlarmHight.setType( DEVIO_DATA_BOOL );
	downStreamPressureAlarmHight.sHeaderIO.usIOType = DEVIO_INPUT;
	downStreamPressureAlarmHight.sHeaderIO.ulPeriodicity = 0;
	downStreamPressureAlarmHight[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Pression Aval");
	downStreamPressureAlarmHight.setInfoFlags(DEVIO_FLAG_AL_MAX);
	m_stationDatas.push_back(downStreamPressureAlarmHight);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=downStreamPressureAlarmHight;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MAX);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG3");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MAX);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG3" );
		hlink.setDataAddress( "TAG3" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData downStreamPressureAlarmLow;
	downStreamPressureAlarmLow.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_LOW_DOWNSTREAM_PRESSURE) );
	downStreamPressureAlarmLow.setType( DEVIO_DATA_BOOL );
	downStreamPressureAlarmLow.sHeaderIO.usIOType = DEVIO_INPUT;
	downStreamPressureAlarmLow.sHeaderIO.ulPeriodicity = 0;
	downStreamPressureAlarmLow[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Pression Aval");
	downStreamPressureAlarmLow.setInfoFlags(DEVIO_FLAG_AL_MIN);
	m_stationDatas.push_back(downStreamPressureAlarmLow);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=downStreamPressureAlarmLow;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MIN);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG4");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MIN);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG4" );
		hlink.setDataAddress( "TAG4" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di1Alarm;
	di1Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_1) );
	di1Alarm.setType( DEVIO_DATA_BOOL );
	di1Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di1Alarm.sHeaderIO.ulPeriodicity = 0;
	di1Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 1");
	di1Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di1Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di1Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG11");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG11" );
		hlink.setDataAddress( "TAG11" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di2Alarm;
	di2Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_2) );
	di2Alarm.setType( DEVIO_DATA_BOOL );
	di2Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di2Alarm.sHeaderIO.ulPeriodicity = 0;
	di2Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 2");
	di2Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di2Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di2Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG12");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG12" );
		hlink.setDataAddress( "TAG12" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di3Alarm;
	di3Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_3) );
	di3Alarm.setType( DEVIO_DATA_BOOL );
	di3Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di3Alarm.sHeaderIO.ulPeriodicity = 0;
	di3Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 3");
	di3Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di3Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di3Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG13");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG13" );
		hlink.setDataAddress( "TAG13" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di4Alarm;
	di4Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_4) );
	di4Alarm.setType( DEVIO_DATA_BOOL );
	di4Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di4Alarm.sHeaderIO.ulPeriodicity = 0;
	di4Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 4");
	di4Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di4Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di4Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG14");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG14" );
		hlink.setDataAddress( "TAG14" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di5Alarm;
	di5Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_5) );
	di5Alarm.setType( DEVIO_DATA_BOOL );
	di5Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di5Alarm.sHeaderIO.ulPeriodicity = 0;
	di5Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 5");
	di5Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di5Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di5Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG15");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG15" );
		hlink.setDataAddress( "TAG15" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di6Alarm;
	di6Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_6) );
	di6Alarm.setType( DEVIO_DATA_BOOL );
	di6Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di6Alarm.sHeaderIO.ulPeriodicity = 0;
	di6Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 6");
	di6Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di6Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di6Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG16");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG16" );
		hlink.setDataAddress( "TAG16" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di7Alarm;
	di7Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_7) );
	di7Alarm.setType( DEVIO_DATA_BOOL );
	di7Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di7Alarm.sHeaderIO.ulPeriodicity = 0;
	di7Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 7");
	di7Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di7Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di7Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG17");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG17" );
		hlink.setDataAddress( "TAG17" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData di8Alarm;
	di8Alarm.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_DI_8) );
	di8Alarm.setType( DEVIO_DATA_BOOL );
	di8Alarm.sHeaderIO.usIOType = DEVIO_INPUT;
	di8Alarm.sHeaderIO.ulPeriodicity = 0;
	di8Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 8");
	di8Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(di8Alarm);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=di8Alarm;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG18");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG18" );
		hlink.setDataAddress( "TAG18" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData operatorTimeout;
	operatorTimeout.setAddress( TEXAddress(STATION_ALARMS,BIT_ALARM_TIMEOUT_OPERATOR) );
	operatorTimeout.setType( DEVIO_DATA_BOOL );
	operatorTimeout.sHeaderIO.usIOType = DEVIO_INPUT;
	operatorTimeout.sHeaderIO.ulPeriodicity = 0;
	operatorTimeout[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Timeout Opérateur");
	operatorTimeout.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(operatorTimeout);

	

//INHIBITION ALARMES

	DevIO::kit::DiscoveredData InHibupStreamPressureAlarmHight;
	InHibupStreamPressureAlarmHight.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_HIGHT_UPSTREAM_PRESSURE) );
	InHibupStreamPressureAlarmHight.setType( DEVIO_DATA_BOOL );
	InHibupStreamPressureAlarmHight.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibupStreamPressureAlarmHight.sHeaderIO.ulPeriodicity = 0;
	InHibupStreamPressureAlarmHight[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Pression Amont");
	InHibupStreamPressureAlarmHight.setInfoFlags(DEVIO_FLAG_AL_MAX);
	m_stationDatas.push_back(InHibupStreamPressureAlarmHight);

	DevIO::kit::DiscoveredData InHibupStreamPressureAlarmLow;
	InHibupStreamPressureAlarmLow.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_LOW_UPSTREAM_PRESSURE) );
	InHibupStreamPressureAlarmLow.setType( DEVIO_DATA_BOOL );
	InHibupStreamPressureAlarmLow.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibupStreamPressureAlarmLow.sHeaderIO.ulPeriodicity = 0;
	InHibupStreamPressureAlarmLow[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Pression Amont");
	InHibupStreamPressureAlarmLow.setInfoFlags(DEVIO_FLAG_AL_MIN);
	m_stationDatas.push_back(InHibupStreamPressureAlarmLow);

	DevIO::kit::DiscoveredData InHibdownStreamPressureAlarmHight;
	InHibdownStreamPressureAlarmHight.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_HIGHT_DOWNSTREAM_PRESSURE) );
	InHibdownStreamPressureAlarmHight.setType( DEVIO_DATA_BOOL );
	InHibdownStreamPressureAlarmHight.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdownStreamPressureAlarmHight.sHeaderIO.ulPeriodicity = 0;
	InHibdownStreamPressureAlarmHight[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Pression Aval");
	InHibdownStreamPressureAlarmHight.setInfoFlags(DEVIO_FLAG_AL_MAX);
	m_stationDatas.push_back(InHibdownStreamPressureAlarmHight);

	DevIO::kit::DiscoveredData InHibdownStreamPressureAlarmLow;
	InHibdownStreamPressureAlarmLow.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_LOW_DOWNSTREAM_PRESSURE) );
	InHibdownStreamPressureAlarmLow.setType( DEVIO_DATA_BOOL );
	InHibdownStreamPressureAlarmLow.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdownStreamPressureAlarmLow.sHeaderIO.ulPeriodicity = 0;
	InHibdownStreamPressureAlarmLow[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Pression Aval");
	InHibdownStreamPressureAlarmLow.setInfoFlags(DEVIO_FLAG_AL_MIN);
	m_stationDatas.push_back(InHibdownStreamPressureAlarmLow);

	DevIO::kit::DiscoveredData InHibdi1Alarm;
	InHibdi1Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_1) );
	InHibdi1Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi1Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi1Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi1Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 1");
	InHibdi1Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi1Alarm);

	DevIO::kit::DiscoveredData InHibdi2Alarm;
	InHibdi2Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_2) );
	InHibdi2Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi2Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi2Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi2Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 2");
	InHibdi2Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi2Alarm);

	DevIO::kit::DiscoveredData InHibdi3Alarm;
	InHibdi3Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_3) );
	InHibdi3Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi3Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi3Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi3Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 3");
	InHibdi3Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi3Alarm);

	DevIO::kit::DiscoveredData InHibdi4Alarm;
	InHibdi4Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_4) );
	InHibdi4Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi4Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi4Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi4Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 4");
	InHibdi4Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi4Alarm);

	DevIO::kit::DiscoveredData InHibdi5Alarm;
	InHibdi5Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_5) );
	InHibdi5Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi5Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi5Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi5Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 5");
	InHibdi5Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi5Alarm);

	DevIO::kit::DiscoveredData InHibdi6Alarm;
	InHibdi6Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_6) );
	InHibdi6Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi6Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi6Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi6Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 6");
	InHibdi6Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi6Alarm);

	DevIO::kit::DiscoveredData InHibdi7Alarm;
	InHibdi7Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_7) );
	InHibdi7Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi7Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi7Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi7Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 7");
	InHibdi7Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi7Alarm);

	DevIO::kit::DiscoveredData InHibdi8Alarm;
	InHibdi8Alarm.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_DI_8) );
	InHibdi8Alarm.setType( DEVIO_DATA_BOOL );
	InHibdi8Alarm.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InHibdi8Alarm.sHeaderIO.ulPeriodicity = 0;
	InHibdi8Alarm[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Digital Input 8");
	InHibdi8Alarm.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHibdi8Alarm);

	DevIO::kit::DiscoveredData InHiboperatorTimeout;
	InHiboperatorTimeout.setAddress( TEXAddress(STATION_ALARMS_INHIBITION,BIT_ALARM_TIMEOUT_OPERATOR) );
	InHiboperatorTimeout.setType( DEVIO_DATA_BOOL );
	InHiboperatorTimeout.sHeaderIO.usIOType = DEVIO_INPUT;
	InHiboperatorTimeout.sHeaderIO.ulPeriodicity = 0;
	InHiboperatorTimeout[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Inhibition Timeout Opérateur");
	InHiboperatorTimeout.setInfoFlags(DEVIO_FLAG_ALARM);
	m_stationDatas.push_back(InHiboperatorTimeout);


	//	
	DevIO::kit::DiscoveredData nbAttempt;
	nbAttempt.setAddress( TEXAddress(STATION_NUMBER_OF_ATTEMPTS_ALARMS) );
	nbAttempt.setType( DEVIO_DATA_USHORT );
	nbAttempt.sHeaderIO.usIOType = DEVIO_INPUT;
	nbAttempt.sHeaderIO.ulPeriodicity = 0;
	nbAttempt[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Nombre Réessai");
	nbAttempt.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(nbAttempt);

	DevIO::kit::DiscoveredData interretry;
	interretry.setAddress( TEXAddress(STATION_RETRY_DELAY) );
	interretry.setType( DEVIO_DATA_USHORT );
	interretry.sHeaderIO.usIOType = DEVIO_INPUT;
	interretry.sHeaderIO.ulPeriodicity = 0;
	interretry[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Délai Réessai");
	interretry.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(interretry);

	DevIO::kit::DiscoveredData delayOperator;
	delayOperator.setAddress( TEXAddress(STATION_OPERATOR_DELAY) );
	delayOperator.setType( DEVIO_DATA_USHORT );
	delayOperator.sHeaderIO.usIOType = DEVIO_INPUT;
	delayOperator.sHeaderIO.ulPeriodicity = 0;
	delayOperator[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Délai Opérateur");
	delayOperator.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(delayOperator);
	//JOURNAL
	{
		DevIO::kit::DiscoveredData InfoHisto=delayOperator;
		InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		InfoHisto.eraseAddress();
		InfoHisto.setAddress("TAG50");
		m_BlocJournal.push_back(InfoHisto);
//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG50" );
		hlink.setDataAddress( "TAG50" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData idLocalCnx;
	idLocalCnx.setAddress( TEXAddress(STATION_LOCAL_ID_CONNECTION) );
	idLocalCnx.setType( DEVIO_DATA_ARRAY );
	idLocalCnx.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	idLocalCnx.sElectricalValue.sBuffer.usLengthMax = STRING15;
	idLocalCnx.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	idLocalCnx.sHeaderIO.ulPeriodicity = 0;
	idLocalCnx[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Identifiant Connexion Locale");
	idLocalCnx.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(idLocalCnx);

	DevIO::kit::DiscoveredData pwd;
	pwd.setAddress( TEXAddress(STATION_LOCAL_PWD_CONNECTION) );
	pwd.setType( DEVIO_DATA_ARRAY );
	pwd.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	pwd.sElectricalValue.sBuffer.usLengthMax = STRING15;
	pwd.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	pwd.sHeaderIO.ulPeriodicity = 0;
	pwd[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Mot de Passe Connexion Locale");
	pwd.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(pwd);

	DevIO::kit::DiscoveredData autonomie;
	autonomie.setAddress( TEXAddress(STATION_ELECTRIC_AUTONOMY) );
	autonomie.setType( DEVIO_DATA_USHORT );
	autonomie.sHeaderIO.usIOType = DEVIO_INPUT;
	autonomie.sHeaderIO.ulPeriodicity = 0;
	autonomie[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Autonomie");
	autonomie.setInfoFlags(DEVIO_NO_FLAG);
	m_stationDatas.push_back(autonomie);

}

void ActionDiscovery::InsertCommunicationDatas()
{
	DevIO::kit::DiscoveredData InfoCom1;
	InfoCom1.setAddress( TEXAddress(COMMUNICATION_NOMINAL_IP_ADRESS_OR_TEL) );
	InfoCom1.setType( DEVIO_DATA_ARRAY );
	InfoCom1.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom1.sElectricalValue.sBuffer.usLengthMax = STRING61;
	InfoCom1.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom1.sHeaderIO.ulPeriodicity = 0;
	InfoCom1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Adresse Communication Nominal");
	InfoCom1.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom1);	

	DevIO::kit::DiscoveredData InfoCom2;
	InfoCom2.setAddress( TEXAddress(COMMUNICATION_NOMINAL_IP_PORT) );
	InfoCom2.setType( DEVIO_DATA_USHORT );
	InfoCom2.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom2.sHeaderIO.ulPeriodicity = 0;
	InfoCom2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Port Communication Nominal");
	InfoCom2.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom2);
	
	DevIO::kit::DiscoveredData InfoCom22;
	InfoCom22.setAddress( TEXAddress(COMMUNICATION_NOMINAL_NB_RETRY) );
	InfoCom22.setType( DEVIO_DATA_USHORT );
	InfoCom22.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom22.sHeaderIO.ulPeriodicity = 0;
	InfoCom22[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Nombre Réessai Nominal");
	InfoCom22.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom22);

	DevIO::kit::DiscoveredData InfoCom23;
	InfoCom23.setAddress( TEXAddress(COMMUNICATION_NOMINAL_DELAY) );
	InfoCom23.setType( DEVIO_DATA_USHORT );
	InfoCom23.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom23.sHeaderIO.ulPeriodicity = 0;
	InfoCom23[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Délai Réessai Nominal");
	InfoCom23.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom23);

	DevIO::kit::DiscoveredData InfoCom3;
	InfoCom3.setAddress( TEXAddress(COMMUNICATION_REDONDANCY_IP_ADRESS_OR_TEL) );
	InfoCom3.setType( DEVIO_DATA_ARRAY );
	InfoCom3.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom3.sElectricalValue.sBuffer.usLengthMax = STRING61;
	InfoCom3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom3.sHeaderIO.ulPeriodicity = 0;
	InfoCom3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Adresse Communication Secours");
	InfoCom3.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom3);	

	DevIO::kit::DiscoveredData InfoCom4;
	InfoCom4.setAddress( TEXAddress(COMMUNICATION_REDONDANCY_IP_PORT) );
	InfoCom4.setType( DEVIO_DATA_USHORT );
	InfoCom4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom4.sHeaderIO.ulPeriodicity = 0;
	InfoCom4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Port Communication Secours");
	InfoCom4.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom4);
	
	DevIO::kit::DiscoveredData InfoCom42;
	InfoCom42.setAddress( TEXAddress(COMMUNICATION_REDONDANCY_NB_RETRY) );
	InfoCom42.setType( DEVIO_DATA_USHORT );
	InfoCom42.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom42.sHeaderIO.ulPeriodicity = 0;
	InfoCom42[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Nombre Réessai Secours");
	InfoCom42.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom42);

	DevIO::kit::DiscoveredData InfoCom43;
	InfoCom43.setAddress( TEXAddress(COMMUNICATION_REDONDANCY_DELAY) );
	InfoCom43.setType( DEVIO_DATA_USHORT );
	InfoCom43.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom43.sHeaderIO.ulPeriodicity = 0;
	InfoCom43[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Délai Réessai Secours");
	InfoCom43.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom43);

	DevIO::kit::DiscoveredData InfoCom5;
	InfoCom5.setAddress( TEXAddress(COMMUNICATION_PIN_CODE) );
	InfoCom5.setType( DEVIO_DATA_ARRAY );
	InfoCom5.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom5.sElectricalValue.sBuffer.usLengthMax = STRING15;
	InfoCom5.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoCom5.sHeaderIO.ulPeriodicity = 0;
	InfoCom5[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Code PIN");
	InfoCom5.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom5);
	
	DevIO::kit::DiscoveredData InfoCom6;
	InfoCom6.setAddress( TEXAddress(COMMUNICATION_APN_2G_3G) );
	InfoCom6.setType( DEVIO_DATA_ARRAY );
	InfoCom6.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom6.sElectricalValue.sBuffer.usLengthMax = STRING31;
	InfoCom6.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoCom6.sHeaderIO.ulPeriodicity = 0;
	InfoCom6[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("APN 2G/3G");
	InfoCom6.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom6);

	DevIO::kit::DiscoveredData InfoCom7;
	InfoCom7.setAddress( TEXAddress(COMMUNICATION_USER_2G_3G) );
	InfoCom7.setType( DEVIO_DATA_ARRAY );
	InfoCom7.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom7.sElectricalValue.sBuffer.usLengthMax = STRING15;
	InfoCom7.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoCom7.sHeaderIO.ulPeriodicity = 0;
	InfoCom7[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("USER 2G/3G");
	InfoCom7.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom7);

	DevIO::kit::DiscoveredData InfoCom8;
	InfoCom8.setAddress( TEXAddress(COMMUNICATION_PWD_2G_3G) );
	InfoCom8.setType( DEVIO_DATA_ARRAY );
	InfoCom8.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom8.sElectricalValue.sBuffer.usLengthMax = STRING15;
	InfoCom8.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoCom8.sHeaderIO.ulPeriodicity = 0;
	InfoCom8[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("PW 2G/3G");
	InfoCom8.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom8);

	DevIO::kit::DiscoveredData InfoCom9;
	InfoCom9.setAddress( TEXAddress(COMMUNICATION_SMSC) );
	InfoCom9.setType( DEVIO_DATA_ARRAY );
	InfoCom9.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom9.sElectricalValue.sBuffer.usLengthMax = STRING15;
	InfoCom9.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom9.sHeaderIO.ulPeriodicity = 0;
	InfoCom9[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Numéro TEL SMS");
	InfoCom9.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom9);

	DevIO::kit::DiscoveredData InfoCom10;
	InfoCom10.setAddress( TEXAddress(COMMUNICATION_ONE_CALL_TEL) );
	InfoCom10.setType( DEVIO_DATA_ARRAY );
	InfoCom10.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	InfoCom10.sElectricalValue.sBuffer.usLengthMax = STRING15;
	InfoCom10.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom10.sHeaderIO.ulPeriodicity = 0;
	InfoCom10[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Numéro TEL Astreinte");
	InfoCom10.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom10);

	DevIO::kit::DiscoveredData InfoCom11;
	InfoCom11.setAddress( TEXAddress(UNLOCK_3G_COMMUNICATION) );
	InfoCom11.setType( DEVIO_DATA_USHORT );
	InfoCom11.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom11.sHeaderIO.ulPeriodicity = 0;
	InfoCom11[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Autorisation 3G");
	InfoCom11.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom11);
	
	DevIO::kit::DiscoveredData InfoCom12;
	InfoCom11.setAddress( TEXAddress(COMMUNICATION_MTU_SIZE_MAX) );
	InfoCom11.setType( DEVIO_DATA_USHORT );
	InfoCom11.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoCom11.sHeaderIO.ulPeriodicity = 0;
	InfoCom11[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Taille Max MTU IP");
	InfoCom11.setInfoFlags(DEVIO_NO_FLAG);
	m_communicationDatas.push_back(InfoCom11);
}

void ActionDiscovery::InsertPressureControlDatas()
{
	DevIO::kit::DiscoveredData InfoPressure1;
	InfoPressure1.setAddress( TEXAddress(PRESSURE_ACQUISITION_PERIOD) );
	InfoPressure1.setType( DEVIO_DATA_USHORT );
	InfoPressure1.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure1.sHeaderIO.ulPeriodicity = 0;
	InfoPressure1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Période Acquisition Pression");
	InfoPressure1.setInfoFlags(DEVIO_NO_FLAG);
	m_pressureControlDatas.push_back(InfoPressure1);

	DevIO::kit::DiscoveredData InfoPressure2;
	InfoPressure2.setAddress( TEXAddress(PRESSURE_RECORD_PERIOD) );
	InfoPressure2.setType( DEVIO_DATA_USHORT );
	InfoPressure2.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure2.sHeaderIO.ulPeriodicity = 0;
	InfoPressure2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Période Enregistrement Pression");
	InfoPressure2.setInfoFlags(DEVIO_NO_FLAG);
	m_pressureControlDatas.push_back(InfoPressure2);

	DevIO::kit::DiscoveredData InfoPressure3;
	InfoPressure3.setAddress( TEXAddress(PRESSURE_STATISTICS_PERIOD) );
	InfoPressure3.setType( DEVIO_DATA_USHORT );
	InfoPressure3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure3.sHeaderIO.ulPeriodicity = 0;
	InfoPressure3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Période Enregistrement Stat Pression");
	InfoPressure3.setInfoFlags(DEVIO_NO_FLAG);
	m_pressureControlDatas.push_back(InfoPressure3);

	DevIO::kit::DiscoveredData InfoPressure4;
	InfoPressure4.setAddress( TEXAddress(PRESSURE_NB_RECORD_PREVIOUS_ALARM) );
	InfoPressure4.setType( DEVIO_DATA_USHORT );
	InfoPressure4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure4.sHeaderIO.ulPeriodicity = 0;
	InfoPressure4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Taille Histo Pression/pré-Alarme");
	InfoPressure4.setInfoFlags(DEVIO_NO_FLAG);
	m_pressureControlDatas.push_back(InfoPressure4);

	DevIO::kit::DiscoveredData InfoPressure5;
	InfoPressure5.setAddress( TEXAddress(PRESSURE_NB_RECORD_POSTERIOR_ALARM) );
	InfoPressure5.setType( DEVIO_DATA_USHORT );
	InfoPressure5.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure5.sHeaderIO.ulPeriodicity = 0;
	InfoPressure5[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Taille Histo Pression/post-Alarme");
	InfoPressure5.setInfoFlags(DEVIO_NO_FLAG);
	m_pressureControlDatas.push_back(InfoPressure5);

}

void ActionDiscovery::InsertPressureData(int address)
{
	std::string prefix;
	std::list<DevIO::kit::DiscoveredData> *pDatas;
	if(address == UPSTREAM_PRESSURE)
	{
		prefix = std::string("Pression Amont");
		pDatas = &m_upstreamPressureDatas;
	}
	else if(address == DOWNSTREAM_PRESSURE)
	{
		prefix = std::string("Pression Aval");
		pDatas = &m_downstreamPressureDatas;
	}
	else
	{
		return;
	}



	DevIO::kit::DiscoveredData InfoPressure1;
	InfoPressure1.setAddress( TEXAddress(address+OFFSET_PRESSURE_SENSOR_TYPE) );
	InfoPressure1.setType( DEVIO_DATA_USHORT );
	InfoPressure1.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure1.sHeaderIO.ulPeriodicity = 0;
	InfoPressure1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Type Capteur");
	InfoPressure1.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure1);

	DevIO::kit::DiscoveredData InfoPressure2;
	InfoPressure2.setAddress( TEXAddress(address+OFFSET_PRESSURE_WAY_OF_MEASURE) );
	InfoPressure2.setType( DEVIO_DATA_USHORT );
	InfoPressure2.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure2.sHeaderIO.ulPeriodicity = 0;
	InfoPressure2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Voie de Mesure");
	InfoPressure2.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure2);

	DevIO::kit::DiscoveredData InfoPressure3;
	InfoPressure3.setAddress( TEXAddress(address+OFFSET_PRESSURE_TEMPO_ALARM_HIGH_THRESHOLD) );
	InfoPressure3.setType( DEVIO_DATA_USHORT );
	InfoPressure3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure3.sHeaderIO.ulPeriodicity = 0;
	InfoPressure3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Tempo Alarme Seuil Haut");
	InfoPressure3.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure3);

	DevIO::kit::DiscoveredData InfoPressure4;
	InfoPressure4.setAddress( TEXAddress(address+OFFSET_PRESSURE_VALUE_ALARM_HIGH_THRESHOLD) );
	InfoPressure4.setType( DEVIO_DATA_USHORT );
	InfoPressure4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure4.sHeaderIO.ulPeriodicity = 0;
	InfoPressure4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Seuil Haut");
	InfoPressure4.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure4);

	DevIO::kit::DiscoveredData InfoPressure5;
	InfoPressure5.setAddress( TEXAddress(address+OFFSET_PRESSURE_TEMPO_ALARM_DOWN_THRESHOLD) );
	InfoPressure5.setType( DEVIO_DATA_USHORT );
	InfoPressure5.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure5.sHeaderIO.ulPeriodicity = 0;
	InfoPressure5[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Tempo Alarme Seuil Bas");
	InfoPressure5.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure5);

	DevIO::kit::DiscoveredData InfoPressure6;
	InfoPressure6.setAddress( TEXAddress(address+OFFSET_PRESSURE_VALUE_ALARM_DOWN_THRESHOLD) );
	InfoPressure6.setType( DEVIO_DATA_USHORT );
	InfoPressure6.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure6.sHeaderIO.ulPeriodicity = 0;
	InfoPressure6[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Seuil Bas");
	InfoPressure6.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure6);

	/*DevIO::kit::DiscoveredData InfoPressure7;
	InfoPressure7.setAddress( TEXAddress(address+OFFSET_PRESSURE_NUMBER_RECORDS) );
	InfoPressure7.setType( DEVIO_DATA_USHORT );
	InfoPressure7.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure7.sHeaderIO.ulPeriodicity = 0;
	InfoPressure7[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" NB Histo Mesure");
	InfoPressure7.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure7);

	DevIO::kit::DiscoveredData InfoPressure8;
	InfoPressure8.setAddress( TEXAddress(address+OFFSET_PRESSURE_NUMBER_STATISTIC_RECORDS) );
	InfoPressure8.setType( DEVIO_DATA_USHORT );
	InfoPressure8.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure8.sHeaderIO.ulPeriodicity = 0;
	InfoPressure8[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" NB Histo Statistiques");
	InfoPressure8.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure8);*/

	DevIO::kit::DiscoveredData InfoPressure9;
	InfoPressure9.setAddress( TEXAddress(address+OFFSET_PRESSURE_HYSTERESYS_COEFFICIENT) );
	InfoPressure9.setType( DEVIO_DATA_USHORT );
	InfoPressure9.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPressure9.sHeaderIO.ulPeriodicity = 0;
	InfoPressure9[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Coeff Hysteresis");
	InfoPressure9.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure9);


	DevIO::kit::DiscoveredData InfoPressure10;
	InfoPressure10.setAddress( TEXAddress(address+OFFSET_PRESSURE_VALUE) );
	InfoPressure10.setType( DEVIO_DATA_USHORT );
	InfoPressure10.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure10.sHeaderIO.ulPeriodicity = 0;
	InfoPressure10[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix;
	InfoPressure10.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure10);

//HISTO
	DevIO::kit::DiscoveredData InfoPressureHisto=InfoPressure10;
	InfoPressureHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriquePressures.push_back(InfoPressureHisto);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkM; 
	hlinkM.setBlocAddress( ADDRESS_BLOC_HISTO_PRESSURE );
	hlinkM.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoPressureHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkM.setDataLinkAddress( TEXAddress(address+OFFSET_PRESSURE_VALUE) );
	hlinkM.setDataAddress( TEXAddress(address+OFFSET_PRESSURE_VALUE) );
	m_LinkhistoriquePressures.push_back(hlinkM);


	DevIO::kit::DiscoveredData InfoPressure11;
	InfoPressure11.setAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MIN) );
	InfoPressure11.setType( DEVIO_DATA_USHORT );
	InfoPressure11.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure11.sHeaderIO.ulPeriodicity = 0;
	InfoPressure11[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Min"); ;
	InfoPressure11.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure11);

//HISTO
	DevIO::kit::DiscoveredData InfoPressureHistoMin=InfoPressure11;
	InfoPressureHistoMin.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueStaticPressures.push_back(InfoPressureHistoMin);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkMin; 
	hlinkMin.setBlocAddress( ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE );
	hlinkMin.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkMin[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoPressureHistoMin[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkMin.setDataLinkAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MIN) );
	hlinkMin.setDataAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MIN) );
	m_LinkhistoriqueStaticPressures.push_back(hlinkMin);

	DevIO::kit::DiscoveredData InfoPressure12;
	InfoPressure12.setAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MAX) );
	InfoPressure12.setType( DEVIO_DATA_USHORT );
	InfoPressure12.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure12.sHeaderIO.ulPeriodicity = 0;
	InfoPressure12[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Max"); ;
	InfoPressure12.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure12);

//HISTO
	DevIO::kit::DiscoveredData InfoPressureHistoMax=InfoPressure12;
	InfoPressureHistoMax.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueStaticPressures.push_back(InfoPressureHistoMax);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkMax; 
	hlinkMax.setBlocAddress( ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE );
	hlinkMax.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkMax[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoPressureHistoMax[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkMax.setDataLinkAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MAX) );
	hlinkMax.setDataAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MAX) );
	m_LinkhistoriqueStaticPressures.push_back(hlinkMax);

	DevIO::kit::DiscoveredData InfoPressure13;
	InfoPressure13.setAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MEAN) );
	InfoPressure13.setType( DEVIO_DATA_USHORT );
	InfoPressure13.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoPressure13.sHeaderIO.ulPeriodicity = 0;
	InfoPressure13[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Moyenne"); ;
	InfoPressure13.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(InfoPressure13);

//HISTO
	DevIO::kit::DiscoveredData InfoPressureHistoMean=InfoPressure13;
	InfoPressureHistoMean.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueStaticPressures.push_back(InfoPressureHistoMean);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkMean; 
	hlinkMean.setBlocAddress( ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE );
	hlinkMean.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkMean[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoPressureHistoMean[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkMean.setDataLinkAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MEAN) );
	hlinkMean.setDataAddress( TEXAddress(address+OFFSET_PRESSURE_STATISTIC_MEAN) );
	m_LinkhistoriqueStaticPressures.push_back(hlinkMean);

}

void ActionDiscovery::InsertDigitalInputDatas()
{
	DevIO::kit::DiscoveredData InfoPeriodAck;
	InfoPeriodAck.setAddress( TEXAddress(DIGITAL_INPUT_ACQUISITION_PERIOD) );
	InfoPeriodAck.setType( DEVIO_DATA_USHORT );
	InfoPeriodAck.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	InfoPeriodAck.sHeaderIO.ulPeriodicity = 0;
	InfoPeriodAck[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("acquisition TOR");
	InfoPeriodAck.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoPeriodAck);

	DevIO::kit::DiscoveredData InfoInput1;
	InfoInput1.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_1) );
	InfoInput1.setType( DEVIO_DATA_BOOL );
	InfoInput1.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput1.sHeaderIO.ulPeriodicity = 0;
	InfoInput1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 1");
	InfoInput1.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput1);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput1=InfoInput1;
	InfoHistoInput1.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput1);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput1; 
	hlinkHistoInput1.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput1.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput1[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput1[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput1.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_1) );
	hlinkHistoInput1.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_1) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput1);


	DevIO::kit::DiscoveredData InfoInput2;
	InfoInput2.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_2) );
	InfoInput2.setType( DEVIO_DATA_BOOL );
	InfoInput2.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput2.sHeaderIO.ulPeriodicity = 0;
	InfoInput2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 2");
	InfoInput2.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput2);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput2=InfoInput2;
	InfoHistoInput2.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput2);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput2; 
	hlinkHistoInput2.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput2.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput2[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput2[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput2.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_2) );
	hlinkHistoInput2.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_2) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput2);

	DevIO::kit::DiscoveredData InfoInput3;
	InfoInput3.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_3) );
	InfoInput3.setType( DEVIO_DATA_BOOL );
	InfoInput3.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput3.sHeaderIO.ulPeriodicity = 0;
	InfoInput3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 3");
	InfoInput3.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput3);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput3=InfoInput3;
	InfoHistoInput3.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput3);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput3; 
	hlinkHistoInput3.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput3.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput3[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput3[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput3.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_3) );
	hlinkHistoInput3.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_3) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput3);


	DevIO::kit::DiscoveredData InfoInput4;
	InfoInput4.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_4) );
	InfoInput4.setType( DEVIO_DATA_BOOL );
	InfoInput4.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput4.sHeaderIO.ulPeriodicity = 0;
	InfoInput4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 4");
	InfoInput4.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput4);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput4=InfoInput4;
	InfoHistoInput4.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput4);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput4; 
	hlinkHistoInput4.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput4.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput4[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput4[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput4.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_4) );
	hlinkHistoInput4.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_4) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput4);


	DevIO::kit::DiscoveredData InfoInput5;
	InfoInput5.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_5) );
	InfoInput5.setType( DEVIO_DATA_BOOL );
	InfoInput5.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput5.sHeaderIO.ulPeriodicity = 0;
	InfoInput5[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 5");
	InfoInput5.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput5);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput5=InfoInput5;
	InfoHistoInput5.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput5);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput5; 
	hlinkHistoInput5.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput5.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput5[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput5[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput5.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_5) );
	hlinkHistoInput5.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_5) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput5);


	DevIO::kit::DiscoveredData InfoInput6;
	InfoInput6.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_6) );
	InfoInput6.setType( DEVIO_DATA_BOOL );
	InfoInput6.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput6.sHeaderIO.ulPeriodicity = 0;
	InfoInput6[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 6");
	InfoInput6.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput6);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput6=InfoInput6;
	InfoHistoInput6.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput6);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput6; 
	hlinkHistoInput6.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput6.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput6[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput6[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput6.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_6) );
	hlinkHistoInput6.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_6) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput6);


	DevIO::kit::DiscoveredData InfoInput7;
	InfoInput7.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_7) );
	InfoInput7.setType( DEVIO_DATA_BOOL );
	InfoInput7.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput7.sHeaderIO.ulPeriodicity = 0;
	InfoInput7[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 7");
	InfoInput7.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput7);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput7=InfoInput7;
	InfoHistoInput7.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput7);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput7; 
	hlinkHistoInput7.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput7.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput7[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput7[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput7.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_7) );
	hlinkHistoInput7.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_7) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput7);


	DevIO::kit::DiscoveredData InfoInput8;
	InfoInput8.setAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_8) );
	InfoInput8.setType( DEVIO_DATA_BOOL );
	InfoInput8.sHeaderIO.usIOType = DEVIO_INPUT;
	InfoInput8.sHeaderIO.ulPeriodicity = 0;
	InfoInput8[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Digital Input 8");
	InfoInput8.setInfoFlags(DEVIO_NO_FLAG);
	m_digitalInputDatas.push_back(InfoInput8);
//HISTO
	DevIO::kit::DiscoveredData InfoHistoInput8=InfoInput8;
	InfoHistoInput8.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueTOR.push_back(InfoHistoInput8);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlinkHistoInput8; 
	hlinkHistoInput8.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
	hlinkHistoInput8.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlinkHistoInput8[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHistoInput8[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlinkHistoInput8.setDataLinkAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_8) );
	hlinkHistoInput8.setDataAddress( TEXAddress(DIGITAL_INPUT_VALUE,BIT_DI_8) );
	m_LinkhistoriqueTOR.push_back(hlinkHistoInput8);

}

void ActionDiscovery::InsertDigitalControlDatas(int address)
{
	std::string prefix;
	std::list<DevIO::kit::DiscoveredData> *pDatas;
	if(address == DIGITAL_INPUT1_CONTROL)
	{
		prefix = std::string("Digital Input 1");
		pDatas = &m_digitalInput1ControlDatas;
	}
	else if(address == DIGITAL_INPUT2_CONTROL)
	{
		prefix = std::string("Digital Input 2");
		pDatas = &m_digitalInput2ControlDatas;
	}
	else if(address == DIGITAL_INPUT3_CONTROL)
	{
		prefix = std::string("Digital Input 3");
		pDatas = &m_digitalInput3ControlDatas;
	}
	else if(address == DIGITAL_INPUT4_CONTROL)
	{
		prefix = std::string("Digital Input 4");
		pDatas = &m_digitalInput4ControlDatas;
	}
	else if(address == DIGITAL_INPUT5_CONTROL)
	{
		prefix = std::string("Digital Input 5");
		pDatas = &m_digitalInput5ControlDatas;
	}
	else if(address == DIGITAL_INPUT6_CONTROL)
	{
		prefix = std::string("Digital Input 6");
		pDatas = &m_digitalInput6ControlDatas;
	}
	else if(address == DIGITAL_INPUT7_CONTROL)
	{
		prefix = std::string("Digital Input 7");
		pDatas = &m_digitalInput7ControlDatas;
	}
	else if(address == DIGITAL_INPUT8_CONTROL)
	{
		prefix = std::string("Digital Input 8");
		pDatas = &m_digitalInput8ControlDatas;
	}
	else
	{
		return;
	}

	DevIO::kit::DiscoveredData Info1;
	Info1.setAddress( TEXAddress(address+OFFSET_DIGITAL_INPUT_MANAGMENT,BIT_ACTIVE) );
	Info1.setType( DEVIO_DATA_BOOL );
	Info1.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Info1.sHeaderIO.ulPeriodicity = 0;
	Info1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" voie Active");
	Info1.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(Info1);

	DevIO::kit::DiscoveredData Info2;
	Info2.setAddress( TEXAddress(address+OFFSET_DIGITAL_INPUT_MANAGMENT,BIT_POLARIZE_ENTRY) );
	Info2.setType( DEVIO_DATA_BOOL );
	Info2.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Info2.sHeaderIO.ulPeriodicity = 0;
	Info2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Polarise");
	Info2.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(Info2);

	DevIO::kit::DiscoveredData Info3;
	Info3.setAddress( TEXAddress(address+OFFSET_DIGITAL_INPUT_MANAGMENT,BIT_ALARM_STATE_ACTIVE) );
	Info3.setType( DEVIO_DATA_BOOL );
	Info3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Info3.sHeaderIO.ulPeriodicity = 0;
	Info3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Etat Actif");
	Info3.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(Info3);

	DevIO::kit::DiscoveredData Info4;
	Info4.setAddress( TEXAddress(address+OFFSET_DIGITAL_INPUT_ALARM_TEMPORISTION) );
	Info4.setType( DEVIO_DATA_USHORT );
	Info4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Info4.sHeaderIO.ulPeriodicity = 0;
	Info4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = prefix + std::string(" Tempo Alarme");
	Info4.setInfoFlags(DEVIO_NO_FLAG);
	pDatas->push_back(Info4);	

}

void ActionDiscovery::InsertCountingDatas()
{
	DevIO::kit::DiscoveredData infoCompteur1;
	infoCompteur1.setAddress( TEXAddress(COUNTING_MANAGMENT,BIT_COUNTING_ACTIVE) );
	infoCompteur1.setType( DEVIO_DATA_BOOL );
	infoCompteur1.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur1.sHeaderIO.ulPeriodicity = 0;
	infoCompteur1[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Actif");
	infoCompteur1.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur1);

	DevIO::kit::DiscoveredData infoCompteur2;
	infoCompteur2.setAddress( TEXAddress(COUNTING_ACQUISITION_PERIOD) );
	infoCompteur2.setType( DEVIO_DATA_USHORT );
	infoCompteur2.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur2.sHeaderIO.ulPeriodicity = 0;
	infoCompteur2[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Période Acquisistion");
	infoCompteur2.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur2);

	DevIO::kit::DiscoveredData infoCompteur3;
	infoCompteur3.setAddress( TEXAddress(COUNTING_NB_DOWN_DEGLITCH) );
	infoCompteur3.setType( DEVIO_DATA_USHORT );
	infoCompteur3.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur3.sHeaderIO.ulPeriodicity = 0;
	infoCompteur3[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Filtrage Etat Bas");
	infoCompteur3.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur3);

	DevIO::kit::DiscoveredData infoCompteur4;
	infoCompteur4.setAddress( TEXAddress(COUNTING_NB_UP_DEGLITCH) );
	infoCompteur4.setType( DEVIO_DATA_USHORT );
	infoCompteur4.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur4.sHeaderIO.ulPeriodicity = 0;
	infoCompteur4[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Filtrage Etat Haut");
	infoCompteur4.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur4);

	DevIO::kit::DiscoveredData infoCompteur5;
	infoCompteur5.setAddress( TEXAddress(COUNTING_IMPULSION_DM3) );
	infoCompteur5.setType( DEVIO_DATA_USHORT );
	infoCompteur5.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur5.sHeaderIO.ulPeriodicity = 0;
	infoCompteur5[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Poids de l'Impulsion");
	infoCompteur5.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur5);

	DevIO::kit::DiscoveredData infoCompteur6;
	infoCompteur6.setAddress( TEXAddress(VOLUME_ACQUISITION_PERIOD) );
	infoCompteur6.setType( DEVIO_DATA_USHORT );
	infoCompteur6.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur6.sHeaderIO.ulPeriodicity = 0;
	infoCompteur6[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Période des Volumes");
	infoCompteur6.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur6);

	/*DevIO::kit::DiscoveredData infoCompteur7;
	infoCompteur7.setAddress( TEXAddress(COUNTING_NB_RECORDS) );
	infoCompteur7.setType( DEVIO_DATA_USHORT );
	infoCompteur7.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur7.sHeaderIO.ulPeriodicity = 0;
	infoCompteur7[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur Nb Historiques");
	infoCompteur7.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur7);*/

	DevIO::kit::DiscoveredData infoCompteur8;
	infoCompteur8.setAddress( TEXAddress(COUNTING_VALUE) );
	infoCompteur8.setType( DEVIO_DATA_ULONG );
	infoCompteur8.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur8.sHeaderIO.ulPeriodicity = 0;
	infoCompteur8[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Compteur");
	infoCompteur8.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur8);

	DevIO::kit::DiscoveredData infoCompteur9;
	infoCompteur9.setAddress( TEXAddress(VOLUME_VALUE) );
	infoCompteur9.setType( DEVIO_DATA_ULONG );
	infoCompteur9.sHeaderIO.usIOType = DEVIO_INPUT;
	infoCompteur9.sHeaderIO.ulPeriodicity = 0;
	infoCompteur9[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Volume Horaire");
	infoCompteur9.setInfoFlags(DEVIO_NO_FLAG);
	m_countingDatas.push_back(infoCompteur9);
//HISTO
	DevIO::kit::DiscoveredData InfoHisto=infoCompteur9;
	InfoHisto.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	m_BlochistoriqueVolume.push_back(InfoHisto);
//LNK HISTO
	DevIO::kit::DiscoveredHistoricalLink hlink; 
	hlink.setBlocAddress( ADDRESS_BLOC_HISTO_VOLUME );
	hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = InfoHisto[ DEVIO_ID_PARAMETER_DESCRIPTION ];
	hlink.setDataLinkAddress( TEXAddress(VOLUME_VALUE) );
	hlink.setDataAddress( TEXAddress(VOLUME_VALUE) );
	m_LinkhistoriqueVolume.push_back(hlink);
}
void ActionDiscovery::InsertJournalDatas() //Evenement que l'on ne peut pas lier directement à un temps Réel!
{
	DevIO::kit::DiscoveredData tag20;
	tag20.setAddress( "TAG20" );
	tag20.setType( DEVIO_DATA_BOOL );
	tag20.sHeaderIO.usIOType = DEVIO_INPUT;
	tag20.sHeaderIO.ulPeriodicity = 0;
	tag20[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Dépassement Délai Opérateur");
	tag20.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag20);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag20[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG20" );
		hlink.setDataAddress( "TAG20" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag41;
	tag41.setAddress( "TAG41" );
	tag41.setType( DEVIO_DATA_ARRAY );
	tag41.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag41.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag41.sHeaderIO.usIOType = DEVIO_INPUT;
	tag41.sHeaderIO.ulPeriodicity = 0;
	tag41[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Réception Interrog Distance");
	tag41.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag41);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag41[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG41" );
		hlink.setDataAddress( "TAG41" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag42;
	tag42.setAddress( "TAG42" );
	tag42.setType( DEVIO_DATA_ARRAY );
	tag42.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag42.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag42.sHeaderIO.usIOType = DEVIO_INPUT;
	tag42.sHeaderIO.ulPeriodicity = 0;
	tag42[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Tentative Comm SCADA");
	tag42.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag42);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag42[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG42" );
		hlink.setDataAddress( "TAG42" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag43;
	tag43.setAddress( "TAG43" );
	tag43.setType( DEVIO_DATA_BOOL );
	tag43.sHeaderIO.usIOType = DEVIO_INPUT;
	tag43.sHeaderIO.ulPeriodicity = 0;
	tag43[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Succès Comm SCADA");
	tag43.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag43);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag43[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG43" );
		hlink.setDataAddress( "TAG43" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag44;
	tag44.setAddress( "TAG44" );
	tag44.setType( DEVIO_DATA_ARRAY );
	tag44.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag44.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag44.sHeaderIO.usIOType = DEVIO_INPUT;
	tag44.sHeaderIO.ulPeriodicity = 0;
	tag44[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Echec Comm SCADA");
	tag44.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag44);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag44[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG44" );
		hlink.setDataAddress( "TAG44" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag45;
	tag45.setAddress( "TAG45" );
	tag45.setType( DEVIO_DATA_BOOL );
	tag45.sHeaderIO.usIOType = DEVIO_INPUT;
	tag45.sHeaderIO.ulPeriodicity = 0;
	tag45[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Fin Comm SCADA");
	tag45.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag45);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag45[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG45" );
		hlink.setDataAddress( "TAG45" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag46;
	tag46.setAddress( "TAG46" );
	tag46.setType( DEVIO_DATA_ARRAY );
	tag46.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag46.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag46.sHeaderIO.usIOType = DEVIO_INPUT;
	tag46.sHeaderIO.ulPeriodicity = 0;
	tag46[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Envoi Alarme SMS");
	tag46.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag46);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag46[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG46" );
		hlink.setDataAddress( "TAG46" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag47;
	tag47.setAddress( "TAG47" );
	tag47.setType( DEVIO_DATA_ARRAY );
	tag47.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag47.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag47.sHeaderIO.usIOType = DEVIO_INPUT;
	tag47.sHeaderIO.ulPeriodicity = 0;
	tag47[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Redémarrage SMS");
	tag47.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag47);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag47[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG47" );
		hlink.setDataAddress( "TAG47" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag48;
	tag48.setAddress( "TAG48" );
	tag48.setType( DEVIO_DATA_ARRAY );
	tag48.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag48.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag48.sHeaderIO.usIOType = DEVIO_INPUT;
	tag48.sHeaderIO.ulPeriodicity = 0;
	tag48[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Télé-paramétrage SMS");
	tag48.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag48);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag48[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG48" );
		hlink.setDataAddress( "TAG48" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag49;
	tag49.setAddress( "TAG49" );
	tag49.setType( DEVIO_DATA_BOOL );
	tag49.sHeaderIO.usIOType = DEVIO_INPUT;
	tag49.sHeaderIO.ulPeriodicity = 0;
	tag49[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Enclenchement Présence Opérateur");
	tag49.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag49);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag49[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG49" );
		hlink.setDataAddress( "TAG49" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag51;
	tag51.setAddress( "TAG51" );
	tag51.setType( DEVIO_DATA_BOOL );
	tag51.sHeaderIO.usIOType = DEVIO_INPUT;
	tag51.sHeaderIO.ulPeriodicity = 0;
	tag51[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Stop Manuel Présence Opérateur");
	tag51.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag51);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag51[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG51" );
		hlink.setDataAddress( "TAG51" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag52;
	tag52.setAddress( "TAG52" );
	tag52.setType( DEVIO_DATA_BOOL );
	tag52.sHeaderIO.usIOType = DEVIO_INPUT;
	tag52.sHeaderIO.ulPeriodicity = 0;
	tag52[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Stop Auto Présence Opérateur");
	tag52.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag52);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag52[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG52" );
		hlink.setDataAddress( "TAG52" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag53;
	tag53.setAddress( "TAG53" );
	tag53.setType( DEVIO_DATA_BOOL );
	tag53.sHeaderIO.usIOType = DEVIO_INPUT;
	tag53.sHeaderIO.ulPeriodicity = 0;
	tag53[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Tentative Connexion Locale");
	tag53.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag53);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag53[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG53" );
		hlink.setDataAddress( "TAG53" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag54;
	tag54.setAddress( "TAG54" );
	tag54.setType( DEVIO_DATA_BOOL );
	tag54.sHeaderIO.usIOType = DEVIO_INPUT;
	tag54.sHeaderIO.ulPeriodicity = 0;
	tag54[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Succès Connexion Locale");
	tag54.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag54);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag54[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG54" );
		hlink.setDataAddress( "TAG54" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag55;
	tag55.setAddress( "TAG55" );
	tag55.setType( DEVIO_DATA_USHORT );
	tag55.sHeaderIO.usIOType = DEVIO_INPUT;
	tag55.sHeaderIO.ulPeriodicity = 0;
	tag55[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Echec Connexion Locale");
	tag55.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag55);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag55[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG55" );
		hlink.setDataAddress( "TAG55" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag56;
	tag56.setAddress( "TAG56" );
	tag56.setType( DEVIO_DATA_BOOL );
	tag56.sHeaderIO.usIOType = DEVIO_INPUT;
	tag56.sHeaderIO.ulPeriodicity = 0;
	tag56[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Fin Connexion Locale");
	tag56.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag56);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag56[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG56" );
		hlink.setDataAddress( "TAG56" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag57;
	tag57.setAddress( "TAG57" );
	tag57.setType( DEVIO_DATA_ARRAY );
	tag57.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag57.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag57.sHeaderIO.usIOType = DEVIO_INPUT;
	tag57.sHeaderIO.ulPeriodicity = 0;
	tag57[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Modification distante");
	tag57.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag57);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag57[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG57" );
		hlink.setDataAddress( "TAG57" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag58;
	tag58.setAddress( "TAG58" );
	tag58.setType( DEVIO_DATA_ARRAY );
	tag58.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag58.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag58.sHeaderIO.usIOType = DEVIO_INPUT;
	tag58.sHeaderIO.ulPeriodicity = 0;
	tag58[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Modification Locale");
	tag58.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag58);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag58[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG58" );
		hlink.setDataAddress( "TAG58" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag59;
	tag59.setAddress( "TAG59" );
	tag59.setType( DEVIO_DATA_ARRAY );
	tag59.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag59.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag59.sHeaderIO.usIOType = DEVIO_INPUT;
	tag59.sHeaderIO.ulPeriodicity = 0;
	tag59[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("MAJ HorlogeInterne");
	tag59.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag59);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag59[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG59" );
		hlink.setDataAddress( "TAG59" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag60;
	tag60.setAddress( "TAG60" );
	tag60.setType( DEVIO_DATA_ARRAY );
	tag60.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	tag60.sElectricalValue.sBuffer.usLengthMax = TAGSTRING;
	tag60.sHeaderIO.usIOType = DEVIO_INPUT;
	tag60.sHeaderIO.ulPeriodicity = 0;
	tag60[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("MAJ FIRMWARE");
	tag60.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag60);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag60[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG60" );
		hlink.setDataAddress( "TAG60" );
		m_LinkJournal.push_back(hlink);
	}

	DevIO::kit::DiscoveredData tag61;
	tag61.setAddress( "TAG61" );
	tag61.setType( DEVIO_DATA_BOOL );
	tag61.sHeaderIO.usIOType = DEVIO_INPUT;
	tag61.sHeaderIO.ulPeriodicity = 0;
	tag61[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Redémarrage");
	tag61.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
	m_BlocJournal.push_back(tag61);
	{
	//LNK JOURNAL
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = tag61[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "TAG61" );
		hlink.setDataAddress( "TAG61" );
		m_LinkJournal.push_back(hlink);
	}

	

}


void ActionDiscovery::discovery()
{
	DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

	InsertStationDatas();
	InsertCommunicationDatas();
	InsertPressureControlDatas();
	InsertPressureData(UPSTREAM_PRESSURE);
	InsertPressureData(DOWNSTREAM_PRESSURE);
	InsertDigitalInputDatas();
	InsertDigitalControlDatas(DIGITAL_INPUT1_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT2_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT3_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT4_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT5_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT6_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT7_CONTROL);
	InsertDigitalControlDatas(DIGITAL_INPUT8_CONTROL);
	InsertCountingDatas();
	InsertJournalDatas();



	



	DevIO::kit::DiscoveredBloc station;
	station.setAddress(TEXAddress(STATION));
	station.sHeaderIO.ulPeriodicity = 1000;
	station.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	station[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("S");
	
	while(m_stationDatas.size())
	{
		station.add(m_stationDatas.front());
		m_stationDatas.pop_front();	
	}
	m_discoveredEquipment.add( station );

	DevIO::kit::DiscoveredBloc communication;
	communication.setAddress(TEXAddress(COMMUNICATION));
	communication.sHeaderIO.ulPeriodicity = 1000;
	communication.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	communication[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("C");
	while(m_communicationDatas.size())
	{
		communication.add(m_communicationDatas.front());
		m_communicationDatas.pop_front();	
	}
	m_discoveredEquipment.add( communication );

	DevIO::kit::DiscoveredBloc configPression;
	configPression.setAddress(TEXAddress(PRESSURE));
	configPression.sHeaderIO.ulPeriodicity = 1000;
	configPression.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	configPression[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("HP");
	while(m_pressureControlDatas.size())
	{
		configPression.add(m_pressureControlDatas.front());
		m_pressureControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( configPression );

	DevIO::kit::DiscoveredBloc PressionAmont;
	PressionAmont.setAddress(TEXAddress(UPSTREAM_PRESSURE));
	PressionAmont.sHeaderIO.ulPeriodicity = 1000;
	PressionAmont.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	PressionAmont[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("PAm");
	while(m_upstreamPressureDatas.size())
	{
		PressionAmont.add(m_upstreamPressureDatas.front());
		m_upstreamPressureDatas.pop_front();	
	}
	m_discoveredEquipment.add( PressionAmont );

	DevIO::kit::DiscoveredBloc PressionAval;
	PressionAval.setAddress(TEXAddress(DOWNSTREAM_PRESSURE));
	PressionAval.sHeaderIO.ulPeriodicity = 1000;
	PressionAval.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	PressionAval[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("PAv");
	while(m_downstreamPressureDatas.size())
	{
		PressionAval.add(m_downstreamPressureDatas.front());
		m_downstreamPressureDatas.pop_front();	
	}
	m_discoveredEquipment.add( PressionAval );

	DevIO::kit::DiscoveredBloc Inputs;
	Inputs.setAddress(TEXAddress(DIGITAL_INPUT));
	Inputs.sHeaderIO.ulPeriodicity = 1000;
	Inputs.sHeaderIO.usIOType = DEVIO_INPUT;
	Inputs[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DIs");
	while(m_digitalInputDatas.size())
	{
		Inputs.add(m_digitalInputDatas.front());
		m_digitalInputDatas.pop_front();	
	}
	m_discoveredEquipment.add( Inputs );

	DevIO::kit::DiscoveredBloc Input1;
	Input1.setAddress(TEXAddress(DIGITAL_INPUT1_CONTROL));
	Input1.sHeaderIO.ulPeriodicity = 1000;
	Input1.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input1[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI1");
	while(m_digitalInput1ControlDatas.size())
	{
		Input1.add(m_digitalInput1ControlDatas.front());
		m_digitalInput1ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input1 );

	DevIO::kit::DiscoveredBloc Input2;
	Input2.setAddress(TEXAddress(DIGITAL_INPUT2_CONTROL));
	Input2.sHeaderIO.ulPeriodicity = 1000;
	Input2.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input2[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI2");
	while(m_digitalInput2ControlDatas.size())
	{
		Input2.add(m_digitalInput2ControlDatas.front());
		m_digitalInput2ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input2 );

	DevIO::kit::DiscoveredBloc Input3;
	Input3.setAddress(TEXAddress(DIGITAL_INPUT3_CONTROL));
	Input3.sHeaderIO.ulPeriodicity = 1000;
	Input3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input3[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI3");
	while(m_digitalInput3ControlDatas.size())
	{
		Input3.add(m_digitalInput3ControlDatas.front());
		m_digitalInput3ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input3 );

	DevIO::kit::DiscoveredBloc Input4;
	Input4.setAddress(TEXAddress(DIGITAL_INPUT4_CONTROL));
	Input4.sHeaderIO.ulPeriodicity = 1000;
	Input4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input4[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI4");
	while(m_digitalInput4ControlDatas.size())
	{
		Input4.add(m_digitalInput4ControlDatas.front());
		m_digitalInput4ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input4 );

	DevIO::kit::DiscoveredBloc Input5;
	Input5.setAddress(TEXAddress(DIGITAL_INPUT5_CONTROL));
	Input5.sHeaderIO.ulPeriodicity = 1000;
	Input5.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input5[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI5");
	while(m_digitalInput5ControlDatas.size())
	{
		Input5.add(m_digitalInput5ControlDatas.front());
		m_digitalInput5ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input5 );
	
	DevIO::kit::DiscoveredBloc Input6;
	Input6.setAddress(TEXAddress(DIGITAL_INPUT6_CONTROL));
	Input6.sHeaderIO.ulPeriodicity = 1000;
	Input6.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input6[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI6");
	while(m_digitalInput6ControlDatas.size())
	{
		Input6.add(m_digitalInput6ControlDatas.front());
		m_digitalInput6ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input6 );

	DevIO::kit::DiscoveredBloc Input7;
	Input7.setAddress(TEXAddress(DIGITAL_INPUT7_CONTROL));
	Input7.sHeaderIO.ulPeriodicity = 1000;
	Input7.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input7[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI7");
	while(m_digitalInput7ControlDatas.size())
	{
		Input7.add(m_digitalInput7ControlDatas.front());
		m_digitalInput7ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input7 );

	DevIO::kit::DiscoveredBloc Input8;
	Input8.setAddress(TEXAddress(DIGITAL_INPUT8_CONTROL));
	Input8.sHeaderIO.ulPeriodicity = 1000;
	Input8.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	Input8[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("DI8");
	while(m_digitalInput8ControlDatas.size())
	{
		Input8.add(m_digitalInput8ControlDatas.front());
		m_digitalInput8ControlDatas.pop_front();	
	}
	m_discoveredEquipment.add( Input8 );

	DevIO::kit::DiscoveredBloc counting;
	counting.setAddress(TEXAddress(COUNTING));
	counting.sHeaderIO.ulPeriodicity = 1000;
	counting.sHeaderIO.usIOType = DEVIO_INPUT;
	counting[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("Cpt");
	while(m_countingDatas.size())
	{
		counting.add(m_countingDatas.front());
		m_countingDatas.pop_front();	
	}
	m_discoveredEquipment.add( counting );

	
	//VARIABLE commande HISTORIQUE 
	//PRESSION
	DevIO::kit::DiscoveredData nbHeureHistoPressure;
	nbHeureHistoPressure.setAddress( "Profondeur" );
	nbHeureHistoPressure.setType( DEVIO_DATA_USHORT );
	nbHeureHistoPressure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	nbHeureHistoPressure.sHeaderIO.ulPeriodicity = 0;
	nbHeureHistoPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Profondeur Histo Pression");
	nbHeureHistoPressure.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriquePressures.push_back(nbHeureHistoPressure);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_PRESSURE );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = nbHeureHistoPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "Profondeur" );
		hlink.setDataAddress( "Profondeur" );
		m_LinkhistoriquePressures.push_back(hlink);
	}
	DevIO::kit::DiscoveredData lectureHistoPressure;
	lectureHistoPressure.setAddress( "LectureP" );
	lectureHistoPressure.setType( DEVIO_DATA_BOOL );
	lectureHistoPressure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	lectureHistoPressure.sHeaderIO.ulPeriodicity = 0;
	lectureHistoPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Cmd Lecture Histo Pression");
	lectureHistoPressure.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriquePressures.push_back(lectureHistoPressure);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_PRESSURE );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = lectureHistoPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "LectureP" );
		hlink.setDataAddress( "LectureP" );
		m_LinkhistoriquePressures.push_back(hlink);
	}

	//STATIC PRESSION
	DevIO::kit::DiscoveredData nbJourHistoSPressure;
	nbJourHistoSPressure.setAddress( "Profondeur" );
	nbJourHistoSPressure.setType( DEVIO_DATA_USHORT );
	nbJourHistoSPressure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	nbJourHistoSPressure.sHeaderIO.ulPeriodicity = 0;
	nbJourHistoSPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Profondeur Histo Stat Pression");
	nbJourHistoSPressure.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueStaticPressures.push_back(nbJourHistoSPressure);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = nbJourHistoSPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "Profondeur" );
		hlink.setDataAddress( "Profondeur" );
		m_LinkhistoriqueStaticPressures.push_back(hlink);
	}
	DevIO::kit::DiscoveredData lectureHistoSPressure;
	lectureHistoSPressure.setAddress( "LectureSP" );
	lectureHistoSPressure.setType( DEVIO_DATA_BOOL );
	lectureHistoSPressure.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	lectureHistoSPressure.sHeaderIO.ulPeriodicity = 0;
	lectureHistoSPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Cmd Lecture Histo Stat Pression");
	lectureHistoSPressure.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueStaticPressures.push_back(lectureHistoSPressure);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = lectureHistoSPressure[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "LectureSP" );
		hlink.setDataAddress( "LectureSP" );
		m_LinkhistoriqueStaticPressures.push_back(hlink);
	}
	//TOR
	DevIO::kit::DiscoveredData nbJourHistoTOR;
	nbJourHistoTOR.setAddress( "Profondeur" );
	nbJourHistoTOR.setType( DEVIO_DATA_USHORT );
	nbJourHistoTOR.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	nbJourHistoTOR.sHeaderIO.ulPeriodicity = 0;
	nbJourHistoTOR[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Profondeur Histo TOR");
	nbJourHistoTOR.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueTOR.push_back(nbJourHistoTOR);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = nbJourHistoTOR[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "Profondeur" );
		hlink.setDataAddress( "Profondeur" );
		m_LinkhistoriqueTOR.push_back(hlink);
	}
	DevIO::kit::DiscoveredData lectureHistoTOR;
	lectureHistoTOR.setAddress( "LectureT" );
	lectureHistoTOR.setType( DEVIO_DATA_BOOL );
	lectureHistoTOR.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	lectureHistoTOR.sHeaderIO.ulPeriodicity = 0;
	lectureHistoTOR[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Cmd Lecture Histo TOR");
	lectureHistoTOR.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueTOR.push_back(lectureHistoTOR);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_TOR );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = lectureHistoTOR[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "LectureT" );
		hlink.setDataAddress( "LectureT" );
		m_LinkhistoriqueTOR.push_back(hlink);
	}
	//VOLUME
	DevIO::kit::DiscoveredData nbJourHistoVolume;
	nbJourHistoVolume.setAddress( "Profondeur" );
	nbJourHistoVolume.setType( DEVIO_DATA_USHORT );
	nbJourHistoVolume.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	nbJourHistoVolume.sHeaderIO.ulPeriodicity = 0;
	nbJourHistoVolume[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Profondeur Histo Volume");
	nbJourHistoVolume.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueVolume.push_back(nbJourHistoVolume);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_VOLUME );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = nbJourHistoVolume[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "Profondeur" );
		hlink.setDataAddress( "Profondeur" );
		m_LinkhistoriqueVolume.push_back(hlink);
	}
	DevIO::kit::DiscoveredData lectureHistoVolume;
	lectureHistoVolume.setAddress( "LectureV" );
	lectureHistoVolume.setType( DEVIO_DATA_BOOL );
	lectureHistoVolume.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	lectureHistoVolume.sHeaderIO.ulPeriodicity = 0;
	lectureHistoVolume[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Cmd Lecture Histo Volume");
	lectureHistoVolume.setInfoFlags(DEVIO_NO_FLAG);
	m_BlochistoriqueVolume.push_back(lectureHistoVolume);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_HISTO_VOLUME );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = lectureHistoVolume[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "LectureV" );
		hlink.setDataAddress( "LectureV" );
		m_LinkhistoriqueVolume.push_back(hlink);
	}
	//Journal
	DevIO::kit::DiscoveredData nbJourHistoJournal;
	nbJourHistoJournal.setAddress( "Profondeur" );
	nbJourHistoJournal.setType( DEVIO_DATA_USHORT );
	nbJourHistoJournal.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	nbJourHistoJournal.sHeaderIO.ulPeriodicity = 0;
	nbJourHistoJournal[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Profondeur Journal");
	nbJourHistoJournal.setInfoFlags(DEVIO_NO_FLAG);
	m_BlocJournal.push_back(nbJourHistoJournal);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = nbJourHistoJournal[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "Profondeur" );
		hlink.setDataAddress( "Profondeur" );
		m_LinkJournal.push_back(hlink);
	}
	DevIO::kit::DiscoveredData lectureHistoJournal;
	lectureHistoJournal.setAddress( "LectureJ" );
	lectureHistoJournal.setType( DEVIO_DATA_BOOL );
	lectureHistoJournal.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	lectureHistoJournal.sHeaderIO.ulPeriodicity = 0;
	lectureHistoJournal[ DEVIO_ID_PARAMETER_DESCRIPTION ] = std::string("Cmd Lecture Journal");
	lectureHistoJournal.setInfoFlags(DEVIO_NO_FLAG);
	m_BlocJournal.push_back(lectureHistoJournal);
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		hlink.setBlocAddress( ADDRESS_BLOC_JOURNAL );
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = lectureHistoJournal[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setDataLinkAddress( "LectureJ" );
		hlink.setDataAddress( "LectureJ" );
		m_LinkJournal.push_back(hlink);
	}

	//BLOC pour HISTORIQUE
	DevIO::kit::DiscoveredBloc blocHisto1;
	blocHisto1.setAddress(ADDRESS_BLOC_HISTO_PRESSURE);
	blocHisto1.sHeaderIO.ulPeriodicity = 0;
	blocHisto1.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	blocHisto1[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("BH P");
	while(m_BlochistoriquePressures.size())
	{
		blocHisto1.add(m_BlochistoriquePressures.front());
		m_BlochistoriquePressures.pop_front();	
	}
	m_discoveredEquipment.add( blocHisto1 );

	DevIO::kit::DiscoveredBloc blocHisto2;
	blocHisto2.setAddress(ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE);
	blocHisto2.sHeaderIO.ulPeriodicity = 0;
	blocHisto2.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	blocHisto2[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("BH SP");
	while(m_BlochistoriqueStaticPressures.size())
	{
		blocHisto2.add(m_BlochistoriqueStaticPressures.front());
		m_BlochistoriqueStaticPressures.pop_front();	
	}
	m_discoveredEquipment.add( blocHisto2 );

	DevIO::kit::DiscoveredBloc blocHisto3;
	blocHisto3.setAddress(ADDRESS_BLOC_HISTO_TOR);
	blocHisto3.sHeaderIO.ulPeriodicity = 0;
	blocHisto3.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	blocHisto3[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("BH TOR");
	while(m_BlochistoriqueTOR.size())
	{
		blocHisto3.add(m_BlochistoriqueTOR.front());
		m_BlochistoriqueTOR.pop_front();	
	}
	m_discoveredEquipment.add( blocHisto3 );

	DevIO::kit::DiscoveredBloc blocHisto4;
	blocHisto4.setAddress(ADDRESS_BLOC_HISTO_VOLUME);
	blocHisto4.sHeaderIO.ulPeriodicity = 0;
	blocHisto4.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	blocHisto4[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("BH V");
	while(m_BlochistoriqueVolume.size())
	{
		blocHisto4.add(m_BlochistoriqueVolume.front());
		m_BlochistoriqueVolume.pop_front();	
	}
	m_discoveredEquipment.add( blocHisto4 );

	DevIO::kit::DiscoveredBloc blocJournal;
	blocJournal.setAddress(ADDRESS_BLOC_JOURNAL);
	blocJournal.sHeaderIO.ulPeriodicity = 0;
	blocJournal.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	blocJournal[DEVIO_ID_PARAMETER_DESCRIPTION] = std::string("BH J");
	while(m_BlocJournal.size())
	{
		blocJournal.add(m_BlocJournal.front());
		m_BlocJournal.pop_front();	
	}
	m_discoveredEquipment.add( blocJournal );


	//HISTORIQUES
	DevIO::kit::DiscoveredHistorical Histo1;
	Histo1.setAddress( ADDRESS_HISTO_PRESSURE );
	Histo1.setName( "Histo Pressure" );
	while(m_LinkhistoriquePressures.size())
	{
		Histo1.add(m_LinkhistoriquePressures.front());
		m_LinkhistoriquePressures.pop_front();
	}
	DevIO::kit::DiscoveredHistorical Histo2;
	Histo2.setAddress( ADDRESS_HISTO_STATISTIC_PRESSURE );
	Histo2.setName( "Histo Statistic Pressure" );
	while(m_LinkhistoriqueStaticPressures.size())
	{
		Histo2.add(m_LinkhistoriqueStaticPressures.front());
		m_LinkhistoriqueStaticPressures.pop_front();
	}
	DevIO::kit::DiscoveredHistorical Histo3;
	Histo3.setAddress( ADDRESS_HISTO_TOR );
	Histo3.setName( "Histo TOR" );
	while(m_LinkhistoriqueTOR.size())
	{
		Histo3.add(m_LinkhistoriqueTOR.front());
		m_LinkhistoriqueTOR.pop_front();
	}
	DevIO::kit::DiscoveredHistorical Histo4;
	Histo4.setAddress( ADDRESS_HISTO_VOLUME );
	Histo4.setName( "Histo Volume" );
	while(m_LinkhistoriqueVolume.size())
	{
		Histo4.add(m_LinkhistoriqueVolume.front());
		m_LinkhistoriqueVolume.pop_front();
	}

	DevIO::kit::DiscoveredHistorical Journal;
	Journal.setAddress( ADDRESS_JOURNAL );
	Journal.setName( "Journal" );
	while(m_LinkJournal.size())
	{
		Journal.add(m_LinkJournal.front());
		m_LinkJournal.pop_front();
	}

	m_discoveredEquipment.add( Histo1 );
	m_discoveredEquipment.add( Histo2 );
	m_discoveredEquipment.add( Histo3 );
	m_discoveredEquipment.add( Histo4 );
	m_discoveredEquipment.add( Journal );
	m_discoveredEquipment.setState( DEVIO_OK );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );

}




} }
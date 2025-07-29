//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif


#include "DecoderFactory.h"
#include "DecoderATIM_ACW_DA.h"
#include "DecoderATIM_ACW_TMi.h"
#include "DecoderATIM_ACW_RS.h"
#include "DecoderATIM_ACW_v2.h"
#include "DecoderATIM_ACW_v3.h"
#include "DecoderConnit_TH.h"
#include "DecoderConnit_Pulse.h"
#include "DecoderConnit_TIC.h"
#include "DecoderConnit_LiveYellowTIC.h"
#include "DecoderEnless.h"
#include "DecoderSecBox.h"
#include "DecoderEWATTCH_AMB.h"
#include "DecoderAdeunis.h"
#include "DecoderUnaBell.h"
#include "DecoderElsys.h"
#include "DecoderJSON.h"
#include "DecoderSTREGA.h"
#include "DecoderNKE.h"
#include "DecoderMCF.h"
#include "DecoderASCOEL.h"
#include "DecoderEXEM.h"
#include "DecoderEXEM_v2.h"
#include "DecoderNexelec.h"
#include "DecoderKamstrup.h"
#include "DecoderMClimate.h"
#include "DecoderEvvos.h"
#include "DecoderACS_Switch.h"
#include "DecoderSENSUS.h"
#include "DecoderMbusDiehl.h"
#include "DecoderHRLc_G3_Sigfox.h"
#include "DecoderGESOP.h"
#include "DecoderHRLc_G3_LoRaWan.h"
#include "DecoderSOFREL_IoT_SENSOR.h"
#include "ATIM.h"
#include "ENLESS.h"
#include "CONNIT.h"
#include "SECBOX.h"
#include "EWATTCH.h"
#include "ADEUNIS.h"
#include "UnaBell.h"
#include "ELSYS.h"
#include "JSON.h"
#include "STREGA.h"
#include "NKE.h"
#include "MCF.h"
#include "ASCOEL.h"
#include "EXEM.h"
#include "Nexelec.h"
#include "Kamstrup.h"
#include "MClimate.h"
#include "EVVOS.h"
#include "INEO_SENSE.h"
#include "SENSUS.h"
#include "DIEHL.h"
#include "GESOP.h"
#include "IInterface.h"
#include "DecoderSmilioAction.h"
#include "Skiply.h"
#include "ENLESS_LoRaWAN.h"
#include "DecoderEnlessLoRaWAN.h"
#include "SOFREL.h"

#include <boost/assign.hpp>

#define _DEVIO_IOT_

namespace DevIO { namespace IoT {

DecoderFactory::DecoderFactory(const std::string& intf)
	: m_interface(intf)
	, m_boolAreAlarms(true)
{
}

IDecoder* DecoderFactory::createDecoder(IInterface* piInterface,const std::string& typeDecoder, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,time_t oldestRecord, std::string parametres)
{
	if( boost::iequals(typeDecoder, MODEL_ACW_DAV) )
	{
		return new DecoderATIM_ACW_DA(piInterface,typeDecoder,historicalRequest,serverName,m_interface,true);
	}
	if( boost::iequals(typeDecoder, MODEL_ACW_DAC) )
	{
		return  new DecoderATIM_ACW_DA(piInterface, typeDecoder, historicalRequest, serverName, m_interface, false);
	}
	if( boost::iequals(typeDecoder, MODEL_ACW_TMI) )
	{
		return new DecoderATIM_ACW_TMi(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if( boost::iequals(typeDecoder, MODEL_ACW_RS) )
	{
		return new DecoderATIM_ACW_RS(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if(	boost::iequals(typeDecoder, MODEL_ACW_V2_DI2) || boost::iequals(typeDecoder, MODEL_ACW_V2_DI4)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_TM1) || boost::iequals(typeDecoder, MODEL_ACW_V2_TM1DV5) || boost::iequals(typeDecoder, MODEL_ACW_V2_DA1)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_TH) || boost::iequals(typeDecoder, MODEL_ACW_V2_TM2)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_KEY1) || boost::iequals(typeDecoder, MODEL_ACW_V2_PC)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_WL) || boost::iequals(typeDecoder, MODEL_ACW_V2_MIX)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_BIN) || boost::iequals(typeDecoder, MODEL_ACW_V2_MR2_EX)
			|| boost::iequals(typeDecoder, MODEL_ACW_V2_MR2)|| boost::iequals(typeDecoder, MODEL_ACW_V2_PIR)||boost::iequals(typeDecoder, MODEL_ACW_V2_BTN))
	{
		return  new DecoderATIM_ACW_v2(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if( boost::iequals(typeDecoder, MODEL_ACW_V3_MR4) || boost::iequals(typeDecoder, MODEL_ACW_V3_THAQ) || boost::iequals(typeDecoder,MODEL_ACW_V3_TMxP))
	{
		return new DecoderATIM_ACW_v3(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if(	boost::iequals(typeDecoder, MODEL_ENLESS_TEMP) || boost::iequals(typeDecoder, MODEL_ENLESS_TEMP_HP) || boost::iequals(typeDecoder, MODEL_ENLESS_TEMP_HUM) || boost::iequals(typeDecoder,MODEL_ENLESS_TEMP_HUM_HP)
			|| boost::iequals(typeDecoder, MODEL_ENLESS_TEMP_PT100) || boost::iequals(typeDecoder, MODEL_ENLESS_TEMP_PT100_HP) || boost::iequals(typeDecoder, MODEL_ENLESS_CO2)
			|| boost::iequals(typeDecoder, MODEL_ENLESS_PULSE) || boost::iequals(typeDecoder, MODEL_ENLESS_PULSE_HP) ||  boost::iequals(typeDecoder, MODEL_ENLESS_PULSE_BIS) ||  boost::iequals(typeDecoder, MODEL_ENLESS_PULSE_BIS_HP)||	boost::iequals(typeDecoder, MODEL_ENLESS_CONTACT) 
			|| boost::iequals(typeDecoder, MODEL_ENLESS_4_20_MA) || boost::iequals(typeDecoder, MODEL_ENLESS_0_5_V)
			|| boost::iequals(typeDecoder, MODEL_ENLESS_0_10_V) || boost::iequals(typeDecoder,MODEL_ENLESS_TEMP_V2) || boost::iequals(typeDecoder,MODEL_ENLESS_TEMP_HUM_V2)
			|| boost::iequals(typeDecoder, MODEL_ENLESS_TEMP_PT100_V2) || boost::iequals(typeDecoder, MODEL_ENLESS_PULSE_V2) || boost::iequals(typeDecoder, MODEL_ENLESS_CONTACT_V2)
			|| typeDecoder.find(MODEL_ENLESS_ENERGY) == 0)
	{
		return new DecoderEnless(piInterface, typeDecoder, historicalRequest, serverName, m_interface, parametres);
	}
	if (boost::iequals(typeDecoder, MODEL_CONNIT_TH))
	{
		return new DecoderConnit_TH(piInterface,typeDecoder, historicalRequest, serverName, m_interface, m_boolAreAlarms,oldestRecord);
	}
	if (boost::iequals(typeDecoder, MODEL_CONNIT_PULSE))
	{
		return new DecoderConnit_Pulse(piInterface,typeDecoder, historicalRequest, serverName, m_interface, m_boolAreAlarms,oldestRecord);
	}
	if (boost::iequals(typeDecoder, MODEL_CONNIT_TIC))
	{
		return new DecoderConnit_TIC(piInterface,typeDecoder, historicalRequest, serverName, m_interface, m_boolAreAlarms,oldestRecord);
	}
	if (boost::iequals(typeDecoder, MODEL_CONNIT_LiveYellowTIC))
	{
		return new DecoderConnit_LiveYellowTIC(piInterface, typeDecoder, historicalRequest, serverName, m_interface, m_boolAreAlarms, oldestRecord);
	}
	if (boost::iequals(typeDecoder, MODEL_SECBOX_V1))
	{
		return new DecoderSecBox(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_EWATTCH_AMB))
	{
		return new DecoderEWATTCH_AMB(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_ADEUNIS_TEMP) || boost::iequals(typeDecoder, MODEL_ADEUNIS_TEMP_V3) || boost::iequals(typeDecoder, MODEL_ADEUNIS_TEMP_V4) 
		|| boost::iequals(typeDecoder, MODEL_ADEUNIS_DRY_CONTACTS) || boost::iequals(typeDecoder, MODEL_ADEUNIS_DRY_CONTACTS_V2) 
		|| boost::iequals(typeDecoder,MODEL_ADEUNIS_COMFORT) || boost::iequals(typeDecoder, MODEL_ADEUNIS_COMFORT_V2)
		|| boost::iequals(typeDecoder,MODEL_ADEUNIS_MODBUS)
		|| boost::iequals(typeDecoder, MODEL_ADEUNIS_DELTA_P) || boost::iequals(typeDecoder, MODEL_ADEUNIS_PULSE) || boost::iequals(typeDecoder, MODEL_ADEUNIS_ANALOG)
		|| boost::iequals(typeDecoder, MODEL_ADEUNIS_MOTION) || typeDecoder.find(MODEL_ADEUNIS_TIC) == 0)
	{
		return new DecoderAdeunis(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_UNABELL))
	{
		return new DecoderUnaBell(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_ELSYS_ERS_DESK) ||boost::iequals(typeDecoder, MODEL_ELSYS_ERS_LITE)||
		boost::iequals(typeDecoder, MODEL_ELSYS_ERS)||boost::iequals(typeDecoder, MODEL_ELSYS_ERS_EYE)||
		boost::iequals(typeDecoder, MODEL_ELSYS_ELT_1) ||boost::iequals(typeDecoder, MODEL_ELSYS_ELT_2_HP)||
		boost::iequals(typeDecoder, MODEL_ELSYS_ESM_5K))
	{
		return new DecoderElsys(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_GENERIQUE))
	{
		return new DecoderJSON(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_STREGA_VALVE))
	{
		return new DecoderSTREGA(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_NKE_PILOT) || boost::iequals(typeDecoder, MODEL_NKE_INO) ||
		boost::iequals(typeDecoder, MODEL_NKE_TIC_PMEPMI))
	{
		return new DecoderNKE(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_MCF_LW12CO2))
	{
		return new DecoderMCF(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_ASCOEL_CM868LR) || boost::iequals(typeDecoder, MODEL_ASCOEL_TH868LR))
	{
		return new DecoderASCOEL(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_EXEM_OdO))
	{
		return new DecoderEXEM(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_EXEM_OdO_V2))
	{
		return new DecoderEXEM_v2(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_NEXELEC_INSAFE_CARBON) || boost::iequals(typeDecoder, MODEL_NEXELEC_INSAFE_PILOT) 
		|| boost::iequals(typeDecoder, MODEL_NEXELEC_INSAFE_CARBON_V2)|| boost::iequals(typeDecoder, MODEL_NEXELEC_ATMO_LORA)
		|| boost::iequals(typeDecoder, MODEL_NEXELEC_FEEL) || boost::iequals(typeDecoder, MODEL_NEXELEC_RISE)
		|| boost::iequals(typeDecoder, MODEL_NEXELEC_MOVE) || boost::iequals(typeDecoder, MODEL_NEXELEC_SIGN))
	{
		return new DecoderNexelec(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_KAMSTRUP_WATER_METER) || boost::iequals(typeDecoder, MODEL_KAMSTRUP_CMI4140)
		|| boost::iequals(typeDecoder, MODEL_KAMSTRUP_OMS_LORAWAN_WATER_METER))
	{
		return new DecoderKamstrup(piInterface, typeDecoder, historicalRequest, serverName, m_interface, parametres);
	}
	if (boost::iequals(typeDecoder, MODEL_MCLIMATE_TVALVE) || boost::iequals(typeDecoder, MODEL_MCLIMATE_FLOOD))
	{
		return new DecoderMClimate(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_EVVOS_ONESENSE_PULSE_VOLTAGE) || boost::iequals(typeDecoder, MODEL_EVVOS_ONESENSE_PULSE_CURRENT)
		|| boost::iequals(typeDecoder, MODEL_EVVOS_ONESENSE_PULSE_VOLTAGE_GNSS) || boost::iequals(typeDecoder, MODEL_EVVOS_ONESENSE_PULSE_CURRENT_GNSS))
	{
		return new DecoderEvvos(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_INS_ACS_SWITCH))
	{
		return new DecoderACS_Switch(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_SENSUS_POLLUTHERM))
	{
		return new DecoderSENSUS(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_DIEHL_SHARKY_775) || boost::iequals(typeDecoder, MODEL_DIEHL_SCYLAR_INT8)|| boost::iequals(typeDecoder, MODEL_ITRON_CMI4130))
	{
		return new DecoderMbusDiehl(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_DIEHL_HRLc_G3_SIGFOX) )
	{
		return new DecoderHRLc_G3_Sigfox(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_GESOP_CEGI_1) || boost::iequals(typeDecoder, MODEL_GESOP_CEGI_2))
	{
		return new DecoderGESOP(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_DIEHL_HRLc_G3_LoRaWAN))
	{
		return new DecoderHRLc_G3_LoRaWAN(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_SMILIO_Action_RC1)|| boost::iequals(typeDecoder, MODEL_SMILIO_Action_RC2)|| boost::iequals(typeDecoder, MODEL_SMILIO_Action_RC3))
	{
		return new DecoderSmilioAction(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_021) || 
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_022) || 
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_023) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_031) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_036) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_037) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_038) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_039) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_232) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_035) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_034) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_032) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_033) ||
		boost::iequals(typeDecoder, MODEL_ENLESS_LORAWAN_600_233)	)
	{
		return new DecoderEnlessLoRaWAN(piInterface, typeDecoder, historicalRequest, serverName, m_interface);
	}
	if (boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP)|| boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP_S) ||
		boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP_HR)|| boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S) ||
		boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2)|| boost::iequals(typeDecoder, MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S))
	{
		return new DecoderSOFREL_IoT_SENSOR(piInterface, typeDecoder, historicalRequest, serverName, m_interface, parametres);
	}

	return nullptr;
}

typedef std::vector<std::pair<e_DevioIdParameters, std::string> > ParamVector;
void insertDataToDownlinkBloc(DevIO::kit::DiscoveredBloc& downlink, const std::string& prefix, const std::string& addressPrefix, const std::string& address,
	bool bFr, const std::string& frDesc, const std::string& intlDesc, e_DEVIO_Objects type, const std::string& parameters, const ParamVector& params)
{
	DevIO::kit::DiscoveredData data;
	std::string fullAddress = addressPrefix + address;
	std::string name = prefix + (bFr ? frDesc : intlDesc);
	data.setAddress( fullAddress );
	data.setInfoFlags(DEVIO_NO_FLAG);
	data.setType( type );
	data.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	data.sHeaderIO.ulPeriodicity = 0;
	if (!parameters.empty())
	data.setParameters(parameters);
	data[ DEVIO_ID_PARAMETER_DESCRIPTION ] = name;
	for (ParamVector::const_iterator ii = params.begin(); ii != params.end(); ++ii)
		data[ii->first] = ii->second.c_str();
	downlink.add(data);
}
void insertDataToDownlinkBloc2(DevIO::kit::DiscoveredBloc& downlink, const std::string& prefix, const std::string& addressPrefix, const std::string& address,
	bool bFr, const std::string& frDesc, const std::string& intlDesc, e_DEVIO_Objects type, const ParamVector& params)
{
	insertDataToDownlinkBloc(downlink, prefix, addressPrefix, address, bFr, frDesc, intlDesc, type, "", params);
}
void insertDataToDownlinkBloc(DevIO::kit::DiscoveredBloc& downlink, const std::string& prefix, const std::string& addressPrefix, const std::string& address,
	bool bFr, const std::string& frDesc, const std::string& intlDesc, e_DEVIO_Objects type, const std::string& parameters)
{
	insertDataToDownlinkBloc(downlink, prefix, addressPrefix, address, bFr, frDesc, intlDesc, type, parameters, ParamVector());
}
void insertDataToDownlinkBloc(DevIO::kit::DiscoveredBloc& downlink, const std::string& prefix, const std::string& addressPrefix, const std::string& address,
	bool bFr, const std::string& frDesc, const std::string& intlDesc, e_DEVIO_Objects type)
{
	insertDataToDownlinkBloc(downlink, prefix, addressPrefix, address, bFr, frDesc, intlDesc, type, "", ParamVector());
}
// Devrait être réparti dans chaque décodeur !!!
void DecoderFactory::insertBlocDownlinkData(DevIO::kit::DiscoveredBloc& downlink, const std::string& model, const std::string& prefix, const std::string& addressPrefix, bool bFr, bool& isblocDownlink)
{
	if(model == MODEL_ENLESS_TEMP || model == MODEL_ENLESS_TEMP_V2 ||
		model == MODEL_ENLESS_TEMP_HP || model == MODEL_ENLESS_TEMP_HUM_HP ||
		model == MODEL_ENLESS_TEMP_HUM || model == MODEL_ENLESS_TEMP_HUM_V2 ||
		model == MODEL_ENLESS_TEMP_PT100 || model == MODEL_ENLESS_TEMP_PT100_V2 ||
		model == MODEL_ENLESS_TEMP_PT100_HP || model == MODEL_ENLESS_PULSE ||
		model == MODEL_ENLESS_PULSE_HP || model == MODEL_ENLESS_PULSE_V2 ||
		model == MODEL_ENLESS_PULSE_BIS || model == MODEL_ENLESS_PULSE_BIS_HP ||
		model == MODEL_ENLESS_CONTACT || model == MODEL_ENLESS_CONTACT_V2 ||
		model == MODEL_ENLESS_CO2 || model == MODEL_ENLESS_4_20_MA ||
		model == MODEL_ENLESS_0_5_V || model == MODEL_ENLESS_0_10_V	)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_TRANSMIT_INTERVAL, bFr, "IntervalTransmission", "TransmitInterval", DEVIO_DATA_USHORT);
	}

	if(model == MODEL_ENLESS_TEMP_V2 || model == MODEL_ENLESS_TEMP_PT100_V2
		|| model == MODEL_ENLESS_TEMP_HUM_V2 || model == MODEL_ENLESS_PULSE_V2
		|| model == MODEL_ENLESS_CONTACT_V2)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_TWU_UPDATE_PERIOD, bFr, "TwuUpdatePeriod", "TwuUpdatePeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_TWU, bFr, "TimeWindow", "TimeWindow", DEVIO_DATA_BOOL);
	}

	if(model == MODEL_ENLESS_TEMP_V2 || model == MODEL_ENLESS_TEMP_PT100_V2 || model == MODEL_ENLESS_TEMP_HUM_V2 )
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_TEMP_SAMPLING_PERIOD, bFr, "TemperatureSamplingPeriod", "TemperatureSamplingPeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_HIGH_TEMP_TRIGGER, bFr, "DeclencheurHauteTemperature", "HighTemperatureTrigger", DEVIO_DATA_SHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LOW_TEMP_TRIGGER, bFr, "DeclencheurBasseTemperature", "LowTemperatureTrigger", DEVIO_DATA_SHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_RBE, bFr, "GestionSeuilsAlarme", "ReportByException", DEVIO_DATA_BOOL);
	}
	if(model == MODEL_ENLESS_TEMP_HUM_V2)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_HIGH_HUM_TRIGGER, bFr, "DeclencheurHautehumidite", "HighHumidityTrigger", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LOW_HUM_TRIGGER, bFr, "DeclencheurBassehumidite", "LowHumidityTrigger", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_ENLESS_PULSE_V2)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LOW_PULSE_TRIGGER, bFr, "DeclencheurfaibleNbrImpulsions", "LowPulseCountTrigger", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_HIGH_PULSE_TRIGGER, bFr, "DeclencheurNbrImpulsionsEleve", "HighPulseCountTrigger", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_TRIGGER_PERIOD, bFr, "PeriodeDeDeclenchement", "TriggerPeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_RBE, bFr, "GestionSeuilsAlarme", "ReportByException", DEVIO_DATA_BOOL);
	}
	if(model == MODEL_ENLESS_PULSE_V2 || model == MODEL_ENLESS_CONTACT_V2)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PERIOD_ZERO_COUNT_ALARM, bFr, "AlarmeComptageZeroPeriode", "PeriodZeroCountAlarm", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_ENLESS_PULSE ||
		(model ==  MODEL_ENLESS_PULSE_HP)||
		model == MODEL_ENLESS_PULSE_BIS ||
		model == MODEL_ENLESS_PULSE_BIS_HP ||
		model == MODEL_ENLESS_CONTACT 	)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_INIT_COUNT1, bFr, "InitCompteur1", "InitCounter1", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_INIT_COUNT2, bFr, "InitCompteur2", "InitCounter2", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_ENLESS_4_20_MA ||
		model == MODEL_ENLESS_0_5_V ||
		model == MODEL_ENLESS_0_10_V	)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_FET_TIME, bFr, "DelaiStabilisation", "FETTime", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_SECBOX_V1)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_SECBOX_CMD_MARCHE, bFr, "Demande", "Command", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, "Allumage chauffage")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, "Arrêt chauffage"));

		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_SECBOX_FREQUENCE, bFr, "Consigne Périodicité", "PeriodicityRequest", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "multiples de 15mn"));
	}

	if(strstr(model.c_str(),MODEL_ACW_V2) || strstr(model.c_str(),MODEL_ACW_V3))
	{		
		isblocDownlink = true;
		// Paramètres communs
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_DATE, bFr, "PARAM DateHeure", "PARAM DateTime", DEVIO_DATA_ULONG,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "Timestamp UNIX")); // Ce paramètre n’est plus implémenté depuis la version V1.2.0.
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_KEEPALIVE, bFr, "PARAM Trame De Vie", "PARAM Keep Alive", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, 
																	model == MODEL_ACW_V2_TH ?
																			(bFr ? "0=1 jour, 1=4 jours, 2=8 jours" : "0=1 day, 1=4 days, 2=8 days") :
																			model == MODEL_ACW_V2_TM1 || model == MODEL_ACW_V2_TM1DV5 || model == MODEL_ACW_V2_TM2 ?
																					(bFr ? "0=aucune, 4=10min, ..., 8=1mois" : "0=none, 4=10min, ..., 8=1month") :
																				""));
		// Commandes communes
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_REBOOT, bFr, "CMD Redémarrage", "CMD Reboot", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_ABOUT, bFr, "CMD A Propos", "CMD About", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_DEFAULT_SETTING, bFr, "CMD Paramètres Par Défaut", "CMD Default Settings", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_CONFIGURATION, bFr, "CMD Obtenir Configuration", "CMD Get configuration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_DATE, bFr, "CMD Obtenir date", "CMD Get date", DEVIO_DATA_BOOL); // implémenté depuis la version V1.2.0
		// Réponse aux trames
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_RESPONSE_PARAM, bFr, "REP Dernier Paramétrage", "RESP Last Setting", DEVIO_DATA_INT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_RESP_DEFAULT_SETTING, bFr, "REP Paramétrage Defaut", "RESP Default Setting", DEVIO_DATA_INT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_WRONG_FRAME, bFr, "REP Erreur Trame Descend", "RESP Error DownLink", DEVIO_DATA_INT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ACW_TYPE, bFr, "REP Type ACW", "RESP ACW Type", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ACW_REV, bFr, "REP Version ACW", "RESP ACW Version", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ARM_TYPE, bFr, "REP Type ARM", "RESP ARM Type", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ARM_REV, bFr, "REP Version ARM", "RESP ARM Version", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ARM_ID, bFr, "REP Id ARM", "RESP ARM Id", DEVIO_DATA_ULONG);
	}
	if(strstr(model.c_str(),MODEL_ACW_V3))
	{
		// Configuration des paramètres de la trame (période d’envoi, nombre d’échantillon...).
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SAMPLES_NBR, bFr, "PARAM NombreEchantillons", "PARAM SamplesNbr",DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HISTORY_DEPTH, bFr, "PARAM ProfondeurHistorique", "PARAM HistoryDepth",DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TRANSMISSION_PERIOD, bFr, "PARAM PeriodeEmission", "PARAM TransmissionPeriod",DEVIO_DATA_USHORT);	
	}

	if(model == MODEL_ACW_V2_TH)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_DELTA, bFr, "PARAM Delta", "PARAM Delta", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre +0.3°C et +10.0°C" : "between +0.3°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MODE, bFr, "PARAM Mode Fonctionnement", "PARAM Operating mode", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, bFr ? "Périodique" : "Periodic")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, bFr ? "Economie d'énergie" : "Energy saving"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LOW_THRESHOLD, bFr, "PARAM Niveau Seuil Bas", "PARAM Low Threshold Level", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -20.0°C et +50.0°C" : "between -20.0°C and +50.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HIGH_THRESHOLD, bFr, "PARAM Niveau Seuil Haut", "PARAM High Threshold Level", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -20.0°C et +50.0°C" : "between -20.0°C and +50.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MINUTE_ISSUE_PERIOD, bFr, "PARAM Minutes Période Emission", "PARAM Issue Period Minutes", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "0-59 minutes"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HOUR_ISSUE_PERIOD, bFr, "PARAM Heures Période Emission", "PARAM Issue Period Hours", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "0-24 heures" : "0-24 hours"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MINUTE_MEASUR_PERIOD, bFr, "PARAM Minutes Période Mesure", "PARAM Measure Period Minutes", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "0-59 minutes"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HOUR_MEASUR_PERIOD, bFr, "PARAM Heures Période Mesure", "PARAM Measure Period Hours", DEVIO_DATA_BYTE,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "0-24 heures" : "0-24 hours"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_OFFSET, bFr, "PARAM Offset de Température", "PARAM Temperature Offset", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -3.0°C et +3.0°C" : "between -3.0°C and +3.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LORAWAN, bFr, "PARAM LoRaWAN", "PARAM LoRaWAN", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, "ABP")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, "OTAA"));
	}
	if(model == MODEL_ACW_V2_TM1 || model == MODEL_ACW_V2_TM1DV5)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MODE, bFr, "PARAM Mode Fonctionnement", "PARAM Operating mode", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, bFr ? "Périodique" : "Periodic")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, bFr ? "Economie d'énergie" : "Energy saving"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LOW_THRESHOLD, bFr, "PARAM Niveau Seuil Bas", "PARAM Low Threshold Level", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HIGH_THRESHOLD, bFr, "PARAM Niveau Seuil Haut", "PARAM High Threshold Level", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MEASUR_PERIOD, bFr, "PARAM Période Mesure", "PARAM Measure Period", DEVIO_DATA_USHORT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "10 - 1439 minutes (10 min - 23h59)"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_OFFSET, bFr, "PARAM Offset de Température", "PARAM Temperature Offset", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -10.0°C et +10.0°C" : "between -10.0°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LORAWAN, bFr, "PARAM LoRaWAN", "PARAM LoRaWAN", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, "ABP")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, "OTAA"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_DELTA, bFr, "PARAM Delta", "PARAM Delta", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre +0.3°C et +10.0°C" : "between +0.3°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_ISSUE_PERIOD, bFr, "PARAM Période Emission", "PARAM Issue Period", DEVIO_DATA_USHORT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "10 - 1439 minutes (10 min - 23h59)"));
	}
	if(model == MODEL_ACW_V2_TM2)
	{
		isblocDownlink = true;

		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MODE, bFr, "PARAM Mode Fonctionnement", "PARAM Operating mode", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, bFr ? "Périodique" : "Periodic")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, bFr ? "Economie d'énergie" : "Energy saving"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LOW_THRESHOLD, bFr, "PARAM Seuil Bas Sonde1", "PARAM Low Threshold Sensor1", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HIGH_THRESHOLD, bFr, "PARAM Seuil Haut Sonde1", "PARAM High Threshold Sensor1", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_MEASUR_PERIOD, bFr, "PARAM Période Mesure", "PARAM Measure Period", DEVIO_DATA_USHORT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "10 - 1439 minutes (10 min - 23h59)"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_OFFSET, bFr, "PARAM Offset Temp Sonde1", "PARAM Temp Offset Sensor1", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -10.0°C et +10.0°C" : "between -10.0°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LORAWAN, bFr, "PARAM LoRaWAN", "PARAM LoRaWAN", DEVIO_DATA_BOOL, 
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_LOW_STATE, "ABP")
																		   (DEVIO_ID_PARAMETER_HIGHT_STATE, "OTAA"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_DELTA, bFr, "PARAM Delta Sonde1", "PARAM Delta Sensor1", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre +0.3°C et +10.0°C" : "between +0.3°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_ISSUE_PERIOD, bFr, "PARAM Période Emission", "PARAM Issue Period", DEVIO_DATA_USHORT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, "10 - 1439 minutes (10 min - 23h59)"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_LOW_THRESHOLD_2, bFr, "PARAM Seuil Bas Sonde2", "PARAM Low Threshold Sensor2", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_HIGH_THRESHOLD_2, bFr, "PARAM Seuil Haut Sonde2", "PARAM High Threshold Sensor2", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -55.0°C et +125.0°C" : "between -55.0°C and +125.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_OFFSET_2, bFr, "PARAM Offset Temp Sonde2", "PARAM Temp Offset Sensor2", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre -10.0°C et +10.0°C" : "between -10.0°C and +10.0°C"));
		insertDataToDownlinkBloc2(downlink, prefix, addressPrefix, ADD_PARAM_DELTA_2, bFr, "PARAM Delta Sonde2", "PARAM Delta Sensor2", DEVIO_DATA_FLOAT,
							boost::assign::list_of<ParamVector::value_type>(DEVIO_ID_PARAMETER_UNIT, bFr ? "entre +0.3°C et +10.0°C" : "between +0.3°C and +10.0°C"));
	}

	if(model == MODEL_ADEUNIS_DRY_CONTACTS_V2 || model == MODEL_ADEUNIS_COMFORT_V2 || model == MODEL_ADEUNIS_TEMP_V4)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_REBOOT_DELAY, bFr, "C_DelaiRedemarrage", "SV_RebbotDelay", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_YEAR_TIME, bFr, "C_Annee" , "SV_year", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_MONTH_TIME, bFr, "C_Mois" , "SV_Month", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_DAY_TIME, bFr, "C_Jour" , "SV_Day", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_HOUR_TIME, bFr, "C_Heure" , "SV_Hour", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_MINUTE_TIME, bFr, "C_Minute" , "SV_Minute", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SECOND_TIME, bFr, "C_Second" , "SV_Seconde", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CLOCK_DRIFT, bFr, "C_DeriveHorloge", "SV_ClockDrift", DEVIO_DATA_FLOAT);
	}

	if(model == MODEL_ADEUNIS_DELTA_P || model == MODEL_ADEUNIS_TEMP_V3 || model == MODEL_ADEUNIS_TEMP_V4 || model == MODEL_ADEUNIS_PULSE)
	{
		bool deltaP = model == MODEL_ADEUNIS_DELTA_P;
		bool pulse = model == MODEL_ADEUNIS_PULSE;

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S301, bFr, "C_NbrSauvegarde", "SV_BACKUP_NBR", DEVIO_DATA_USHORT); // Pulse, TempV3, DeltaP
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S321, bFr, "C_PeriodAcq", "SV_AcqPeriod", DEVIO_DATA_USHORT); // Pulse, TempV3, DeltaP
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S331, bFr, "C_AlmHautDeltaP", "S331", DEVIO_DATA_USHORT); // Pulse, TempV3, DeltaP

		if (!pulse)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S300, bFr, "C_PeriodeTrameVie", "SV_KEEP_ALIVE", DEVIO_DATA_USHORT); // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S303, bFr, "C_Acq_Uplink", "SV_ACK_UPLINK", DEVIO_DATA_BYTE);	 // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S307, bFr, "C_Nb_Downlink", "SV_NB_DOWNLINK", DEVIO_DATA_USHORT); // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S308, bFr, "C_Activite_led", "SV_LED_ACTIVITY", DEVIO_DATA_UINT);	 // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S320, bFr, "C_NbrScrutations", "SV_SCANS_NBR", DEVIO_DATA_USHORT); // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S322, bFr, "C_NbScrutation_0_10", "SV_ScanNbr_0_10", DEVIO_DATA_USHORT); // TempV3, DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S333, bFr, "C_AlmBas_Delta_p", "SV_ALM_LOW_DELTA_P", DEVIO_DATA_USHORT); // TempV3, DeltaP
		}

		if (model == MODEL_ADEUNIS_TEMP_V3 || model == MODEL_ADEUNIS_TEMP_V4 || pulse)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S304, bFr, "S304", "S304", DEVIO_DATA_USHORT); // Pulse, TempV3
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S306, bFr, "S306", "S306", DEVIO_DATA_BYTE);	 // Pulse, TempV3
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S332, bFr, "S332", "S332", DEVIO_DATA_BYTE);	 // Pulse, TempV3
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S334, bFr, "S334", "S334", DEVIO_DATA_BYTE);	 // Pulse, TempV3
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S340, bFr, "S340", "S340", DEVIO_DATA_BYTE);	 // Pulse, TempV3

			if (model == MODEL_ADEUNIS_TEMP_V3)
			{
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S323, bFr, "S323", "S323", DEVIO_DATA_BYTE);	 // TempV3
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S324, bFr, "S324", "S324", DEVIO_DATA_BYTE);	 // TempV3
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "S330", "S330", DEVIO_DATA_BYTE);	 // TempV3

				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S341, bFr, "S341", "S341", DEVIO_DATA_USHORT); // TempV3
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S342, bFr, "S342", "S342", DEVIO_DATA_BYTE);	 // TempV3
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S343, bFr, "S343", "S343", DEVIO_DATA_USHORT); // TempV3
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S344, bFr, "S344", "S344", DEVIO_DATA_BYTE);	 // TempV3
			}
			else
			{
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S320, bFr, "S320", "S320", DEVIO_DATA_BYTE);	 // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S322, bFr, "S322", "S322", DEVIO_DATA_BYTE);	 // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S324, bFr, "S324", "S324", DEVIO_DATA_UINT);	 // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S325, bFr, "S325", "S325", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S326, bFr, "S326", "S326", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S327, bFr, "S327", "S327", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S328, bFr, "S328", "S328", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S329, bFr, "S329", "S329", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "S330", "S330", DEVIO_DATA_USHORT); // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S333, bFr, "S333", "S333", DEVIO_DATA_BYTE);	 // Pulse
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S335, bFr, "S335", "S335", DEVIO_DATA_BYTE);	 // Pulse
			}
		}
		else if (deltaP)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S304, bFr, "C_CodePin", "SV_CODEPIN", DEVIO_DATA_BYTE);	 // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S306, bFr, "C_ModeFonctionmt", "SV_OPERATING_MOD", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "C_AlmDelta_P", "SV_ALARM_DELTA_P", DEVIO_DATA_BYTE);	 // DeltaP

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S323, bFr, "C_PeriodAcq_0_10", "SV_AcqPeriod_0_10", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S324, bFr, "C_NbSauvegarde_0_10", "SV_BackupNbr_0_10", DEVIO_DATA_USHORT); // DeltaP

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S332, bFr, "C_HysteresisHaut", "SV_HIGH_HYSTERESIS", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S334, bFr, "C_Hysteresis_Bas", "SV_LOW_HYSTERESIS", DEVIO_DATA_USHORT); // DeltaP

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S350, bFr, "C_Alarm_0_10", "SV_ALARM_0_10", DEVIO_DATA_BYTE);	 // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S351, bFr, "C_AlarmHaut_0_10", "SV_ALARM_HIGH_0_10", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S352, bFr, "C_HysterHaut_0_10", "SV_HYSTER_HIGH_0_10", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S353, bFr, "C_AlarmBas_0_10", "SV_ALARM_LOW_0_10", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S354, bFr, "C_HysterBas_0_10", "SV_HYSTER_LOW_0_10", DEVIO_DATA_USHORT); // DeltaP

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S380, bFr, "C_ConfTOR1", "SV_CONF_TOR1", DEVIO_DATA_BYTE);	 // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S381, bFr, "C_AlarmTOR1", "SV_ALARM_TOR1", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S382, bFr, "C_ConfTOR2", "SV_CONF_TOR2", DEVIO_DATA_USHORT); // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S383, bFr, "C_AlarmTOR2", "SV_ALARM_TOR2", DEVIO_DATA_USHORT); // DeltaP

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S390, bFr, "C_ComptGlobalTOR1", "SV_GLOBALCOUNT_TOR1", DEVIO_DATA_UINT);	 // DeltaP
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S391, bFr, "C_ComptGlobalTOR2", "SV_GLOBALCOUNT_TOR2", DEVIO_DATA_UINT);	 // DeltaP
		}

		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr,		"SendCommand",		"SendCommand",		DEVIO_DATA_BOOL, "-TRGR");

		isblocDownlink = true;
	}

	if(model == MODEL_ADEUNIS_MOTION)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S300, bFr, "C_PeriodeTrameVie", "SV_KEEP_ALIVE", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S301, bFr, "C_NbrSauvegarde", "SV_BACKUP_NBR", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S304, bFr, "C_CodePin", "SV_CODEPIN", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S306, bFr, "C_ModeFonctionmt", "SV_OPERATING_MOD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S308, bFr, "C_Activite_led", "SV_LED_ACTIVITY", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S320, bFr, "C_NbrScrutations", "SV_SCANS_NBR", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S321, bFr, "C_PeriodAcq", "SV_AcqPeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "C_AlarmePresence", "SV_ALARM_PRESENCE", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S340, bFr, "C_AlarmeLuminosite", "SV_ALARM_LUMINOSITY", DEVIO_DATA_BYTE);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S341, bFr, "C_SeuilHaut", "SV_HIGH_THRESHOLD", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S342, bFr, "C_HysterSeuilHaut", "SV_HIGH_THRESHOLD_HYSTER", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S343, bFr, "C_SeuilBas", "SV_LOW_THRESHOLD", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S344, bFr, "C_HysterSeuilBas", "SV_LOW_THRESHOLD_HYSTER", DEVIO_DATA_BYTE);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S380, bFr, "C_ConfTOR1", "SV_CONF_TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S381, bFr, "C_AlarmTOR1", "SV_ALARM_TOR1", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S382, bFr, "C_ConfTOR2", "SV_CONF_TOR2", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S383, bFr, "C_AlarmTOR2", "SV_ALARM_TOR2", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S390, bFr, "C_ComptGlobalTOR1", "SV_GLOBALCOUNT_TOR1", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S391, bFr, "C_ComptGlobalTOR2", "SV_GLOBALCOUNT_TOR2", DEVIO_DATA_UINT);

		if (m_interface == "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S307, bFr, "C_Periode_Downlink", "SV_DOWNLINK_PERIOD", DEVIO_DATA_USHORT);

		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr, "SendCommand","SendCommand",DEVIO_DATA_BOOL, "-TRGR");

		isblocDownlink = true;
	}

	if(model == MODEL_ADEUNIS_ANALOG)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S300, bFr, "C_PeriodeTrameVie", "SV_KEEP_ALIVE", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S301, bFr, "C_NbrSauvegarde", "SV_BACKUP_NBR", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S304, bFr, "C_CodePin", "SV_CODEPIN", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S306, bFr, "C_ModeFonctionmt", "SV_OPERATING_MOD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S307, bFr, "C_Nb_Downlink", "SV_NB_DOWNLINK", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S320, bFr, "C_Conf_Capteur_A", "SV_CONF_SENSOR_A", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S321, bFr, "C_Conf_A", "SV_CONF_A", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S322, bFr, "C_Conf_Capteur_B", "SV_CONF_SENSOR_B", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S323, bFr, "C_Conf_B", "SV_CONF_B", DEVIO_DATA_BYTE);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S324, bFr, "C_SeuilHaut_A", "SV_HIGH_THRESHOLD_A", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S325, bFr, "C_HysterSeuilHaut_A", "SV_HIGH_THRESHOLD_HYSTER_A", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S326, bFr, "C_SeuilBas_A", "SV_LOW_THRESHOLD_A", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S327, bFr, "C_HysterSeuilBas_A", "SV_LOW_THRESHOLD_HYSTER_A", DEVIO_DATA_UINT);
		
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S328, bFr, "C_SeuilHaut_B", "SV_HIGH_THRESHOLD_B", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S329, bFr, "C_HysterSeuilHaut_B", "SV_HIGH_THRESHOLD_HYSTER_B", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "C_SeuilBas_B", "SV_LOW_THRESHOLD_B", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S331, bFr, "C_HysterSeuilBas_B", "SV_LOW_THRESHOLD_HYSTER_B", DEVIO_DATA_UINT);
		
		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr, "SendCommand","SendCommand",DEVIO_DATA_BOOL, "-TRGR");

		isblocDownlink = true;
	}

	if(model == MODEL_ADEUNIS_COMFORT)
	{
		isblocDownlink = true;
		// Trame de demande de la configuration du produit - Code 0x01
		// Trame de demande de la configuration du réseau -Code 0x02
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_DOWN_CODE, bFr, "DownCode", "DownCode", DEVIO_DATA_USHORT);
	}

	if (model == MODEL_ADEUNIS_TIC)
	{
		isblocDownlink = true;
		// Trame de demande de la configuration du produit - Code 0x01
		// Trame de demande de la configuration du réseau -Code 0x02
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_DOWN_CODE, bFr, "DownCode", "DownCode", DEVIO_DATA_USHORT);
	}

	if(model == MODEL_ADEUNIS_TEMP || model == MODEL_ADEUNIS_DRY_CONTACTS || model == MODEL_ADEUNIS_DRY_CONTACTS_V2)
	{
		isblocDownlink = true;
		// Trame de demande de la configuration du produit - Code 0x01
		// Trame de demande de la configuration du réseau -Code 0x02
		// Trame de demande de KEEP ALIVE -Code 0x05
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_DOWN_CODE, bFr, "DownCode", "DownCode", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID1, bFr, "ConfId1", "ConfId1", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID2, bFr, "ConfId2", "ConfId2", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID3, bFr, "ConfId3", "ConfId3", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID1_VALUE, bFr, "ValeurConfId1", "ConfId1Value", DEVIO_DATA_SHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID2_VALUE, bFr, "ValeurConfId2", "ConfId2Value", DEVIO_DATA_SHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFID3_VALUE, bFr, "ValeurConfId3", "ConfId3Value", DEVIO_DATA_SHORT);

		if(model == MODEL_ADEUNIS_DRY_CONTACTS)
		{
			// Trame de pilotage des sorties.
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_OUTPUTS_STATE, bFr, "EtatDesSorties", "OutputStatus", DEVIO_DATA_USHORT);
		}
	}

	if (model == MODEL_MCLIMATE_TVALVE || model == MODEL_MCLIMATE_FLOOD)
	{
		bool tvalve = model.find(MODEL_MCLIMATE_TVALVE) != std::string::npos;
		bool old = model.find("-OLD") != std::string::npos;

		isblocDownlink = true;

		if (tvalve)
		{
			if (old)
			{
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_VALVE_OPEN_CMD, bFr, "ValveOpenCommand", "ValveOpenCommand", DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_VALVE_CLOSE_CMD, bFr, "ValveCloseCommand", "ValveCloseCommand", DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_VALVE_OPENCLOSE_CMD, bFr, "ValveOpenCloseCommand", "ValveOpenCloseCommand", DEVIO_DATA_USHORT);

				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_OPEN_ON_CMD, bFr,		"LEDActivationOpenOnDuration",		"LEDActivationOpenOnDuration",		DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_CLOSE_ON_CMD, bFr,	"LEDActivationCloseOnDuration",		"LEDActivationCloseOnDuration",		DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_LEAKAGE_ON_CMD, bFr,	"LEDActivationLeakageOnDuration",	"LEDActivationLeakageOnDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_OPEN_FAST_CMD, bFr,	"LEDActivationOpenFastDuration",	"LEDActivationOpenFastDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_CLOSE_FAST_CMD, bFr,	"LEDActivationCloseFastDuration",	"LEDActivationCloseFastDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_LEAKAGE_FAST_CMD, bFr,"LEDActivationLeakageFastDuration",	"LEDActivationLeakageFastDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_OPEN_SLOW_CMD, bFr,	"LEDActivationOpenSlowDuration",	"LEDActivationOpenSlowDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_CLOSE_SLOW_CMD, bFr,	"LEDActivationCloseSlowDuration",	"LEDActivationCloseSlowDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_LEAKAGE_SLOW_CMD, bFr,"LEDActivationLeakageSlowDuration", "LEDActivationLeakageSlowDuration", DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_OPEN_OFF_CMD, bFr,	"LEDActivationOpenOffDuration",		"LEDActivationOpenOffDuration",		DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_CLOSE_OFF_CMD, bFr,	"LEDActivationCloseOffDuration",	"LEDActivationCloseOffDuration",	DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_LEAKAGE_OFF_CMD, bFr, "LEDActivationLeakageOffDuration",	"LEDActivationLeakageOffDuration",	DEVIO_DATA_BYTE);
			}
			else
			{
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_VALVE_OPEN_TIME, bFr,		"ValveOpenTime", "ValveOpenTime", DEVIO_DATA_BYTE);
				insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_VALVE_CLOSE_TIME, bFr,	"ValveCloseTime", "ValveCloseTime", DEVIO_DATA_BYTE);
			}
		}

		if (old)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_FLOOD_ON_CMD, bFr,	"LEDActivationFloodOnDuration",		"LEDActivationFloodOnDuration",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_FLOOD_FAST_CMD, bFr,	"LEDActivationFloodFastDuration",	"LEDActivationFloodFastDuration",	DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_FLOOD_SLOW_CMD, bFr,	"LEDActivationFloodSlowDuration",	"LEDActivationFloodSlowDuration",	DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_FLOOD_OFF_CMD, bFr,	"LEDActivationFloodOffDuration",	"LEDActivationFloodOffDuration",	DEVIO_DATA_BYTE);

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_CONTROL_CMD, bFr,	"BuzzerControl",	"BuzzerControl",	DEVIO_DATA_ULONG);
		}
		else
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_ID, bFr,				"LEDId",		"LEDId",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_BEHAVIOR, bFr,		"LEDBehavior",		"LEDBehavior",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_LED_DURATION, bFr,		"LEDDuration",		"LEDDuration",		DEVIO_DATA_BYTE);

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_VOLUME, bFr,		"BuzzerVolume",		"BuzzerVolume",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_PITCH, bFr,		"BuzzerPitch",		"BuzzerPitch",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_DURATION, bFr,		"BuzzerDuration",		"BuzzerDuration",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_ONTIME, bFr,		"BuzzerOnTime",		"BuzzerOnTime",		DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_BUZZER_OFFTIME, bFr,		"BuzzerOffTime",		"BuzzerOffTime",		DEVIO_DATA_BYTE);

			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr,		"SendCommand",		"SendCommand",		DEVIO_DATA_BOOL, "-TRGR");
		}

		if (tvalve)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_RELOAD_EMERGENCY_OPENINGS, bFr,	"ReloadEmergencyOpenings",	"ReloadEmergencyOpenings",	DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_MANUAL_VALVE_CONTROL, bFr, "ManualValveControl", "ManualValveControl", DEVIO_DATA_BYTE);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_REQUEST_DATA, bFr, "RequestData", "RequestData", DEVIO_DATA_BOOL);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_KEEPALIVE_PERIOD, bFr,	"KeepAlivePeriod",	"KeepAlivePeriod", DEVIO_DATA_BYTE);

			// v1.5
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SET_WORKING_VOLTAGE, bFr,	"SetWorkingVoltage",	"SetWorkingVoltage", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENABLE_FLOOD_SENSOR, bFr,	"EnableFloodSensor",	"EnableFloodSensor", DEVIO_DATA_BOOL);
		}
		else
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_GET_FLOW_TEMP, bFr, "GetTemperature", "GetTemperature", DEVIO_DATA_BOOL);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_KEEPALIVE_PERIOD, bFr,	"KeepAlivePeriod",	"KeepAlivePeriod", DEVIO_DATA_USHORT);
		}
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SET_FLOOD_ALARM, bFr,	"SetFloodAlarm",	"SetFloodAlarm", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_NEXELEC_ATMO_LORA)
	{
		isblocDownlink = true;
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_GET_CONFIGURATION, bFr, "C_LireConfiguration", "C_GetConfiguration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_LED, bFr, "C_ActiverLed", "C_EnableLED", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_BUTTON, bFr, "C_ActiverBouton", "C_EnableButton", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_KEEPALIVE, bFr, "C_ActiverTrameDeVie", "C_EnableKeepAlive", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_NFC, bFr, "C_ActiverStatutNFC", "C_EnableNFCStatus", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_KEEPALIVE_PERIOD, bFr, "C_TrameDeViePeriode", "C_PeriodKeepAlive", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_CO2_THRESHOLD1, bFr, "C_CO2_Seuil1", "C_CO2_THRESHOLD1", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_CO2_THRESHOLD2, bFr, "C_CO2_Seuil2", "C_CO2_THRESHOLD2", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_SCHEDULE_JOIN_REQUEST, bFr, "C_DemandePlanifiee", "C_JoinRequest", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_LED_FUNCTION, bFr, "C_FonctionLED", "C_LEDFunction", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ATMO_CMD_AVERAGE_LEVEL, bFr, "C_NiveauIAQ", "C_IAQLevel", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_MEASURE_PERIOD, bFr, "C_PeriodeMesure", "C_JMeasurePeriod", DEVIO_DATA_BYTE);
	}
	if (model == MODEL_NEXELEC_INSAFE_PILOT || model == MODEL_NEXELEC_INSAFE_CARBON || model == MODEL_NEXELEC_INSAFE_CARBON_V2)
	{
		isblocDownlink = true;
		bool pilot =  model.find(MODEL_NEXELEC_INSAFE_PILOT) != std::string::npos;

		if(!pilot)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_8, bFr, "C_AlertesCO2_activer","SV_CO2Alerts_activate", DEVIO_DATA_BOOL);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_16, bFr, "C_Delta_Co2", "SV_Delta_Co2", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_22, bFr, "C_Altitude", "SV_Altitude", DEVIO_DATA_FLOAT);
		}

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_3, bFr, "C_Led_activer", "SV_Led_activate", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_4, bFr, "C_Bouton_activer","SV_Button_activate", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_5, bFr, "C_TempsReel_activer","SV_RealTime_activate", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_6, bFr, "C_Datalog_activer","SV_Datalog_activate", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_7, bFr, "C_AlertesTemp_activer","SV_TempAlerts_activate", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_9, bFr, "C_Trame_de_vie_activer","SV_KeepAlive_activate", DEVIO_DATA_BOOL);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_11, bFr, "C_Conf_datalog_decimation", "SV_Conf_datalog_decimation", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_12, bFr, "C_Conf_T_TH1", "SV_Conf_T_TH1", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_13, bFr, "C_Conf_T_TH2", "SV_Conf_T_TH2", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_14, bFr, "C_Delta_temperature","SV_Temperature_delta", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_15, bFr, "C_Delta_humidite","SV_Humidity_delta", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_ID_17, bFr, "C_Conf_periode_trame_de_vie","SV_Conf_keepAlive_period", DEVIO_DATA_BYTE);
		
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %20 %0).str(), bFr, "C_Periode1_active","SV_Period1_activate", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %20 %1).str(), bFr, "C_Heure_debut_periode1","SV_Start_time_period1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %20 %2).str(), bFr, "C_Duree_periode1","SV_Duration_period1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %21 %0).str(), bFr, "C_Periode2_active","SV_Period2_activate", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %21 %1).str(), bFr, "C_Heure_debut_periode2","SV_Start_time_period2", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %21 %2).str(), bFr, "C_Duree_periode2","SV_Duration_period2", DEVIO_DATA_BYTE);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %0).str(), bFr, "C_Conf_RTC_annee","SV_RTC_conf_year", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %1).str(), bFr, "C_Conf_RTC_mois","SV_RTC_conf_month", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %2).str(), bFr, "C_Conf_RTC_jours","SV_RTC_conf_day", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %3).str(), bFr, "C_Conf_RTC_heure","SV_RTC_conf_hours", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %4).str(), bFr, "C_Conf_RTC_minutes","SV_RTC_conf_minutes", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_NEXELEC_ID_x_y) %23 %5).str(), bFr, "C_Conf_RTC_secondes","SV_RTC_conf_seconds", DEVIO_DATA_BYTE);

		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr, "SendCommand","SendCommand",DEVIO_DATA_BOOL, "-TRGR");
	}
	if (model == MODEL_NEXELEC_FEEL || model == MODEL_NEXELEC_RISE || model == MODEL_NEXELEC_MOVE || model == MODEL_NEXELEC_SIGN)
	{
		isblocDownlink = true;
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_GET_CONFIGURATION, bFr, "C_LireConfiguration", "C_GetConfiguration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_LED, bFr, "C_ActiverLED", "C_EnableLED", DEVIO_DATA_BOOL); // ID 0X03
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_BUTTON, bFr, "C_ActiverBouton", "C_EnableButton", DEVIO_DATA_BOOL); // ID 0X04
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_PERIODIC_DATA_ENABLE, bFr, "C_ActiverDonneesPeriodiques", "C_EnablePeriodicData", DEVIO_DATA_BOOL); // ID 0X05
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_DELTA_TEMP, bFr, "C_DeltaTemperature", "C_DeltaTemperature", DEVIO_DATA_FLOAT); // ID 0X08
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_NFC, bFr, "C_ActiverStatutNFC", "C_EnableNFCStatus", DEVIO_DATA_BOOL); // ID 0X0A
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_DELTA_CO2, bFr,"C_DeltaCO2", "C_DeltaCO2", DEVIO_DATA_USHORT); // ID 0X10
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_CO2_MEDIUM_THRESHOLD, bFr, "C_CO2SeuilMoyen", "C_MediumCO2Threshold", DEVIO_DATA_USHORT); // ID 0X12
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_CO2_HIGHT_THRESHOLD, bFr, "C_CO2SeuilEleve", "C_HighCO2Threshold", DEVIO_DATA_USHORT); // ID 0X13
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_CO2_ENABLE, bFr, "C_ActiverCO2", "C_EnableCO2", DEVIO_DATA_BOOL); // ID 0X19
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_NETWORK_JOINT_TIME, bFr, "C_TempsConnexionReseau", "C_NetworkJoinTime", DEVIO_DATA_USHORT); // ID 0X1C
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_CO2_CALIBRATION, bFr, "C_CalibrationAutomatique", "C_AutomaticCalibration", DEVIO_DATA_USHORT); // ID 0X1D
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_HISTORICAL_TEMP_ENABLE, bFr, "C_ActiverHistoriqueTemp", "C_EnableHistoricalTemp", DEVIO_DATA_BOOL); // ID 0X28
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_HISTORICAL_HUM_ENABLE, bFr, "C_ActiverHistoriqueHum", "C_EnableHistoricalHum", DEVIO_DATA_BOOL); // ID 0X29
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_SOUND_VISUAL_SOURCE, bFr, "C_SourceSonorVisual", "C_SourceSoundVisual", DEVIO_DATA_BYTE); // ID 0X2D
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_ORANGE_LED_ENABLE, bFr, "C_ActiverLEDOrange", "C_EnableOrangeLED", DEVIO_DATA_BOOL); // ID 0X2E
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_MEASURE_PERIOD, bFr, "C_PeriodeMesure", "C_MeasurePeriod", DEVIO_DATA_BYTE); // ID 0X2F
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_DATA_PERIOD, bFr, "C_PeriodeDonnees", "C_DataPeriod", DEVIO_DATA_BYTE); // ID 0X49
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_REBOOT, bFr, "C_Redemarrage", "C_Reboot", DEVIO_DATA_BOOL); // ID 0X4A
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_FACTORY_CONF, bFr, "C_ConfUsine", "C_FactoryConf", DEVIO_DATA_BOOL); // ID 0X4B
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_PIR_SENSOR_ENABLE, bFr, "C_ActiverPIR", "C_EnablePIR", DEVIO_DATA_BOOL); // ID 0X54
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_LUMINOSITY_SENSOR_ENABLE, bFr, "C_ActiverLuminosite", "C_EnableLuminosity", DEVIO_DATA_BOOL); // ID 0X55
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_MICROPHONE_SENSOR_ENABLE, bFr, "C_ActiverMicrophone", "C_EnableMicrophone", DEVIO_DATA_BOOL); // ID 0X56
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_COV_SENSOR_ENABLE, bFr, "C_ActiverCOV", "C_EnableCOV", DEVIO_DATA_BOOL); // ID 0X57
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_LOCAL_STORAGE_ENABLE, bFr, "C_ActiverStockageLocal", "C_EnableLocalStorage", DEVIO_DATA_BOOL); // ID 0X58
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_CO2_CALIBRATION_ENABLE, bFr, "C_ActiverCalibrationAutomatique", "C_EnableAutomaticCalibration", DEVIO_DATA_BOOL); // ID 0X59
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_BUZZER_ENABLE, bFr, "C_ActiverNotificationBuzzer", "C_EnableBuzzer", DEVIO_DATA_BOOL); // ID 0X5A
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_BUZZER_CONFIRMATION_ENABLE, bFr, "C_ActiverConfirmationBuzzer", "C_EnableBuzzerConfirmation", DEVIO_DATA_BOOL); // ID 0X5B
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_HISTORICAL_CO2_ENABLE, bFr, "C_ActiverHistoriqueCO2", "C_EnableHistoricalCO2", DEVIO_DATA_BOOL); // ID 0X5C
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_DATALOG_RECORDS_NUMBER, bFr, "C_NumeroNouvelleMesure", "C_NumberNewMeasure", DEVIO_DATA_BYTE); // ID 0X5D
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_PERIOD_HISTORICAL_MESSAGE, bFr, "C_PeriodeTransmission", "C_NumberOfRecordsInADatalogMessage", DEVIO_DATA_USHORT); // ID 0X5E
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_NEXELEC_CMD_REP_NUMBER, bFr, "C_NumRpetitionMesures", "C_MeasurementRepetitionNbr", DEVIO_DATA_BYTE); // ID 0X5F

		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr, "SendCommand","SendCommand",DEVIO_DATA_BOOL, "-TRGR");
	}
	if(model == MODEL_ADEUNIS_MODBUS)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S300, bFr, "C_PeriodeTrameVie", "SV_KEEP_ALIVE", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S301, bFr, "C_PeriodeDP1", "SV_PERIOD_PD1", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S304, bFr, "C_CodePin", "SV_CODEPIN", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S306, bFr, "C_ModeFonctionmt", "SV_OPERATING_MOD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S308, bFr, "C_Activite_led", "SV_LED_ACTIVITY", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S320, bFr, "C_PeriodeAlarmes", "SV_ALARMS_PERIOD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S321, bFr, "C_ConfLaisonModbus", "SV_LINK_CONF_MODBUS", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S322, bFr, "C_TempsAlimChargeExterne", "SV_SUPPLY_TIME_EXT_LOAD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S323, bFr, "C_PeriodeDP2", "SV_PERIOD_PD2", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S324, bFr, "C_PeriodeDP3", "SV_PERIOD_PD3", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S325, bFr, "C_PeriodeDP4", "SV_PERIOD_PD4", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S326, bFr, "C_PeriodeDP5", "SV_PERIOD_PD5", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S327, bFr, "C_PeriodeDP6", "SV_PERIOD_PD6", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S329, bFr, "C_PeriodeRepAlarme", "SV_ALARM_REP_PERIOD", DEVIO_DATA_USHORT);
		
		// Periodic data registers
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S330, bFr, "C_DonneesPeriodiques1", "SV_PERIODIC_DATA1", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S331, bFr, "C_DonneesPeriodiques2", "SV_PERIODIC_DATA2", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S332, bFr, "C_DonneesPeriodiques3", "SV_PERIODIC_DATA3", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S333, bFr, "C_DonneesPeriodiques4", "SV_PERIODIC_DATA4", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S334, bFr, "C_DonneesPeriodiques5", "SV_PERIODIC_DATA5", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S335, bFr, "C_DonneesPeriodiques6", "SV_PERIODIC_DATA6", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S336, bFr, "C_DonneesPeriodiques7", "SV_PERIODIC_DATA7", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S337, bFr, "C_DonneesPeriodiques8", "SV_PERIODIC_DATA8", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S338, bFr, "C_DonneesPeriodiques9", "SV_PERIODIC_DATA9", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S339, bFr, "C_DonneesPeriodiques10", "SV_PERIODIC_DATA10", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S340, bFr, "C_DonneesPeriodiques11", "SV_PERIODIC_DATA11", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S341, bFr, "C_DonneesPeriodiques12", "SV_PERIODIC_DATA12", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S342, bFr, "C_DonneesPeriodiques13", "SV_PERIODIC_DATA13", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S343, bFr, "C_DonneesPeriodiques14", "SV_PERIODIC_DATA14", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S344, bFr, "C_DonneesPeriodiques15", "SV_PERIODIC_DATA15", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S345, bFr, "C_DonneesPeriodiques16", "SV_PERIODIC_DATA16", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S346, bFr, "C_DonneesPeriodiques17", "SV_PERIODIC_DATA17", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S347, bFr, "C_DonneesPeriodiques18", "SV_PERIODIC_DATA18", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S348, bFr, "C_DonneesPeriodiques19", "SV_PERIODIC_DATA19", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S349, bFr, "C_DonneesPeriodiques20", "SV_PERIODIC_DATA20", DEVIO_DATA_UINT);
		
		// Alarm registers
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S350, bFr, "C_Conf_Alarm_1", "SV_ALARM1_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S351, bFr, "C_AlarmHaut_1", "SV_ALARM1_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S352, bFr, "C_AlarmHysterHaut_1", "SV_ALARM1_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S353, bFr, "C_AlarmBas_1", "SV_ALARM1_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S354, bFr, "C_AlarmHysterHaut_1", "SV_ALARM1_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S355, bFr, "C_Conf_Alarm_2", "SV_ALARM2_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S356, bFr, "C_AlarmHaut_2", "SV_ALARM2_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S357, bFr, "C_AlarmHysterHaut_2", "SV_ALARM2_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S358, bFr, "C_AlarmBas_2", "SV_ALARM2_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S359, bFr, "C_AlarmHysterHaut_2", "SV_ALARM2_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S360, bFr, "C_Conf_Alarm_3", "SV_ALARM3_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S361, bFr, "C_AlarmHaut_3", "SV_ALARM3_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S362, bFr, "C_AlarmHysterHaut_3", "SV_ALARM3_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S363, bFr, "C_AlarmBas_3", "SV_ALARM3_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S364, bFr, "C_AlarmHysterHaut_3", "SV_ALARM3_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S365, bFr, "C_Conf_Alarm_4", "SV_ALARM4_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S366, bFr, "C_AlarmHaut_4", "SV_ALARM4_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S367, bFr, "C_AlarmHysterHaut_4", "SV_ALARM4_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S368, bFr, "C_AlarmBas_4", "SV_ALARM4_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S369, bFr, "C_AlarmHysterHaut_4", "SV_ALARM4_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S370, bFr, "C_Conf_Alarm_5", "SV_ALARM5_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S371, bFr, "C_AlarmHaut_5", "SV_ALARM5_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S372, bFr, "C_AlarmHysterHaut_5", "SV_ALARM5_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S373, bFr, "C_AlarmBas_5", "SV_ALARM6_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S374, bFr, "C_AlarmHysterHaut_5", "SV_ALARM5_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S375, bFr, "C_Conf_Alarm_6", "SV_ALARM6_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S376, bFr, "C_AlarmHaut_6", "SV_ALARM6_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S377, bFr, "C_AlarmHysterHaut_6", "SV_ALARM6_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S378, bFr, "C_AlarmBas_6", "SV_ALARM6_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S379, bFr, "C_AlarmHysterHaut_6", "SV_ALARM6_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S380, bFr, "C_Conf_Alarm_7", "SV_ALARM7_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S381, bFr, "C_AlarmHaut_7", "SV_ALARM7_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S382, bFr, "C_AlarmHysterHaut_7", "SV_ALARM7_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S383, bFr, "C_AlarmBas_7", "SV_ALARM7_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S384, bFr, "C_AlarmHysterHaut_7", "SV_ALARM7_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S385, bFr, "C_Conf_Alarm_8", "SV_ALARM8_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S386, bFr, "C_AlarmHaut_8", "SV_ALARM8_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S387, bFr, "C_AlarmHysterHaut_8", "SV_ALARM8_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S388, bFr, "C_AlarmBas_8", "SV_ALARM8_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S389, bFr, "C_AlarmHysterHaut_8", "SV_ALARM8_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S390, bFr, "C_Conf_Alarm_9", "SV_ALARM9_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S391, bFr, "C_AlarmHaut_9", "SV_ALARM9_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S392, bFr, "C_AlarmHysterHaut_9", "SV_ALARM9_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S393, bFr, "C_AlarmBas_9", "SV_ALARM9_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S394, bFr, "C_AlarmHysterHaut_9", "SV_ALARM9_HYSTER_LOW", DEVIO_DATA_USHORT);

		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S395, bFr, "C_Conf_Alarm_10", "SV_ALARM10_CONF", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S396, bFr, "C_AlarmHaut_10", "SV_ALARM10_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S397, bFr, "C_AlarmHysterHaut_10", "SV_ALARM10_HYSTER_HIGH", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S398, bFr, "C_AlarmBas_10", "SV_ALARM10_LOW", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ADEUNIS_REG_S399, bFr, "C_AlarmHysterHaut_10", "SV_ALARM10_HYSTER_LOW", DEVIO_DATA_USHORT);

		if (m_interface != "sigfox")
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SEND_COMMAND, bFr, "SendCommand","SendCommand",DEVIO_DATA_BOOL, "-TRGR");

		isblocDownlink = true;
	}
	if(model == MODEL_SENSUS_POLLUTHERM)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_READ_INTERVAL_TIMER, bFr, "C_m_intervalle_lecture", "SV_READ_INTERVAL_TIMER", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CONFIG_REQUEST, bFr, "C_demande_configuration", "SV_CONFIG_REQUEST", DEVIO_DATA_BOOL);
		isblocDownlink = true;
	}
	if(model == MODEL_ACW_V3_MR4 || model == MODEL_ACW_V3_TMxP)
	{
		// Configuration de l’anti-rebond.
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ANTI_REBOUND, bFr, "PARAM anti_rebond", "PARAM anti_rebound", DEVIO_DATA_USHORT);
	}
	if(model == MODEL_ACW_V3_MR4)
	{	
		// Configuration des entrées - 4 entrées numériques avec détection sur front ou comptage d’impulsions.
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %1).str(), bFr, "PARAM Front declenchement TOR1", "PARAM TRIGGER EDGE TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %1).str(), bFr, "PARAM Resistance tirage TOR1", "PARAM DRAW RESISTANCE TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_INPUT_MODE_TORx) %1).str(), bFr, "PARAM Mode entree TOR1", "PARAM INPUT MODE TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %2).str(), bFr, "PARAM Front declenchement TOR2", "PARAM TRIGGER EDGE TOR2", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %2).str(), bFr, "PARAM Resistance tirage TOR2", "PARAM DRAW RESISTANCE TOR2", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_INPUT_MODE_TORx) %2).str(), bFr, "PARAM Mode entree TOR2", "PARAM INPUT MODE TOR2", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %3).str(), bFr, "PARAM Front declenchement TOR3", "PARAM TRIGGER EDGE TOR3", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %3).str(), bFr, "PARAM Resistance tirage TOR3", "PARAM DRAW RESISTANCE TOR3", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_INPUT_MODE_TORx) %3).str(), bFr, "PARAM Mode entree TOR3", "PARAM INPUT MODE TOR3", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %4).str(), bFr, "PARAM Front declenchement TOR4", "PARAM TRIGGER EDGE TOR4", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %4).str(), bFr, "PARAM Resistance tirage TOR4", "PARAM DRAW RESISTANCE TOR4", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_INPUT_MODE_TORx) %4).str(), bFr, "PARAM Mode entree TOR4", "PARAM INPUT MODE TOR4", DEVIO_DATA_BYTE);
		// Configuration du seuil des compteurs.
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_THRESHOLD_IDXx) %1).str(), bFr, "PARAM Conf_seuil_IDX1", "PARAM Conf_threshold_IDX1", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_THRESHOLD_IDXx) %2).str(), bFr, "PARAM Conf_seuil_IDX2", "PARAM Conf_threshold_IDX2", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_THRESHOLD_IDXx) %3).str(), bFr, "PARAM Conf_seuil_IDX3", "PARAM Conf_threshold_IDX3", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_THRESHOLD_IDXx) %4).str(), bFr, "PARAM Conf_seuil_IDX4", "PARAM Conf_threshold_IDX4", DEVIO_DATA_UINT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx) %1).str(), bFr, "PARAM Activer_seuil_IDX1", "PARAM Activate_threshold_IDX1",DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx) %2).str(), bFr, "PARAM Activer_seuil_IDX2", "PARAM Activate_threshold_IDX2",DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx) %3).str(), bFr, "PARAM Activer_seuil_IDX3", "PARAM Activate_threshold_IDX3",DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx) %4).str(), bFr, "PARAM Activer_seuil_IDX4", "PARAM Activate_threshold_IDX4",DEVIO_DATA_BOOL);
		isblocDownlink = true;
	}
	if(model == MODEL_ACW_V3_THAQ)
	{
		// Activating sensors
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_TEMP_HR, bFr, "PARAM Activer TEMP_HR", "PARAM Enable TEMP_HR", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_VOC, bFr, "PARAM Activer COV", "PARAM Enable VOC", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_CO2, bFr, "PARAM Activer CO2", "PARAM Enable CO2", DEVIO_DATA_BOOL);
		// Configuring thresholds
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_LOWTHRESHOLD, bFr, "PARAM Seuil TEMP bas", "PARAM TEMP LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HR_LOWTHRESHOLD, bFr, "PARAM Seuil RH bas", "PARAM HR LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_VOC_LOWTHRESHOLD, bFr, "PARAM Seuil COV bas", "PARAM VOC LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_LOWTHRESHOLD, bFr, "PARAM Seuil CO2 bas", "PARAM CO2 LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_HIGHTHRESHOLD, bFr, "PARAM Seuil TEMP haut", "PARAM TEMP HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HR_HIGHTHRESHOLD, bFr, "PARAM Seuil RH haut", "PARAM HR HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_VOC_HIGHTHRESHOLD, bFr, "PARAM Seuil COV haut", "PARAM VOC HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_HIGHTHRESHOLD, bFr, "PARAM Seuil CO2 haut", "PARAM CO2 HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_HYSTERESIS, bFr, "PARAM Hysteresis TEMP", "PARAM TEMP HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HR_HYSTERESIS, bFr, "PARAM Hysteresis RH", "PARAM HR HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_VOC_HYSTERESIS, bFr, "PARAM Hysteresis COV", "PARAM VOC HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_HYSTERESIS, bFr, "PARAM Hysteresis CO2", "PARAM CO2 HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_TRIGGER_DURATION, bFr, "PARAM Duree decl alert TEMP", "PARAM TEMP ALERT TRIGGER_DURATION", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HR_TRIGGER_DURATION, bFr, "PARAM Duree decl alert RH", "PARAM HR TRIGGER_DATE", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_VOC_TRIGGER_DURATION, bFr, "PARAM Duree decl alert COV", "PARAM VOC ALERT TRIGGER_DURATION", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_TRIGGER_DURATION, bFr, "PARAM Duree decl alert CO2", "PARAM CO2 ALERT TRIGGER_DURATION", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_TXTHRESHOLD, bFr, "PARAM TX seuil TEMP", "PARAM TEMP TXTHRESHOLD", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_HR_TXTHRESHOLD, bFr, "PARAM TX seuil RH", "PARAM HR TXTHRESHOLD", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_VOC_TXTHRESHOLD, bFr, "PARAM TX seuil COV", "PARAM VOC TXTHRESHOLD", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_TXTHRESHOLD, bFr, "PARAM TX seuil CO2", "PARAM CO2 TXTHRESHOLD", DEVIO_DATA_BYTE);
		// Configuring Temperature Compensation
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_OFFSET, bFr, "PARAM Offset temp", "PARAM TEMP_OFFSET", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_COEFF, bFr, "PARAM Coeff temp", "PARAM TEMP_COEFF", DEVIO_DATA_FLOAT);
		// Altitude Setup (CO2 Sensor Compensation)
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_CO2_ALTITUDE, bFr, "PARAM Altitude CO2", "PARAM CO2_ALTITUDE", DEVIO_DATA_USHORT);
		// Configuration of the air quality indicator
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_AIR_QUALITY, bFr, "PARAM Qualite air", "PARAM AIR_QUALITY", DEVIO_DATA_BOOL);
		// Configuring LED Indicator Thresholds
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_LED_GY_THRESHOLD, bFr, "PARAM Seuil VJ", "PARAM GY_THRESHOLD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_LED_YO_THRESHOLD, bFr, "PARAM Seuil JO", "PARAM YO_THRESHOLD", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_LED_OR_THRESHOLD, bFr, "PARAM Seuil OR", "PARAM OR_THRESHOLD", DEVIO_DATA_USHORT);
		// Configuring night mode
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_START_NIGHT_MODE, bFr, "PARAM Depart mode nuit", "PARAM START_NIGHT_MODE", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_END_NIGHT_MODE, bFr, "PARAM Fin mode nuit", "PARAM END_NIGHT_MODE", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_NIGHT_MODE, bFr, "PARAM Activer mode nuit", "PARAM ENABLE_NIGHT_MODE", DEVIO_DATA_BOOL);
		isblocDownlink = true;
	}
	if(model == MODEL_ACW_V3_TMxP)
	{
		// Number of probes
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLED_PROBES, bFr, "PARAM Nombre sondes actives", "PARAM Active Probes number", DEVIO_DATA_BYTE);
		// Type of probes
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_PROBE_TYPE, bFr, "PARAM Type sonde1", "PARAM Probe1 type", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_PROBE2_TYPE, bFr, "PARAM Type sonde2", "PARAM Probe2 type", DEVIO_DATA_BYTE);
		// Configuring thresholds
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_LOWTHRESHOLD, bFr, "PARAM Seuil bas TEMP", "PARAM TEMP LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP2_LOWTHRESHOLD, bFr, "PARAM Seuil bas TEMP2", "PARAM TEMP2 LOWTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_HIGHTHRESHOLD, bFr, "PARAM Seuil haut TEMP", "PARAM TEMP HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP2_HIGHTHRESHOLD, bFr, "PARAM Seuil haut TEMP2", "PARAM TEMP2 HIGHTHRESHOLD", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_HYSTERESIS, bFr, "PARAM Hysteresis TEMP", "PARAM TEMP HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP2_HYSTERESIS, bFr, "PARAM Hysteresis TEMP2", "PARAM TEMP2 HYSTERESIS", DEVIO_DATA_FLOAT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP_TRIGGER_DURATION, bFr, "PARAM Duree decl alert TEMP", "PARAM TEMP ALERT TRIGGER_DURATION", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_TEMP2_TRIGGER_DURATION, bFr, "PARAM Duree decl alert TEMP2", "PARAM TEMP2 ALERT TRIGGER_DURATION", DEVIO_DATA_BYTE);
		// Configuring Input - une entrée numérique configurable en comptage ou détection de changement d’état.
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %1).str(), bFr, "PARAM Front declenchement TOR1", "PARAM TRIGGER EDGE TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %1).str(), bFr, "PARAM Resistance tirage TOR1", "PARAM DRAW RESISTANCE TOR1", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, (boost::format(ADD_PARAM_INPUT_MODE_TORx) %1).str(), bFr, "PARAM Mode entree TOR1", "PARAM INPUT MODE TOR1", DEVIO_DATA_BYTE);
		isblocDownlink = true;
	}
	if (model == MODEL_SMILIO_Action_RC1 || model == MODEL_SMILIO_Action_RC2 || model == MODEL_SMILIO_Action_RC3)
	{	
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_dtx, bFr, "W_CFG_dtx", "W_CFG_dtx", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_tpb, bFr, "W_CFG_tpb", "W_CFG_tpb", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_tpbq, bFr, "W_CFG_tpbq", "W_CFG_tpbq", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_csc, bFr, "W_CFG_csc", "W_CFG_csc", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_eat, bFr, "W_CFG_eat", "W_CFG_eat", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_rnm, bFr, "W_CFG_rnm", "W_CFG_rnm", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_Lwf, bFr, "W_CFG_Lwf", "W_CFG_Lwf", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_a, bFr, "W_CFG_a", "W_CFG_a", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_b, bFr, "W_CFG_b", "W_CFG_b", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_c, bFr, "W_CFG_c", "W_CFG_c", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_d, bFr, "W_CFG_d", "W_CFG_d", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_SMILIO_W_CFG_e, bFr, "W_CFG_e", "W_CFG_e", DEVIO_DATA_BOOL);
		isblocDownlink = true;
	}
	if (model == MODEL_ENLESS_LORAWAN_600_021 ||
		model == MODEL_ENLESS_LORAWAN_600_022 ||
		model == MODEL_ENLESS_LORAWAN_600_023 ||
		model == MODEL_ENLESS_LORAWAN_600_031 ||
		model == MODEL_ENLESS_LORAWAN_600_036 ||
		model == MODEL_ENLESS_LORAWAN_600_037 ||
		model == MODEL_ENLESS_LORAWAN_600_038 ||
		model == MODEL_ENLESS_LORAWAN_600_039 ||
		model == MODEL_ENLESS_LORAWAN_600_232 ||
		model == MODEL_ENLESS_LORAWAN_600_035 ||
		model == MODEL_ENLESS_LORAWAN_600_034 ||
		model == MODEL_ENLESS_LORAWAN_600_032 ||
		model == MODEL_ENLESS_LORAWAN_600_033 ||
		model == MODEL_ENLESS_LORAWAN_600_233)
	{
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_RE_Tx_Time, bFr, "P_Periodicite", "W_Periodicity", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Re_Tx_retries, bFr, "P_tentatives", "W_retries", DEVIO_DATA_BOOL);
		//insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_TWU_Period, bFr, "P_TWU", "W_TWU", DEVIO_DATA_USHORT); //not used.
		if (model == MODEL_ENLESS_LORAWAN_600_021 || model == MODEL_ENLESS_LORAWAN_600_022 || model == MODEL_ENLESS_LORAWAN_600_023 ||
			model == MODEL_ENLESS_LORAWAN_600_031 || model == MODEL_ENLESS_LORAWAN_600_232 || model == MODEL_ENLESS_LORAWAN_600_034 ||
			model == MODEL_ENLESS_LORAWAN_600_032 || model == MODEL_ENLESS_LORAWAN_600_033 || model == MODEL_ENLESS_LORAWAN_600_233)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_TEMP_HI, bFr, "P_TemperatureHaute", "W_HighTemperature", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_TEMP_LO, bFr, "P_TemperatureBasse", "W_LowTemperature", DEVIO_DATA_FLOAT);
		}
		if (model == MODEL_ENLESS_LORAWAN_600_021 || model == MODEL_ENLESS_LORAWAN_600_022 || model == MODEL_ENLESS_LORAWAN_600_023 ||
			model == MODEL_ENLESS_LORAWAN_600_034)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_HUM_HI, bFr, "P_HumiditeHaute", "W_HighHumidity", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_HUM_LO, bFr, "P_HumiditeBasse", "W_LowHumidite", DEVIO_DATA_FLOAT);
		}
		if ( model == MODEL_ENLESS_LORAWAN_600_022 || model == MODEL_ENLESS_LORAWAN_600_023 )
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_VOC_HI, bFr, "P_VOCHaut", "W_HighVOC", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_VOC_LO, bFr, "P_VOCBas", "W_LowVOC", DEVIO_DATA_USHORT);
		}
		if ( model == MODEL_ENLESS_LORAWAN_600_023)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_CO2_HI, bFr, "P_CO2Haut", "W_HighCO2", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_CO2_LO, bFr, "P_CO2Bas", "W_LowCO2", DEVIO_DATA_USHORT);
		}
		if ( model == MODEL_ENLESS_LORAWAN_600_232 || model == MODEL_ENLESS_LORAWAN_600_233)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_TEMP2_HI, bFr, "P_Temperature2Haute", "W_HighTemperature2", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_TEMP2_LO, bFr, "P_Temperature2Basse", "W_LowTemperature2", DEVIO_DATA_FLOAT);
		}
		if (model == MODEL_ENLESS_LORAWAN_600_035)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_4_20_ma_HI, bFr, "P_4_20_ma_Haut", "W_High_4_20_ma", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_4_20_ma_LO, bFr, "P_4_20_ma_Bas", "W_Low_4_20_ma", DEVIO_DATA_FLOAT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Loop_Power, bFr, "P_PuissanceDeBoucle", "W_LoopPower", DEVIO_DATA_USHORT);
		}
		if (model == MODEL_ENLESS_LORAWAN_600_036 || model == MODEL_ENLESS_LORAWAN_600_037)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_HiFlow, bFr, "P_DebitHaut_CH1", "W_CH1_HighFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_LoFlow, bFr, "P_DebitBas_CH1", "W_CH1_LowFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_FlowTime, bFr, "P_DureeDebit_CH1", "W_CH1_FlowTime", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_LeakThreshold, bFr, "P_SeuilFuite_CH1", "W_CH1_LeakThreshold", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_HiFlow, bFr, "P_DebitHaut_CH2", "W_CH2_HighFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_LoFlow, bFr, "P_DebitBas_CH2", "W_CH2_LowFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_FlowTime, bFr, "P_DureeDebit_CH2", "W_CH2_FlowTime", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_LeakThreshold, bFr, "P_SeuilFuite_CH2", "W_CH2_LeakThreshold", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_HiFlow, bFr, "P_DebitHaut_OC", "W_OC_HighFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_LoFlow, bFr, "P_DebitBas_OC", "W_OC_LowFlow", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_FlowTime, bFr, "P_DureeDebit_OC", "W_OC_FlowTime", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_LeakThreshold, bFr, "P_SeuilFuite_OC", "W_OC_LeakThreshold", DEVIO_DATA_USHORT);
		}
		if (model == MODEL_ENLESS_LORAWAN_600_039)
		{
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Input1_delay_before_Tx, bFr, "P_CH1_Delai", "W_CH1_Delay", DEVIO_DATA_USHORT);
			insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_ENLESS_LORAWAN_PARAM_Input2_delay_before_Tx, bFr, "P_CH2_Delai", "W_CH2_Delay", DEVIO_DATA_USHORT);
		}
		isblocDownlink = true;
	}
	if(model == MODEL_SOFREL_IOT_SENSOR_TEMP || model == MODEL_SOFREL_IOT_SENSOR_TEMP_S ||
		model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR || model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S ||
		model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		// DEMANDE DE REMONTEE DE CONFIGURATION LORAWAN
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_ALARMS_ACKNOWLEDGMENT, bFr, "CMD Obtenir AquittementAlarms", "CMD Get AlarmsAcknowlegment", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_COMMUNICATION_PERIOD, bFr, "CMD Obtenir PeriodeCommunication", "CMD Get CommunicationPeriod", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_LORAWAN_PARAMETERS, bFr, "CMD Obtenir ParametresLorawan", "CMD Get LorawanParameters", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_LORA_APPNONCE, bFr, "CMD Obtenir LoraAppnonce", "CMD Get LoraAppnonce", DEVIO_DATA_BOOL);
		// DEMANDE DE REMONTEE DE CONFIGURATION DES MESURES
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_BAT_CONFIGURATION, bFr, "CMD Obtenir ConfigurationBatterie", "CMD Get BatteryConfiguration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_TEMP_CONFIGURATION, bFr, "CMD Obtenir ConfigurationTemp", "CMD Get TempConfiguration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_MOTION_CONFIGURATION, bFr, "CMD Obtenir ConfigurationMouvement", "CMD Get MotionConfiguration", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_MEASURE_PERIOD, bFr, "CMD Obtenir PeriodeMesure", "CMD Get MeasurePeriod", DEVIO_DATA_BOOL);
		// DEMANDE DE REMONTEE DES VERSIONS DU PRODUIT
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_SOFTWARE_VERSION, bFr, "CMD Obtenir VersionSoftware", "CMD Get SoftwareVersion", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_SBSFU_VERSION, bFr, "CMD Obtenir VersionSBSFU", "CMD Get SBSFUVersion", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_STACK_BLEU_VERSION, bFr, "CMD Obtenir VesrionStackBluetooth", "CMD Get StackBluetoothVersion", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_FRAME_PROTOCOL_VERSION, bFr, "CMD Obtenir VersionProtocoleTrame", "CMD Get FrameProtocolVersion", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_BLEU_PROTOCOL_VERSION, bFr, "CMD Obtenir VersionProtocoleBluetooth", "CMD Get BluetoothProtocolVersion", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_HARDWARE_VERSION, bFr, "CMD Obtenir VersionHardware", "CMD Get HardwareVersion", DEVIO_DATA_BOOL);
		// ACTIVATION DETECTION DE MOUVEMENT
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_MOT_ENABLE, bFr, "PARAM MOT_Activation", "PARAM MOT_Enabling", DEVIO_DATA_BOOL);
		// DEMANDE DE REMONTEE DU CALENDRIER
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_TIME_CHANGE, bFr, "CMD Obtenir ChangementHeure", "CMD Get TimeChange", DEVIO_DATA_BOOL);
		// CONFIGURATION DES CAPTEURS - seuil d’alarme température
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_LOWTHRESHOLD_VALUE, bFr, "PARAM Temp_ValeurSeuilBas", "PARAM Temp_LowThresholdValue", DEVIO_DATA_DOUBLE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_HIGHTHRESHOLD_VALUE, bFr, "PARAM Temp_ValeurSeuilHaut", "PARAM Temp_HighThresholdValue", DEVIO_DATA_DOUBLE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_HYSTERESIS, bFr, "PARAM Temp_Hysteresis", "PARAM Temp_Hysteresis", DEVIO_DATA_FLOAT);	
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_MEASURE_PERIOD, bFr, "PARAM Temp_PeriodeMesure", "PARAM Temp_MeasurePeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_ENABLE, bFr, "PARAM Temp_Activation", "PARAM Temp_Enabling", DEVIO_DATA_BOOL); // ACTIVATION DES MESURES								
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_TEMP_ENABLE_ALARM, bFr, "PARAM Temp_ActivationAlarme", "PARAM Temp_EnablingAlarm", DEVIO_DATA_BOOL); // ACTIVATION DES ALARMES
		// PERIODE D’ENVOI DES MESSAGES LORAWAN
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_MESSAGE_PERIOD_H, bFr, "PARAM PeriodMessage H", "PARAM MessagePeriod H", DEVIO_DATA_BYTE);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_MESSAGE_PERIOD_M, bFr, "PARAM PeriodMessage M", "PARAM MessagePeriod M", DEVIO_DATA_USHORT);	
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_MESSAGE_PERIOD_M_4, bFr, "PARAM PeriodMessage M_4", "PARAM MessagePeriod M_4", DEVIO_DATA_USHORT);
		// ACTIVATION DE L‘ACQUITTEMENT DES ALARMES
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ALARMS_ACKNOWLEDGMENT, bFr, "PARAM AquittementAlarmes", "PARAM AlarmsAcknowlegment", DEVIO_DATA_BOOL);
		// FREQUENCE D’APPAIRAGE
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_PAIRING_FREQUENCY, bFr, "PARAM FrequenceAppairage", "PARAM PairingFrequency", DEVIO_DATA_UINT);
		// FACTEUR DE PONDERATION
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_WEIGHTHING_FACTOR, bFr, "PARAM FacteurPonderation", "PARAM WeghthingFactor", DEVIO_DATA_USHORT);
		// ACTIVATION DE LA PRISE DE MESURE
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_MEASUREMENT, bFr, "PARAM ActivationMesure", "PARAM MeasurementActivation", DEVIO_DATA_BOOL);
		// CONFIGURATION DES CAPTEURS - seuil d’alarme batterie faible, période de mesure
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_MEASURE_PERIOD, bFr, "PARAM PeriodeMesure", "PARAM MeasurePeriod", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_BATTERY_THRESHOLD, bFr, "PARAM SeuilAlarmBatterie", "PARAM BatteryThreshold", DEVIO_DATA_BYTE);
		// CALENDRIER
		// CHANGEMENT D’HEURE (ETE/HIVER)
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_ENABLE_TIME_CHANGE, bFr, "PARAM ActivationChangementHeure", "PARAM EnablingTimeChange", DEVIO_DATA_BOOL);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_DEFAULT_TIME, bFr, "PARAM HeureDefaut", "PARAM DefaultTime", DEVIO_DATA_BOOL);
		isblocDownlink = true;
	}

	if(model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR || model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S ||
		model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		// DEMANDE DE REMONTEE DE CONFIGURATION DES MESURES
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_HR_CONFIGURATION, bFr, "CMD Obtenir ConfigurationHum", "CMD Get HumConfiguration", DEVIO_DATA_BOOL);
		// CONFIGURATION DES CAPTEURS - seuil d’alarme HUM
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_HR_LOWTHRESHOLD_VALUE, bFr, "PARAM HR_ValeurSeuilBas", "PARAM HR_LowThresholdValue", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_HR_HIGHTHRESHOLD_VALUE, bFr, "PARAM HR_ValeurSeuilHaut", "PARAM HR_HighThresholdValue", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_HR_HYSTERESIS, bFr, "PARAM HR_Hysteresis", "PARAM HR_Hysteresis", DEVIO_DATA_USHORT);				
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_HR_ENABLE, bFr, "PARAM HR_Activation", "PARAM HR_Enabling", DEVIO_DATA_BOOL); // ACTIVATION DES MESURES						
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_HR_ENABLE_ALARM, bFr, "PARAM HR_ActivationAlarme", "PARAM HR_EnablingAlarm", DEVIO_DATA_BOOL); // ACTIVATION DES ALARMES
	}

	if(model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		// DEMANDE DE REMONTEE DE CONFIGURATION DES MESURES
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_CMD_GET_CO2_CONFIGURATION, bFr, "CMD Obtenir ConfigurationCO2", "CMD Get CO2Configuration", DEVIO_DATA_BOOL);
		// CONFIGURATION DES CAPTEURS - seuil d’alarme CO2
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_AVERAGETHRESHOLD_VALUE, bFr, "PARAM Co2_ValeurSeuilMoyen", "PARAM Co2_AverageThresholdValue", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_HIGHTHRESHOLD_VALUE, bFr, "PARAM Co2_ValeurSeuilHaut", "PARAM Co2_HighThresholdValue", DEVIO_DATA_USHORT);
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_HYSTERESIS, bFr, "PARAM Co2_Hysteresis", "PARAM Co2_Hysteresis", DEVIO_DATA_USHORT);					
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_ENABLE, bFr, "PARAM Co2_Activation", "PARAM Co2_Enabling", DEVIO_DATA_BOOL); // ACTIVATION DES MESURES						
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_ENABLE_ALARM, bFr, "PARAM Co2_ActivationAlarme", "PARAM Co2_EnablingAlarm", DEVIO_DATA_BOOL);	 // ACTIVATION DES ALARMES						
		insertDataToDownlinkBloc(downlink, prefix, addressPrefix, ADD_PARAM_SOF_CO2_ENABLE_LED, bFr, "PARAM Co2_ActivationLed", "PARAM Co2_EnablingLed", DEVIO_DATA_BOOL); // ACTIVATION DE LA LED
	}
}
}}

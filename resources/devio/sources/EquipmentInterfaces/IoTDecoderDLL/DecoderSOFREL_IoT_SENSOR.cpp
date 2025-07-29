//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4005 4231 4244 4275 4786 4251)
#endif

#include "DecoderSOFREL_IoT_SENSOR.h"
#include "SOFREL.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
#include <DevIOKitParameter.h>

//Cryptopp
#include "cmac.h"
#include "aes.h"

#include "bitset"


namespace DevIO { namespace IoT {

DevIOParameterDescription sofrelParametersDescription[] = {
	{ 0,"-KEY" }};
DevIOParameters sofrelParameters( sizeof(sofrelParametersDescription) / sizeof(sofrelParametersDescription[0]), sofrelParametersDescription );

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderSOFREL_IoT_SENSOR::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}
	
	// Common Data
	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);
	COPY_FIELD(Kind);
	COPY_FIELD(HashAlarm);
	// Keep Alive
	COPY_FIELD(MajorSoftwareVersion);
	COPY_FIELD(MinorSoftwareVersion);
	COPY_FIELD(RevisionSoftwareVersion);
	COPY_FIELD(MajorSBSFUVersion);
	COPY_FIELD(MinorSBSFUVersion);
	COPY_FIELD(RevisionSBSFUVersion);
	COPY_FIELD(MajorStackBleutoothVersion);
	COPY_FIELD(MinorStackBleutoothVersion);
	COPY_FIELD(RevisionStackBleutoothVersion);
	COPY_FIELD(BatteryLevel);
	COPY_FIELD(RAMError);
	COPY_FIELD(BatteryError);
	COPY_FIELD(BluetoothCommError);
	COPY_FIELD(LoRaWANCommError);
	COPY_FIELD(TemperatureSensorError); 
	COPY_FIELD(HumSensorError); 
	COPY_FIELD(AccelerometerError);
	COPY_FIELD(WatchdogError); 
	COPY_FIELD(Co2Error); 
	COPY_FIELD(ExternalFlashMemoryError);
	COPY_FIELD(InternalFlashMemoryError);
	COPY_FIELD(SleepMode);
	COPY_FIELD(ReferenceTemp);
	COPY_FIELD(TrameRevisionNumber);
	// ERROR
	COPY_FIELD(LowBattery);
	COPY_FIELD(TempHighThreshold);
	COPY_FIELD(TempLowThreshold);
	COPY_FIELD(HRHighThreshold);
	COPY_FIELD(HRLowThreshold);
	COPY_FIELD(Co2HighThreshold);
	COPY_FIELD(Co2LowThreshold);
	COPY_FIELD(MotionDetection);
	// CONF
	COPY_FIELD(BatteryThreshold);
	COPY_FIELD(TempHighThresholdValue);
	COPY_FIELD(TempLowThresholdValue);
	COPY_FIELD(TempHysteresis);
	COPY_FIELD(TempActivation);
	COPY_FIELD(TempAlarmActivation);
	COPY_FIELD(HRHighThresholdValue);
	COPY_FIELD(HRLowThresholdValue);
	COPY_FIELD(HRHysteresis);
	COPY_FIELD(HRActivation);
	COPY_FIELD(HRAlarmActivation);
	COPY_FIELD(Co2HighThresholdValue);
	COPY_FIELD(Co2AverageThresholdValue);
	COPY_FIELD(Co2Hysteresis);
	COPY_FIELD(Co2Activation);
	COPY_FIELD(Co2AlarmActivation);
	COPY_FIELD(Co2LedActivation);
	COPY_FIELD(MotionActivation);
	COPY_FIELD(MotionAlarmActivation);
	COPY_FIELD(BleutoothRevisionNumber);
	COPY_FIELD(MeasurePeriod);
	COPY_FIELD(AlarmsAcknowlegment);
	COPY_FIELD(EnablingTimeChange);
	COPY_FIELD(DefaultTime);
	COPY_FIELD(CommunicationPeriod);
	COPY_FIELD(PairingFrequency);
	COPY_FIELD(WeghthingFactor);
	COPY_FIELD(LoraAppnonce);
	// DATA
	bool periodicDone = false;
	for (PeriodicDataMapTemp::const_iterator it = msgData.periodicTemp.begin(); it != msgData.periodicTemp.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTemp[it->first]) )
		{
			if( !periodicDone && !periodicTemp[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTemp[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapHum::const_iterator it = msgData.periodicHum.begin(); it != msgData.periodicHum.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicHum[it->first]) )
		{
			if( !periodicDone && !periodicHum[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicHum[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCO2::const_iterator it = msgData.periodicCO2.begin(); it != msgData.periodicCO2.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCO2[it->first]) )
		{
			if( !periodicDone && !periodicCO2[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCO2[it->first] = it->second;
		}
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderSOFREL_IoT_SENSOR::DecoderSOFREL_IoT_SENSOR(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, const std::string& parametres)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
	, m_parametres(parametres)
{
}
//Decoder le message
void DecoderSOFREL_IoT_SENSOR::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderSOFREL_IoT_SENSOR::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderSOFREL_IoT_SENSOR::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderSOFREL_IoT_SENSOR::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderSOFREL_IoT_SENSOR::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderSOFREL_IoT_SENSOR::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderSOFREL_IoT_SENSOR::cmacHashEncryption(std::string& cleartext, std::string hash, std::string& key)
{	
	try
	{
		std::vector<byte> k = HexStringToBytes(key);
		std::vector<byte> c = HexStringToBytes(cleartext);

		CryptoPP::byte mac[CryptoPP::AES::DEFAULT_KEYLENGTH];
		CryptoPP::CMAC<CryptoPP::AES> encryption;
		encryption.SetKey(&k[0], k.size());
		encryption.Update(&c[0], c.size());
		encryption.Final(mac);

		std::stringstream encoded;
		for( size_t i = 0; i < CryptoPP::AES::DEFAULT_KEYLENGTH; i++ )
			encoded << std::hex << std::uppercase << std::setfill('0') << std::setw(2) << (0xFF & static_cast<CryptoPP::byte>(mac[i]));

		// Les 4 premiers octets (MSB) résultants du hachage sont utilisés comme hash et sont ajoutés à la fin du message
		std::string encrypted = encoded.str().substr(0, 8);
		std::transform(hash.begin(), hash.end(), hash.begin(), ::toupper);
		if(!strcmp (encrypted.c_str(), hash.c_str())) return true;
	}
	catch (const CryptoPP::Exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s\n") %e.what();
	}

	return false;
}

bool DecoderSOFREL_IoT_SENSOR::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		MessageData& msgData= static_cast<MessageData&>(commonMsg); 
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		std::string cleartext = payload_cleartext;
		if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_S || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
		{
			cleartext = cleartext.substr(0, payload_cleartext.size() - 8);
			// Algorithme RFC 4493 (AES-CMAC)
			std::string key;
			sofrelParameters[0].in((PCSTR)m_parametres.c_str()).getValue(key);

			if((key.length() % 2) != 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeOneMessage: Invalid decryption key(%s)")%key;
				msgData.HashAlarm = makeParameter(true, msgData.Timestamp);
				msgData.usDataNumber += 1;
				return false;
			}

			if((key.length() / 2) == CryptoPP::AES::MAX_KEYLENGTH)
			{
				// Les 16 derniers octets (LSB) de la clé de chiffrement sont utilisés pour le chiffrement
				key.erase(0, CryptoPP::AES::MAX_KEYLENGTH);
			}
		
			if((key.length() / 2) != CryptoPP::AES::DEFAULT_KEYLENGTH)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeOneMessage: Invalid decryption key length(%d)") %(key.length() / 2);
				msgData.HashAlarm = makeParameter(true, msgData.Timestamp);
				msgData.usDataNumber += 1;
				return false;
			}

			// Un hachage de 4 octets est ajouté à la fin de chaque message
			std::string hash = payload_cleartext;
			hash.erase(0, payload_cleartext.size() - 8);

			if (!cmacHashEncryption(cleartext, hash, key))
			{
				msgData.HashAlarm = makeParameter(true, msgData.Timestamp);
				msgData.usDataNumber += 1;
				return false;
			}
		}

		//Data
		unsigned int currentOctet = 0;
		std::vector<byte> data = HexStringToBytes(cleartext);
		if (data.size() >= 1)
		{
			msgData.Kind = makeParameter((MessageKind)data[currentOctet], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}

		// Un message « Keep Alive » peut être envoyé avec uniquement l’identifiant (1 byte)
		if(msgData.Kind == Alarm && data.size() == 1)
			return true;

		// Au moins un champ optionnel sera ajouté au message.
		// Longueur du message entier, en incluant le champ Identifiant
		byte length = (byte)(data[currentOctet +1]);
		currentOctet ++;

		// Erase Hash de 4 octets
		if(data.size() != length) data.erase(data.begin() + length, data.end());
		
		if (msgData.Kind == KeepAlive && data.size() == length) // Uplink Keep Alive
		{
			return uplinkKeepAlive(data, msgData, length, currentOctet);
		}
		else if (msgData.Kind == Alarm && data.size() == length) // Uplink Alarm
		{
			return uplinkAlarm(data, msgData, length, currentOctet);
		}
		else if (msgData.Kind == Data && data.size() == length) // Uplink Data
		{
			return uplinkData(data, msgData, length, currentOctet);
		}
		else if (msgData.Kind == Configuration && data.size() == length) // Uplinks de configuration
		{
			return uplinkConfiguration(data, msgData, length, currentOctet);
		}
	}
	return true;
}

bool DecoderSOFREL_IoT_SENSOR::uplinkKeepAlive(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet)
{
	while(currentOctet < length -1)
	{
		if((data[currentOctet +1] == 0x01 )) // NUMÉRO DE VERSION SOFTWARE (Longueur 0x05)
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorSoftwareVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorSoftwareVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionSoftwareVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0C )) // NUMÉRO DE VERSION SBSFU (Longueur 0x05)
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorSBSFUVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorSBSFUVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionSBSFUVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0D )) // NUMÉRO DE VERSION STACK BLUETOOTH (Longueur 0x05)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorStackBleutoothVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorStackBleutoothVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionStackBleutoothVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x05 )) // NIVEAU DE LA BATTERIE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			msgData.BatteryLevel = makeParameter(data[currentOctet +3], msgData.Timestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x06 )) // AUTOTEST (Longueur 0x04)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [B0] : [b0] : Erreur mémoire Flash interne
			// [B0] : [b1] : Erreur mémoire RAM
			// [B0] : [b2] : Erreur batterie
			// [B0] : [b3] : Erreur communication Bluetooth
			// [B0] : [b4] : Erreur communication LoRaWAN
			// [B0] : [b5] : Erreur capteur de température
			// [B0] : [b6] : Erreur capteur humidité
			// [B0] : [b7] : Erreur accéléromètre
			msgData.InternalFlashMemoryError = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			msgData.RAMError = makeParameter((data[currentOctet +3] & 0x02) != 0, msgData.Timestamp);
			msgData.BatteryError = makeParameter((data[currentOctet +3] & 0x04) != 0, msgData.Timestamp);
			msgData.BluetoothCommError = makeParameter((data[currentOctet +3] & 0x08) != 0, msgData.Timestamp);
			msgData.LoRaWANCommError = makeParameter((data[0] & 0x10) != 0, msgData.Timestamp);
			msgData.TemperatureSensorError = makeParameter((data[currentOctet +3] & 0x20) != 0, msgData.Timestamp);
			if( m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S ||
				m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
			{
				msgData.HumSensorError = makeParameter((data[currentOctet +3] & 0x40) != 0, msgData.Timestamp);
				msgData.usDataNumber +=1;
			}
			msgData.AccelerometerError = makeParameter((data[currentOctet +3] & 0x80) != 0, msgData.Timestamp);
			// [B1] : [b0] : Erreur capteur C02
			// [B1] : [b5] : Erreur watchdog
			// [B1] : [b6] : Erreur mémoire Flash externe
			if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
			{
				msgData.Co2Error = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
				msgData.usDataNumber +=1;
			}
			msgData.WatchdogError = makeParameter((data[currentOctet +4] & 0x20) != 0, msgData.Timestamp);
			msgData.ExternalFlashMemoryError = makeParameter((data[currentOctet +4] & 0x40) != 0, msgData.Timestamp);

			currentOctet +=l;
			msgData.usDataNumber +=9;
		}
		else if((data[currentOctet +1] == 0x07 )) // VERSION DE PROTOCOLE DES TRAMES LORAWAN (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// 0x0F est cette version de révision (1.5)
			msgData.TrameRevisionNumber = makeParameter((double)(data[currentOctet +3]/10), msgData.Timestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x08 )) // TEMPÉRATURE DE RÉFÉRENCE LSB 1°C(Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			msgData.ReferenceTemp = makeParameter((double)data[currentOctet +3], msgData.Timestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x09 )) // MISE EN VEILLE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			msgData.SleepMode = makeParameter((data[currentOctet +3] == 0x01)? true:false, msgData.Timestamp);
			currentOctet +=l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x0A )) // CAUSE DE REDÉMARRAGE (Longueur 0x03 ou 0x04)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			currentOctet += l;
		}
		else
			return false;
	}
	
	return true;
}

bool DecoderSOFREL_IoT_SENSOR::uplinkAlarm(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet)
{
	long alarmTimestamp = msgData.Timestamp;
	// GPS EPOCH - date de démarrage de l’époque le 6 janvier 1980
	// Le nombre de secondes entre les époques des deux horloges : 1980-01-06 00:00:00 UTC pour gps_clocket 1970-01-01 00:00:00 UTC pour utc_clock
	unsigned long utcGpsOffset	= 315964800;
	if((data[currentOctet +1] == 0xFE)) // HORODATAGE DES ALARMES (Longueur 0x06)
	{
		unsigned int l = (unsigned int)(data[currentOctet +2]);
		// Horodatage de l’alarme en format GPS EPOCH
		// [B0] : Horodatage (MSB)
		// [B1] : Horodatage (Middle byte)
		// [B2] : Horodatage (Middle byte)
		// [B3] : Horodatage (LSB)
		alarmTimestamp = long(data[currentOctet +3] * 0x1000000U + data[currentOctet +4] * 0x10000U + data[currentOctet +5] * 0x100U + data[currentOctet +6]);
		alarmTimestamp += utcGpsOffset;
		currentOctet += l;
	}
	else if((data[currentOctet +1] == 0xFD)) // DELTA DE TEMPS (Longueur 0x06)
	{
		unsigned int l = (unsigned int)(data[currentOctet +2]);
		// Delta de temps entre l’alarme et l’envoi en secondes
		// [B0] : Delta de temps (MSB)
		// [B1] : Delta de temps (Middle byte)
		// [B2] : Delta de temps (Middle byte)
		// [B3] : Delta de temps (LSB)
		long deltaTimestamp = long(data[currentOctet +3] * 0x1000000U)+ data[currentOctet +4] * 0x10000U + data[currentOctet +5] * 0x100U + data[currentOctet +6];
		alarmTimestamp = msgData.Timestamp - deltaTimestamp;
		currentOctet += l;
	}

	while(currentOctet < length -1)
	{
		if((data[currentOctet +1] == 0x01)) // ALARME BATTERIE (Longueur 0x01)
		{
			// [b0] : Erreur batterie
			// [b1] : Batterie faible
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			msgData.BatteryError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.LowBattery = makeParameter((data[currentOctet +3] & 0x02) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=2;
		}
		else if((data[currentOctet +1] == 0x02)) // ALARME TEMPÉRATURE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur de capteur de température
			// [b1] : Alerte seuil bas de température
			// [b2] : Alerte seuil haut de température
			msgData.TemperatureSensorError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.TempLowThreshold = makeParameter((data[currentOctet +3] & 0x02) != 0, alarmTimestamp);
			msgData.TempHighThreshold = makeParameter((data[currentOctet +3] & 0x04) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=3;
		}
		else if((data[currentOctet +1] == 0x03)) // ALARME HUMIDITE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur de capteur d’humidité
			// [b1] : Alerte seuil bas d’humidité
			// [b2] : Alerte seuil haut d’humidité
			msgData.HumSensorError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.HRLowThreshold = makeParameter((data[currentOctet +3] & 0x02) != 0, alarmTimestamp);
			msgData.HRHighThreshold = makeParameter((data[currentOctet +3] & 0x04) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=3;
		}
		else if((data[currentOctet +1] == 0x04)) // ALARME ACCÉLÉROMÈTRE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur d’accéléromètre
			// [b3] : Détection de mouvement
			msgData.AccelerometerError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.MotionDetection = makeParameter((data[currentOctet +3] & 0x08) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=2;
		}
		else if((data[currentOctet +1] == 0x05)) // ALARME CO2 (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur de capteur CO2
			// [b1] : Alerte seuil bas CO2
			// [b2] : Alerte seuil haut CO2
			msgData.Co2Error = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.Co2LowThreshold = makeParameter((data[currentOctet +3] & 0x02) != 0, alarmTimestamp);
			msgData.Co2HighThreshold = makeParameter((data[currentOctet +3] & 0x04) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=2;
		}
		else if((data[currentOctet +1] == 0x80)) // ALARME AUTOTEST (Longueur 0x04)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [B0] : [b0] : Erreur mémoire Flash interne
			// [B0] : [b1] : Erreur mémoire RAM
			// [B0] : [b2] : Erreur batterie
			// [B0] : [b3] : Erreur communication Bluetooth
			// [B0] : [b4] : Erreur communication LoRaWAN
			// [B0] : [b5] : Erreur capteur de température
			// [B0] : [b6] : Erreur capteur humidité
			// [B0] : [b7] : Erreur accéléromètre
			msgData.InternalFlashMemoryError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			msgData.RAMError = makeParameter((data[currentOctet +3] & 0x02) != 0, alarmTimestamp);
			msgData.BatteryError = makeParameter((data[currentOctet +3] & 0x04) != 0, alarmTimestamp);
			msgData.BluetoothCommError = makeParameter((data[currentOctet +3] & 0x08) != 0, alarmTimestamp);
			msgData.LoRaWANCommError = makeParameter((data[0] & 0x10) != 0, alarmTimestamp);
			msgData.TemperatureSensorError = makeParameter((data[currentOctet +3] & 0x20) != 0, alarmTimestamp);
			if( m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S ||
				m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
			{
				msgData.HumSensorError = makeParameter((data[currentOctet +3] & 0x40) != 0, alarmTimestamp);
				msgData.usDataNumber +=1;
			}
			msgData.AccelerometerError = makeParameter((data[currentOctet +3] & 0x80) != 0, alarmTimestamp);
			// [B1] : [b0] : Erreur capteur C02
			// [B1] : [b5] : Erreur watchdog
			// [B1] : [b6] : Erreur mémoire Flash externe
			if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
			{
				msgData.Co2Error = makeParameter((data[currentOctet +4] & 0x01) != 0, alarmTimestamp);
				msgData.usDataNumber +=1;
			}
			msgData.WatchdogError = makeParameter((data[currentOctet +4] & 0x20) != 0, alarmTimestamp);
			msgData.ExternalFlashMemoryError = makeParameter((data[currentOctet +4] & 0x40) != 0, alarmTimestamp);

			currentOctet += l;
			msgData.usDataNumber +=9;
		}
		else if((data[currentOctet +1] == 0x81)) // ALARME FLASH INTERNE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur mémoire Flash interne
			msgData.InternalFlashMemoryError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x82)) // ALARME RAM (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur mémoire RAM
			msgData.RAMError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x83)) // ALARME WATCHDOG (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Watchdog activé
			msgData.WatchdogError = makeParameter((data[currentOctet +4] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x84)) // ALARME BLUETOOTH (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur communication Bluetooth
			msgData.BluetoothCommError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x85)) // ALARME LORAWAN (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur communication LoRaWAN
			msgData.LoRaWANCommError = makeParameter((data[0] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else if((data[currentOctet +1] == 0x86)) // ALARME FLASH EXTERNE (Longueur 0x03)
		{
			unsigned int l = (unsigned int)(data[currentOctet +2]);
			// [b0] : Erreur mémoire Flash externe
			msgData.ExternalFlashMemoryError = makeParameter((data[currentOctet +3] & 0x01) != 0, alarmTimestamp);
			currentOctet += l;
			msgData.usDataNumber +=1;
		}
		else
			return false;
	}

	return true;
}

bool DecoderSOFREL_IoT_SENSOR::uplinkConfiguration(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet)
{
	//  envoyés par le produit permettant à l’utilisateur de connaître la configuration et les réglages du produit
	while(currentOctet < length -1)
	{
		if((data[currentOctet +1] == 0x01 )) // BATTERIE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Seuil d’alarme de batterie faible (en %)
			msgData.BatteryThreshold = makeParameter((unsigned short)data[currentOctet +3], msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x02 )) // MESURE D’HUMIDITE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Activation de la mesure - 0x00 : Mesure désactivée 0x01 : Mesure activée
			msgData.HRActivation = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			// [B1] : Activation de l’alarme de dépassement de seuils - 0x00 : Alarme désactivée 0x01 : Alarme activée
			msgData.HRAlarmActivation = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
			// [B2] : Valeur du seuil d’alarme bas (%)
			msgData.HRLowThresholdValue = makeParameter((unsigned short)data[currentOctet +5], msgData.Timestamp);
			// [B3] : Valeur du seuil d’alarme haut (%)
			msgData.HRHighThresholdValue = makeParameter((unsigned short)data[currentOctet +6], msgData.Timestamp);
			// [B4] : Valeur de l’hystérésis [0;10] (%)
			msgData.HRHysteresis = makeParameter((unsigned short)data[currentOctet +7], msgData.Timestamp);
			msgData.usDataNumber +=5;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x03 )) // MESURE DE TEMPERATURE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Activation de la mesure - 0x00 : Mesure désactivée 0x01 : Mesure activée
			msgData.TempActivation = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			// [B1] : Activation de l’alarme de dépassement de seuils - 0x00 : Alarme désactivée 0x01 : Alarme activée
			msgData.TempAlarmActivation = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
			// [B2] : Valeur du seuil d’alarme bas MSB (valeur signée en dixième de degrés)	
			// [B3] : Valeur du seuil d’alarme bas LSB
			msgData.TempLowThresholdValue = makeParameter((double)(data[currentOctet +5] * 0x100U + data[currentOctet +6]) / 10, msgData.Timestamp);
			// [B4] : Valeur du seuil d’alarme haut MSB
			// [B5] : Valeur du seuil d’alarme haut LSB
			msgData.TempHighThresholdValue = makeParameter((double)(data[currentOctet +7] * 0x100U + data[currentOctet +8]) / 10, msgData.Timestamp);
			// [B6] : Valeur de l’hystérésis [0;5]
			msgData.TempHysteresis = makeParameter((float)data[currentOctet +9] / 10, msgData.Timestamp);
			msgData.usDataNumber +=5;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x04 )) // DETECTION DE MOUVEMENT
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Activation de la mesure - 0x00 : Mesure désactivée 0x01 : Mesure activée
			msgData.MotionActivation = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			// [B1] : Activation de l’alarme de détection de mouvement - 0x00 : Alarme désactivée 0x01 : Alarme activée
			msgData.MotionAlarmActivation = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
			msgData.usDataNumber +=2;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x05 )) // MESURE DE CO2
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Activation de la mesure - 0x00 : Mesure désactivée 0x01 : Mesure activée
			msgData.Co2Activation = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			// [B1] : Activation de l’alarme de dépassement de seuils - 0x00 : Alarme désactivée 0x01 : Alarme activée
			msgData.Co2AlarmActivation = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
			// [B2] : Valeur du seuil d’alarme bas MSB (ppm)
			// [B3] : Valeur du seuil d’alarme bas LSB
			msgData.Co2AverageThresholdValue = makeParameter((unsigned short)(data[currentOctet +5] * 0x100U + data[currentOctet +6]), msgData.Timestamp);
			// [B4] : Valeur du seuil d’alarme haut MSB
			// [B5] : Valeur du seuil d’alarme haut LSB
			msgData.Co2HighThresholdValue = makeParameter((unsigned short)(data[currentOctet +7] * 0x100U + data[currentOctet +8]), msgData.Timestamp);
			// [B6] : Valeur de l’hystérésis [0;250]
			msgData.Co2Hysteresis = makeParameter((unsigned short)data[currentOctet +9], msgData.Timestamp);
			// [B7] : Activation de la LED sur dépassement de seuil - 0x00 : LED désactivée 0x01 : LED activé
			msgData.Co2LedActivation = makeParameter((data[currentOctet +10] & 0x01) != 0, msgData.Timestamp);
			msgData.usDataNumber +=6;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x06 )) // PERIODE DE MESURE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Période entre deux mesures [1;60](minutes)
			msgData.MeasurePeriod = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x07 )) // NUMERO DE VERSION SOFTWARE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorSoftwareVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorSoftwareVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionSoftwareVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			msgData.usDataNumber +=3;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x08 )) // VERSION DE PROTOCOLE DES TRAMES LORAWAN
		{
			byte l = (byte)(data[currentOctet +2]);
			// Version de révision de cette version de protocole des trames LoRaWAN
			// 0x0F est cette version de révision (1.5)
			msgData.TrameRevisionNumber = makeParameter((double)(data[currentOctet +3]/10), msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x09 )) // NUMERO DE VERSION SBSFU
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorSBSFUVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorSBSFUVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionSBSFUVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			msgData.usDataNumber +=3;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0A )) // NUMÉRO DE VERSION STACK BLUETOOTH
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorStackBleutoothVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorStackBleutoothVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionStackBleutoothVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			msgData.usDataNumber +=3;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0B )) // NUMERO DE VERSION DU PROTOCOLE BLUETOOTH
		{
			byte l = (byte)(data[currentOctet +2]);
			// Version de révision de cette version de protocole BLE.
			msgData.BleutoothRevisionNumber = makeParameter((double)(data[currentOctet +3]/10), msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0C )) // NUMERO DE VERSION HARDWARE
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] : Numéro de version majeure
			msgData.MajorHardwareVersion = makeParameter((byte)data[currentOctet +3], msgData.Timestamp);
			// [B1] : Numéro de version mineure
			msgData.MinorHardwareVersion = makeParameter((byte)data[currentOctet +4], msgData.Timestamp);
			// [B2] : Numéro de révision de version
			msgData.RevisionHardwareVersion = makeParameter((byte)data[currentOctet +5], msgData.Timestamp);
			msgData.usDataNumber +=3;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0C )) // CHANGEMENT D’HEURE (ETE/HIVER)
		{
			byte l = (byte)(data[currentOctet +2]);
			// [b0] : Activation du changement d’heure (été/hiver)
			msgData.EnablingTimeChange = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			// [b1] : Sélection de l’heure par défaut (été/hiver) Heure d’hiver ou Heure d’été
			msgData.DefaultTime = makeParameter((data[currentOctet +4] & 0x01) != 0, msgData.Timestamp);
			msgData.usDataNumber +=2;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x0F )) // PERIODE DE COMMUNICATION
		{
			// Période entre deux communications [5;1440] (minutes)
			byte l = (byte)(data[currentOctet +2]);
			msgData.CommunicationPeriod = makeParameter((unsigned short)(data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x10 )) // ACQUITTEMENT DES ALARMES
		{
			// 0x00 : acquittement des alarmes désactivé 0x01 : acquittement des alarmes activé
			byte l = (byte)(data[currentOctet +2]);
			msgData.AlarmsAcknowlegment = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
		// PARAMETRES DU RESEAU LORAWAN
		else if((data[currentOctet +1] == 0x11 ))
		{
			byte l = (byte)(data[currentOctet +2]);
			// [B0] [B1] : Fréquence d’appairage [1 ; 43200] (secondes) LSB 2s (43200 = 86400s)
			msgData.PairingFrequency = makeParameter((unsigned int)(data[currentOctet +4] * 0x100U + data[currentOctet +5]) * 2, msgData.Timestamp);
			// [B2] [B3] : Facteur de pondération [1 ; 65535] Valeur par défaut = 288
			msgData.WeghthingFactor = makeParameter((unsigned short)(data[currentOctet +6] * 0x100U + data[currentOctet +7]), msgData.Timestamp);
			msgData.usDataNumber +=2;
			currentOctet +=l;
		}
		else if((data[currentOctet +1] == 0x12 )) // LORA APPNONCE 
		{
			// 0x00 : AppNonce désactivé 0x01 : AppNonce activé
			byte l = (byte)(data[currentOctet +2]);
			msgData.LoraAppnonce = makeParameter((data[currentOctet +3] & 0x01) != 0, msgData.Timestamp);
			msgData.usDataNumber +=1;
			currentOctet +=l;
		}
	}

	return true;
}

bool DecoderSOFREL_IoT_SENSOR::uplinkData(std::vector<byte>& data, MessageData& msgData, unsigned int length, unsigned int& currentOctet)
{
	long dataTimestamp = msgData.Timestamp;
	// GPS EPOCH - date de démarrage de l’époque le 6 janvier 1980
	// Le nombre de secondes entre les époques des deux horloges : 1980-01-06 00:00:00 UTC pour gps_clocket 1970-01-01 00:00:00 UTC pour utc_clock
	unsigned long utcGpsOffset	= 315964800;
	bool isGpsTime = false;
	if((data[currentOctet +1] == 0xFE) &&((currentOctet +7) < length -1)) // HORODATAGE DES DONNÉES (Longueur 0x08) 
	{
		unsigned int l = (unsigned int)(data[currentOctet +2]);
		// Horodatage de la première mesure
		// [B0] : Horodatage (MSB)
		// [B1] : Horodatage (Middle byte)
		// [B2] : Horodatage (Middle byte)
		// [B3] : Horodatage (LSB)
		dataTimestamp = long(data[currentOctet +3] * 0x1000000U + data[currentOctet +4] * 0x10000U + data[currentOctet +5] * 0x100U + data[currentOctet +6]);
		dataTimestamp += utcGpsOffset;
		// Période entre deux valeurs en secondes :
		// [B4] : Période (MSB)
		// [B5] : Période (LSB)
		msgData.TransmissionPriod = makeParameter( (unsigned short)( data[currentOctet +7] * 0x100U + data[currentOctet +8]) , msgData.Timestamp);
		isGpsTime = true;
		currentOctet += l;
	}
	else if((data[currentOctet +1] == 0xFD) &&((currentOctet +7) < length -1)) // DELTA DE TEMPS (Longueur 0x08) 
	{
		// produit n’est pas mis à l’heure (heure de réception du message – delta de temps = temps entre la dernière mesure et l’envoi LoRaWAN).
		unsigned int l = (unsigned int)(data[currentOctet +2]);
		// Horodatage de la derniére mesure
		// Période entre la dernière valeur mesurée et l’envoi du message de données
		// [B0] : Delta de temps (MSB)
		// [B1] : Delta de temps (Middle byte)
		// [B2] : Delta de temps (Middle byte)
		// [B3] : Delta de temps (LSB)
		long deltaTimestamp = long(data[currentOctet +3] * 0x1000000U + data[currentOctet +4] * 0x10000U + data[currentOctet +5] * 0x100U + data[currentOctet +6]);
		dataTimestamp = msgData.Timestamp - deltaTimestamp;
		// Période entre deux valeurs en secondes :
		// [B4] : Période (MSB)
		// [B5] : Période (LSB)
		msgData.TransmissionPriod = makeParameter( (unsigned short)( data[currentOctet +7] * 0x100U + data[currentOctet +8]) , msgData.Timestamp);
		currentOctet += l;
	}

	unsigned short dataType = (unsigned short)(data[currentOctet +1]);
	// Longueur de données
	unsigned int l = (unsigned int)(data[currentOctet +2]);
	currentOctet += 2;

	int currentbit = 0;
	databits.resize(8 * (l -2));
	while(currentOctet < length -1)
	{
		std::bitset<8> bs4(data[currentOctet +1]);
		databits[currentbit] = bs4[7];
		databits[currentbit + 1] = bs4[6];
		databits[currentbit + 2] = bs4[5];
		databits[currentbit + 3] = bs4[4];
		databits[currentbit + 4] = bs4[3];
		databits[currentbit + 5] = bs4[2];
		databits[currentbit + 6] = bs4[1];
		databits[currentbit + 7] = bs4[0];
		currentbit += 8;
		currentOctet +=1;
	}

	unsigned int dataNbr = (unsigned int)(((l -2) * 8) / 10);
	if(!isGpsTime) {dataTimestamp -= ((dataNbr -1) * msgData.TransmissionPriod);}
	// Si l’identifiant est 0x01, 0x02 ou 0x04 alors les données sont issues d’un capteur monoparamètre ou configuré comme monoparamètre.
	// Si l’identifiant est 0x03, 0x05, 0x06 ou 0x07 alors les données sont issues d’un capteur multiparamètre et sont données à la suite, toujours dans le même ordre : humidité, température, CO2
	if(dataType == 0x01) // DONNEES D’HUMIDITE (0X01) 
	{
		// données en pourcent (%)
		// Les valeurs mesurées sont représentées sur 7 bits
		// Les données sont transmises de la plus anciennes à la plus récente.
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE HUM
			periodicHum(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x02) // DONNEES DE TEMPERATURE (0X02)
	{
		// Les valeurs sont données avec un décalage de -270 (-27°C).
		// Les valeurs mesurées sont représentées sur 10 bits
		// Les données sont transmises de la plus anciennes à la plus récente.
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE TEMPÉRATURE (La longueur dépend du nombre de données mesurées (de 0x04 à 0x25))	
			periodicTemp(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x03) // DONNEES D’HUMIDITE ET DE TEMPERATURE (0X03)
	{ 
		// Les valeurs mesurées sont représentées sur 17 bits (7 bits pour la valeur d’humidité et 10 bits pour la valeur de température)
		// Ordre : humidité puis température
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE HUM
			periodicHum(msgData, time, measurementOffset);
			// DONNÉES DE TEMPÉRATURE (La longueur dépend du nombre de données mesurées (de 0x04 à 0x25))	
			periodicTemp(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x04) // DONNEES DE CO2 (0X04)
	{
		// données en dizaine de ppm (1LSB = 10ppm).
		// Les valeurs mesurées sont représentées sur 9 bits
		// Les données sont transmises de la plus anciennes à la plus récente.
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE CO2
			periodicCO2(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x05) // DONNEES D’HUMIDITE ET DE CO2 (0X05)
	{
		// Les valeurs mesurées sont représentées sur 16 bits (7 bits pour la valeur d’humidité et 9 bits pour la valeur de concentration de 
		// CO2). Les valeurs sont données 
		// Ordre : humidité puis CO2
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE HUM
			periodicHum(msgData, time, measurementOffset);
			// DONNÉES DE CO2
			periodicCO2(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x06) // DONNEES DE TEMPERATURE ET DE CO2 (0X06)
	{
		// Les valeurs mesurées sont représentées sur 19 bits (10 bits pour la valeur de température et 9 bits pour la valeur de 
		// concentration de CO2). Les valeurs sont données successivement
		// Ordre : température puis CO2
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE TEMPÉRATURE (La longueur dépend du nombre de données mesurées (de 0x04 à 0x25))	
			periodicTemp(msgData, time, measurementOffset);
			// DONNÉES DE CO2
			periodicCO2(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	else if(dataType == 0x07) // DONNEES D’HUMIDITE, DE TEMPERATURE ET DE CO2 (0X07)
	{
		// Les valeurs mesurées sont représentées sur 26 bits (7 bits pour la valeur d’humidité, 10 bits pour la valeur de température et 9 bits 
		// pour la valeur de concentration de CO2). Les valeurs sont données successivement dans 
		// Ordre : humidité puis température puis CO2
		unsigned short measurementOffset = 0;
		unsigned short usDataCmp = 0;
		while(usDataCmp <= dataNbr)
		{
			time_t time = dataTimestamp + (usDataCmp * msgData.TransmissionPriod);
			// DONNÉES DE HUM
			periodicHum(msgData, time, measurementOffset);
			// DONNÉES DE TEMPÉRATURE (La longueur dépend du nombre de données mesurées (de 0x04 à 0x25))	
			periodicTemp(msgData, time, measurementOffset);
			// DONNÉES DE CO2
			periodicCO2(msgData, time, measurementOffset);
			usDataCmp +=1;
		}
	}
	
	return true;
}

void DecoderSOFREL_IoT_SENSOR::periodicTemp(MessageData& msgData, time_t time, unsigned short& measurementOffset)
{
	 // 86A = 1000 0110 10{10} Les 10 premiers bits sont utilisés (les deux derniers seront à prendre en compte pour la mesure suivante)
	unsigned int t;
	if(!getValueWithRangeOfBits(measurementOffset, 10, &t)) return;
	measurementOffset +=10;

	// Les valeurs sont données avec un décalage de -270 (-27°C)
	unsigned int diff = t -270;
	// Les valeurs de température sont données en dixième de degrés Celsius (100 = 10 deg)
	Parameter<double> temp = makeParameter((double) diff/10, time);
	PeriodicDataMapTemp::iterator it = msgData.periodicTemp.find(time);
	if(it != msgData.periodicTemp.end())
		it->second = temp;
	else
		msgData.periodicTemp.insert(std::pair<time_t,Parameter<double>>(time, temp));

	if(msgData.periodicTemp.size() == 0)
		msgData.usDataNumber +=1;
}

void DecoderSOFREL_IoT_SENSOR::periodicHum(MessageData& msgData, time_t time, unsigned short& measurementOffset)
{
	unsigned int h;
	if(!getValueWithRangeOfBits(measurementOffset, 7, &h)) return;
	measurementOffset +=7;

	// Les valeurs sont données en pourcent (%)
	// Les valeurs mesurées sont représentées sur 7 bits. Des bits de remplissage (0) sont ajoutés si nécessaire pour aligner la Payload sur 8bits
	Parameter<unsigned short> hum = makeParameter(unsigned short(h), time);
	PeriodicDataMapHum::iterator it = msgData.periodicHum.find(time);
	if(it != msgData.periodicHum.end())
		it->second = hum;
	else
		msgData.periodicHum.insert(std::pair<time_t,Parameter<unsigned short>>(time, hum));

	if(msgData.periodicHum.size() == 0)
		msgData.usDataNumber +=1;
}

void DecoderSOFREL_IoT_SENSOR::periodicCO2(MessageData& msgData, time_t time, unsigned short& measurementOffset)
{
	unsigned int c;
	if(!getValueWithRangeOfBits(measurementOffset, 9, &c)) return;
	measurementOffset +=9;

	// Les valeurs mesurées sont représentées sur 9 bits.
	// Des bits de remplissage (0) sont ajoutés si nécessaire pour aligner la Payload sur 8bits.

	// Les valeurs de concentration de CO2 sont données en dizaine de ppm
	Parameter<unsigned short> co2 = makeParameter(unsigned short(c*10), time);
	PeriodicDataMapCO2::iterator it = msgData.periodicCO2.find(time);
	if(it != msgData.periodicCO2.end())
		it->second = co2;
	else
		msgData.periodicCO2.insert(std::pair<time_t,Parameter<unsigned short>>(time, co2));

	if(msgData.periodicCO2.size() == 0)
		msgData.usDataNumber +=1;
}

bool DecoderSOFREL_IoT_SENSOR::getValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int * value)
{
	if (offset + size > databits.size())
		return false;
	*value = 0;
	unsigned int mask = 1;
	for (int i = size; i > 0; i--)
	{
		if (databits[offset + (i - 1)])
			*value |= mask;
		mask = mask << 1;
	}
	return true;
}

bool DecoderSOFREL_IoT_SENSOR::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;
		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();
		m_piInterface->PrepareDecode(obj,this,msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context

			if (StringToValue<long>(m_historicalRequest->sHistorical.achIEContext, lastSampleDate))
			{
				if (lastSampleDate < msgData.Timestamp)
				{
					strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
					setRecord(msgData);
				}
			}
			else
			{
				strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
				setRecord(msgData);
			}
		}

		if (i == 0) //Dernier Echantillon
		{
			if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

void DecoderSOFREL_IoT_SENSOR::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;	
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if( !DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
			continue;
		
		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
		sRecord.usObjectType = object.usType;
		sRecord.usState = DEVIO_NO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

		do
		{
			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()) { sRecord.usState = devioValue << msgData.SNR;
				sRecord.sTime.ulTimeT = msgData.SNR.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()) { sRecord.usState = devioValue <<  msgData.LinkQuality;
				sRecord.sTime.ulTimeT = msgData.LinkQuality.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()) { sRecord.usState = devioValue <<  msgData.SeqNumber;
				sRecord.sTime.ulTimeT = msgData.SeqNumber.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()) { sRecord.usState = devioValue << msgData.RSSI;
				sRecord.sTime.ulTimeT = msgData.RSSI.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid()) { sRecord.usState = devioValue << msgData.SignalLevel;
				sRecord.sTime.ulTimeT = msgData.SignalLevel.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid()) { sRecord.usState = devioValue << msgData.fcnt;
				sRecord.sTime.ulTimeT = msgData.fcnt.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid()) { sRecord.usState = devioValue << msgData.Kind;
				sRecord.sTime.ulTimeT = msgData.Kind.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MAJOR_SOFTWARE_VERSION) &&  msgData.MajorSoftwareVersion.valid()) {sRecord.usState = devioValue << msgData.MajorSoftwareVersion;
				sRecord.sTime.ulTimeT = msgData.MajorSoftwareVersion.timestamp(); break;}// Keep Alive
			if( boost::iequals(dataAddress, ADD_MINOR_SOFTWARE_VERSION) &&  msgData.MinorSoftwareVersion.valid()) {sRecord.usState = devioValue << msgData.MinorSoftwareVersion;
				sRecord.sTime.ulTimeT = msgData.MinorSoftwareVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_REVISION_SOFTWARE_VERSION) &&  msgData.RevisionSoftwareVersion.valid()) {sRecord.usState = devioValue << msgData.RevisionSoftwareVersion;
				sRecord.sTime.ulTimeT = msgData.RevisionSoftwareVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MAJOR_SBSFU_VERSION) &&  msgData.MajorSBSFUVersion.valid()) {sRecord.usState = devioValue << msgData.MajorSBSFUVersion;
				sRecord.sTime.ulTimeT = msgData.MajorSBSFUVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MINOR_SBSFU_VERSION) &&  msgData.MinorSBSFUVersion.valid()) {sRecord.usState = devioValue << msgData.MinorSBSFUVersion;
				sRecord.sTime.ulTimeT = msgData.MinorSBSFUVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_REVISION_SBSFU_VERSION) &&  msgData.RevisionSBSFUVersion.valid()) {sRecord.usState = devioValue << msgData.RevisionSBSFUVersion;
				sRecord.sTime.ulTimeT = msgData.RevisionSBSFUVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MAJOR_STACK_BLUETOOTH_VERSION) &&  msgData.MajorStackBleutoothVersion.valid()) {sRecord.usState = devioValue << msgData.MajorStackBleutoothVersion;
				sRecord.sTime.ulTimeT = msgData.MajorStackBleutoothVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MINOR_STACK_BLUETOOTH_VERSION) &&  msgData.MinorStackBleutoothVersion.valid()) {sRecord.usState = devioValue << msgData.MinorStackBleutoothVersion;
				sRecord.sTime.ulTimeT = msgData.MinorStackBleutoothVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_REVISION_STACK_BLUETOOTH_VERSION) &&  msgData.RevisionStackBleutoothVersion.valid()) {sRecord.usState = devioValue << msgData.RevisionStackBleutoothVersion;
				sRecord.sTime.ulTimeT = msgData.RevisionStackBleutoothVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_SOF_BATTERY_LEVEL) &&  msgData.BatteryLevel.valid()) {sRecord.usState = devioValue << msgData.BatteryLevel;
				sRecord.sTime.ulTimeT = msgData.BatteryLevel.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_RAM_ERROR) &&  msgData.RAMError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.RAMError.timestamp();
				sRecord.usState = devioValue << msgData.RAMError;
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_BATTERY_ERROR) &&  msgData.BatteryError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.BatteryError.timestamp();
				sRecord.usState = devioValue << msgData.BatteryError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_BLUETOOTH_COMM_ERROR) &&  msgData.BluetoothCommError.valid())
			{
				sRecord.sTime.ulTimeT = msgData.BluetoothCommError.timestamp();
				sRecord.usState = devioValue << msgData.BluetoothCommError;
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_LORAWAN_COMM_ERROR) &&  msgData.LoRaWANCommError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.LoRaWANCommError.timestamp();
				sRecord.usState = devioValue << msgData.LoRaWANCommError;
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_TEMP_SENSOR_ERROR) &&  msgData.TemperatureSensorError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.TemperatureSensorError.timestamp();
				sRecord.usState = devioValue << msgData.TemperatureSensorError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_HR_SENSOR_ERROR) &&  msgData.HumSensorError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.HumSensorError.timestamp();
				sRecord.usState = devioValue << msgData.HumSensorError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_ACCELEROMETER_ERROR) &&  msgData.AccelerometerError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.AccelerometerError.timestamp();
				sRecord.usState = devioValue << msgData.AccelerometerError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_CO2_SENSOR_ERROR) &&  msgData.Co2Error.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.Co2Error.timestamp();
				sRecord.usState = devioValue << msgData.Co2Error; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_WATCHDOG_ERROR) &&  msgData.WatchdogError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.WatchdogError.timestamp();
				sRecord.usState = devioValue << msgData.WatchdogError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_EX_FLASH_MEMORY_ERROR) &&  msgData.ExternalFlashMemoryError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.ExternalFlashMemoryError.timestamp();
				sRecord.usState = devioValue << msgData.ExternalFlashMemoryError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_IN_FLASH_MEMORY_ERROR) &&  msgData.InternalFlashMemoryError.valid()) 
			{
				sRecord.sTime.ulTimeT = msgData.InternalFlashMemoryError.timestamp();
				sRecord.usState = devioValue << msgData.InternalFlashMemoryError; 
				if(msgData.Kind.valid() && msgData.Kind == Alarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_SLEEP_MODE) &&  msgData.SleepMode.valid()) {sRecord.usState = devioValue << msgData.SleepMode; 
				sRecord.sTime.ulTimeT = msgData.SleepMode.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_TEMP_REFERENCE) &&  msgData.ReferenceTemp.valid()) {sRecord.usState = devioValue << msgData.ReferenceTemp; 
				sRecord.sTime.ulTimeT = msgData.ReferenceTemp.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_FRAME_PROTOCOL_VERSION) &&  msgData.TrameRevisionNumber.valid()) {sRecord.usState = devioValue << msgData.TrameRevisionNumber; 
				sRecord.sTime.ulTimeT = msgData.TrameRevisionNumber.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_SOF_LOW_BATTERY) &&  msgData.LowBattery.valid())// ALARM
			{
				sRecord.sTime.ulTimeT = msgData.LowBattery.timestamp();
				sRecord.usState = devioValue << msgData.LowBattery;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_SOF_TEMP_HIGHTHRESHOLD) &&  msgData.TempHighThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.TempHighThreshold.timestamp();
				sRecord.usState = devioValue << msgData.TempHighThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_SOF_TEMP_LOWTHRESHOLD) &&  msgData.TempLowThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.TempLowThreshold.timestamp();
				sRecord.usState = devioValue << msgData.TempLowThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			if( boost::iequals(dataAddress, ADD_SOF_HR_HIGHTHRESHOLD) &&  msgData.HRHighThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.HRHighThreshold.timestamp();
				sRecord.usState = devioValue << msgData.HRHighThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_SOF_HR_LOWTHRESHOLD) &&  msgData.HRLowThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.HRLowThreshold.timestamp();
				sRecord.usState = devioValue << msgData.HRLowThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			if( boost::iequals(dataAddress, ADD_SOF_CO2_HIGHTHRESHOLD) &&  msgData.Co2HighThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.Co2HighThreshold.timestamp();
				sRecord.usState = devioValue << msgData.Co2HighThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_SOF_CO2_LOWTHRESHOLD) &&  msgData.Co2LowThreshold.valid())
			{
				sRecord.sTime.ulTimeT = msgData.Co2LowThreshold.timestamp();
				sRecord.usState = devioValue << msgData.Co2LowThreshold;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
			}
			if( boost::iequals(dataAddress, ADD_MOTION_DETECTION) &&  msgData.MotionDetection.valid())
			{
				sRecord.sTime.ulTimeT = msgData.MotionDetection.timestamp();
				sRecord.usState = devioValue << msgData.MotionDetection;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			if( boost::iequals(dataAddress, ADD_HASH_ALARM) &&  msgData.HashAlarm.valid())
			{
				sRecord.sTime.ulTimeT = msgData.HashAlarm.timestamp();
				sRecord.usState = devioValue << msgData.HashAlarm;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
				break;
			}
			// CONF
			if( boost::iequals(dataAddress, ADD_BATTERY_THRESHOLD) &&  msgData.BatteryThreshold.valid()){sRecord.sTime.ulTimeT = msgData.BatteryThreshold.timestamp();
				sRecord.usState = devioValue << msgData.BatteryThreshold; break;}
			if( boost::iequals(dataAddress, ADD_TEMP_HIGHTHRESHOLD_VALUE) &&  msgData.TempHighThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.TempHighThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.TempHighThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_TEMP_LOWTHRESHOLD_VALUE) &&  msgData.TempLowThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.TempLowThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.TempLowThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_TEMP_HYSTERESIS) &&  msgData.TempHysteresis.valid()){sRecord.sTime.ulTimeT = msgData.TempHysteresis.timestamp();
				sRecord.usState = devioValue << msgData.TempHysteresis; break;}
			if( boost::iequals(dataAddress, ADD_TEMP_ENABLE) &&  msgData.TempActivation.valid()){sRecord.sTime.ulTimeT = msgData.TempActivation.timestamp();
				sRecord.usState = devioValue << msgData.TempActivation; break;}
			if( boost::iequals(dataAddress, ADD_TEMP_ENABLE_ALARM) &&  msgData.TempAlarmActivation.valid()){sRecord.sTime.ulTimeT = msgData.TempAlarmActivation.timestamp();
				sRecord.usState = devioValue << msgData.TempAlarmActivation; break;}
			if( boost::iequals(dataAddress, ADD_HR_HIGHTHRESHOLD_VALUE) &&  msgData.HRHighThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.HRHighThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.HRHighThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_HR_LOWTHRESHOLD_VALUE) &&  msgData.HRLowThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.HRLowThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.HRLowThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_HR_HYSTERESIS) &&  msgData.HRHysteresis.valid()){sRecord.sTime.ulTimeT = msgData.HRHysteresis.timestamp();
				sRecord.usState = devioValue << msgData.HRHysteresis; break;}
			if( boost::iequals(dataAddress, ADD_HR_ENABLE) &&  msgData.HRActivation.valid()){sRecord.sTime.ulTimeT = msgData.HRActivation.timestamp();
				sRecord.usState = devioValue << msgData.HRActivation; break;}
			if( boost::iequals(dataAddress, ADD_HR_ENABLE_ALARM) &&  msgData.HRAlarmActivation.valid()){sRecord.sTime.ulTimeT = msgData.HRAlarmActivation.timestamp();
				sRecord.usState = devioValue << msgData.HRAlarmActivation; break;}
			if( boost::iequals(dataAddress, ADD_CO2_HIGHTHRESHOLD_VALUE) &&  msgData.Co2HighThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.Co2HighThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.Co2HighThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_CO2_AVERAGETHRESHOLD_VALUE) &&  msgData.Co2AverageThresholdValue.valid()){sRecord.sTime.ulTimeT = msgData.Co2AverageThresholdValue.timestamp();
				sRecord.usState = devioValue << msgData.Co2AverageThresholdValue; break;}
			if( boost::iequals(dataAddress, ADD_CO2_HYSTERESIS) &&  msgData.Co2Hysteresis.valid()){sRecord.sTime.ulTimeT = msgData.Co2Hysteresis.timestamp();
				sRecord.usState = devioValue << msgData.Co2Hysteresis; break;}
			if( boost::iequals(dataAddress, ADD_CO2_ENABLE) &&  msgData.Co2Activation.valid()){sRecord.sTime.ulTimeT = msgData.Co2Activation.timestamp();
				sRecord.usState = devioValue << msgData.Co2Activation; break;}
			if( boost::iequals(dataAddress, ADD_CO2_ENABLE_ALARM) &&  msgData.Co2AlarmActivation.valid()){sRecord.sTime.ulTimeT = msgData.Co2AlarmActivation.timestamp();
				sRecord.usState = devioValue << msgData.Co2AlarmActivation; break;}
			if( boost::iequals(dataAddress, ADD_CO2_ENABLE_LED) &&  msgData.Co2LedActivation.valid()){sRecord.sTime.ulTimeT = msgData.Co2LedActivation.timestamp();
				sRecord.usState = devioValue << msgData.Co2LedActivation; break;}
			if( boost::iequals(dataAddress, ADD_MOTION_ENABLE) &&  msgData.MotionActivation.valid()){sRecord.sTime.ulTimeT = msgData.MotionActivation.timestamp();
				sRecord.usState = devioValue << msgData.MotionActivation; break;}
			if( boost::iequals(dataAddress, ADD_MOTION_ENABLE_ALARM) &&  msgData.MotionAlarmActivation.valid()){sRecord.sTime.ulTimeT = msgData.MotionAlarmActivation.timestamp();
				sRecord.usState = devioValue << msgData.MotionAlarmActivation; break;}
			if( boost::iequals(dataAddress, ADD_MAJOR_HARDWARE_VERSION) &&  msgData.MajorHardwareVersion.valid()) {sRecord.usState = devioValue << msgData.MajorHardwareVersion;
				sRecord.sTime.ulTimeT = msgData.MajorHardwareVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MINOR_HARDWARE_VERSION) &&  msgData.MinorHardwareVersion.valid()) {sRecord.usState = devioValue << msgData.MinorHardwareVersion;
				sRecord.sTime.ulTimeT = msgData.MinorHardwareVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_REVISION_HARDWARE_VERSION) &&  msgData.RevisionHardwareVersion.valid()) {sRecord.usState = devioValue << msgData.RevisionHardwareVersion;
				sRecord.sTime.ulTimeT = msgData.RevisionHardwareVersion.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_BLUETOOTH_PROTOCOL_VERSION) &&  msgData.BleutoothRevisionNumber.valid()) {sRecord.usState = devioValue << msgData.BleutoothRevisionNumber; 
				sRecord.sTime.ulTimeT = msgData.BleutoothRevisionNumber.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_MEASURE_PERIOD) &&  msgData.MeasurePeriod.valid()) {sRecord.usState = devioValue << msgData.MeasurePeriod; 
				sRecord.sTime.ulTimeT = msgData.MeasurePeriod.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_ALARMS_ACKNOWLEDGMENT) &&  msgData.AlarmsAcknowlegment.valid()) {sRecord.usState = devioValue << msgData.AlarmsAcknowlegment; 
				sRecord.sTime.ulTimeT = msgData.AlarmsAcknowlegment.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_ENABLE_TIME_CHANGE) &&  msgData.EnablingTimeChange.valid()) {sRecord.usState = devioValue << msgData.EnablingTimeChange; 
				sRecord.sTime.ulTimeT = msgData.EnablingTimeChange.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_DEFAULT_TIME) &&  msgData.DefaultTime.valid()) {sRecord.usState = devioValue << msgData.DefaultTime; 
				sRecord.sTime.ulTimeT = msgData.DefaultTime.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_COMMUNICATION_PERIOD) &&  msgData.CommunicationPeriod.valid()) {sRecord.usState = devioValue << msgData.CommunicationPeriod; 
				sRecord.sTime.ulTimeT = msgData.CommunicationPeriod.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_PAIRING_FREQUENCY) &&  msgData.PairingFrequency.valid()) {sRecord.usState = devioValue << msgData.PairingFrequency; 
				sRecord.sTime.ulTimeT = msgData.PairingFrequency.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_WEIGHTHING_FACTOR) &&  msgData.WeghthingFactor.valid()) {sRecord.usState = devioValue << msgData.WeghthingFactor; 
				sRecord.sTime.ulTimeT = msgData.WeghthingFactor.timestamp(); break;}
			if( boost::iequals(dataAddress, ADD_LORA_APPNONCE) &&  msgData.LoraAppnonce.valid()) {sRecord.usState = devioValue << msgData.LoraAppnonce; 
				sRecord.sTime.ulTimeT = msgData.LoraAppnonce.timestamp(); break;}
			// DATA
			if(boost::iequals(dataAddress, ADD_SOF_TEMP) && msgData.periodicTemp.size())
			{
				for (PeriodicDataMapTemp::iterator it = msgData.periodicTemp.begin(); it != msgData.periodicTemp.end(); ++it)
				{
					sRecord.sTime.ulTimeT = it->first;
					sRecord.usState = devioValue << it->second;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
					sRecord.usState = DEVIO_NO_OK;
				}
				break;
			}

			if(boost::iequals(dataAddress, ADD_SOF_HUM) && msgData.periodicHum.size())
			{
				for (PeriodicDataMapHum::iterator it = msgData.periodicHum.begin(); it != msgData.periodicHum.end(); ++it)
				{
					sRecord.sTime.ulTimeT = it->first;
					sRecord.usState = devioValue << it->second;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
					sRecord.usState = DEVIO_NO_OK;
				}
				break;
			}

			if(boost::iequals(dataAddress, ADD_SOF_CO2) && msgData.periodicCO2.size())
			{
				for (PeriodicDataMapCO2::iterator it = msgData.periodicCO2.begin(); it != msgData.periodicCO2.end(); ++it)
				{
					sRecord.sTime.ulTimeT = it->first;
					sRecord.usState = devioValue << it->second;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
					sRecord.usState = DEVIO_NO_OK;
				}
				break;
			}
		} while (false);

		if (sRecord.usState == DEVIO_OK)
		{
			sRecord.sValue = devioValue.value();
			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
		}
	}
}
void DecoderSOFREL_IoT_SENSOR::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usDataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if(!realunsoll)
	{
		if( !DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			return;
		}
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return ;
		}
		deviceId = Address.substr(0,found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}

	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		for(int usCmp=0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			bool ok = false;
			for (PeriodicDataMapTemp::reverse_iterator it = msgData.periodicTemp.rbegin(); it != msgData.periodicTemp.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_SOF_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTemp.clear();
				continue;
			}

			ok = false;
			for (PeriodicDataMapHum::reverse_iterator it = msgData.periodicHum.rbegin(); it != msgData.periodicHum.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_SOF_HUM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicHum.clear();
				continue;
			}

			ok = false;
			for (PeriodicDataMapCO2::reverse_iterator it = msgData.periodicCO2.rbegin(); it != msgData.periodicCO2.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_SOF_CO2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCO2.clear();
				continue;
			}

			if( msgData.Kind.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Kind;
				object.sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.SNR.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SNR;
				object.sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LinkQuality;
				object.sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				object.usType = DEVIO_DATA_ULONG;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SeqNumber;
				object.sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RSSI;
				object.sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SignalLevel;
				object.sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
			}
			else if( msgData.fcnt.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.fcnt;
				object.sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
			}
			else if( msgData.HashAlarm.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HashAlarm;
				object.sTime.ulTimeT = msgData.HashAlarm.timestamp();
				aucAddress += ADD_HASH_ALARM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HashAlarm.reset();
			}
			else if( msgData.MajorSoftwareVersion.valid()) // Keep Alive
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MajorSoftwareVersion;
				object.sTime.ulTimeT = msgData.MajorSoftwareVersion.timestamp();
				aucAddress += ADD_MAJOR_SOFTWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MajorSoftwareVersion.reset();
			}
			else if( msgData.MinorSoftwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MinorSoftwareVersion;
				object.sTime.ulTimeT = msgData.MinorSoftwareVersion.timestamp();
				aucAddress += ADD_MINOR_SOFTWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MinorSoftwareVersion.reset();
			}
			else if( msgData.RevisionSoftwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RevisionSoftwareVersion;
				object.sTime.ulTimeT = msgData.RevisionSoftwareVersion.timestamp();
				aucAddress += ADD_REVISION_SOFTWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RevisionSoftwareVersion.reset();
			}
			else if( msgData.MajorSBSFUVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MajorSBSFUVersion;
				object.sTime.ulTimeT = msgData.MajorSBSFUVersion.timestamp();
				aucAddress += ADD_MAJOR_SBSFU_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MajorSBSFUVersion.reset();
			}
			else if( msgData.MinorSBSFUVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MinorSBSFUVersion;
				object.sTime.ulTimeT = msgData.MinorSBSFUVersion.timestamp();
				aucAddress += ADD_MINOR_SBSFU_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MinorSBSFUVersion.reset();
			}
			else if( msgData.RevisionSBSFUVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RevisionSBSFUVersion;
				object.sTime.ulTimeT = msgData.RevisionSBSFUVersion.timestamp();
				aucAddress += ADD_REVISION_SBSFU_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RevisionSBSFUVersion.reset();
			}
			else if( msgData.MajorStackBleutoothVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MajorStackBleutoothVersion;
				object.sTime.ulTimeT = msgData.MajorStackBleutoothVersion.timestamp();
				aucAddress += ADD_MAJOR_STACK_BLUETOOTH_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MajorStackBleutoothVersion.reset();
			}
			else if( msgData.MinorStackBleutoothVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MinorStackBleutoothVersion;
				object.sTime.ulTimeT = msgData.MinorStackBleutoothVersion.timestamp();
				aucAddress += ADD_MINOR_STACK_BLUETOOTH_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MinorStackBleutoothVersion.reset();
			}
			else if( msgData.RevisionStackBleutoothVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RevisionStackBleutoothVersion;
				object.sTime.ulTimeT = msgData.RevisionStackBleutoothVersion.timestamp();
				aucAddress += ADD_REVISION_STACK_BLUETOOTH_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RevisionStackBleutoothVersion.reset();
			}
			else if( msgData.BatteryLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.BatteryLevel;
				object.sTime.ulTimeT = msgData.BatteryLevel.timestamp();
				aucAddress += ADD_SOF_BATTERY_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BatteryLevel.reset();
			}
			else if( msgData.RAMError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RAMError;
				object.sTime.ulTimeT = msgData.RAMError.timestamp();
				aucAddress += ADD_RAM_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RAMError.reset();
			}
			else if( msgData.BatteryError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.BatteryError;
				object.sTime.ulTimeT = msgData.BatteryError.timestamp();
				aucAddress += ADD_BATTERY_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BatteryError.reset();
			}
			else if( msgData.BluetoothCommError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.BluetoothCommError;
				object.sTime.ulTimeT = msgData.BluetoothCommError.timestamp();
				aucAddress += ADD_BLUETOOTH_COMM_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BluetoothCommError.reset();
			}
			else if( msgData.LoRaWANCommError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LoRaWANCommError;
				object.sTime.ulTimeT = msgData.LoRaWANCommError.timestamp();
				aucAddress += ADD_LORAWAN_COMM_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LoRaWANCommError.reset();
			}
			else if( msgData.HumSensorError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HumSensorError;
				object.sTime.ulTimeT = msgData.HumSensorError.timestamp();
				aucAddress += ADD_HR_SENSOR_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HumSensorError.reset();
			}
			else if( msgData.TemperatureSensorError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TemperatureSensorError;
				object.sTime.ulTimeT = msgData.TemperatureSensorError.timestamp();
				aucAddress += ADD_TEMP_SENSOR_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TemperatureSensorError.reset();
			}
			else if( msgData.AccelerometerError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.AccelerometerError;
				object.sTime.ulTimeT = msgData.AccelerometerError.timestamp();
				aucAddress += ADD_ACCELEROMETER_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AccelerometerError.reset();
			}
			else if( msgData.Co2Error.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2Error;
				object.sTime.ulTimeT = msgData.Co2Error.timestamp();
				aucAddress += ADD_CO2_SENSOR_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2Error.reset();
			}
			else if( msgData.WatchdogError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.WatchdogError;
				object.sTime.ulTimeT = msgData.WatchdogError.timestamp();
				aucAddress += ADD_WATCHDOG_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.WatchdogError.reset();
			}
			else if( msgData.ExternalFlashMemoryError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ExternalFlashMemoryError;
				object.sTime.ulTimeT = msgData.ExternalFlashMemoryError.timestamp();
				aucAddress += ADD_EX_FLASH_MEMORY_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ExternalFlashMemoryError.reset();
			}
			else if( msgData.InternalFlashMemoryError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.InternalFlashMemoryError;
				object.sTime.ulTimeT = msgData.InternalFlashMemoryError.timestamp();
				aucAddress += ADD_IN_FLASH_MEMORY_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InternalFlashMemoryError.reset();
			}
			else if( msgData.SleepMode.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SleepMode;
				object.sTime.ulTimeT = msgData.SleepMode.timestamp();
				aucAddress += ADD_SLEEP_MODE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SleepMode.reset();
			}
			else if( msgData.ReferenceTemp.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ReferenceTemp;
				object.sTime.ulTimeT = msgData.ReferenceTemp.timestamp();
				aucAddress += ADD_TEMP_REFERENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ReferenceTemp.reset();
			}
			else if( msgData.TrameRevisionNumber.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TrameRevisionNumber;
				object.sTime.ulTimeT = msgData.TrameRevisionNumber.timestamp();
				aucAddress += ADD_FRAME_PROTOCOL_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TrameRevisionNumber.reset();
			}
			else if( msgData.LowBattery.valid()) // ALARM
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LowBattery;
				object.sTime.ulTimeT = msgData.LowBattery.timestamp();
				aucAddress += ADD_SOF_LOW_BATTERY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowBattery.reset();
			}
			else if( msgData.TempHighThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempHighThreshold;
				object.sTime.ulTimeT = msgData.TempHighThreshold.timestamp();
				aucAddress += ADD_SOF_TEMP_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempHighThreshold.reset();
			}
			else if( msgData.TempLowThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempLowThreshold;
				object.sTime.ulTimeT = msgData.TempLowThreshold.timestamp();
				aucAddress += ADD_SOF_TEMP_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempLowThreshold.reset();
			}
			else if( msgData.HRHighThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRHighThreshold;
				object.sTime.ulTimeT = msgData.HRHighThreshold.timestamp();
				aucAddress += ADD_SOF_HR_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRHighThreshold.reset();
			}
			else if( msgData.HRLowThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRLowThreshold;
				object.sTime.ulTimeT = msgData.HRLowThreshold.timestamp();
				aucAddress += ADD_SOF_HR_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRLowThreshold.reset();
			}
			else if( msgData.Co2HighThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2HighThreshold;
				object.sTime.ulTimeT = msgData.Co2HighThreshold.timestamp();
				aucAddress += ADD_SOF_CO2_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2HighThreshold.reset();
			}
			else if( msgData.Co2LowThreshold.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2LowThreshold;
				object.sTime.ulTimeT = msgData.Co2LowThreshold.timestamp();
				aucAddress += ADD_SOF_CO2_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2LowThreshold.reset();
			}
			else if( msgData.MotionDetection.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MotionDetection;
				object.sTime.ulTimeT = msgData.MotionDetection.timestamp();
				aucAddress += ADD_MOTION_DETECTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MotionDetection.reset();
			}
			else if( msgData.TempHighThresholdValue.valid()) // CONF
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempHighThresholdValue;
				object.sTime.ulTimeT = msgData.TempHighThresholdValue.timestamp();
				aucAddress += ADD_TEMP_HIGHTHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempHighThresholdValue.reset();
			}
			else if( msgData.TempLowThresholdValue.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempLowThresholdValue;
				object.sTime.ulTimeT = msgData.TempLowThresholdValue.timestamp();
				aucAddress += ADD_TEMP_LOWTHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempLowThresholdValue.reset();
			}
			else if( msgData.TempHysteresis.valid())
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempHysteresis;
				object.sTime.ulTimeT = msgData.TempHysteresis.timestamp();
				aucAddress += ADD_TEMP_HYSTERESIS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempHysteresis.reset();
			}
			else if( msgData.TempActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempActivation;
				object.sTime.ulTimeT = msgData.TempActivation.timestamp();
				aucAddress += ADD_TEMP_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempActivation.reset();
			}
			else if( msgData.TempAlarmActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.TempAlarmActivation;
				object.sTime.ulTimeT = msgData.TempAlarmActivation.timestamp();
				aucAddress += ADD_TEMP_ENABLE_ALARM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempAlarmActivation.reset();
			}
			else if( msgData.Co2HighThresholdValue.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2HighThresholdValue;
				object.sTime.ulTimeT = msgData.Co2HighThresholdValue.timestamp();
				aucAddress += ADD_CO2_HIGHTHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2HighThresholdValue.reset();
			}
			else if( msgData.Co2AverageThresholdValue.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2AverageThresholdValue;
				object.sTime.ulTimeT = msgData.Co2AverageThresholdValue.timestamp();
				aucAddress += ADD_CO2_AVERAGETHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2AverageThresholdValue.reset();
			}
			else if( msgData.Co2Hysteresis.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2Hysteresis;
				object.sTime.ulTimeT = msgData.Co2Hysteresis.timestamp();
				aucAddress += ADD_CO2_HYSTERESIS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2Hysteresis.reset();
			}
			else if( msgData.Co2Activation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2Activation;
				object.sTime.ulTimeT = msgData.Co2Activation.timestamp();
				aucAddress += ADD_CO2_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2Activation.reset();
			}
			else if( msgData.Co2AlarmActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2AlarmActivation;
				object.sTime.ulTimeT = msgData.Co2AlarmActivation.timestamp();
				aucAddress += ADD_CO2_ENABLE_ALARM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2AlarmActivation.reset();
			}
			else if( msgData.Co2LedActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2LedActivation;
				object.sTime.ulTimeT = msgData.Co2LedActivation.timestamp();
				aucAddress += ADD_CO2_ENABLE_LED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2LedActivation.reset();
			}
			else if( msgData.HRHighThresholdValue.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRHighThresholdValue;
				object.sTime.ulTimeT = msgData.HRHighThresholdValue.timestamp();
				aucAddress += ADD_HR_HIGHTHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRHighThresholdValue.reset();
			}
			else if( msgData.HRLowThresholdValue.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRLowThresholdValue;
				object.sTime.ulTimeT = msgData.HRLowThresholdValue.timestamp();
				aucAddress += ADD_HR_LOWTHRESHOLD_VALUE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRLowThresholdValue.reset();
			}
			else if( msgData.HRHysteresis.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRHysteresis;
				object.sTime.ulTimeT = msgData.HRHysteresis.timestamp();
				aucAddress += ADD_HR_HYSTERESIS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRHysteresis.reset();
			}
			else if( msgData.HRActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRActivation;
				object.sTime.ulTimeT = msgData.HRActivation.timestamp();
				aucAddress += ADD_HR_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRActivation.reset();
			}
			else if( msgData.HRAlarmActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HRAlarmActivation;
				object.sTime.ulTimeT = msgData.HRAlarmActivation.timestamp();
				aucAddress += ADD_HR_ENABLE_ALARM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HRAlarmActivation.reset();
			}
			else if( msgData.MotionActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MotionActivation;
				object.sTime.ulTimeT = msgData.MotionActivation.timestamp();
				aucAddress += ADD_MOTION_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MotionActivation.reset();
			}
			else if( msgData.MotionAlarmActivation.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MotionAlarmActivation;
				object.sTime.ulTimeT = msgData.MotionAlarmActivation.timestamp();
				aucAddress += ADD_MOTION_ENABLE_ALARM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MotionAlarmActivation.reset();
			}
			else if( msgData.MajorHardwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MajorHardwareVersion;
				object.sTime.ulTimeT = msgData.MajorHardwareVersion.timestamp();
				aucAddress += ADD_MAJOR_HARDWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MajorHardwareVersion.reset();
			}
			else if( msgData.MinorHardwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MinorHardwareVersion;
				object.sTime.ulTimeT = msgData.MinorHardwareVersion.timestamp();
				aucAddress += ADD_MINOR_HARDWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MinorHardwareVersion.reset();
			}
			else if( msgData.RevisionHardwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RevisionHardwareVersion;
				object.sTime.ulTimeT = msgData.RevisionHardwareVersion.timestamp();
				aucAddress += ADD_REVISION_HARDWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RevisionHardwareVersion.reset();
			}
			else if( msgData.BleutoothRevisionNumber.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.BleutoothRevisionNumber;
				object.sTime.ulTimeT = msgData.BleutoothRevisionNumber.timestamp();
				aucAddress += ADD_BLUETOOTH_PROTOCOL_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BleutoothRevisionNumber.reset();
			}
			else if( msgData.MeasurePeriod.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MeasurePeriod;
				object.sTime.ulTimeT = msgData.MeasurePeriod.timestamp();
				aucAddress += ADD_MEASURE_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MeasurePeriod.reset();
			}
			else if( msgData.AlarmsAcknowlegment.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.AlarmsAcknowlegment;
				object.sTime.ulTimeT = msgData.AlarmsAcknowlegment.timestamp();
				aucAddress += ADD_ALARMS_ACKNOWLEDGMENT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AlarmsAcknowlegment.reset();
			}
			else if( msgData.EnablingTimeChange.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.EnablingTimeChange;
				object.sTime.ulTimeT = msgData.EnablingTimeChange.timestamp();
				aucAddress += ADD_ENABLE_TIME_CHANGE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.EnablingTimeChange.reset();
			}
			else if( msgData.DefaultTime.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.DefaultTime;
				object.sTime.ulTimeT = msgData.DefaultTime.timestamp();
				aucAddress += ADD_DEFAULT_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DefaultTime.reset();
			}
			else if( msgData.CommunicationPeriod.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.CommunicationPeriod;
				object.sTime.ulTimeT = msgData.CommunicationPeriod.timestamp();
				aucAddress += ADD_COMMUNICATION_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CommunicationPeriod.reset();
			}
			else if( msgData.PairingFrequency.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.PairingFrequency;
				object.sTime.ulTimeT = msgData.PairingFrequency.timestamp();
				aucAddress += ADD_PAIRING_FREQUENCY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PairingFrequency.reset();
			}
			else if( msgData.WeghthingFactor.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.WeghthingFactor;
				object.sTime.ulTimeT = msgData.WeghthingFactor.timestamp();
				aucAddress += ADD_WEIGHTHING_FACTOR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.WeghthingFactor.reset();
			}
			else if( msgData.LoraAppnonce.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LoraAppnonce;
				object.sTime.ulTimeT = msgData.LoraAppnonce.timestamp();
				aucAddress += ADD_LORA_APPNONCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LoraAppnonce.reset();
			}
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void DecoderSOFREL_IoT_SENSOR::SendUnsollData(std::string parameter)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
		return ;
	}
	std::string deviceId = Address.substr(0,found);

	memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
	std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
	devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	devioHistoRecord.usState = DEVIO_OK;

#define SET_HISTORICAL_RECORD(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_D(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	if( lastValidMsgData.Kind.valid()){SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);}
	if( lastValidMsgData.SNR.valid()){SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);}
	if( lastValidMsgData.LinkQuality.valid()){SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);}
	if( lastValidMsgData.SeqNumber.valid()){SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);}
	if( lastValidMsgData.RSSI.valid()){SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);}
	if( lastValidMsgData.SignalLevel.valid()){SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);}
	if( lastValidMsgData.fcnt.valid()){SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);}
	if( lastValidMsgData.HashAlarm.valid()){SET_HISTORICAL_RECORD(ADD_HASH_ALARM, DEVIO_DATA_BOOL, HashAlarm);}
	// Keep Alive
	if( lastValidMsgData.MajorSoftwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_MAJOR_SOFTWARE_VERSION, DEVIO_DATA_BYTE, MajorSoftwareVersion);}
	if( lastValidMsgData.MinorSoftwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_MINOR_SOFTWARE_VERSION, DEVIO_DATA_BYTE, MinorSoftwareVersion);}
	if( lastValidMsgData.RevisionSoftwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_REVISION_SOFTWARE_VERSION, DEVIO_DATA_BYTE, RevisionSoftwareVersion);}
	if( lastValidMsgData.MajorSBSFUVersion.valid()){SET_HISTORICAL_RECORD(ADD_MAJOR_SBSFU_VERSION, DEVIO_DATA_BYTE, MajorSBSFUVersion);}
	if( lastValidMsgData.MinorSBSFUVersion.valid()){SET_HISTORICAL_RECORD(ADD_MINOR_SBSFU_VERSION, DEVIO_DATA_BYTE, MinorSBSFUVersion);}
	if( lastValidMsgData.RevisionSBSFUVersion.valid()){SET_HISTORICAL_RECORD(ADD_REVISION_SBSFU_VERSION, DEVIO_DATA_BYTE, RevisionSBSFUVersion);}
	if( lastValidMsgData.MajorStackBleutoothVersion.valid()){SET_HISTORICAL_RECORD(ADD_MAJOR_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, MajorStackBleutoothVersion);}
	if( lastValidMsgData.MinorStackBleutoothVersion.valid()){SET_HISTORICAL_RECORD(ADD_MINOR_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, MinorStackBleutoothVersion);}
	if( lastValidMsgData.RevisionStackBleutoothVersion.valid()){SET_HISTORICAL_RECORD(ADD_REVISION_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, RevisionStackBleutoothVersion);}
	if( lastValidMsgData.BatteryLevel.valid()){SET_HISTORICAL_RECORD(ADD_SOF_BATTERY_LEVEL, DEVIO_DATA_BYTE, BatteryLevel);}
	if( lastValidMsgData.RAMError.valid()){SET_HISTORICAL_RECORD(ADD_RAM_ERROR, DEVIO_DATA_BOOL, RAMError);}
	if( lastValidMsgData.BatteryError.valid()){SET_HISTORICAL_RECORD(ADD_BATTERY_ERROR, DEVIO_DATA_BOOL, BatteryError);}
	if( lastValidMsgData.BluetoothCommError.valid()){SET_HISTORICAL_RECORD(ADD_BLUETOOTH_COMM_ERROR, DEVIO_DATA_BOOL, BluetoothCommError);}
	if( lastValidMsgData.LoRaWANCommError.valid()){SET_HISTORICAL_RECORD(ADD_LORAWAN_COMM_ERROR, DEVIO_DATA_BOOL, LoRaWANCommError);}
	if( lastValidMsgData.TemperatureSensorError.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_SENSOR_ERROR, DEVIO_DATA_BOOL, TemperatureSensorError);}
	if( lastValidMsgData.HumSensorError.valid()){SET_HISTORICAL_RECORD(ADD_HR_SENSOR_ERROR, DEVIO_DATA_BOOL, HumSensorError);}
	if( lastValidMsgData.AccelerometerError.valid()){SET_HISTORICAL_RECORD(ADD_ACCELEROMETER_ERROR, DEVIO_DATA_BOOL, AccelerometerError);}
	if( lastValidMsgData.Co2Error.valid()){SET_HISTORICAL_RECORD(ADD_CO2_SENSOR_ERROR, DEVIO_DATA_BOOL, Co2Error);}
	if( lastValidMsgData.WatchdogError.valid()){SET_HISTORICAL_RECORD(ADD_WATCHDOG_ERROR, DEVIO_DATA_BOOL, WatchdogError);}
	if( lastValidMsgData.ExternalFlashMemoryError.valid()){SET_HISTORICAL_RECORD(ADD_EX_FLASH_MEMORY_ERROR, DEVIO_DATA_BOOL, ExternalFlashMemoryError);}
	if( lastValidMsgData.InternalFlashMemoryError.valid()){SET_HISTORICAL_RECORD(ADD_EX_FLASH_MEMORY_ERROR, DEVIO_DATA_BOOL, InternalFlashMemoryError);}
	if( lastValidMsgData.SleepMode.valid()){SET_HISTORICAL_RECORD(ADD_SLEEP_MODE, DEVIO_DATA_BOOL, SleepMode);}
	if( lastValidMsgData.ReferenceTemp.valid()){SET_HISTORICAL_RECORD_D(ADD_TEMP_REFERENCE, ReferenceTemp);}
	if( lastValidMsgData.TrameRevisionNumber.valid()){SET_HISTORICAL_RECORD_D(ADD_FRAME_PROTOCOL_VERSION, TrameRevisionNumber);}
	// ERROR
	if( lastValidMsgData.LowBattery.valid()){SET_HISTORICAL_RECORD(ADD_SOF_LOW_BATTERY, DEVIO_DATA_BOOL, LowBattery);}
	if( lastValidMsgData.TempHighThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_TEMP_HIGHTHRESHOLD, DEVIO_DATA_BOOL, TempHighThreshold);}
	if( lastValidMsgData.TempLowThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_TEMP_LOWTHRESHOLD, DEVIO_DATA_BOOL, TempLowThreshold);}
	if( lastValidMsgData.HRHighThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_HR_HIGHTHRESHOLD, DEVIO_DATA_BOOL, HRHighThreshold);}
	if( lastValidMsgData.HRLowThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_HR_LOWTHRESHOLD, DEVIO_DATA_BOOL, HRLowThreshold);}
	if( lastValidMsgData.Co2HighThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_CO2_HIGHTHRESHOLD, DEVIO_DATA_BOOL, Co2HighThreshold);}
	if( lastValidMsgData.Co2LowThreshold.valid()){SET_HISTORICAL_RECORD(ADD_SOF_CO2_LOWTHRESHOLD, DEVIO_DATA_BOOL, Co2LowThreshold);}
	if( lastValidMsgData.MotionDetection.valid()){SET_HISTORICAL_RECORD(ADD_MOTION_DETECTION, DEVIO_DATA_BOOL, MotionDetection);}
	// CONF
	if( lastValidMsgData.BatteryThreshold.valid()){SET_HISTORICAL_RECORD(ADD_BATTERY_THRESHOLD, DEVIO_DATA_USHORT, BatteryThreshold);}
	if( lastValidMsgData.TempHighThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_HIGHTHRESHOLD_VALUE, DEVIO_DATA_DOUBLE, TempHighThresholdValue);}
	if( lastValidMsgData.TempLowThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_LOWTHRESHOLD_VALUE, DEVIO_DATA_DOUBLE, TempLowThresholdValue);}
	if( lastValidMsgData.TempHysteresis.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_HYSTERESIS, DEVIO_DATA_FLOAT, TempHysteresis);}
	if( lastValidMsgData.TempActivation.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_ENABLE, DEVIO_DATA_BOOL, TempActivation);}
	if( lastValidMsgData.TempAlarmActivation.valid()){SET_HISTORICAL_RECORD(ADD_TEMP_ENABLE_ALARM, DEVIO_DATA_BOOL, TempAlarmActivation);}
	if( lastValidMsgData.HRLowThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_HR_LOWTHRESHOLD_VALUE, DEVIO_DATA_USHORT, HRLowThresholdValue);}
	if( lastValidMsgData.HRHighThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_HR_HIGHTHRESHOLD_VALUE, DEVIO_DATA_USHORT, HRHighThresholdValue);}
	if( lastValidMsgData.HRHysteresis.valid()){SET_HISTORICAL_RECORD(ADD_HR_HYSTERESIS, DEVIO_DATA_USHORT, HRHysteresis);}
	if( lastValidMsgData.HRActivation.valid()){SET_HISTORICAL_RECORD(ADD_HR_ENABLE, DEVIO_DATA_BOOL, HRActivation);}
	if( lastValidMsgData.HRAlarmActivation.valid()){SET_HISTORICAL_RECORD(ADD_HR_ENABLE_ALARM, DEVIO_DATA_BOOL, HRAlarmActivation);}
	if( lastValidMsgData.Co2AverageThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_CO2_AVERAGETHRESHOLD_VALUE, DEVIO_DATA_USHORT, Co2AverageThresholdValue);}
	if( lastValidMsgData.Co2HighThresholdValue.valid()){SET_HISTORICAL_RECORD(ADD_CO2_HIGHTHRESHOLD_VALUE, DEVIO_DATA_USHORT, Co2HighThresholdValue);}
	if( lastValidMsgData.Co2Hysteresis.valid()){SET_HISTORICAL_RECORD(ADD_CO2_HYSTERESIS, DEVIO_DATA_USHORT, Co2Hysteresis);}
	if( lastValidMsgData.Co2Activation.valid()){SET_HISTORICAL_RECORD(ADD_CO2_ENABLE, DEVIO_DATA_BOOL, Co2Activation);}
	if( lastValidMsgData.Co2AlarmActivation.valid()){SET_HISTORICAL_RECORD(ADD_CO2_ENABLE_ALARM, DEVIO_DATA_BOOL, Co2AlarmActivation);}
	if( lastValidMsgData.Co2LedActivation.valid()){SET_HISTORICAL_RECORD(ADD_CO2_ENABLE_LED, DEVIO_DATA_BOOL, Co2LedActivation);}
	if( lastValidMsgData.MotionActivation.valid()){SET_HISTORICAL_RECORD(ADD_MOTION_ENABLE, DEVIO_DATA_BOOL, MotionActivation);}
	if( lastValidMsgData.MotionAlarmActivation.valid()){SET_HISTORICAL_RECORD(ADD_MOTION_ENABLE_ALARM, DEVIO_DATA_BOOL, MotionAlarmActivation);}
	if( lastValidMsgData.MajorHardwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_MAJOR_HARDWARE_VERSION, DEVIO_DATA_BYTE, MajorHardwareVersion);}
	if( lastValidMsgData.MinorHardwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_MINOR_HARDWARE_VERSION, DEVIO_DATA_BYTE, MinorHardwareVersion);}
	if( lastValidMsgData.RevisionHardwareVersion.valid()){SET_HISTORICAL_RECORD(ADD_REVISION_HARDWARE_VERSION, DEVIO_DATA_BYTE, RevisionHardwareVersion);}
	if( lastValidMsgData.BleutoothRevisionNumber.valid()){SET_HISTORICAL_RECORD_D(ADD_BLUETOOTH_PROTOCOL_VERSION, BleutoothRevisionNumber);}
	if( lastValidMsgData.MeasurePeriod.valid()){SET_HISTORICAL_RECORD(ADD_MEASURE_PERIOD, DEVIO_DATA_BYTE, MeasurePeriod);}
	if( lastValidMsgData.AlarmsAcknowlegment.valid()){SET_HISTORICAL_RECORD(ADD_ALARMS_ACKNOWLEDGMENT, DEVIO_DATA_BOOL, AlarmsAcknowlegment);}
	if( lastValidMsgData.EnablingTimeChange.valid()){SET_HISTORICAL_RECORD(ADD_ENABLE_TIME_CHANGE, DEVIO_DATA_BOOL, EnablingTimeChange);}
	if( lastValidMsgData.DefaultTime.valid()){SET_HISTORICAL_RECORD(ADD_DEFAULT_TIME, DEVIO_DATA_BOOL, DefaultTime);}
	if( lastValidMsgData.CommunicationPeriod.valid()){SET_HISTORICAL_RECORD(ADD_COMMUNICATION_PERIOD, DEVIO_DATA_USHORT, CommunicationPeriod);}
	if( lastValidMsgData.PairingFrequency.valid()){SET_HISTORICAL_RECORD(ADD_PAIRING_FREQUENCY, DEVIO_DATA_UINT, PairingFrequency);}
	if( lastValidMsgData.WeghthingFactor.valid()){SET_HISTORICAL_RECORD(ADD_WEIGHTHING_FACTOR, DEVIO_DATA_USHORT, WeghthingFactor);}
	if( lastValidMsgData.LoraAppnonce.valid()){SET_HISTORICAL_RECORD(ADD_LORA_APPNONCE, DEVIO_DATA_BOOL, LoraAppnonce);}
	// DATA
	for (PeriodicDataMapTemp::iterator it = lastValidMsgData.periodicTemp.begin(); it != lastValidMsgData.periodicTemp.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SOF_TEMP;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapHum::iterator it = lastValidMsgData.periodicHum.begin(); it != lastValidMsgData.periodicHum.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SOF_HUM;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
		devioHistoRecord.sValue.us = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCO2::iterator it = lastValidMsgData.periodicCO2.begin(); it != lastValidMsgData.periodicCO2.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SOF_CO2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
		devioHistoRecord.sValue.us = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}
}

void DecoderSOFREL_IoT_SENSOR::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND,	DEVIO_DATA_USHORT, isFr? "TypeMessage":"MessageKind", "", Model, deviceID, "","",OneDevice);
	// DATA
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SOF_TEMP, DEVIO_DATA_DOUBLE,"Temperature","", Model, deviceID, "","Temperature",OneDevice);
	// KEEP ALIVE - NUMERO DE VERSION SOFTWARE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAJOR_SOFTWARE_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMajeureSoftware":"MajorSoftwareVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MINOR_SOFTWARE_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMineureSoftware":"MinorSoftwareVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVISION_SOFTWARE_VERSION, DEVIO_DATA_BYTE, isFr? "RevisionVersionSoftware":"RevisionSoftwareVersion", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE - NUMERO DE VERSION SBSFU
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAJOR_SBSFU_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMajeureSBSFU":"MajorSBSFUVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MINOR_SBSFU_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMineureSBSFU":"MinorSBSFUVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVISION_SBSFU_VERSION, DEVIO_DATA_BYTE, isFr? "RevisionVersionSBSFU":"RevisionSBSFUVersion", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE -NUMERO DE VERSION STACK BLUETOOTH
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAJOR_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMajeureStackBluetooth":"BluetoothStackMajorVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MINOR_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMineureStackBluetooth":"BluetoothStackMinorVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVISION_STACK_BLUETOOTH_VERSION, DEVIO_DATA_BYTE, isFr? "RevisionVersionStackBluetooth":"BluetoothStackRevisionVersion", "", Model, deviceID, "", "", OneDevice);	
	// KEEP ALIVE - NIVEAU DE LA BATTERIE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SOF_BATTERY_LEVEL, DEVIO_DATA_BYTE, isFr? "NiveauBatterie":"BatteryLevel", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE - AUTOTEST
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_RAM_ERROR, DEVIO_DATA_BOOL, isFr? "ErrorRAM":"RAMError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_ERROR, DEVIO_DATA_BOOL, isFr? "ErrorBatterie":"BatteryError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BLUETOOTH_COMM_ERROR, DEVIO_DATA_BOOL, isFr? "ErreurCommBluetooth":"BluetoothCommError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LORAWAN_COMM_ERROR, DEVIO_DATA_BOOL, isFr? "ErreurCommLoRaWAN":"LoRaWANCommError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_SENSOR_ERROR, DEVIO_DATA_BOOL, isFr? "Temp_ErreurCapteur":"Temp_SensorError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ACCELEROMETER_ERROR, DEVIO_DATA_BOOL, isFr? "ErreurAccelerometre":"AccelerometerError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_WATCHDOG_ERROR, DEVIO_DATA_BOOL, isFr? "ErrorWatchdog":"WatchdogError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_EX_FLASH_MEMORY_ERROR, DEVIO_DATA_BOOL, isFr? "ErreurMemoireFlashExterne":"ExternalFlashMemoryError", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_IN_FLASH_MEMORY_ERROR, DEVIO_DATA_BOOL, isFr? "ErreurMemoireFlashInterne":"InternalFlashMemoryError", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE - MISE EN VEILLE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SLEEP_MODE, DEVIO_DATA_BOOL, isFr? "ModeVeille":"SleepMode", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE - TEMPERATURE DE REFERENCE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_REFERENCE, DEVIO_DATA_DOUBLE, isFr? "Temp_Reference":"Temp_Reference", "", Model, deviceID, "", "", OneDevice);
	// KEEP ALIVE - VERSION DE PROTOCOLE DES TRAMES LORAWAN
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FRAME_PROTOCOL_VERSION, DEVIO_DATA_DOUBLE, isFr? "VersionProtocoleTrame":"FrameProtocolVersion", "", Model, deviceID, "", "", OneDevice);
	// ERROR - ALARME BATTERIE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SOF_LOW_BATTERY, DEVIO_DATA_BOOL, isFr? "BatterieFaible":"LowBattery", "", Model, deviceID, "", "", OneDevice);
	// ERROR - ALARME TEMPERATURE
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_TEMP_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "Temp_SeuilHaut":"Temp_HighThreshold","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_TEMP_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "Temp_SeuilBas":"Temp_LowThreshold","",Model,deviceID, "","",OneDevice);
	// ERROR - ALARME ACCELEROMETRE/DETECTION DE MOUVEMENT
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MOTION_DETECTION, DEVIO_DATA_BOOL,isFr? "MOT_Detection":"MOT_Detection","",Model,deviceID, "","",OneDevice);
	// CONF- BATTERIE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_THRESHOLD, DEVIO_DATA_BYTE, isFr? "SeuilAlarmBatterie":"BatteryThreshold", "", Model, deviceID, "", "", OneDevice);
	// CONF - MESURE DE TEMPERATURE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_LOWTHRESHOLD_VALUE, DEVIO_DATA_DOUBLE, isFr? "Temp_ValeurSeuilBas":"Temp_LowThresholdValue", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_HIGHTHRESHOLD_VALUE, DEVIO_DATA_DOUBLE, isFr? "Temp_ValeurSeuilHaut":"Temp_HighThresholdValue", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_HYSTERESIS, DEVIO_DATA_FLOAT, isFr? "Temp_Hysteresis":"Temp_Hysteresis", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_ENABLE, DEVIO_DATA_BOOL, isFr? "Temp_Activation":"Temp_Enabling", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP_ENABLE_ALARM, DEVIO_DATA_BOOL, isFr? "Temp_ActivationAlarme":"Temp_EnablingAlarm", "", Model, deviceID, "", "", OneDevice);
	// CONF - DETECTION DE MOUVEMENT
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MOTION_ENABLE, DEVIO_DATA_BOOL, isFr? "MOT_Activation":"MOT_Enabling", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MOTION_ENABLE_ALARM, DEVIO_DATA_BOOL, isFr? "MOT_ActivationAlarme":"MOT_EnablingAlarm", "", Model, deviceID, "", "", OneDevice);
	// CONF - NUMERO DE VERSION HARDWARE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAJOR_HARDWARE_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMajeureHardware":"MajorHardwareVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MINOR_HARDWARE_VERSION, DEVIO_DATA_BYTE, isFr? "VersionMineureHardware":"MinorHardwareVersion", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVISION_HARDWARE_VERSION, DEVIO_DATA_BYTE, isFr? "RevisionVersionHardware":"RevisionHardwareVersion", "", Model, deviceID, "", "", OneDevice);
	// CONF - NUMERO DE VERSION DU PROTOCOLE BLUETOOTH
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BLUETOOTH_PROTOCOL_VERSION, DEVIO_DATA_DOUBLE, isFr? "VersionProtocoleBluetooth":"BluetoothProtocolVersion", "", Model, deviceID, "", "", OneDevice);
	// CONF - PERIODE DE MESURE
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MEASURE_PERIOD, DEVIO_DATA_BYTE, isFr? "PeriodeMesure":"MeasurePeriod", "", Model, deviceID, "", "", OneDevice);
	// CONF - ACQUITTEMENT DES ALARMES
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ALARMS_ACKNOWLEDGMENT, DEVIO_DATA_BOOL,isFr? "AquittementAlarmes":"AlarmsAcknowlegment","",Model,deviceID, "","",OneDevice);
	// CONF - CHANGEMENT D’HEURE (ETE/HIVER)
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ENABLE_TIME_CHANGE, DEVIO_DATA_BOOL, isFr ? "ActivationChangementHeure": "EnablingTimeChange","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_DEFAULT_TIME, DEVIO_DATA_BOOL, isFr? "HeureDefaut": "DefaultTime","",Model,deviceID, "","",OneDevice);
	// CONF - LORA APPNONCE
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_LORA_APPNONCE, DEVIO_DATA_BOOL, isFr ? "LoraAppnonce": "LoraAppnonce","",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_COMMUNICATION_PERIOD, DEVIO_DATA_USHORT, isFr? "PeriodeCommunication": "CommunicationPeriod","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PAIRING_FREQUENCY, DEVIO_DATA_UINT, isFr? "FrequenceAppairage": "PairingFrequency","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_WEIGHTHING_FACTOR, DEVIO_DATA_USHORT, isFr? "FacteurPonderation": "WeghthingFactor","",Model,deviceID, "","",OneDevice);


	if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_S || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HASH_ALARM,	DEVIO_DATA_BOOL, isFr? "AlarmeHash":"HashAlarm", "", Model, deviceID, "","",OneDevice);
	}

	if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S || 
		m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		// DATA
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SOF_HUM, DEVIO_DATA_USHORT,isFr? "Humidite":"Humidity","", Model, deviceID, "","Humidite",OneDevice);
		// KEEP ALIVE - AUTOTEST
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_SENSOR_ERROR, DEVIO_DATA_BOOL, isFr? "HR_ErreurCapteur":"HR_SensorError", "", Model, deviceID, "", "", OneDevice);
		// ERROR - ALARME HUMIDITE
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_HR_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HR_SeuilHaut":"HR_HighThreshold","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_HR_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HR_SeuilBas":"HR_LowThreshold","",Model,deviceID, "","",OneDevice);
		// CONF - MESURE D’HUMIDITE
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_LOWTHRESHOLD_VALUE, DEVIO_DATA_USHORT, isFr? "HR_ValeurSeuilBas":"HR_LowThresholdValue", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_HIGHTHRESHOLD_VALUE, DEVIO_DATA_USHORT, isFr? "HR_ValeurSeuilHaut":"HR_HighThresholdValue", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_HYSTERESIS, DEVIO_DATA_USHORT, isFr? "HR_Hysteresis":"HR_Hysteresis", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_ENABLE, DEVIO_DATA_BOOL, isFr? "HR_Activation":"HR_Enabling", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HR_ENABLE_ALARM, DEVIO_DATA_BOOL, isFr? "HR_ActivationAlarme":"HR_EnablingAlarm", "", Model, deviceID, "", "", OneDevice);
	}

	if(m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2 || m_model == MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S)
	{
		// DATA
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SOF_CO2, DEVIO_DATA_USHORT,"Co2","", Model, deviceID, "","ppm",OneDevice);
		// KEEP ALIVE - AUTOTEST
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_SENSOR_ERROR, DEVIO_DATA_BOOL, isFr? "Co2_ErreurCapteur":"Co2_SensorError", "", Model, deviceID, "", "", OneDevice);
		// ERROR - ALARME CO2
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_CO2_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "Co2_SeuilHaut":"Co2_HighThreshold","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SOF_CO2_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "Co2_SeuilBas":"Co2_LowThreshold","",Model,deviceID, "","",OneDevice);
		// CONF - MESURE DE CO2
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_AVERAGETHRESHOLD_VALUE, DEVIO_DATA_USHORT, isFr? "Co2_ValeurSeuilMoyen":"Co2_AverageThresholdValue", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_HIGHTHRESHOLD_VALUE, DEVIO_DATA_USHORT, isFr? "Co2_ValeurSeuilHaut":"Co2_HighThresholdValue", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_HYSTERESIS, DEVIO_DATA_USHORT, isFr? "Co2_Hysteresis":"Co2_Hysteresis", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_ENABLE, DEVIO_DATA_BOOL, isFr? "Co2_Activation":"Co2_Enabling", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_ENABLE_ALARM, DEVIO_DATA_BOOL, isFr? "Co2_ActivationAlarme":"Co2_EnablingAlarm", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CO2_ENABLE_LED, DEVIO_DATA_BOOL, isFr? "Co2_ActivationLed":"Co2_EnablingLed", "", Model, deviceID, "", "", OneDevice);
	}
}
}}
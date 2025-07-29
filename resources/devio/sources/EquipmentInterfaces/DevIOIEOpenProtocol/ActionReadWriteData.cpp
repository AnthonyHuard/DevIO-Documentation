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
#pragma warning( disable : 4275 4786 4503 4251 4996 4005)
#endif
#include <time.h>
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadWriteData.h"
#include <iostream>
#include <iomanip>
#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>
#define NUL '\0'
#include "boost/regex.hpp"
#include "boost/lexical_cast.hpp"
#include "MIDdata.h"
#include <array>


namespace DevIO { namespace IEOpenProtocol {

ActionData::ActionData(Equipment & equipment)
	: Action(equipment)
{

}

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_nbRetry(0)
{

}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState(m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION);
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for (USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++)
	{
		if (m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
			m_readWriteRequest->sObject[usDataIndex].usState = usState;
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

void ActionReadWriteData::setDataState(USHORT usDataIndex, USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	if (m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

USHORT ActionData::parseResponse(std::string const& midCode, const std::string& response)
{
	if (midCode.length() < 7)
		return DEVIO_BAD_CONFIG;

	USHORT nRevNum = m_equipment.getRevNumParam();
	std::string SerialNumber;
	std::string responseMid = "MID" + response.substr(4, 4);
	if (responseMid == "MID0002")
	{
		if (nRevNum >= 5)
		{//*** Serial Number Check rev 5 et Sup.
			if (response.length() >= 163)
			{
				SerialNumber = response.substr(153, 10);
				size_t pos = SerialNumber.find_first_of(" ");
				if (pos != std::string::npos)
				{
					SerialNumber.erase(pos, SerialNumber.length());
				}
			}
			else
				return DEVIO_BAD_CONFIG;
		}
		else
			SerialNumber = "NOT_CHECKED";

		m_equipment.setSerialNumber(SerialNumber);
	}

	if (responseMid == "MID0004")
	{
		if (atoi(response.substr(20, 4).c_str()) == 1)
		{//case cnx equip
			if (atoi(response.substr(24, 2).c_str()) == 96)//code already cnx
			{//l'outil est déjà connecté avec un client
				SerialNumber = "ALREADY";
				m_equipment.setSerialNumber(SerialNumber);
			}
		}
	}

	if (responseMid == "MID9999" || (responseMid == "MID0005" && !m_equipment.messageAck()))
	{
		return DEVIO_NO_DATA;
	}
	return DEVIO_OK;
}

std::string ActionData::lrZeropadd(std::string const& strValue, USHORT lng, bool RL)
{
	std::ostringstream oss;
	if (!RL || strValue.size() < lng)
	{
		if (RL)
			oss << std::setfill('0') << std::setw(lng) << strValue;
		else
			oss << std::setfill('0') << std::setw(lng) << strValue.size();
	}
	else
		return strValue;

	return oss.str();
}

std::string getOPdateTime()
{
	time_t temps;
	struct tm datetime;
	char  OPdateTime[32];
	time(&temps);
	datetime = *localtime(&temps);
	//format open protocol YYYY-MM-DD:HH:MM:SS 
	strftime(OPdateTime, 32, "%Y-%m-%d:%H:%M:%S", &datetime);
	return OPdateTime;
}

void traceMid2500_param(std::string const& midData, size_t& nb)
{
	if (midData.length() - nb < 8)
	{
		nb = midData.length();
		return;
	}
	std::string paramtype = midData.substr(nb,5),
		paramlen = midData.substr(nb+5, 3);
}

void traceMid2500_001(std::string const& midData)
{
	if (midData.length() < 6)
		return;

	std::string nodeType = midData.substr(0,3),
		nbparam = midData.substr(3,3);
	int nbp = atoi(nbparam.c_str());
	size_t nbc = 0;
	for (int i = 0; i < nbp; ++i)
		traceMid2500_param(midData.substr(6), nbc);

	std::string nbchildren = midData.substr(6,3);
}

void traceMid2500_002(std::string const& midData)
{
}

void traceMid2500(std::string const& midData, std::string const &rev)
{
	rev == "001" ? traceMid2500_001(midData) : rev == "002" ? traceMid2500_002(midData) : (void)0;
}

USHORT ActionData::parseMID(bool &read, DEVIO_SRV_OBJECT & object, std::string & command, std::string& midCode, std::string const& parameters) const
{
	std::string midName = std::string(reinterpret_cast<const char*>(object.aucAddress));
	std::string midParameters = parameters.empty() ? std::string(reinterpret_cast<const char*>(object.aucParameters)) : parameters;
	USHORT usDataType = object.usType;
	std::string strMidVal;
	USHORT usMidValue = 0;
	int nMidValue = 0;

	//*** Param glob passés par l'IE a utiliser par défaut si par de parametres dans la requête
	std::string RevNum = boost::lexical_cast<std::string>(m_equipment.getRevNumParam());
	std::string RevRes = boost::lexical_cast<std::string>(m_equipment.getNumRevRES());

	bool blnAckMode = m_equipment.getSafeMode();
	std::string SeqNum;

	DevIO::kit::RefValue devioValue((e_DEVIO_Objects)usDataType, object.sValue);

	switch (usDataType)
	{
	case DEVIO_DATA_BOOL:
	case DEVIO_DATA_USHORT:
		devioValue >> usMidValue;
		break;
	case DEVIO_DATA_INT:
		devioValue >> nMidValue;
		break;
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRING:
		devioValue >> strMidVal;
		break;
	}


	if (midName == "MID0001") //MID0001 Start Com
	{
		if (usMidValue >= 1)
		{
			command += "00200001";//start
			if (midParameters == "")
				command += lrZeropadd(RevNum, 3, true);
			else
				command += lrZeropadd(boost::lexical_cast<std::string>(midParameters), 3, true);

			command += "0    00  ";
			read = true;
			midCode = "MID0002";
		}
		else //stop
		{
			command = "00200003001         ";
			read = false;
			midCode = "MID0005";
		}
		return DEVIO_OK;
	}
	if (midName == "MID0003") //Application Communication stop
	{
		command = "00200003001         ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0005")
	{//POsitive ack
		command = "00240005001         ";
		command += lrZeropadd(boost::lexical_cast<std::string>(atoi(midParameters.substr(3, 4).c_str())), 4, true);
		read = false;
		midCode = "";
		return DEVIO_OK;
	}
	if (midName == "MID0062")
	{//POsitive ack
		command = "00200062001         ";
		read = false;
		midCode = "";
		return DEVIO_OK;
	}
	if (midName == "MID0072")
	{//POsitive ack
		command = "00200072001         ";
		read = false;
		return DEVIO_OK;
	}
	if (midName == "MID0006")
	{//Generic Application data message request 
		std::string midHeader = "0006001         ";
		std::string midData = lrZeropadd(boost::lexical_cast<std::string>(midParameters), 4, true);
		USHORT midLength = boost::numeric_cast<USHORT>(20 + midData.size());
		std::string strmidLength = lrZeropadd(boost::lexical_cast<std::string>(midLength), 4, true);
		if (midLength == 20)
			command = "";
		else
			command = strmidLength + midHeader + midData;

		read = false;
		midCode = "MID" + command.substr(20, 4);
		return DEVIO_OK;
	}
	if (midName == "MID0008")
	{//Generic  Application data message subscription  
		std::string midHeader = "0008001         ";
		USHORT midLength = boost::numeric_cast<USHORT>(20 + midParameters.size());
		std::string strmidLength = lrZeropadd(boost::lexical_cast<std::string>(midLength), 4, true);
		if (midLength == 20)
			command = "";
		else
			command = strmidLength + midHeader + midParameters;

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0009")
	{//Generic  Application data message unsubscription  
		std::string midHeader = "0009001         ";
		USHORT midLength = boost::numeric_cast<USHORT>(20 + midParameters.size());
		std::string strmidLength = lrZeropadd(boost::lexical_cast<std::string>(midLength), 4, true);
		if (midLength == 20)
			command = "";
		else
			command = strmidLength + midHeader + midParameters;

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0010")
	{// Parameter set ID upload request
		command = "00200010";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
		command += "         ";
		read = false;
		midCode = "MID0011";
		return DEVIO_OK;
	}
	if (midName == "MID0012")
	{// Parameter set data upload request 
		command = "00230012";
		command += lrZeropadd(midParameters, 3, true);//rev number MID0013
		command += "         ";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);//PSET ID 
		read = true;
		midCode = "MID0013";
		return DEVIO_OK;
	}
	if (midName == "MID0014")
	{//Parameter set selected 
		if (usMidValue >= 1)
		{
			if (blnAckMode)
				command = "00200014001         ";//subscribe with NO ACK
			else
				command = "002000140011        ";//subscribe
		}
		else
		{
			command = "002000170011        ";//unsubscribe
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0017")
	{//Parameter set selected 
		if (usMidValue >= 1)
		{
			if (blnAckMode)
				command = "00200017001         ";//subscribe with NO ACK
			else
				command = "002000170011        ";//subscribe
		}
		else
		{
			command = "002000170011        ";//unsubscribe
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0018")
	{//Select PSET
		command = "00230018001         ";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0019")
	{//Set PSET batch size
		std::string pset;
		size_t p;
		if ((p = midParameters.find('/')) != std::string::npos)
		{
			if (p <= 3)
				RevRes = midParameters.substr(0, p);
			if (midParameters.length() > p + 1 && midParameters.length() <= p + 5)
				pset = midParameters.substr(p + 1);
		}
		else if (!midParameters.empty() && midParameters.length() <= 3)
		{
			RevRes = "001";
			pset = midParameters;
		}
		RevRes = lrZeropadd(RevRes, 3, true);
		pset = lrZeropadd(pset, 3, true);

		command = (RevRes == "001") ? "00250019":"00270019";
		command += RevRes;
		command += std::string(9, ' ');
		command += pset;

		if(RevRes == "001")
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);//batch size
		else
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 4, true);//batch size

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0020")
	{//ReSet PSET batch counter
		command = "00230020001         ";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0021")
	{//Lock at batch done subscribe 
		if (usMidValue >= 1)
		{
			if (blnAckMode)
				command = "00200021001         ";//subscribe with no ack
			else
				command = "002000210011        ";//subscribe
		}
		else
		{
			command = "00200024001         ";//unsubscribe
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0030")
	{//Job ID upload request 
		command = "00200030";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
		command += "         ";
		read = true;
		midCode = "MID0031";
		return DEVIO_OK;
	}

	if (midName == "MID0032")
	{//Job Data upload request 
		if (atoi(midParameters.c_str()) < 2)
			command = "00220032";
		else
			command = "00240032";

		command += lrZeropadd(midParameters, 3, true);//rev number MID0033
		command += "         ";

		if (atoi(midParameters.c_str()) < 2)
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);//JOB ID rev 0-1
		else
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 4, true);//JOB ID rev 2-3

		read = true;
		midCode = "MID0033";
		return DEVIO_OK;
	}
	if (midName == "MID0034")
	{//Job info subscribe 
		if (usMidValue >= 1)
		{
			command = "00200034";//subscribe
			command += lrZeropadd(midParameters, 3, true);//rev number MID0035
			command += "1        ";
		}
		else
		{
			command = "00200037";//unsubscribe
			command += lrZeropadd(midParameters, 3, true);//rev number MID0035
			command += "         ";
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0037")
	{//Job info unsubscribe
		command = "00200037";//unsubscribe
		command += lrZeropadd(midParameters, 3, true);//rev number MID0035
		command += "         ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0038")
	{// Select Job 
		if (atoi(midParameters.c_str()) == 1)
		{//rev num en parametre
			command = "00220038001         ";
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);//JOB ID rev 1 length = 2
		}
		else
		{
			command = "00240038002         ";
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 4, true);//JOB ID rev 2 length = 4
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0039")
	{// Job restart 
		if (atoi(midParameters.c_str()) == 1)
		{
			command = "00220039001         ";
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);//JOB ID rev 1
		}
		else
		{
			command = "00240039002         ";
			command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 4, true);//JOB ID rev 2
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0040")
	{//tool data upload request
		command = "00200040";
		command += lrZeropadd(midParameters, 3, true);//rev number MID0041
		command += std::string(9, ' ');
		read = true;
		midCode = "MID0041";
		return DEVIO_OK;
	}
	if (midName == "MID0042")
	{//Disable tool 
		if (usMidValue >= 1)
			command = "00200042001         ";//disable
		else
			command = "00200043001         ";//enable

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0043")
	{//Enable tool
		if (usMidValue >= 1)
			command = "00200043001         ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0044")
	{//disconnect tool request
		if (usMidValue >= 1)
			command = "00200044001         ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0045")
	{//Set calibration value request
		command = "00310045001         ";
		command += "01";//unit
		command += boost::lexical_cast<std::string>(midParameters);
		command += "02";//calibration value
		command += lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 6, true);
		read = true;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0046")
	{//Set primary tool request
		command = "00240046001         ";
		command += "01";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);
		read = true;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0047")
	{//tool pairing handling
		command = "00240047001         ";
		command += "01";
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);
		read = true;
		if (usMidValue == 3)
			midCode = "MID0048";
		else
			midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0060")
	{//Last tightening result data subscribe 
		USHORT prmRveResults = m_equipment.getNumRevRES();
		if (usMidValue != 0)
		{
			Interface::global().setNumRevRES(usMidValue);
			prmRveResults = usMidValue;
		}
		command = "00200060";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		if (blnAckMode)
			command += "0        ";
		else
			command += "1        ";

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0062")
	{//Last tightening result acknowledge
		USHORT prmRveResults = m_equipment.getNumRevRES();
		command = "00200062";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		command += std::string(9, 0x20);
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID0063")
	{//Last tightening result data unsubscribe 
		std::string RevRes = boost::lexical_cast<std::string>(m_equipment.getNumRevRES());
		command = "00200063";
		command += lrZeropadd(RevRes, 3, true);
		command += std::string(9, 0x20);
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0064")
	{//Old tightening result upload request
		std::string RevRes = "001"; // Parametre data / bloc
		if (midParameters.length() == 3 || midParameters.length() == 4)
		{
			RevRes = midParameters.substr(0, 3);
			midParameters.erase(0, 3);
		}
		else if (midParameters.length() == 1)
			RevRes = "010";
		if (atoi(RevRes.c_str()) < 10)
			command = "0030";
		else if (RevRes == "010")
			command = "0031";
		else
			return DEVIO_NO_OK;
		command += "0064";
		command += lrZeropadd(RevRes, 3, true);
		command += std::string(9, 0x20);
		command += lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 10);
		if (RevRes == "010" && midParameters.length() == 1)
			command += midParameters;
		else if (RevRes == "010")
			return DEVIO_NO_OK;
		read = true;
		midCode = "MID0065";
		return DEVIO_OK;
	}

	if (midName == "MID0070")
	{//Alarm subscribe 
		if (usMidValue >= 1)
		{
			command = "00200070";//subscribe
			command += lrZeropadd(midParameters, 3, true);
			if (blnAckMode)
				command += "0        ";
			else
				command += "1        ";
		}
		else
		{
			command = "00200073";//unsubscribe
			command += lrZeropadd(midParameters, 3, true);
			command += "         ";
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0073")
	{
		if (usMidValue >= 1)
		{
			command = "00200073";//unsubscribe
			command += "            ";
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID0078")
	{// Acknowledge alarm remotely on controller 
		command = "00200078001         ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0080")
	{// Read time upload request 
		command = "00200080001         ";
		read = true;
		midCode = "MID0081";
		return DEVIO_OK;
	}

	if (midName == "MID0082")
	{//Set Time
		//Date time format OpenProtocole = YYYY-MM-DD:HH:MM:SS
		command = "00390082001";
		//Date time format = YYYY-MM-DD:HH:MM:SS
		command += "         ";
		if (strMidVal.length() != 19)//si pas de valeur on envois localtime
			command += getOPdateTime();
		else
			command += strMidVal;
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0111")
	{//Display user text on graph
		command = "01370111001";
		command += std::string(9, ' ');

		std::string removalCondition;
		std::string textDuration;
		size_t p;
		if ((p = midParameters.find('/')) != std::string::npos)
		{
			if (p <= 4)
				textDuration = midParameters.substr(0, p);
			if (midParameters.length() > p + 1 && midParameters.length() <= p + 2)
				removalCondition = midParameters.substr(p + 1);
		}
		else if (!midParameters.empty() && midParameters.length() <= 4)
		{
			removalCondition = std::string("0");
			textDuration = midParameters;
		}
		removalCondition = lrZeropadd(removalCondition, 1, true);
		textDuration = lrZeropadd(textDuration, 4, true);

		command += "01" + textDuration;
		command += "02" + removalCondition;
		command += lrZeropadd(boost::lexical_cast<std::string>(strMidVal), 2, true);//TEXT LINES
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0113")
	{//Flash green light on tool
		command = "00200113001";
		command += std::string(9, ' ');
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0120")
	{
		USHORT prmRveResults = m_equipment.getNumRevRES();
		if (usMidValue != 0)
		{
			Interface::global().setNumRevRES(usMidValue);
			prmRveResults = usMidValue;
		}
		command = "00200120";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		if (blnAckMode)
			command += "0        ";
		else
			command += "1        ";

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0126")
	{//Last tightening result acknowledge
		USHORT prmRveResults = m_equipment.getNumRevRES();
		command = "00200126";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		command += std::string(9, 0x20);
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID0150")
	{//Identifier download request
		std::string midHeader = "0150001";
		midHeader += std::string(9, ' ');
		std::string midData = strMidVal;
		USHORT midLength = boost::numeric_cast<USHORT>(20 + midData.size());
		std::string strmidLength = lrZeropadd(boost::lexical_cast<std::string>(midLength), 4, true);
		if (midLength == 20)
			command = "";
		else
			command = strmidLength + midHeader + midData;

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0216")
	{// Relay function subscribe
		command = "00230216";
		if (midParameters.length() >= 3)
			command += midParameters.substr(0, 3);
		else
			command += "001";
		if (blnAckMode)
			command += "0";
		else
			command += "1";

		command += std::string(8, ' ');
		if (midParameters.length() == 7)
			command += midParameters.substr(4, 3);
		else
			command += lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 3, true);

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0219")
	{// Relay function subscribe
		command = "00230219001";
		if (blnAckMode)
			command += "0";
		else
			command += "1";

		command += std::string(8, ' ');
		command += lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 3, true);

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID0300")
	{// Histogram upload request 
		command = "00290300001         "; //fixed rev 1 
		command += "01";//param 1 PSET ID
		command += lrZeropadd(midParameters, 3, true);
		command += "02";//Histogram type -> 00=Torque 01=Angle 02=Current 03=Prevail torque 04=Self tap 05=Rundown angle
		command += lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 2, true);
		read = true;
		midCode = "MID0301";
		return DEVIO_OK;
	}

	if (midName == "MID0500")
	{// Motor tuning result data subscribe
		if (usMidValue >= 1)
			command = "00200500001         ";//subscribe MID500
		else
			command = "00200503001         ";//unsubscribe MID503
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID7722")
	{//SETI-TEC: Last cycle result data acknowledge
		USHORT prmRveResults = m_equipment.getNumRevRES();
		command = "00207722";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		command += "         ";
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID9999")
	{
		command += "00209999001 0000    ";
		read = false;
		midCode = "MID9999";
		return DEVIO_OK;
	}

	//*****************************************************************************************************************************//
	//***												MID SPECIFIQUES DESOUTTER   											***//
	//*****************************************************************************************************************************//
	if (midName == "MID7402")
	{//Result per phase subscribe
		//7402 subs 7403 unsub
		if (usMidValue == 1)
			command = "00207402001         ";
		else
			command = "00207403001         ";

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}
	if (midName == "MID7403")
	{//Result per phase unsubscribe
		if (usMidValue == 1)
			command = "00207403001         ";

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID7408")
	{//Curve of a cycle subscribe
		//7408 subs 7409 unsub
		m_equipment.m_tighteningParameters.curveType = usMidValue;
		command = "0020740800110101    ";

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID7409")
	{//Curve of a cycle unsubscribe
		if (usMidValue == 1)
			command = "0020740900110101    ";
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID7412")
	{//Cycle-PSET / Phase-Step parameters request
		if (nMidValue > 0)
		{
			std::string strParam = lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 5);
			std::string strP = "01" + strParam.substr(0, 3) + "02" + strParam.substr(3, 2);
			command = "00297412";//11
			if (midParameters.size() < 1)
				command += "001";
			else
				command += lrZeropadd(midParameters, 3, true);
//			command += "0101";//params Cell ID et Spindle ID 4
			command += "    ";//params Cell ID et Spindle ID 4
			command += "     ";//spare 5 spaces
			command += strP;//Datafield 9
			midCode = "MID7413";
		}
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID7418")
	{//Select PSET within Time frame (wifi tools)
		if (nMidValue > 0)
		{
			std::string strParam = lrZeropadd(boost::lexical_cast<std::string>(nMidValue), 5);
			std::string strP = "01" + strParam.substr(0, 3) + "02" + strParam.substr(3, 2);
			command = "00297418";//11
			if (midParameters.size() < 1)
				command += "001";
			else
				command += lrZeropadd(midParameters, 3, true);
			command += "0101";//params Cell ID et Spindle ID 4
			command += "     ";//spare 5 spaces
			command += strP;//Datafield 9
			midCode = "MID7419";
		}
		read = false;
		return DEVIO_OK;
	}
	if (midName == "MID7420")
	{//Select PSET within Time frame (wifi tools)
		if (usMidValue > 0)
		{
			std::string strP = "01" + lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
			command = "00297420001";//11
			command += "0101";//params Cell ID et Spindle ID 4
			command += std::string(5, ' ');
			command += strP;//Datafield 9
			midCode = "MID0005";
		}
		read = false;
		return DEVIO_OK;
	}
	if (midName == "MID7423")
	{//Select PSET within Time frame (wifi tools)
		if (usMidValue > 0)
		{
			std::string strP = "01" + lrZeropadd(boost::lexical_cast<std::string>(usMidValue), 3, true);
			command = "00297423";//11
			if (midParameters.size() < 1)
				command += "001";
			else
				command += lrZeropadd(midParameters, 3, true);
			command += "0101";//params Cell ID et Spindle ID 4
			command += std::string(5, ' ');
			command += strP;//Datafield 9
			midCode = "MID0005";
		}
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID7720")
	{//Last cycle result data subscribe 
		USHORT prmRveResults = m_equipment.getNumRevRES();
		if (usMidValue != 0)
		{
			Interface::global().setNumRevRES(usMidValue);
			prmRveResults = usMidValue;
		}
		command = "00207720";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRveResults), 3, true);
		if (blnAckMode)
			command += "0" + std::string(8, ' ');
		else
			command += "1" + std::string(8, ' ');

		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID7722")
	{//Last cycle result acknowledge
		USHORT prmRevResults = m_equipment.getNumRevRES();
		command = "00207722";
		command += lrZeropadd(boost::lexical_cast<std::string>(prmRevResults), 3, true);
		command += std::string(9, ' ');
		read = false;
		return DEVIO_OK;
	}

	if (midName == "MID7723")
	{//Last cycle result data unsubscribe 
		std::string RevRes = boost::lexical_cast<std::string>(m_equipment.getNumRevRES());
		command = "00207723";
		command += lrZeropadd(RevRes, 3, true);
		command += std::string(9, ' ');
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	if (midName == "MID2500")
	{//Tightenng program message download
		std::string pid;
		std::string RevRes = boost::lexical_cast<std::string>(m_equipment.getNumRevRES());
		size_t p;
		if ((p = midParameters.find('/')) != std::string::npos)
		{
			if (p <= 3)
				RevRes = midParameters.substr(0, p);
			if (midParameters.length() > p + 1 && midParameters.length() <= p + 5)
				pid = midParameters.substr(p + 1);
		}
		else if (!midParameters.empty() && midParameters.length() <= 3)
		{
			RevRes = midParameters;
			pid = "1";
		}
		RevRes = lrZeropadd(RevRes, 3);
		pid = lrZeropadd(pid, 4);

		std::string midHeader = "2500";
		midHeader += RevRes;
		midHeader += std::string(9, ' ');

		std::string midData = strMidVal;
		//traceMid2500(strMidVal, RevRes);

		USHORT midLength = boost::numeric_cast<USHORT>(20 + 33 + strMidVal.length());
		std::string strmidLength = lrZeropadd(boost::lexical_cast<std::string>(midLength), 4, true);
		if (midLength == 20)
			command = "";
		else
		{
			command = strmidLength + midHeader;
			if (RevRes == "002")
				command += "201" "001" "01000" "004" "01" "000" "0000" + pid + "00" + lrZeropadd(midData, 4, false);
			else
				command += pid;
			command += midData;
		}
		read = false;
		midCode = "MID0005";
		return DEVIO_OK;
	}

	return DEVIO_OK;
}

USHORT ActionData::WritePSetDes(DEVIO_SRV_OBJECT & object, std::string & command, std::string& midCode)const
{
	MidDataDescriptionList miDdataValuesList7414;
	Equipment::fcBrnData("MID7414", miDdataValuesList7414);


	for (auto ii = miDdataValuesList7414.begin(); ii != miDdataValuesList7414.end(); ++ii)
	{
	}



	std::string pAddr = std::string(reinterpret_cast<const char*>(object.aucAddress));

	if (pAddr != "[30]")
		return DEVIO_BUSY;
	else
		return DEVIO_OK;
}

USHORT ActionData::parsePSetParam(DEVIO_SRV_OBJECT & object, std::string & command, std::string& midCode) const
{
	std::string psetVtyp, psetVlen, psetValue, psetUnit;
	std::ostringstream  oss;
	std::string fullLength = "0000";
	std::string psetPad = "0000";
	std::string strHeader = "2505001         0010010";
	std::string psetAddr = std::string(reinterpret_cast<const char*>(object.aucAddress));
	std::string psetUnt = std::string(reinterpret_cast<const char*>(object.aucParameters));

	if (psetUnt == "")
		psetUnit = "000";
	else
		psetUnit = lrZeropadd(psetUnt, 3, false);


	if (object.usType == DEVIO_DATA_FLOAT)
	{
		float flval = object.sValue.f;
		oss << std::fixed << std::setprecision(2) << flval;
		psetValue = oss.str();
		psetVlen = lrZeropadd(psetValue, 3, false);
		psetVtyp = "03";//datatype float
	}

	if (object.usType == DEVIO_DATA_USHORT || object.usType == DEVIO_DATA_INT || object.usType == DEVIO_DATA_LONG)
	{
		USHORT usVal = object.sValue.i;
		psetValue = boost::lexical_cast<std::string>(usVal);
		psetVlen = lrZeropadd(psetValue, 3, false);
		psetVtyp = "01";//datatype int
	}

	if (object.usType == DEVIO_DATA_STRING)
	{
		PUSHORT pusString = (PUSHORT)object.sValue.sBuffer.pvData;
		for (USHORT usCmp = 0; usCmp < object.sValue.sBuffer.usLength / 2; usCmp++)
			oss << (CHAR)pusString[usCmp];
		std::string stringVal = oss.str();
		psetVtyp = "04";//datatype string
	}

	command = fullLength + strHeader + psetAddr + psetVlen + psetVtyp + psetUnit + psetPad + psetValue;
	USHORT cmdLen = boost::numeric_cast<USHORT>(command.length());
	std::string strcmdlen = boost::lexical_cast<std::string>(cmdLen);
	fullLength = lrZeropadd(strcmdlen, 4, true);
	command = fullLength + command.substr(4) + NUL;

	return DEVIO_OK;
}

USHORT ActionData::parseAddress(bool read, DEVIO_SRV_OBJECT & object, std::string & command, std::string& midCode, std::string const& parameters) const
{
	std::string psetAddr = std::string(reinterpret_cast<const char*>(object.aucAddress));
	std::string psetParam = parameters.empty() ? std::string(reinterpret_cast<const char*>(object.aucParameters)) : parameters;

	if (read)
	{
		//read
		parseMID(read, object, command, midCode, parameters);
		return command.empty() ? DEVIO_NO_OK : DEVIO_OK;
	}

	if (psetParam == "MID7414" || psetParam == "MID7413" /* pour read/write du même bloc */)
		//MID spec Desoutter pour update parameters
		return WritePSetDes(object, command, midCode);

	if (psetAddr.substr(0, 3) == "MID")
		//write MID
		return parseMID(read, object, command, midCode, parameters);
	else
		//Write PSET param	Std Openprotocol
		return parsePSetParam(object, command, midCode);
}

std::string ActionData::searchResponse(std::string& midCode)
{
	std::string respMid;
	USHORT usAckCode = atoi(midCode.substr(3, 4).c_str());
	if (usAckCode < 15)
		respMid = "MID0005";
	else
		//Dans openprotocol les MIDs d'aquittement ou réponse sont indexées Ack n° MID = MID + 1
		respMid = "MID" + lrZeropadd(boost::lexical_cast<std::string>(usAckCode + 1), 4, true);

	return respMid;
}

Action::Result ActionData::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): action time out") % m_equipment.id;
	m_failureReason = DEVIO_TIMEOUT_RESPONSE;
	return Failed;
}


} }

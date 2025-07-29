// DevIOIESigFox.cpp : définit le point d'entrée pour l'application console.
//
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Interface.h"
#include "DevIOCreateThread.h"

#define TEST
#if defined(TEST1) || defined(TEST2)
#include "ActionData.h"
#endif

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
#if defined(TEST1)
	std::string parameter;
	DevIO::DynaSAMIE::ActionData::TextValues textValues;
	USHORT error;
	textValues.clear(); error = DevIO::DynaSAMIE::ActionData::parseResponse("[ER&_v?&_v?&_v]", "[ER]", parameter, textValues);
	textValues.clear();	error = DevIO::DynaSAMIE::ActionData::parseResponse("[ER&_v?&_v?&_v]", "[ER&5]", parameter, textValues);
	textValues.clear();	error = DevIO::DynaSAMIE::ActionData::parseResponse("[ER&_v?&_v?&_v]", "[ER&5&65536]", parameter, textValues);
	textValues.clear();	error = DevIO::DynaSAMIE::ActionData::parseResponse("[ER&_v?&_v?&_v]", "[ER&5&65536&123]", parameter, textValues);
	return;
#endif

#if defined(TEST2)

	std::string response = 
		"#BEGIN FILE#\r\n"
		"configurationName=SAM MODE\r\n"
		"ssid=SAM_SMART_TOOL\r\n"
		"psk=SamSmartTool4.0\r\n"
		"band=2\r\n"
		"connectionTimeout=1500\r\n"
		"ipMode=1\r\n"
		"hostNameState=1\r\n"
		"hostName=DynaSAM_0008M004_10-100Nm\r\n"
		"wrenchIp=192.168.43.15\r\n"
		"wrenchMask=255.255.255.0\r\n"
		"wrenchGateway=192.168.43.1\r\n"
		"roaming=0\r\n"
		"tcpMode=1\r\n"
		"serverMaxClients=1\r\n"
		"serverPort=5000\r\n"
		"hostIp=192.168.43.20\r\n"
		"hostPort=5000\r\n"
		"wrenchPort=5000\r\n"
		"eapState=0\r\n"
		"eapUserIdentity=\r\n"
		"eapUserPassword=\r\n"
		"eapPrivateKeyPassword=\r\n"
		"#END OF FILE#\r\n"
		"[@D&0]\r\n"
		;

	std::string parameter;
	DevIO::DynaSAMIE::ActionData::TextValues textValues;
	USHORT error;
	textValues.clear(); error = DevIO::DynaSAMIE::ActionData::parseResponse("#BEGIN_vOF FILE#", response, parameter, textValues);
	return;
#endif

	DevIO::DynaSAMIE::Interface dynasamInterface;
	dynasamInterface.main(Argc,Argv);
}

void main(int argc, char* argv[])
{
	__try
	{
		interfaceMain(argc, argv);
		return;
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}


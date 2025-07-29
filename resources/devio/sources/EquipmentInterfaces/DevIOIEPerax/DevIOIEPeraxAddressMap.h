#ifndef DevIOIEPeraxAddressMap_h
#define DevIOIEPeraxAddressMap_h


#include "DevIOKit.h"
#include "sstream"    //for conversion type from 1 datatype to a different datatype by operator >> or <<
using namespace std;

#define MODBUS_FCT_1_READ_BITS			1
#define MODBUS_FCT_3_READ_WORDS			3
#define MODBUS_FCT_4_READ_WORDS			4
#define MODBUS_FCT_5_WRITE_ONE_BIT		5
#define MODBUS_FCT_6_WRITE_ONE_WORD		6
#define MODBUS_FCT_15_WRITE_BITS		15
#define MODBUS_FCT_16_WRITE_WORDS		16

class DevIOIEPeraxAddressMap
{
public:
	DevIOIEPeraxAddressMap(void);
static VOID initMapping(UINT peraxDeviceType);
static BOOL getFunctionCodeStartingAddress(UINT peraxDeviceType,PUCHAR aucAddress, BOOL read, UCHAR &fct, USHORT &startingAddress,  USHORT &quantity);
static VOID  splitString( std:: string &aucAddress,CHAR seperate, std::string &dataType , std::string &userAddress, std::string &fixAddress ) ;

//Decode and encode for the data between device and devio.exe
static USHORT decodePDUData( BYTE abyPDU[], PDEVIO_SRV_READWRITE psSrvReadWrite, USHORT functionCode);
//Encode and encode for the data between device and devio.exe
static USHORT encodePDUData(PDEVIO_SRV_READWRITE psSrvReadWrite, BYTE abyPDU[], USHORT functionCode, PUSHORT pusPDUSizeEncoded);

public:
	~DevIOIEPeraxAddressMap(void);	
};

#endif DevIOIEPeraxAddressMap_h
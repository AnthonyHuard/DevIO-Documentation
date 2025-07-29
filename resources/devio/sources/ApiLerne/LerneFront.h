#ifndef _LerneFront_h_
#define _LerneFront_h_

#include <string>
#include <devio.h>
#include <DevioOPCServer.h>
#include "DevIOKitThreads.h"
#include "DevIOKitMemory.h"
#include "DevIoKitMutex.h"

#include <DevIOCreateThread.h>
#include <locale>
#include <fstream>
#include <list>

#include "FileQueue.hpp"
#include "EventManager.h"
#include "Equipments.h"
#include "Lerne.h"


class DevioLernData{
public:
	OPCINFOVAR sInfoVar;
	MESSAGE sInfoLerne;
	bool isLerne(){return bLerne;} 
	bool isInterne(){return bInterne;}
	bool isHisto(){return bHisto;}
	bool isIoCtrlState(){return bIoCtrlState;}
	bool isIoCnx(){return bCnx;}
	bool isState(){return bState;}

	DevioLernData( const OPCINFOVAR &aInfoVar ){
		bLerne = false;
		bInterne = false;
		bHisto	= false;
		bIoCtrlState = false;
		bCnx = false;
		bState = false;
		if(strlen(aInfoVar.aucChemin)&&strlen(aInfoVar.aucNomVar))
		{
			memset(&sInfoLerne,0,sizeof(MESSAGE));
			memcpy(&sInfoVar,&aInfoVar,sizeof(OPCINFOVAR));
			std::string name = chekHisto(std::string(sInfoVar.aucNomVar));
			bLerne = chekNameData(name);
			if(bLerne)
			{	
				checkSatellite(std::string(aInfoVar.aucChemin));
				bLerne = chekValue();
				if(bLerne)
				{
					bLerne = chekTime();
				}
			}
		}
	}

	bool UpDateData( const OPCINFOVAR &aInfoVar ,_POPCDEVIO_VALUE pLasValue);

private:
	bool bInterne;
	bool bLerne;
	bool bHisto;
	bool bIoCtrlState;
	bool bCnx;
	bool bState;
	std::string chekHisto(std::string name);
	void checkSatellite(std::string Sat);
	bool chekNameData(std::string name);
	bool chekValue();
	bool chekTime();
	
};

typedef DevIOSharedPtr< DevioLernData > PtrLerneData;
typedef std::map< std::string, ULONG >  MapDevio;
typedef std::map< ULONG, PtrLerneData >  MapHdl;
typedef std::map< std::string, PtrLerneData > MapLerne;
typedef std::map< std::string, ULONG>::iterator iiD;
typedef std::map< ULONG, PtrLerneData>::iterator iiH; 
typedef std::map< std::string, PtrLerneData >::iterator iiL;
typedef std::pair< std::string, ULONG > Devio_Pair;
typedef std::pair< ULONG, PtrLerneData > Hdl_Pair;
typedef std::pair< std::string, PtrLerneData > Lerne_Pair;
typedef std::list< MESSAGE > Radio;
typedef std::list< MESSAGE >::iterator iRadio;
typedef DevIOSharedPtr<Radio> PtrRadio;
typedef std::map< std::string, PtrRadio > MapRadios;
typedef std::pair< std::string, PtrRadio > Radios_Pair;
typedef std::map< std::string, PtrRadio >::iterator iiRadios;
typedef std::list<PtrRadio> StartRadiosList;

struct SCPFileRecord {
	unsigned short flag;
	MESSAGE msgLerne;
	boost::uint16_t crc;

	SCPFileRecord() {
		flag = 0;
		memset(&msgLerne,0,sizeof(MESSAGE));
		crc = 0;
	}
	SCPFileRecord(const MESSAGE &amsgLerne)
	{
		flag=0xffff;
		memcpy(&msgLerne,&amsgLerne,sizeof(MESSAGE));
		boost::crc_basic<16> crc_ccitt1( 0x1021, 0xFFFF, 0, false, false );
		crc_ccitt1.process_bytes( &msgLerne, length() );
		crc = crc_ccitt1.checksum();
	}
	size_t length() const
	{
		return sizeof msgLerne;
	}

};

typedef SCPFileQueue< SCPFileRecord > QUEUE;

typedef USHORT (*LogMsg) ( PSZ pszFunction, PSZ pszFormat, ...);

typedef struct _sLerneCtx {
	OPCINIT stInit;
	std::string dir;
	ULONG	ulLerneWatchDogFrequency;
	HANDLE	hLerneActivityWatchDogSem;
	INT		iLerneIpPort;
	bool	bStop;
	ULONG	ulHandleCmdLine;		// ID de la var _CMD_LINE_ fourni par DEVIO
	SOCKET	skSocketEcoute;
	SOCKET	skSocketReceive;
	SOCKET	skSocketSend;
	HANDLE	hThreadListenTCPIP;		// Handle du thread d'écoute (serveur);
	HANDLE	hThreadReceiveLerne;	// Handle du thread de réception socket;
	HANDLE	hThreadSendLerne;	// Handle du thread d'emission socket;
	bool	bLerneConnect;
	LogMsg	pLogMsg;
	QUEUE   *pQueue;
	MapDevio	mapDevio;
	MapHdl		mapHdl;
	MapLerne	mapLerne;
	USHORT  usRetryCnx;
	ULONG	ulDelayRetryCnx;
	ULONG	ulDelayTimeOut;
	ULONG	ulDelayStayALive;
	ULONG	ulDelayRadioNetwork;
	MapRadios Radios;
	StartRadiosList RadiosList;
	volatile EventManager eventManager;
	Equipments equipments;
	DevIOMutex mutex;
	MESSAGE	   msgSatServerAlive;
	bool bCallEquipmentServerAlive;
	USHORT	usDiffSendReceiveWatchDog;
}LERNE_CONTEXT,*P_LERNE_CONTEXT;


#endif // _LerneFront_h
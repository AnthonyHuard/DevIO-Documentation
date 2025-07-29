//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEPeraxActionHistorical_h
#define DevIOIEPeraxActionHistorical_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIEPeraxAction.h"
#include <math.h>

enum HistoricalState 
{		
	e_ReadyToStart,
	e_WaitingReadHistoricalHeader,
	e_WaitingReadHistoricalData,
	e_WaitingReadNextHistoricalData,
	e_WaitingEndReadingHistoricalData,			
	e_WaitingAckHistorical,
	e_HistoricalDone,
	e_ErrorHistorical
};

#define CONTEXT_LAST_LINE_READED "LAST_LINE_READED = "

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture d'historique
class DevIOIEPeraxActionHistorical : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
			BOOL getOnlyRecordStruct = FALSE
			);
		~DevIOIEPeraxActionHistorical();
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	protected:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

	private:
		std::string traceName() const;

		enum e_PeraxChannelType {
			e_CHANNEL_TOR,
			e_CHANNEL_WORD,
			e_CHANNEL_DWORD
		};

		typedef struct s_DevIORequestHistoricalHeader
		{		
			USHORT			usAddresValue;
			USHORT			usCodeLineFormat;
			USHORT			usManageShiftRegister;
			USHORT			lm; //usMaxNumLines_lm;
			USHORT			nm; //usNumWordsPerLines_nm;
			USHORT			nl; //usNumSignificantLinesofFile_nl;
			USHORT			dl; //usNumLastSignificantLineofFile_dl;
			USHORT			usTimeStamp;
			USHORT			a; //usModbusAddressForStartingLineofStoredData_a;
			
			//reserving address
			USHORT			usReserve1;    
			USHORT			usReserve2;
			USHORT			usReserve3;
			USHORT			usReserve4;
			USHORT			usReserve5;
			USHORT			usReserve6;
			USHORT			usReserve7;
		} DEVIO_HISTORICAL_HEADER, *PDEVIO_HISTORICAL_HEADER;

		VOID setState(USHORT usState);
		BOOL m_active;			
		HistoricalState m_state;
		USHORT m_numberOfHistoricalRecord;
		HANDLE m_historicalHandle;

		DEVIO_HISTORICAL_HEADER m_pHHeader;	
		std::vector<BYTE>	m_logBookFrame;

		// The type of historical (Log Book or Stroring File)
		bool m_logBook;

		// Channel address (0x0001 for LogBook)
		USHORT m_channelAddress;

		// For read historical file (log or store file) :
		// The first line number of the hostory table
		USHORT m_firstLineHistoTable;
		// The last line number of the hostory table
		USHORT m_lastLineHistoTable;
		// The last line number readed
		USHORT m_lastLineReaded;
		// The total number of lines to read
		USHORT m_totalNumberOfLinesToRead;
		// The number of lines to read in the current reading
		USHORT m_numberOfLinesToRead;

		// The list of data in the histo request
		struct s_HistoDataAddress
		{		
			std::string					blockAddress;
			std::string					infoAddress;
			USHORT						jbusAddress;
			enum e_PeraxChannelType		channelType;		
		};
		std::vector<s_HistoDataAddress>	m_histoDataList;

		//Function to retrieve data of logBook from Device
		HistoricalState readLogData(DEVIOIEDLLSENDRECEIVE sSend, DevIOIEPeraxEquipment equipment);
		HistoricalState acknowledge (DEVIOIEDLLSENDRECEIVE sSend, DevIOIEPeraxEquipment equipment);
		
		USHORT createHistoDataList(UINT peraxDeviceType, USHORT &numberOfData);
		int findJBusAddressInHistoDataList(USHORT addressJBus);

		bool decodeAddressPerax(UINT peraxDeviceType,const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP400XI_P200XM(UINT peraxDeviceType, const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP16XT(const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP16XT_Bits(const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP16XT_Words(const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP16XT_Doubles(const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);
		bool decodeAddressP16XT_FreeAddress(const PUCHAR aucAddress, USHORT &startingAddress, enum e_PeraxChannelType &channelType);

		//Function to write test file
		std::string appendString(ULONG day, ULONG month, ULONG year,ULONG hour,ULONG minute, ULONG second, USHORT startingAddress,ULONG data);
		VOID WriteRecordToFile(PUCHAR desPath,std::string records);

};

#endif // DevIOIEPeraxActionHistorical_h

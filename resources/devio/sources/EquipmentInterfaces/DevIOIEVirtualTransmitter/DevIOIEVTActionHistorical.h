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

#ifndef DevIOIEVTActionHistorical_h
#define DevIOIEVTActionHistorical_h

#include "DevIoKitAutoRequest.h"

#include "DevIOIEVTAction.h"
#include "DevIOIEVTEvents.h"
#include "DevIOKitXmlTimeZone.h"
#include "DevIOIEVTFileMang.h"
#include "DevIOIEVTFileDTU2.h"

#include "libxml/tree.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>
#include <bitset>

#define HISTO_TYPE_VT_MEASURE_ALARM "mesure_alarme"
#define HISTO_TYPE_VT_MEASURE		"mesure"
#define HISTO_TYPE_VT_ALARM			"alarme"


#define DATA_TYPE_VT_BOOL		"bool"
#define DATA_TYPE_VT_INT8		"int8"
#define DATA_TYPE_VT_UINT8		"uint8"
#define DATA_TYPE_VT_INT16		"int16"
#define DATA_TYPE_VT_UINT16		"uint16"
#define DATA_TYPE_VT_INT32		"int32"
#define DATA_TYPE_VT_UINT32		"uint32"
#define DATA_TYPE_VT_FLOAT32	"float32"
#define DATA_TYPE_VT_FLOAT64	"float64"
#define DATA_TYPE_VT_CHAR		"char"
#define DATA_TYPE_VT_STRING		"string"

#define HISTO_TIMESTAMP_FORMAT	"AAAA-MM-DDTHH:MM:SS"
#define HISTO_OFFSET_MONTH	4
#define HISTO_OFFSET_DAY	7
#define HISTO_OFFSET_HOUR	10
#define HISTO_OFFSET_MINUTE	13
#define HISTO_OFFSET_SECOND	16



namespace DevIO { namespace IEVT {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ReadFileErrorSchneider )
	DEFINE_ERROR_MESSAGE_EXCEPTION( DecodeErrorSchneider )
	DEFINE_ERROR_MESSAGE_EXCEPTION( taigaReadFileError )
	struct DataSchneider
	{
		USHORT error;
		time_t ulTimeT;
		std::string value;
		std::string address;
	};

	struct LastValues 
	{
		USHORT usState;
		USHORT	usType;
		_DEVIO_VALUE sValue;
		_DEVIO_TIME sTime;
	};
	typedef std::map<std::string,LastValues> recordMap;
	typedef std::map<std::string,LastValues>::iterator i_recordMap;

	//-----------------------------------------------------------------------------
	/// @brief Représente une action de lecture d'historique
	class DevIOIEVTActionHistorical : public DevIOIEVTAction
	{
		public:
			DevIOIEVTActionHistorical(
				DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
				BOOL getOnlyRecordStruct = FALSE );

			~DevIOIEVTActionHistorical();

			virtual BOOL active();
			virtual VOID clean();
			virtual VOID start( DevIOIEVTEquipment & equipment );
			virtual VOID processEvent( DevIOIEVTEquipment & equipment );
			time_t proceedSchneiderHoro(IN const std::string &date, IN int localOffset);
			time_t formatDTtaiga(const std::string &datep1, const std::string &datep2);
			void readCSVFileSchneider(const std::string &filePath);
			void readCSVFileTaiga(const std::string &filePath);
			void getData(IN const std::vector<std::string>& vTopicId, IN const std::vector<std::string>& Fields, OUT std::map<std::string, DataSchneider>& mapData);
			void renameFileSchneider(const std::string &pathFile, std::string extension);
			void renameFileTaiga(std::string &pathFile, std::string extension);
			USHORT FileUNZip( PSZ pszZipFile, PSZ pszDestination );
			int FileUNZipEXternal(PSZ pszZipFile, PSZ pszDestination);
			bool decodeFileNameSchneider(std::string m_zipFile);
			bool decodeFileNameTaiga(std::string taigaFile);
			
			std::vector<std::string> m_HeaderData;
			std::vector<USHORT> m_dataTypes;
			typedef std::vector<std::string> stringData;
			std::vector<stringData>m_histDataTaiga;
			std::string m_CodeBlocHisto;
			std::string m_Blocname;
			USHORT m_pd,m_pt,m_NbCols;
			void getdataHdr(std::string &filetype);
			
		protected:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

		private:
			VOID setState( USHORT usState );
			BOOL m_active;			
			USHORT m_numberOfHistoricalRecord;
			HANDLE m_historicalHandle;
			DevIOIEVTFileMang::vfileData m_historicalMangData;
			DevIOIEVTFileDTU2::vfileData m_historicalDTU2Data;

			BOOL m_udcnxHistorical;
			std::string m_csvFile;
			std::string m_exctractDirectory;
			std::string m_equipmentAdress;
			std::vector< std::map<std::string, DataSchneider> >	m_histData;
			typedef std::map<std::string, std::pair<int,std::string> >	MapAddressHisto;
			MapAddressHisto m_addressHisto;
			boost::shared_array<BYTE> m_arrayMemory;

			// The list of data in the histo request
			struct s_HistoDataAddress
			{		
				std::string					blockAddress;
				std::string					infoAddress;
				USHORT						jbusAddress;
				enum e_VTChannelType		channelType;		
			};
			std::vector<s_HistoDataAddress>	m_histoDataList;

			USHORT xmlParseTransmitter(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeTransmitter);
			USHORT xmlParseHistory(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeHistory);
			USHORT xmlParseData(DevIOIEVTEquipment & equipment, xmlNode *pXmlNodeData, USHORT usRecordType);

			USHORT proceedVTxml( DevIOIEVTEquipment & equipment );
			USHORT proceedEwon( DevIOIEVTEquipment & equipment );
			USHORT proceedSchneider( DevIOIEVTEquipment & equipment );
			USHORT proceedTaiga( DevIOIEVTEquipment & equipment );
			USHORT proceedMang( DevIOIEVTEquipment & equipment);
			USHORT proceedDTU2( DevIOIEVTEquipment & equipment);

			VOID proceedEwonAlarm( DevIOIEVTEquipment & equipment, PUSHORT pusError );
			VOID proceedEwonHisto( DevIOIEVTEquipment & equipment, PUSHORT pusError, std::string data );
			VOID proceedSchneiderHisto(std::string m_zipFile);
			VOID proceedTaigaHisto(std::string m_csvFile);
			VOID proceedEwonHoro( std::string horo, time_t& pulTime );
			bool proceedMangHisto();
			bool proceedDTU2Histo();
	};
	template<typename T>
	bool StringToValueSchneider(const char* string, T& value)
	{
		std::istringstream ss(string);
		ss.imbue(std::locale::classic());
		if (ss >> value)
			return true;
		return false;
	}
	template <typename T>
	bool binary_Schneider(T value,std::string nummask) 
	{
		bool bitpos;
		int maskvalue = atoi(nummask.c_str());
		std::bitset<sizeof(T)*8>mask(1 <<maskvalue);
		if(value<0)
		{
			std::bitset<sizeof(T)*8>b(abs(value));
			b&=mask;
			bitpos=b.test(maskvalue);
		}
		else
		{
			std::bitset<sizeof(T)*8>b(value);
			b&=mask;
			bitpos= b.test(maskvalue);
		}
	return bitpos;	
	}

}}

#endif // DevIOIEVTActionHistorical_h

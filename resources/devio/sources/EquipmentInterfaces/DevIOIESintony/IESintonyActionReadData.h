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

#ifndef IESintonyActionReadData_h
#define IESintonyActionReadData_h

#include "IESintonyActionReadWriteData.h"
#include "DevIoKitTime.h"
#include "IESintonyData.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de données
class IESintonyActionReadData : public IESintonyActionReadWriteData
{
	public:
		IESintonyActionReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
	private:
		virtual void start(IESintonyEquipment & equipment);
		virtual void process(IESintonyEquipment & equipment, e_DEVIO_Status status);
		
		void processStruct(IESintonyEquipment & equipment, e_DEVIO_Status status);
		void inputStatus(IESintonyEquipment & equipment, unsigned short structIndex);
		void outputStatus(IESintonyEquipment & equipment, unsigned short structIndex);
		void partitionStatus(IESintonyEquipment & equipment, unsigned short structIndex);
		void systemStatus(IESintonyEquipment & equipment, unsigned short structIndex);
		void readEvent(IESintonyEquipment & equipment);
		void processEvent(IESintonyEquipment & equipment, e_DEVIO_Status status);
		
		bool dataAddressMatch(USHORT usDataIndex, unsigned short structIndex);
		std::string requestedFieldName(USHORT usDataIndex);
		void readDataBitField(USHORT usDataIndex, unsigned char value, size_t bitOffset, size_t nbBits, const DevIOTime & now);
		void readData(USHORT usDataIndex, unsigned long value, const DevIOTime & now);
		void setDataState(USHORT usDataIndex, e_DEVIO_Status usState, const DevIOTime & now);
		static DevIOTime bcdTimeToDevIOTime(unsigned short year, unsigned short month, unsigned short day,
			unsigned short hour, unsigned short minute, unsigned short second);
		static void sendUnsollicitedData(const std::string & equipmentAddress,
			const std::string & dataAddress,
			USHORT type,
			const _DEVIO_VALUE & value,
			const DevIOTime & dataTime);
		
		enum State
		{
			StateReadingStruct,
			StateReadingEvent
		};
		
		State m_state;
		
		enum BlocType
		{
			OutputStatus	= 41,
			InputStatus		= 16,
			PartitionStatus	= 17,
			SystemStatus	= 39,
			EventMemory		= 40
		};
		
		unsigned char m_blocType;
		IESintonyWORD m_blocStart;
		IESintonyWORD m_blocEnd;
		
		class InformationField
		{
			public:
				virtual ~InformationField() {}
				virtual bool readFrom(std::istream & is, unsigned char & nbRead) = 0;
				virtual void writeTo(std::ostream & os) {}
				virtual void writeToValue(std::ostream & os) { writeTo(os); }
				virtual void writeToAddress(std::ostream & os) { writeTo(os); }
		};
		
		class InformationFieldPartition : public InformationField
		{
			public:
				virtual bool readFrom(std::istream & is, unsigned char & nbRead);
				virtual void writeTo(std::ostream & os);
			
			private:
				IESintonyBCD<unsigned short, 1> m_cluster;
				IESintonyBCD<unsigned short, 1> m_partition;
		};
		
		class InformationFieldValue : public InformationField
		{
			public:
				InformationFieldValue(unsigned char size, char * codingNumber);
				bool readFrom(std::istream & is, unsigned char & nbRead);
				virtual void writeToValue(std::ostream & os);
				virtual void writeToAddress(std::ostream & os);
			
			private:
				unsigned char m_size;
				char * m_codingNumber;
				char m_value[9];
		};
		
		class InformationFieldBCD2Bytes : public InformationField
		{
			public:
				InformationFieldBCD2Bytes(const char * name, const char * tag);
				bool readFrom(std::istream & is, unsigned char & nbRead);
				virtual void writeTo(std::ostream & os);
			
			private:
				const char * m_name;
				const char * m_tag;
				IESintonyBCD<unsigned short, 2> m_value;
		};
		
		static const char * codingNumberTag;
		static const char * senseTag;
		static const char * clusterTag;
		static const char * partitionTag;
		static const char * valueTag;
		static const char * inputOutputNumberTag;
		static const char * peripheralTypeTag;
		static const char * peripheralNumberTag;
		static const char * generalEventTag;
};

#endif // IESintonyActionReadData_h

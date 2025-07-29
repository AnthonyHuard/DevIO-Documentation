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
#ifndef _S7_ActionReadS7_
#define _S7_ActionReadS7_

#include "Action.h"
#include "Equipment.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE
{
	class ActionReadS7 : public Action, public S7Client
	{
		public:
			ActionReadS7(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client, int DBNum,
				int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int index, bool isarray, int ArrayLong, bool commonDecoding);
			~ActionReadS7();
			USHORT status() const { return m_status; }
			S7Object client() const { return m_client; }

		protected:

			Equipment & m_equipment;
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			virtual std::string traceName() const;
			virtual Result processEvent(const EventCompletion & event);
			virtual Result start();
			USHORT m_status;

			S7Object m_client;
			int m_DBNum, m_Start, m_WLen, m_Area, m_Amount, m_Bit, m_currentData, m_arrayLong;
			bool m_isarray;
			bool m_commonDecoding;
			bool m_error;
			std::string m_Type;
			boost::shared_array<byte> m_buffer;
			
			// Read s7 variables.
			bool ReadS7Bool(byte Buffer[], int Offset, int Bit);
			int16_t ReadS7Int(byte Buffer[], int Offset);
			uint16_t ReadS7UInt(byte Buffer[], int Offset);
			int ReadS7DInt(byte Buffer[], int Offset);
			byte ReadS7Byte(byte Buffer[], int Offset);
			uint16_t ReadS7Word(byte Buffer[], int Offset);
			uint32_t ReadS7DWord(byte Buffer[], int Offset);
			uint32_t ReadUDInt(byte Buffer[], int Offset);
			std::string ReadS7String(byte Buffer[],int Offset,size_t size);
			std::string ReadS7ByteChar(byte Buffer[],int Offset,size_t size);
			std::string ReadS7WordChar(byte Buffer[],int Offset,size_t size);
			double ReadS7Real(byte Buffer[], int Offset);
			std::string ReadDateTime(byte Buffer[], int Offset);
			std::string ReadDate(byte Buffer[], int Offset);
			std::string ReadTOD(byte Buffer[], int Offset);
			std::string ReadS5TIME(byte Buffer[], int Offset);
			std::string ReadTime(byte Buffer[], int Offset);
			int BCDtoByte(byte B);

			// Read s7 Array.
			std::vector<char> ReadS7ArrayOfChar(byte Buffer[],int Offset,size_t size);
			std::vector<double> ReadS7ArrayOfReal(byte Buffer[], int Offset,size_t size);
			std::vector<int> ReadS7ArrayOfDInt(byte Buffer[], int Offset,size_t size);
			std::vector<short> ReadS7ArrayOfInt(byte Buffer[], int Offset,size_t size);
			std::vector<USHORT> ReadS7ArrayOfWord(byte Buffer[], int Offset,size_t size);
			std::vector<UINT> ReadS7ArrayOfDWord(byte Buffer[], int Offset,size_t size);
			std::vector<byte> ReadS7ArrayOfByte(byte Buffer[], int Offset,size_t size);

			void getStringType(std::string& stringType, int& wlen, DEVIO_SRV_OBJECT & sObject, USHORT& usObjectSizeEncoded);
			bool getAddressByteNumber(USHORT& usByteNumber, DEVIO_SRV_OBJECT & sObject);


			bool convertS7ValueToRead(_DEVIO_STATE& usState,USHORT aType,_DEVIO_VALUE& sValue,byte Buffer[],USHORT usByteNumber,int WLen,std::string DataType,int Bit,size_t buffersize,bool isarray,int arrayLong);
			
			Action::Result completionReadBlocData();
			Action::Result completionReadOneData();
	};
} }
#endif // _S7_ActionReadS7_
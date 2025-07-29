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
#ifndef _S7_ActionWriteS7_
#define _S7_ActionWriteS7_

#include "Action.h"
#include "Equipment.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE
{

	class ActionWriteS7 : public Action,public S7Client
	{
		public:
			ActionWriteS7(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, S7Object client,
				int DBNum, int WLen, int Area, int Start, const std::string& Type, int Amount, int Bit, int currentData, bool isarray, int arrayLong, bool commonEncoding);
			~ActionWriteS7();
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
			std::string m_Type;
			bool m_isarray;
			bool m_blocDecoding;
			bool m_error;
			boost::shared_array<byte> m_buffer;

			// Write s7 variables.
			void WriteS7Bool(byte Buffer[], int Offset, int Bit, bool Value);
			void WriteS7Int(byte Buffer[], int Offset, int16_t Value);
			void WriteS7DInt(byte Buffer[], int Offset, int32_t Value);
			void WriteS7Byte(byte Buffer[], int Offset, byte Value);
			void WriteS7UInt(byte Buffer[], int Offset, uint16_t Value);
			void WriteS7Word(byte Buffer[], int Offset, uint16_t Value);
			void WriteS7DWord(byte Buffer[], int Offset, uint32_t Value);
			void WriteS7UDInt(byte Buffer[], int Offset, uint32_t Value);
			void WriteS7Real(byte Buffer[], int Offset,double Value);
			void WriteS7String(byte Buffer[], int Offset,std::string Value,int MaxLen);
			void WriteS7ByteChar(byte Buffer[],int Offset,std::string Value,int MaxLen);
			void WriteS7WordChar(byte Buffer[],int Offset,std::string Value,int MaxLen);
			byte ByteToBCD(int Value);
			void WriteDateTime(byte Buffer[], int Offset, std::string DateTimeValue);
			void WriteDate(byte Buffer[], int Offset,std::string TimeValue);
			void WriteTOD(byte Buffer[], int Offset,std::string TimeValue);
			void WriteS5TIME(byte Buffer[], int Offset,std::string S5TimeValue);
			void WriteTime(byte Buffer[], int Offset,std::string DateValue);


			// Write s7 array.
			void WriteS7IntArray(byte Buffer[], int Offset,std::vector<short> Value,size_t arrayLong);
			void WriteS7ArrayReal(byte Buffer[], int Offset,std::vector<double> Value,size_t arrayLong);
			void WriteS7ArayOfDInt(byte Buffer[], int Offset, std::vector<int> Value,size_t arrayLong);
			void WriteS7ArrayOfChar(byte Buffer[],int Offset,std::vector<char> Value,size_t arrayLong);
			void WriteS7ArrayOfWord(byte Buffer[], int Offset,std::vector<USHORT> Value,size_t arrayLong);
			void WriteS7ArrayOfDWord(byte Buffer[], int Offset,std::vector<UINT> Value,size_t arrayLong);
			void WriteS7ArrayOfByte(byte Buffer[], int Offset,std::vector<byte> Value,size_t arrayLong);

			bool convertSIMATICValueToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong);
			bool convertSIMATICArrayValueToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong);
			bool convertStringToWrite(DEVIO_SRV_OBJECT sObject,int WLen,std::string DataType,byte Buffer[],int Offset,int Bit,int maxLen,bool isarray,int arrayLong);
			bool convertValueToWrite(DEVIO_SRV_OBJECT sObject,byte Buffer[], int Bit);
			bool convertArrayToWrite(DEVIO_SRV_OBJECT sObject,byte Buffer[], int& arrayLong);


			Action::Result writeOneData(S7Object Client);
			Action::Result writeBlocData(S7Object Client);
	};

}}
#endif // _S7_ActionWriteS7_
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

#ifndef _IEVT_pdu_h
#define _IEVT_pduI_h

#include "DevioIEVTError.h"
#include <time.h>

namespace DevIO { namespace IEVT {

	//-----------------------------------------------------------------------------
	///

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorEndOfPdu )

	class PduBitIterator
	{
		public:
			PduBitIterator();
			explicit PduBitIterator(const std::string & pdu);
			PduBitIterator(const std::string::const_iterator & first, const std::string::const_iterator & last);

			PduBitIterator & operator++();
			bool operator*() const;
			bool endOfPdu() const;
			size_t remainingSize() const;

		protected:
			void throwErrorEndOfPdu() const;

			std::string::const_iterator m_first;
			std::string::const_iterator m_last;
			size_t m_nbBitsLu;
			size_t m_pduSize;
	};

	class PduIterator
	{
		public:

			PduIterator();
			explicit PduIterator(const std::string & pdu);
			PduIterator(const std::string::const_iterator & first, const std::string::const_iterator & last);

			template <class Type>
			void get( Type & type, size_t nbOctet )
			{
				type = static_cast<Type>( getImplIjinusFile(nbOctet) );
			}

			void get( unsigned long & type, size_t nbOctet )
			{
				long value = getImplIjinusFile(nbOctet);
				type = *reinterpret_cast<long *>( &value );
			}
			void get (std::string &type, size_t nbOctet)
			{
				type = getImpl(nbOctet);
			}

			void decal( size_t nbBits );
			size_t getRemainingSize();
			bool endOfPdu();
		protected:
			std::string getImpl( size_t nbOctet );
			long getImplIjinusFile( size_t nbOctet );
			PduBitIterator m_pduBitIterator;
	};

	class decodeTools
	{
		public:
			static int  getAddress(int idAdr);
			static void getTimeTM(time_t timeT, struct tm &tm);
			static void setValueCalcule(std::vector<USHORT> &devioTypeBrutVector , std::vector<_DEVIO_VALUE> &valueBrutVector, 
										std::vector<USHORT> &tailleValId, std::vector<USHORT> &idVal,
										std::vector<USHORT> &devioTypeVector , std::vector<_DEVIO_VALUE> &valueVector);

			static void setValueBrut( PduIterator &pdu, USHORT &idVal, USHORT &sizeData, 
									  std::vector<USHORT> &devioTypeBrutVector , std::vector<_DEVIO_VALUE> &valueBrutVector);


	};

	class DataPcVue
	{
		public:
			DataPcVue();
			explicit DataPcVue(std::string &dataAdress);

			VOID setDataAdress(std::string &dataAdress) { m_dataAdress = dataAdress; }
			std::string getDataAdress() const 
			{
				std::ostringstream oss;
				unsigned short dataAdr;
				dataAdr = atoi(m_dataAdress.c_str());
				oss << dataAdr;
				return oss.str();
			}
			std::vector<unsigned long>	getDateVect() const	{return m_dateVector;}
			std::vector<double>			getValVect()  const	{return m_valVector;}
			void pushDate( std::string &date );
			void pushVal( std::string &valeur );

		private:

			std::string m_dataAdress;
			std::vector<unsigned long> m_dateVector;
			std::vector<double> m_valVector;
	};
	typedef boost::shared_ptr<DataPcVue> DataPcVuePtr;

}}

#endif

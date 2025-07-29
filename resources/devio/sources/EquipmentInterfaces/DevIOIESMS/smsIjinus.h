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

#ifndef _IESMS_smsIjinus_h
#define _IESMS_smsIjinus_h

#include <vector>
#include <iterator>
#include "deviokit.h"
#include "sms.h"
#include <boost/shared_ptr.hpp>

#define IJINUS  3

#define BLOC_ETAT			 1
#define BLOC_RELEVE_SYNCH	 2
#define BLOC_RELEVE_ASYNCH	 3

namespace DevIO { namespace IESMS {

	//DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorType )
	//DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorUnsupported )

	class decodeTools
	{
		public:
			static int tailleDonnee(int idTaille);
			static int getAddress(int idAdr);
			static void getTimeTM(time_t timeT, struct tm &tm);
	};

	//En tete
	class enTeteSmsIjinus
	{
		public:
			enTeteSmsIjinus();
			enTeteSmsIjinus(unsigned short version):m_version(version){}
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void trace()=0;
			virtual void unsolicitedSendControlTable( std::string callAdr )=0;

			virtual unsigned short getVersion()const{return m_version;}
			virtual unsigned short getTailleEnTete()const{return m_tailleEnTete;}
			virtual unsigned short getConstructeur()const{return m_constructeur;}
			virtual unsigned short getNumSms()const{return m_numSms;}
			virtual unsigned short getNumSite()const{return m_numSite;}	

		protected:
			unsigned short m_version;
			unsigned short m_tailleEnTete;
			unsigned short m_constructeur;
			unsigned short m_numSms;
			unsigned short m_numSite;
			unsigned short m_cadrage;
			PDEVIO_SRV_READ m_unsolicitedData;
			int m_nbData;
			int m_nData;
			int m_snpl;
			ULONG m_allocSize;
			
	};
	typedef boost::shared_ptr<enTeteSmsIjinus> EnTeteSmsIjinusPtr;

	//En tete V1 
	class enTeteSmsIjinusV1 : public enTeteSmsIjinus
	{
		public:
			enTeteSmsIjinusV1(unsigned short version);
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void unsolicitedSendControlTable( std::string callAdr );

		protected:
			virtual bool allocControlTable();
			virtual void commonData(std::string callAdr);
			virtual void sendControlTable();
	};

	//donnée
	//en tete
	class enTeteVal
	{
		public:
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void trace()=0;

			virtual USHORT getIdVal(){return 0xffff;}
			virtual USHORT getTailleValId(){return 0xffff;}
			virtual USHORT getTailleValBit(){return 0xffff;}
			virtual USHORT getPas(){return 0xffff;}

			virtual USHORT getIdPeriph(){return m_IdPeriph;}
			virtual USHORT getTailleInfos(){return m_tailleInfos;}
			virtual time_t getDate(){return m_date;}

		protected:
			USHORT m_tailleBloc;
			USHORT m_tailleInfos;
			time_t m_date;
			USHORT m_IdPeriph;
	};
	typedef boost::shared_ptr<enTeteVal> EnTeteValPtr;

	class enTeteValEtat : public enTeteVal
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
	};

	class enTeteValSynch : public enTeteVal
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();

			virtual USHORT getIdVal(){return m_idVal;}
			virtual USHORT getTailleValId(){return m_tailleValId;}
			virtual USHORT getTailleValBit(){return m_tailleValBit;}
			virtual USHORT getPas(){return m_pas;}

		protected:
			USHORT m_idVal;
			USHORT m_tailleValId;
			USHORT m_tailleValBit;
			USHORT m_pas;
	};

	class enTeteValAsynch : public enTeteValSynch
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
	};

	//donnée
	//bloc
	class blocVal
	{
		public :
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void trace()=0;
			virtual void setValue(PduIterator &pdu)=0;
			
			void traceVal();

			void	setIdVal(USHORT val){m_idVal=val;}
			USHORT	getIdVal(){return m_idVal;}

			void	setTailleValId(USHORT val){m_tailleValId=val;}
			USHORT	getTailleValId(){return m_tailleValId;}

			void	setTailleValBit(USHORT val){m_tailleValBit=val;}
			USHORT	getTailleValBit(){return m_tailleValBit;}

			void	setDevioType(USHORT val){m_devioType=val;}
			USHORT	getDevioType(){return m_devioType;}
			
			_DEVIO_VALUE getDevioValueCalcule(){return m_valueCalcule;}

			void setTimeT(time_t time){m_timeT=time;}
			time_t getTimeT(){return m_timeT;}

			void setNVoie(USHORT nVoie){m_nVoie=nVoie;}
			USHORT getNVoie(){return m_nVoie;}

			void useNumVoie(BOOL set){m_useNumVoie=set;}
			USHORT isUseNumVoie(){return m_useNumVoie;}

			void setTailleIncAsynch(USHORT tInc){m_tInc=tInc;}
			void setIncAsynch(ULONG inc){m_inc=inc;}

		protected:
			void setValueBrut(PduIterator &pdu);
			void setValueCalcule();
			BOOL	m_useNumVoie;
			USHORT	m_idVal;
			USHORT	m_tailleValId;
			USHORT	m_tailleValBit;
			USHORT	m_devioTypeBrut;
			USHORT	m_devioType;
			_DEVIO_VALUE m_valueBrut;
			_DEVIO_VALUE m_valueCalcule;
			//Synch - asynch
			time_t	m_timeT;
			USHORT m_nVoie;
			//Asynch
			USHORT m_tInc;
			ULONG m_inc;
	};
	typedef boost::shared_ptr<blocVal> BlocValPtr;

	class blocValEtat : public blocVal
	{
		public :
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void setValue(PduIterator &pdu);

	};

	class blocValSynch : public blocVal
	{
		public :
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void setValue(PduIterator &pdu);

	};

	class blocValAsynch : public blocVal
	{
		public :
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void setValue(PduIterator &pdu);
	};

	//donnée
	//ensemble
	class val
	{
		public:
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void trace()=0;
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr)=0;

		protected:
			EnTeteValPtr m_enTeteValPtr;
			USHORT m_nbValParReleve;
			std::vector< BlocValPtr > m_vecBlocValPtr;
	};
	typedef boost::shared_ptr<val> ValPtr;

	//données état
	class valEtat : public val
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
	};

	//données synchrone
	class valSynch : public val
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
	};

	//données asynchrone
	class valAsynch : public val
	{
		public:
			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
	};

	//Sms
	class smsIjinus : public baseSms
	{
		public:
			smsIjinus(){}
			virtual ~smsIjinus();

			virtual void decodePdu( PduIterator &pdu );
			virtual void unsolicitedSend( std::string callAdr );
			virtual void trace(){}

		private:
			unsigned short m_idBloc;
			
			//Entete
			EnTeteSmsIjinusPtr m_enTete;
			std::vector<ValPtr> m_valeur;
	};

}}

#endif
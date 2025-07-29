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

#ifndef _IESMS_sms_h
#define _IESMS_sms_h

#include "pduIterator.h"
#include <vector>
#include <iterator>
#include <map>

#define SOFREL	0
#define PERAX	1
#define KAPTA   2

#define MSG_ETAT_COURANT 0
#define MSG_ARCHIV 1
#define MSG_ARCHIV_BILAN 2

#define ARCHIV_INCREMENT 0
#define ARCHIV_FIXE 1
#define ARCHIV_INCRE_CPT_DEBIT 2
#define ARCHIV_INCRE_REINIT 2
#define ARCHIV_INCREMENT_DEBIT 3


#define ADR_HISTO_H "UI_H"
#define ADR_HISTO_B "UI_B"

#define PREFIX_INFO_LOG	"DI"
#define PREFIX_INFO_ANA	"AI"

#define ADR_BLOC_INFO_KAPTA "INFO"
#define ADR_BLOC_INFO	"UI_I"
#define ADR_BLOC_BILAN	"UI_B"
#define ADR_BLOC_HISTO	(Interface::global().isIHDC() ? ADR_HISTO_H:ADR_BLOC_INFO)

namespace DevIO { namespace IESMS {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorType )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorUnsupported )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorHisto )

	//* Entete
	//V0
	class enTeteSms
	{
		public:
			enTeteSms(unsigned short version);

			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();

			virtual void getNomContruct(unsigned short num, std::string &nom );
			virtual void getNomTypeMsg(unsigned short num, std::string &nom );

			virtual unsigned short getVersion()const{return m_version;}
			virtual unsigned short getConstructeur()const{return m_constructeur;}
			virtual unsigned short getNumSms()const{return m_numSms;}
			virtual unsigned short getNumSite()const{return m_numSite;}
			virtual unsigned short getTypeMsg()const{return m_typeMsg;}

			virtual unsigned short getVProduit()const{throw ErrorUnsupported("enTeteSms:getVProduit. Erreur fonction non supportée");}
			virtual unsigned short getTypeProduit()const{throw ErrorUnsupported("enTeteSms:getTypeProduit. Erreur fonction non supportée");}
			virtual unsigned short getNumOrdre()const{throw ErrorUnsupported("enTeteSms:getNumOrdre. Erreur fonction non supportée");}
			virtual unsigned short getTypePyle()const{throw ErrorUnsupported("enTeteSms:getTypePyle. Erreur fonction non supportée");}

			virtual void unsolicitedSendControlTable( std::string callAdr );

		protected:
			unsigned short m_version;
			unsigned short m_constructeur;
			unsigned short m_numSms;
			unsigned short m_numSite;
			unsigned short m_typeMsg;

			PDEVIO_SRV_READ m_unsolicitedData;
			int m_nbData;
			int m_nData;
			int m_snpl;
			ULONG m_allocSize;
			bool allocControlTable();
			void commonData(std::string callAdr);
			void sendControlTable();
	};
	typedef std::auto_ptr<enTeteSms> EnTeteSmsPtr;

	//V1
	class enTeteSmsV1 : public enTeteSms
	{
		public:
			enTeteSmsV1(unsigned short version);

			virtual void decodePdu( PduIterator &pdu );
			virtual void decodePduDebut(PduIterator &pdu);

		protected:
			unsigned short m_tailleEnTete;
	};

	//V2
	class enTeteSmsV2 : public enTeteSmsV1
	{
		public:
			enTeteSmsV2(unsigned short version);

			virtual void decodePdu( PduIterator &pdu );
			virtual void trace();

			virtual unsigned short getVProduit()const{return m_vProduit;}
			virtual unsigned short getTypeProduit()const{return m_typeProduit;}
			virtual unsigned short getNumOrdre()const{return m_numOrdre;}
			virtual unsigned short getTypePile()const{return m_typePile;}

			virtual void unsolicitedSendControlTable( std::string callAdr );

		protected:
			unsigned short m_vProduit;
			unsigned short m_typeProduit;
			unsigned short m_numOrdre;
			unsigned short m_typePile;
	};
	//* Entete

	//* Horodatage
	class horodat
	{
		public:
			void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t typeMsg);			
			time_t getUlTime() const;
			unsigned short getHeure() const {return m_heure;}
			unsigned short getMin() const { return m_min;}
			long getBias() const { return m_bias; }

			void setBias() //Initialiser le fuseau horaire a chaque decodePdu de l'horodat
			{
				TIME_ZONE_INFORMATION timeZoneInformation;
				if( GetTimeZoneInformation(&timeZoneInformation) )
				{
					m_bias = timeZoneInformation.Bias; //Décalage fuseau horaire en minutes
				}
				else
				{
					m_bias = 0;
				}
			}

			void trace();
		private:
			unsigned short m_jour;
			unsigned short m_mois;
			unsigned short m_annee;
			unsigned short m_heure;
			unsigned short m_min;
			long m_bias;
	};

	//* Messages
	//class de base états courants & archivage
	class msgData
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version ){}
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr){}
			virtual void trace( const unsigned short constructeur ){}
	};
	typedef std::auto_ptr<msgData> MsgDataPtr;

	//*états courants
	class InfoEtatCourant
	{
	public:
		unsigned short numInfo;
		unsigned short format;
		unsigned long val;
		unsigned short nbBit;
	};
	class etatsCourants : public msgData
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version );
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
			virtual void trace( const unsigned short constructeur );

		private:			
			horodat m_horo;
			unsigned short m_voieEnAlrmPerax;

			std::vector<class InfoEtatCourant>m_vecInfo;
			std::vector<class InfoEtatCourant>::iterator m_itVec;
	};
	//états courants

	//*Msg Archivage
	class EnteteArch
	{
		public:
			void decodePdu( PduIterator &pdu, const size_t constructeur);
			void unsolicitedSend( std::string callAdr );
			void trace( const unsigned short constructeur );
			horodat m_horo;
			unsigned short m_numInfo;
			unsigned short m_format;
			//Période d'archivage pour tous les msgs sauf pour le message archivage incrémental de Perax :
			// Bit de poid fort : 0:tous les états sont mémorisés 1:seuls les états identiques à l'état inital sont mémorisés
			// Bit de poid faible : Etat initial.
			unsigned short m_periodArchiv;
			unsigned short m_nbEchantillon;
			unsigned short m_typeArchiv;
	};

	//*class de base type archivage - incrémentale compteur ; fixe ; incrémental compteur/débit et incrémental débit
	class typeArchivage
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos){}
			virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr ){}
			virtual void trace(const EnteteArch &enteteArch){}
	};
	typedef std::auto_ptr<typeArchivage> TypeArchivagePtr;

	//*incrémental compteur
	class infoIncrementCpt
	{
		public:
			unsigned short m_tailleIncrement;
			unsigned long m_increment;
			unsigned short m_nbBit;
	};
	class archivIncrementCpt : public typeArchivage
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos);
			virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr );
			virtual void trace(const EnteteArch &enteteArch);
		private:
			unsigned long m_valInit;
			
			std::vector<class infoIncrementCpt>m_vecInfo;
	};

	//*Archivage fixe (mesure)
	class archivFixeMesure : public typeArchivage
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos);
			virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr );
			virtual void trace(const EnteteArch &enteteArch);
		private:
			unsigned short m_tailleEchantillon;
			std::vector<unsigned short>m_vecInfo;
	};

	//*Archivage incrémental compteur/débit et incrémental débit
	class archivIncrementCmpDebit : public typeArchivage
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos);
			virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr );
			virtual void trace(const EnteteArch &enteteArch);
		private:
			unsigned short m_numInfoDebit;
			float m_coefCalcul;
			unsigned long m_valInitCpt;
			unsigned long m_incrementInit;

			std::vector<unsigned long>m_vecInfo;
	};

	//*Acrivage archivage incrémental changement d'état perax info booléenne uniquement
	class archivIncrementChangEtatPerax : public typeArchivage
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t nbInfos);
			virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr );
			virtual void trace(const EnteteArch &enteteArch);
		private:
			std::vector<time_t>m_vecHeure;
	};

	//archivage
	class archivage : public msgData
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version );
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
			virtual void trace( const unsigned short constructeur );

		private: 
			EnteteArch m_enteteArch;
			//Type d'archivage
			TypeArchivagePtr m_data;
	};

	//Archivage Bilans
	class InfoBilan
	{
		public:
			unsigned short m_numInfo;
			unsigned short m_format;
			unsigned long m_val;
	};
	class EnteteArchBilan
	{
		public:
			void decodePdu( PduIterator &pdu );
			unsigned short m_nbBlocs;
			unsigned short m_tailleEntete;
			unsigned short m_jour;
			unsigned short m_mois;
			unsigned short m_annee;
			unsigned short m_nbInfoDiag;

			std::vector< class InfoBilan > m_vecInfoDiag;
	};
	class BlocArchBilan
	{
		public:
			horodat m_horo;
			unsigned short m_nbInfos;
			std::vector< class InfoBilan > m_vecInfoBloc;
	};
	class archivageBilans : public msgData
	{
		public:
			virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version );
			virtual void unsolicitedSend(unsigned short numSite, std::string callAdr);
			virtual void trace( const unsigned short constructeur );

		private:
			EnteteArchBilan m_enteteArchBilan;
			std::vector< class BlocArchBilan > m_blocArchBilan;
	};

	//* Messages

	class baseSms
	{
		public:
			virtual ~baseSms(){}
			virtual void decodePdu( PduIterator &pdu )=0;
			virtual void unsolicitedSend( std::string callAdr)=0;
			virtual void trace()=0;

		protected:
			unsigned short m_version;
	};
	typedef std::auto_ptr<baseSms> BaseSmsPtr;

	class sms : public baseSms
	{
		public:
			virtual ~sms();
			virtual void decodePdu( PduIterator &pdu );
			virtual void unsolicitedSend( std::string callAdr);
			virtual void trace(){}

		private:
			
			//Entete V0 V1 V2
			EnTeteSmsPtr m_enTete;
			//Type de message Etats Courants, Archivage , Bilans
			MsgDataPtr m_data;
	};


	void unsolicitedSendHistLastValue(unsigned short numSite, std::string callAdr);

}}

#endif
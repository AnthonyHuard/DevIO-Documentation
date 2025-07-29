//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IESMS_smsKapta_h
#define _IESMS_smsKapta_h

#include <vector>
#include <iterator>
#include "deviokit.h"
#include <iostream>
#include <map>
#include "sms.h"
#include <boost/shared_ptr.hpp>


#define NBR_MESURE	24   // Nombre de Mesures par SMS (Archivage KAPTA)
#define TENSION "UUU"
#define ENCRASS	"EE"
#define CSQ		"CSQ"
#define MODE	"MOD"
#define FREQ	"FF"
#define CHL1	"HClO1"
#define CHL2	"HClO2"
#define TEMP	"TEMP"
#define CONDUC	"CONV"
#define PRESS	"PRESS"
#define TGSM	"UGSM"
#define UNUSED1 "UNUSED1"
#define UNUSED2	"UNUSED2"

namespace DevIO { namespace IESMS {


	class EtatCourantKapta : public msgData
	{
		public:
			void decodePdu( PduIterator &pdu, const size_t constructeur, const size_t version);
			void unsolicitedSend(unsigned short numSite, std::string callAdr );
			void trace( const unsigned short constructeur );
			horodat m_horo;
			unsigned short m_numInfo;
			unsigned short m_format;
			unsigned short m_nbBit;
			//Période d'archivage pour tous les msgs sauf pour le message archivage incrémental de Perax :
			// Bit de poid fort : 0:tous les états sont mémorisés 1:seuls les états identiques à l'état inital sont mémorisés
			// Bit de poid faible : Etat initial.
			unsigned short m_periodArchiv;
			unsigned short m_numEchantillon;
			unsigned short m_typeMesure;
			std::map<std::string, double> m_mapInfos;
			std::map<std::string, unsigned short> m_mapInfosBrut;
	};


	class MesureKapta : public typeArchivage
	{
			public:
				virtual void decodePdu( PduIterator &pdu, const size_t constructeur, const unsigned short version);
				virtual void unsolicitedSend( unsigned short numSite, const EnteteArch &enteteArch, std::string callAdr );
				virtual void trace(const EnteteArch &enteteArch);
			private:
				std::map<int, std::map<std::string, double> > m_mapMesures;
				std::map<int, std::map<std::string, unsigned short> > m_mapMesuresBrut;


	};

}}

#endif
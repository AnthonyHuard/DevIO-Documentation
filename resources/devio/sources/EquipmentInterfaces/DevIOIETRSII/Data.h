//----------------------------------------------------------------------------+
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------+

#ifndef _triiie_datatrsii_h_
#define _triiie_datatrsii_h_

#include "Action.h"
#include "DevIO.h"
#include "Equipment.h"
#include <list>
#include <map>
#include <vector>

namespace DevIO { namespace TrsIIIE
{
	//********************** PGMA *****************************
	class DataPGMA
	{
		public :

			DataPGMA();
			
			enum Mois{
				janvier=1,
				fevrier,
				mars,
				avril,
				mai,
				juin,
				juillet,
				aout,
				septembre,
				octobre,
				novembre,
				decembre
			};
			typedef std::map< Mois,std::vector<bool> > DataMap;

			void constuctInfo(Mois mois, std::string jours);
			void setInfo( Mois mois, bool jour );
			void setInfo( Mois mois, int jour, bool val);
			DataMap getInfos() const { return m_data; }

			void setDirect( bool direct );
			bool getDirect() const { return m_direct; }
			void operator =(DataPGMA data);
			void clear();

		private:
			DataMap m_data;
			bool m_direct;
	};
//********************** PGMH *****************************
	class DataPGMH
	{
		public :
			DataPGMH();
		
			enum Jour{
				dimanche,
				lundi,
				mardi,
				mercredi,
				jeudi,
				vendredi,
				samedi
			};
			
			void constuctInfo(Jour jour, std::string creneau);
			void setHeure(Jour jour, std::string hDebutFin);
		
			std::string getHeureDebut(Jour jour, int creneau);
			std::string getHeureFin(Jour jour, int creneau);

			void setDirect( bool direct );
			bool getDirect( );
			std::multimap<Jour,std::string> getInfos(){return m_data;}

			void operator =(DataPGMH data);

			void clear();
		private:
			typedef std::multimap<Jour, std::string> JourMap;
			JourMap m_data;
			bool m_direct;
			std::string getHeure(bool debut, Jour jour, int creneau);
	};
//********************** COURBE CHAUFFE *****************************
	class DataCourbeChauf
	{
		public:
			DataCourbeChauf();

			void setInfos(std::vector<std::string> &courbeField);

			float getTd1() const {return m_Td1;}
			float getTd2() const {return m_Td2;}
			float getTd3() const {return m_Td3;}
			float getTdMax() const {return m_TdMax;}
			float getTe1() const {return m_Te1;}
			float getTe2() const {return m_Te2 ;}
			float getTe3() const {return m_Te3;}
			float getTdMin() const {return m_TdMin;}
			bool getCassure() const {return m_cassure;}

		private:
			float m_Td1;
			float m_Td2;
			float m_Td3;
			float m_TdMax;
			float m_Te1;
			float m_Te2;
			float m_Te3;
			float m_TdMin;
			bool m_cassure;
	};
//********************** PID *****************************
	class DataPID
	{
		public:
			DataPID();

			void setInfos(std::vector<std::string> output, std::string & sep);

			float getPropo() const {return m_propo;}
			float getIntergral() const {return m_intergral;}
			float getDerive() const {return m_derive;}
			float getCorp() const {return m_corP;}
			float getCori() const {return m_corI;}
			float getCord() const {return m_corD ;}
			float getLimi() const {return m_limi;}
			float getTempsBoucle() const {return m_tempsBoucle;}
			short getWxyz() const {return m_wxyz;}
			std::string DataPID::replaceVirgulePoint(std::string trame);

		private:
			float m_propo;
			float m_intergral;
			float m_derive;
			float m_corP;
			float m_corI;
			float m_corD;
			float m_limi;
			float m_tempsBoucle;
			short m_wxyz;
	};
//********************** OPTIMISEUR *****************************
	class DataOptimi
	{
		public:
			DataOptimi();
			void operator =(DataOptimi data);

			typedef struct s_horo
			{
				std::string dRelance;
				std::string dOccupation;
				std::string dIntermittence;
				std::string fIntermittence;
				std::string dRechCoupureH;
				std::string fOccupation;

			}HORODATE;
			
			typedef std::map< DataPGMH::Jour, std::vector<HORODATE> > mapData;

			void setInfos(std::vector<std::string> & optimField);
			void setInfosHoro(std::string trame);
			void setTrameToWrite( const std::string& trame) { m_trameToWrite = trame; }

			mapData getHoro(){return m_horo;}
			bool getVerrou(){return m_verrou;}
			float getCoefRectif(){return m_coefRectif;}
			int getNumPhase(){return m_numPhase;}
			float getTmpsCalcul(){return m_tempsCalcul;}
			std::string getEtatAlarme(){return m_etatAlarm;}
			std::string getUnite(){return m_unite;}
			float getValPoint(){return m_valPoint;}
			void constuctInfo(e_DEVIO_Objects devObj, std::string& val);
			e_DEVIO_Objects getType(){return m_type;}
			_DEVIO_VALUE getDevValue(){return m_value;}
			std::string getTrameToWrite() const { return m_trameToWrite;}

		private:
			mapData m_horo;		//6 couples de xxxx 
									//1er couple = Heure de début de recherche de relance. Heure de relance au plus Tôt.
									//2ème couple = Heure de début d'occupation.
									//3ème couple = Heure de début d'intermittence (passage en réduit).
									//4ème couple = Heure de fin d'intermittence (Retour en confort).
									//5ème couple = Heure de début de recherche de coupure Heure de coupure au plus Tôt.
									//6ème couple = Heure de Fin d'occupation.
			bool m_verrou;			//mode vérouillé 1 ou 0
			float m_coefRectif;
			float m_valPoint;       //Coefficient rectificatif calculé sur la température extérieure ou rien.	
			int m_numPhase;			//0 à 6
			float m_tempsCalcul;		//Temps calculé de relance ou rien
			std::string m_etatAlarm;	//Etat d'alarme : "=" => Normal, "+" => Alarme seuil sup, "-" => Alarme seuil inf
			std::string m_unite;		//unité
						//Valeur du point : "= unités (4 caractères max) : valeur relative signée"
			e_DEVIO_Objects m_type;
			_DEVIO_VALUE m_value;
			std::string m_trameToWrite;
	};
//********************** SIMPLE *****************************
	class DataSimple
	{
		public:	
			DataSimple();
			void constuctInfo(e_DEVIO_Objects devObj, std::string& val);
			void clear();
			void operator =(DataSimple data);

			e_DEVIO_Objects getType(){return m_type;}
			_DEVIO_VALUE getDevValue(){return m_value;}

		private:
			e_DEVIO_Objects m_type;
			_DEVIO_VALUE m_value;
	};

	class Data
	{
		public:
			Data();

			enum TypeSimple{

				DEFAUT,
				COURBE,
				PID
			};

			enum Type{
				SIMPLE,
				PGMA,
				PGMH,
				OPTIMI,
				AUTRE
			};
			
			void setAdr(std::string const& adr);
			std::string getAdr() const {return m_adr;}
			std::string getAdr(int inc) const;

			void setDescription(std::string description){m_description = description;}
			std::string getDescription() const {return m_description;}

			void setMnemo(std::string mnemo){m_mnemo = mnemo;}
			std::string getMnemo() const {return m_mnemo;}

			void setCmdEtat(std::string cEtat){m_cmdEtat = cEtat;}
			std::string getCmdEtat() const {return m_cmdEtat;}

			void setHoroHisto(std::string horoHisto){m_horoHisto = horoHisto;}
			std::string getHoroHisto() const {return m_horoHisto;}
			
			void setUnit(std::string unit) { m_unit = unit;}
			std::string getUnit() const {return m_unit;}

			void setType(Type type){m_type = type;}
			void setType(Type type, std::string direct);
			Type getType() const {return m_type;}

			void setTypeSimple(TypeSimple type){m_typeSimple = type;}
			TypeSimple getTypeSimple() const {return m_typeSimple;}

			void setDataPGMA(DataPGMA::Mois mois, std::string jours);
			void setDataPGMA(DataPGMA data);
			void setDataPGMH(DataPGMH::Jour jour, std::string creneau);
			void setDataPGMH(DataPGMH data);
			void setDataPGMHsetHeure(DataPGMH::Jour jour, std::string heure);
			void setDataSimple(e_DEVIO_Objects devObj, std::string val);
			void setDataSimple(DataSimple data);
			void setDataOptimi(std::vector<std::string> & optimField);
			void setDataOptimi(DataOptimi data);
			void setDataCourbChauf(std::vector<std::string> output);
			void setDataCourbChauf(DataCourbeChauf data);
			void setDataPID(std::vector<std::string> output, std::string sep);
			void setDataPID(DataPID data);

			DataSimple& getDataSimple() {return m_dSimple;}
			DataPGMA& getDataPGMA()  {return m_dPGMA;}
			DataPGMH& getDataPGMH()  {return m_dPGMH;}
			DataOptimi& getDataOptimi()  {return m_dOptimi;}
			DataCourbeChauf& getDataCourbChauf()  { return m_dCourbChauf; }
			DataPID& getDataPID()  { return m_dPID;}

			std::map <std::string, std::string > getValListAcquis() const{ return m_valListAcquis;}
			void setValListAcquis(std::string adr, std::string val) { m_valListAcquis[adr] = val;} 

			std::string makeName( std::string descrip, const std::string &address, bool histo=false );
			void clear();
			
		private:
			std::string m_adr;
			std::string m_description;
			std::string m_mnemo;
			std::string m_cmdEtat;
			std::string m_horoHisto;
			std::string m_unit;

			Type m_type;
			TypeSimple m_typeSimple;
			DataSimple m_dSimple;
			DataPGMA m_dPGMA;
			DataPGMH m_dPGMH;
			DataOptimi m_dOptimi;
			DataCourbeChauf m_dCourbChauf;
			DataPID m_dPID;
			std::map <std::string, std::string >  m_valListAcquis;
	};
	typedef std::map<std::string, Data> DataMap;

//********************** DATA TRACE *****************************
	class DataTp
	{

		public:
			DataTp();

				void setAdrTp(std::string);
				std::string getAdrTp() const {return m_adrTp;}
				std::string getAdrTp(int inc) const;

				void setMnemoTp(std::string mnemo){m_mnemoTp = mnemo;}
				std::string getMnemoTp() const{return m_mnemoTp;}

				void setTypeTp( std::string type ) ;
				std::string getTypeTp() const { return m_typeTp;}

				void setMoyenneTp (std::string moyenne);
				std::string getMoyenneTp() const{return m_moyenneTp;}

				void setEtatTp( std::string etat );
				std::string getEtatTp() const {return m_etatTp;}

				void setUnitTp( std::string unit);
				int getUnitTp() const {return m_unitTp;}

				void setDelaiTp ( std::string delai);
				float getDelaiTp() const {return m_delaiTp ;}

				void setNomTp (std::string nom) { m_nomTrace = nom;}
				std::string getNomTp(){return m_nomTrace;}

				void setValMinTp (std::string valmin );
				float getValMinTp() const {return m_valMinTp;}

				void setValMaxTp (std::string valmax);
				float getValMaxTp() const {return m_valMaxTp;}

				void setNombrePas (std::string nombrepas);
				double getNombrePas() const {return m_nombrePas;}
				
				void setPas (std::string pas) ;
				int getPas() const {return m_pas;}

				void setListSamples (time_t date, std::string val) { m_listeSamples[date] = val;}
				std::map<time_t,std::string> getListSamples() const { return m_listeSamples; }

				void setRecentDateT (std::string date) {m_recentDateT=date;}
				std::string getRecentDate() const {return m_recentDateT;}

				std::string formeHoroTrace2(std::string horoDate);
				std::string formeHoroTrace3(std::string horoDate);
				static std::string horoTrace3Forme(std::string dateCtx);

				void clear();
				
		private:
				std::map<time_t,std::string> m_listeSamples;
				std::string m_recentDateT;
				std::string m_adrTp;
				std::string m_mnemoTp;
				std::string	m_typeTp;
				std::string	m_moyenneTp;
				std::string m_nomTrace;
				std::string m_etatTp;
	
				int m_pas;
				float m_valMaxTp;
				float m_valMinTp;
				float m_delaiTp;
				int m_unitTp;
				double m_nombrePas;
	};
	typedef std::map<std::string, DataTp> DataTpMap;

//********************** DATA J *****************************	
	class DataJ
	{
		public:
			DataJ();

				void setIndex(std::string index){m_index=index;}
				std::string getIndex() const {return m_index;}
				
				void setSiteId( std::string Id );
				long int getSiteId() const { return m_siteId;}

				void setNumRess (std::string num);
				std::string getNumRess() const{return m_numRess;}

				void setMnemoRess(std::string mnemo){m_mnemoRess = mnemo;}
				std::string getMnemoRess() const{return m_mnemoRess;}


				void setDate( std::string date) {m_date = date;}
				std::string getDate() const {return m_date;}

				void setAttribut(std::string attribut){m_attributRess = attribut;}
				std::string getAttribut() const{return m_attributRess;}

				void setInfoRess(std::string info){m_infoRess = info;}
				std::string getInfoRess() const{return m_infoRess;}

				void setCodeStatut(std::string codeStatut){m_codeStatut = codeStatut;}
				std::string getCodeStatut() const{return m_codeStatut;}

				void setEtatRess(std::string Etat){m_etatRess = Etat;}
				std::string getEtatRess() const{return m_etatRess;}


				void setSiteNom(std::string nom){m_siteNom = nom;}
				std::string getSiteNom() const{return m_siteNom;}

				void setVal(double val){m_val = val;}
				double getVal() const{return m_val;}

				void setDateReqJ ( std::string date){m_dateReqJ = date;}
				std::string getDateReqJ(){return m_dateReqJ;}

				std::string formeHoroDate(std::string horoDate);

				bool StatutCodeJ(std::string code);
				bool SetMinVal(std::string code, std::string val, std::string attribut); 
				bool SetMaxVal ( std::string code, std::string val, std::string attribut);

				void clear();
				void setDataSimpleJ(e_DEVIO_Objects devObj, std::string val) {m_dSimpleJ.constuctInfo(devObj, val);}
				DataSimple getDataSimpleJ(){return m_dSimpleJ;}

		private:
				std::string	m_mnemoRess;
				std::string m_date;
				std::string m_etatRess;
				std::string m_infoRess;
				std::string m_attributRess;
				std::string m_codeStatut;
				std::string m_siteNom;
				std::string m_index;
				std::string m_dateReqJ;
				std::string m_min;
				std::string m_max;
				std::string m_numRess;
				double m_val;
				long int m_siteId;	
				DataSimple m_dSimpleJ;	
	};
//********************** DATA PE,PB *****************************
	class DataP
	{
		public:
			DataP();
			
			std::string getBoucleNum() const {return m_boucleNum;}
			void setBoucleNum(std::string boucleNum) { m_boucleNum = boucleNum;}

			void setListeNum(std::string listeNum) { m_listeNum = listeNum;}
			std::string getListeNum() const {return m_listeNum;}

			std::string getHDebutFinExcep1() const { return m_heureDebutFinExp1;}
			std::string getHDebutFinExcep2() const { return m_heureDebutFinExp2;}

			void setHDebutFinExcep1 ( std::string hDebutFin) { m_heureDebutFinExp1 = hDebutFin; }
			void setHDebutFinExcep2 ( std::string hDebutFin) { m_heureDebutFinExp2 = hDebutFin; }

			std::string getRess() const { return m_ress;}
			void setRess (std::string ress) { m_ress = ress;}

			void setExeption(int numExp, std::string creneau);

			void setDirect( bool direct );
			bool getDirect( );
			
			time_t getUlTime(std::string jour, std::string mois);

			void setExceptList(std::string dateDebutFin) {m_exceptList.push_back(dateDebutFin);}
			void concatenateExceptList (std::vector<std::string> list) {m_exceptList.insert(m_exceptList.end(), list.begin(), list.end());}
			std::vector<std::string> getExceptList() const {return m_exceptList;}

			void setBoucleJour(std::string boucleJour) {m_boucleJour.push_back(boucleJour);}
			std::vector<std::string> getBoucleJour() const {return m_boucleJour;}

			void clear();
			
		private:
			std::string m_boucleNum;
			std::string m_ress;
			std::string m_listeNum;
			std::string m_nbrJours;
			std::string m_heureDebutFinExp1;
			std::string m_heureDebutFinExp2;
			std::vector<std::string> m_exceptList;
			std::vector<std::string> m_boucleJour;
			bool m_direct;
	};

	//********************** DATA ERESS & RESSL *****************************
	class DataRess
	{	
		public:
			DataRess();
			
			std::string getRessNum() const {return m_numRess;}
			void setRessNum(std::string ressNum) { m_numRess = ressNum;}

			void setListeNum(std::string listeNum) { m_listeNum = listeNum;}
			std::string getListeNum() const {return m_listeNum;}

			void clear();
			
		private:
			std::string m_numRess;
			std::string m_listeNum;
				
	};


} } 
#endif

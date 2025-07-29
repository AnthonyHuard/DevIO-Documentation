//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 4786 4251 )

#include "Data.h"
#include "Action.h"
#include "AdressTrsii.h"
#include "Equipment.h"
#include <time.h>   
#include "DevIOKit.h"
#include "DevIOKitTrace.h"

#include <iostream>
#include <map>
#include <boost/tokenizer.hpp>

#define NBR_CHAMPS_PID  13   // Pour detecter la trame PID reçu ^^
namespace DevIO { namespace TrsIIIE {

/// *************************** DATA CLASSIQUE  ************************************************************************

Data::Data()
{
}

void Data::clear()
{
	m_adr="";
	m_description="";
	m_mnemo="";
	m_cmdEtat="";
	m_horoHisto="";

	m_dSimple.clear();
	m_dPGMA.clear();
	m_dPGMH.clear();
}
//**********
void Data::setDataPGMA(DataPGMA::Mois mois, std::string jours)
{ 
	m_dPGMA.constuctInfo(mois, jours); 
}
void Data::setDataPGMA(DataPGMA data)
{ 
	m_dPGMA = data; 
}
//*********
void Data::setDataPGMHsetHeure(DataPGMH::Jour jour, std::string heure)
{ 
	m_dPGMH.setHeure(jour, heure); 
}
void Data::setDataPGMH(DataPGMH::Jour jour, std::string creneau)
{ 
	m_dPGMH.constuctInfo(jour, creneau); 
}
void Data::setDataPGMH(DataPGMH data)
{ 
	m_dPGMH = data; 
}
//**********
void Data::setDataSimple(e_DEVIO_Objects devObj, std::string val)
{
	m_dSimple.constuctInfo(devObj, val);
}
void Data::setDataSimple(DataSimple data)
{
	m_dSimple = data;
}
//**********
void Data::setType(Type type, std::string direct)
{
	m_type=type;
	bool b = direct == "D" ? true : false;
	switch(type)
	{
	case PGMA:
			m_dPGMA.setDirect(b);
		break;
	case PGMH:
			m_dPGMH.setDirect(b);
		break;
	}
}

void Data::setAdr(std::string const& adr)
{
	std::istringstream iss(adr);
	int iadr; iss >> iadr; iadr += 0;
	std::ostringstream oss; oss << iadr;
	m_adr = oss.str();
}

std::string Data::getAdr(int inc) const
{
	std::istringstream iss( m_adr );
	int iadr; iss >> iadr; iadr += inc;
	std::ostringstream oss; oss << iadr;
	return oss.str();
}

std::string Data::makeName( std::string descrip, const std::string &address, bool histo )
{
	std::string suffix = "_" + address;

	if ( histo )
		suffix += "_H";

	std::string::size_type len = descrip.length();
	while ( len > 1 && descrip[ len - 1 ] == ' ' )
	{
		descrip.erase( --len );
	}

	for(std::string::size_type i = 0 ; i < len; ++i )
	{
		std::string::value_type c = descrip[i];
		if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			descrip[i] = 'e';
		}
		else if(c == 'à' || c == 'â' || c == 'ä')
		{
			descrip[i] = 'a';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			descrip[i] = 'u';
		}
		else if(c == 'ç')
		{
			descrip[i] = 'c';
		}
		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			descrip[i] = c;
		}
		else
		{
			descrip[i] = '_';
		}
	}

	std::string::size_type p;
	while ( ( p = descrip.find( "__" ) ) != std::string::npos )
	{
		descrip.erase( p, 1 );
	}

	if ( descrip.length() + suffix.length() > DEVIO_LEN_OBJECT_NAME )
		descrip.erase( DEVIO_LEN_OBJECT_NAME - suffix.length() );

	descrip += suffix;

	return descrip;
}

//***********
void Data::setDataOptimi(std::vector<std::string> & optimField)
{
	m_dOptimi.setInfos(optimField);
}

void Data::setDataOptimi(DataOptimi data)
{ 
	m_dOptimi = data; 
}
//***********
void Data::setDataCourbChauf(DataCourbeChauf data)
{ 
	m_dCourbChauf = data; 
}

void Data::setDataCourbChauf(std::vector<std::string> output)
{ 
	m_dCourbChauf.setInfos(output); 
}
//************
void Data::setDataPID(DataPID data)
{
	m_dPID=data;
}
void Data::setDataPID(std::vector<std::string> output, std::string sep)
{
	m_dPID.setInfos(output, sep);
}

//******* DATASIMPLE **********
DataSimple::DataSimple()
{
}

void DataSimple::constuctInfo(e_DEVIO_Objects devObj, std::string& val)
{
	if(val.find(",")!= std::string::npos)
	{
		val[val.find(",")]='.';    // REmplacer la ", " par un "."
	}

	std::istringstream iss(val);
	m_type = devObj;

	switch(m_type)
	{
	case DEVIO_DATA_BOOL:
		iss>>m_value.b;
		break;
	case DEVIO_DATA_FLOAT:
		iss>>m_value.f;
		break;
	case DEVIO_DATA_DOUBLE:
		iss >> m_value.d;
		break;
	case DEVIO_DATA_LONG:
		iss>>m_value.l;
		break;
	}
}

void DataSimple::clear()
{			
	memset(&m_value,0,sizeof(_DEVIO_VALUE));
}

void DataSimple::operator =(DataSimple data)
{
	m_type = data.getType();
	m_value = data.getDevValue();
}

//********** DATAPGMH ************************
DataPGMH::DataPGMH()
{
}

void DataPGMH::constuctInfo(Jour jour, std::string creneau)
{
	//deb fin 
	//hhmmhhmm hhmmhhmm hhmmhhmm
	if ( creneau.size() != 24 )
		return;

	std::string heure;
	std::string::const_iterator first;
	int i;
	for( first = creneau.begin(), i=0; first != creneau.end(); first+=8, i+=8 )
	{
		heure = creneau.substr(i,2);
		heure+=":";
		heure += creneau.substr(i+2,2);
		heure+="-";
		heure += creneau.substr(i+4,2);
		heure+=":";
		heure += creneau.substr(i+6,2);

		setHeure(jour, heure);
	}	
}

void DataPGMH::setHeure(Jour jour, std::string hDebutFin)
{	//hh:mm-hh:mm
	m_data.insert( std::pair<Jour, std::string>(jour, hDebutFin) );
}

std::string DataPGMH::getHeureDebut(Jour jour, int creneau)
{
	return getHeure(true,jour, creneau);
}
std::string DataPGMH::getHeureFin(Jour jour, int creneau)
{
	return getHeure(false,jour, creneau);
}
std::string DataPGMH::getHeure(bool debut, Jour jour, int creneau)
{
	if (creneau < 1 || creneau>3)
		return "";

	std::pair<JourMap::iterator, JourMap::iterator> itit = m_data.equal_range(jour);
	int i = 1;
	std::string str;
	for (JourMap::iterator it = itit.first; it != itit.second; ++it)
	{
		if (i++ == creneau)
		{
			str = it->second;
			break;
		}
	}

	typedef boost::tokenizer<boost::char_separator<char> > my_tok;
	boost::char_separator<char> sepB( "-" );
	my_tok tok( str, sepB );

	my_tok::const_iterator it2 = tok.begin();
	if( it2 != tok.end() )
	{
		if(debut)
			return *it2;
		++it2;
		if( it2 != tok.end() )
		{
			return *it2;
		}
	}
	return "";
}

void DataPGMH::setDirect( bool direct )
{
	m_direct = direct;
}

bool DataPGMH::getDirect( )
{
	return m_direct;
}

void DataPGMH::operator =(DataPGMH data)
{
	m_data = data.getInfos();
	m_direct = data.getDirect();
}

void DataPGMH::clear()
{
	m_data.clear();
}

//*************** DATAPGMA *****************
DataPGMA::DataPGMA()
{
}

void DataPGMA::constuctInfo(Mois mois, std::string jours)
{
	int nbrJ=0;
	switch(mois)
	{
	case janvier:
	case mars:
	case mai:
	case juillet:
	case aout:
	case octobre:
	case decembre:
		nbrJ=31;
		break;
	case avril:
	case juin:
	case septembre:
	case novembre:
		nbrJ=30;
		break;
	case fevrier:
		nbrJ=29;
		break;
	}

	std::istringstream iss(jours);
	ULONG val; iss >> std::hex >> val;
	for(int i=0; i!=nbrJ; ++i)
	{
		bool b = ((val >> i) & 0x01) ? true : false ;
		setInfo(mois, b);
	}
}

void DataPGMA::setInfo( Mois mois, bool jour )
{
	m_data[mois].push_back( jour );
}

void DataPGMA::setInfo( Mois mois, int jour, bool val)
{
	m_data[mois][jour]=val;
}

void DataPGMA::setDirect( bool direct )
{
	m_direct = direct;
}


void DataPGMA::operator =(DataPGMA data)
{
	m_data = data.getInfos();
	m_direct = data.getDirect();
}

void DataPGMA::clear()
{
	m_data.clear();
}
 //********** DATA OPTIMISUER  ******************
DataOptimi::DataOptimi()
:m_verrou(false),
m_coefRectif(0),
m_numPhase(0),
m_valPoint(0)
{
}

void DataOptimi::operator =(DataOptimi data)
{
	m_type = data.getType();
	m_value = data.getDevValue();
	m_unite = data.getUnite();
	m_etatAlarm = data.getEtatAlarme();
	m_tempsCalcul = data.getTmpsCalcul();
	m_numPhase = data.getNumPhase();
	m_valPoint = data.getValPoint();
	m_coefRectif = data.getCoefRectif();
	m_verrou = data.getVerrou();
	m_horo = data.getHoro();
}

void DataOptimi::constuctInfo(e_DEVIO_Objects devObj, std::string& val)
{
	if(val.find(",")!= std::string::npos)
	{
		val[val.find(",")]='.';    // REmplacer la ", " par un "."
	}

	std::istringstream iss(val);
	m_type = devObj;

	switch(m_type)
	{
	case DEVIO_DATA_BOOL:
		iss>>m_value.b;
		break;
	case DEVIO_DATA_FLOAT:
		iss>>m_value.f;
		break;
	case DEVIO_DATA_LONG:
		iss>>m_value.l;
		break;
	}
}
//****************
void DataOptimi::setInfos(std::vector<std::string> & optimField)
{	
	setInfosHoro(optimField[0]);
	m_verrou = optimField[1]=="1" ? true:false;

	std::istringstream iss(optimField[2]);
	iss >> m_coefRectif;
	iss.clear();

	iss.str(optimField[3]);
	iss >> m_numPhase;
	iss.clear();

	iss.str(optimField[4]);
	iss >> m_tempsCalcul;

	m_etatAlarm = optimField[5];

	std::string s = optimField[5];
	std::string valPropre = optimField[6].substr( optimField[6].find(":")+1, optimField[6].size()-(optimField[6].find(":")+1) );
	m_unite=optimField[6].substr(0,optimField[6].find(":"));
	
	constuctInfo(DEVIO_DATA_FLOAT, valPropre);
	iss.str(valPropre);
	iss >> m_valPoint;
}

void DataOptimi::setInfosHoro(std::string trame)
{
	if( trame.size() == 7*6*4 )
	{		
		for(DataPGMH::Jour j=DataPGMH::Jour::dimanche; j<=DataPGMH::Jour::samedi; j=DataPGMH::Jour(int(j)+1) )
		{
			HORODATE horo;

			horo.dRelance = trame.substr(0,4);
			horo.dOccupation = trame.substr(4,4);
			horo.dIntermittence = trame.substr(8,4);
			horo.fIntermittence = trame.substr(12,4);
			horo.dRechCoupureH = trame.substr(16,4);
			horo.fOccupation = trame.substr(20,4);

			m_horo[j].push_back(horo);
			trame = trame.substr(24);
		}
	}
}

//********************* DATA COURBE CHAUFFE ****************************************
DataCourbeChauf::DataCourbeChauf()
:m_Td1(0),
 m_Td2(0),
 m_Td3(0),
 m_TdMax(0),
 m_Te1(0),
 m_Te2(0),
 m_Te3(0),
 m_TdMin(0),
m_cassure(false)
{
}

void DataCourbeChauf::setInfos(std::vector<std::string> &courbeField)
{
	std::istringstream iss;
	iss.str(courbeField[0]);
	iss >> m_Td1;

	iss.clear();
	iss.str(courbeField[1]);
	iss >> m_Td2;

	iss.clear();
	iss.str(courbeField[2]);
	iss >> m_Td3;

	iss.clear();
	iss.str(courbeField[3]);
	iss >> m_TdMax;

	iss.clear();
	iss.str(courbeField[4]);
	iss >> m_Te1;

	iss.clear();
	iss.str(courbeField[5]);
	iss >> m_Te2;

	iss.clear();
	iss.str(courbeField[6]);
	iss >> m_Te3;

	iss.clear();
	iss.str(courbeField[7]);
	iss >> m_TdMin;

	m_cassure = courbeField[8] =="1" ? true : false;
}

//************************ DATA PID  ***************************
DataPID::DataPID()
:m_propo(0),
m_intergral(0),
m_derive(0),
m_corP(0),
m_corI(0),
m_corD(0),
m_limi(0),
m_tempsBoucle(0),
m_wxyz(0)
{
}

void DataPID::setInfos(std::vector<std::string> output, std::string & sep)
{
	std::istringstream iss;
	
	iss.clear();
	iss.str(replaceVirgulePoint(output[2]));
	iss >> m_propo;

	iss.clear();
	iss.str(replaceVirgulePoint(output[3]));
	iss >> m_intergral;
	
	iss.clear();
	iss.str(replaceVirgulePoint(output[4]));
	iss >> m_derive;

	iss.clear();
	iss.str(replaceVirgulePoint(output[5]));
	iss >> m_corP;

	iss.clear();
	iss.str(replaceVirgulePoint(output[6]));
	iss >> m_corI;

	iss.clear();
	iss.str(replaceVirgulePoint(output[7]));
	iss >> m_corD;

	iss.clear();
	iss.str(replaceVirgulePoint(output[8]));
	iss >> m_limi;

	iss.clear();
	iss.str(replaceVirgulePoint(output[9]));
	iss >> m_tempsBoucle;

	iss.clear();
	iss.str(replaceVirgulePoint(output[10]));
	iss >> m_wxyz;
}

std::string DataPID::replaceVirgulePoint(std::string trame)
{
	if(trame.find(",")!= std::string::npos)
	{
		trame[trame.find(",")]='.';    // REmplacer la ", " par un "."
	}
	return trame;
}

//********************************** DATA TP, T et TRACE ***********************************
DataTp::DataTp()
{
}

void DataTp::setAdrTp(std::string adr)
{
	std::istringstream iss( adr );
	int iadr; iss >> iadr; iadr+=0;
	std::ostringstream oss; oss << iadr;
	m_adrTp = oss.str();
}

std::string DataTp::getAdrTp(int inc) const
{
	std::istringstream iss( m_adrTp );
	int iadr; iss >> iadr; iadr += inc;
	std::ostringstream oss; oss << iadr;
	return oss.str();
}

void DataTp::setTypeTp ( std::string type )
{
	if (type == "1" )
		m_typeTp = "T.O.R";
	else if (type == "2")
		m_typeTp = "Analogique";
}

void DataTp::setMoyenneTp (std::string moyenne)
{
	if (moyenne == "0")
		m_moyenneTp = "Non";
	else if (moyenne == "1")
		m_moyenneTp = "Oui";
}
 
void DataTp::setEtatTp ( std::string etat )
{
	if (etat == "M")
		m_etatTp = "M";
	else if (etat == "A")
		m_etatTp = "A";
	else
		m_etatTp ="";
}

void DataTp::setUnitTp ( std::string unit)
{
	std::istringstream iss( unit);
	iss >> m_unitTp;
}

void DataTp::setDelaiTp ( std::string delai)
{
	std::istringstream iss( delai);
	iss >> m_delaiTp;
}
void DataTp::setValMinTp ( std::string valmin)
{
	std::istringstream iss( valmin);
	iss >> m_valMinTp;
}
void DataTp::setValMaxTp ( std::string valmax)
{
	std::istringstream iss( valmax);
	iss >> m_valMaxTp;
}

void DataTp::setNombrePas ( std::string nombrepas)
{
	std::istringstream iss( nombrepas);
	iss >> m_nombrePas;
}
void DataTp::setPas ( std::string pas)
{
	std::istringstream iss( pas);
	iss >> m_pas;
}

//****** Formate Date TRACE && T Request ********
std::string DataTp::formeHoroTrace2(std::string horoDate)
{
	if (horoDate.length() < 14)
		return "11/11/11 11:11:11";

	//JJMMAAAAHHmmss => jj/mm/aa hh:mm:ss
	std::string sampleDate;
	sampleDate = horoDate.substr(0,2);
	sampleDate += "/";
	sampleDate += horoDate.substr(2,2);
	sampleDate += "/";
	sampleDate += horoDate.substr(6,2);
	sampleDate += " ";
	sampleDate += horoDate.substr(8,2);
	sampleDate += ":";
	sampleDate += horoDate.substr(10,2);
	sampleDate += ":";
	sampleDate += horoDate.substr(12,2);

	return sampleDate;
}

//**** Formate Date T? Request Si le NbrPas==0 ====> AAAAmmjjhhmmss == Valeur échantillon ****
std::string DataTp::formeHoroTrace3(std::string horoDate)
{
	if (horoDate.length() < 14)
		return "11/11/11 11:11:11";

	//AAAAmmjjhhmmss => jj/mm/aa hh:mm::ss
	std::string sampleDate;
	sampleDate = horoDate.substr(6,2);
	sampleDate += "/";
	sampleDate += horoDate.substr(4,2);
	sampleDate += "/";
	sampleDate += horoDate.substr(2,2);
	sampleDate += " ";
	sampleDate += horoDate.substr(8,2);
	sampleDate += ":";
	sampleDate += horoDate.substr(10,2);
	sampleDate += ":";
	sampleDate += horoDate.substr(12,2);

	return sampleDate;
}
std::string DataTp::horoTrace3Forme(std::string sampleDate)
{
	if (sampleDate.length() < 17)
		return "";

	//jj/mm/aa hh:mm::ss => AAAAmmjjhhmmss
	std::string horoDate="20";
	horoDate += sampleDate.substr(6,2);
	horoDate += sampleDate.substr(3,2);
	horoDate += sampleDate.substr(0,2);
	horoDate += sampleDate.substr(9,2);
	horoDate += sampleDate.substr(12,2);
	horoDate += sampleDate.substr(15,2);
	return horoDate;
}

void DataTp::clear()
{
	m_adrTp="";
	m_mnemoTp="";
	m_typeTp="";
	m_moyenneTp="";
	m_nomTrace="";
	m_etatTp="";
	m_valMaxTp=0;
	m_valMinTp=0;
	m_delaiTp=0;
	m_unitTp=0;	
}

//*****************************  DATA J Request ***************************************
DataJ::DataJ()
{
}
void DataJ::setSiteId( std::string Id)
{
	std::istringstream iss( Id);
	iss >> m_siteId;
}

void DataJ::setNumRess ( std::string numRess)
{
	std::istringstream iss( numRess);
	long int inum; iss >> inum; inum = inum+0;
	std::ostringstream oss;
	oss << inum;
	m_numRess=oss.str();
}

//***** pour mettre le STATUT dans l'historique *** 
bool DataJ::StatutCodeJ ( std::string code)
{
	bool b;
	if( code == "A" )
	{
		b = true;
	}

	if (code == "D" ||code == ".")
	{
		b = false;
	}

	return b;
}

//****  pour mettre les Min dans l'historique *****
bool DataJ::SetMinVal ( std::string code, std::string val, std::string attribut)
{
	bool b;
	if( (code == "A") )
	{
		std::size_t trouve = attribut.find("E-");
		if (trouve!=std::string::npos)
		{
			b =  true;
		}
		else
		{
			std::size_t trouve = val.find("-");	
			if (trouve!=std::string::npos)
			{
				val=val.substr(trouve+1);
				if(  val.find_first_not_of("0123456789") == std::string::npos)
					m_min=val;
				else
					b =  true;
			}
			else
				b =  false;
		}
	}
	if ((code == "D") ||(code == "."))
		b =  false;

	return b;
}

//****** pour mettre les Max dans l'historique  ********
bool DataJ::SetMaxVal ( std::string code, std::string val, std::string attribut)
{
	bool b;
	if( (code == "A") )
	{
		std::size_t trouve = attribut.find("E+");
		if (trouve!=std::string::npos)
		{
			b= true;
		}
		else
		{
			std::size_t trouve = val.find("+");
			
			if (trouve!=std::string::npos)
			{
				val=val.substr(trouve+1);
				if( val.find_first_not_of("0123456789") == std::string::npos)
					m_max=val;
				else
					b= true;
			}
			else
				b= false;
		}
	}
	if ((code == "D") ||(code == "."))
		b= false;

	return b;
}

 //******  Formater  la date de la requete J ********
std::string DataJ::formeHoroDate(std::string horoDate)
{
	if (horoDate.length() < 14)
		return "11/11/11 11:11:11";

	//AAAAMMJJHHmmss => jj/mm/aa hh:mm:ss
	std::string horoDateFormate;
	horoDateFormate = horoDate.substr(6,2);
	horoDateFormate += "/";
	horoDateFormate += horoDate.substr(4,2);
	horoDateFormate += "/";
	horoDateFormate += horoDate.substr(2,2);
	horoDateFormate += " ";
	horoDateFormate += horoDate.substr(8,2);
	horoDateFormate += ":";
	horoDateFormate += horoDate.substr(10,2);
	horoDateFormate += ":";
	horoDateFormate += horoDate.substr(12,2);

	return horoDateFormate;
}

void DataJ::clear()
{
	m_mnemoRess = "";
	m_date = "";
	m_etatRess = "";
	m_infoRess = "";
	m_siteNom = "";
	m_codeStatut = "";
	m_attributRess = "";
	m_index = "";
	m_min="";
	m_max="";
	m_numRess = "";
	m_siteId = 0;
	
}

//************** DATA PE, PB *******************
DataP::DataP()
{
}
void DataP::clear()
{
	m_boucleNum = "";
	m_ress = "";
} 

time_t DataP::getUlTime(std::string jour, std::string mois)
{
	struct tm sTime;

	memset( &sTime, 0, sizeof( sTime ));

	std::istringstream iss;

	iss.str(jour);
	iss >> sTime.tm_mday;
	iss.clear();
	
	int ii;
	iss.str(mois); iss >> ii;
	sTime.tm_mon = ii-1;
	iss.clear();
		
	sTime.tm_year =  (13+2000)-1900;	
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	sTime.tm_isdst = -1;

	return mktime( &sTime );
}



//************** DATA eRESSL ERESS ************************
DataRess::DataRess()
{
}
void DataRess::clear()
{
	m_numRess = "";
	m_listeNum = "";
}


} }

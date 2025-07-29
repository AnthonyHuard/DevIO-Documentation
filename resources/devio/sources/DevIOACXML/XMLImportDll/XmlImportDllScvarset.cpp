#pragma warning( disable: 4786 4091 4275)

#include <windows.h>	       
 
#include <DevIO.h>
#include <DevIoKit.h>
#include <DevIOKitMemory.h>
#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"
#include "DevIOIdParameters.h"

#include <fstream>
#include <map>
#include <set>
#include <boost/regex.hpp>

extern "C" {
extern  USHORT DevIODiscoveryObject(HANDLE psHandle, // Handle du contexte de découverte
				   PSZ    pszEquipmentInterface,
				   USHORT usStartStop, // début ou fin de découverte de l'objet (ex un bloc)
				   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   USHORT usNumberOfOthersParameters,
				   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
				   USHORT usStatus,ULONG  ulInfoFlag); // status OK ou non de la découverte..
extern USHORT  DevIODiscoveryStop(HANDLE psHandle, _DEVIO_EQUIPMENT sDevioEquipment,
								USHORT usStatus);
extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;
};


namespace DevIO { namespace Sincom {
	class ErrorConfig : public ServNT::ErrorMessage<ErrorConfig> {};

	typedef std::set< std::string > VarList;

	class VarSet {
	public:
		typedef DevIOSharedPtr<VarSet> Ptr;

		VarSet(const std::string &name);
		void addVar(const std::string &varName, const std::string &varAddress, const std::string &varType);
		void setMode(const std::string &mode);
		void setHost(const std::string &host);
		unsigned short export2(PTELYO_XML_DEVICE_REQUEST psDevice);
		const std::string& name() const { return m_name; }

	private:
		struct VarDesc {
			VarDesc() {}
			VarDesc(const std::string &n, const std::string &a, USHORT t, unsigned short l, USHORT ot)
				: name(n), address(a), type(t), length(l), objectType(ot) {}
			std::string name;
			std::string address;
			USHORT type;
			USHORT objectType;
			unsigned short length;
		};
		typedef std::vector<VarDesc> VarVector;
		std::string m_name;
		std::string m_mode;
		std::string m_host;
		USHORT m_varType;
		VarVector m_vars;
	};

	typedef std::map<std::string, VarSet::Ptr> VarSetMap;
	struct TypeDesc {
		USHORT devioType;
		boost::regex re;
		bool array;
		TypeDesc(const char* r, USHORT t, bool a) : devioType(t), re(r), array(a) {}
		bool operator==(const std::string& r);
	};
	typedef std::list<TypeDesc> VarTypes;

	struct FindVarType {
		FindVarType(const std::string &t, unsigned short& l, USHORT& c, bool& a, unsigned short& al)
			: type(t), length(l), code(c), array(a), arrayLength(al) {}

		bool operator()(const TypeDesc& td);

		std::string type;
		unsigned short& length;
		USHORT& code;
		bool& array;
		unsigned short& arrayLength;
	};

	VarTypes g_varTypes;

	struct varTypesDesc {
		char *name;
		USHORT value;
		bool array;
	} varTypesInit [] = {
		{"bool", DEVIO_DATA_BOOL, false},
		{"byte", DEVIO_DATA_BYTE, false},
		{"ushort", DEVIO_DATA_USHORT, false},
		{"short", DEVIO_DATA_SHORT, false},
		{"ulong", DEVIO_DATA_ULONG, false},
		{"long", DEVIO_DATA_LONG, false},
		{"float", DEVIO_DATA_FLOAT, false},
		{"double", DEVIO_DATA_DOUBLE, false},
		{"string(\\[([0-9]+)\\])?", DEVIO_DATA_STRING, false},
		{"array\\[#([0-9]+)\\] of (.*)", 0, true},
		{0, 0}
	};

	bool TypeDesc::operator==(const std::string& r) {
		boost::cmatch matchResult;
		bool ok = boost::regex_match( r.c_str(), matchResult, re );
		if (ok && array) {
			ok = (std::find(DevIO::Sincom::g_varTypes.begin(), DevIO::Sincom::g_varTypes.end(), std::string(matchResult[2].first, matchResult[2].second)) != g_varTypes.end());
		}
		return ok;
	}

	bool FindVarType::operator()(const TypeDesc& td) {
		boost::cmatch matchResult;
		if ( boost::regex_match( type.c_str(), matchResult, td.re ) )
		{
			if (td.array && matchResult.size() >= 3) // Array
			{
				std::string s( matchResult[1].first, matchResult[1].second );
				std::istringstream iss(s);
				iss >> arrayLength;
				if (iss.fail() || !iss.eof())
				{
					length = 0;
					return false;
				}

				s.assign( matchResult[2].first, matchResult[2].second );
				unsigned short al = 0;
				bool a = false;
				DevIO::Sincom::FindVarType fvt(s, length, code, a, al);
				VarTypes::iterator ii = std::find_if(DevIO::Sincom::g_varTypes.begin(), DevIO::Sincom::g_varTypes.end(), fvt );
				if (a) // no sub arrays
					return false;

				array = true;
				return true;
			}
			else if (matchResult.size() >= 3) // String
			{
				std::string l( matchResult[2].first, matchResult[2].second );
				if (!l.empty())
				{
					std::istringstream iss(l);
					iss >> length;
					if (iss.fail() || !iss.eof())
					{
						length = 0;
						return false;
					}
				}
			}

			code = td.devioType;
			return true;
		}

		return false;
	}


} }

static
void CreateAlarmData(PTELYO_XML_DEVICE_REQUEST psDevice, const std::string& name)
{
	_DEVIO_DATA sData;

	memset(&sData, 0, sizeof sData);
	strcpy((PSZ)sData.sHeaderIO.aucAddress, name.c_str());
	sData.sHeaderIO.usIOType = DEVIO_INPUT;
	sData.sHeaderIO.ulPeriodicity = 0;

	typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
	OthersParametersVector dataOthersParametersVector;
	PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
	{
		DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
		otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
		otherParameter.pszValue = name.c_str();
		dataOthersParametersVector.push_back( otherParameter );
	}
	psDataOthersParameters = &dataOthersParametersVector[0];

	USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_DATA_LONG, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   static_cast<USHORT>(dataOthersParametersVector.size()),
								   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK, // status OK ou non de la découverte..
								   0);

	if(!usErreur)
	{
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_DATA_LONG, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   static_cast<USHORT>(dataOthersParametersVector.size()),
								   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK, // status OK ou non de la découverte..
								   0);
	}
}


USHORT StartSincomScvarsetEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
	USHORT usErreur = DEVIO_OK;

	if (DevIO::Sincom::g_varTypes.empty())
	{
		DevIO::Sincom::varTypesDesc* p = DevIO::Sincom::varTypesInit;
		while (p->name != 0)
		{
			DevIO::Sincom::g_varTypes.push_back(DevIO::Sincom::TypeDesc(p->name, p->value, p->array));
			++p;
		}

	}


	DevIO::Sincom::VarSetMap varSets;
	DevIO::Sincom::VarList varList;

	std::ifstream scvarsetFile( achImportPathFile );
	if ( scvarsetFile )
	{
		static const boost::regex commentFilter( "\\s*;.*" );
		static const boost::regex setNameFilter( "\\s*\\[(.+)\\]\\s*" );
		static const boost::regex modeFilter( "\\s*Mode=(\\d)\\s*" );
		static const boost::regex hostFilter( "\\s*Host=(\\S+)\\s*" );
		static const boost::regex connectionFilter( "\\s*Connection=(\\S+)\\s*" );
		static const boost::regex varNameFilter( "\\s*;VarName\\s*=\\s*(\\S+).*" );
		static const boost::regex varTypeFilter( "\\s*;VarType\\s*=\\s*(.*)" );
		static const boost::regex varAddressFilter( "(\\s*[Vv][Aa][Rr]\\d{2})=(\\S+)\\s*" );
		boost::cmatch matchResult;

		int numLine = 1;
		try {
			DevIO::Sincom::VarSet::Ptr currentSet;
			bool currentSetNameFound = false;
			bool currentVarNameFound = false;
			bool currentVarTypeFound = false;
			std::string currentVarName, currentVarType;

			std::string line;
			while ( std::getline(scvarsetFile, line) )
			{
				while (line.length() > 0 && (line[line.length()-1] == ' ' || line[line.length()-1] == '\t'))
					line.erase(0,1);
				if (line.empty())
				{
					// commentaire
				}
				else if ( boost::regex_match( line.c_str(), matchResult, setNameFilter ) )
				{
					// Nouveau Set
					currentSetNameFound = true;
					std::string currentSetName( matchResult[1].first, matchResult[1].second );

					currentSet.reset( new DevIO::Sincom::VarSet( currentSetName ) );

					std::pair<DevIO::Sincom::VarSetMap::iterator, bool> insertResult = varSets.insert( DevIO::Sincom::VarSetMap::value_type(currentSetName, currentSet) );

					if ( !insertResult.second )
					{
						// Erreur, Set déja défini
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarSet %s already defined") % numLine % currentSetName);
					}

					currentVarNameFound = false;
				}
				else if ( boost::regex_match( line.c_str(), matchResult, modeFilter ) )
				{
					// Mode
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Mode directive found outside a VarSet") % numLine);
					}
					std::string mode( matchResult[1].first, matchResult[1].second );
					currentSet->setMode( mode );
					currentVarNameFound = false;
				}
				else if ( boost::regex_match( line.c_str(), matchResult, hostFilter ) )
				{
					// Host
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Host directive found outside a VarSet") % numLine);
					}
					std::string host( matchResult[1].first, matchResult[1].second );
					currentSet->setHost( host );
					currentVarNameFound = false;
				}
				else if ( boost::regex_match( line.c_str(), matchResult, connectionFilter ) )
				{
					// Connection
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Connection directive found outside a VarSet") % numLine);
					}
					currentVarNameFound = false;
				}
				else if ( boost::regex_match( line.c_str(), matchResult, varNameFilter ) )
				{
					// Nouveau nom de variable
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarName directive found outside a VarSet") % numLine);
					}
					if ( currentVarNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarName directive found twice") % numLine);
					}
					currentVarNameFound = true;
					currentVarName.assign( matchResult[1].first, matchResult[1].second );

					if ( varList.find( currentVarName ) != varList.end() )
					{
						// Porte déja présente:
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarName %s already defined") % numLine % currentVarName);
					}
				}
				else if ( boost::regex_match( line.c_str(), matchResult, varTypeFilter ) )
				{
					// Nouveau nom de variable
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarType directive found outside a VarSet") % numLine);
					}
					if ( currentVarTypeFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarType directive found twice") % numLine);
					}
					currentVarTypeFound = true;
					currentVarType.assign( matchResult[1].first, matchResult[1].second );

					if ( std::find(DevIO::Sincom::g_varTypes.begin(), DevIO::Sincom::g_varTypes.end(), currentVarType ) == DevIO::Sincom::g_varTypes.end() )
					{
						// Type inconnu:
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: VarType %s unknown") % numLine % currentVarType);
					}
				}
				else if ( boost::regex_match( line.c_str(), matchResult, varAddressFilter ) )
				{
					// Nouvelle adresse de variable
					if ( !currentSetNameFound )
					{
						throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Var directive found outside a VarSet") % numLine);
					}
					if ( !currentVarNameFound )
					{
						DevIOLogMsg("StartSincomScvarsetEquipmentImport", DevIO::kit::FormatedString("Error line %s: Var directive found without a VarName") % numLine);
						currentVarName = currentSet->name() + "_" + std::string( matchResult[1].first, matchResult[1].second );
						// throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Var directive found without a VarName") % numLine );
					}

					if ( !currentVarTypeFound )
					{
						currentVarType = "string";
					}
					std::string currentVarAddress( matchResult[2].first, matchResult[2].second );

					currentSet->addVar( currentVarName, currentVarAddress, currentVarType );

					varList.insert( currentVarName );
					currentVarNameFound = false;
					currentVarTypeFound = false;
				}
				else if ( boost::regex_match( line.c_str(), matchResult, commentFilter ) )
				{
					// Commentaire
					currentVarNameFound = false;
				}
				else
				{
					// Erreur de syntaxe
					throw DevIO::Sincom::ErrorConfig::create(DevIO::kit::FormatedString("Error line %s: Syntax error") % numLine );
				}

				++numLine;
			}
		}
		catch (DevIO::Sincom::ErrorConfig& e)
		{
			DevIOLogMsg("StartSincomScvarsetEquipmentImport", (PSZ) e.why().c_str());
			usErreur = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN;
	}

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   0, // pas de paramètres
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur, // status OK ou non de la découverte..
						   DEVIO_NO_FLAG);

	for (DevIO::Sincom::VarSetMap::iterator ii = varSets.begin(); ii != varSets.end(); ++ii)
	{
		ii->second->export2(psDevice);
	}
	CreateAlarmData(psDevice, "ALARM_ON");
	CreateAlarmData(psDevice, "ALARM_OFF");
	CreateAlarmData(psDevice, "ALARM_ALL_OFF");


	typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
	OthersParametersVector blocOthersParametersVector;
	PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
	_DEVIO_BLOC sBloc;
	memset(&sBloc, 0, sizeof sBloc);
	strcpy((PSZ)sBloc.sHeaderIO.aucAddress, "DncData");
	sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sBloc.sHeaderIO.ulPeriodicity = 0;

	{
		DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
		otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
		otherParameter.pszValue = "DncData";
		blocOthersParametersVector.push_back( otherParameter );
	}
	psBlocOthersParameters = &blocOthersParametersVector[0];

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   blocOthersParametersVector.size(),
								   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK, // status OK ou non de la découverte..
								   DEVIO_NO_FLAG);


	{
		_DEVIO_DATA sData;

		memset(&sData, 0, sizeof sData);
		sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		sData.sHeaderIO.ulPeriodicity = 0;

		strcpy((PSZ)sData.sHeaderIO.aucAddress, "-FT");

		OthersParametersVector dataOthersParametersVector;
		PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
		{
			DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
			otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			otherParameter.pszValue = "FILE_TYPE";
			dataOthersParametersVector.push_back( otherParameter );
		}
		psDataOthersParameters = &dataOthersParametersVector[0];

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_INT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   dataOthersParametersVector.size(),
									   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK, // status OK ou non de la découverte..
									   0);

		if(!usErreur)
		{
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_INT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   dataOthersParametersVector.size(),
									   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK, // status OK ou non de la découverte..
									   0);
		}
	}






	_DEVIO_FILE_DATA sFile;
	memset(&sFile, 0, sizeof sFile);

	strcpy((PSZ)sFile.sHeader.aucName,"DncOperation");
	strcpy((PSZ)sFile.sHeaderIO.aucAddress,"DncOperation");
	sFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
//	sFile.

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_DATA_FILE, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sFile, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   0, // pas de paramètres
			   NULL, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	if(!usErreur)
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
			   psDevice->achInterfaceEquipment,
			   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
			   DEVIO_DATA_FILE, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
			   &sFile, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
			   0, // pas de paramètres
			   NULL, // paramètres suplémentaire associé à l'objet.
			   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
								   psDevice->achInterfaceEquipment,
								   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
								   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
								   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
								   blocOthersParametersVector.size(),
								   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
								   DEVIO_OK, // status OK ou non de la découverte..
								   DEVIO_NO_FLAG);

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   0,
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur, // status OK ou non de la découverte..
						   DEVIO_NO_FLAG);

	// fermeture final du résultat de l'import..
 	DevIODiscoveryStop(psDevice,sDevioEquipment,usErreur);

	return usErreur;
}

namespace DevIO { namespace Sincom {

	VarSet::VarSet(const std::string& name)
		: m_name(name)
	{
	}

	void VarSet::addVar(const std::string& varName, const std::string& varAddress, const std::string &varType)
	{
		unsigned short length = 0, arrayLength = 0;
		USHORT type = 0;
		bool array = false;
		DevIO::Sincom::FindVarType fvt(varType, length, type, array, arrayLength);
		VarTypes::iterator ii = std::find_if(DevIO::Sincom::g_varTypes.begin(), DevIO::Sincom::g_varTypes.end(), fvt );
		if (array)
		{
			m_vars.push_back(VarDesc(varName, varAddress, DEVIO_DATA_ARRAY, arrayLength, type));
		}
		else
		{
			USHORT objectType = 0;
			if (type == DEVIO_DATA_STRING)
			{
				if (length == 0)
					length = 512;
				objectType = DEVIO_DATA_USHORT;
			}
			m_vars.push_back(VarDesc(varName, varAddress, type, length, objectType));
		}
	}

	void VarSet::setMode(const std::string &mode)
	{
		m_mode = mode;
	}

	void VarSet::setHost(const std::string &host)
	{
		m_host = host;
	}

	unsigned short VarSet::export2(PTELYO_XML_DEVICE_REQUEST psDevice)
	{
		if (m_vars.size() == 0)
			return DEVIO_OK;

		typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
		OthersParametersVector blocOthersParametersVector;
		PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
		_DEVIO_BLOC sBloc;

		USHORT usErreur = DEVIO_OK;
		if (m_name != "NoBlock")
		{
			memset(&sBloc, 0, sizeof sBloc);
			strcpy((PSZ)sBloc.sHeaderIO.aucAddress, m_name.c_str());
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			strcpy((PSZ)sBloc.sHeaderIO.aucParameters,std::string(DevIO::kit::FormatedString("-SINGLEWRITE -M %s%s%s")
						% m_mode
						% (m_host.empty() ? "" : " -H " )
						% (m_host.empty() ? "" : m_host.c_str() )
						).c_str());

			{
				DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
				otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				otherParameter.pszValue = m_name.c_str();
				blocOthersParametersVector.push_back( otherParameter );
			}
			psBlocOthersParameters = &blocOthersParametersVector[0];

			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   static_cast<USHORT>(blocOthersParametersVector.size()),
										   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK, // status OK ou non de la découverte..
										   DEVIO_NO_FLAG);
		}

		if(!usErreur)
		{
			for (size_t i = 0; i < m_vars.size(); ++i)
			{
				_DEVIO_DATA sData;

				memset(&sData, 0, sizeof sData);
				std::string address;
				if (m_name != "NoBlock")
					address = std::string( DevIO::kit::FormatedString("%s/%s") % m_name % i );
				else
					address = std::string( DevIO::kit::FormatedString("%s") % i );
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				sData.sHeaderIO.ulPeriodicity = 0;
				std::string parameters = DevIO::kit::FormatedString("-D %s") % m_vars[i].address;

				strcpy((PSZ)sData.sHeaderIO.aucAddress, address.c_str());
				strncpy((PSZ)sData.sHeaderIO.aucParameters, parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);

				if (m_vars[i].type == DEVIO_DATA_STRING || m_vars[i].type == DEVIO_DATA_ARRAY)
				{
					sData.sElectricalValue.sBuffer.usLength = 0;
					sData.sElectricalValue.sBuffer.usLengthMax = m_vars[i].length * DevIoGetSizeType(m_vars[i].objectType);
					sData.sElectricalValue.sBuffer.usObjectType = m_vars[i].objectType;
				}

				OthersParametersVector dataOthersParametersVector;
				PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
				{
					DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
					otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					otherParameter.pszValue = m_vars[i].name.c_str();
					dataOthersParametersVector.push_back( otherParameter );
				}
				psDataOthersParameters = &dataOthersParametersVector[0];

				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   m_vars[i].type, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   static_cast<USHORT>(dataOthersParametersVector.size()),
											   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   0);

				if(!usErreur)
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   m_vars[i].type, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   static_cast<USHORT>(dataOthersParametersVector.size()),
											   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   0);
				}
			}

			if (m_name != "NoBlock")
			{
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   static_cast<USHORT>(blocOthersParametersVector.size()),
											   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   DEVIO_NO_FLAG);
			}
		}

		return usErreur;
	}

} }

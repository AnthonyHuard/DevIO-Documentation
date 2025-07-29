#pragma warning( disable: 4786 4091 4275)

#include <windows.h>	       
 
#include <DevIO.h>
#include <DevIoKit.h>
#include <DevIOKitMemory.h>
#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"
#include "DevIOIdParameters.h"

#include <map>
#include <set>
#include <vector>
#include <string>
#include <fstream>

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

#define BLOC_NAME_HISTO		"HISTO"
#define BLOC_NAME_UI		"UI_I"
#define BLOC_ADR_HISTO		"UI_H"
#define BLOC_ADR_UI			"UI_I"
#define BLOC_NAME_ADR_INFO	"INFO"

namespace DevIO { namespace Ijinus {
	std::string UpperCase(std::string instring)
	{
		std::string::iterator it;
		for ( it = instring.begin();it!=instring.end();it++)
		{
			*it = toupper( *it );
		}
		return instring;
	}

	char *columnNamesInit[] = {
		"NAME",
		"ADDRESS",
		"NUMVOIE",
		"FORMAT",
		"IDPERIPH",
		0
	};

	class FileParser {
	public:
		struct Row {
			std::string name;
			std::string address;
			std::string numVoie;
			USHORT format;
			std::string idPeriph;
			std::string blocName;
		};

		struct Variable {
			Variable(const std::string& n, const std::string& a, std::string& v, USHORT f, std::string &i) : name(n), address(a), numVoie(v), format(f), idPeriph(i) {}

			std::string name;
			std::string address;
			std::string numVoie;
			USHORT format;
			std::string idPeriph;
		};

		class Bloc {
		public:
			Bloc() : access(0), parameters("") {}
			Bloc(const std::string& n) : name(n), parameters(""), access(0) {}

			void addVariable(const Variable& v)
			{
				variables.push_back(v);
			}
			bool operator<(const Bloc& rhs) const { return name < rhs.name; }

			std::string name;
			std::string address;
			std::string parameters;
			USHORT access;

			//**************** BLOC UI_I et UI_H **************************************************
			USHORT flushIjinusBloc(PTELYO_XML_DEVICE_REQUEST psDevice, std::string blocAdr, bool bIhdc, bool TypeImport)
			{

				ULONG ulInfoFlag;
				if (variables.size() == 0)
					return DEVIO_OK;

				_DEVIO_BLOC sBloc;

				if(blocAdr == BLOC_ADR_UI)
				{
					address = BLOC_ADR_UI;
					ulInfoFlag = DEVIO_NO_FLAG;
				}
				else if(blocAdr == BLOC_ADR_HISTO)
				{
					if(!bIhdc)
						return DEVIO_OK;

					address = BLOC_ADR_HISTO;
					ulInfoFlag = DEVIO_FLAG_HISTORICAL;
				}
				else if(blocAdr == BLOC_NAME_ADR_INFO)
				{
					address = BLOC_NAME_ADR_INFO;
					ulInfoFlag = DEVIO_NO_FLAG;
				}

				memset(&sBloc, 0, sizeof sBloc);
				
				strcpy((PSZ)sBloc.sHeaderIO.aucAddress, address.c_str());
				if (address == BLOC_NAME_ADR_INFO && TypeImport)
					sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				else
					sBloc.sHeaderIO.usIOType = DEVIO_INPUT;

				sBloc.sHeaderIO.ulPeriodicity = 0;
				strcpy((PSZ)sBloc.sHeaderIO.aucParameters, parameters.c_str());

				typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
				OthersParametersVector blocOthersParametersVector;
				PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
				{
					DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
					otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
					otherParameter.pszValue = address.c_str();
					blocOthersParametersVector.push_back( otherParameter );
				}
				psBlocOthersParameters = &blocOthersParametersVector[0];

				USHORT usErreur = DEVIO_OK;
				if (name != "")
				{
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
					for (size_t i = 0; i < variables.size(); ++i)
					{
						_DEVIO_DATA sData;

						memset(&sData, 0, sizeof sData);
						std::ostringstream oss;
						std::string adresse = variables[i].address;

						if( (variables[i].numVoie != "" && blocAdr != BLOC_NAME_ADR_INFO) )
						{
							oss << adresse << "-" << variables[i].numVoie;
							adresse = oss.str();
							oss.str("");
						}
						if(!TypeImport && blocAdr != BLOC_NAME_ADR_INFO)
						{
							oss << variables[i].idPeriph << "_" << adresse;
						}
						else
						{
							oss << adresse;
						}
						std::string DataAdr = oss.str();
						if (address == BLOC_NAME_ADR_INFO && TypeImport)
							sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
						else
							sData.sHeaderIO.usIOType = DEVIO_INPUT;

						sData.sHeaderIO.ulPeriodicity = 0;

						strcpy((PSZ)sData.sHeaderIO.aucAddress, DataAdr.c_str());
						strncpy((PSZ)sData.sHeaderIO.aucParameters, parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);

						if (variables[i].format == DEVIO_DATA_STRING || variables[i].format == DEVIO_DATA_ARRAY)
						{
							sData.sElectricalValue.sBuffer.usLength = 0;
						}

						OthersParametersVector dataOthersParametersVector;
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
						{
							DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
							otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
							if(variables[i].name == "")
								otherParameter.pszValue = DataAdr.c_str();
							else
								otherParameter.pszValue = variables[i].name.c_str();

							dataOthersParametersVector.push_back( otherParameter );
						}
						psDataOthersParameters = &dataOthersParametersVector[0];

						if( (address == BLOC_ADR_UI) || (address == BLOC_ADR_HISTO) || (address == BLOC_NAME_ADR_INFO) )
						{

							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   variables[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   static_cast<USHORT>(dataOthersParametersVector.size()),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);

							if(!usErreur)
							{
								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
														   variables[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   static_cast<USHORT>(dataOthersParametersVector.size()),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);
							}
						}
					}

					if (name != "")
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


		//****************** Bloc Historique ********************
		USHORT flushIjinusLinkHisto(PTELYO_XML_DEVICE_REQUEST psDevice, bool bIhdc, bool TypeImport)
		{
			ULONG ulInfoFlag;
			USHORT usErreur = DEVIO_OK;

			if (variables.size() == 0)
				return DEVIO_OK;

			_DEVIO_HISTORICAL_DATA	sHisto;
			_DEVIO_HISTORICAL_LINK	sHistoLink;

			memset(&sHisto,0,sizeof(sHisto));

			if( !bIhdc)
			{
				address = BLOC_ADR_UI;
				ulInfoFlag = DEVIO_NO_FLAG;
			}
			else
			{
				address = BLOC_ADR_HISTO;
				ulInfoFlag = DEVIO_FLAG_HISTORICAL;
			}
			name = BLOC_NAME_HISTO;

			strcpy((PSZ)sHisto.sHeader.aucName,name.c_str());
			strcpy((PSZ)sHisto.sHeaderIO.aucAddress,address.c_str());
			strcpy((PSZ)sHisto.sHeaderIO.aucParameters,parameters.c_str());

			typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
			OthersParametersVector blocOthersParametersVector;
			PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
			{
				DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
				otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				otherParameter.pszValue = name.c_str();
				blocOthersParametersVector.push_back( otherParameter );
			}
			psBlocOthersParameters = &blocOthersParametersVector[0];

			if (name != "")
			{

				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   static_cast<USHORT>(blocOthersParametersVector.size()),
										   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK, // status OK ou non de la découverte..
										   DEVIO_NO_FLAG);
			}
			if(!usErreur)
			{
				for (size_t i = 0; i < variables.size(); ++i)
				{
					memset(&sHistoLink,0,sizeof(sHistoLink));

					std::ostringstream oss;
					std::string adresse = variables[i].address;

					if(variables[i].numVoie != "")
					{
						oss << adresse << "-" << variables[i].numVoie;
						adresse = oss.str();
						oss.str("");
					}
					if(!TypeImport)
					{
						oss << variables[i].idPeriph << "_" << adresse;
					}
					else
					{
						oss << adresse;
					}
					std::string adrData = oss.str();
					strcpy((PSZ)sHistoLink.aucBlocAddress,address.c_str());
					strcpy((PSZ)sHistoLink.aucDataAddress,adrData.c_str());
					strcpy((PSZ)sHistoLink.aucLinkAddress,adrData.c_str());

					OthersParametersVector dataOthersParametersVector;
					PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
					{
						DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
						otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
						if(variables[i].name == "")
								otherParameter.pszValue = adrData.c_str();
							else
								otherParameter.pszValue = variables[i].name.c_str();
						dataOthersParametersVector.push_back( otherParameter );
					}
					psDataOthersParameters = &dataOthersParametersVector[0];

					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   static_cast<USHORT>(dataOthersParametersVector.size()),
													psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
												   DEVIO_OK, // status OK ou non de la découverte..
												   ulInfoFlag);

					if(!usErreur)
					{
						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   static_cast<USHORT>(dataOthersParametersVector.size()),
												   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
												   DEVIO_OK, // status OK ou non de la découverte..
												   ulInfoFlag);
					}
				}

				if (name != "")
				{
				
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   static_cast<USHORT>(blocOthersParametersVector.size()),
											   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   DEVIO_NO_FLAG);
				}
			
			}

			return usErreur;
		}

		//**************************************************************
		USHORT export2(PTELYO_XML_DEVICE_REQUEST psDevice, bool bIhdc, bool typeImport)			//**
		{																						//**
			if(!flushIjinusBloc(psDevice, BLOC_ADR_UI, bIhdc, typeImport))						//**
			{																					//**
				if(!flushIjinusBloc(psDevice, BLOC_ADR_HISTO, bIhdc, typeImport))				//**
				{																//**
																				//**
					if( !flushIjinusLinkHisto(psDevice, bIhdc, typeImport))						//**
						return DEVIO_OK;										//**
				}																//**
			}																	//**
			return DEVIO_NO_OK;													//**				
		}																		//**
		//**************************************************************
		private:
			std::vector<Variable> variables;
		};

		typedef std::vector<std::string> StringVector;
		typedef std::list<Row> RowList;
		typedef std::map<std::string, Bloc> BlocMap;

		FileParser(char *columns[])
		{
			m_importTypeFTP = false;
			m_nbColumns = 0;
			for (char** p = &columns[0]; *p != 0; ++p)
			{
				m_columns.insert(*p);
				++ m_nbColumns;
			}
		}

		bool setHeader(const std::string& header)
		{
			std::map<size_t, std::string> headerPositions;
			ColumnSet tmpColumns = m_columns;
			size_t searchStart = 0;
			std::string check = UpperCase(header);
			while (!tmpColumns.empty())
			{
				ColumnSet::iterator candidate = m_columns.end();
				size_t minPosition = header.size() + 1;
				for (ColumnSet::iterator ii = tmpColumns.begin(); ii != tmpColumns.end(); ++ii)
				{
					std::string col = *ii;
					size_t p = check.find(UpperCase(*ii), searchStart);
					if (p == std::string::npos)
						return false;

					if (p < minPosition || (p == minPosition && ii->size() > candidate->size()))
					{
						minPosition = p;
						candidate = ii;
					}
				}

				searchStart = minPosition + candidate->size() + 1;
				headerPositions[minPosition] = *candidate;
				tmpColumns.erase(candidate);
			}

			if (headerPositions.empty())
				return false;

			std::map<size_t, std::string>::iterator ii = headerPositions.begin();
			if (ii->first != 0)
				return false;

			bool hasCandidate = false;
			std::string candidateSeparator, checkHeader;
			std::map<size_t, std::string>::iterator ii2 = ii;
			m_columnsOrdering.clear();
			m_columnsOrdering.push_back(ii->second);
			checkHeader = ii->second;
			++ii;
			for ( ; ii != headerPositions.end(); ++ii )
			{
				size_t p = ii2->first,
						l = ii2->second.size();

				if (!hasCandidate)
				{
					hasCandidate = true;
					candidateSeparator = header.substr(p+l, ii->first - (p+l));
					if (candidateSeparator.size() == 0)
						return false;
				}
				else
				{
					if (candidateSeparator != header.substr(p+l, ii->first - (p+l)))
						return false;
				}

				m_columnsOrdering.push_back(ii->second);
				checkHeader += candidateSeparator;
				checkHeader += ii->second;

				ii2 = ii;
			}

			if (!hasCandidate)
				return false;

			if (UpperCase(header) != UpperCase(checkHeader))
				return false;

			if (m_columnsOrdering.size() != m_nbColumns)
				return false;

			m_separator = candidateSeparator;

			return true;
		}

		bool parseRow(StringVector& output, const std::string &row)
		{
			output.clear();
			tokenize(output, row, m_separator);
			return output.size() == m_nbColumns;
		}

		bool addRow(const std::string &line)
		{
			StringVector rowData;
			if (!parseRow(rowData, line))
				return false;

			Row row;
			for (size_t i = 0; i < m_nbColumns; ++i)
			{
				std::string colName = columnName(i);

				if (UpperCase(colName) == "NAME")
				{
					row.name = rowData[i];
				}
				else if (UpperCase(colName) == "ADDRESS")
				{
					row.address = rowData[i];
				}
				else if (UpperCase(colName) == "NUMVOIE")
				{
					row.numVoie = rowData[i];

					if(row.numVoie.length() == 0)
						row.numVoie = "";
				}
				else if (UpperCase(colName) == "FORMAT")
				{
					row.format = formatFromName(rowData[i], true);
				}
				else if (UpperCase(colName) == "IDPERIPH")
				{
					row.idPeriph = rowData[i];

					if(row.idPeriph.length() == 0)
						row.idPeriph = "0";	
				}
				else
					return false;
			}

			row.blocName = BLOC_NAME_UI;

			BlocMap::iterator ii = m_blocs.find(row.blocName);

			if(ii == m_blocs.end())
			{
				m_blocs[row.blocName] = Bloc(row.blocName);
			}
			if(row.address != "")
			{
				m_blocs[row.blocName].addVariable(Variable(row.name, row.address, row.numVoie, row.format, row.idPeriph));
			}
			return true;
		}

		std::string columnName(size_t p)
		{
			if (p >= m_columnsOrdering.size())
				return "";
			return m_columnsOrdering[p];
		}

		BlocMap::iterator blocBegin() { return m_blocs.begin(); }
		BlocMap::iterator blocEnd() { return m_blocs.end(); }
		BlocMap getBloc() const {return m_blocs;}
		void setBloc(std::string blocName, Bloc bloc, std::string &varName, std::string &varAdress, std::string &varNumVoie, USHORT varFormat, std::string &varId) 
		{
			BlocMap::iterator ii = m_blocs.find(blocName);

			if(ii == m_blocs.end())
			{
				m_blocs[blocName] = bloc;
			}
			m_blocs[blocName].addVariable(Variable(varName, varAdress,varNumVoie, varFormat,varId));
		}
		bool getTypeImport() const {return m_importTypeFTP;}
		void setTypeImport(bool type) {m_importTypeFTP = type;}

	private:
		struct Column {
			std::string name;
			int position;

			Column(const char *n, int p) : name(n), position(p) {}
			bool operator<(const Column& rhs) const { return position < rhs.position; }
		};

		typedef std::set<std::string> ColumnSet;

		void tokenize(StringVector& output, const std::string& input, const std::string &separator)
		{
			size_t pos = input.find(separator);
			if (pos == std::string::npos)
			{
				output.push_back(input);
				return;
			}
			output.push_back(input.substr(0, pos));
			tokenize(output, input.substr(pos + separator.size()), separator);
		}

		USHORT formatFromName(const std::string& name, bool array)
		{
			if (UpperCase(name) == "BOOL") return DEVIO_DATA_BOOL;
			if (UpperCase(name) == "BYTE") return DEVIO_DATA_BYTE;
			if (UpperCase(name) == "USHORT") return DEVIO_DATA_USHORT;
			if (UpperCase(name) == "SHORT") return DEVIO_DATA_SHORT;
			if (UpperCase(name) == "ULONG") return DEVIO_DATA_ULONG;
			if (UpperCase(name) == "LONG") return DEVIO_DATA_LONG;
			if (UpperCase(name) == "FLOAT") return DEVIO_DATA_FLOAT;
			if (UpperCase(name) == "DOUBLE") return DEVIO_DATA_DOUBLE;
			if (UpperCase(name) == "STRING" && array) return DEVIO_DATA_STRING;
			if (UpperCase(name) == "ARRAY" && array) return DEVIO_DATA_ARRAY;
			return 0;
		}

		size_t m_nbColumns;
		bool m_importTypeFTP;
		std::string m_separator;
		ColumnSet m_columns;
		StringVector m_columnsOrdering;
		BlocMap m_blocs;
	};

} }


USHORT StartIjinusEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
	

	_DEVIO_PASSPORT sEquipmentPassport;
	USHORT usErreur = DEVIO_OK;
	std::ifstream importFile( achImportPathFile );

	DevIO::Ijinus::FileParser fileParser(DevIO::Ijinus::columnNamesInit);

	if( strstr( (PSZ)sDevioEquipment.aucParameters, "-GPRS") )
		fileParser.setTypeImport(TRUE);
	else
		fileParser.setTypeImport(FALSE);

	bool gotHeader = false;
	while (importFile.good() && usErreur == DEVIO_OK)
	{
		std::string line;
		std::getline(importFile, line);
		if (!importFile.good())
			break;

		if (!gotHeader)
		{
			if (!fileParser.setHeader(line))
				usErreur = DEVIO_BAD_PARAMETERS;

			gotHeader = true;
			continue;
		}

		if (!fileParser.addRow(line))
			usErreur = DEVIO_BAD_OBJECT;

	}

	DevIO::Ijinus::FileParser::Row row;
	if ( !fileParser.getTypeImport())
	{
		for (int i = 0; i < 3; ++i)
		{
			switch(i)
			{
			case 0:
				row.name = "NumSMS";
				row.address = "N_SMS";
				row.format =DEVIO_DATA_USHORT;
				break;
			case 1:
				row.name = "Constructor";
				row.address = "CONST";
				row.format =DEVIO_DATA_USHORT;
				break;
			case 2:
				row.name = "Version";
				row.address = "VERS";
				row.format =DEVIO_DATA_USHORT;
				break;
			default:
				break;
			}
			row.idPeriph ="";
			row.blocName = BLOC_NAME_ADR_INFO;
			fileParser.setBloc(row.blocName, DevIO::Ijinus::FileParser::Bloc(row.blocName), row.name, row.address, row.numVoie, row.format, row.idPeriph);
		}
	}
	else
	{
		row.name = "NumFILE";
		row.address = "N_FILE";
		row.format =DEVIO_DATA_USHORT;
		row.idPeriph ="";
		row.blocName = BLOC_NAME_ADR_INFO;
		fileParser.setBloc(row.blocName, DevIO::Ijinus::FileParser::Bloc(row.blocName), row.name, row.address, row.numVoie, row.format, row.idPeriph);
	}

	if (!gotHeader)
		usErreur = DEVIO_ERROR_OPEN;

	if( !usErreur)
		usErreur = DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;
	else
		DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   0, // pas de paramètres
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur, // status OK ou non de la découverte..
						   DEVIO_NO_FLAG);

	BOOL bIhdc = FALSE;
	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
			bIhdc = TRUE;

	for (DevIO::Ijinus::FileParser::BlocMap::iterator ii = fileParser.blocBegin(); usErreur == DEVIO_OK && ii != fileParser.blocEnd(); ++ii)
	{
		if(ii->first == BLOC_NAME_ADR_INFO)
		{
			usErreur = ii->second.flushIjinusBloc(psDevice, BLOC_NAME_ADR_INFO, bIhdc, static_cast<bool>(fileParser.getTypeImport()));
		}
		else
		{
			usErreur = ii->second.export2(psDevice, bIhdc, static_cast<bool>(fileParser.getTypeImport()));
		}
			
	}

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

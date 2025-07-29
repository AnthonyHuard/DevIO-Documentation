#pragma warning( disable: 4786 )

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
#include <algorithm>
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

static bool isFocas;
static bool isS7;
static bool bUseDesc; // utilisé la description de la donnée

#define S7_MAX_BYTES_PDU	240	
namespace DevIO { namespace Kepware {

	char *columnNamesInit[] = 
	{
		"Tag Name",
		"Address",
		"Data Type",
		"Respect Data Type",
		"Client Access",
		"Scan Rate",
		"Scaling",
		"Raw Low",
		"Raw High",
		"Scaled Low",
		"Scaled High",
		"Scaled Data Type",
		"Clamp Low",
		"Clamp High",
		"Eng Units",
		"Description",
		"Negate Value",
		0
	};
	class FileParser 
	{
		public:
			struct Row 
			{
				std::string blocAddress;
				std::string name;
				std::string address;
				USHORT access;
				USHORT format;
				USHORT element;
				USHORT size;
				std::string description;
				ULONG periodicity;
				std::string parameters;
				
			};

			struct Variable 
			{
				Variable(const std::string& n, const std::string& a, USHORT rw, USHORT f, USHORT e, USHORT s, const std::string& d, ULONG p=0, const std::string& param ="")
					: name(n), address(a), access(rw), format(f), element(e), size(s), description(d), periodicity(p), parameters(param){}

				std::string name;
				std::string address;
				USHORT access;
				USHORT format;
				USHORT element;
				USHORT size;
				std::string description;
				ULONG periodicity;
				std::string parameters;
				
				
			};

			class Bloc 
			{
				public:
					Bloc() : access(0) {}
					Bloc(const std::string& n) : name(n), access(0) {}
					Bloc(const std::string& n, const std::string& a, USHORT rw, ULONG p) : name(n), address(a), access(rw), periodicity(p){}

					void addVariable(const Variable& v)
					{
						variables.push_back(v);
					}

					bool operator<(const Bloc& rhs) const { return name < rhs.name; }

					std::string name;
					std::string address;
					USHORT access;
					ULONG periodicity;

					USHORT KepwareImportBloc(PTELYO_XML_DEVICE_REQUEST psDevice)
					{         
						_DEVIO_BLOC sBloc;
						ULONG ulInfoFlag = DEVIO_NO_FLAG;

						if (variables.size() == 0)
							return DEVIO_OK;

						memset(&sBloc, 0, sizeof sBloc);
						strcpy((PSZ)sBloc.sHeaderIO.aucAddress, address.c_str());
						strcpy((PSZ)sBloc.sHeader.aucName,name.c_str() );
					
						sBloc.sHeaderIO.usIOType = access;
						sBloc.sHeaderIO.ulPeriodicity = periodicity;
					
						strcpy((PSZ)sBloc.sHeaderIO.aucParameters,std::string(DevIO::kit::FormatedString("%s")
								% (sBloc.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ? "-SINGLEWRITE" : "")).c_str());
						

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

						USHORT usErreur = DEVIO_OK;
						if (name != "")
						{
							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   blocOthersParametersVector.size(),
														   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   DEVIO_NO_FLAG);
						}
						if(!usErreur)
						{
							for (int i = 0; i < variables.size(); ++i)
							{		
								_DEVIO_DATA sData;

								memset(&sData, 0, sizeof sData);
								sData.sHeaderIO.usIOType = variables[i].access;
								sData.sHeaderIO.ulPeriodicity = name != "" ? 0 : periodicity;

								strcpy((PSZ)sData.sHeaderIO.aucAddress, variables[i].address.c_str());
								strncpy( (PSZ) sData.sHeader.aucName,variables[i].name.c_str() ,DEVIO_LEN_OBJECT_NAME );
								strncpy((PSZ)sData.sHeaderIO.aucParameters, variables[i].parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);

								if (variables[i].format == DEVIO_DATA_STRING || variables[i].format == DEVIO_DATA_ARRAY)
								{
									sData.sElectricalValue.sBuffer.usLength = 0;
									sData.sElectricalValue.sBuffer.usLengthMax = variables[i].size * DevIoGetSizeType(variables[i].element);
									sData.sElectricalValue.sBuffer.usObjectType = variables[i].element;
								}

								OthersParametersVector dataOthersParametersVector;
								PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
								{
									DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
									otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
									if((variables[i].description!="") && bUseDesc)
										otherParameter.pszValue = variables[i].description.c_str();
									else
										otherParameter.pszValue = variables[i].name.c_str();

									dataOthersParametersVector.push_back( otherParameter );
								}
								psDataOthersParameters = &dataOthersParametersVector[0];

								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
															   psDevice->achInterfaceEquipment,
															   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
															   variables[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															   &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															   dataOthersParametersVector.size(),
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
															   dataOthersParametersVector.size(),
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
															   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															   blocOthersParametersVector.size(),
															   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
															   DEVIO_OK, // status OK ou non de la découverte..
															   DEVIO_NO_FLAG);
							}
						}
						return usErreur;
					}
		
				private:
					std::vector<Variable> variables;

			};


			struct Data
			{
				std::string address;
				std::string blocAddress;
				USHORT format;
				USHORT element;
				std::string name;
				USHORT access;
				USHORT size;
				std::string description;
				ULONG periodicity;
				std::string byte;
				std::string parameters;
			};
		
			typedef std::vector<std::string> StringVector;
			typedef std::list<Row> RowList;
			typedef std::map<std::string, Bloc> BlocMap;
			typedef std::list<Data> DataList;
			typedef std::map<int, DataList> AreaDataMap;
			typedef std::map<std::string, AreaDataMap> DataMap;
			

			FileParser(char *columns[])
				: m_utf8(true)
			{
				m_nbColumns = 0;
				for (char** p = &columns[0]; *p != 0; ++p)
				{
					m_columns.insert(*p);
					++ m_nbColumns;
				}
			}

			bool setHeader(std::string header)
			{
				std::map<size_t, std::string> headerPositions;
				ColumnSet tmpColumns = m_columns;
				size_t searchStart = 0;

				// UTF-8 BOM
				if (header.find("\xEF\xBB\xBF") == 0)
				{
					m_utf8 = true;
					header.erase(0, 3);
				}

				while (!tmpColumns.empty())
				{
					ColumnSet::iterator candidate = m_columns.end();
					size_t minPosition = header.size() + 1;
					for (ColumnSet::iterator ii = tmpColumns.begin(); ii != tmpColumns.end(); ++ii)
					{
						std::string col = *ii;
						size_t p = header.find(*ii, searchStart);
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

				if (header != checkHeader)
					return false;

				if (m_columnsOrdering.size() != m_nbColumns)
					return false;

				m_separator = candidateSeparator;

				return true;
			}

			bool parseRow(StringVector& output, const std::string &row)
			{
				output.clear();
				std::string s_row = row;
				decodeLine(s_row,output,m_separator);	
				return output.size() == m_nbColumns;
			}

			void decodeFocasDataName(std::string& name,std::string& blocAddress)
			{
				size_t pos = name.find_last_of('.');
				if (pos!= std::string::npos)
				{
					blocAddress = name.substr(0,pos);
					name = name.substr(pos + 1);				
				}
			}

			void decodeS7DataName(std::string& name)
			{
				size_t pos = name.find_last_of('.');
				if (pos!= std::string::npos)
					name = name.substr(pos + 1);				
			}

			void s7blocMap(USHORT usMaxBytePdu)
			{
				if (((usMaxBytePdu / 120) * 120) == usMaxBytePdu)
					usMaxBytePdu -= 18; // Tenir compte de l'entete si nombre rond pour le pdu

				for (DataMap::iterator it = m_dataMap.begin(); it != m_dataMap.end(); it++)
				{
					USHORT usFirstOctet, usLastOctet;
#ifdef _OLD
					AreaDataMap mapString;
#endif

					for (AreaDataMap::iterator it1 = it->second.begin(); it1 != it->second.end(); it1++)
					{
#ifdef _OLD
						for (AreaDataMap::iterator it21 = mapString.begin(); it21 != mapString.end(); it21++)
						{
							// initialiser la valeur du premier et dernier bit,
							if(it21 == it->second.begin())
							{
								usFirstOctet = it21->first;
								usLastOctet	= usFirstOctet;
							}

							for(DataList::iterator it3 = it21->second.begin(); it3 != it21->second.end(); it3++)
							{

								USHORT size = it1->first - it21->first;
								USHORT byteNumber = getSizeStringInByte(it3->parameters, size);
								// reinitialiser la valeur du premier et dernier bit,
								if((it21->first >= usFirstOctet ) && (it21->first - usFirstOctet + byteNumber > usMaxBytePdu))
								{
									usFirstOctet = it21->first;
									usLastOctet	 = usFirstOctet;
								}
								
								std::stringstream sAddress;		
								if (it3->parameters.empty())
									sAddress << "[" << (it21->first - usFirstOctet + 2) << "]";
								else
									sAddress << "[" << (it21->first - usFirstOctet) << "]";

								it3->address = sAddress.str();

								usLastOctet += byteNumber;

								std::stringstream ss;
								ss << usFirstOctet;
								it3->blocAddress = it->first + "/" + ss.str();

								blocMap(it3->address,it3->blocAddress,it3->format,it3->element,it3->name,it3->access,size,it3->description,it3->periodicity,it3->parameters);
							}
						}

						mapString.clear();
#endif
						// initialiser la valeur du premier et dernier bit,
						if (it1 == it->second.begin())
						{
							usFirstOctet= it1->first;
							usLastOctet	= usFirstOctet;
						}

						for (DataList::iterator it22 = it1->second.begin(); it22 != it1->second.end(); it22++)
						{
#ifndef _OLD
							if (it22->format == DEVIO_DATA_STRING && it22->size == 0)
							{
								AreaDataMap::iterator ii = it1;
								++ii; // quel est le prochain ?
								if (ii != it->second.end())
								{
									it22->size = ii->first - it1->first;
									if (it22->parameters.empty())
										it22->size -= 2;
								}
								else
								{
									it22->size = 10; // au hasard, dernière chaine de l'area
								}
							}
#endif
							if (it22->format == DEVIO_DATA_STRING && it22->size != 0)
							{
								USHORT byteNumber = getSizeStringInByte(it22->parameters,it22->size);
								// reinitialiser la valeur du premier et dernier bit,
								if((it1->first >= usFirstOctet ) && (it1->first - usFirstOctet + byteNumber > usMaxBytePdu))
								{
									usFirstOctet = it1->first;
									usLastOctet	 = usFirstOctet;
								}
								
								std::stringstream sAddress;		
								if(it22->parameters.empty())
									sAddress <<  it1->first - usFirstOctet + 2;
								else
									sAddress <<  it1->first - usFirstOctet;

								it22->address = "[" + sAddress.str()+ "]";

								usLastOctet += byteNumber;
							}
							else if (it22->format == DEVIO_DATA_STRING && it22->size == 0)
							{
#ifdef _OLD
								//sauvegarder la donnée
								AreaDataMap::iterator it3 = mapString.find(it1->first); 
								if (it3 != mapString.end())
								{
									it3->second.push_back(*it22);
								}
								else
								{
									DataList dataList;
									dataList.push_back(*it22);

									mapString.insert(std::make_pair(it1->first, it1->second));
									dataList.clear();
								}
#endif

								continue;
							}
							else if(it22->format == DEVIO_DATA_BOOL && usLastOctet >= 1 && (usLastOctet - 1 == it1->first))
							{
								std::stringstream sAddress;
								sAddress << it1->first - usFirstOctet;
								it22->address = "[" + sAddress.str() + "/" + it22->byte + "]";
							}
							else
							{
								USHORT byteNumber = 0;
								if(it22->format == DEVIO_DATA_ARRAY)
									byteNumber = it22->size * DevIoGetSizeType(it22->element);
								else
									byteNumber = DevIoGetSizeType(it22->format);
								// reinitialiser la valeur du premier et dernier bit,
								if((it1->first >= usFirstOctet ) && (it1->first - usFirstOctet + byteNumber > usMaxBytePdu))
								{
									usFirstOctet= it1->first;
									usLastOctet	= usFirstOctet;
								}
	
								std::stringstream sAddress;
								sAddress << it1->first - usFirstOctet;
								it22->address = "[" + sAddress.str() + (it22->byte!="" && it22->format == DEVIO_DATA_BOOL ? "/" + it22->byte : std::string()) + "]";
								usLastOctet += byteNumber;
							}

							
							std::stringstream ss;
							ss << usFirstOctet;
							it22->blocAddress = it->first + "/" + ss.str();

							blocMap(it22->address,it22->blocAddress,it22->format,it22->element,it22->name,it22->access,it22->size,it22->description,it22->periodicity,it22->parameters);
						}
					}
				}
			}

			void decodeDataAddressS7(std::string& address, USHORT format, USHORT element, const std::string& name, 
									USHORT access, USHORT size, const std::string& description, ULONG periodicity)
			{
				boost::cmatch mResult;
				boost::regex addressFilter("(DB[0-9]+)\\D+([0-9]+)[.,;:-_]?([0-7])?");
				boost::regex addressFilterArray("^(DB[0-9]+|[AEM])\\D+([0-9]+)\\[([0-9]+)\\]");
				boost::regex addressFilterTIME("^(DB[0-9]+|[AEM])[.,;:-_](DT|TOD|DATE|TIME|S5TIME)([0-9]+)");
				boost::regex addressFilterSTRING("^(DB[0-9]+|[AEM])[.,;:-_]STRING([0-9]+)[.,;:-_]([0-9]+)");
				boost::regex addressFilterAEM("(^[AEM])\\D*([0-9]+)[.,;:-_]?([0-7])?");
				boost::regex addressFilterCtTm("(Z|T)[.,;:-_]?([0-9]+)");
			    
				Data dataStruct;
				dataStruct.format = format;
				if(dataStruct.format == DEVIO_DATA_STRING)
				{
					dataStruct.element = DEVIO_DATA_USHORT;
					dataStruct.size = 0;
				}
				else
					dataStruct.element = element;
				dataStruct.name = name;
				dataStruct.access = access;
				dataStruct.description = description;
				dataStruct.periodicity = periodicity;

				std::string area;
				int dataNum;
				bool bCreateMap = false;

				if (boost::regex_search(address.c_str(), mResult, addressFilterTIME))
				{
					if (_stricmp (mResult[2].str().c_str(),"TOD") == 0) //size >=12 
					{	
						dataStruct.size = 12;
						dataStruct.parameters = "-TOD";
					}
					else if (_stricmp (mResult[2].str().c_str(),"DATE") == 0) //size >=10 
					{
						dataStruct.size = 10;
						dataStruct.parameters = "-DATE";
					}
					else if (_stricmp (mResult[2].str().c_str(),"TIME") == 0) //size >=17 
					{
						dataStruct.size = 17;
						dataStruct.parameters = "-TIME";
					}
					else if (_stricmp (mResult[2].str().c_str(),"S5TIME") == 0) //size >=14 
					{
						dataStruct.size = 14;
						dataStruct.parameters = "-S5TIME";
					}
					else if (_stricmp (mResult[2].str().c_str(),"DT") == 0) //size >=25 
					{
						dataStruct.size = 25;
						dataStruct.parameters = "-DT";
					}

					dataNum = atoi (mResult[3].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
				else if (boost::regex_search(address.c_str(), mResult, addressFilterSTRING))
				{
					dataStruct.size = atoi (mResult[3].str().c_str());
					dataNum = atoi (mResult[2].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
				else if (boost::regex_search(address.c_str(), mResult, addressFilterArray))
				{	
					dataStruct.size = atoi (mResult[3].str().c_str());
					dataNum = atoi (mResult[2].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
				else if (boost::regex_search(address.c_str(), mResult, addressFilterAEM))
				{	
					if(dataStruct.format == DEVIO_DATA_BOOL)
						dataStruct.byte = mResult[3].str();

					dataNum = atoi (mResult[2].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
				else if (boost::regex_search(address.c_str(), mResult, addressFilter))
				{	
					if(dataStruct.format == DEVIO_DATA_BOOL)
						dataStruct.byte = mResult[3].str();
				
					dataNum = atoi (mResult[2].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
				else if (boost::regex_search(address.c_str(), mResult, addressFilterCtTm))
				{
					if (_stricmp(mResult[2].str().c_str(),"T") == 0 && dataStruct.format == DEVIO_DATA_STRING) //size >=14 
					{
						dataStruct.size = 14;
						dataStruct.parameters = "-S5TIME";
					}

					dataNum = atoi (mResult[2].str().c_str());
					area = mResult[1].str();
					bCreateMap = true;
				}
	
				if (bCreateMap)
					m_dataMap[area][dataNum].push_back(dataStruct);
			}

			void decodeDataAddressFocas(std::string& address, std::string& blocAddress)
			{
				boost::cmatch mResult;
				boost::regex addressFilter("(?i)(STATINFO|PRG)\\_(.*)");
				boost::regex addressFilterTOFS("(?i)(TOFS)\\:([0-9]+)\\:([0-9]+)");
				boost::regex addressFilterZOFS("(?i)(ZOFS)\\:([0-9]+)\\:?([0-9]+)?");
				if (boost::regex_search(address.c_str(), mResult, addressFilter))
				{
					blocAddress = mResult[1].str();
					address = mResult[2].str();
					std::transform(blocAddress.begin(), blocAddress.end(), blocAddress.begin(), ::toupper );
					std::transform(address.begin(), address.end(), address.begin(), ::toupper );
				}
				else if(boost::regex_search(address.c_str(), mResult, addressFilterTOFS) ||
					boost::regex_search(address.c_str(), mResult, addressFilterZOFS))
				{
					std::string prefix = mResult[1].str();
					std::transform(address.begin(), address.end(), address.begin(), ::toupper );
					address = prefix + mResult[2].str() + (mResult[3].str()!="" ? "/" + mResult[3].str() : std::string());
				}
			}

			void blocMap(const std::string& address,const std::string& blocAddress,USHORT format, USHORT element,										
				const std::string& name, USHORT access,USHORT size,const std::string& description, ULONG periodicity, const std::string& parameters="")
			{
				BlocMap::iterator ii = m_blocs.find(blocAddress);
				if (ii != m_blocs.end() && (access == DEVIO_INPUT_OUTPUT) && (ii->second.access != DEVIO_INPUT_OUTPUT))
					ii->second.access = DEVIO_INPUT_OUTPUT;
				if(ii == blocEnd())
					m_blocs[blocAddress] = Bloc(blocAddress, blocAddress,access, periodicity);
 
				m_blocs[blocAddress].addVariable(Variable(name, address, access, format, element, size, description, periodicity, parameters));
			}

			bool addRow(const std::string &line)
			{
				StringVector rowData;
				if (!parseRow(rowData, line))
					return false;

				Row row;
				for (int i = 0; i < m_nbColumns; ++i)
				{
					std::string colName = columnName(i);
					if (colName == "Tag Name")
						row.name = rowData[i];
					else if (colName == "Address")
						row.address = rowData[i];
					else if (colName == "Data Type")
					{
						if(isS7)
							arrayElementFromName(rowData[i], row.format, row.element);
						else
							row.format = formatFromName(rowData[i], true);
					}
					else if (colName == "Client Access")
						row.access = rowData[i] == "R/W" ? DEVIO_INPUT_OUTPUT : rowData[i] == "RO" ? DEVIO_INPUT : DEVIO_OUTPUT;
					else if (colName == "Description")
						row.description = rowData[i];
					else if (colName == "Scan Rate")
						row.periodicity = atol(rowData[i].c_str());
				}
				
				if (isFocas)
				{
					decodeFocasDataName(row.name, row.blocAddress);
					decodeDataAddressFocas(row.address, row.blocAddress);

					blocMap(row.address, row.blocAddress, row.format, row.element, row.name, row.access, row.size, row.description, row.periodicity);
				}
				else if (isS7)
				{
					decodeS7DataName(row.name);
					decodeDataAddressS7(row.address, row.format, row.element, row.name, row.access, row.size, row.description, row.periodicity);
				}

				return true;
			}

			StringVector enumerateBlocs() const
			{
				StringVector ret;
				for (BlocMap::const_iterator ii = m_blocs.begin(); ii != m_blocs.end(); ++ii)
				{
					ret.push_back(ii->first);
				}
				return ret;
			}

			std::string columnName(size_t p)
			{
				if (p >= m_columnsOrdering.size())
					return "";
				return m_columnsOrdering[p];
			}

			BlocMap::iterator blocBegin() { return m_blocs.begin(); }
			BlocMap::iterator blocEnd() { return m_blocs.end(); }

	private:
			struct Column 
			{
				std::string name;
				int position;

				Column(const char *n, int p) : name(n), position(p) {}
				bool operator<(const Column& rhs) const { return position < rhs.position; }
			};

			typedef std::set<std::string> ColumnSet;

			void decodeLine(std::string& input, StringVector& output, const std::string& separator)
			{
				// if row start with ('"'), find next ('",') else find next separator(',')
				size_t pos = 0;
				std::ostringstream oss;
				oss << "\"" << separator;
				while(input.length())
				{
					pos = input.find('"');
					if (!pos)
					{
						input.erase(0,pos + 1); // erase '"'
						pos = input.find(oss.str());
						if(pos!= std::string::npos)
						{
							output.push_back(input.substr(0,pos)); // push value without (",)
							input.erase(0,pos + 2);
 
							if(!input.length())
								output.push_back("");
						}
					}
					else
					{
						pos = input.find(separator);
						if (pos!= std::string::npos)
						{
							output.push_back(input.substr(0,pos));
							input.erase(0,pos+1);

							if(!input.length())
								output.push_back("");
						}
						else
							output.push_back(input);
					}
				}
			}

			USHORT getSizeStringInByte(const std::string& parameters, USHORT size)
			{
				if(strstr(parameters.c_str(),"-DT"))
					return 8;
				else if(strstr(parameters.c_str(),"-S5TIME") || strstr(parameters.c_str(),"-DATE"))
					return (sizeof(USHORT));
				else if(strstr(parameters.c_str(),"-TIME") || strstr(parameters.c_str(),"-TOD"))
					return (sizeof(ULONG));
				else
					return size + 2;

				return 0;
			}

			// find format and element
			void arrayElementFromName(std::string& name, USHORT& format, USHORT& element)
			{
				// convert complete String to lower case
				std::transform(name.begin(), name.end(), name.begin(), ::tolower);
				size_t found = name.find("array");
				if (found!=std::string::npos)
				{
					format = DEVIO_DATA_ARRAY;
					name = name.substr(0,found);
					name.erase(name.find_last_not_of(" ") +1);
					element = formatFromName(name, true);
				}
				else
					format = formatFromName(name, true);
			 }

			USHORT formatFromName(const std::string& name, bool array)
			{
				if (_stricmp (name.c_str(),"boolean") == 0) return DEVIO_DATA_BOOL;
				if (_stricmp (name.c_str(),"byte") == 0) return DEVIO_DATA_BYTE;
				if (_stricmp (name.c_str(),"ushort") == 0) return DEVIO_DATA_USHORT;
				if (_stricmp (name.c_str(),"short") == 0) return DEVIO_DATA_SHORT;
				if (_stricmp (name.c_str(),"uint") == 0)  return DEVIO_DATA_UINT;
				if (_stricmp (name.c_str(),"float") == 0) return DEVIO_DATA_FLOAT;
				if (_stricmp (name.c_str(),"double") == 0) return DEVIO_DATA_DOUBLE;

				if(isS7)
				{
					if (_stricmp (name.c_str(),"int") == 0) return DEVIO_DATA_SHORT;
					if (_stricmp (name.c_str(),"word") == 0) return DEVIO_DATA_USHORT;
					if ((_stricmp (name.c_str(),"dint") == 0)||
						(_stricmp (name.c_str(),"long") == 0)) return DEVIO_DATA_INT;
					if ((_stricmp (name.c_str(),"ulong") == 0) ||
						(_stricmp (name.c_str(),"dword") == 0)) return DEVIO_DATA_UINT;
					if (_stricmp (name.c_str(),"real") == 0) return DEVIO_DATA_FLOAT;
					if ((_stricmp (name.c_str(),"string") == 0) && array) return DEVIO_DATA_STRING;
					if ((_stricmp (name.c_str(),"date") == 0) && array) return DEVIO_DATA_STRING;
				}
				else if(isFocas)
				{
					if (_stricmp (name.c_str(),"int") == 0) return DEVIO_DATA_INT;
					if (_stricmp (name.c_str(),"ulong") == 0) return DEVIO_DATA_ULONG;
					if (_stricmp (name.c_str(),"long") == 0) return DEVIO_DATA_LONG;
				}
					
				return 0;
			}
		
			bool m_utf8;
			size_t m_nbColumns;
			std::string m_separator;
			ColumnSet m_columns;
			StringVector m_columnsOrdering;
			BlocMap m_blocs;
			DataMap m_dataMap;

	};
} }

USHORT StartKepwareEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
	USHORT usErreur = DEVIO_OK;
	isFocas = false;
	isS7 = false;
	_DEVIO_PASSPORT sEquipmentPassport;

	std::ifstream importFile( achImportPathFile );
	if ( strcmp( psDevice->achImportTool, IMPORT_TOOL_KEP_FOCAS) == 0 )
		isFocas = true;
	else if ( strcmp( psDevice->achImportTool, IMPORT_TOOL_KEP_S7) == 0 )
		isS7 = true;
	
	
	DevIO::Kepware::FileParser fileParser(DevIO::Kepware::columnNamesInit);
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
			{
				DevIOLogMsg("StartKepwareEquipmentImport","Error in reading header : %s", line.c_str());
				usErreur = DEVIO_BAD_PARAMETERS;
			}

			gotHeader = true;
			continue;
		}

		if (!fileParser.addRow(line))
		{
			DevIOLogMsg("StartKepwareEquipmentImport","Error in reading file line : %s", line.c_str());
			usErreur = DEVIO_BAD_OBJECT;
		}
	}

	
	if (!gotHeader)
	{
		DevIOLogMsg("StartKepwareEquipmentImport","Unable to open %s",achImportPathFile);
		usErreur = DEVIO_ERROR_OPEN;
	}

	// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
	if( !usErreur)
		usErreur = DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;
	else
		DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;

	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-DESC") )
		bUseDesc = TRUE;
	else
		bUseDesc = FALSE;

	if(isS7 && !usErreur)
	{
		USHORT maxPdu = S7_MAX_BYTES_PDU;
		char* p;
		if( ( p = strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-PDU") ) != 0 )
			maxPdu = atoi(p + 5);

		fileParser.s7blocMap(maxPdu);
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


	for (DevIO::Kepware::FileParser::BlocMap::iterator ii = fileParser.blocBegin(); usErreur == DEVIO_OK && ii != fileParser.blocEnd(); ++ii)
	{
			usErreur = ii->second.KepwareImportBloc(psDevice);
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

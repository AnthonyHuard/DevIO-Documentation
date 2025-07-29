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

static bool isHistorical; // Présence de la colonne historique
static bool isHistoPeriod; // Présence de la colonne HistoPeriod
static bool isHistoDP;
static bool isAllWrite;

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

#define BLOC_ADR_HISTO		"BLOC_HISTO"
#define BLOC_NAME_ADR_HISTO	"Histo"

namespace DevIO { namespace Focas {

	char *columnNamesInit[] = 
	{
		"BlocName",
		"BlocAddress",
		"BlocAccess",
		"BlocParameters",
		"Name",
		"Address",
		"Format",
		"Element",
		"Size",
		"Access",
		"Parameters",
		"Historical",
		"HistoParam",
		"Description",
		"Periodicity",
		"HistoPeriod",
		"Unit",
		"Label0",
		"Label1",
		"Always",
		0
	};
	class FileParser 
	{
		public:
			struct Row 
			{
				std::string blocName;
				std::string blocAddress;
				std::string blocParameters;
				USHORT blocAccess;
				std::string name;
				std::string address;
				USHORT format;
				USHORT element;
				USHORT size;
				USHORT access;
				std::string parameters;
				bool historical;
				std::string description;
				std::string histoBlocName;
				std::string histoParam;
				ULONG periodicity;
				ULONG histoPeriod;
				std::string unit;
				std::string label0;
				std::string label1;
				bool always;
			};

			struct Variable 
			{
				Variable(const std::string& n, const std::string& a, USHORT rw, USHORT f, USHORT e, USHORT s,
						const std::string& p, bool h, const std::string& d, const std::string& bn,const std::string& hparam,
						ULONG pe, ULONG hpe, std::string const& u, std::string const& l0, std::string const& l1, bool al)
					: name(n), address(a), access(rw), format(f), element(e), size(s)
					, parameters(p), historical(h), description(d), histoBlocName(bn), histoParam(hparam)
					, periodicity(pe), histoPeriod(hpe), unit(u), label0(l0), label1(l1), alarm(false), always(al){}

				std::string name;
				std::string address;
				USHORT access;
				USHORT format;
				USHORT element;
				USHORT size;
				std::string parameters;
				bool historical;
				bool alarm;
				std::string description;
				std::string histoBlocName;
				std::string histoParam;
				ULONG periodicity;
				ULONG histoPeriod;
				std::string unit;
				std::string label0;
				std::string label1;
				bool always;
			};


			class Bloc 
			{
				public:
					Bloc() : access(0) {}
					Bloc(const std::string& n) : name(n), access(0) {}
					Bloc(const std::string& n, const std::string& a, const std::string& p, USHORT rw, ULONG pe) : name(n), address(a), parameters(p), access(rw), periodicity(pe) {}

					void addVariable(const Variable& v)
					{
						variables.push_back(v);
					}
					bool operator<(const Bloc& rhs) const { return name < rhs.name; }

					std::string name;
					std::string address;
					std::string parameters;
					USHORT access;
					ULONG periodicity;

					USHORT CsvImportBloc(PTELYO_XML_DEVICE_REQUEST psDevice)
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
						if (parameters.empty() && !isAllWrite)
						{
							strcpy((PSZ)sBloc.sHeaderIO.aucParameters,std::string(DevIO::kit::FormatedString("%s")
								% (sBloc.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ? "-SINGLEWRITE" : "")).c_str());
						}
						else
							strcpy((PSZ)sBloc.sHeaderIO.aucParameters,parameters.c_str() );

						bool alarm = false;
						size_t p = parameters.find("-ALARMS");
						if (p != std::string::npos && (p == 0 || parameters[p - 1] == ' ') && (p == parameters.length() - 7 || parameters[p + 7] == ' '))
							alarm = true;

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
														   (USHORT)blocOthersParametersVector.size(),
														   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   DEVIO_NO_FLAG);
						}
						if(!usErreur)
						{
							for (int i = 0; i < variables.size(); ++i)
							{
								union {
									_DEVIO_OBJECT_GLOBAL_HEADER_IO sGHeader;
									_DEVIO_DATA sData;
									_DEVIO_DAY_TIME_DATA sDateTime;
									_DEVIO_FILE_DATA sFile;
								} u;

								memset(&u, 0, sizeof u);
								u.sGHeader.sHeaderIO.usIOType = variables[i].access;
								u.sGHeader.sHeaderIO.ulPeriodicity = name != "" ? 0 : periodicity;
								if (variables[i].always == true) u.sGHeader.sHeader.usEvenFamilly = 255;

								strncpy((PSZ)u.sGHeader.sHeaderIO.aucParameters, variables[i].parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);
								strncpy( (PSZ) u.sGHeader.sHeader.aucName,variables[i].name.c_str() ,DEVIO_LEN_OBJECT_NAME );

								if (variables[i].format == DEVIO_DATA_DAY_TIME)
								{
									std::string address = variables[i].address;
									while (address.length() != 0)
									{
										std::string token;
										size_t p = address.find(',');
										if (p == std::string::npos)
										{
											token = address;
											address = "";
										}
										else
										{
											token = address.substr(0, p);
											address.erase(0, p+1);
										}
										p = token.find(':');
										if (p != std::string::npos)
										{
											std::string kind = token.substr(0, p);
											token.erase(0, p+1);

											// YY:YYYY,MO:MO,DD:DD,HH:HH,MI:MI,SS:SS,WD:WD,WN:WN
											if (kind == "YY")
												strcpy((PSZ)u.sDateTime.aucYearAddress, token.c_str());
											else if (kind == "MO")
												strcpy((PSZ)u.sDateTime.aucMonthAddress, token.c_str());
											else if (kind == "DD")
												strcpy((PSZ)u.sDateTime.aucDayAddress, token.c_str());
											else if (kind == "HH")
												strcpy((PSZ)u.sDateTime.aucHourAddress, token.c_str());
											else if (kind == "MI")
												strcpy((PSZ)u.sDateTime.aucMinuteAddress, token.c_str());
											else if (kind == "SS")
												strcpy((PSZ)u.sDateTime.aucSecondAddress, token.c_str());
											else if (kind == "WD")
												strcpy((PSZ)u.sDateTime.aucNumDayInWeek, token.c_str());
											else if (kind == "WN")
												strcpy((PSZ)u.sDateTime.aucNumWeekAddress, token.c_str());
										}
									}
								}
								else if (variables[i].format == DEVIO_DATA_STRING || variables[i].format == DEVIO_DATA_ARRAY)
								{
									strcpy((PSZ)u.sGHeader.sHeaderIO.aucAddress, variables[i].address.c_str());
									u.sData.sElectricalValue.sBuffer.usLength = 0;
									u.sData.sElectricalValue.sBuffer.usLengthMax = variables[i].size * DevIoGetSizeType(variables[i].element);
									u.sData.sElectricalValue.sBuffer.usObjectType = variables[i].element;
								}
								else
									strcpy((PSZ)u.sGHeader.sHeaderIO.aucAddress, variables[i].address.c_str());

								OthersParametersVector dataOthersParametersVector;
								PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
								{
									DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
									otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
									if(variables[i].description!="")
										otherParameter.pszValue = variables[i].description.c_str();
									else
										otherParameter.pszValue = variables[i].name.c_str();
									dataOthersParametersVector.push_back( otherParameter );

									if (variables[i].unit != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
										otherParameter.pszValue = variables[i].unit.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}

									if (variables[i].label0 != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
										otherParameter.pszValue = variables[i].label0.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}

									if (variables[i].label1 != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
										otherParameter.pszValue = variables[i].label1.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}
								}
								psDataOthersParameters = &dataOthersParametersVector[0];

								variables[i].alarm = alarm && variables[i].format == DEVIO_DATA_BOOL;
								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
															   psDevice->achInterfaceEquipment,
															   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
															   variables[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															   &u, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															   (USHORT)dataOthersParametersVector.size(),
															   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
															   DEVIO_OK, // status OK ou non de la découverte..
															   ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));

								if(!usErreur)
								{
									usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
															   psDevice->achInterfaceEquipment,
															   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
															   variables[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															   &u, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															   (USHORT)dataOthersParametersVector.size(),
															   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
															   DEVIO_OK, // status OK ou non de la découverte..
															   ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));
								}	
							}

							if (name != "")
							{
								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
															   psDevice->achInterfaceEquipment,
															   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
															   DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															   &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															   (USHORT)blocOthersParametersVector.size(),
															   psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
															   DEVIO_OK, // status OK ou non de la découverte..
															   DEVIO_NO_FLAG);
							}
						}
						return usErreur;
					}

					USHORT CsvImportLogicals(PTELYO_XML_DEVICE_REQUEST psDevice)
					{
						ULONG ulInfoFlag = DEVIO_NO_FLAG;

						if (variables.size() == 0)
							return DEVIO_OK;

						USHORT usErreur = DEVIO_OK;
						for (int i = 0; i < variables.size(); ++i)
						{		
							_DEVIO_LOGICAL_DATA sLogical;

							memset(&sLogical, 0, sizeof sLogical);

							strncpy( (PSZ) sLogical.sHeader.aucName, variables[i].name.c_str(), DEVIO_LEN_OBJECT_NAME );
							sLogical.pcEquationBin = (PSZ)variables[i].parameters.c_str();
							if (variables[i].always == true) sLogical.sHeader.usEvenFamilly = 255;


							typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
							OthersParametersVector dataOthersParametersVector;
							PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
							{
								DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
								otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
								if(variables[i].description!="")
									otherParameter.pszValue = variables[i].description.c_str();
								else
									otherParameter.pszValue = variables[i].name.c_str();
								dataOthersParametersVector.push_back( otherParameter );

								if (variables[i].unit != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
									otherParameter.pszValue = variables[i].unit.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}

								if (variables[i].label0 != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
									otherParameter.pszValue = variables[i].label0.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}

								if (variables[i].label1 != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
									otherParameter.pszValue = variables[i].label1.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}
							}
							psDataOthersParameters = &dataOthersParametersVector[0];

							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_DATA_LOGICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sLogical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   dataOthersParametersVector.size(),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);

							if(!usErreur)
							{
								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_DATA_LOGICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sLogical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   dataOthersParametersVector.size(),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);
							}	
						}
						return usErreur;
					}

					USHORT CsvImportPhysicals(PTELYO_XML_DEVICE_REQUEST psDevice)
					{
						ULONG ulInfoFlag = DEVIO_NO_FLAG;

						if (variables.size() == 0)
							return DEVIO_OK;

						USHORT usErreur = DEVIO_OK;
						for (int i = 0; i < variables.size(); ++i)
						{		
							_DEVIO_PHYSICAL_DATA sPhysical;

							memset(&sPhysical, 0, sizeof sPhysical);

							strncpy( (PSZ) sPhysical.sHeader.aucName, variables[i].name.c_str(), DEVIO_LEN_OBJECT_NAME );
							sPhysical.pcEquationBin = (PSZ)variables[i].parameters.c_str();
							if (variables[i].always == true) sPhysical.sHeader.usEvenFamilly = 255;


							typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
							OthersParametersVector dataOthersParametersVector;
							PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
							{
								DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
								otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
								if(variables[i].description!="")
									otherParameter.pszValue = variables[i].description.c_str();
								else
									otherParameter.pszValue = variables[i].name.c_str();
								dataOthersParametersVector.push_back( otherParameter );

								if (variables[i].unit != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
									otherParameter.pszValue = variables[i].unit.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}

								if (variables[i].label0 != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
									otherParameter.pszValue = variables[i].label0.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}

								if (variables[i].label1 != "")
								{
									otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
									otherParameter.pszValue = variables[i].label1.c_str();
									dataOthersParametersVector.push_back(otherParameter);
								}
							}
							psDataOthersParameters = &dataOthersParametersVector[0];

							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_DATA_PHYSICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sPhysical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   dataOthersParametersVector.size(),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);

							if(!usErreur)
							{
								usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_DATA_PHYSICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sPhysical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   dataOthersParametersVector.size(),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag);
							}	
						}
						return usErreur;
					}

					USHORT createHistorical(PTELYO_XML_DEVICE_REQUEST psDevice,bool ihdc)
					{
						ULONG ulInfoFlag;

						if (variables.size() == 0)
							return DEVIO_OK;
						
						int count =0;
						for (int j = 0; j < variables.size(); ++j)
						{
							if(variables[j].historical)
								count ++ ;
						}

						if(count == 0)
							return DEVIO_OK;

						if(ihdc)
							ulInfoFlag	= DEVIO_FLAG_HISTORICAL;
						else
							ulInfoFlag= DEVIO_NO_FLAG;

						_DEVIO_HISTORICAL_DATA	sHisto;
						_DEVIO_HISTORICAL_LINK	sHistoLink;

						std::string histoAddr= name + "_H";

						memset(&sHisto,0,sizeof(sHisto));

						if(isHistoPeriod)
							sHisto.sHeaderIO.ulPeriodicity = variables[variables.size() -1].histoPeriod;

						strcpy((PSZ)sHisto.sHeader.aucName,histoAddr.c_str());
						strcpy((PSZ)sHisto.sHeaderIO.aucAddress,histoAddr.c_str());
						if(!variables[variables.size() -1].histoParam.empty())
							strcpy((PSZ)sHisto.sHeaderIO.aucParameters,variables[variables.size() -1].histoParam.c_str());
						else if(!parameters.empty())
							strcpy((PSZ)sHisto.sHeaderIO.aucParameters,parameters.c_str() );

						typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
						OthersParametersVector blocOthersParametersVector;
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
						{
							DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
							otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
							otherParameter.pszValue = histoAddr.c_str();
							blocOthersParametersVector.push_back( otherParameter );
						}
						psBlocOthersParameters = &blocOthersParametersVector[0];

						USHORT usErreur = DEVIO_OK;
						if (name != "")
						{
							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
															psDevice->achInterfaceEquipment,
															DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
															DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
															&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															blocOthersParametersVector.size(),
															psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
															DEVIO_OK, // status OK ou non de la découverte..
															DEVIO_NO_FLAG);
						}

						if(!usErreur)
						{
							for (int i = 0; i < variables.size(); ++i)
							{
								if(variables[i].historical)
								{
									memset(&sHistoLink,0,sizeof(sHistoLink));

									std::string parameters = variables[i].parameters;
									std::string DataAdr = variables[i].address;
									strcpy((PSZ)sHistoLink.aucLinkAddress,DataAdr.c_str());
									if(parameters.length() && isHistoDP)
										DataAdr = DataAdr +" "+parameters;
				
									strcpy((PSZ)sHistoLink.aucDataAddress,DataAdr.c_str());
									
									if(!ihdc)
									{
										strcpy((PSZ)sHistoLink.aucBlocAddress,variables[i].histoBlocName.c_str());
									}
									else
									{
										std::string ihdcBlocName = variables[i].histoBlocName + "_BLOC_H";
										strcpy((PSZ)sHistoLink.aucBlocAddress,ihdcBlocName.c_str());
									}

									OthersParametersVector dataOthersParametersVector;
									PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
									{
										DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
										otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
										if(variables[i].description!="")
											otherParameter.pszValue = variables[i].description.c_str();
										else
											otherParameter.pszValue = variables[i].name.c_str();
										dataOthersParametersVector.push_back( otherParameter );

										if (variables[i].unit != "")
										{
											otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
											otherParameter.pszValue = variables[i].unit.c_str();
											dataOthersParametersVector.push_back(otherParameter);
										}

										if (variables[i].label0 != "")
										{
											otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
											otherParameter.pszValue = variables[i].label0.c_str();
											dataOthersParametersVector.push_back(otherParameter);
										}

										if (variables[i].label1 != "")
										{
											otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
											otherParameter.pszValue = variables[i].label1.c_str();
											dataOthersParametersVector.push_back(otherParameter);
										}
									}
									psDataOthersParameters = &dataOthersParametersVector[0];

									usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														   psDevice->achInterfaceEquipment,
														   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
														   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														   dataOthersParametersVector.size(),
														   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
														   DEVIO_OK, // status OK ou non de la découverte..
														   ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));

									if(!usErreur)
									{
										usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
																   psDevice->achInterfaceEquipment,
																   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
																   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
																   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
																   dataOthersParametersVector.size(),
																   psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
																   DEVIO_OK, // status OK ou non de la découverte..
																   ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));
									}
								}
							}	
						}

						if (name != "")
						{						
							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
																psDevice->achInterfaceEquipment,
																DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
																DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
																&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
																blocOthersParametersVector.size(),
																psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
																DEVIO_OK, // status OK ou non de la découverte..
																DEVIO_NO_FLAG);
						}
						return usErreur;
					}

					USHORT blocHistorical(PTELYO_XML_DEVICE_REQUEST psDevice)
					{	
						_DEVIO_BLOC sBlocHisto;
						ULONG ulInfoFlag	= DEVIO_FLAG_HISTORICAL;

						if (variables.size() == 0)
							return DEVIO_OK;

						int count =0;
						for (int j = 0; j < variables.size(); ++j)
						{
							if(variables[j].historical)
								count ++ ;
						}

						if(count == 0)
							return DEVIO_OK;

						std::string blocHistoAddr	= name + "_BLOC_H";
									
						memset(&sBlocHisto, 0, sizeof sBlocHisto);
						strcpy((PSZ)sBlocHisto.sHeaderIO.aucAddress, blocHistoAddr.c_str());
						strcpy((PSZ)sBlocHisto.sHeader.aucName,blocHistoAddr.c_str() );
								
						sBlocHisto.sHeaderIO.usIOType = DEVIO_INPUT;
						sBlocHisto.sHeaderIO.ulPeriodicity = 0;			
					
						typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
						OthersParametersVector blocOthersParametersVector;
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS psBlocOthersParameters = 0;
						{
							DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
							otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
							otherParameter.pszValue = blocHistoAddr.c_str();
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
															&sBlocHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
															blocOthersParametersVector.size(),
															psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
															DEVIO_OK, // status OK ou non de la découverte..
															DEVIO_NO_FLAG);
						}

						for (int i = 0; i < variables.size(); ++i)
						{
							if(variables[i].historical)
							{
								_DEVIO_DATA sData;

								memset(&sData, 0, sizeof sData);
								sData.sHeaderIO.usIOType = DEVIO_INPUT;	
								sData.sHeaderIO.ulPeriodicity = 0;

								strcpy((PSZ)sData.sHeaderIO.aucAddress, variables[i].address.c_str());
								strncpy((PSZ)sData.sHeaderIO.aucParameters, variables[i].parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);
								strncpy( (PSZ) sData.sHeader.aucName,variables[i].name.c_str() ,DEVIO_LEN_OBJECT_NAME );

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
									if(variables[i].description!="")
										otherParameter.pszValue = variables[i].description.c_str();
									else
										otherParameter.pszValue = variables[i].name.c_str();
									dataOthersParametersVector.push_back( otherParameter );

									if (variables[i].unit != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
										otherParameter.pszValue = variables[i].unit.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}

									if (variables[i].label0 != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
										otherParameter.pszValue = variables[i].label0.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}

									if (variables[i].label1 != "")
									{
										otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
										otherParameter.pszValue = variables[i].label1.c_str();
										dataOthersParametersVector.push_back(otherParameter);
									}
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
																ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));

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
																ulInfoFlag | (variables[i].alarm ? DEVIO_FLAG_ALARM : DEVIO_NO_FLAG));
								}
							}
						}	
						if(name != "")
						{
							usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
																psDevice->achInterfaceEquipment,
																DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
																DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
																&sBlocHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
																blocOthersParametersVector.size(),
																psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
																DEVIO_OK, // status OK ou non de la découverte..
																DEVIO_NO_FLAG);

						}
						return usErreur;
					}

					USHORT CsvImportHistorical(PTELYO_XML_DEVICE_REQUEST psDevice,bool ihdc)
					{	
						if(ihdc)
						{
							if(!blocHistorical(psDevice) && !createHistorical(psDevice,ihdc))
								return DEVIO_OK;			
						}
						else
						{
							if( !createHistorical(psDevice,ihdc))					
								return DEVIO_OK;			
						}

						return DEVIO_NO_OK;	
					}
				private:
					std::vector<Variable> variables;
			};

			USHORT blocHistoricalOne(PTELYO_XML_DEVICE_REQUEST psDevice)
			{	
				_DEVIO_BLOC sBlocHisto;
				ULONG ulInfoFlag	= DEVIO_FLAG_HISTORICAL;

				if (m_HistoVars.size() == 0)
					return DEVIO_OK;

				std::string address		= BLOC_ADR_HISTO;
				std::string name		= BLOC_ADR_HISTO;
							
				memset(&sBlocHisto, 0, sizeof sBlocHisto);
				strcpy((PSZ)sBlocHisto.sHeaderIO.aucAddress, address.c_str());
				strcpy((PSZ)sBlocHisto.sHeader.aucName,name.c_str() );
						
				sBlocHisto.sHeaderIO.usIOType = DEVIO_INPUT;
				sBlocHisto.sHeaderIO.ulPeriodicity = 0;			
			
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
													&sBlocHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													(USHORT)blocOthersParametersVector.size(),
													psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK, // status OK ou non de la découverte..
													DEVIO_NO_FLAG);
				}

				for (int i = 0; i < m_HistoVars.size(); ++i)
				{	
					_DEVIO_DATA sData;

					memset(&sData, 0, sizeof sData);
					sData.sHeaderIO.usIOType = DEVIO_INPUT;	
					sData.sHeaderIO.ulPeriodicity = 0;

					strcpy((PSZ)sData.sHeaderIO.aucAddress, m_HistoVars[i].address.c_str());
					strncpy((PSZ)sData.sHeaderIO.aucParameters, m_HistoVars[i].parameters.c_str(), DEVIO_LEN_OBJECT_PARAMETERS);
					strncpy( (PSZ) sData.sHeader.aucName,m_HistoVars[i].name.c_str() ,DEVIO_LEN_OBJECT_NAME );

					if (m_HistoVars[i].format == DEVIO_DATA_STRING || m_HistoVars[i].format == DEVIO_DATA_ARRAY)
					{
						sData.sElectricalValue.sBuffer.usLength = 0;
						sData.sElectricalValue.sBuffer.usLengthMax = m_HistoVars[i].size * DevIoGetSizeType(m_HistoVars[i].element);
						sData.sElectricalValue.sBuffer.usObjectType = m_HistoVars[i].element;
					}

					OthersParametersVector dataOthersParametersVector;
					PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
					{
						DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
						otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
						if(m_HistoVars[i].description!="")
							otherParameter.pszValue = m_HistoVars[i].description.c_str();
						else
							otherParameter.pszValue = m_HistoVars[i].name.c_str();
						dataOthersParametersVector.push_back( otherParameter );

						if (m_HistoVars[i].unit != "")
						{
							otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
							otherParameter.pszValue = m_HistoVars[i].unit.c_str();
							dataOthersParametersVector.push_back(otherParameter);
						}

						if (m_HistoVars[i].label0 != "")
						{
							otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
							otherParameter.pszValue = m_HistoVars[i].label0.c_str();
							dataOthersParametersVector.push_back(otherParameter);
						}

						if (m_HistoVars[i].label1 != "")
						{
							otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
							otherParameter.pszValue = m_HistoVars[i].label1.c_str();
							dataOthersParametersVector.push_back(otherParameter);
						}
					}
					psDataOthersParameters = &dataOthersParametersVector[0];
					
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													psDevice->achInterfaceEquipment,
													DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													m_HistoVars[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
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
													m_HistoVars[i].format, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													dataOthersParametersVector.size(),
													psDataOthersParameters, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK, // status OK ou non de la découverte..
													ulInfoFlag);
					}	
				}	
				if(name != "")
				{
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
														psDevice->achInterfaceEquipment,
														DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
														DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														&sBlocHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														(USHORT)blocOthersParametersVector.size(),
														psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
														DEVIO_OK, // status OK ou non de la découverte..
														DEVIO_NO_FLAG);

				}
				return usErreur;
			}
			USHORT createHistoricalOne(PTELYO_XML_DEVICE_REQUEST psDevice,bool ihdc)
			{
				ULONG ulInfoFlag;

				if (m_HistoVars.size() == 0)
					return DEVIO_OK;
								
				if(ihdc)
					ulInfoFlag	= DEVIO_FLAG_HISTORICAL;
				else
					ulInfoFlag= DEVIO_NO_FLAG;

				_DEVIO_HISTORICAL_DATA	sHisto;
				_DEVIO_HISTORICAL_LINK	sHistoLink;

				std::string address		= BLOC_NAME_ADR_HISTO;
				std::string name		= BLOC_NAME_ADR_HISTO;
				memset(&sHisto,0,sizeof(sHisto));

				if(isHistoPeriod)
					sHisto.sHeaderIO.ulPeriodicity = m_HistoVars[m_HistoVars.size() -1].histoPeriod;

				strcpy((PSZ)sHisto.sHeader.aucName,name.c_str());
				strcpy((PSZ)sHisto.sHeaderIO.aucAddress,address.c_str());
				strcpy((PSZ)sHisto.sHeaderIO.aucParameters,m_HistoVars[m_HistoVars.size() -1].histoParam.c_str());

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
													DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													(USHORT)blocOthersParametersVector.size(),
													psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK, // status OK ou non de la découverte..
													DEVIO_NO_FLAG);
				}
				if(!usErreur)
				{
					for (int i = 0; i < m_HistoVars.size(); ++i)
					{
						
						memset(&sHistoLink,0,sizeof(sHistoLink));

						std::string parameters = m_HistoVars[i].parameters;
						std::string DataAdr = m_HistoVars[i].address;
						strcpy((PSZ)sHistoLink.aucLinkAddress,DataAdr.c_str());
						if(parameters.length() && isHistoDP)
							DataAdr = DataAdr +" "+parameters;
	
						strcpy((PSZ)sHistoLink.aucDataAddress,DataAdr.c_str());

						if(!ihdc)
							strcpy((PSZ)sHistoLink.aucBlocAddress,m_HistoVars[i].histoBlocName.c_str());
						else
						{
							std::string ihdcBlocName = BLOC_ADR_HISTO;
							strcpy((PSZ)sHistoLink.aucBlocAddress,ihdcBlocName.c_str());
						}



						OthersParametersVector dataOthersParametersVector;
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS psDataOthersParameters = 0;
						{
							DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
							otherParameter.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
							if(m_HistoVars[i].description!="")
								otherParameter.pszValue = m_HistoVars[i].description.c_str();
							else
								otherParameter.pszValue = m_HistoVars[i].name.c_str();
							dataOthersParametersVector.push_back( otherParameter );

							if (m_HistoVars[i].unit != "")
							{
								otherParameter.usID = DEVIO_ID_PARAMETER_UNIT;
								otherParameter.pszValue = m_HistoVars[i].unit.c_str();
								dataOthersParametersVector.push_back(otherParameter);
							}

							if (m_HistoVars[i].label0 != "")
							{
								otherParameter.usID = DEVIO_ID_PARAMETER_LOW_STATE;
								otherParameter.pszValue = m_HistoVars[i].label0.c_str();
								dataOthersParametersVector.push_back(otherParameter);
							}

							if (m_HistoVars[i].label1 != "")
							{
								otherParameter.usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
								otherParameter.pszValue = m_HistoVars[i].label1.c_str();
								dataOthersParametersVector.push_back(otherParameter);
							}
						}
						psDataOthersParameters = &dataOthersParametersVector[0];

						usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													   psDevice->achInterfaceEquipment,
													   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													   dataOthersParametersVector.size(),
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
													   dataOthersParametersVector.size(),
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
														DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
														&sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
														(USHORT)blocOthersParametersVector.size(),
														psBlocOthersParameters, // paramètres suplémentaire associé à l'objet.
														DEVIO_OK, // status OK ou non de la découverte..
														DEVIO_NO_FLAG);
				}
				return usErreur;
			}
			
			USHORT CsvImportHistoricalOne(PTELYO_XML_DEVICE_REQUEST psDevice,bool ihdc)
			{	
				if(ihdc)
				{
					if(!blocHistoricalOne(psDevice) && !createHistoricalOne(psDevice,ihdc))
						return DEVIO_OK;			
				}
				else
				{
					if( !createHistoricalOne(psDevice,ihdc))					
						return DEVIO_OK;			
				}

				return DEVIO_NO_OK;	
			}	

			typedef std::vector<std::string> StringVector;
			typedef std::map<std::string, Bloc> BlocMap;
			typedef std::vector<Variable> HistoricalVariables;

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
				ColumnSet tmpColumns	 = m_columns;
				size_t searchStart		 = 0;
				bool NotFoundHisto		= true;
				bool NotFoundDesc		= true;
				bool NotFoundHistoPeriod = true;
				bool NotFoundHistoParam	= true;
				bool NotFoundPeriodicity= true;
				bool NotFoundBlocParam = true;
				bool NotFoundUnit = true;
				bool NotFoundLabel0 = true;
				bool NotFoundLabel1 = true;
				bool NotFoundAlways = true;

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
						if (p == std::string::npos && col=="Historical")
						{
							m_nbColumns --;
							NotFoundHisto	= false;
							isHistorical	= false;
							
						}
						else if (p == std::string::npos && col=="Description")
						{
							m_nbColumns --;
							NotFoundDesc	= false;
						}
						else if(p == std::string::npos && col=="HistoPeriod")
						{
							m_nbColumns --;
							NotFoundHistoPeriod	= false;
							isHistoPeriod = false;
						}
						else if (p == std::string::npos && col=="HistoParam")
						{
							m_nbColumns --;
							NotFoundHistoParam	= false;
						}
						else if (p == std::string::npos && col=="Periodicity")
						{
							m_nbColumns --;
							NotFoundPeriodicity	= false;
						}
						else if(p == std::string::npos && col=="BlocParameters")
						{
							m_nbColumns --;
							NotFoundBlocParam	= false;
						}
						else if (p == std::string::npos && col == "Unit")
						{
							m_nbColumns--;
							NotFoundUnit = false;
						}
						else if (p == std::string::npos && col == "Label0")
						{
							m_nbColumns--;
							NotFoundLabel0 = false;
						}
						else if (p == std::string::npos && col == "Label1")
						{
							m_nbColumns--;
							NotFoundLabel1 = false;
						}
						else if (p == std::string::npos && col == "Always")
						{
							m_nbColumns--;
							NotFoundAlways = false;
						}
						else if(p == std::string::npos)
							return false;

						if((col!="Historical" && col!="Description" && col!="HistoParam" && col!="Periodicity"
								&& col!="HistoPeriod" && col!="BlocParameters" && col!="Unit" && col!="Label0" && col!="Label1")
							|| (col=="Historical" && NotFoundHisto)
							|| (col=="Description" && NotFoundDesc)
							|| (col=="HistoParam" && NotFoundHistoParam)
							|| (col=="BlocParameters" && NotFoundBlocParam)
							|| (col=="Periodicity" && NotFoundPeriodicity)
							|| (col=="HistoPeriod" && NotFoundHistoPeriod)
							|| (col == "Unit" && NotFoundUnit)
							|| (col == "Label0" && NotFoundLabel0)
							|| (col == "Label1" && NotFoundLabel1)
							|| (col == "Always" && NotFoundAlways))
						{
							if ((p < minPosition) ||(p == minPosition && ii->size() > candidate->size()))
							{
								minPosition = p;
								candidate = ii;
							}
						}
					}
				
					searchStart = minPosition + candidate->size() + 1;
					headerPositions[minPosition] = *candidate;
					tmpColumns.erase(candidate);

					if(!NotFoundDesc)
						tmpColumns.erase("Description");


					if(!NotFoundHisto)
						tmpColumns.erase("Historical");

					if(!NotFoundHistoParam)
						tmpColumns.erase("HistoParam");

					if(!NotFoundPeriodicity)
						tmpColumns.erase("Periodicity");

					if(!NotFoundHistoPeriod)
						tmpColumns.erase("HistoPeriod");

					if(!NotFoundBlocParam)
						tmpColumns.erase("BlocParameters");

					if (!NotFoundUnit)
						tmpColumns.erase("Unit");

					if (!NotFoundLabel0)
						tmpColumns.erase("Label0");

					if (!NotFoundLabel1)
						tmpColumns.erase("Label1");

					if (!NotFoundAlways)
						tmpColumns.erase("Always");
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
				tokenize(output, row, m_separator);
				while (output.size() < m_nbColumns)
					output.push_back(std::string());
				return output.size() == m_nbColumns;
			}

			bool addRow(const std::string &line, bool isOneHisto)
			{
				StringVector rowData;
				if (!parseRow(rowData, line))
					return false;

				Row row;
				row.periodicity = 1000;
				for (int i = 0; i < m_nbColumns; ++i)
				{
					std::string colName = columnName(i);
					if (colName == "BlocName")
					{
						row.blocName = rowData[i];
						row.histoBlocName = rowData[i];
					}
					else if (colName == "BlocAddress")
						row.blocAddress = rowData[i];
					else if (colName == "BlocParameters")
						row.blocParameters = rowData[i];
					else if (colName == "BlocAccess")
						row.blocAccess = rowData[i] == "RW" ? DEVIO_INPUT_OUTPUT : rowData[i] == "R" ? DEVIO_INPUT : DEVIO_OUTPUT;
					else if (colName == "Name")
						row.name = rowData[i];
					else if (colName == "Address")
						row.address = rowData[i];
					else if (colName == "Format")
						row.format = formatFromName(rowData[i], true);
					else if (colName == "Element")
						row.element = formatFromName(rowData[i], false);
					else if (colName == "Size")
						row.size = atoi(rowData[i].c_str());
					else if (colName == "Access")
						row.access = rowData[i] == "RW" ? DEVIO_INPUT_OUTPUT : rowData[i] == "R" ? DEVIO_INPUT : DEVIO_OUTPUT;
					else if (colName == "Parameters")
						row.parameters = rowData[i];
					else if (colName == "Historical")
						row.historical = rowData[i] == "1" ? true : false;
					else if (colName == "Description")
						row.description = rowData[i];
					else if (colName == "Periodicity")
						if (rowData[i].empty())
							row.periodicity = 0;
						else
							row.periodicity = atol(rowData[i].c_str());
					else if(colName == "HistoPeriod")
						if (rowData[i].empty())
							row.histoPeriod = 0;
						else
							row.histoPeriod = atol(rowData[i].c_str());
					else if (colName == "HistoParam")
						row.histoParam = rowData[i];

					else if (colName == "Unit")
						row.unit = rowData[i];
					else if (colName == "Label0")
						row.label0 = rowData[i];
					else if (colName == "Label1")
						row.label1 = rowData[i];
					else if (colName == "Always")
						row.always = rowData[i] == "1" ? true : false;

					else
						return false;
				}
				BlocMap::iterator ii = m_blocs.find(row.blocName);
				if (ii != m_blocs.end() && (ii->second.address != row.blocAddress || ii->second.access != row.blocAccess))
					return false;
				else if(ii == m_blocs.end())
					m_blocs[row.blocName] = Bloc(row.blocName, row.blocAddress, row.blocParameters, row.blocAccess, row.periodicity);

				m_blocs[row.blocName].addVariable(Variable(row.name, row.address, row.access, row.format, row.element, row.size, row.parameters, row.historical, row.description, row.histoBlocName, row.histoParam, row.periodicity, row.histoPeriod, row.unit, row.label0, row.label1, row.always));
		
				if (isHistorical && row.historical && (isOneHisto || row.blocName.empty()))
					m_HistoVars.push_back(Variable(row.name, row.address, row.access, row.format, row.element, row.size, row.parameters, row.historical, row.description, row.histoBlocName, row.histoParam, row.periodicity, row.histoPeriod, row.unit, row.label0, row.label1, row.always));
							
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
				if (name == "bool") return DEVIO_DATA_BOOL;
				if (name == "byte") return DEVIO_DATA_BYTE;
				if (name == "ushort") return DEVIO_DATA_USHORT;
				if (name == "short") return DEVIO_DATA_SHORT;
				if (name == "long") return DEVIO_DATA_LONG;
				if (name == "ulong") return DEVIO_DATA_ULONG;
				if (name == "int") return DEVIO_DATA_INT;
				if (name == "uint") return DEVIO_DATA_UINT;
				if (name == "float") return DEVIO_DATA_FLOAT;
				if (name == "double") return DEVIO_DATA_DOUBLE;
				if (name == "string" && array) return DEVIO_DATA_STRING;
				if (name == "array" && array) return DEVIO_DATA_ARRAY;
				if (name == "time") return DEVIO_DATA_DAY_TIME;
				if (name == "file") return DEVIO_DATA_FILE;
				return 0;
			}

			bool m_utf8;
			size_t m_nbColumns;
			std::string m_separator;
			ColumnSet m_columns;
			StringVector m_columnsOrdering;
			BlocMap m_blocs;
			HistoricalVariables m_HistoVars;
	};

} }

USHORT StartFocasEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
	USHORT usErreur = DEVIO_OK;
	isHistorical	= true;
	isHistoPeriod	= true;
	std::ifstream importFile( achImportPathFile );
	_DEVIO_PASSPORT sEquipmentPassport;

	// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
	if( !usErreur)
		usErreur = DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;
	else
		DevIOGetPassport((PSZ)sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE, &sEquipmentPassport) ;

	//Histo par bloc ?
	bool isOneHisto = false;
	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-1HISTO") )
		isOneHisto = true;

	DevIO::Focas::FileParser fileParser(DevIO::Focas::columnNamesInit);
	bool gotHeader = false;
	while (importFile.good() && usErreur == DEVIO_OK)
	{
		std::string line;
		std::getline(importFile, line);
		if (!importFile.good() && line.empty())
			break;

		if (!gotHeader)
		{
			if (!fileParser.setHeader(line))
			{
				DevIOLogMsg("StartCSVEquipmentImport","Error in reading header : %s", line.c_str());
				usErreur = DEVIO_BAD_PARAMETERS;
			}

			gotHeader = true;
			continue;
		}

		if (!fileParser.addRow(line, isOneHisto))
		{
			DevIOLogMsg("StartCSVEquipmentImport","Error in reading file line : %s", line.c_str());
			usErreur = DEVIO_BAD_OBJECT;
		}
	}

	if (!gotHeader)
	{
		DevIOLogMsg("StartCSVEquipmentImport","Unable to open %s",achImportPathFile);
		usErreur = DEVIO_ERROR_OPEN;
	}


	//Bloc histo ?
	bool isIhdc = false;
	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
		isIhdc = true;

	//Param in historical data adresse ?
	isHistoDP = true;
	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-NOHDP") )
		isHistoDP = false;

	//-SINGLEWRITE by default in bloc param ?
	isAllWrite = false;
	if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-ALLWRITE") )
		isAllWrite = true;

	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						   psDevice->achInterfaceEquipment,
						   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
						   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						   0, // pas de paramètres
						   NULL, // paramètres suplémentaire associé à l'objet.
						   usErreur, // status OK ou non de la découverte..
						   DEVIO_NO_FLAG);

	if (usErreur == DEVIO_OK)
	{
		for (DevIO::Focas::FileParser::BlocMap::iterator ii = fileParser.blocBegin(); usErreur == DEVIO_OK && ii != fileParser.blocEnd(); ++ii)
		{
			if (ii->first == "Logical")
			{
				usErreur = ii->second.CsvImportLogicals(psDevice);
				continue;
			}

			if (ii->first == "Analog")
			{
				usErreur = ii->second.CsvImportPhysicals(psDevice);
				continue;
			}

			usErreur = ii->second.CsvImportBloc(psDevice);
			if (isHistorical && !isOneHisto)
				usErreur = ii->second.CsvImportHistorical(psDevice, isIhdc);
		}


		// Un seul historique pour toutes les données si paramètre -1HISTO  
		// Un seul historique pour toutes les données sans bloc
		if (isHistorical)
			usErreur = fileParser.CsvImportHistoricalOne(psDevice, isIhdc);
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

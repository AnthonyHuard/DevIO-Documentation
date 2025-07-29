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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionReadData.h"
#include "Interface.h"
#include "ActionEtat.h"
#include "data.h"
#include "ActionDiscovery.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace TrsIIIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	m_bMin = false;
	m_bMax = false;
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") 
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}
	if(Interface::global().isWit()) //Adressage Wit
	{
		return StartSubActionReadDataWit(m_equipment, m_readWriteRequest);
	}

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	
	
	if(blocAdr.find("-") != std::string::npos) // ie :: Block_7-15 
	{
		int separ = blocAdr.rfind("_");
		blocAdr = blocAdr.substr(separ+1);
		std::istringstream firstVal( blocAdr.substr(0, blocAdr.find("-") ) );
		std::istringstream lastVal( blocAdr.substr( blocAdr.find("-")+1 ) );

		lastVal >> m_ilastVal; firstVal >> m_ifirstval;
	}

	else if (blocAdr.find(BLOC_PREFIX_OPTIMI) != std::string::npos 
			|| blocAdr.find(BLOC_PREFIX_COURBE) != std::string::npos 
			|| blocAdr.find(BLOC_PREFIX_PID) != std::string::npos )      // Bloc type Optimi , PID ou Courbe Chauff ie :: O_12
	{
		size_t separ = blocAdr.rfind("_");
		blocAdr = blocAdr.substr(separ+1);
		std::istringstream firstVal( blocAdr );
		firstVal >> m_ifirstval;
		m_ilastVal=-1; // Valeur de test == -1 si c'est un bloc Optimi ou Courbe Chauffe ou PID
	}


	if(m_equipment.getTypeEquipement()!= EQU_DOMINNO)
	{
		if( m_ilastVal >= m_ifirstval )
		{
			m_nbVal = (m_ilastVal-m_ifirstval)+1;
			
			return StartSubActionEtatLecture(m_equipment, m_ifirstval, m_nbVal);
		}
	}
	else
	{
		return StartSubActionEtatLecture(m_equipment, m_ifirstval, 1); // Lecture une par une pour DOMINNO
	}

	setAllDataState(DEVIO_BAD_CONFIG);
	return Failed;
}

/////////////////////// *********************************  /////////////////
Action::Result ActionReadData::processEvent(const EventEndSubAction & event)
{
	if ( event.result == Failed )
	{
		m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_MAX_ECHANGES;
		return Failed;
	}
	if (m_actionEtatLecture.get())
	{
		saveData(m_actionEtatLecture->getDataEtat());
		m_actionEtatLecture.reset();
		
		if(m_equipment.getTypeEquipement()== EQU_DOMINNO) //DOMINNO ETAT ressource UNE par UNE
		{
			m_ifirstval++; // On passe à la suivante

			if(m_ifirstval<=m_ilastVal && m_ilastVal != -1) // Bloc type Optimi , PID ou Courbe Chauff
				return StartSubActionEtatLecture(m_equipment, m_ifirstval, 1);
		}
	}

	//********** ETAT Adressage WIT ******
	if (m_actionReadDataWit.get())
	{
		m_actionReadDataWit.reset();
		return Completed;
	}
	//*/******************************
	DevIOTime now = DevIOTime::now(); 

	for ( unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		unsigned char **stream=NULL;
		stream=new unsigned char *[101];

		stream[0] = m_readWriteRequest->sObject[i].aucAddress;
		std::ostringstream sadr;
		std::string	blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
		std::string adr;

		if(m_equipment.getTypeEquipement()== EQU_DOMINNO && m_ilastVal == -1 ) // Bloc type Optimi , PID ou Courbe Chauff
		{
			if (blocAdr.find(BLOC_PREFIX_OPTIMI) != std::string::npos 
			|| blocAdr.find(BLOC_PREFIX_COURBE) != std::string::npos 
			|| blocAdr.find(BLOC_PREFIX_PID) != std::string::npos )
			{
				sadr << blocAdr.substr(blocAdr.rfind("_")+1); //Adresse de la ressource Optimi, PID ou Courbe Chauffe DOMINNO
				adr = sadr.str();
			}
		}

		else
		{
			sadr << m_readWriteRequest->sObject[i].aucAddress;

			if (sadr.str().rfind("_min") != std::string::npos )
			{
				m_bMin = true;
				adr = sadr.str().substr(0,sadr.str().rfind("_min"));
			}
			else if (sadr.str().rfind("_max") != std::string::npos)
			{
				m_bMax = true;
				adr = sadr.str().substr(0,sadr.str().rfind("_max"));
			}
			else
			{
				m_bMin =false; m_bMax = false;
				adr = sadr.str();
			}
		}

		DataMap::iterator it;
		it=m_data.find(adr);

		if( it != m_data.end())
		{
			if((*it).second.getType() == Data::SIMPLE)
			{
				if((*it).second.getTypeSimple() != Data::PID && (*it).second.getTypeSimple() != Data::COURBE ) //  ***** DATA SIMPLE  ****** 
				{
					if( !m_bMin && !m_bMax)
					{
						DataSimple dSimple = (*it).second.getDataSimple();
						m_readWriteRequest->sObject[i].sValue = dSimple.getDevValue();	
					}
					else if(m_bMax)
					{
						if( (*it).second.getCmdEtat() == "+")
							m_readWriteRequest->sObject[i].sValue.b = true;
						else
							m_readWriteRequest->sObject[i].sValue.b = false;
					}
					else if(m_bMin)
					{
						if( (*it).second.getCmdEtat() == "-")
							m_readWriteRequest->sObject[i].sValue.b = true;
						else
							m_readWriteRequest->sObject[i].sValue.b = false;
					}

					m_readWriteRequest->sObject[i].sTime = now;
					m_readWriteRequest->sObject[i].usState = DEVIO_OK;
				}
				else
				{
					for ( unsigned short k = 0; k < m_readWriteRequest->usNumberOfData; ++k)
					{
						std::string Adr((PSZ)m_readWriteRequest->sObject[k].aucAddress);
						if(Adr.find("min") == std::string::npos && Adr.find("max") == std::string::npos)
						{
							std::istringstream iss((PSZ)m_readWriteRequest->sObject[k].aucAddress);
							unsigned short j;
							iss >> j;

							if((*it).second.getTypeSimple() == Data::PID) // ************** PID  **********
							{
								readDataPID((*it).second, j, k);
							}
							else if((*it).second.getTypeSimple() == Data::COURBE) // ********  COURBE CHAUFFE  ******* 
							{
								readDataCourbeChauff((*it).second, j, k);
							}
						}
						else if(Adr.rfind("max") != std::string::npos)
						{
							if( (*it).second.getCmdEtat() == "+")
								m_readWriteRequest->sObject[k].sValue.b = true;
							else
								m_readWriteRequest->sObject[k].sValue.b = false;

							m_readWriteRequest->sObject[k].sTime= now;
							m_readWriteRequest->sObject[k].usState = DEVIO_OK;
						}
						else if(Adr.rfind("min") != std::string::npos)
						{
							if( (*it).second.getCmdEtat() == "-")
								m_readWriteRequest->sObject[k].sValue.b = true;
							else
								m_readWriteRequest->sObject[k].sValue.b = false;

							m_readWriteRequest->sObject[k].sTime= now;
							m_readWriteRequest->sObject[k].usState = DEVIO_OK;
						}
					}
				}

			}

			else if((*it).second.getType() == Data::OPTIMI) //  *****  Optimisuer  ******* 
			{
				DataOptimi dOptimi =(*it).second.getDataOptimi();
				for ( unsigned short k = 0; k < m_readWriteRequest->usNumberOfData; ++k )
				{
					std::string Adr((PSZ)m_readWriteRequest->sObject[k].aucAddress);

					if(Adr.find("min") == std::string::npos && Adr.find("max") == std::string::npos)
					{
						std::istringstream iss((PSZ)m_readWriteRequest->sObject[k].aucAddress);
						unsigned short j;
						iss >> j;
						readDataOptimi(dOptimi, j, k);
					}
					else if(Adr.rfind("max") != std::string::npos)
					{
						if( (*it).second.getCmdEtat() == "+")
							m_readWriteRequest->sObject[k].sValue.b = true;
						else
							m_readWriteRequest->sObject[k].sValue.b = false;
						
						m_readWriteRequest->sObject[k].sTime= now;
						m_readWriteRequest->sObject[k].usState = DEVIO_OK;
					}
					else if(Adr.rfind("min") != std::string::npos)
					{
						if( (*it).second.getCmdEtat() == "-")
							m_readWriteRequest->sObject[k].sValue.b = true;
						else
							m_readWriteRequest->sObject[k].sValue.b = false;
						
						m_readWriteRequest->sObject[k].sTime= now;
						m_readWriteRequest->sObject[k].usState = DEVIO_OK;
					}
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ReadData::Bad Config ")% m_equipment.id;
				return Failed;
			}
		}

		if(m_equipment.getTypeEquipement()== EQU_DOMINNO && m_ilastVal == -1) //Si Bloc type Optimi,PID ou Courbe Chauff ====> On a finit on passe au bloc suivant 
		{
			i=m_readWriteRequest->usNumberOfData;
		}		
	}
return Completed;
}

///************************ Read Data Optimiseur *****************************
void ActionReadData::readDataOptimi(DataOptimi &data, unsigned short Adr, unsigned short NumData)
{
	DevIOTime now = DevIOTime::now(); 

	switch(Adr)
	{
		case 0:
			//m_readWriteRequest->sObject[i].usType = data.getType();
			m_readWriteRequest->sObject[NumData].sValue = data.getDevValue();
			break;

		case 1:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_BOOL;
			m_readWriteRequest->sObject[NumData].sValue.b = data.getVerrou();
			break;
		case 2:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = data.getCoefRectif();
			break;
		case 3:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = static_cast<float>(data.getNumPhase());
			break;
		case 4:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = data.getTmpsCalcul();
			break;
		default:
			break;
	}
	
	m_readWriteRequest->sObject[NumData].usTypeIO = DEVIO_INPUT_OUTPUT;
	m_readWriteRequest->sObject[NumData].sTime= now;
	m_readWriteRequest->sObject[NumData].usState = DEVIO_OK;		
}
///************************ Read Data Courbe Chauffe *****************************
void ActionReadData::readDataCourbeChauff(Data &data, unsigned short Adr, unsigned short NumData)
{
	DataSimple  dataS =data.getDataSimple();
	DataCourbeChauf dataC = data.getDataCourbChauf();
	DevIOTime now = DevIOTime::now(); 
		
	switch(Adr)
	{
		case 0:
			//m_readWriteRequest->sObject[i].usType =dataS.getType();
			m_readWriteRequest->sObject[NumData].sValue = dataS.getDevValue();
			break;
		case 1:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTd1();
			break;
		case 2:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTd2();
			break;
		case 3:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTd3();
			break;
		case 4:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTdMax();
			break;
		case 5:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTe1();
			break;
		case 6:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTe2();
			break;
		case 7:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTe3();
			break;
		case 8:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataC.getTdMin();
			break;
		case 9:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_BOOL;
			m_readWriteRequest->sObject[NumData].sValue.b = dataC.getCassure();
			break;
		default:
			break;
	}

	m_readWriteRequest->sObject[NumData].usTypeIO = DEVIO_INPUT_OUTPUT;
	m_readWriteRequest->sObject[NumData].sTime= now;
	m_readWriteRequest->sObject[NumData].usState = DEVIO_OK;
}

///************************ Read Data PID *****************************
void ActionReadData::readDataPID(Data &data, unsigned short Adr, unsigned short NumData)
{
	DataSimple  dataS = data.getDataSimple();
	DataPID dataP = data.getDataPID();
	DevIOTime now = DevIOTime::now(); 
		
	switch(Adr)
	{
		case 0:
			//m_readWriteRequest->sObject[i].usType =dataS.getType();
			m_readWriteRequest->sObject[NumData].sValue = dataS.getDevValue();
			break;
		case 1:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getPropo();
			break;
		case 2:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getIntergral();
			break;
		case 3:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getDerive();
			break;
		case 4:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getCorp();
			break;
		case 5:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getCori();
			break;
		case 6:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getCord();
			break;
		case 7:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getLimi();
			break;
		case 8:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_FLOAT;
			m_readWriteRequest->sObject[NumData].sValue.f = dataP.getTempsBoucle();
			break;
		case 9:
			m_readWriteRequest->sObject[NumData].usType = DEVIO_DATA_SHORT;
			m_readWriteRequest->sObject[NumData].sValue.s = dataP.getWxyz();
			break;
		default:
			break;
	}

	m_readWriteRequest->sObject[NumData].usTypeIO = DEVIO_INPUT_OUTPUT;
	m_readWriteRequest->sObject[NumData].sTime= now;
	m_readWriteRequest->sObject[NumData].usState = DEVIO_OK;
}

void ActionReadData::saveData(DataMap const& data)
{
	for (DataMap::const_iterator it = data.begin(); it != data.end(); it++)
	{
		m_data[(*it).first] = (*it).second;
	}
}

Action::Result ActionReadData::StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr)
{
	m_actionEtatLecture.reset( new ActionEtatLecture(equipment, numInfo, nbr) );
	return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
}

Action::Result ActionReadData::StartSubActionReadDataWit(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> &readWriteRequest)
{
	m_actionReadDataWit.reset( new ActionReadDataWit(equipment, readWriteRequest) );
	return startSubAction( castDevIOSharedPtr(m_actionReadDataWit) );
}

}}

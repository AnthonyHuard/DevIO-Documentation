//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include <boost/regex.hpp>
#include "ActionDiscovery.h"
#include "Equipment.h"
#include "DevIOIdParameters.h"
#include "Database.h"
#include "Interface.h"
#include "DevIOKitScrambleText.h"

namespace DevIO { namespace IESQL {


ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery Processing ........");
	std::string mode =Interface::global().getMode();

	if(mode == "Kerwin")
	{
		if(connectDataBaseConf() && historical_site() && historical_voie() && AddBlocDonnees_Histo())
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\nHistorical Discovery ......");
			if(!m_blocDesc.empty() && !m_histoDesc.empty())
			{
				for (int m=0;m<m_blocDesc.size();m++)
				{ 
					if( !m_blocDesc[m].empty() && !m_histoDesc[m].empty())
					{
						m_discoveredEquipment.add(m_blocDesc[m]);
						m_discoveredEquipment.add(m_histoDesc[m]);
					}
				}
			}
			else
			{
				m_discoveredEquipment.setState( DEVIO_NO_DATA );
				m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
				return Failed;
					 
			}

			m_discoveredEquipment.setState( DEVIO_OK );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
			m_discoveredEquipment.apply( m_discoveryRequest.data() );
			return Completed;
		}
		else
		{
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
			m_discoveredEquipment.setState( DEVIO_NO_OK );
			DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 "",
									 "" ,
									 (PSZ)m_equipment.getAddress().c_str(),
									 "");
		}
	}
	else if (mode == "Topkapi")
	{
		if(historical_api() && AddBlocDonnees_Histo())
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\nHistorical Discovery ......");
			if(!m_blocDesc.empty() && !m_histoDesc.empty())
			{
				for (int m=0;m<m_blocDesc.size();m++)
				{ 
					m_discoveredEquipment.add(m_blocDesc[m]);
				}

				for (int n=0;n<m_histoDesc.size();n++)
				{ 
					m_discoveredEquipment.add(m_histoDesc[n]);
				}

			}
			else
			{
				m_discoveredEquipment.setState( DEVIO_NO_DATA );
				m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
				return Failed;
					 
			}

			m_discoveredEquipment.setState( DEVIO_OK );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
			m_discoveredEquipment.apply( m_discoveryRequest.data() );
			return Completed;

		}
		else
		{
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
			m_discoveredEquipment.setState( DEVIO_NO_OK );
			DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 "",
									 "" ,
									 (PSZ)m_equipment.getAddress().c_str(),
									 "");
		}
	}
	else
	{
		if(discovery())
		{
			if( !m_blocData.get().empty() )
			{
				m_discoveredEquipment.add( m_blocData.get());	
			}
			else
			{
				m_discoveredEquipment.setState( DEVIO_NO_DATA );
				m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
				return Failed;
			}

			m_discoveredEquipment.setState( DEVIO_OK );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
			m_discoveredEquipment.apply( m_discoveryRequest.data() );
			return Completed;
		}
		else
		{
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
			m_discoveredEquipment.setState( DEVIO_NO_OK );
			DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									"",
									"" ,
									(PSZ)m_equipment.getAddress().c_str(),
									"");
		} 
	}

return Failed;
}
//*************** Discovery *****************************************************************
bool ActionDiscovery::discovery()
{
	bool firstPass = true;
	TablePtr tbl = m_equipment.getTable();
	std::string formatCmd = m_equipment.getCmd();
	unsigned short count = 0;

	// Excute Query SQL
	if(m_equipment.getDataBase()->Execute(formatCmd, *tbl,true) != DataBase::Failed)
	{
		columnVector vColumnInfos;
		tbl->GetColumnInfos(vColumnInfos);

		if(vColumnInfos.empty())
			return false;

		while(!tbl->ISEOF())
		{
			_variant_t var;
			count = 0;
			
			std::ostringstream oss;

			for (USHORT i = 0; i < vColumnInfos.size(); ++i)
			{
				if( firstPass)
				{
					if(!tbl->ISEOF())
					{
						firstPass = false;
						tbl->MoveFirst();
					}
					else
						return false;
				} 
				// Sauvegarder l'id de chaque ligne
				if( vColumnInfos[i].bPrimaryKey)
				{
					count ++;
					std::string sId;
					std::string columnName  = vColumnInfos[i].columnName;

					if(!tbl->ISEOF())
					{
						if(tbl->Get(columnName,var,true) != DataBase::Success)
						{
							return false;
						}
						else
						{
							DecodeTools::variant2string(sId, &var);
							DecodeTools::deleteSpaceChar(sId);

							if( count > 1)
								oss << ID_SEPARATOR ;

							oss << sId;
						}
					}
					else
						return false;
				}
			}
			m_vId.push_back(oss.str());
			oss.str("");
			tbl->MoveNext();
		}
	}
	else
		return false;

	std::string blockName = DEFAULT_BLOC_NAME_ADDRESS;
	m_blocData = Bloc(blockName, blockName, DEVIO_INPUT);
	// noms de colonnes deja récupérées auparavant
	columnVector vColumnInfos;
	tbl->GetColumnInfos(vColumnInfos);

	if( vColumnInfos.size() != 0 && vColumnInfos.size() != 0 && m_vId.size() !=0  )
	{
		for ( USHORT j=0; j<vColumnInfos.size(); ++j )
		{
			if( !vColumnInfos[j].bPrimaryKey )
			{
				for( USHORT i =0; i < m_vId.size(); ++i)
				{
					DevIO::kit::DiscoveredData devioData;
					if(m_vId.size()==1)
					{
						setData(devioData, m_vId[i], vColumnInfos[j],true);
						m_blocData.addDataToBlock(devioData);
					}
					else
					{
						setData(devioData, m_vId[i], vColumnInfos[j],false);
						m_blocData.addDataToBlock(devioData);				
					}
							
				}
			}
		}
		return true;
	}
	return false;
}

void ActionDiscovery::setData( DevIO::kit::DiscoveredData &devioData, std::string &id, ColumnInfos &columnInfos,BOOL OneLine)
{
	std::ostringstream oss;
	oss << columnInfos.columnName << SEPARATOR << id;
	if(OneLine)
	{		
		devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = columnInfos.columnName;
	}
	else
	{
		devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss.str();
	}

	devioData.setAddress( oss.str());
	devioData.setType( (e_DEVIO_Objects)columnInfos.usDevIOObjectType );
	devioData.sHeaderIO.usIOType = DEVIO_INPUT;
	devioData.sHeaderIO.ulPeriodicity = 0;
	devioData.setInfoFlags(DEVIO_NO_FLAG);

	if( columnInfos.usDevIOObjectType == DEVIO_DATA_ARRAY )
	{
		devioData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_BOOL;
		devioData.sElectricalValue.sBuffer.usLength = 0;
		devioData.sElectricalValue.sBuffer.usLengthMax = BUFFER_LENGTH_MAX*sizeof(BOOL);
	}
	else if( columnInfos.usDevIOObjectType == DEVIO_DATA_STRING )
	{
		devioData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		devioData.sElectricalValue.sBuffer.usLength = 0;
		devioData.sElectricalValue.sBuffer.usLengthMax = BUFFER_LENGTH_MAX*sizeof(USHORT);
	}
}

//*************** Historical Discovery *****************************************************************

bool ActionDiscovery::historical_site()
{
	// Excute Query SQL Liste Site
	m_table = TablePtr (new Table);
	std::string tableName = "file";
	if( !m_dataBase->isConnected() )
		return false;
	
	if( m_dataBase->OpenSchemaTable(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )//  Vérifier l'existence de la table file dans la base de données.
		return false;

	if( m_dataBase->GetNamePrimaryColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed) // Récupérer la premiere colonne de clé primaire.
		return false;
	
	if( m_dataBase->OpenSchemaColumnConfKerwin(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )// récupérer les noms & types de chaque colonne.
		return false;

	bool firstPass = true;
	std::string siteName = m_equipment.getAddress();
	std::string formatCmdTable = (boost::format("SELECT [file].n,[file].libelle FROM [file] INNER JOIN site ON site.n = [file].rsite WHERE site.libelle ='%1%' AND [file].lastcallstatus!='Correspondance fichier non trouvée'")%siteName).str();
	if( m_dataBase->Execute(formatCmdTable, *m_table,Interface::global().trace()) == DataBase::Failed )
		return false;
	
	columnVector vColumnInfos;
	m_table->GetColumnInfos(vColumnInfos);

	if(vColumnInfos.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(Site(%s) : no data found in table name[%s])")%siteName %tableName;
		return false;
	}

	while(!m_table->ISEOF())
	{		
		std::ostringstream oss;
		for (USHORT i = 0; i < vColumnInfos.size(); ++i)
		{
			if( firstPass)
			{
				if(!m_table->ISEOF())
				{
					firstPass = false;
					m_table->MoveFirst();
				}
				else
					return false;
			}
			std::string columnName  = vColumnInfos[i].columnName;
			if( vColumnInfos[i].bPrimaryKey)
			{
				_variant_t var;
				std::string sId;
				if(m_table->ISEOF())
					return false;
				
				if(m_table->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
				{
					return false;
				}
				else
				{
					DecodeTools::variant2string(sId, &var);
					DecodeTools::deleteSpaceChar(sId);
					oss << sId;
				}
				
				break;
			}
		}
		// Récupere la valeur libelle
		for (size_t i = 0; i < vColumnInfos.size(); i++)
		{	
			if( !vColumnInfos[i].bPrimaryKey && vColumnInfos[i].columnName=="libelle" )
			{
				std::string columnName  = vColumnInfos[i].columnName;
				_variant_t var;
				if(m_table->ISEOF())
					return false;
				
				if(m_table->Get(columnName,var,Interface::global().trace()) == DataBase::Success)
				{
					std::string libelle;
					std::string numsite = oss.str();
					DecodeTools::variant2string(libelle, &var);
					replaceAll(libelle, "-", "_");
					stringMap::iterator it = m_listeSite.find(numsite);
					if (it != m_listeSite.end())
						it->second = numsite;
					else
						m_listeSite.insert(stringMap_pair(numsite, numsite));
				}
				else
					return false;

				break;
			}
		}
		oss.str("");
		m_table->MoveNext(); 
	}
	
	if(m_listeSite.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(Site(%s) : no data found)")%siteName;
		return false;
	}

return true;
}
bool ActionDiscovery::historical_api()
{
	TablePtr table = TablePtr (new Table);
	std::string apiName = m_equipment.getAddress();
	std::string tableName="CONFIGURATION";
	if( !m_equipment.getDataBase()->isConnected())
		return false;
	
	if( m_equipment.getDataBase()->OpenSchemaTable(tableName, *table,Interface::global().trace()) == DataBase::Failed )//  Vérifier l'existence de la table CONFIGURATION dans la base de données.
		return false;
		
	if( m_equipment.getDataBase()->OpenSchemaColumn(tableName, *table,Interface::global().trace()) == DataBase::Failed )// récupérer les noms & types de chaque colonne.
		return false;
			
	bool firstPass = true;
	std::string formatCmdTable = (boost::format("SELECT * FROM %1% WHERE H_API ='%2%'")%tableName %apiName).str();
	if( m_equipment.getDataBase()->Execute(formatCmdTable, *table,Interface::global().trace()) == DataBase::Failed )
		return false;

	columnVector vColumnInfos;
	table->GetColumnInfos(vColumnInfos);

	if(vColumnInfos.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(Api(%s) : no data found in table name[%s])")%apiName %tableName;
		return false;
	}

	while(!table->ISEOF())
	{			
		std::ostringstream oss;
		for (USHORT i = 0; i < vColumnInfos.size(); ++i)
		{
			if( firstPass)
			{
				if(!table->ISEOF())
				{
					firstPass = false;
					table->MoveFirst();
				}
				else
					return false;
			}
			std::string columnName  = vColumnInfos[i].columnName;
			if( _stricmp(columnName.c_str(),"EVTCELLULE") == 0)
			{
				std::string sId;
				_variant_t var;
				if(table->ISEOF())
					return false;
				
				if(table->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
					return false;
				else
				{
					DecodeTools::variant2string(sId, &var);
					DecodeTools::deleteSpaceChar(sId);
					oss << sId;
				}

				break;
			}
		}

		// Récupere la valeur du mnemo
		std::string api=oss.str();
		std::string val;
		for (size_t i = 0; i < vColumnInfos.size(); i++)
		{	
			std::string columnName  = vColumnInfos[i].columnName;
			if(_stricmp(columnName.c_str(),"H_MNEMO") == 0)
			{
				_variant_t var;
				if(table->ISEOF())
					return false;
				
				if(table->Get(columnName,var,Interface::global().trace()) != DataBase::Success)	
					return false;
				else
					DecodeTools::variant2string(val, &var);	
				
				break;
			}
		}

		stringMap::iterator it = m_listeApi.find(api);
		if (it != m_listeApi.end())
			it->second = val;
		else
			m_listeApi.insert(stringMap_pair(api, val));

		oss.str("");
		table->MoveNext(); 
	}
	
	if(m_listeApi.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(Api(%s): no data found)")%apiName;
		return false;
	}
		

return true;
}
//************Historical Discovery/Table conf VOIE****************
bool ActionDiscovery::historical_voie()
{
	//Excute Query SQL Liste voie
	m_table = TablePtr (new Table);
	std::string tableName="voie";
	bool firstPass = true;
	std::vector<std::string> equiLib; 
	if( !m_dataBase->isConnected() )
		return false;
	
	if( m_dataBase->OpenSchemaTable(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )// Vérifier l'existence de la table voie dans la base de données.
		return false;
	
	if( m_dataBase->GetNamePrimaryColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed) // Récupérer la premiere colonne de clé primaire.
		return false;
	
	if( m_dataBase->OpenSchemaColumnConfKerwin(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )// récupérer les noms & types de chaque colonne.
		return false;
	
	for( stringMap::iterator jj=m_listeSite.begin(); jj!=m_listeSite.end(); ++jj)
	{
		std::string formatCmdTable = (boost::format("SELECT voie.n,voie.libelle FROM voie INNER JOIN filevoie ON voie.n = filevoie.rvoie INNER JOIN [file] ON [file].n = filevoie.rfile INNER JOIN site ON site.n = [file].rsite WHERE [file].n= '%1%'")%((*jj).first)).str();
		if( m_dataBase->Execute(formatCmdTable, *m_table,Interface::global().trace()) == DataBase::Failed )
			return false;
						
		columnVector vColumnInfos;
		m_table->GetColumnInfos(vColumnInfos);

		if(vColumnInfos.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(No data found in table name[%s])") %tableName;
			return false;
		}

		while(!m_table->ISEOF())
		{
			std::ostringstream oss;	  
			// récupérer l'ID .
			for (USHORT i = 0; i < vColumnInfos.size(); i++)
			{
				_variant_t var;
				if( firstPass)
				{
					if(!m_table->ISEOF())
					{
						firstPass = false;
						m_table->MoveFirst();
					}
					else
						return false;
				}
				std::string columnName  = vColumnInfos[i].columnName;
				if( vColumnInfos[i].bPrimaryKey)
				{
					std::string sId;
					if(m_table->ISEOF())
						return false;
					
					if(m_table->Get(columnName,var,Interface::global().trace()) != DataBase::Success)
					{
						return false;
					}
					else
					{
						DecodeTools::variant2string(sId, &var);
						DecodeTools::deleteSpaceChar(sId);
						oss << sId;
					}
					
					break;
				}
			}
			// Récupere la valeur libelle
			for (size_t i = 0; i < vColumnInfos.size(); i++)
			{	
				if( !vColumnInfos[i].bPrimaryKey && vColumnInfos[i].columnName=="libelle" )
				{
					std::string columnName  = vColumnInfos[i].columnName;
					_variant_t var;
					if(m_table->ISEOF())
						return false;
					
					if(m_table->Get(columnName,var,Interface::global().trace()) == DataBase::Success)
					{
						std::string libelle;
						std::string numvoie=oss.str();
						DecodeTools::variant2string(libelle, &var);
						int index =0;
						if(!equiLib.empty())
						{
							for (size_t i=0;i<equiLib.size();i++)
							{
								for (size_t i = 0; i < vColumnInfos.size(); i++)
								if( _stricmp ( libelle.c_str(),equiLib[i].c_str())==0)
								{	
									libelle = equiLib[i];
									index++;
								}
							}
						}

						if(index ==0)
						{
							equiLib.push_back(libelle);	
						}

						replaceAll(libelle, "-", "_");
						stringMap::iterator it = m_listeVoie.find(numvoie);
						if (it != m_listeVoie.end())
							it->second = libelle;
						else
							m_listeVoie.insert(stringMap_pair(numvoie, libelle));
					}
					else
						return false;
					
					break;
				}
			}
			oss.str("");
			m_table->MoveNext(); 
		}
	}

	if(m_listeVoie.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(No data found)");
		return false;
	}
	
	return true;
}
//**************Historical Discovery/Bloc de donnees ****************

bool ActionDiscovery::AddBlocDonnees_Histo()
{
	if( m_equipment.getDataBase()->isConnected())
	{
		std::string mode = Interface::global().getMode();
		if(mode == "Kerwin")
		{
			return donneesKerwin();
		}
		else if(mode == "Topkapi")
		{
			return donneesTopkapi();
		}
	}
		
return true;
}

bool ActionDiscovery::donneesKerwin()
{
	if(m_listeSite.empty() || m_listeVoie.empty())
		return true;

	for( stringMap::iterator jj=m_listeSite.begin(); jj!=m_listeSite.end(); ++jj)
	{
		std::string tablesuff=(*jj).first;
		std::string tablelibelle=(*jj).second;
		std::string tableName="";
		m_table = TablePtr (new Table);
	
		if(m_equipment.getDataBase()->GetTableNameKerwin(tableName,tablesuff,tablelibelle,*m_table,Interface::global().trace(),false)== DataBase::Failed)
			return false;
		
		if( m_equipment.getDataBase()->GetNamePrimaryColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed) 
			return false;

		if( m_equipment.getDataBase()->OpenSchemaColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )
			return false;
		
		std::string formatCmd = (boost::format("SELECT * FROM %1%") %tableName).str();
		if(m_equipment.getDataBase()->Execute(formatCmd, *m_table,Interface::global().trace()) == DataBase::Failed)
			return false;
								
		columnVector vColumnInfos;
		m_table->GetColumnInfos(vColumnInfos);

		if(vColumnInfos.empty())
			return false;
										
		for ( USHORT j=0; j<vColumnInfos.size(); ++j )
		{
			if( !vColumnInfos[j].bPrimaryKey && vColumnInfos[j].columnName!="DTUTC")
			{
				std::string columnName  = vColumnInfos[j].columnName;
				m_allColumnName[columnName] = columnName;
			}
		}
	}

	for( map<string,string>::iterator it=m_listeSite.begin(); it!=m_listeSite.end(); ++it)
	{ 
		std::string tablesuff=it->first;
		std::string tablelibelle=it->second;
		std::string tableName="";
		m_table = TablePtr (new Table);
		if(m_equipment.getDataBase()->GetTableNameKerwin(tableName,tablesuff,tablelibelle,*m_table,Interface::global().trace(),true)== DataBase::Failed)
			return false;
		
		if( m_equipment.getDataBase()->GetNamePrimaryColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed) 
			return false;

		if( m_equipment.getDataBase()->OpenSchemaColumn(tableName, *m_table,Interface::global().trace()) == DataBase::Failed )
			return false;

		std::string formatCmd = (boost::format("SELECT* FROM %1%") %tableName).str();
		if(m_equipment.getDataBase()->Execute(formatCmd, *m_table,Interface::global().trace()) == DataBase::Failed)
			return false;
					
		columnVector vColumnInfos;
		m_table->GetColumnInfos(vColumnInfos);

		if(vColumnInfos.empty())
			return false;

		//bloc données:
		std::string blockIH = tableName;
		DevIO::kit::DiscoveredBloc block_IH;
		block_IH[DEVIO_ID_PARAMETER_DESCRIPTION] =it->second;
		block_IH.setAddress( blockIH ); 
		block_IH.sHeaderIO.ulPeriodicity = 0;
		block_IH.sHeaderIO.usIOType = DEVIO_INPUT;
		DevIO::kit::DiscoveredHistorical discoHisto;
		discoHisto.setAddress( blockIH );
		discoHisto.setName(it->second+"_H");	
		DevIO::kit::DiscoveredHistoricalLink hlinkM;
		hlinkM.setBlocAddress(blockIH); 
		hlinkM.setInfoFlags(DEVIO_NO_FLAG);
					
		for ( USHORT j=0; j<vColumnInfos.size(); ++j )
		{
			if(!vColumnInfos[j].bPrimaryKey && vColumnInfos[j].columnName!="DTUTC")
			{
				boost::regex re("(^[a-zA-Z])([0-9]+)[_]([0-9]+)");
				boost::regex reg("(^[a-zA-Z])([0-9]+)");
				boost::smatch mr,mrg;
				if (boost::regex_search(vColumnInfos[j].columnName, mr, re ))
				{
					for( stringMap::iterator ii=m_listeVoie.begin(); ii!=m_listeVoie.end(); ++ii)
					{
						std::string c_1 = (boost::format("%1%%2%_1") %(mr.str(1)) %(ii->first)).str();
						std::string c_2 = (boost::format("%1%%2%_2") %(mr.str(1)) %(ii->first)).str();
						std::string c_3 = (boost::format("%1%%2%_3") %(mr.str(1)) %(ii->first)).str();
						std::string c_4 = (boost::format("%1%%2%_4") %(mr.str(1)) %(ii->first)).str();
						std::string c_5 = (boost::format("%1%%2%_5") %(mr.str(1)) %(ii->first)).str();
						std::string c_6 = (boost::format("%1%%2%_6") %(mr.str(1)) %(ii->first)).str();
						std::string c_7 = (boost::format("%1%%2%_7") %(mr.str(1)) %(ii->first)).str();
						std::string c_8 = (boost::format("%1%%2%_8") %(mr.str(1)) %(ii->first)).str();

						if (m_allColumnName[c_1] !="" && m_allColumnName[c_2] !="" && m_allColumnName[c_3] !="")
						{
							if(vColumnInfos[j].columnName==c_3)
							{
								std::string keyval =(boost::format("%1%%2%") %(mr.str(1)) %(ii->first)).str();
								if(m_allColumnName[keyval] == "") 
								{
									{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
									
									hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ii->second;
									hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
									hlinkM.setDataAddress( vColumnInfos[j].columnName );
									discoHisto.add( hlinkM );
								}	
							}
						}
						else if(m_allColumnName[c_1] !="" && m_allColumnName[c_2] !="" && m_allColumnName[c_3] =="")
						{
							if(vColumnInfos[j].columnName==c_2)
							{
								std::string keyval =(boost::format("%1%%2%") %(mr.str(1)) %(ii->first)).str();
								if(m_allColumnName[keyval] == "") 
								{
									{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
									
									hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ii->second;
									hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
									hlinkM.setDataAddress( vColumnInfos[j].columnName );
									discoHisto.add( hlinkM );
								}	
							}
						}
						else if(m_allColumnName[c_1] !="" && m_allColumnName[c_2] =="" && m_allColumnName[c_3] =="")
						{
							if(vColumnInfos[j].columnName==c_1)
							{
								std::string keyval =(boost::format("%1%%2%") %(mr.str(1)) %(ii->first)).str();
								if(m_allColumnName[keyval] == "") 
								{
									{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
									
									hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ii->second;
									hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
									hlinkM.setDataAddress( vColumnInfos[j].columnName );
									discoHisto.add( hlinkM );
								}
							}
						}
						else if(m_allColumnName[c_4] !="" && m_allColumnName[c_5] !="" && m_allColumnName[c_6] !="" && 
							m_allColumnName[c_7] !="" && m_allColumnName[c_8] !="")					
						{
							if(vColumnInfos[j].columnName== c_4)
							{
								std::string keyval =(boost::format("%1%%2%") %(mr.str(1)) %(ii->first)).str();
								if(m_allColumnName[keyval] == "") 
								{
									{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
									
									hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = (*ii).second;
									hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
									hlinkM.setDataAddress( vColumnInfos[j].columnName );
									discoHisto.add( hlinkM );
								}
							}
						}
						else if(vColumnInfos[j].columnName==(boost::format("%1%%2%_%3%") %(mr.str(1)) %(ii->first) %(mr.str(3))).str())
						{
							{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
							
							hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ii->second;
							hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
							hlinkM.setDataAddress( vColumnInfos[j].columnName );
							discoHisto.add( hlinkM );
						}
					}
				}
				else if(boost::regex_search(vColumnInfos[j].columnName, mrg, reg ))
				{
					for( stringMap::iterator ii=m_listeVoie.begin(); ii!=m_listeVoie.end(); ++ii)
					{
						if(vColumnInfos[j].columnName==(boost::format("%1%%2%") %(mrg.str(1)) %(ii->first)).str())
						{
							{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,ii->second,vColumnInfos[j].columnName,(e_DEVIO_Objects)vColumnInfos[j].usDevIOObjectType, DEVIO_INPUT, d); }
							
							hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ii->second;
							hlinkM.setDataLinkAddress( vColumnInfos[j].columnName );
							hlinkM.setDataAddress( vColumnInfos[j].columnName );
							discoHisto.add( hlinkM );
						}

					}				
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Invalid column name (%s)")%vColumnInfos[j].columnName ;				
				}
			}
		}
		if(!discoHisto.empty()&& !block_IH.empty())
		{
			m_blocDesc.push_back(block_IH);
			m_histoDesc.push_back(discoHisto );
		}		
	}
return true;
}

bool ActionDiscovery::donneesTopkapi()
{
	//bloc données:
	std::string blockIH = "DT";
	DevIO::kit::DiscoveredBloc block_IH;
	block_IH[DEVIO_ID_PARAMETER_DESCRIPTION] =blockIH;
	block_IH.setAddress( blockIH ); 
	block_IH.sHeaderIO.ulPeriodicity = 0;
	block_IH.sHeaderIO.usIOType = DEVIO_INPUT;

	if(!Interface::global().nhisto())
	{
		DevIO::kit::DiscoveredHistorical discoHisto;
		discoHisto.setAddress( blockIH );
		discoHisto.setName(blockIH+"_H");	
		DevIO::kit::DiscoveredHistoricalLink hlinkM;
		hlinkM.setBlocAddress(blockIH); 
		hlinkM.setInfoFlags(DEVIO_NO_FLAG);

		for( stringMap::iterator jj=m_listeApi.begin(); jj!=m_listeApi.end(); ++jj)
		{
			
			{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,jj->second,jj->first,DEVIO_DATA_FLOAT, DEVIO_INPUT, d); }
												
			hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = jj->second;
			hlinkM.setDataLinkAddress( jj->first );
			hlinkM.setDataAddress( jj->first);
			discoHisto.add( hlinkM );
		
		}

		if(!discoHisto.empty()&& !block_IH.empty())
		{
			m_blocDesc.push_back(block_IH);
			m_histoDesc.push_back(discoHisto );
		}
	}
	else
	{
		for( stringMap::iterator jj=m_listeApi.begin(); jj!=m_listeApi.end(); ++jj)
		{
		
			{DevIO::kit::DiscoveredData d; addDataToBlockH( block_IH,jj->second,jj->first,DEVIO_DATA_FLOAT, DEVIO_INPUT, d); }
											
			DevIO::kit::DiscoveredHistorical discoHisto;
			discoHisto.setAddress(jj->first + "_H");
			discoHisto.setName(jj->first + "_H");
			DevIO::kit::DiscoveredHistoricalLink hlinkM;
			hlinkM.setBlocAddress(blockIH); 
			hlinkM.setInfoFlags(DEVIO_NO_FLAG);
			hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = jj->second;
			hlinkM.setDataLinkAddress( jj->first );
			hlinkM.setDataAddress( jj->first);
	

			discoHisto.add( hlinkM );	
			m_histoDesc.push_back(discoHisto );
	
		}

		if(!block_IH.empty())
			m_blocDesc.push_back(block_IH);
	}

return true;
}

void ActionDiscovery::addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo, std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d)
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = 0;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = mnemo;
	devioData.setInfoFlags(DEVIO_NO_FLAG);
	devioBloc.add( devioData );

}

bool ActionDiscovery::connectDataBaseConf()
{
	std::string password = m_equipment.getpasswordBase64();
	std::string user = m_equipment.getUser();
	std::string catConf = Interface::global().getCatConf();
	std::string formatCnn;
	std::string sPwd;
	char pwd[256];
	if (DevIOKitUnscrambleText64(password.c_str(), pwd, 256) == DEVIO_OK)
		sPwd = pwd;
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password Error");
		return false;
	}
	std::string ValAuth	=Interface::global().getAuth();
	if(ValAuth =="Sql")
	{
		if( catConf != "" )
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Initial Catalog=%3%; Data Source=%4%")% 
						Interface::global().getProvider() %
						user %
						catConf %
						Interface::global().getSource() ).str();
		}
		else
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Data Source=%3%")% 
						Interface::global().getProvider() %
						user %
						Interface::global().getSource() ).str();
		}
	}
	else if(ValAuth =="Win")
	{
		if( catConf != "" )
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;Initial Catalog=%2%;Data Source=%3%;Integrated Security=SSPI")% 
						Interface::global().getProvider() %
						catConf %
						Interface::global().getSource() ).str();
		}
		else
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;Data Source=%2%;Integrated Security=SSPI")% 
						Interface::global().getProvider() %
						Interface::global().getSource() ).str();
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Authentication mode missing or incorrect");
		return false;
	}

	m_dataBase = DataBasePtr (new DataBase);

	if( m_dataBase->Open(user,sPwd, formatCnn, Interface::global().connectionTimeout()) == DataBase::Success )
	{
		if( m_dataBase->isConnected() )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(The configuration database is connected)" );
			return true;
		}
	}
	return false;
}

void ActionDiscovery::replaceAll(std::string& str, const std::string& from, const std::string& to) 
{
    if(from.empty())
        return;
    size_t start_pos = 0;
    while((start_pos = str.find(from, start_pos)) != std::string::npos) 
	{
        str.replace(start_pos, from.length(), to);
        start_pos += to.length(); 
    }
}                                                                                                                                                                                                                                     

} }

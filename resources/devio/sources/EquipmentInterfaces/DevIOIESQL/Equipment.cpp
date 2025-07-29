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
   #pragma warning( disable : 4251 4786 4275 4503 )
#endif

#include "Interface.h"
#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "EventTimerEquipment.h"
#include "DevIOKitScrambleText.h"

using namespace std;

namespace DevIO { namespace IESQL {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return ;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	:id(aId)
	, m_connected(false)
	, m_wantToStop(false)
	, m_address(aId.equipmentAddress)
	, m_tableName("")
	, m_id("")
	, m_cmd("")
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
{
	m_timer.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::Equipment(const EquipmentId & aId, string separateur, string finTrame, bool checkSum, 
						 string adrEntete, string requeteEmise, string requeteEnAttente)					
	: id(aId)
	, m_connected(false)
	, m_wantToStop(false)
	, m_address(aId.equipmentAddress)
	, m_tableName("")
	, m_id("")
	, m_cmd("")
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
{
	m_timer.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	m_timer.stop();

	if ( m_inactivityTimer )
		delete m_inactivityTimer;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

bool Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;
	std::string mode =Interface::global().getMode();

	m_passwordBase64 = (PSZ)connectRequest->sEquipment[0].aucPassword;
	m_user = (PSZ)connectRequest->sEquipment[0].aucUser;

	if (mode == "Kerwin" || mode == "Topkapi" || mode == "Total")
		return true;

	Interface::global().parameters[ Interface::ParamEqTabN ].in( m_equipmentParameters.c_str() ).getValue( m_tableName );
	if( m_tableName != "" && m_tableName.length() <= 40)
	{
		Interface::global().parameters[ Interface::ParamEqId ].in( m_equipmentParameters.c_str() ).getValue( m_id);
		return true;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setEquipmentParameters:: table Name Size Eroor !!");

	return false;
}

Action::Result Equipment::connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_dataBase.reset(new DataBase);
	m_table.reset(new Table);
	std::string sPwd;
	char pwd[256];
	if (DevIOKitUnscrambleText64(m_passwordBase64.c_str(), pwd, 256) == DEVIO_OK)
		sPwd = pwd;
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password unscramble Error");
#ifdef _DEBUG
		sPwd = m_passwordBase64;
#else
		return Action::Failed;
#endif
	}

	std::string mode    =Interface::global().getMode();
	std::string valAuth	=Interface::global().getAuth();

	//char CnnStr2[200]="Provider=SQLOLEDB.1;Persist Security Info=False;User ID=Hello;Initial Catalog=master;Data Source=ABDELLATIF-PC\\SQLEXPRESS" ;
	std::string formatCnn;
	if (valAuth == "Sql")
	{
		if(_stricmp(Interface::global().getType().c_str(),"POSTGRESQL") == 0 && !Interface::global().getPort().empty())
		{	
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Initial Catalog=%3%;Data Source=%4%;Port=%5%")% 
						Interface::global().getProvider() %
						m_user %
						Interface::global().getCatalog() %
						Interface::global().getSource() %
						Interface::global().getPort()).str();
		}
		else if(Interface::global().getCatalog() != "")
		{	
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Initial Catalog=%3%;Data Source=%4%")% 
										Interface::global().getProvider() %
										m_user %
										Interface::global().getCatalog() %
										Interface::global().getSource() ).str();
		}
		else
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Data Source=%3%")% 
						Interface::global().getProvider() %
						m_user %
						Interface::global().getSource() ).str();
		}
	}
	else if (valAuth == "Win")
	{
		if(_stricmp(Interface::global().getType().c_str(),"POSTGRESQL") == 0 && !Interface::global().getPort().empty())
		{	
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;User ID=%2%;Initial Catalog=%3%;Data Source=%4%;Port=%5%;Integrated Security=SSPI")% 
						Interface::global().getProvider() %
						m_user %
						Interface::global().getCatalog() %
						Interface::global().getSource() %
						Interface::global().getPort()).str();
		}
		else if( Interface::global().getCatalog() != "" )
		{
			formatCnn = (boost::format	("Provider=%1%;Persist Security Info=False;Initial Catalog=%2%;Data Source=%3%;Integrated Security=SSPI")% 
										Interface::global().getProvider() %
										Interface::global().getCatalog() %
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
	}

	if(m_dataBase->Open(m_user, sPwd, formatCnn, Interface::global().connectionTimeout()) == DataBase::Success )
	{
		if( m_dataBase->isConnected())
		{
			if (mode == "Kerwin" || mode == "Topkapi")
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(The historical database is connected)" );
				connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				m_connected = true;
				return Action::Completed;
			}
			else if (mode == "Total") 
			{
				if (m_dataBase->OpenSchemaTable("CONNECTION_ANSWERS", *m_table, true) == DataBase::Failed ||
					m_dataBase->OpenSchemaColumn("CONNECTION_ANSWERS", *m_table, true) == DataBase::Failed )
				{
					connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					m_connected = false;
					return Action::Failed;

				}

				m_table_out_list.reset(new Table);
				if (m_dataBase->OpenSchemaTable("OUT_LIST", *m_table_out_list, true) == DataBase::Failed ||
					m_dataBase->OpenSchemaColumn("OUT_LIST", *m_table_out_list, true) == DataBase::Failed )
				{
					connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					m_connected = false;
					return Action::Failed;

				}

				m_tableWrite.reset(new Table);
				if (m_dataBase->OpenSchemaTable("CONNECTION_REQUESTS", *m_tableWrite, true) == DataBase::Failed ||
					m_dataBase->OpenSchemaColumn("CONNECTION_REQUESTS", *m_tableWrite, true) == DataBase::Failed)
				{
					connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					m_connected = false;
					return Action::Failed;
				}

				m_tableWrite_in_list.reset(new Table);
				if (m_dataBase->OpenSchemaTable("IN_LIST", *m_tableWrite_in_list, true) == DataBase::Failed ||
					m_dataBase->OpenSchemaColumn("IN_LIST", *m_tableWrite_in_list, true) == DataBase::Failed)
				{
					connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					m_connected = false;
					return Action::Failed;
				}
			
				connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				m_connected = true;
				return Action::Completed;	
			}
			else
			{
				setTableParameters();	
				if( m_dataBase->OpenSchemaTable(m_tableName, *m_table, true) != DataBase::Failed )// récupérer les noms & types de chaque colonne
				{
					if( m_dataBase->GetNamePrimaryColumn(m_tableName, *m_table, true) != DataBase::Failed) // Récupérer la premiere colonne de clé primaire
					{
						if( m_dataBase->OpenSchemaColumn(m_tableName, *m_table, true) != DataBase::Failed )// récupérer les noms & types de chaque colonne
						{			
							if( m_id.length() == 0 )
							{ 			
								m_cmd = (boost::format	("SELECT* FROM %1%") %m_tableName).str();
								connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
								m_connected = true;
								return Action::Completed;
							}
							else if( getIdFromAddress() )
							{
								stringVector vPrimaryColumnVal;
								stringVector vPrimaryColumn;
								m_table->getPrimaryColumnsVal(vPrimaryColumnVal);
								m_table->getPrimaryColumnsName(vPrimaryColumn);

								if( DecodeTools::compareVectors(m_vPrimaryColumnName, vPrimaryColumn) ) //Comparer les noms des colonnes primaires de la table à celles entrées en paramètres
								{
									if( vPrimaryColumnVal.size() == vPrimaryColumn.size() ) 
									{
										std::ostringstream oss;
										columnVector vColumnInfos;
										m_table->GetColumnInfos(vColumnInfos);
								
										for( int i = 0; i<vPrimaryColumnVal.size(); ++i)
										{
											if( i!= 0 )
												oss << " AND ";

											for (USHORT j = 0; j < vColumnInfos.size(); ++j)
											{
												if( vColumnInfos[j].bPrimaryKey && vPrimaryColumn[i] == vColumnInfos[j].columnName )
												{
													if( vColumnInfos[j].usDevIOObjectType == DEVIO_DATA_CHAR ||
														vColumnInfos[j].usDevIOObjectType == DEVIO_DATA_UCHAR ||
														vColumnInfos[j].usDevIOObjectType == DEVIO_DATA_STRING )
													{
														oss << vPrimaryColumn[i];
														oss << "=";
														oss << "'";
														oss << vPrimaryColumnVal[i];
														oss << "'";
													}
													else
													{
														oss << vPrimaryColumn[i];
														oss << "=";
														oss << vPrimaryColumnVal[i];
													}
												}
											}
										}

										m_cmd = (boost::format	("SELECT* FROM %1% WHERE %2% ") %m_tableName %oss.str()).str();

										if( m_dataBase->Execute(m_cmd, *m_table, true) != DataBase::Failed )
										{
											connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
											m_connected = true;
											return Action::Completed;
										}
									}
									else
									{
										DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n IDs Parameters number dont match with IDs number in Identification step");
										connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
										m_connected = false;
										return Action::Failed;
									}
								}
							}
						}
					}
				}
			}
		}
	}	
	
	connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_connected = false;
	return Action::Failed;
}

bool Equipment::connected()
{
	if( m_dataBase->isConnected() )
		return m_connected;

	return false;
}

void Equipment::setConnected(bool connected, bool stop)
{
	m_connected = connected;

	if ( m_connected )
		startInactivityTimer();
	else
		stopInactivityTimer();
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	m_wantToStop = true;
}

void Equipment::startInactivityTimer()
{
	if ( m_inactivityTimeout != 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d s of inactivity in Equipment(%s)")
			% m_inactivityTimeout
			% id;

		if ( !m_inactivityTimer )
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if ( m_inactivityTimer )
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipmentInactivity( id, event ));
}

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}

	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipmentInactivity & event)
{
	unsollicitedDisconnect();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timer.start(delay);
}

bool Equipment::isRunning()
{
	return m_timer.isRunning();
}

void Equipment::stopTimer()
{
	m_timer.stop();

	startInactivityTimer();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );	
}


void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				//m_actions.front()->doStart();
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::setEquipmentAdress( PUCHAR  pszAddress )
{
	m_address = (PCSTR)pszAddress;
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timer )) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::setTableParameters()
{
	m_table->setTableName(m_tableName);
	
	if( m_id.length() != 0 )
	{
		DecodeTools::tokenize( m_vPrimaryColumnName, m_id, ID_SEPARATOR );
	}
}

bool Equipment::getIdFromAddress()
{
	std::string sId;
	size_t found = m_address.find(m_tableName);

	if( found != std::string::npos )
	{
		sId = m_address.substr(found + m_tableName.length());

		size_t found = sId.find_first_of(SEPARATOR);
		
		if( found != std::string::npos )
		{
			sId = sId.substr(found+1);

			stringVector vPrimaryColumnsVal;
			DecodeTools::tokenize( vPrimaryColumnsVal, sId, ID_SEPARATOR );
			m_table->setPrimaryColumnsVal(vPrimaryColumnsVal);
			return true;
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getIdFromAddress:: Ids or table Name not found !!!");
	return false;
}


} }

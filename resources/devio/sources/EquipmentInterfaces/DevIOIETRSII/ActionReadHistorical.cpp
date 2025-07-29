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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionReadHistorical.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include <boost/tokenizer.hpp>
#include <iostream>
#include <string>
#include "AdressTrsii.h"

namespace DevIO { namespace TrsIIIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: ActionTRSII( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_secondPass( true )
	, m_firstPass(true)
	, m_bindex(false)
	, m_adress("")
	, m_block("")
	, m_recentDateJ("")
	, m_recentIndexJ("")
	, m_indice(0)
	, m_adresse("")

{
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{	
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( !getParameters() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

    // Debut Historique
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	std::string Address((PCHAR)m_historicalRequest->sHistorical.aucDirFileEquipment);
	std::string numTrace;

	if(Interface::global().isWit()) //Adressage Wit
	{
		if(Address == ADR_BLOC_J_WIT)
		{
			m_adresse = ADR_JOURNAL_H;
		}
		else if (Address.rfind(ADR_BLOC_T_WIT) != std::string::npos)
		{
			m_adresse = ADR_TRACE_H;
			numTrace = Address.substr(Address.rfind("/")+1);
		}
		else if (Address.rfind(ADR_BLOC_TRACE_WIT) != std::string::npos)
		{
			m_adresse = ADR_TRACE_H;
			numTrace = Address.substr(Address.rfind("/")+1);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Historical WIT Adress")
				% m_equipment.id;
			setState( DEVIO_BAD_CONFIG );
			return Failed;
		}
	}
	else
	{
		if (Address.rfind(ADR_TRACE_H) != std::string::npos)
		{
			m_adresse = ADR_TRACE_H;
			numTrace = Address.substr(Address.find("_")+1); // "Trace_56" ===> numTrace = 56 
		}
		else if (Address == ADR_JOURNAL_H)
		{
			m_adresse = ADR_JOURNAL_H;
		}
		else if (Address == ADR_MESURE_H)
		{
			m_adresse = ADR_MESURE_H;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Historical TRSII Adress")
				% m_equipment.id;
			setState( DEVIO_BAD_CONFIG );
			return Failed;
		}
	}
	// ********* TRACE  ********************
	if( m_adresse == ADR_TRACE_H  )
	{
		std::istringstream iss(numTrace);
		iss >> m_numTrace;
		if(m_equipment.getTypeEquipement()== EQU_FORCE)
		{
			return StartSubActionTrace(m_equipment, m_numTrace, false);  // envoie de la requéte T? / numTrace /
		}
		else
		{
			return StartSubActionT(m_equipment, m_numTrace);  // envoie de la requéte T? / numTrace /
		}
	}
	//************* JOURNAL **********
	else if( m_adresse == ADR_JOURNAL_H )
	{
		if(Jsupported() == true)
		{
			if ( loadRecentDate().empty() )
			{
				m_firstPass=false;
				return StartSubActionJ(m_equipment,"",m_bindex);   //1 ere requete J? /  (m_bindex == False au début et 
			}
			else 
			{
				m_firstPass=false;
				m_secondPass=false;
				return StartSubActionJ(m_equipment,loadRecentDate(),m_bindex);  // ou si on a une date sauvegardée 2 eme requete << J? / date /  >>
			}
		}
		
		else if(m_equipment.getTypeEquipement()== EQU_CLIP || m_equipment.getTypeEquipement()== EQU_FORCE)
		{
			return StartSubActionEven(m_equipment,m_equipment.getDirectionNumber());
		}

		else if(m_equipment.getTypeEquipement()== EQU_DOMINNO && m_equipment.getDirectionNumber()!=0)
		{
			return StartSubActionEven(m_equipment,m_equipment.getDirectionNumber());
		}

		else if(m_equipment.getTypeEquipement()== EQU_DOMINNO && m_equipment.getDirectionNumber()==0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Phone Number for DOMINNO JOURNAL")
				% m_equipment.id;
			setState( DEVIO_BAD_CONFIG );
			return Failed;
		}	
	}
	// ********** MESURE DOMINNO ******************
	else if(m_adresse == ADR_MESURE_H && m_equipment.getTypeEquipement()== EQU_DOMINNO)  // ACQUIS ? pour DOMINNO Seulement
	{
		return StartSubActionAcquis( m_equipment);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad historical address")
		% m_equipment.id;
		setState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	return Failed;
}

// *******************************     ******************************************
Action::Result ActionReadHistorical::processEvent(const EventEndSubAction & event)
{
	Action::Result res;

	if ( event.result == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n End of Read-History with error");
		setState(DEVIO_NO_OK);
		return Failed;
	}

	//******* ACQUIS ? ******* 
	if(m_actionAcquis.get())
	{
		if(event.result == Completed && m_actionAcquis->checkFinAcquis() )
		{
			m_actionAcquis.reset();
			setState(DEVIO_OK);
			return Completed;
		}
		else if(event.result == Completed && !m_actionAcquis->checkFinAcquis()) 
		{
			res = setHistoriqueMesure(m_actionAcquis->getDataAcq()); // Record MESURE
			m_actionAcquis.reset();

			if( res == Completed)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n setHistoriqueMesure() ok");
				return StartSubActionAcquisAcq( m_equipment);
			}	
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setHistoriqueMesure() ko");
				return Failed;
			}
		}
	}
	//******* ACQUIS! ******
	if(m_actionAcquisAcq.get())
	{
		m_actionAcquisAcq.reset();
		return StartSubActionAcquis( m_equipment);
	}
	//******* Ack with J? ******
	if (m_actionAckJ.get())
	{
		m_actionAckJ.reset();
		setState(DEVIO_OK);   // Stop History
		return Completed;
	}
	//******* J? ********
	if(m_actionJ.get())
	{
		if(event.result == Completed && m_actionJ->checkFinJ()) 
		{
			m_actionJ.reset();      // On sauvegarde la derniére date
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n End of Read-History with success");
			if (m_recentIndexJ == "")
			{
				setState(DEVIO_OK);   // Stop History
				return Completed;
			}

			//envoit de l'acquittement J
			return StartSubActionAckJ(m_equipment, m_recentIndexJ);
		}
		else if (event.result == Completed && ! m_actionJ->checkFinJ()) // On a pas finit la lecture de tous les évenements ==> on envoie encore la requete J
		{
			m_recentIndexJ = m_actionJ->getRecentIndexJ();
			saveRecentDate(m_actionJ->getRecentDateJ());// Sauvegarde la date de l'evenement le plus récent
			res=setHistoriqueJ(m_actionJ->getDataJ());
			m_actionJ.reset();

			if( res == Completed)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n setHistorique ok");
			}
			else if( res == Failed )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setHistorique ko");
			}
			
			if( loadRecentDate().empty())// Si la date n'existe pas ===> on envoie "J?"
			{
				return StartSubActionJ(m_equipment,"", m_bindex);
			}
			else if ( !m_secondPass)	//3 éme requéte 
			{
				if ( !m_bindex)
				{	
					m_bindex=true;
					return StartSubActionJ(m_equipment,m_recentIndexJ,m_bindex); // J? / numIndex /
				}
				else
				{
					return StartSubActionJ(m_equipment,m_recentIndexJ,m_bindex); //J? / numIndex / 10 évenements suivants /
				}		
			}
			else if ( m_secondPass)																// 2 éme requéte 
			{
				m_secondPass=false;
				return StartSubActionJ(m_equipment,loadRecentDate(),m_bindex);			//J? / Date(aaaammjjhhmmss) /
			}
		}
	}

	//**** T? ********
	if ( m_actionT.get())
	{
		res=setHistoriqueTrace(m_actionT->getDataT());
		
		if( res == Completed)
		{
			saveRecentDate(m_actionT->getDataT().getRecentDate());   // :: Sauvegarde de la date la plus récente de T?
			setState(DEVIO_OK);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n End of Read-History with success");
			return Completed;
		}	
		else
		{
			setState(DEVIO_NO_OK);  //: Stop History
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n End of Read-History with error");
			return Failed;
		}

		m_actionT.reset();
	}

	//**** TRACE? *****
	if ( m_actionTrace.get())
	{
		res=setHistoriqueTrace(m_actionTrace->getDataTrace());

		if( res == Completed)
		{
			saveRecentDate(m_actionTrace->getDataTrace().getRecentDate());   // :: Sauvegarde de la date la plus récente de T?
			setState(DEVIO_OK);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n End of Read-History with success");
			return Completed;
		}	
		else
		{
			setState(DEVIO_NO_OK);  //: Stop History
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n End of Read-History with error");
			return Failed;
		}
		m_actionTrace.reset();
	}

	//**** EVEN? *****
	if(m_actionEven.get())
	{
		if (m_actionEven->CheckEvenFin())
		{
			setState(DEVIO_OK);
			return Completed;
		}
		else if(!m_actionEven->CheckEvenFin())
		{
			res = setHistorique(m_actionEven->getDataEven());

			if( res == Completed)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n setHistorique ok");
			}
		
			else if( res == Failed )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setHistorique ko");
			}

			m_actionEven.reset();
			return StartSubActionEvenAcq(m_equipment, m_equipment.getDirectionNumber());
		}
	}

	//***** EVEN! Acquit ******
	if( m_actionEvenAcq.get())
	{
		m_actionEvenAcq.reset();	
		return StartSubActionEven(m_equipment,m_equipment.getDirectionNumber());
	}

	return Failed;	
}

//************************************** Le Record de la requéte ""T?" et "TRACE?" **********************************************************
Action::Result ActionReadHistorical::setHistoriqueTrace(DataTp &data)
{
	_DEVIO_HISTO_RECORD sRecord;
	USHORT usErreur;

	std::map<time_t, std::string> list = data.getListSamples();
	std::map<time_t, std::string>::iterator it;

	if (rechercheDataTrace( m_historicalRequest, data.getAdrTp())) // Docoder l'adresse et le bloc
	{
		if( getUlTime(data.getRecentDate()) > getUlTime(loadRecentDate2()))  // Si la	date la plus récente > la date sauvegaredée dans IEcontext ====> On fait RECORD sinon On fait rien
		{	
			for (it = list.begin(); it != list.end(); ++it)  // On parcours la MAP Date ===> Valeur de chaque échantillon
			{	
				if ( (*it).first <= getUlTime(data.getRecentDate()) && (*it).first > getUlTime(loadRecentDate2())) // On fait le RECORD pour les échantillons dont la date est > DateIEcontext ET < RecentDate
				{
					double val(1); std::string v;
					v=(*it).second;  
					
					if( v == "I")   // pour les valeurs boléénnes "I" pour "Inactif" et "A" pour "Actif" (Requete TRACE)
						v="0";
					else if (v=="A")
						v="1";

					if (v.find(",") != std::string::npos)
					{
						v[v.find(",")] = '.';    // REmplacer la ", " par un "."
					}
					val= atof(v.c_str());    // Valeur de l'echantillon

					memset(&sRecord,0,sizeof(sRecord));

					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
					sRecord.sTime.ulTimeT = static_cast<ULONG>((*it).first) ; // Date de l'échantillon en Ultime
					sRecord.sTime.usMs = 0;

					if(sRecord.sTime.ulTimeT == 0)
					{
						usErreur = DEVIO_BAD_PARAMETERS;
					}

					sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());							
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
					DevIoDouble2Value((e_DEVIO_IOType)m_historicalRequest->sObject[m_indice].usType, (double)val ,&sRecord.sValue);
					
					if(data.getEtatTp() == "M")
					{	// 1 pour en marche
						sRecord.usFreeState = 1;
					}
					else
					{	// 0 pour en arret
						sRecord.usFreeState = 0;
					}
					// Etat Devio
					sRecord.usState = DEVIO_OK;

					usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
				}
				else
				{
					usErreur=DEVIO_NO_BD_REFRESH;
					//DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DEVIO_NO_BD_REFRESH");
				}
			}

			return Completed;		
		}
		else
		{
			usErreur=DEVIO_NO_BD_REFRESH;
			//DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DEVIO_NO_BD_REFRESH");
			return Completed;
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Data not found");
	return Failed;

}
//********************************* Record de l historique de "J" ***********************************************************************
Action::Result ActionReadHistorical::setHistoriqueJ(std::list<DataJ> & ldataJ)
{
	USHORT usErreur=DEVIO_OK;
	bool bFind = false;
	
	std::list<DataJ>::iterator it;
	it = ldataJ.begin();
	if( it == ldataJ.end() )
	{
		return Failed;
	}

	for( it=ldataJ.begin(); it!=ldataJ.end(); ++it)
	{
		DataJ dataj = (*it);
		_DEVIO_HISTO_RECORD sRecord;
		memset(&sRecord,0,sizeof(sRecord));
		sRecord.usState = DEVIO_OK;
		sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;			
		sRecord.sTime.ulTimeT = getUlTime( dataj.getDateReqJ() );
		sRecord.sTime.usMs = 0;

		if(sRecord.sTime.ulTimeT == 0)
		{
			usErreur = DEVIO_BAD_PARAMETERS;
		}

		if ( rechercheData(m_historicalRequest, dataj.getNumRess()) && (usErreur == DEVIO_OK))
		{
			bFind = true;	
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
			sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
			
			if (m_historicalRequest->sObject[m_indice].usType != DEVIO_DATA_BOOL)
			{
				DevIoDouble2Value((e_DEVIO_IOType)sRecord.usObjectType, dataj.getVal(), &sRecord.sValue);
			}
			else
			{
				sRecord.sValue.b = dataj.StatutCodeJ(dataj.getCodeStatut());
			}

			usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			
		}
			
		/// Set MinVal dans le Record
		if(usErreur == DEVIO_OK)
		{
			std::string adressMin;
			std::ostringstream oss;
			oss << dataj.getNumRess() << "_" <<"min" ;
			adressMin = oss.str();

			if(rechercheData(m_historicalRequest, adressMin))
			{
				bFind=true;
				strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
				sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

				if(dataj.getCodeStatut().c_str()[0] == '-')
					sRecord.sValue.b = true;
				else
					sRecord.sValue.b = dataj.SetMinVal(dataj.getCodeStatut(),dataj.getEtatRess(), dataj.getAttribut());
					
				usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
		//Set MaxVal dans le Record
		if(usErreur == DEVIO_OK)
		{
			std::string adressMax;
			std::ostringstream oss;
			oss << dataj.getNumRess() << "_" <<"max" ;
			adressMax = oss.str();

			if(rechercheData(m_historicalRequest, adressMax))
			{
				bFind=true;
				strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
				sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	
				
				if(dataj.getCodeStatut().c_str()[0] == '+')
				{
					sRecord.sValue.b = true;
				}
				else
				{
					sRecord.sValue.b = dataj.SetMaxVal(dataj.getCodeStatut(),dataj.getEtatRess(), dataj.getAttribut());
				}
				
				usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}

		if(bFind)
		{

			if(usErreur != DEVIO_OK)
				return Failed;	
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Data (%s) not found") %dataj.getNumRess();
		}
	}

	return Completed;
}

//***************************************  Record Historique pour EVEN  ******************************************************
Action::Result ActionReadHistorical::setHistorique(DataMap &dataEven)
{
	_DEVIO_HISTO_RECORD sRecord;
	USHORT usErreur=DEVIO_OK;
	bool bFind = false;
	DataMap::iterator it;

	it = dataEven.begin();

	if( it == dataEven.end() )
	{
		return Failed;
	}

	Data data = (*it).second;
	(*it).second.clear();

	memset(&sRecord,0,sizeof(sRecord));
				
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	
	sRecord.sTime.ulTimeT = getUlTime( data.getHoroHisto() );

	if ( rechercheData(m_historicalRequest, (*it).first))
	{
		bFind = true;
		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());	
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
		sRecord.usObjectType = data.getDataSimple().getType();
		sRecord.sValue = data.getDataSimple().getDevValue();

		usErreur = DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
	}
	/// Set MinVal dans le Record
	if(usErreur == DEVIO_OK)
	{
		std::string adressMin;
		std::ostringstream oss;
		oss << data.getAdr() << "_" <<"min" ;
		adressMin = oss.str();

		if(rechercheData(m_historicalRequest, adressMin))
		{
			bFind = true;
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());	
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
			sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			if(data.getCmdEtat().c_str()[0] == '-')
				sRecord.sValue.b = true;
			else
				sRecord.sValue.b = false;
				
			usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
		}
	}
	//Set MaxVal dans le Record
	if(usErreur == DEVIO_OK)
	{
		std::string adressMax;
		std::ostringstream oss;
		oss << data.getAdr() << "_" <<"max" ;
		adressMax = oss.str();

		if(rechercheData(m_historicalRequest, adressMax))
		{
			bFind = true;
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());	
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_adress.c_str());
			sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	
			
			if(data.getCmdEtat().c_str()[0] == '+')
			{
				sRecord.sValue.b = true;
			}
			else
			{
				sRecord.sValue.b = false;
			}
			
			usErreur=DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
		}
	}

	if(bFind)
	{
		if(usErreur == DEVIO_OK)
			return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Data (%s) not found") %(*it).first;
	}

	return Failed;
}

 
//*****************************  Record Historique pour DOMINNO **********************************************************************
Action::Result ActionReadHistorical::setHistoriqueMesure(std::map<std::string,Data> & ldata)
{
	_DEVIO_HISTO_RECORD sRecord;
	DataMap::iterator it;
	it = ldata.begin();
	if( it == ldata.end() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Pas d'enregistrement");
		return Completed;
	}

	for(it = ldata.begin(); it != ldata.end(); ++it)
	{
		Data data = (*it).second;
		std::map<std::string, std::string> valListAcquis = data.getValListAcquis();
		std::map<std::string, std::string>::iterator it2;
		it2 = valListAcquis.begin();
		
		for( it2 = valListAcquis.begin(); it2 != valListAcquis.end(); ++it2)
		{
			if ( rechercheData(m_historicalRequest, (*it2).first))
			{
				memset(&sRecord,0,sizeof(sRecord));

				strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_block.c_str());
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
				sRecord.usObjectType = m_historicalRequest->sObject[m_indice].usType;

				strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), (*it2).first.c_str() );
				sRecord.sTime.ulTimeT = static_cast<ULONG>(getUlTime((*it).second.getHoroHisto())); // l'heure commune des enregistrements
				
				USHORT io = m_historicalRequest->sObject[m_indice].usType;

				data.setDataSimple((e_DEVIO_Objects)io, (*it2).second);
				sRecord.sValue = data.getDataSimple().getDevValue();

				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Data (%s) not found") %(*it2).first;
			}
		}

		(*it).second.clear();
	}
	return Completed;
}
//*****************************************	
bool ActionReadHistorical::getParameters()
{
	return true;
}
//************************************************************************************
bool ActionReadHistorical::getItemParameters(const DEVIO_SRV_OBJECT & historicalItem)
{
	return true;
}
//*************************************************
void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}
//************************ Recherche de la ressource dans les blocs *************************************************************************************

bool ActionReadHistorical::rechercheData(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest, std::string  Adress2)
{
	std::ostringstream oss;

	if(Interface::global().isWit())
	{
		if (Adress2.rfind("_min") != std::string::npos)
		{
			oss << ALARM_MIN << Adress2.substr(0,Adress2.rfind("_"));

			if( adressFound(historicalRequest, oss.str()) )
				Adress2 = oss.str();

		}
		else if (Adress2.rfind("_max") != std::string::npos)
		{
			oss << ALARM_MAX << Adress2.substr(0,Adress2.rfind("_"));

			if( adressFound(historicalRequest, oss.str()) )
				Adress2 = oss.str();
		}
		else
		{
			oss << ADR_VALEUR << Adress2;

			if ( adressFound(historicalRequest, oss.str()) )
			{
				Adress2 = oss.str();
				return true;
			}
			else
			{
				oss.str("");
				oss << ADR_CODE << Adress2;

				if ( adressFound(historicalRequest, oss.str()) )
				{
					Adress2 = oss.str();
					return true;
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad Adress WIT");
					return false;
				}
			}
		}
	}
	else
	{
		return adressFound(historicalRequest, Adress2);
	}

	return false;	
}
//***************************************************************************************************************************
bool ActionReadHistorical::rechercheDataTrace(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest, std::string  Adress2)
{
	if(Interface::global().isWit())
	{
		for(DEVIO_OBJECT_NUMBER i=0; i < historicalRequest->usNumberOfData; i++)
		{
			if(decodeHistoAddressWit((PSZ)historicalRequest->sObject[i].aucAddress))
			{
				if( m_adress == Adress2 )
				{
					m_adress = m_adressWitTrace;
					m_indice=i;
					return true;
				}
			}
		}	
	}
	else
	{
		bool bTrouve = decodeHistoAddress((PSZ)m_historicalRequest->sObject[0].aucAddress); // On a une seule ressource par Trace donc 1 donnée
		m_indice = 0;
		return bTrouve;
	}

	return false;	
}

//********************************************************************************************************************
bool ActionReadHistorical::adressFound(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> &historicalRequest,  std::string Adress2)
{
	bool bTrouve=false;

	for(DEVIO_OBJECT_NUMBER i=0; i < historicalRequest->usNumberOfData; i++)
	{
		if(decodeHistoAddress((PSZ)historicalRequest->sObject[i].aucAddress))
		{
			if( m_adress == Adress2 )
			{
				bTrouve = true;
				m_indice=i;
				break;
			}
		}
	}
	return(bTrouve);
}


//************************* Decoder les Adresses *************************************************************
bool ActionReadHistorical::decodeHistoAddress( std::string address)
{
	std::string::size_type p = address.find( '[' );

	if ( p == std::string::npos )
		return false;

	address.erase( 0, p+1 );

	p = address.find( "][" );

	if ( p == std::string::npos )
		return false;

	m_block = address.substr( 0, p );
	address.erase( 0, p + 2 );

	p = address.find( "]" );

	if ( p == std::string::npos )
		return false;

	address.erase( p );

	if ( address.length() < 1 )
		return false;

	m_adress = address;

	std::istringstream is( address.c_str() );
	is >> m_indice;

	return true;
}
//*******************************************************************
bool ActionReadHistorical::decodeHistoAddressWit( std::string address)
{
	std::string::size_type p = address.find( '[' );

	if ( p == std::string::npos )
		return false;

	address.erase( 0, p+1 );

	p = address.find( "][" );

	if ( p == std::string::npos )
		return false;

	m_block = address.substr( 0, p );
	address.erase( 0, p + 2 );

	p = address.find( "]" );

	if ( p == std::string::npos )
		return false;

	address.erase( p );
	m_adressWitTrace = address;

	if ( address.length() < 1 )
		return false;

	if(address.rfind("VALEUR_T") != std::string::npos && address.rfind("VALEUR_TRACE") == std::string::npos)
	{
		address = address.substr(address.rfind("_T")+2);

		if(address.rfind("R") != std::string::npos)
		{
			address = address.substr(0,address.rfind("R"));
		}
	} 
	else if (address.rfind("VALEUR_TRACE") != std::string::npos)
	{
		address = address.substr(address.rfind("_TRACE")+6);
		if(address.rfind("R") != std::string::npos)
		{
			address = address.substr(0,address.rfind("R"));
		}
	}

	m_adress = address;
	std::istringstream is( address.c_str() );
	is >> m_indice;
	return true;
}

//****************  Sauvegarde la date de l'évenement le plus recent J *********************************************
void ActionReadHistorical::saveRecentDate(std::string date)
{
	strcpy(m_historicalRequest->sHistorical.achIEContext,date.c_str());
}

//******************* Charge la date de l'évenement le plus recent J (aaaammjjhhmmss) ******************************
std::string ActionReadHistorical::loadRecentDate()
{
	std::string date(m_historicalRequest->sHistorical.achIEContext);

	if( date.find_first_not_of("0123456789") == std::string::npos && date.length()==14)
		return date;
	else
	{
		date="";
		return date;
	}
}

//*******************   Charger la date de l'échantillon le plus récent (T? Trace) (jj/mm/aa hh:mm:ss) *************
std::string ActionReadHistorical::loadRecentDate2()
{
	std::string date(m_historicalRequest->sHistorical.achIEContext);

	if(date.length()>=14)
		return date;
	else
	{
		date="";
		return date;
	}
}


//*************************************** Les equipements supportant  J Request *********************************************************************************
bool ActionReadHistorical::Jsupported()
{
	if(m_equipment.getUcTypeEquip().size() == 0 || m_equipment.getVersion().size() == 0 || m_equipment.getTypeEquipement().size() == 0)
		return false;
	std::stringstream ssType;
	unsigned int x;
	ssType << std::hex << m_equipment.getUcTypeEquip();
	ssType >> x;
	UCHAR ucType = (UCHAR) x;
	UCHAR version = (UCHAR) atoi(m_equipment.getVersion().c_str());
	std::string typeEquipment = m_equipment.getTypeEquipement();

	if (ucType >= 0x20  && ucType <= 0x28) // && typeEquipment == EQU_FORCE)
		return false;

	if (ucType == 0x29  && version <= 40) // && typeEquipment == EQU_CLIP)
		return false;

	if (ucType == 0x2A  && version < 30) // && typeEquipment == EQU_CLIP)
		return false;

	if (typeEquipment == EQU_DOMINNO)
		return false;

	return true;
}
//********************************************** Les Sous Actions ***********************************************
Action::Result ActionReadHistorical::StartSubActionT(Equipment & equipment, unsigned short numTrace)
{
	m_actionT.reset( new ActionT(equipment, numTrace,DataTp::horoTrace3Forme(loadRecentDate2())) );
	return startSubAction( castDevIOSharedPtr(m_actionT) );
}

Action::Result ActionReadHistorical::StartSubActionTrace(Equipment & equipment, unsigned short numTrace, bool autoDecouvre )
{
	m_actionTrace.reset( new ActionTrace(equipment, numTrace, autoDecouvre) );
	return startSubAction( castDevIOSharedPtr(m_actionTrace) );
}

Action::Result ActionReadHistorical::StartSubActionJ(Equipment & equipment,std::string index, bool bindex )
{
	m_actionJ.reset( new ActionJ(equipment,index,bindex) );
	return startSubAction( castDevIOSharedPtr(m_actionJ) );
}

Action::Result ActionReadHistorical::StartSubActionAckJ(Equipment & equipment, std::string index)
{
	m_actionAckJ.reset(new ActionAckJ(equipment, index));
	return startSubAction(castDevIOSharedPtr(m_actionAckJ));
}

Action::Result ActionReadHistorical::StartSubActionEven(Equipment & equipment , unsigned short numTel)
{
	m_actionEven.reset( new ActionEven(equipment, numTel) );
	return startSubAction( castDevIOSharedPtr(m_actionEven) );
}

Action::Result ActionReadHistorical::StartSubActionEvenAcq(Equipment & equipment, unsigned short numTel)
{
	m_actionEvenAcq.reset( new ActionEvenAcq(equipment, numTel) );
	return startSubAction( castDevIOSharedPtr(m_actionEvenAcq) );
}

Action::Result ActionReadHistorical::StartSubActionAcquis(Equipment & equipment )
{
	m_actionAcquis.reset( new ActionAcquis(equipment) );
	return startSubAction( castDevIOSharedPtr(m_actionAcquis) );
}

Action::Result ActionReadHistorical::StartSubActionAcquisAcq(Equipment & equipment)
{
	m_actionAcquisAcq.reset( new ActionAcquisAcq(equipment) );
	return startSubAction( castDevIOSharedPtr(m_actionAcquisAcq) );
}

} }


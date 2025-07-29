//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif
#define NOMINMAX
#include "ActionDiscovery.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "EventRetry.h"
#include "DevioIdParameters.h"
#include "ActionReadDataWit.h"
#include "interface.h"
#include <algorithm>
#include <map>

namespace DevIO { namespace TrsIIIE {

ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action(equipment),
	  m_discoveryRequest(discoveryRequest),
	  m_numTrace(1),
	  m_nbrTrace(m_equipment.getNbrNextTrace()),
	  m_numInfo(m_equipment.getAdressInfoMin()),
	  m_nbr(m_equipment.getNbreRessource()),
	  m_autoDecouvre(true)
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovery";
}

void ActionDiscovery::clean()
{
	Action::clean();
	m_discoveredEquipment.setState( DEVIO_NO_OK);
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment =  DEVIO_MAX_ECHANGES ;
}

Action::Result ActionDiscovery::start()
{
	DiscoveryFirmwareVersion();
	// Si l'équipement est CLIP ou FORCE on envoie l'ActionREF
	if (m_equipment.getTypeEquipement() == EQU_CLIP || m_equipment.getTypeEquipement() == EQU_FORCE)
	{
		m_actionRef.reset(new ActionRef(m_equipment));
		return startSubAction(castDevIOSharedPtr(m_actionRef));
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n ActionDiscovery::processEvent EventEndSubAction <<<Command REF compatible with only CLIP and FORCE>>>");
	return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
}

void ActionDiscovery::DiscoveryFirmwareVersion()
{
	std::stringstream ss;
	unsigned int x;
	ss << std::hex << m_equipment.getUcTypeEquip();
	ss >> x;
	UCHAR ucType = (UCHAR)x;
	std::string typeEq;
	switch (ucType)
	{
	case 0x10:
		typeEq =  "MONET II";
		break;
	case 0x12:
		typeEq = "BIMONET";
		break;
	case 0x20:
		typeEq = "FORCE 100";
		break;
	case 0x24:
		typeEq = "FORCE X";
		break;
	case 0x25:
		typeEq = "FORCE Bi Modem";
		break;
	case 0x26:
		typeEq = "FORCE Mini";
		break;
	case 0x27:
		typeEq = "FORCE PLUS";
		break;
	case 0x28:
		typeEq = "FORCE ECO";
		break;
	case 0x30:
		typeEq = "MODEM RTC";
		break;
	case 0x31:
		typeEq = "MODEM BUS LS";
		break;
	case 0x32:
		typeEq = "MODEM RADIO";
		break;
	case 0x33:
		typeEq = "MODEM LS";
		break;
	case 0x29:
		typeEq = "CLIP Nano";
		break;
	case 0x2A:
		typeEq = "CLIP";
		break;
	case 0x2C:
		typeEq = "EasyPro";
		break;
	case 0x15:
		typeEq = "EasyPilot";
		break;
	case 0x2F:
		typeEq = "REDY";
		break;
	default:
		typeEq = "Type";
		break;
	}
	typeEq += "(0x" + m_equipment.getUcTypeEquip() + ") " + m_equipment.getVersion();
	m_discoveredEquipment[DEVIO_ID_PARAMETER_SOFTWARE_VERSION] = typeEq;
}

Action::Result ActionDiscovery::processEvent(const EventEndSubAction & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionDiscovery::processEvent EventEndSubAction");

	if ( event.result == Failed )
	{
		m_discoveredEquipment.setState(DEVIO_NO_OK);
		m_discoveredEquipment.apply( m_discoveryRequest.data() );
		m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_MAX_ECHANGES;
		return Failed;
	}

	// ****** REF ? *******
	if(m_actionRef.get())
	{
		m_actionRef.reset();	
		return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
	}
	
	// ******** RESS ? *******
	if (m_actionRess.get())
	{
		bool ressourceCheck = m_actionRess->checkRessource();
		saveDataRess(m_actionRess->getDataRess());
	
		m_actionRess.reset();
	
		if (! ressourceCheck) //  Test si toutes les ressources demandées sont "NON UTILISEES" on lance pas ActionEtat
		{
			return StartSubActionEtatLecture(m_equipment, m_numInfo, m_nbr);
		}
		else
		{
			m_numInfo += m_equipment.getNbreRessource();
			m_nbr = std::min( m_equipment.getAddressInfoMax()-m_numInfo+1, (int)m_equipment.getNbreRessource() );

			if (m_nbr > 0 && m_equipment.getTypeEquipement()!= EQU_DOMINNO )
			{
				return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
			}

			else if( m_nbr <= 0 && m_equipment.getTypeEquipement()!= EQU_DOMINNO ) // si on on dépasse le nombre de ressources autorisé pour chaque équipement on lance la commande pour les traces
			{
				if ( m_equipment.getTypeEquipement()== EQU_CLIP || m_equipment.getTypeEquipement()== EQU_EASY)	// Pour le CLIP et l'EASY on utilise la commande "TP"
					return StartSubActionTp(m_equipment, m_numTrace, m_equipment.getNbrNextTrace());

			}
			else if(m_equipment.getTypeEquipement()== EQU_DOMINNO ) // Pour DOMINNO on lit les ressources une par une
			{
				if(m_numInfo <=m_equipment.getAddressInfoMax())
					return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
			}

		}

	}
	// ******************** ETAT ? ************************
	if (m_actionEtatLecture.get())
	{
		saveDataEtat(m_actionEtatLecture->getDataEtat());
		m_actionEtatLecture.reset();

		m_numInfo += m_equipment.getNbreRessource();
		m_nbr = std::min(m_equipment.getAddressInfoMax() - m_numInfo + 1, (int)m_equipment.getNbreRessource());

		if (m_nbr > 0 && m_equipment.getTypeEquipement() != EQU_DOMINNO)
		{
			return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
		}
		else if( m_nbr <= 0 && m_equipment.getTypeEquipement()!= EQU_DOMINNO ) // si on on dépasse le nombre de ressources autorisé pour chaque équipement on lance la commande pour les traces
		{
			if ( m_equipment.getTypeEquipement()== EQU_CLIP || m_equipment.getTypeEquipement()== EQU_EASY)
				return StartSubActionTp(m_equipment, m_numTrace, m_nbrTrace);   // Pour le CLIP et l'EASY on utilise la commande "TP"
		}
		else if (m_equipment.getTypeEquipement() == EQU_DOMINNO) // Pour DOMINNO on lit les ressources une par une
		{
			if (m_numInfo <= m_equipment.getAddressInfoMax())
				return StartSubActionRess(m_equipment, m_numInfo, m_nbr);
		}
	}
	// ************* TP? CLIP et EASY ***********************************
	if (m_actionTp.get())
	{
		DataTpMap const& dataTp = m_actionTp->getDataTp();
		if (!dataTp.empty())
		{
			saveDataHist(dataTp);
			m_numTrace += m_nbrTrace;
		}
		else if (m_nbrTrace > 1)
		{
			m_nbrTrace = 1;
			// réessayer avec le même numTrace
		}
		else
		{
			m_numTrace += m_nbrTrace;
		}

		m_actionTp.reset();

		int nbr = std::min(m_equipment.getNombreTrace() - m_numTrace + 1, (int)m_nbrTrace);

		if (nbr > 0)
		{
			m_nbrTrace = nbr;
			return StartSubActionTp(m_equipment, m_numTrace, m_nbrTrace);
		}
	}
	
	// ********** Discovery **********************	
	if( m_numInfo > m_equipment.getAddressInfoMax()) //Quand on termine les traces on lance Discovery()
	{
		if (m_equipment.getTypeEquipement()== EQU_CLIP || m_equipment.getTypeEquipement()== EQU_EASY)
		{
			if ( m_numTrace > m_equipment.getNombreTrace())
			{
				makeData();	
				discovery();
				return Completed;
			}
		}
		else if (m_equipment.getTypeEquipement()== EQU_DOMINNO || m_equipment.getTypeEquipement()== EQU_FORCE)
		{
			makeData();	
			discovery();
			return Completed;
		}

	}
	
return Failed;
}

// *********************************   DISCOVERY  **********************************************
void ActionDiscovery::discovery()
{
	std::string paramPlanning("");
	std::string blockJ = BLOCK_J;
	if( Interface::global().isWit() )
	{
		blockJ = ADR_BLOC_J_WIT;
	}
	DevIO::kit::DiscoveredBloc block_J;
	block_J.setAddress( blockJ ); 
	block_J.sHeaderIO.ulPeriodicity = 0;
	block_J.sHeaderIO.usIOType = DEVIO_INPUT;
	
	std::string blockM = BLOCK_M;
	DevIO::kit::DiscoveredBloc block_M;
	block_M.setAddress( blockM ); 
	block_M.sHeaderIO.ulPeriodicity = 0;
	block_M.sHeaderIO.usIOType = DEVIO_INPUT;

	std::string blockT = BLOCK_T;

	if( Interface::global().isWit() )
	{
		blockT = BLOCK_T;
	}
	DevIO::kit::DiscoveredBloc block_T;
	block_T.setAddress( blockT ); 
	block_T.sHeaderIO.ulPeriodicity = 0;
	block_T.sHeaderIO.usIOType = DEVIO_INPUT;

	DevIO::kit::DiscoveredHistorical discoHisto;
	if( Interface::global().isWit() )
	{
		discoHisto.setAddress( ADR_BLOC_J_WIT );
		discoHisto.setName( NAME_BLOC_J_WIT );
	}
	else
	{
		discoHisto.setAddress( JOURNAL );
		discoHisto.setName( JOURNAL );
	}

	discoHisto.setParameters( DEVIO_PARAMETER_ALARMS );

	DevIO::kit::DiscoveredHistorical discoHistoMesure;
	discoHistoMesure.setAddress( MESURE );
	discoHistoMesure.setName( MESURE );
	DevIO::kit::DiscoveredBloc block;

	std::ostringstream oss;
	std::string bloc_;
	if( Interface::global().isWit() )
	{
		bloc_ = "ETATN";
	}
	else
	{
		bloc_ = "Block_";
	}

	DataMap& data = m_data;
	DataTpMap& dataTp = m_dataT;
	std::map<std::string, std::string> nn;
	std::string bloc;
	int adrr;
	DataMap::iterator it;
	DataTpMap::iterator it2;
	std::map<std::string, std::string>::iterator it3;

	std::string uniteVide("");
	for (int adr = m_equipment.getAdressInfoMin(); adr != m_equipment.getAddressInfoMax();)
	{
		bloc = "";
		// ****************** Regrouper les ressources dans des blocks de 10 **********
		for (int i = 1, adr2 = adr; i <= 10 && adr2 != m_equipment.getAddressInfoMax(); ++adr2, i++)
		{
			oss.str(""); oss << adr2;
			if (data.count(oss.str()) > 0)
			{
				it = data.find(oss.str());
				if (it->second.getType() == Data::SIMPLE || it->second.getType() == Data::OPTIMI)
				{
					if (it->second.getTypeSimple() != Data::COURBE && it->second.getTypeSimple() != Data::PID)
					{
						if (it->second.getDescription() != RESS_NON_UTILISEE)
						{
							if (bloc == "")
							{
								bloc = bloc_ + oss.str() + "-";
							}
							adrr = adr2;
						}
					}
				}
			}
		}

		if (bloc != "")
		{
			oss.str(""); oss << adrr;
			if (Interface::global().isWit())
			{
				bloc = bloc_;
			}
			else
			{
				bloc += oss.str();
			}
		}

		DevIO::kit::DiscoveredBloc block;
		block.setAddress(bloc);  block.setParameters("-SINGLEWRITE");
		block.sHeaderIO.ulPeriodicity = 1000;
		block.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;


		int adr2 = adr;
		for (int i = 1; i <= 10 && adr2 != m_equipment.getAddressInfoMax(); ++adr2, i++)
		{
			oss.str("");
			oss << adr2;

			if ((it = data.find(oss.str())) != data.end())
			{
				std::string Adresse = it->second.getAdr();
				std::string AdressHist = it->second.getAdr();
				std::string AdresseZero = "0";

				if (it->second.getType() == Data::SIMPLE || it->second.getType() == Data::OPTIMI)
				{
					if (it->second.getDescription() != RESS_NON_UTILISEE)
					{
						nn[it->second.getAdr()] = bloc;  // on sauvegarde chaque numéro de ressource et son bloc associé pour l'utiliser dans le block TRACE
						std::string mnemo = it->second.makeName(it->second.getDescription(), it->second.getAdr());

						if (it->second.getType() == Data::SIMPLE)
						{
							// ************* ***************** COURBE CHAUFFE ************************************
							if (it->second.getTypeSimple() == Data::COURBE)
							{
								DevIO::kit::DiscoveredBloc blockCourbe;
								std::ostringstream oss, oss2;
								oss << BLOC_PREFIX_COURBE << it->second.getAdr();
								oss2 << "Block_" << it->second.getMnemo();
								blockCourbe.setAddress(oss.str());
								blockCourbe.setParameters("");
								blockCourbe.sHeaderIO.ulPeriodicity = 0;
								blockCourbe[DEVIO_ID_PARAMETER_DESCRIPTION] = oss2.str();
								blockCourbe.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
								DataSimple dataS = it->second.getDataSimple();

								{ DevIO::kit::DiscoveredData d; addDataToBlock(blockCourbe, it->second, d, DEVIO_INPUT_OUTPUT, block.sHeaderIO.ulPeriodicity, Interface::global().ihdc()); }

								addDataToBlockCourbe(blockCourbe, it->second.getMnemo(), it->second.getAdr());
								m_discoveredEquipment.add(blockCourbe);
							}
							// ********************************  PID **********************************************
							else if (it->second.getTypeSimple() == Data::PID)
							{
								DevIO::kit::DiscoveredBloc blockPid;
								std::ostringstream oss, oss2;
								oss << BLOC_PREFIX_PID << it->second.getAdr();
								oss2 << "Block_" << it->second.getMnemo();
								blockPid.setAddress(oss.str());  blockPid.setParameters("");
								blockPid.sHeaderIO.ulPeriodicity = 0;
								blockPid[DEVIO_ID_PARAMETER_DESCRIPTION] = oss2.str();
								blockPid.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
								DataSimple dataS = it->second.getDataSimple();

								{ DevIO::kit::DiscoveredData d; addDataToBlock(blockPid, it->second, d, DEVIO_INPUT_OUTPUT, block.sHeaderIO.ulPeriodicity, Interface::global().ihdc()); }

								addDataToBlockPID(blockPid, it->second.getMnemo(), it->second.getAdr());
								m_discoveredEquipment.add(blockPid);
							}
							// **************************** SIMPLE ***************************************************
							else
							{
								DataSimple dataS = it->second.getDataSimple();
								{ DevIO::kit::DiscoveredData d; addDataToBlock(block, it->second, d, DEVIO_INPUT_OUTPUT, block.sHeaderIO.ulPeriodicity, Interface::global().ihdc()); }
							}
						}
						// ********************************* OPTIMISEUR  ***************************************************
						else if (it->second.getType() == Data::OPTIMI)
						{
							DataOptimi dataO = it->second.getDataOptimi();
							DevIO::kit::DiscoveredBloc blockOptimi;
							std::ostringstream oss, oss2;
							oss << BLOC_PREFIX_OPTIMI << it->second.getAdr();
							oss2 << "Block_" << it->second.getMnemo();
							blockOptimi.setAddress(oss.str());  blockOptimi.setParameters(""); //Bloc des données pour optimiseurs
							blockOptimi.sHeaderIO.ulPeriodicity = 0;
							blockOptimi[DEVIO_ID_PARAMETER_DESCRIPTION] = oss2.str();
							blockOptimi.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

							{ DevIO::kit::DiscoveredData d; addDataToBlock(blockOptimi, it->second, d, DEVIO_INPUT_OUTPUT, block.sHeaderIO.ulPeriodicity, Interface::global().ihdc()); }

							addDataToBlockOptimi(blockOptimi, it->second.getMnemo(), it->second.getAdr());
							m_discoveredEquipment.add(blockOptimi);
						}
					}
					//Bloc MESURE seulement pour DOMINNO
					if (m_equipment.getTypeEquipement() == EQU_DOMINNO)
					{
						DevIO::kit::DiscoveredHistoricalLink hlinkM;

						std::ostringstream ossTemp;

						if (Interface::global().useDesc())
						{
							ossTemp << it->second.getDescription();
						}
						else
						{
							ossTemp << it->second.getMnemo();
						}

						if (Interface::global().ihdc())
						{
							if (it->second.getType() == Data::SIMPLE)
							{
								DataSimple dataS = it->second.getDataSimple();
								{ DevIO::kit::DiscoveredData d; addDataToBlockM(block_M, it->second.getMnemo(), it->second.getDescription(),
									Adresse, it->second.getUnit(), dataS.getType(), DEVIO_INPUT, d, 0); }
							}
							else if (it->second.getType() == Data::OPTIMI)
							{
								DataOptimi dataO = it->second.getDataOptimi();
								{ DevIO::kit::DiscoveredData d; addDataToBlockM(block_M, it->second.getMnemo(), it->second.getDescription(),
									it->second.getAdr(), dataO.getUnite(), dataO.getType(), DEVIO_INPUT, d, 0); }
							}

							hlinkM.setBlocAddress(blockM);
							hlinkM.setInfoFlags(DEVIO_FLAG_HISTORICAL);
						}

						else
						{
							std::ostringstream oss;
							if (it->second.getType() == Data::OPTIMI)
							{
								oss << BLOC_PREFIX_OPTIMI << it->second.getAdr();
								hlinkM.setBlocAddress(oss.str());
							}
							else if (it->second.getTypeSimple() == Data::PID)
							{
								oss << BLOC_PREFIX_PID << it->second.getAdr();
								hlinkM.setBlocAddress(oss.str());
							}
							else if (it->second.getTypeSimple() == Data::COURBE)
							{
								oss << BLOC_PREFIX_COURBE << it->second.getAdr();
								hlinkM.setBlocAddress(oss.str());
							}
							else
							{
								hlinkM.setBlocAddress(bloc);
							}
							hlinkM.setInfoFlags(DEVIO_NO_FLAG);
						}

						hlinkM[DEVIO_ID_PARAMETER_DESCRIPTION] = ossTemp.str();
						hlinkM.setDataLinkAddress(AdressHist);
						hlinkM.setDataAddress(AdressHist);
						discoHistoMesure.add(hlinkM);
					}
				}

				if (it->second.getType() == Data::PGMH || it->second.getType() == Data::PGMA || it->second.getType() == Data::OPTIMI)
				{
					if (paramPlanning != "")
						paramPlanning += " ";

					if (it->second.getType() == Data::PGMH)
						paramPlanning += "H" + it->second.getAdr();

					else if (it->second.getType() == Data::PGMA)
						paramPlanning += "A" + it->second.getAdr();

					else if (it->second.getType() == Data::OPTIMI)
						paramPlanning += "O" + it->second.getAdr();
				}
				// Bloc J pour tout type d'equipement

				if (it->second.getDescription() != RESS_NON_UTILISEE && (it->second.getType() == Data::SIMPLE || it->second.getType() == Data::OPTIMI))
				{
					Adresse = it->second.getAdr();
					DevIO::kit::DiscoveredHistoricalLink hlink;
					std::ostringstream ossTemp;

					if (Interface::global().useDesc())
					{
						ossTemp << it->second.getDescription();
					}
					else
					{
						ossTemp << it->second.getMnemo();
					}

					if (Interface::global().ihdc())
					{
						if (it->second.getType() == Data::SIMPLE || it->second.getType() == Data::OPTIMI)
						{
							DataSimple dataS = it->second.getDataSimple();
							{ DevIO::kit::DiscoveredData d; addDataToBlockJ(block_J, it->second, d, DEVIO_INPUT, block_J.sHeaderIO.ulPeriodicity, Interface::global().ihdc(), Interface::global().isAlarmHistoryBool() || m_equipment.isAlarmHistoryBool()); }
						}

						hlink.setBlocAddress(blockJ);
						hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_ALARM);
					}
					else
					{
						std::ostringstream oss;
						if (it->second.getType() == Data::OPTIMI)
						{
							oss << BLOC_PREFIX_OPTIMI << it->second.getAdr();
							hlink.setBlocAddress(oss.str());
						}
						else if (it->second.getTypeSimple() == Data::PID)
						{
							oss << BLOC_PREFIX_PID << it->second.getAdr();
							hlink.setBlocAddress(oss.str());
						}
						else if (it->second.getTypeSimple() == Data::COURBE)
						{
							oss << BLOC_PREFIX_COURBE << it->second.getAdr();
							hlink.setBlocAddress(oss.str());
						}
						else
						{
							hlink.setBlocAddress(bloc);
						}

						hlink.setInfoFlags(DEVIO_NO_FLAG);
					}

					hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = ossTemp.str();
					hlink.setDataLinkAddress(Adresse);
					hlink.setDataAddress(Adresse);
					discoHisto.add(hlink);

					if (it->second.getType() == Data::SIMPLE)
					{
						Adresse = it->second.getAdr();
						DataSimple dataS = it->second.getDataSimple();
						if (dataS.getType() == DEVIO_DATA_FLOAT || dataS.getType() == DEVIO_DATA_LONG)
						{
							if (Interface::global().isWit())
							{
								hlink.setDataLinkAddress(ALARM_MIN + Adresse);
								hlink.setDataAddress(ALARM_MIN + Adresse);
							}
							else
							{
								hlink.setDataLinkAddress(Adresse + "_min");
								hlink.setDataAddress(Adresse + "_min");

							}
							hlink.setInfoFlags(Interface::global().ihdc() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
							discoHisto.add(hlink);

							if (Interface::global().isWit())
							{
								hlink.setDataLinkAddress(ALARM_MAX + Adresse);
								hlink.setDataAddress(ALARM_MAX + Adresse);
							}
							else
							{
								hlink.setDataLinkAddress(Adresse + "_max");
								hlink.setDataAddress(Adresse + "_max");
							}
							hlink.setInfoFlags(Interface::global().ihdc() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
							discoHisto.add(hlink);
						}
					}
					else if (it->second.getType() == Data::OPTIMI)
					{
						DataOptimi dataO = it->second.getDataOptimi();
						if (dataO.getType() == DEVIO_DATA_FLOAT || dataO.getType() == DEVIO_DATA_LONG)
						{
							hlink.setDataLinkAddress(Adresse + "_min");
							hlink.setDataAddress(Adresse + "_min");
							hlink.setInfoFlags(Interface::global().ihdc() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
							discoHisto.add(hlink);

							hlink.setDataLinkAddress(Adresse + "_max");
							hlink.setDataAddress(Adresse + "_max");
							hlink.setInfoFlags(Interface::global().ihdc() ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
							discoHisto.add(hlink);
						}
					}
				}
			}
		}
		if (bloc != "")
			m_discoveredEquipment.add(block); // Ajout des blocs pour chaque dizaine de ressources

		adr = adr2;
	}
	// **********************************  TRACES ****************************************************
	if (m_equipment.getTypeEquipement() == EQU_FORCE)
	{
		makeBlocTraceForce(block_T);
	}
	else if (m_equipment.getTypeEquipement() != EQU_DOMINNO)
	{
		DevIO::kit::DiscoveredBloc block;
		std::string bloc;
		if (Interface::global().isWit())
		{
			bloc = "TRACE";
			block.setAddress(bloc);
		}
		else
		{
			bloc = BLOCK_T;
			block.setAddress(bloc);
		}

		block.setParameters("");
		block.sHeaderIO.ulPeriodicity = 0;
		block.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		for (int j = 1; j < m_equipment.getNombreTrace(); ++j)        // Balayer les traces
		{
			oss.str("");
			oss << j;

			if ((it2 = dataTp.find(oss.str())) != dataTp.end())    // Si la trace est configurée 
			{
				traceRessource(it2->second.getNomTp(), it2->second.getAdrTp(), it2->second.getTypeTp(), nn);   //Association Trace-Ressource
				DevIO::kit::DiscoveredHistoricalLink hlinkT;
				DevIO::kit::DiscoveredHistorical discoHistoTrace;
				m_numT = it2->second.getAdrTp();

				if (Interface::global().isWit())
				{
					discoHistoTrace.setAddress(ADR_BLOC_T_WIT + it2->second.getAdrTp());
					discoHistoTrace.setName(NAME_BLOC_T_WIT + it2->second.getAdrTp());
				}
				else
				{
					discoHistoTrace.setAddress(TRACE + it2->second.getAdrTp());
					discoHistoTrace.setName(TRACE + it2->second.getAdrTp());
				}

				discoHistoTrace.setParameters("");

				if (Interface::global().ihdc())
				{
					if (m_doublon)
					{
						{ DevIO::kit::DiscoveredData d; addDataToBlockM(block_T, m_nomTrace, it2->second.getMnemoTp(), m_traceRessource, it->second.getUnit(), m_typeTrace, DEVIO_INPUT, d, 0); }
					}

					hlinkT.setBlocAddress(blockT);
					hlinkT.setInfoFlags(DEVIO_FLAG_HISTORICAL);
				}

				else if (m_check)   // Si on trouve pas la ressource associée à la trace
				{
					{ DevIO::kit::DiscoveredData d; addDataToBlockT(block, m_nomTrace, it2->second.getMnemoTp(), m_traceRessource, m_typeTrace, DEVIO_INPUT_OUTPUT, d, block.sHeaderIO.ulPeriodicity); }
					hlinkT.setBlocAddress(BLOCK_T);
					hlinkT.setInfoFlags(DEVIO_NO_FLAG);
				}
				else
				{
					hlinkT.setBlocAddress(m_blockAdress);
					hlinkT.setInfoFlags(DEVIO_NO_FLAG);
				}

				hlinkT[DEVIO_ID_PARAMETER_DESCRIPTION] = m_nomTrace;
				hlinkT.setDataLinkAddress(m_traceRessource);
				hlinkT.setDataAddress(m_traceRessource);
				discoHistoTrace.add(hlinkT);
				m_discoveredEquipment.add(discoHistoTrace);
			}
		}

		if (!block.empty())
		{
			m_discoveredEquipment.add(block);
		}
	}

	if ( Interface::global().ihdc() )
	{
		if (m_equipment.getTypeEquipement()==EQU_DOMINNO)
		{
			m_discoveredEquipment.add( block_M );		
		}
		else
			m_discoveredEquipment.add( block_T );

		m_discoveredEquipment.add( block_J );
	}

	if (m_equipment.getTypeEquipement()==EQU_DOMINNO)
		m_discoveredEquipment.add( discoHistoMesure );  //  Bloc Mesure

	m_discoveredEquipment.add( discoHisto );

	if( m_equipment.getTypeEquipement()!=EQU_FORCE)  // Enregistrement des ressources planning (PGMA, PGMH, OPTIM) Cas DOMINNO //Pas de planning pour FORCE
	{
		if((m_equipment.getTypeEquipement() == EQU_DOMINNO && paramPlanning != "") // Lecture des plannings pour CLIP et EASY automatiquement 
			|| m_equipment.getTypeEquipement() != EQU_DOMINNO)						// Lecture plannings DOMINNO si il ya une ressource planning sinon non
		{
			DevIO::kit::DiscoveredFile planningEntity;
			planningEntity.setName("Planning");
			planningEntity.setAddress("PLANNING");
			planningEntity.setParameters(paramPlanning);
			planningEntity.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			m_discoveredEquipment.add( planningEntity );
		}
	}

	//time data
	DevIO::kit::DiscoveredTimeData discoTimeData;
	discoTimeData.setName("Datation");
	discoTimeData.setAddress("Datation");
	discoTimeData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	strcpy((PSZ)discoTimeData.aucDayAddress,"JOUR");
	strcpy((PSZ)discoTimeData.aucMonthAddress,"MOIS");
	strcpy((PSZ)discoTimeData.aucYearAddress,"ANNEE");
	strcpy((PSZ)discoTimeData.aucHourAddress,"HEURE");
	strcpy((PSZ)discoTimeData.aucMinuteAddress,"MINUTE");
	strcpy((PSZ)discoTimeData.aucSecondAddress,"SECONDE");
	m_discoveredEquipment.add( discoTimeData );

	//fin
	m_discoveredEquipment.setState( DEVIO_OK );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
}
//************************************************* ************************************************************
void ActionDiscovery::addDataToBlockX( DevIO::kit::DiscoveredBloc &devioBloc, std::string &unit, const std::string &mnemo, const std::string &descrip,
									  const std::string &address,e_DEVIO_Objects type, DevIO::kit::DiscoveredData &d , bool bIhdc, const std::string& Adr )
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	devioData.sHeaderIO.ulPeriodicity = 0;
	std::ostringstream oss ;
	oss << descrip << "_" << mnemo;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss.str() ;
	devioData.setInfoFlags(DEVIO_NO_FLAG);
	if(unit.length() !=0 )
		devioData[DEVIO_ID_PARAMETER_UNIT] = unit;
	devioBloc.add( devioData );
}
//*****************************************************************************************************************
void ActionDiscovery::addDataToBlock( DevIO::kit::DiscoveredBloc &devioBloc, Data& data, DevIO::kit::DiscoveredData &d, USHORT ioType ,ULONG ulPeriodicity, bool bIhdc)
{
	std::string address(data.getAdr());
	std::string unit;
	_DEVIO_VALUE val;
	e_DEVIO_Objects type;
	DevIO::kit::DiscoveredData devioData = d;
	std::ostringstream ossTemp ;

	if( Interface::global().useDesc() )
	{
		ossTemp <<  data.getDescription();
	}
	else
	{
		ossTemp <<  data.getMnemo();
	}

	if( data.getType() == Data::SIMPLE )
	{
		type = data.getDataSimple().getType() ;
		unit = data.getUnit();
		val = data.getDataSimple().getDevValue();

		if( data.getTypeSimple() != Data::DEFAUT )
		{
			address ="0";
		}
	}
	else if( data.getType() == Data::OPTIMI )
	{
		type = data.getDataOptimi().getType() ;
		unit = data.getDataOptimi().getUnite();
		val = data.getDataOptimi().getDevValue();
		address ="0";
	}

	devioData.setType(type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = ulPeriodicity;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str();
	devioData.setInfoFlags(DEVIO_NO_FLAG);

	if( Interface::global().isWit() )
	{
		std::ostringstream oss;

		if( type == DEVIO_DATA_BOOL )
		{
			oss << CODE_ETAT <<  address;
		}
		else
		{
			oss << ETAT_RESSOURCE << address;
		}
		address = oss.str();
	}
	else
	{
		if(unit.length() !=0 && type != DEVIO_DATA_BOOL )
		{
			devioData[DEVIO_ID_PARAMETER_UNIT] = unit;
		}

		if(type == DEVIO_DATA_BOOL && unit.length() !=0)
		{
			if(val.b == TRUE)
			{
				devioData[DEVIO_ID_PARAMETER_HIGHT_STATE]= unit;
			}
			else
			{
				devioData[DEVIO_ID_PARAMETER_LOW_STATE]= unit;
			}
		}	
	}

	devioData.setAddress( address );
	devioBloc.add( devioData );

	if( type != DEVIO_DATA_BOOL && data.getType() == Data::SIMPLE) // Pas de Min et Max pour Optimisuer, PGMA et PGMH
	{
		DevIO::kit::DiscoveredData devioData_Min;

		if( Interface::global().isWit() )
		{
			devioData_Min.setAddress( ALARM_MIN + address );
		}
		else
		{
			devioData_Min.setAddress( address + "_min" );
		}
		devioData_Min.setType( DEVIO_DATA_BOOL );
		devioData_Min.sHeaderIO.usIOType = DEVIO_INPUT;
		devioData_Min.sHeaderIO.ulPeriodicity = ulPeriodicity;
		devioData_Min[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str();
		devioData_Min.setInfoFlags(DEVIO_FLAG_AL_MIN);
		devioBloc.add( devioData_Min );
		//
		DevIO::kit::DiscoveredData devioData_Max;

		if( Interface::global().isWit() )
		{
			devioData_Max.setAddress( ALARM_MAX + address );
		}
		else
		{
			devioData_Max.setAddress( address + "_max" );
		}

		devioData_Max.setType( DEVIO_DATA_BOOL );
		devioData_Max.sHeaderIO.usIOType = DEVIO_INPUT;
		devioData_Max.sHeaderIO.ulPeriodicity = ulPeriodicity;
		devioData_Max[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str();
		devioData_Max.setInfoFlags(DEVIO_FLAG_AL_MAX);
		devioBloc.add( devioData_Max );
	}
}
//********************************** Bloc J ************************************************************************************
void ActionDiscovery::addDataToBlockJ( DevIO::kit::DiscoveredBloc &devioBloc, Data& data, DevIO::kit::DiscoveredData &d, USHORT ioType ,ULONG ulPeriodicity, bool bIhdc, bool bAHB)
{
	std::string address(data.getAdr());
	std::string unit;
	_DEVIO_VALUE val;
	e_DEVIO_Objects type;
	DevIO::kit::DiscoveredData devioData = d;
	std::ostringstream ossTemp ;

	if( Interface::global().useDesc() )
	{
		ossTemp <<  data.getDescription();
	}
	else
	{
		ossTemp <<  data.getMnemo();
	}

	if( data.getType() == Data::SIMPLE )
	{
		type = data.getDataSimple().getType() ;
		unit = data.getUnit();
		val = data.getDataSimple().getDevValue();
	}
	else if( data.getType() == Data::OPTIMI )
	{
		type = data.getDataOptimi().getType() ;
		unit = data.getDataOptimi().getUnite();
		val = data.getDataOptimi().getDevValue();
	}

	devioData.setType((bIhdc && bAHB)? DEVIO_DATA_BOOL:type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = ulPeriodicity;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str() ;
	devioData.setInfoFlags(bIhdc ? (DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM):DEVIO_NO_FLAG);

	if( Interface::global().isWit() )
	{
		std::ostringstream oss;

		if( type == DEVIO_DATA_BOOL )
		{
			oss << ADR_CODE <<  address;
		}
		else
		{
			oss << ADR_VALEUR << address;
		}
		address = oss.str();
	}
	else
	{
		if(unit.length() !=0 && type != DEVIO_DATA_BOOL && devioData.getType() != DEVIO_DATA_BOOL )
		{
			devioData[DEVIO_ID_PARAMETER_UNIT] = unit;
		}

		if(type == DEVIO_DATA_BOOL && devioData.getType() == DEVIO_DATA_BOOL && unit.length() !=0)
		{
			if(val.b == TRUE)
			{
				devioData[DEVIO_ID_PARAMETER_HIGHT_STATE] = unit;
			}
			else
			{
				devioData[DEVIO_ID_PARAMETER_LOW_STATE] = unit;
			}
		}	
	}

	devioData.setAddress( address );
	devioBloc.add( devioData );

	if( type != DEVIO_DATA_BOOL && data.getType() == Data::SIMPLE) // Pas de Min et Max pour Optimisuer, PGMA et PGMH
	{
		DevIO::kit::DiscoveredData devioData_Min;

		if( Interface::global().isWit() )
		{
			devioData_Min.setAddress( ALARM_MIN + address );
		}
		else
		{
			devioData_Min.setAddress( address + "_min" );
		}

		devioData_Min.setType( DEVIO_DATA_BOOL );
		devioData_Min.sHeaderIO.usIOType = DEVIO_INPUT;
		devioData_Min.sHeaderIO.ulPeriodicity = ulPeriodicity;
		devioData_Min[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str() ;
		devioData_Min.setInfoFlags(bIhdc ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);
		devioBloc.add( devioData_Min );
		//
		DevIO::kit::DiscoveredData devioData_Max;

		if( Interface::global().isWit() )
		{
			devioData_Max.setAddress( ALARM_MAX + address );
		}
		else
		{
			devioData_Max.setAddress( address + "_max" );
		}

		devioData_Max.setType( DEVIO_DATA_BOOL );
		devioData_Max.sHeaderIO.usIOType = DEVIO_INPUT;
		devioData_Max.sHeaderIO.ulPeriodicity = ulPeriodicity;
		devioData_Max[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str() ;
		devioData_Max.setInfoFlags(bIhdc ? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
		devioBloc.add( devioData_Max );
	}
}
//********************************************* Ajouter le Block MESURE  **********************************************
void ActionDiscovery::addDataToBlockM( DevIO::kit::DiscoveredBloc &devioBloc, std::string &mnemo, std::string &descrip, 
									   std::string &address, std::string &unit, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d ,ULONG ulPeriodicity )
{
	DevIO::kit::DiscoveredData devioData = d;
	std::ostringstream ossTemp;

	if( Interface::global().useDesc() )
	{
		ossTemp <<  descrip ;
	}
	else
	{
		ossTemp <<  mnemo;
	}


	if( Interface::global().isWit() )
	{
		std::ostringstream oss;
		if (address != "" )
		{
			oss << ADR_VALEUR_T_WIT << m_numT << "R" << address;
		}
		else
		{
			oss << ADR_VALEUR_TRACE_WIT << m_numT;
			mnemo = oss.str();
			descrip = oss.str();
		}
		address = oss.str();
	}
	else
	{
		if( address == "")
		{
			address = m_numT;
		}
	}
		
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = ulPeriodicity;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = ossTemp.str();
	devioData.setInfoFlags(DEVIO_FLAG_HISTORICAL);

	if(unit.length() !=0 )
		devioData[DEVIO_ID_PARAMETER_UNIT] = unit;

	devioBloc.add( devioData );
}

//******************************************  Ajouter le Bloc T des Traces ******************************************************
void ActionDiscovery::addDataToBlockT( DevIO::kit::DiscoveredBloc &devioBloc, std::string &mnemo, std::string &descrip, 
									   std::string &address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d ,ULONG ulPeriodicity )
{
	DevIO::kit::DiscoveredData devioData = d;

	if( Interface::global().isWit() )
	{
		std::ostringstream oss;
		if (address != "" )
		{
			oss << ADR_VALEUR_T_WIT << m_numT << "R" << address;
		}
		else
		{
			oss << ADR_VALEUR_TRACE_WIT << m_numT;
			mnemo = oss.str();
			descrip = oss.str();
		}
		address = oss.str();
		devioData.setAddress( oss.str() );
	}
	else
	{
		if( address == "")
		{
			address = m_numT;
		}
		devioData.setAddress( address );
	}

	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData.sHeaderIO.ulPeriodicity = ulPeriodicity;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = Interface::global().useDesc() ? descrip : mnemo;
	devioData.setInfoFlags(DEVIO_NO_FLAG);
	devioBloc.add( devioData );
}

//*************************************  Creation Bloc des traces configurées dans FORCE  ****************************************
void ActionDiscovery::makeBlocTraceForce(DevIO::kit::DiscoveredBloc &block_T)
{
	DevIO::kit::DiscoveredBloc block;
	std::string bloc= BLOCK_T;
	block.setAddress( bloc );
	block.setParameters("");
	block.sHeaderIO.ulPeriodicity = 0;
	block.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

	std::string unit(""), stringVide("");
	
	for ( int i=1; i<=26; ++i) //26 Traces pour le force
	{
		DevIO::kit::DiscoveredHistoricalLink hlinkT;
		DevIO::kit::DiscoveredHistorical discoHistoTrace;
		discoHistoTrace.setParameters("");

		std::ostringstream oss;
		oss << i;
		m_numT = oss.str();

		if( Interface::global().isWit() )
		{
			//m_nomTrace = NAME_BLOC_TRACE_WIT + oss.str();
			discoHistoTrace.setAddress( ADR_BLOC_T_WIT + oss.str());
			discoHistoTrace.setName( m_nomTrace );	
		}
		else
		{
			m_nomTrace = TRACE + oss.str();
			discoHistoTrace.setAddress( m_nomTrace );
			discoHistoTrace.setName( m_nomTrace );
		}

		if(i<=16)
		{
			m_typeTrace = DEVIO_DATA_BOOL; // de 1 a 16 traces logiques
		}
		else
		{
			m_typeTrace = DEVIO_DATA_FLOAT; // de 17 a 26 traces analogiques
		}
		
		if ( Interface::global().ihdc() )
		{
			{ DevIO::kit::DiscoveredData d; addDataToBlockM( block_T, m_nomTrace, m_nomTrace, stringVide, unit, m_typeTrace , DEVIO_INPUT, d ,0);} 
			hlinkT.setInfoFlags(DEVIO_FLAG_HISTORICAL);
		}
		else
		{
			{ DevIO::kit::DiscoveredData d; addDataToBlockT( block, m_nomTrace,m_nomTrace, stringVide, m_typeTrace , DEVIO_INPUT_OUTPUT, d ,block.sHeaderIO.ulPeriodicity ); }
			hlinkT.setInfoFlags(DEVIO_NO_FLAG);	
		}

		hlinkT.setBlocAddress( BLOCK_T );
		hlinkT[DEVIO_ID_PARAMETER_DESCRIPTION] = Interface::global().useDesc() ? m_nomTrace : m_nomTrace  ;
		hlinkT.setDataLinkAddress( oss.str() ); 
		hlinkT.setDataAddress( oss.str() );
	
		discoHistoTrace.add( hlinkT );
		m_discoveredEquipment.add( discoHistoTrace );
	}
	if (!block.empty())
	{
		m_discoveredEquipment.add( block );
	}
}

//****************************************  Fonction pour lier les traces aux ressources ***********************************************
void ActionDiscovery::traceRessource(std::string const& nomTrace, std::string const& numTrace, std::string const& typeTrace, std::map<std::string, std::string> const& nn)
{
	m_doublon =true;
	m_check = true;	// test si on a trouvé la ressource associée à la trace ou pas
	DataMap::iterator it;
	std::map<std::string, std::string>::const_iterator it2;
	std::map<std::string, std::string>::const_iterator it3;

	///********** CLIP ***************************
	if ( m_equipment.getTypeEquipement()==EQU_CLIP )  // Pour le CLIP le nom de la  trace "Wr002" avec  002 est le numéro de la ressource associée
	{
		//Wr24// avec 24 numéro de la ressource associée a cette trace	
		if ( nomTrace.substr(0,1)=="B")
		{
			m_typeTrace = DEVIO_DATA_BOOL;
		}
		else if ( nomTrace.substr(0,1)=="F")
		{
			m_typeTrace = DEVIO_DATA_FLOAT;				//  Enregistre le type de la trace
		}
		else if ( nomTrace.substr(0,1)=="W" )
		{
			m_typeTrace = DEVIO_DATA_LONG;
		}
		else if ( nomTrace.substr(0,1) == "S")
		{
			m_typeTrace = DEVIO_DATA_STRING;
		}

		std::istringstream iss( nomTrace.substr(2) );
		int i; iss >> i; i += 0;
		std::ostringstream oss;
		oss << i;

		m_traceRessource = oss.str();
		it = m_data.find( oss.str() );

		if( it != m_data.end() )
		{
			if (it->second.getMnemo()!="") // Recherche le libéllé de la ressource associée a la trace dans m_Idata
			{
				DataSimple dataS = it->second.getDataSimple();

				if(convertDevioToType(m_typeTrace) == convertDevioToType(dataS.getType()))	// Si le type de la trace === le type de la ressource associée
				{
					rechercheDoublon( m_dataT, m_double, numTrace , it->second.getMnemo()); //Rechercher les doublons
					m_double[numTrace]=it->second.getMnemo();
					m_nomTrace = it->second.getMnemo();
					m_check = false;
					it3=nn.find(m_traceRessource);

					if ( it3 != nn.end())// On trouve l'adresse block de cette ressource
					{
						m_blockAdress = (*it3).second; 
						m_traceRessource = it->second.getAdr();
					}
				}
				else // Sinon le type trace === le type dans la trame TP et creation d'une nouvelle trace associée a cette ressource
				{
					rechercheDoublon( m_dataT, m_double, numTrace , it->second.getMnemo());
					m_check = true;
					oss.str("");
					oss << it->second.getMnemo() << DEFAUT_ADRESS_TRACE <<numTrace; 
					m_nomTrace = oss.str();
					m_traceRessource = it->second.getAdr();
				}
				
				m_double[numTrace]=it->second.getMnemo();
			}
			else // Pas de ressource liée a la trace
			{
				m_check = true;
				oss.str("");
				oss << DEFAUT_NOM_TRACE  << m_traceRessource;
				m_nomTrace = oss.str();			//Génération d'un nom de trace par défaut de type "F00(numTrace)" //F002
				
				oss.str("");
				oss << numTrace <<DEFAUT_ADRESS_TRACE ;
				m_traceRessource =  oss.str();	//Par défaut la ressource associée a la trace est T(numTrace)     //T2
			}
		}
		else
		{
				m_check = true;
				oss.str("");
				oss << DEFAUT_NOM_TRACE  << m_traceRessource;
				m_nomTrace = oss.str();			//Génération d'un nom de trace par défaut de type "F00(numTrace)" //F002
				
				oss.str("");
				oss << numTrace <<DEFAUT_ADRESS_TRACE ;
				m_traceRessource =  oss.str();	//Par défaut la ressource associée a la trace est T(numTrace)     //T2
		}

	}
	//*****************  EASY **************************
	else if ( m_equipment.getTypeEquipement()==EQU_EASY )	//Pour L'EASY le nom de la trace "BP.index" avec la liste de caractéres avant 													
	{														//le "." represente le libéllé de la ressource associée
		bool b(true);														
		std::string nom = nomTrace.substr(0,nomTrace.find("."));//BP.ConntIndex // on cherche à trouver "BP"

		for( it=m_data.begin(); it!=m_data.end(); ++it)
		{
			if ( it->second.getMnemo() == nom)  // Si on trouve la ressource associeé a la trace 
			{
				DataSimple dataS = it->second.getDataSimple();
				b=false;

				if (convertDevioToType(dataS.getType()) == typeTrace)
				{
					m_check=false;	   
					m_nomTrace = it->second.getMnemo();   //m_nomTrace = le libéllé de la ressource associée a la trace
					m_typeTrace = dataS.getType();
					m_traceRessource = it->second.getAdr();
					it3=nn.find(m_traceRessource);

					if(it3 != nn.end())
					{
						m_blockAdress = (*it3).second;//On trouve l'adresse block de cette ressource
					}
				}
				else
				{
					m_check=true;
					m_nomTrace = nomTrace; 
					replace( m_nomTrace.begin(), m_nomTrace.end(), '.', '_' ); // BP.Index ===>>> BP_Index
					m_typeTrace = convertTypeToDevio (typeTrace);	// si la trace est analogique et la ressource associée logique par defaut 
					m_traceRessource = it->second.getAdr();		//	la trace de type FLOAT
				}
			}
		}

		if ( b)  //  Pas de ressource liée a la trace
		{
			m_check = true;
			
			if( Interface::global().isWit() )
			{
				m_nomTrace= nom;
				m_traceRessource ="";
			}
			else
			{
				m_nomTrace= nom;
				std::ostringstream oss;
				oss  << numTrace << DEFAUT_ADRESS_TRACE;
				m_traceRessource = oss.str();
			}
		}
	}	
	else 
	{
		m_traceRessource=numTrace;
	}
}

//*********************************************************************
std::string ActionDiscovery::convertDevioToType( e_DEVIO_Objects type)
{
	if ( type==DEVIO_DATA_BOOL)
		return "T.O.R";
	else 
		return "Analogique";
}
//*************************************	********************************
e_DEVIO_Objects ActionDiscovery::convertTypeToDevio ( std::string type)
{
	if ( type=="T.O.R")
		return DEVIO_DATA_BOOL;
	else 
		return DEVIO_DATA_FLOAT;
}
//************************* Recherche des doublons ********************************************************************************************************
void ActionDiscovery::rechercheDoublon(DataTpMap &data, std::map<std::string, std::string> &nn, std::string const&numTrace , std::string &mnemo)
{
	DataTpMap::iterator it3;
	DataTpMap::iterator it4;
	std::map<std::string, std::string>::iterator it2;

	for( it2=nn.begin(); it2!=nn.end(); ++it2)
	{		
		if ( it2->second ==mnemo)
		{
			it3=data.find(it2->first);
			it4 = data.find(numTrace);
			if( (*it3).second.getTypeTp() == (*it4).second.getTypeTp() && (*it3).second.getNomTp() == (*it4).second.getNomTp())
			{
				m_doublon=false;
			}
			else
			{
				m_doublon = true;
			}
		}
		else
		{
			m_doublon = true;
		}
	}
}
//*************************************************************************
void ActionDiscovery::saveDataRess(DataMap const&data)
{
	for (DataMap::const_iterator it1 = data.begin(); it1 != data.end(); it1++)
	{
		std::pair<std::string, Data> datum = *it1;
		if (datum.second.getDescription() != RESS_NON_UTILISEE)
		{
			for (DataMap::iterator it2 = m_dataRess.begin(); it2 != m_dataRess.end(); it2++)
			{
				if (Interface::global().useDesc())
				{
					if (datum.second.getDescription() == it2->second.getDescription())
					{
						std::ostringstream oss;
						oss << datum.second.getDescription() << "_" << datum.second.getAdr();
						datum.second.setDescription(oss.str());
					}
				}
				else
				{
					if (datum.second.getMnemo() == it2->second.getMnemo())
					{
						std::ostringstream oss;
						oss << datum.second.getMnemo() << "_" << datum.second.getAdr();
						datum.second.setMnemo(oss.str());
					}
				}
			}
		}

		m_dataRess.insert(datum);
	}
}


void ActionDiscovery::saveDataEtat(DataMap const&data)
{
	for (DataMap::const_iterator it = data.begin(); it != data.end(); it++)
		m_dataEtat.insert(*it);
}

void ActionDiscovery::saveDataHist(DataTpMap const& data)
{
	for (DataTpMap::const_iterator it = data.begin(); it != data.end(); it++)
		m_dataT.insert(*it);
}
//**************************************************************************
void ActionDiscovery::makeData()
{
	for (DataMap::iterator it = m_dataEtat.begin(); it != m_dataEtat.end(); it++)
	{
		DataMap::iterator it2 = m_dataRess.find(it->first);
		if (it2 == m_dataRess.end())
		{
			m_data.insert(*it);
		}
		else
		{
			it2->second.setUnit(it->second.getUnit());
			it2->second.setTypeSimple(it->second.getTypeSimple());
			it2->second.setType(it->second.getType());
			it2->second.setDataPGMA(it->second.getDataPGMA());
			it2->second.setDataPGMH(it->second.getDataPGMH());
			it2->second.setDataSimple(it->second.getDataSimple());
			it2->second.setDataOptimi(it->second.getDataOptimi());

			m_data.insert(std::make_pair(it2->first, it2->second));
		}
	}
}
//***********************************************************************************************
void ActionDiscovery::addDataToBlockPID(DevIO::kit::DiscoveredBloc &blockPid, const std::string &mnemo, const std::string& Adr)
{
	std::string uniteVide("");
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, PROPO,        mnemo, PROPO_ADR,        DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, INTERGRALE,   mnemo, INTERGRALE_ADR,   DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, DERIVEE,      mnemo, DERIVEE_ADR,      DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, CORP,         mnemo, CORP_ADR,         DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, CORI,         mnemo, CORI_ADR,         DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, CORD,         mnemo, CORD_ADR,         DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, LIMI,         mnemo, LIMI_ADR,         DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, TEMPS_BOUCLE, mnemo, TEMPS_BOUCLE_ADR, DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockPid, uniteVide, WXYZ,         mnemo, WXYZ_ADR,         DEVIO_DATA_SHORT, d , false, Adr);}
}

//*****************************************************************************************************
void ActionDiscovery::addDataToBlockCourbe(DevIO::kit::DiscoveredBloc &blockCourbe, const std::string &mnemo, const std::string& Adr)
{
	std::string uniteVide("");
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TD1,     mnemo, TD1_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TD2,     mnemo, TD2_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TD3,     mnemo, TD3_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TE1,     mnemo, TE1_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TE2,     mnemo, TE2_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TE3,     mnemo, TE3_ADR,     DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TD_MAX,  mnemo, TD_MAX_ADR,  DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, TD_MIN,  mnemo, TD_MIN_ADR,  DEVIO_DATA_FLOAT, d , false, Adr);}
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockCourbe, uniteVide, CASSURE, mnemo, CASSURE_ADR, DEVIO_DATA_BOOL,  d , false, Adr);}
}

//******************************************************************************************************
void ActionDiscovery::addDataToBlockOptimi(DevIO::kit::DiscoveredBloc &blockOptimi, const std::string &mnemo, const std::string& Adr)
{
	std::string uniteVide("");
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockOptimi, uniteVide, MODE,     mnemo, MODE_ADR,     DEVIO_DATA_BOOL,  d, false, Adr); }
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockOptimi, uniteVide, COEF,     mnemo, COEF_ADR,     DEVIO_DATA_FLOAT, d, false, Adr); }
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockOptimi, uniteVide, NUMPHASE, mnemo, NUMPHASE_ADR, DEVIO_DATA_FLOAT, d, false, Adr); }
	{ DevIO::kit::DiscoveredData d; addDataToBlockX( blockOptimi, uniteVide, TEMPS,    mnemo, TEMPS_ADR,    DEVIO_DATA_FLOAT, d, false, Adr); }
}

//****************************** Sous-Actions ********************************************************************
Action::Result ActionDiscovery::StartSubActionRess(Equipment & equipment, unsigned short numInfo, int nbr)
{
	m_actionRess.reset( new ActionRess(equipment, numInfo, nbr) );
	return startSubAction( castDevIOSharedPtr(m_actionRess) );
}

Action::Result ActionDiscovery::StartSubActionEtatLecture(Equipment & equipment, unsigned short numInfo, int nbr)
{
	m_actionEtatLecture.reset( new ActionEtatLecture(equipment, numInfo, nbr) );
	return startSubAction( castDevIOSharedPtr(m_actionEtatLecture) );
}

Action::Result ActionDiscovery::StartSubActionTp(Equipment & equipment, unsigned short numTrace, unsigned short nbrTrace)
{
	m_actionTp.reset( new ActionTp(equipment, numTrace, nbrTrace) );
	return startSubAction( castDevIOSharedPtr(m_actionTp) );
}

} }

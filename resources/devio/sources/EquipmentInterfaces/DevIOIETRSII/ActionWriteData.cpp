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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ActionDiscovery.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionEtat.h"
#include "ActionReadDataWit.h"

namespace DevIO { namespace TrsIIIE {

// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_readWriteRequest->usNumberOfData == 0 )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}

	if(strstr(reinterpret_cast<char*>(m_readWriteRequest->aucBlocParameters), "-SINGLEWRITE"))
	{	
		for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
		{
			std::ostringstream oss; oss << m_readWriteRequest->sObject[i].aucAddress;
			std::string adress = oss.str();

			if (Interface::global().isWit())
			{
				if (adress.rfind(CODE_ETAT) != std::string::npos)
				{
					adress = adress.substr(adress.rfind("/")+1);
				}
				else if (adress.rfind(ETAT_RESSOURCE) != std::string::npos)
				{
					adress = adress.substr(adress.rfind("/")+1);
				}
			}

			DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
			
			std::istringstream iss( adress );
			int adr; iss >> adr;
			
			switch( object.usType )
			{
			case DEVIO_DATA_BOOL:
				bool b; b = object.sValue.b == FALSE ? false : true;
				m_actionEtatEcriture.reset( new ActionEtatEcriture<bool>(m_equipment, adr, b, "") );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
				break;
			case DEVIO_DATA_LONG:
				long l; l = object.sValue.l;
				m_actionEtatEcriture.reset( new ActionEtatEcriture<long>(m_equipment, adr, l, "") );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
				break;
			case DEVIO_DATA_FLOAT:
				float f; f = object.sValue.f;
				m_actionEtatEcriture.reset( new ActionEtatEcriture<float>(m_equipment, adr, f, "") );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
				break;
			case DEVIO_DATA_DOUBLE:
				double d; d = object.sValue.d;
				m_actionEtatEcriture.reset( new ActionEtatEcriture<double>(m_equipment, adr, d, "") );
				return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
				break;
			}
		}				
	}

	else if ( m_equipment.getTypeEquipement() == EQU_DOMINNO) // c'est un bloc de type Optimiseur, PID ou Courbe Chauffe
	{
		std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
		int adr;

		if(findTypeBloc(blocAdr) != INCONNU)
		{
			if(blocAdr.rfind("_") != std::string::npos) // On tire l'adresse de la ressource associée au bloc
			{
				size_t separ = blocAdr.rfind("_");
				std::istringstream iss( blocAdr.substr(separ+1) );
				iss >> adr;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): WriteData::Bad Config BlocAdress <Optimi> or <PID> or <CourbeChauffe> ")% m_equipment.id;
				return Failed;
			}

		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): WriteData::Bad Config BlocAdress <Optimi> or <PID> or <CourbeChauffe> ")% m_equipment.id;
			return Failed;
		}
		// ******** OPTMISEUR **********
		if(findTypeBloc(blocAdr) == OPTI)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Please Use XML Module to Write on OPTMISEUR")% m_equipment.id;
			return Failed;
		}
		//********* PID ********************
		else if(findTypeBloc(blocAdr) == PID)
		{
			m_actionEtatEcriture.reset( new ActionEtatEcriture<long>(m_equipment, adr,0, constructTramePID().c_str()) );
			return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
		}
		//********* Courbe Chauffe *********************
		else if (findTypeBloc(blocAdr) == COURBE_CHAUFFE)
		{
			m_actionEtatEcriture.reset( new ActionEtatEcriture<long>(m_equipment, adr,0, constructTrameCourbeChauff().c_str()) );
			return startSubAction( castDevIOSharedPtr(m_actionEtatEcriture) );
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): WriteData::Bad Config <Optimi> or <PID> or <CourbeChauffe> ")% m_equipment.id;
			return Failed;
		}
	}
	m_equipment.setRequeteEnAttente(ADR_STATUT);
	return StillActive;
}
//****************  MAKE TRAME COURBE CHAUFFE ************************************
std::string ActionWriteData::constructTrameCourbeChauff()
{
	// ETAT ! <09> Num<09>Z<09>Td1_Td2_Td3_TdMax_Te1_Te2_Te3_TdMin_cassure(bool)<09>
	std::ostringstream oss;
	std::vector<std::string> vect;
	
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		std::ostringstream trame;
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		std::istringstream iss( (PSZ)object.aucAddress );
		int adr; iss >> adr;
		switch(adr)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
			trame << object.sValue.f << "_";
			vect.push_back(trame.str());
			break;
		case 9:
			trame << object.sValue.b;
			vect.push_back(trame.str());
			break;
		default:
			break;
		}
	}

	oss << "Z"<< m_equipment.getSeparateur();

	for ( size_t j = 0; j <=vect.size(); ++j )
	{
		oss << vect[j];
	}
	oss << m_equipment.getSeparateur();
	return oss.str(); // Z<09>Td1_Td2_Td3_TdMax_Te1_Te2_Te3_TdMin_cassure(bool)<09>
}
//****************  MAKE TRAME PID ************************************
std::string ActionWriteData::constructTramePID()
{
	//ETAT<09>Num<09>Kp <09> Ki <09> Kd <09> Corp <09> Cori <09> Cord <09> Limi  <09> Tbou  <09> wxyz (Short) <09>
	std::ostringstream oss;
	std::vector<std::string> vect;
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		std::ostringstream trame;
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		std::istringstream iss( (PSZ)object.aucAddress );
		int adr; iss >> adr;
		switch(adr)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
			trame << object.sValue.f << m_equipment.getSeparateur();
			vect.push_back(trame.str());
			break;
		case 9:
			trame << std::setw( 4 ) << std::setfill( '0' ) << object.sValue.s << m_equipment.getSeparateur(); // 4 Digits "WXYZ"
			vect.push_back(trame.str());
			break;
		default:
			break;
		}
	}

	for ( size_t j = 0; j <=vect.size(); ++j )
	{
		oss << vect[j];
	}
		
	return oss.str(); //Kp <09> Ki <09> Kd <09> Corp <09> Cori <09> Cord <09> Limi  <09> Tbou  <09> wxyz (Short) <09>
}
//****************************  Type de Block ********************************
ActionWriteData::TypeBloc ActionWriteData::findTypeBloc(std::string blocAdress)
{
	TypeBloc type(INCONNU);

	if(blocAdress.find(BLOC_PREFIX_OPTIMI) != std::string::npos )
	{
		type = OPTI;
	}
	else if(blocAdress.find(BLOC_PREFIX_COURBE) != std::string::npos )
	{
		type = COURBE_CHAUFFE;	
	}
	else if(blocAdress.find(BLOC_PREFIX_PID) != std::string::npos)
	{
		type = PID;
	}

	return type;
}
//**************************************************************************
Action::Result ActionWriteData::processEvent(const EventEndSubAction & event)
{
	if(m_actionEtatEcriture.get())
	{
		m_actionEtatEcriture.reset();

		if ( event.result == Failed )
		{
			return Failed;
		}
	
		return Completed;
	}
	return Failed;
}

} }

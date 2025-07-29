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

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "Interface.h"
#include "Equipment.h"
#include "CONNIT.h"

namespace DevIO { namespace ObjeniousIE {
// class ActionDiscovery
ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}
Equipment & ActionDiscovery::equipment() const
{
	return m_equipment;
}
std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}
void ActionDiscovery::clean()
{
	Action::clean();
	m_discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION;
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
}
Action::Result ActionDiscovery::start()
{
	if ( !checkEquipmentConnected() )
	{
		m_discoveredEquipment.setState(DEVIO_EQUIPMENT_DISCONNECTION);
		m_discoveredEquipment.apply(m_discoveryRequest.data());
		
	}
	USHORT usErreur = DiscoveryObjenious();
	if(usErreur!=DEVIO_OK){return Failed;}
	else
	return Completed;
}
bool ActionDiscovery::isFr()
{
	return Interface::global().parameters[Interface::ParamEqFr].in((PSZ)m_discoveryRequest.data()->aucEquipmentParameters).isSet();
}
USHORT ActionDiscovery::DiscoveryObjenious()
{
	USHORT usErreur = DEVIO_OK;
	//Create decoder
	std::unique_ptr<DevIO::IoT::IDecoder> pDecoder( Interface::global().decoderFactory.createDecoder(&Interface::global(),m_equipment.getEquipmentType(), 0, Interface::global().serverName()) );
	if( pDecoder.get() == nullptr )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Decoder Not Found !!") % m_equipment.id;
		usErreur = DEVIO_NOT_SUPPORTED;
		return usErreur;
	}

	bool bFr = isFr();
	bool isBlocConfig = false;
	DevIO::kit::DiscoveredHistorical discoHistoMesure;
	discoHistoMesure.setAddress(ADD_HISTO_OBJ);
	discoHistoMesure.setName(ADD_HISTO_OBJ);

	std::string block = ADD_BLOC;
	DevIO::kit::DiscoveredBloc bloc;
	bloc.setAddress(block);
	bloc.setParameters("");
	bloc.sHeaderIO.ulPeriodicity = 0;
	bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	
	std::string blockConfig = ADD_BLOC_CONFIG;
	DevIO::kit::DiscoveredBloc blocConfig;
	blocConfig.setAddress(blockConfig);
	if (Interface::global().isPayLoad())
		blocConfig.setParameters("-SINGLEWRITE");
	else
		blocConfig.setParameters("");
		blocConfig.sHeaderIO.ulPeriodicity = 0;
		blocConfig.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

	pDecoder->DataDiscovery(bloc,discoHistoMesure,blocConfig,bFr,isBlocConfig,m_equipment.getEquipmentType(),Interface::global().isPayLoad());
	
	// Ajout bloc de configuration.
	Interface::global().decoderFactory.insertBlocDownlinkData(blocConfig, m_equipment.getEquipmentType(), "", "", bFr, isBlocConfig);

	if(isBlocConfig){m_discoveredEquipment.add(blocConfig);}
	m_discoveredEquipment[DEVIO_ID_PARAMETER_DESCRIPTION] = (PCHAR)m_discoveryRequest->aucEquipmentDescription;
	m_discoveredEquipment.add(bloc);
	m_discoveredEquipment.add(discoHistoMesure);
	m_discoveredEquipment.setState(DEVIO_OK);
	m_discoveredEquipment.apply(m_discoveryRequest.data());
	return usErreur;
}
} }

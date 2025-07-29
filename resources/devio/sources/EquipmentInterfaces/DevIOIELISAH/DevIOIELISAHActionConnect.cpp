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
   #pragma warning( disable : 4786 4275 4251 )
#endif


//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOIELISAHActionConnect.h"
#include "DevIOIELISAHEquipments.h"
//#include "DevIOIELISAHEquipment.h"
#include "DevIOIELISAHInterface.h"



//-----------------------------------------------------------------------------
// DevIOIELISAHActionConnect class
//-----------------------------------------------------------------------------
DevIOIELISAHActionConnect::DevIOIELISAHActionConnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest( connectRequest )
	, m_usEquipmentIndex( usEquipmentIndex )
	, m_active( FALSE )
{
}

BOOL DevIOIELISAHActionConnect::active()
{
	return m_active;	
}

VOID DevIOIELISAHActionConnect::start (DevIOIELISAHEquipment & equipment )
{
	m_active = FALSE;

	//Vérif du nécessaire de connexion si l'équipement n'est pas connecté
	if( !equipment.connected() )
	{
		//Arguments de cnx
		if( !EquipementParameters((const char *)m_connectRequest->sEquipment[m_usEquipmentIndex].aucParameters, equipment) )
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Bad parameters" );
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_BAD_CONFIG;
			return;
		}
		//Test port
		if( !equipment.testPort( ) )
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n COM allready used" );
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_BAD_CONFIG;
			return;			
		}
		//création de la fenêtre
		if( !equipment.createWin() )
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Erreur creation window" );
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_NO_OK;
			return;
		}
	}

	// Check if the connection is already connected	
	if( equipment.connected() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already connected" );
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return;
	}
	
	if( equipment.stopping() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment interface stopping, connection refused" );
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	equipment.setTimeout( m_connectRequest->sEquipment[m_usEquipmentIndex].ulTimeOut );

	// Indiquer que l'équipement est connecté
	m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	equipment.connected( TRUE );	
}

bool DevIOIELISAHActionConnect::EquipementParameters(const std::string &equipementParam, DevIOIELISAHEquipment &equipment)
{
std::string token,line;
USHORT nbParam=0;
std::vector <std::string> vecStr;

	line = equipementParam;

	while ( !line.empty() )
	{
	  size_t pos = line.find_first_of('|');
	  if ( pos == std::string::npos )
	  {
		token = line;
		line = "";
	  }
	  else
	  {
		token = line.substr( 0, pos );
		line.erase( 0, pos + 1 );
	  } 
	  ++nbParam;
	  vecStr.push_back(token);
	}

	if( nbParam >= equipment.e_max )
	{
		equipment.setParam( vecStr );

		return true;
	}
	else
		return false;
}

VOID DevIOIELISAHActionConnect::processEvent( DevIOIELISAHEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}

VOID DevIOIELISAHActionConnect::clean( DevIOIELISAHEquipment & equipment, USHORT state)
{
}
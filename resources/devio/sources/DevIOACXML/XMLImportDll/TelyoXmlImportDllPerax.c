#pragma warning(disable: 4091) 
#include "DevIo.h"
#include "DevIoKit.h"

#include <stdio.H>
#include "serv.h"
#include "DevIO_srv.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

extern VOID TelyoImportResult(PTELYO_XML_DEVICE_REQUEST psRequest,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						USHORT usErreurModel,
						BOOL bNewChild );
extern USHORT  DevIODiscoveryStop(HANDLE psHandle, _DEVIO_EQUIPMENT sDevioEquipment,
								USHORT usStatus);

USHORT TelyoStartPeraxEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
CHAR achBufferCmd[1024];
INT result;
_DEVIO_PASSPORT sEquipmentPassport;
USHORT usErreur;
PCHAR pchTransformSheet;

	usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName, DEVIO_NO_HANDLE, &sEquipmentPassport);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	//Bloc histo ?
	if( strstr(sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
		pchTransformSheet = "perax_2_devio_ihdc.xsl";
	else
		pchTransformSheet = "perax_2_devio.xsl";


	_snprintf( achBufferCmd, sizeof achBufferCmd, "msxsl \"%s\" %s -o \"%s\" equipment=%s", achImportPathFile, pchTransformSheet, psDevice->achFileXmlResponse, psDevice->achName );
	DevIOLogMsg("TelyoStartPeraxEquipmentImport","Command line : %s",achBufferCmd);
	result = system( achBufferCmd );
	DevIOLogMsg("TelyoStartPeraxEquipmentImport","System : %d",result);

	if ( !result )
	{
		psDevice->psXMLResultDocument = xmlReadFile( psDevice->achFileXmlResponse, NULL, 1 );

		if ( psDevice->psXMLResultDocument )
		{
			psDevice->psXMLNodeDevIOUpdate = xmlDocGetRootElement( psDevice->psXMLResultDocument );

			if ( psDevice->psXMLNodeDevIOUpdate )
			{
				TelyoImportResult( psDevice, &sDevioEquipment, DEVIO_OK, FALSE );

				// fermeture final du résultat de l'import..
				DevIODiscoveryStop(psDevice,sDevioEquipment,DEVIO_OK);
			}
		}
	}

return result == 0 ? DEVIO_OK : DEVIO_NO_OK;
}

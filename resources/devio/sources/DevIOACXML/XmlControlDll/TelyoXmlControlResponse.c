/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlDiscoveryDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'auto découverte d'équipements
//   pilotés par DEVIO dans le cadre du projet TELYO III 
// 	(ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlDiscoveryDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			29/08/2007

// Rq : DevIO est un produit déposé à l'Agence de Protection des Programmes.
//
/******************************************************************************/
#pragma warning(disable: 4091) 
#define INCL_BASE

#include <windows.h>	       

#include <direct.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>
 
#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIoIdParameters.h"


#include "libxml/parser.h"
#include "libxml/tree.h"
#include "libxml/xmlsave.h"

#include "DevIODbManagement.h"
#include "TelyoXmlDiscoveryImportSetupDll.h"

extern VOID TelyoControlResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,
					    USHORT usErreur,USHORT usIOCtrResult,PCHAR pcChannelName, USHORT usChannelState);
extern DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);

DEVIO_DISCOVERY USHORT DevIODiscoveryStop(PTELYO_XML_CONTROL_REQUEST psRequest,_DEVIO_EQUIPMENT sDevioEquipment, USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
xmlDocPtr psXMLDocument;
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;

	DevIOLogMsg("DevIODiscoveryStop (XmlControl)","eq %s Status %u IoctrState %u",psRequest->achEquipmentName,usStatus,psRequest->usIoctrlResult);

	usErreur = usStatus;
	if((psRequest->bConnect)&&(usErreur != DEVIO_EQUIPMENT_DISCONNECTION)&&(psRequest->bDisconnectOnExit))
	{
		DevIOLogMsg("DevIODiscoveryStop (XmlControl)","Disconnect %s",psRequest->achEquipmentName);
		// c'est ce service qui a connecté, donc par défaut on déconnecte..
		DevIODisconnect2(psRequest->achEquipmentName,DEVIO_NO_HANDLE,
								DEVIO_ASYNCHRONE ,	// timeout, session = par défaut dans la base
								NULL,NULL,NULL,NULL,NULL);

	}

	psXMLDocument = xmlReadFile( psRequest->achRepFileControlDll, NULL, 1 );

	if(psXMLDocument)
	{
		TelyoControlResult(psRequest->achRepFileControlDll,psXMLDocument,usStatus,psRequest->usIoctrlResult,psRequest->achChannelName,psRequest->usChannelState); 
		xmlFreeDoc(psXMLDocument);
	}
	strcpy(achFileRename, psRequest->achRepFileControlDll);
	// on renomme le fichier en ".ENDED"
	pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		strcpy(pchDot,FILE_REQUEST_DONE);
		iRet = TelyoFileRename( psRequest->achRepFileControlDll, achFileRename );
	}
	// on libère ce que l'on a alloué :
	DevIOLogMsg("DevIODiscoveryStop (C)","DevIOMemFree psRequest");

	DevIOMemFree((PCHAR)psRequest);
	psRequest = 0;
return(usErreur);
}


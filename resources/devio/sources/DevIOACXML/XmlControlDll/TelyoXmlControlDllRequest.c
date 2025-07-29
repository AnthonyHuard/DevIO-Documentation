
/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlControlDllRequest			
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
// (c) Technilog - Gif Sur Yvette -    E.DECKE			21/08/2007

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

#include "DevIODbManagement.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"

extern TELYO_CONTROL_CONTEXT TelyoControl;	// contexte de données globales de la DLL
extern USHORT TelyoNumType2Id(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevIOId);
extern VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8);
extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;



VOID TelyoXMLSetMsgErrorOnNodeName(xmlNode *psNodeStart,PCHAR nodeFindName,USHORT usErreur)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
xmlNode *psNode = NULL;
	

	for (psNode = psNodeStart; psNode ; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE)
		{
			if(_stricmp(psNode->name,nodeFindName) == 0 )	
			{
				// mettre à jour le "ResultatDecouverte" sur le Noeud
				sprintf(achAttributValue,"%u",usErreur);
				psAttribute =  xmlSetProp(psNode, BAD_CAST XML_ATTRIBUT_RESULT,
								BAD_CAST  achAttributValue);

				if(!psAttribute)
				{
					// l'attribut n'existe pas => on le crée...
					psAttribute =  xmlNewProp(psNode, BAD_CAST XML_ATTRIBUT_RESULT,
										BAD_CAST  achAttributValue);
				}
				break;
			}
		}
		TelyoXMLSetMsgErrorOnNodeName(psNode->children,nodeFindName,usErreur);
	}
}
VOID TelyoXMLSetMsgChannelOnNodeName(xmlNode *psNodeStart,PCHAR nodeFindName,USHORT usChannelState,PCHAR pcChannelName)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
xmlNode *psNode = NULL;
	

	for (psNode = psNodeStart; psNode ; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE)
		{
			if(_stricmp(psNode->name,nodeFindName) == 0 )	
			{
				// mettre à jour le "ChannelState" sur le Noeud
				if(strlen(pcChannelName))
				{
					sprintf(achAttributValue,"%u",usChannelState);
				}
				else
				{
					sprintf(achAttributValue,"");
				}
				psAttribute =  xmlSetProp(psNode, BAD_CAST XML_ATTRIBUT_CHANNEL_STATE,
								BAD_CAST  achAttributValue);

				if(!psAttribute)
				{
					// l'attribut n'existe pas => on le crée...
					psAttribute =  xmlNewProp(psNode, BAD_CAST XML_ATTRIBUT_CHANNEL_STATE,
										BAD_CAST  achAttributValue);
				}
				// mettre à jour le "ChannelName" sur le Noeud
				sprintf(achAttributValue,"%s",pcChannelName);
				psAttribute =  xmlSetProp(psNode, BAD_CAST XML_ATTRIBUT_CHANNEL_NAME,
								BAD_CAST  achAttributValue);

				if(!psAttribute)
				{
					// l'attribut n'existe pas => on le crée...
					psAttribute =  xmlNewProp(psNode, BAD_CAST XML_ATTRIBUT_CHANNEL_NAME,
										BAD_CAST  achAttributValue);
				}
				break;
			}
		}
		TelyoXMLSetMsgChannelOnNodeName(psNode->children,nodeFindName,usChannelState,pcChannelName);
	}
}

VOID TelyoControlResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,
					    USHORT usErreur,USHORT usIOCtrResult, PCHAR pcChannelName, USHORT usChannelState)
{
CHAR achFileXmlResponse[MAX_PATH+1];
CHAR achFileBusyResponse[MAX_PATH+1];
PSZ pszDirRequest;
PCHAR pchDot;
INT iRet;
xmlNode *psXMLRootElement;

	// fin de l'auto configuration, on crée le fichier associé à la réponse.	
	// référence de la demande XML
	// référence fichier de la réponse qui sera associée
	pszDirRequest = strstr(	pcXmlFileName,DIR_REQUEST_XML);
	
	if(pszDirRequest)
	{
		// X:/xx/xx/xxxxx/request/xxx.xml
		*(pszDirRequest - 1 ) = 0 ; // on remplace le '\' précédent
		strcpy(achFileBusyResponse,pcXmlFileName);
		*(pszDirRequest - 1 ) = '\\';
		strcat(achFileBusyResponse,"\\");
		strcat(achFileBusyResponse,DIR_RESPONSE_XML);
		strcat(achFileBusyResponse,"\\");
		strcat(achFileBusyResponse,&pszDirRequest[strlen(DIR_REQUEST_XML)+1]);
	}

	// on descent la demande XML d'auto configuration dans le fichier résultat,
	// après avoir mis à jour le compte rendu..
	psXMLRootElement = xmlDocGetRootElement(psXMLDocument);
	TelyoXMLSetMsgErrorOnNodeName(psXMLRootElement,XML_NODE_DEVIO_CALL,usErreur);
	TelyoXMLSetMsgErrorOnNodeName(psXMLRootElement,XML_NODE_DEVICE,usErreur);
	TelyoXMLSetMsgChannelOnNodeName(psXMLRootElement,XML_NODE_DEVICE,usChannelState,pcChannelName);
	if(usErreur)
		TelyoXMLSetMsgErrorOnNodeName(psXMLRootElement,XML_NODE_IOCTR,usErreur);
	else
		TelyoXMLSetMsgErrorOnNodeName(psXMLRootElement,XML_NODE_IOCTR,usIOCtrResult);


	xmlSaveFormatFileEnc(achFileBusyResponse,psXMLDocument, "UTF-8",1);

		// on renomme le fichier en ".XML"
	strcpy(achFileXmlResponse,achFileBusyResponse);
	pchDot = strstr(achFileXmlResponse,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		strcpy(pchDot,FILE_REQUEST_XML);
		iRet = TelyoFileRename( achFileBusyResponse, achFileXmlResponse );
	}
}



// traitement de la demande d'auto découverte, fournie sous forme d'un fichier XML dédié à TELYO III
//
/*

<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDiscoveryRequest>
	<Device Name ="Ascii Value" Pin ="Ascii Value" Model ="Acsii value">
		<DeviceParameters  Address="Ascii string">
		</ DeviceParameters>
		<DeviceCall> 
			<Call Address= "Ascii String" Parameters="Ascii String" >
			</Call>
		</DeviceCall>
		<Import Tool="Ascii string" PathFile="" >
		</ Import >
	</Device >
< Device>
</ Device>
</ DevioDiscoveryRequest >

#define XML_NODE_DEVIO_DISCOVERY_REQUEST	"DevioDiscoveryRequest"
#define XML_NODE_DEVICE						"Device"
#define XML_ATTRIBUT_NAME					"Name"
#define XML_ATTRIBUT_PIN					"Pin"
#define XML_ATTRIBUT_MODEL					"Model"
#define XML_NODE_DEVICE_PARAMETERS			"DeviceParameters"
#define XML_ATTRIBUT_ADDRESS				"Address"
#define XML_ATTRIBUT_PARAMETERS				"Parameters"
#define XML_ATTRIBUT_DEVICE_CALL			"DeviceCall"
#define XML_NODE_CALL						"Call"
#define XML_NODE_IMPORT						"Import"
#define XML_ATTRIBUT_TOOL					"Tool"
#define XML_ATTRIBUT_PATHFILE				"PathFile"
*/


VOID TelyoXMLParse(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,
				   PTELYO_XML_CONTROL_REQUEST *ppsRequest,xmlNode *psNodeStart,
				   PUSHORT pusErreur,PSZ pszErrorMsg)
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;

	for (psNode = psNodeStart; psNode && !*pusErreur; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE)
		{
			DevIOLogMsg("TelyoXMLParse","psNode->name = %s",psNode->name);

			if(_stricmp(psNode->name,XML_NODE_DEVIO_CALL) == 0 )	
			{
				*ppsRequest = (PTELYO_XML_CONTROL_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_CONTROL_REQUEST) );

				if(*ppsRequest)
				{
					memset(*ppsRequest,0,sizeof(TELYO_XML_CONTROL_REQUEST) ); // pas d'équipement au départ de l'analyse
					memcpy((*ppsRequest)->achRepFileControlDll,pcXmlFileName,min(strlen(pcXmlFileName),MAX_PATH+1));
					(*ppsRequest)->bDisconnectOnExit = TRUE;
					(*ppsRequest)->bExitOnError = TRUE;
				}
				else
				{
					strcpy(pszErrorMsg,"System allocation error: ppsRequest");
					*pusErreur = DEVIO_SYSTEM_ERROR;
				}
			}
			else if((*ppsRequest) && _stricmp(psNode->name,XML_NODE_DEVICE) == 0 )
			{
				
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MNEMONIC);

				if(pchPropertie)
				{
					strcpy((*ppsRequest)->achEquipmentName,pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					sprintf(pszErrorMsg,"XML File %s not complete (Mnemonic)",pcXmlFileName);
					*pusErreur = TELYO_FILE_UNCOMPLETE;
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DISCONNECTONEXIT);

				if(pchPropertie)
				{
					if(strcmp(pchPropertie,"false")==0)
						(*ppsRequest)->bDisconnectOnExit = FALSE;
					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_EXITONERROR);

				if(pchPropertie)
				{
					if(strcmp(pchPropertie,"false")==0)
						(*ppsRequest)->bDisconnectOnExit = FALSE;
					xmlFree(pchPropertie);
				}	
			}	
			else if((*ppsRequest) && (_stricmp(psNode->name,XML_NODE_IOCTR) == 0 ))
			{
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_NUMBER);

				if(pchPropertie)
				{
					_DEVIO_EQUIPMENT sDevioEquipment;
					memset(&sDevioEquipment,0,sizeof(_DEVIO_EQUIPMENT));
					strcpy(sDevioEquipment.sHeader.aucName,(*ppsRequest)->achEquipmentName);
					(*ppsRequest)->usIoctrlFunction = atoi(pchPropertie);
					if(	((*ppsRequest)->usIoctrlFunction >= DEVIO_READ_ALL_HISTORICALS_DATA)&&
						((*ppsRequest)->usIoctrlFunction < DEVIO_MAX_IO_CONTROL)	)
						*pusErreur = DevIODBStartEquipmentControl(TelyoControl.sParameters.hDiscoveryDLL,(*ppsRequest),sDevioEquipment );
					else
						*pusErreur = DEVIO_BAD_PARAMETERS;

					xmlFree(pchPropertie);
				}
				else
				{
					sprintf(pszErrorMsg,"XML File %s not complete (Mnemonic)",pcXmlFileName);
					*pusErreur = TELYO_FILE_UNCOMPLETE;
				}
			}
			else
			{
				*pusErreur = TELYO_FILE_XML_ERROR;
			}
		}
		if(!*pusErreur)
		{
			TelyoXMLParse(pcXmlFileName,psXMLDocument,ppsRequest,psNode->children,pusErreur,pszErrorMsg);
		}
	}
			
}

USHORT TelyoProcessControlRequest(PCHAR pcXmlFileName)
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
PTELYO_XML_CONTROL_REQUEST psRequest =  NULL;
USHORT usErreur=DEVIO_OK;
USHORT usRetry=0;

	strcpy(pszErrorMsg,"");

	do{

		psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

		DevIOLogMsg("TelyoProcessControlRequest","psXMLDocument = %p",psXMLDocument);

		if(psXMLDocument)
		{
			psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

			if(psXMLRootElement)
			{
				DevIOLogMsg("TelyoProcessControlRequest","psXMLRootElement = %p",psXMLRootElement);

				TelyoXMLParse(pcXmlFileName,psXMLDocument,&psRequest,psXMLRootElement,&usErreur,pszErrorMsg);			

				if(usErreur)
				{
					DevIOLogMsg("TelyoProcessControlRequest","usErreur = %u (1)",usErreur);
					
					// on n'a pas compris le fichier de demande
					TelyoControlResult(pcXmlFileName,psXMLDocument,usErreur,0,"",0);
 
					// on libère ce que l'on a alloué :
					if(psRequest)
					{
						DevIOMemFree((PCHAR)psRequest);
						psRequest = 0;
					}
				}
				else
				{
					DevIOLogMsg("TelyoProcessDiscoveryRequest","usErreur = %u (2)",usErreur);
				}
			}
			else
			{
				// PB... on n'a pas la racine !! : le fichier n'est pas encore complet ??
				sprintf(pszErrorMsg,"Root not found in %s",pcXmlFileName);
				DevIOLogMsg("TelyoProcessDiscoveryRequest","%s",pszErrorMsg);
				// on libère le document et on va le réouvrir...
				xmlFreeDoc(psXMLDocument);
				Sleep(1000);
	//			DevIOSetErrorTags(TELYO_BAD_MODEL,pszErrorMsg);
			}

	//ED le 1/11/2007 : le docuemnt est libéré sur erreur de connexion ou sur début d'auto découverte
	//ED le 1/11/2007 : xmlFreeDoc(psXMLDocument);
		}
		else
		{
			// PB... on n'a pas tout...
			sprintf(pszErrorMsg,"XML File %s syntax error.",pcXmlFileName);
	//		DevIOSetErrorTags(TELYO_FILE_XML_ERROR,pszErrorMsg);
		}

	}while(!psXMLRootElement && (usRetry++ < 2 )); //  ED le 25/4: CGI fournit des fichiers qui durant un transitoire..ne sont pas complets ?..on va ainsi le savoir..

return(usErreur);
}

// Thread d'interception des demandes d'auto découverte, reçues sous forme de fichier XML.

DWORD WINAPI ControlThreadProcessRequest(LPVOID unused)
{
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileControlDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
USHORT usErreur;

	// ce thread vient d'être activé par la fonction DevIODiscoverySetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes.

	while(1)
	{
		sprintf(achRepFileControlDll,"%s\\%s\\%s\\*%s",TelyoControl.achRootPathXml,
														DIR_CONTROL_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileControlDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileControlDll,"%s\\%s\\%s\\%s",TelyoControl.achRootPathXml,
										DIR_CONTROL_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileControlDll ))
			{
				// on a trouvé au moins un fichier de demande...
				// on traite la demande
				DevIOLogMsg("ControlThreadProcessRequest","Request Control %s",sJobInfos.cFileName);

				
				DevIOLogMsg("ControlThreadProcessRequest","Start Control %s",sJobInfos.cFileName);
				// on renomme le fichier en ".BUSY"
				strcpy(achFileRename,achRepFileControlDll);
				pchDot = strstr(achFileRename,FILE_REQUEST_XML);
				
				if(pchDot)
				{
					strcpy(pchDot,FILE_REQUEST_BUSY);
					DevIOLogMsg("ControlThreadProcessRequest","FILE_REQUEST_BUSY");

					iRet = TelyoFileRename( achRepFileControlDll, achFileRename );
				}

				// on a trouvé au moins un fichier de demande...
				// on traite la demande qui est en BUSY
				strcpy(achRepFileControlDll,achFileRename);

				usErreur = TelyoProcessControlRequest(achRepFileControlDll);

				DevIOLogMsg("ControlThreadProcessRequest","end Control %s",sJobInfos.cFileName);

				if(usErreur)
				{
					// on renomme le fichier en ".ENDED"
					strcpy(achFileRename,achRepFileControlDll);
					pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
					
					if(pchDot)
					{
						strcpy(pchDot,FILE_REQUEST_DONE);
						DevIOLogMsg("ControlThreadProcessRequest","FILE_REQUEST_DONE");

						iRet = TelyoFileRename( achRepFileControlDll, achFileRename );
					}
				}
				
			}
		}		

		if (WaitForSingleObject(TelyoControl.hsemStop,  1000) != WAIT_TIMEOUT)
			break;
	}

	CloseHandle(TelyoControl.hsemStop);

	TelyoControl.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}


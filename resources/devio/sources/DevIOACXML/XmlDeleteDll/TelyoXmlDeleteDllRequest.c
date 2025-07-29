/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlDeleteDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'auto configuration d'équipements
//   pilotés par DEVIO dans le cadre du projet TELYO III 
// 	(ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlDeleteDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    C.THOMAS			18/11/2008

// Rq : DevIO est un produit déposé à l'Agence de Protection des Programmes.
//
/******************************************************************************/
#pragma warning(disable: 4091) 
#define INCL_BASE

#include <windows.h>	       

#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"


extern TELYO_CONTROL_CONTEXT TelyoDelete;	// contexte de données globales de la DLL

VOID TelyoXMLSetErrorOnNode(xmlNode *psNode,USHORT usErreur)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achAttributValue,"%u",usErreur);
	psAttribute =  xmlSetProp(psNode, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
					BAD_CAST  achAttributValue);

	if(!psAttribute)
	{
		// l'attribut n'existe pas => on le crée...
		psAttribute =  xmlNewProp(psNode, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
							BAD_CAST  achAttributValue);
	}
}


VOID TelyoSetupResult( PCHAR pcXmlFileName, xmlDocPtr psXMLDocument, xmlNode *psXMLRootElement, USHORT usErreur )
{
CHAR achFileXmlResponse[MAX_PATH+1];
PSZ pszDirRequest;

	// fin de l'auto configuration, on crée le fichier associé à la réponse.	
	// référence de la demande XML
	// référence fichier de la réponse qui sera associée
	pszDirRequest = strstr(	pcXmlFileName,DIR_REQUEST_XML);
	
	if(pszDirRequest)
	{
		// X:/xx/xx/xxxxx/request/xxx.xml
		*(pszDirRequest - 1 ) = 0 ; // on remplace le '\' précédent
		strcpy(achFileXmlResponse,pcXmlFileName);
		*(pszDirRequest - 1 ) = '\\';
		strcat(achFileXmlResponse,"\\");
		strcat(achFileXmlResponse,DIR_RESPONSE_XML);
		strcat(achFileXmlResponse,"\\");
		strcat(achFileXmlResponse,&pszDirRequest[strlen(DIR_REQUEST_XML)+1]);
	}

	// on descent la demande XML d'auto configuration dans le fichier résultat,
	// après avoir mis à jour le compte rendu..
	TelyoXMLSetErrorOnNode(psXMLRootElement,usErreur);

	xmlSaveFormatFileEnc(achFileXmlResponse,psXMLDocument, "UTF-8",1);
}


VOID TelyoXMLParse( PCHAR pcXmlFileName, xmlDocPtr psXMLDocument,
					PTELYO_XML_DEVICE_REQUEST *ppsDevice, xmlNode *psNodeStart,
					PUSHORT pusErreur, PSZ pszErrorMsg )
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;
_DEVIO_ID	sId;

	for (psNode = psNodeStart; psNode && !*pusErreur; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			DevIOLogMsg("TelyoXMLParse","psNode->name = %s",psNode->name);

			if(_stricmp(psNode->name,XML_NODE_DEVIO_DELETE_REQUEST) == 0 )	
			{
				*ppsDevice = (PTELYO_XML_DEVICE_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_DEVICE_REQUEST) );

				if(*ppsDevice)
				{
					int i;
					memset(*ppsDevice,0,sizeof(TELYO_XML_DEVICE_REQUEST) ); // pas d'équipement au départ de l'analyse
					strcpy((*ppsDevice)->achName,"????");
					strcpy((*ppsDevice)->achModel,"????");
					for (i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i)
					{
						(*ppsDevice)->usCallKind[i] = TELYO_UNKNOWN_KIND;
						strcpy((*ppsDevice)->achCallAddress[i],"????");
					}
					

					(*ppsDevice)->psXMLNodeDevIOUpdate = psNode;
				}
				else
				{
					strcpy(pszErrorMsg,"System allocation error: ppsDevice");
					*pusErreur = DEVIO_SYSTEM_ERROR;
				}
			}
			else if((*ppsDevice) && _stricmp(psNode->name,XML_NODE_DEVICE) == 0 )
			{
				// Noeud DEVICE
				// les fonctions de génération des comptes rendus d'auto découverte et d'import sont similaire
				// il faut distinguer les cas 
				(*ppsDevice)->usDiscoveryImportSetup = TELYO_DELETE;

				(*ppsDevice)->psXMLDocument		= psXMLDocument;
				(*ppsDevice)->psXMLRootElement	= psNodeStart;

				// On extrait les attributs de l'équipement :
				// son nom de jeune fille	
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_NAME);

				if (pchPropertie == NULL)
				{
					*pusErreur = DEVIO_BAD_PARAMETERS;
					return;
				}
				char* pt = pchPropertie;
				while (*pt != 0 && (isalnum(*pt) || *pt == '_')) pt += 1;
				if (*pt != 0 || (pt - pchPropertie) > DEVIO_LEN_OBJECT_NAME)
				{
					xmlFree(pchPropertie);
					*pusErreur = DEVIO_BAD_PARAMETERS;
					return;
				}
				strcpy((*ppsDevice)->achName, pchPropertie);
				xmlFree(pchPropertie);

				if( strlen( (*ppsDevice)->achName) )
				{
					//*pusErreur = DevIoDBSuppress( (*ppsDevice)->achName, DEVIO_NO_HANDLE, &sId, TRUE );
					*pusErreur = DevIODBStartEntityDelete( (*ppsDevice)->achName, &sId );
				}
			}
		}

		if(!*pusErreur)
		{
			TelyoXMLParse( pcXmlFileName, psXMLDocument, ppsDevice, psNode->children, pusErreur, pszErrorMsg );
		}
	}
			
}


VOID TelyoProcessDeleteRequest( PCHAR pcXmlFileName, PUSHORT pusErreur )
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];

USHORT usErreur=DEVIO_OK;
PTELYO_XML_DEVICE_REQUEST psDevice =  NULL;

	*pusErreur = DEVIO_OK;

	psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(psXMLDocument)
	{
		psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		if(psXMLRootElement)
		{
			TelyoXMLParse( pcXmlFileName, psXMLDocument, &psDevice, psXMLRootElement, pusErreur, pszErrorMsg);

			// création du fichier associé à la réponse XML d'auto configuration
			TelyoSetupResult(pcXmlFileName, psXMLDocument,psXMLRootElement,*pusErreur);

		}
		else
		{
			// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
			sprintf(pszErrorMsg,"Root not found in %s",pcXmlFileName);
		}

		xmlFreeDoc(psXMLDocument);
	}
	else
	{
		// PB... on n'a pas tout...
		sprintf(pszErrorMsg,"XML File %s syntax error.",pcXmlFileName);
	}
}


// Thread d'interception des demandes d'auto configuration, reçues sous forme de fichier XML.
DWORD WINAPI DeleteThreadProcessRequest( LPVOID unused )
{
USHORT usErreur;
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileDiscoveryDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
HANDLE hSem;
LONG oldCount;

	hSem = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, "Global\\DEVIO_XML_SEM");

	// ce thread vient d'être activé par la fonction DevIODiscoverySetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes.

	while(1)
	{
		if (WaitForSingleObject(TelyoDelete.hsemStop,  1000) != WAIT_TIMEOUT)
			break;

		if (hSem != NULL && WaitForSingleObject( hSem, 1000 ) == WAIT_TIMEOUT)
			continue;

		sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\*%s",TelyoDelete.achRootPathXml,
														DIR_DELETE_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileDiscoveryDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\%s",TelyoDelete.achRootPathXml,
										DIR_DELETE_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileDiscoveryDll ))
			{
				// on a trouvé au moins un fichier de demande...
				// on traite la demande
				DevIOLogMsg("DeleteThreadProcessRequest","Request Delete %s",sJobInfos.cFileName);

				usErreur = DevIoDBRequest( "DevIODbDeleteXML.dll");

				if(!usErreur)
				{
					DevIOLogMsg("DeleteThreadProcessRequest","Start Delete %s",sJobInfos.cFileName);

					TelyoProcessDeleteRequest( achRepFileDiscoveryDll, &usErreur);
					DevIoDBRelease( "DevIODbDeleteXML.dll" ,usErreur);
					DevIOLogMsg("DeleteThreadProcessRequest","End Delete %s",sJobInfos.cFileName);
				}

				// on renomme le fichier en ".ENDED"
				strcpy(achFileRename,achRepFileDiscoveryDll);
				pchDot = strstr(achFileRename,FILE_REQUEST_XML);
				
				if(pchDot)
				{
					strcpy(pchDot,FILE_REQUEST_DONE);
					iRet = TelyoFileRename( achRepFileDiscoveryDll, achFileRename );
				}
			}
		}		

		ReleaseSemaphore(hSem, 1, &oldCount);
	}

	CloseHandle(hSem);
	CloseHandle(TelyoDelete.hsemStop);

	TelyoDelete.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}


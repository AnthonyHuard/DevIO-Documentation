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


extern USHORT TelyoNumType2Id(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevIOId);
extern VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8);
extern VOID UTF82Latin( PCHAR achAttributValueUTF8, INT iLen, PCHAR achAttributValue );
extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;



VOID TelyoXMLSetMsgErrorOnNode(xmlNode *psNode,USHORT usErreur,PSZ pszErrorMsg)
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

VOID TelyoDiscoveryResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  PTELYO_XML_DEVICE_REQUEST psDevice,USHORT usErreur,PSZ pszErrorMsg)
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
	TelyoXMLSetMsgErrorOnNode(psXMLRootElement,usErreur,pszErrorMsg);

	if(!strlen(pszErrorMsg) && psDevice != 0)
	{
		TelyoXMLSetMsgErrorOnNode(psDevice->psXMLNodeDevice,usErreur,pszErrorMsg);
		TelyoXMLSetMsgErrorOnNode(psDevice->psXMLNodeOthersEquipement,usErreur,pszErrorMsg);
	}

	xmlSaveFormatFileEnc(achFileXmlResponse,psXMLDocument, "UTF-8",1);
}

USHORT TelyoGetModelDeviceDiscovery(PCHAR pchEquipmentModel,_PDEVIO_EQUIPMENT psDevioEquipment)
{
USHORT usErreur = DEVIO_NOT_FOUND;
FILE *hFileModelsEquipments;
CHAR achFileModelsEquipments[MAX_PATH+1];
INT iNbRead;

	// Dans le cadre de TELYO III, les équipements soumis à une auto découverte sont pré-définis sous
	// la forme de "modèles" contenus dans une base de données dédiée à leur sauvegarde. Cette base
	// de données au format binaire DevIO (.dvo) est sauvegardé sous un répertoire fourni au Setup de 
	// la présente DLL (cf DevIODiscoverySetup).
	
	// Les équipements de la base de données des modéles sont de mnémoniques identiques aux mnémoniques
	// des modèles.

	// on parcourt le fichier des équipements pour trouver le modèle..
	sprintf(achFileModelsEquipments,"%s\\%s",TelyoDiscovery.achDirDbModels,DEVIO_DB_FILE_EQUIPMENT);
	DevIOLogMsg("TelyoGetModelDeviceDiscovery","Searching equipment %s in %s",pchEquipmentModel,achFileModelsEquipments);
	
	hFileModelsEquipments = fopen(achFileModelsEquipments,"rb");

	if(hFileModelsEquipments)
	{
		do{
			iNbRead = fread(psDevioEquipment,sizeof(_DEVIO_EQUIPMENT),1,hFileModelsEquipments);

			if(iNbRead)
			{
				if(_stricmp(psDevioEquipment->sHeader.aucName,pchEquipmentModel) == 0 )
				{
					// c'est notre modèle
					usErreur = DEVIO_OK;
					break; // on sort du  do{}while..
				}
			}

		}while(iNbRead);
	
	
		fclose(hFileModelsEquipments);
	}
	else
	{
		DevIOLogMsg("TelyoGetModelDeviceDiscovery","Unable to open %s",achFileModelsEquipments);
	}
	if ( usErreur )
		DevIOLogMsg("TelyoGetModelDeviceDiscovery","Error retrieving equipment %u",usErreur);

return(usErreur);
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
VOID TelyoDiscoveryResultDocumentEmpty(PTELYO_XML_DEVICE_REQUEST psRequest, _PDEVIO_EQUIPMENT psEquipment)
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNodeConnection;
xmlDtdPtr psXMLDtd = NULL;       // DTD pointer 
CHAR achNodeName[MAX_PATH+1];
USHORT usCmpConnexion;
_DEVIO_ID sDevIOId;
xmlAttrPtr	psAttribute;
xmlNodePtr  psNode;
_DEVIO_PASSPORT sEquipmentPassport;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
_DEVIO_VERSION sDevIOVersion;

	// On  créé donc le fichier XML associée à la réponse par défaut.. ce fichier est créé et sera utilisé dans le cas ou la 
	// demande d'auto-découverte n'aboutie pas..
	// création du document XML en mémoire
    psRequest->psXMLResultDocument = xmlNewDoc(BAD_CAST XML_VERSION);

	if(psRequest->psXMLResultDocument)
	{
		// Création du noeud Root = DevioUpdate
	    psRequest->psXMLNodeDevIOUpdate = xmlNewNode(NULL, BAD_CAST XML_NODE_DEVIO_DB_UPDATE);

		if(psRequest->psXMLNodeDevIOUpdate)
		{
			psNode = xmlDocSetRootElement(psRequest->psXMLResultDocument, psRequest->psXMLNodeDevIOUpdate);

			psRequest->psXMLResultRootElement = psRequest->psXMLNodeDevIOUpdate;

			// création du noeud Device
			psRequest->psXMLNodeDevice = xmlNewChild(psRequest->psXMLNodeDevIOUpdate, NULL, BAD_CAST XML_NODE_DEVICE, NULL);

			// création du noeud Parameters
			psRequest->psXMLNodeAllParameters = xmlNewChild(psRequest->psXMLNodeDevice,NULL,BAD_CAST XML_NODE_ALL_PARAMETERS, NULL);

			// on crée une branche OTHERS, sous le Device
			psRequest->psXMLNodeOthers = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_OTHERS, NULL);

			// on crée une branche OTHERS EQUIPEMENT, sous OTHERS
			psRequest->psXMLNodeOthersEquipement = xmlNewChild(psRequest->psXMLNodeOthers, NULL,
												BAD_CAST XML_NODE_EQUIPEMENT, NULL);

			// on crée une branche OTHERS ANA, sous OTHERS
			psRequest->psXMLNodeOthersAna = xmlNewChild(psRequest->psXMLNodeOthers, NULL,
												BAD_CAST XML_NODE_ESANALOGIQUES, NULL);

			// on crée une branche OTHERS LOG, sous OTHERS
			psRequest->psXMLNodeOthersLog = xmlNewChild(psRequest->psXMLNodeOthers, NULL,
												BAD_CAST XML_NODE_ESLOGIQUES, NULL);

			// on crée une branche OTHERS Historical, sous OTHERS
			psRequest->psXMLNodeOthersHisto = xmlNewChild(psRequest->psXMLNodeOthers, NULL,
												BAD_CAST XML_NODE_HISTORIQUES, NULL);

			// on crée une branche OTHERS Files, sous OTHERS
			psRequest->psXMLNodeOthersFile = xmlNewChild(psRequest->psXMLNodeOthers, NULL,
												BAD_CAST XML_NODE_PROGRAMMES_HORAIRES, NULL);

			Latin2UTF8(psRequest->achName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_MNEMONIC,
								BAD_CAST achAttributValueUTF8);
 
			psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement,
								BAD_CAST XML_ATTRIBUT_MNEMONIC,
								BAD_CAST achAttributValueUTF8);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_MODELE,
								BAD_CAST psRequest->achModel);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement,
								BAD_CAST XML_ATTRIBUT_MODELE,
								BAD_CAST psRequest->achModel);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_NUMERO_TELEPHONE,
				BAD_CAST  psRequest->achCallAddress);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_NUMERO_TELEPHONE,
				BAD_CAST  psRequest->achCallAddress);

			usErreur = DevIOGetPassport(psRequest->achName,DEVIO_NO_HANDLE,&sEquipmentPassport);
			
			if(!usErreur && sEquipmentPassport.psEquipment && psEquipment) //bug si équipement updaté avec un nouveau modèle qui n'existe pas!
			{
				for(usCmpConnexion = 0 ; usCmpConnexion < DEVIO_MAX_CHANNEL_EQ ; usCmpConnexion++)
				{
					if (psEquipment->ausChannelNumber[usCmpConnexion] != DEVIO_UNSIGNIFIANT)
					{
						// création des 8 noeuds détaillant les connexions possibles du Device
						//sprintf(achNodeName,"%s%u",XML_NODE_CONNECTION,usCmpConnexion+1);
						strcpy(achNodeName,XML_NODE_CONNECTION);
						psXMLNodeConnection = xmlNewChild(psRequest->psXMLNodeAllParameters,NULL, BAD_CAST achNodeName, NULL);

						if(psXMLNodeConnection)
						{
							// création des attributs Channel, Parameters et Address
							
							// le canal utilisé
							TelyoNumType2Id(DEVIO_CHANNEL,
									psEquipment->ausChannelNumber[usCmpConnexion],
									&sDevIOId);

							psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_CHANNEL,
																BAD_CAST sDevIOId.aucName);
							
							// les paramètres associé sur ce canal en appel sortant
							TelyoNumType2Id(DEVIO_CHANNEL_PARAMETERS,
									psEquipment->ausChannelParametersNumber[usCmpConnexion],
									&sDevIOId);

							Latin2UTF8(sDevIOId.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

							psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_PARAMETERS,
										BAD_CAST achAttributValueUTF8);
							
							if ( psEquipment )
								// le numéro de téléphone sur ce canal	
								psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_DEVICE_CALL,
											BAD_CAST psEquipment->aucCallAddress[usCmpConnexion]);
							else
								// le numéro de téléphone sur ce canal	
								psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_DEVICE_CALL,
											BAD_CAST psRequest->achCallAddress);
						}
					}
				}
			}

			// on crée une branche NoBlocks sous le Device
			psRequest->psXMLNodeNoBlock = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_NOBLOCKS, NULL);

			// on crée une branche  All Blocks sous le Device
			psRequest->psXMLNodeAllBlocks = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_ALL_BLOCKS, NULL);

			// on crée une branche  All Historicals sous le Device
			psRequest->psXMLNodeAllHistos = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_ALL_HISTORICALS, NULL);

			// on crée une branche  All Files sous le Device
			psRequest->psXMLNodeAllFiles = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_ALL_FILES, NULL);

			// Version de DevI/O
			DevIOGetVersion(&sDevIOVersion);
			sprintf(achAttributValue,"%u.%u.%s",
				sDevIOVersion.usVersion,sDevIOVersion.usRevision,sDevIOVersion.achPackNumber);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DEVIO,
									BAD_CAST  achAttributValue);

			// Version de la Dll ayant réalisé l'auto découverte
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DLL,
									BAD_CAST  TELYO_DISCOVERY_DLL_VERSION);

			// IE ayant réalisée l'auto découverte
			//
			
			sprintf(achAttributValue,"%s%s",DevIOSetGetServerName(NULL),
								psRequest->achInterfaceEquipment);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_IE_INTERFACE,
									BAD_CAST  achAttributValue);
			
		}
	}
}


VOID TelyoXMLParse(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,
				   PTELYO_XML_DEVICE_REQUEST *ppsDevice,xmlNode *psNodeStart,
				   PUSHORT pusErreur,PSZ pszErrorMsg)
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;

	for (psNode = psNodeStart; psNode && !*pusErreur; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE)
		{
			DevIOLogMsg("TelyoXMLParse","psNode->name = %s",psNode->name);

			if(_stricmp(psNode->name,XML_NODE_DEVIO_DISCOVERY_REQUEST) == 0 )	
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
				CHAR achPassword[DEVIO_LEN_PASSWORD+1];
				CHAR achUser[DEVIO_LEN_USER+1];
				BOOL bFind;

				// Noeud DEVICE
				// les fonctions de génération des comptes rendus d'auto découverte et d'import sont similaire
				// il faut distinguer les cas 
				(*ppsDevice)->usDiscoveryImportSetup = TELYO_DISCOVERY;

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

				// son code d'accès
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PIN);

				strcpy(achUser,"??");
				strcpy(achPassword,"??");

				if(pchPropertie)
				{
					strcpy((*ppsDevice)->achPin,pchPropertie);
					
					bFind = TelyoExtractUserPasswordPsz((*ppsDevice)->achPin,achUser,achPassword);

					if (bFind)
					{
						strcpy((*ppsDevice)->achUser, achUser);
						strcpy((*ppsDevice)->achPassword, achPassword);
					}

					xmlFree(pchPropertie);
				}

				// Son modèle d'équipement : Exemple : S50, S500, CLIP, FORCE...
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MODEL);

				if(pchPropertie)
				{
					strcpy((*ppsDevice)->achModel,pchPropertie);
					xmlFree(pchPropertie);
				}
			}
			else if((*ppsDevice) && (_stricmp(psNode->name,XML_NODE_DEVICE_PARAMETERS) == 0 ))
			{
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);

				if(pchPropertie)
				{
					UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS_EQUIPMENT, (*ppsDevice)->achProtocolAddress);
					//strcpy((*ppsDevice)->achProtocolAddress,pchPropertie);
					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);

				if(pchPropertie)
				{
					strcat((*ppsDevice)->achProtocolParameters,pchPropertie);
					xmlFree(pchPropertie);
				}

			}
			else if((*ppsDevice) && (_stricmp(psNode->name,XML_NODE_IMPORT) == 0 ))
			{
				PCHAR pchTool,pchPath;
				pchTool =  xmlGetProp(psNode,XML_ATTRIBUT_TOOL);
				pchPath = xmlGetProp(psNode,XML_ATTRIBUT_PATHFILE);
				if((pchTool)&&(pchPath))
				{
					strcpy((*ppsDevice)->achImportTool,pchTool);
					strcpy((*ppsDevice)->achImportPathFile,pchPath);
					xmlFree(pchTool);
					xmlFree(pchPath);
				}
			}
			else if((*ppsDevice) && (_stricmp(psNode->name,XML_NODE_CALL) == 0 ))
			{	
				int i = 0;

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_NUMCHANNEL);
				if (pchPropertie)
				{
					i = atoi( pchPropertie );
					// les numéros de canaux vont de 1 à 8 !
					if (i >= 1 && i <= DEVIO_MAX_CHANNEL_EQ)
					{
						// transforme le numéro de canal en indice
						i = i - 1; 
						(*ppsDevice)->usCallKind[i] = TELYO_MAX_CALL_KIND;
					}
					else
						i = DEVIO_MAX_CHANNEL_EQ;

					xmlFree(pchPropertie);
				}
				else
				{
					for (;i < DEVIO_MAX_CHANNEL_EQ && (*ppsDevice)->usCallKind[i] != TELYO_UNKNOWN_KIND; ++i);
				}

				if (i < DEVIO_MAX_CHANNEL_EQ)
				{
					pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);

					if(pchPropertie)
					{
						strcpy((*ppsDevice)->achCallAddress[i],pchPropertie);
						xmlFree(pchPropertie);
					}

					if ((*ppsDevice)->usCallKind[i] != TELYO_MAX_CALL_KIND)
					{
						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_KIND);
						if(pchPropertie)
						{
							(*ppsDevice)->usCallKind[i] = TelyoCallKindFromString( pchPropertie );
							xmlFree(pchPropertie);
						}
						else
							// absent: PSTN par defaut
							(*ppsDevice)->usCallKind[i] = TELYO_PSTN;
					}

					pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);
					if(pchPropertie)
					{
						strcpy((*ppsDevice)->achCallParameters[i], pchPropertie);
						xmlFree(pchPropertie);
					}
				}
			}
			else if ((*ppsDevice) && (_stricmp(psNode->name, XML_ATTRIBUT_DEVICE_CALL) == 0))
			{
			}
			else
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
				*pusErreur = DEVIO_SYSTEM_ERROR;
			}
		}

		if(!*pusErreur)
		{
			TelyoXMLParse(pcXmlFileName,psXMLDocument,ppsDevice,psNode->children,pusErreur,pszErrorMsg);
		}

		if (!*pusErreur && psNode->type == XML_ELEMENT_NODE && _stricmp( psNode->name, XML_NODE_DEVICE ) == 0 )
		{
			if( strlen( (*ppsDevice)->achName) && strlen( (*ppsDevice)->achModel ))
			{
				PSZ  pszExtension;
				PSZ  pszDirRequest;

				// call address vide, autorisee uniquement dans le cas TELYO_NULL_KIND
				if( strlen( (*ppsDevice)->achCallAddress[0] ) ||
					( !strlen( (*ppsDevice)->achCallAddress[0] ) && ( (*ppsDevice)->usCallKind[0] == TELYO_NULL_KIND ) ))
				{
					_DEVIO_EQUIPMENT sDevioEquipment;

					// référence de la demande XML
					strcpy((*ppsDevice)->achFileXmlRequest,pcXmlFileName);

					// référence fichier de la réponse qui sera associée
					pszDirRequest = strstr(	pcXmlFileName,DIR_REQUEST_XML);
					
					if(pszDirRequest)
					{
						// X:/xx/xx/xxxxx/request/xxx.xml
						*(pszDirRequest - 1 ) = 0 ; // on remplace le '\' précédent
						strcpy((*ppsDevice)->achFileXmlResponse,pcXmlFileName);
						*(pszDirRequest - 1 ) = '\\';
						strcat((*ppsDevice)->achFileXmlResponse,"\\");
						strcat((*ppsDevice)->achFileXmlResponse,DIR_RESPONSE_XML);
						strcat((*ppsDevice)->achFileXmlResponse,"\\");
						strcat((*ppsDevice)->achFileXmlResponse,&pszDirRequest[strlen(DIR_REQUEST_XML)+1]);
						
						pszExtension = strstr((*ppsDevice)->achFileXmlResponse,FILE_REQUEST_XML);

						if(pszExtension)
						{
							// le fichier va se créer au fil de l'eau en ".busy"... avant d'être renommé
							// en ".xml"
							strcpy(pszExtension,FILE_REQUEST_BUSY);
						}
					}

					// manifestement on a les infos essentielles donc en peut en déduire, les
					// infos moins essentielles si présentes..
					// On déclenche la procédure d'auto découverte de l'équipement :
					// - recherche du modèle de l'équipement
					// - Création d'une structure équipement contenant l'ensemble des infos extraite du fichier XML et du modèle, avec lien vers 
					//   les entités de communication contenues dans la base (paramètres de com, port de com..)
					// - Demande à DevI/O de Création d'un équipement vide d'E/S 
					//   (l'équipement peut exister déjà et dans ce cas il reste tel quel à ce stade)
					//   et de connexion à l'équipement, puis transfert de la demande à l'IE. 
					*pusErreur = TelyoGetModelDeviceDiscovery((*ppsDevice)->achModel, &sDevioEquipment);

					if(!*pusErreur)
					{
						_DEVIO_ID sDevIOId;

						// mettre d'équerre les adresses, paramètres... en fonction des types d'équipements, pour faciliter la vie
						// à CGI
						TelyoSetAddressAndParameters(
							(*ppsDevice)->achModel,
							(*ppsDevice)->achImportTool,
							0,
							(*ppsDevice)->achProtocolAddress,
							(*ppsDevice)->achProtocolParameters,
							(*ppsDevice)->usCallKind[0], // Pour BACnet
							(*ppsDevice)->achCallAddress[0] // Pour BACnet
							);

						// Ok on a le modèle équipement : le modèle contient les liens vers les canaux, paramètres d'appels,
						// et vers l'IE. Il renferme éventuellement des paramètres par défaut pour l'équipement (pour l'IE et l'IC)

						// On complète le modèle avec les paramètres issus de la demande.
						strcpy(sDevioEquipment.sHeader.aucName,(*ppsDevice)->achName);
						// adress of the equipment.
						strcpy(sDevioEquipment.aucAddress,(*ppsDevice)->achProtocolAddress);
						// parameters
						if(strlen((*ppsDevice)->achProtocolParameters))
							strcat(sDevioEquipment.aucParameters,(*ppsDevice)->achProtocolParameters); 
						strcpy(sDevioEquipment.aucUser, (*ppsDevice)->achUser);
						strcpy(sDevioEquipment.aucPassword, (*ppsDevice)->achPassword);


						// Dans le cas de TELYO III V1, les équipements sont tous sur RTC
						TelyoSetCallAddress( ppsDevice, &sDevioEquipment );

						// on identifie l'IE 
						TelyoNumType2Id(DEVIO_EQUIPMENT_INTERFACE,
								sDevioEquipment.ulEquipmentInterfaceNumber,
								&sDevIOId);

						strcpy((*ppsDevice)->achInterfaceEquipment,sDevIOId.aucName);
						
						// on considère à ce stade que l'équipement est totalement défini.
						// On le soumet à DevI/O qui procède à l'autodécouverte.
						// la structure sDevice sert de référence d'échange entre le serveur et la DLL
						// le serveur mentionnera cette référence en retour de l'auto découverte.
						// On crée un document vide pour la réponse
						TelyoDiscoveryResultDocumentEmpty((*ppsDevice), &sDevioEquipment);

						*pusErreur = DevIODBStartEquipmentDiscovery(TelyoDiscovery.sParameters.hDiscoveryDLL,
																  (*ppsDevice),sDevioEquipment,pszErrorMsg);
					}
					else
					{
						TelyoDiscoveryResultDocumentEmpty((*ppsDevice), 0);
						// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
						sprintf(pszErrorMsg,"Model %s not found.",(*ppsDevice)->achModel);
						*pusErreur = TELYO_BAD_MODEL;
//						DevIOSetErrorTags(TELYO_BAD_MODEL,pszErrorMsg);
					}
				}
				else
				{
					// PB... on n'a pas tout...
					sprintf(pszErrorMsg,"XML File %s not complete.",pcXmlFileName);
					*pusErreur = TELYO_FILE_UNCOMPLETE;
				}

			}
			else
			{
				// PB... on n'a pas tout...
				sprintf(pszErrorMsg,"XML File %s not complete.",pcXmlFileName);
				*pusErreur = TELYO_FILE_UNCOMPLETE;
//					DevIOSetErrorTags(TELYO_FILE_UNCOMPLETE,pszErrorMsg);
			}
		}
	}
			
}

USHORT TelyoProcessDiscoveryRequest(PCHAR pcXmlFileName)
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
PTELYO_XML_DEVICE_REQUEST psDevice =  NULL;
USHORT usErreur=DEVIO_OK;
USHORT usRetry=0;

	strcpy(pszErrorMsg,"");

	do{

		psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

		DevIOLogMsg("TelyoProcessDiscoveryRequest","psXMLDocument = %p",psXMLDocument);

		if(psXMLDocument)
		{
			psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

			if(psXMLRootElement)
			{
				DevIOLogMsg("TelyoProcessDiscoveryRequest","psXMLRootElement = %p",psXMLRootElement);

				TelyoXMLParse(pcXmlFileName,psXMLDocument,&psDevice,psXMLRootElement,&usErreur,pszErrorMsg);			

				if(usErreur)
				{
					DevIOLogMsg("TelyoProcessDiscoveryRequest","usErreur = %u (1)",usErreur);

					if(psDevice && psDevice->psXMLResultDocument && psDevice->psXMLResultRootElement) 
					{
						// on a compris le fichier de demande, mais il y a un erreur..
						TelyoDiscoveryResult(pcXmlFileName,psDevice->psXMLResultDocument,psDevice->psXMLResultRootElement,psDevice,usErreur,pszErrorMsg);
					}
					else
					{
						// on n'a pas compris le fichier de demande
						TelyoDiscoveryResult(pcXmlFileName,psXMLDocument,psXMLRootElement, psDevice, usErreur, pszErrorMsg);
					}

					if(psDevice->psXMLDocument )
					{
						// on libère le document à l'origine de la demande
						xmlFreeDoc(psDevice->psXMLDocument);
						psDevice->psXMLDocument = NULL;
					}

					if(psDevice->psXMLResultDocument )
					{
						// on libère le document associé à la réponse par défaut
						xmlFreeDoc(psDevice->psXMLResultDocument);
						psDevice->psXMLResultDocument = NULL;
					}
 
					// on libère ce que l'on a alloué :
					if(psDevice)
						DevIOMemFree((PCHAR)psDevice);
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

DWORD WINAPI DiscoveryThreadProcessRequest(LPVOID unused)
{
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileDiscoveryDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
USHORT usErreur;
HANDLE hSem;
LONG oldCount;

	hSem = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, "Global\\DEVIO_XML_SEM");

	// ce thread vient d'être activé par la fonction DevIODiscoverySetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes.

	while(1)
	{
		if (WaitForSingleObject(TelyoDiscovery.hsemStop,  1000) != WAIT_TIMEOUT)
			break;

		if (hSem != NULL && WaitForSingleObject( hSem, 1000 ) == WAIT_TIMEOUT)
			continue;

		sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\*%s",TelyoDiscovery.achRootPathXml,
														DIR_DISCOVERY_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileDiscoveryDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\%s",TelyoDiscovery.achRootPathXml,
										DIR_DISCOVERY_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileDiscoveryDll ))
			{
				// on a trouvé au moins un fichier de demande...
				// on traite la demande

	/* ED le 22/4 : pour faciliter le Debug et éviter l'entrelacement trace AD, IMORT et AC..*/
				DevIOLogMsg("DiscoveryThreadProcessRequest","Request Discovery %s",sJobInfos.cFileName);

				usErreur = DevIoDBRequest( "DevIODiscoveryXML.dll" ) ;

				if(!usErreur)
				{
					DevIOLogMsg("DiscoveryThreadProcessRequest","Start Discovery %s",sJobInfos.cFileName);

					usErreur = TelyoProcessDiscoveryRequest(achRepFileDiscoveryDll);
	/* ED le 22/4 : pour faciliter le Debug et éviter l'entrelacement trace AD, IMORT et AC..*/

					DevIoDBRelease( "DevIODiscoveryXML.dll",DEVIO_OK);
					DevIOLogMsg("DiscoveryThreadProcessRequest","end Discovery %s",sJobInfos.cFileName);

					if(!usErreur)
					{
						// on renomme le fichier en ".BUSY"
						strcpy(achFileRename,achRepFileDiscoveryDll);
						pchDot = strstr(achFileRename,FILE_REQUEST_XML);
						
						if(pchDot)
						{
							strcpy(pchDot,FILE_REQUEST_BUSY);
							DevIOLogMsg("DiscoveryThreadProcessRequest","FILE_REQUEST_BUSY");

							iRet = TelyoFileRename( achRepFileDiscoveryDll, achFileRename );
						}
					}
					else
					{
						// on renomme le fichier en ".ENDED"
						strcpy(achFileRename,achRepFileDiscoveryDll);
						pchDot = strstr(achFileRename,FILE_REQUEST_XML);
						
						if(pchDot)
						{
							strcpy(pchDot,FILE_REQUEST_DONE);
							DevIOLogMsg("DiscoveryThreadProcessRequest","FILE_REQUEST_DONE");

							iRet = TelyoFileRename( achRepFileDiscoveryDll, achFileRename );
						}
					}
				}
			}
		}		

		ReleaseSemaphore(hSem, 1, &oldCount);
	}

	CloseHandle(hSem);
	CloseHandle(TelyoDiscovery.hsemStop);

	TelyoDiscovery.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}


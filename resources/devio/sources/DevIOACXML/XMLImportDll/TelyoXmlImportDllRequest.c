/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlImportDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'import des fichiers ASCII
// associés à la configuration des équipements PC TEXT (NAPAC, SOFREL, WIT, STRATEL)
// et Visogyr (SIEMENS),  pilotés par DEVIO dans le cadre du projet TELYO III 
// 	(ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlImportDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib, XMLDiscoveryDll
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			28/09/2007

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

extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;
extern VOID UTF82Latin( PCHAR achAttributValueUTF8, INT iLen, PCHAR achAttributValue );
extern VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8);
extern VOID UTF82Latin(PCHAR achAttributValueUTF8, INT iLen, PCHAR achAttributValue);

USHORT TelyoNumType2Id(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevIOId)
{
USHORT usErreur;
_DEVIO_OBJECT_HANDLE hHandle;

	usErreur = DevIONumType2Handle(usObjectType,usObjectNumber,&hHandle);

	if(!usErreur)
		usErreur = DevIOGetIdentity(DEVIO_NO_NAME,hHandle,psDevIOId);

return(usErreur);
}

USHORT TelyoGetModelDeviceImport(PCHAR pchEquipmentModel,_PDEVIO_EQUIPMENT psDevioEquipment)
{
USHORT usErreur = DEVIO_NOT_FOUND;
FILE *hFileModelsEquipments;
CHAR achFileModelsEquipments[MAX_PATH+1];
INT iNbRead;

	// Dans le cadre de TELYO III, les équipements soumis à une auto découverte sont pré-définis sous
	// la forme de "modèles" contenus dans une base de données dédiée à leur sauvegarde. Cette base
	// de données au format binaire DevIO (.dvo) est sauvegardé sous un répertoire fourni au Setup de 
	// la présente DLL (cf DevIOImportSetup).
	
	// Les équipements de la base de données des modéles sont de mnémoniques identiques aux mnémoniques
	// des modèles.

	// on parcourt le fichier des équipements pour trouver le modèle..
	sprintf(achFileModelsEquipments,"%s\\%s",TelyoImport.achDirDbModels,DEVIO_DB_FILE_EQUIPMENT);
	DevIOLogMsg("TelyoGetModelDeviceImport","Searching equipment %s in %s",pchEquipmentModel,achFileModelsEquipments);

	hFileModelsEquipments = fopen(achFileModelsEquipments,"rb");

	if(hFileModelsEquipments)
	{
		do{
			iNbRead = (INT)fread(psDevioEquipment,sizeof(_DEVIO_EQUIPMENT),1,hFileModelsEquipments);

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
		DevIOLogMsg("TelyoGetModelDeviceImport","Unable to open %s",achFileModelsEquipments);
	}
	if ( usErreur )
		DevIOLogMsg("TelyoGetModelDeviceImport","Error retrieving equipment %u",usErreur);

return(usErreur);
}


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

	if(psDevice && !strlen(pszErrorMsg))
	{
		TelyoXMLSetMsgErrorOnNode(psDevice->psXMLNodeDevice,usErreur,pszErrorMsg);
		TelyoXMLSetMsgErrorOnNode(psDevice->psXMLNodeOthersEquipement,usErreur,pszErrorMsg);
	}

	xmlSaveFormatFileEnc(achFileXmlResponse,psXMLDocument, "UTF-8",1);
}


VOID TelyoImportResult(PTELYO_XML_DEVICE_REQUEST psRequest,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						USHORT usErreurModel,
						BOOL bNewChild )
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNodeConnection;
xmlDtdPtr psXMLDtd = NULL;       // DTD pointer 
CHAR achNodeName[MAX_PATH+1];
USHORT usCmpConnexion;
_DEVIO_ID sDevIOId;
xmlAttrPtr	psAttribute;
xmlNodePtr  psNode;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
_DEVIO_VERSION sDevIOVersion;

	time_t ulHoro;
	struct tm*  pstTime;

	time(&ulHoro);
	pstTime = localtime(&ulHoro);

	if ( bNewChild )
		xmlDocSetRootElement(psRequest->psXMLResultDocument, psRequest->psXMLNodeDevIOUpdate);

	psRequest->psXMLResultRootElement = psRequest->psXMLNodeDevIOUpdate;

	if ( bNewChild )
	{
		// création du noeud Device
		psRequest->psXMLNodeDevice = xmlNewChild(psRequest->psXMLNodeDevIOUpdate, NULL, BAD_CAST XML_NODE_DEVICE, NULL);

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

		psRequest->psXMLNodeAllParameters = 0;
	}
	else
	{
		psRequest->psXMLNodeDevice = 0;
		psRequest->psXMLNodeAllParameters = 0;
		for (psNode = psRequest->psXMLResultRootElement->children; psNode; psNode = psNode->next) 
		{
			if ( psNode->type == XML_ELEMENT_NODE && strcmp(psNode->name,XML_NODE_DEVICE) == 0 )
			{
				psRequest->psXMLNodeDevice = psNode;
				break;
			}
		}
		for (psNode = psRequest->psXMLNodeDevice->children; psNode; psNode = psNode->next) 
		{
			if ( psNode->type == XML_ELEMENT_NODE && strcmp(psNode->name,XML_NODE_ALL_PARAMETERS) == 0 )
			{
				psRequest->psXMLNodeAllParameters = psNode;
				break;
			}
		}
	}

	// création du noeud Parameters
	if (psRequest->psXMLNodeAllParameters == 0)
		psRequest->psXMLNodeAllParameters = xmlNewChild(psRequest->psXMLNodeDevice,NULL,BAD_CAST XML_NODE_ALL_PARAMETERS, NULL);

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

//ED le 15/11/2005

	if(!usErreurModel)
	{
		for(usCmpConnexion = 0 ; usCmpConnexion < DEVIO_MAX_CHANNEL_EQ; usCmpConnexion++)
		{
			if(psDevioEquipment->ausChannelNumber[usCmpConnexion] != DEVIO_UNSIGNIFIANT) 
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
							psDevioEquipment->ausChannelNumber[usCmpConnexion],
							&sDevIOId);

					psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_CHANNEL,
														BAD_CAST sDevIOId.aucName);

					// les paramètres associé sur ce canal en appel sortant
					TelyoNumType2Id(DEVIO_CHANNEL_PARAMETERS,
							psDevioEquipment->ausChannelParametersNumber[usCmpConnexion],
							&sDevIOId);

					Latin2UTF8(sDevIOId.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

					psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_PARAMETERS,
								BAD_CAST achAttributValueUTF8);
					
					// le numéro de téléphone sur ce canal	
					psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_DEVICE_CALL,
								BAD_CAST psDevioEquipment->aucCallAddress[usCmpConnexion]);
				}
			}
		}
	}
	else
	{
		strcpy(achNodeName,XML_NODE_CONNECTION);
		psXMLNodeConnection = xmlNewChild(psRequest->psXMLNodeAllParameters,NULL, BAD_CAST achNodeName, NULL);

		if(psXMLNodeConnection)
		{
			psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_CHANNEL,
											BAD_CAST "??Modele");
			
			psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_PARAMETERS,
											BAD_CAST "??Modele");
			
			// le numéro de téléphone sur ce canal	
			psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_DEVICE_CALL,
											BAD_CAST psRequest->achCallAddress);
		}
	}

	if ( bNewChild )
	{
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
	}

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

	// Date et Heure de l'auto découverte
			sprintf(achAttributValue,"%04u/%02u/%02u %02u:%02u:%02u", 
							 1900+pstTime->tm_year,pstTime->tm_mon+1,
							 pstTime->tm_mday,pstTime->tm_hour,pstTime->tm_min,pstTime->tm_sec);
	
	psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DATETIME,
							BAD_CAST  achAttributValue);
}

VOID TelyoImportResultDocumentEmpty(PTELYO_XML_DEVICE_REQUEST psRequest,
									  _PDEVIO_EQUIPMENT psDevioEquipment,USHORT usErreurModel)
{
	// On  créé donc le fichier XML associée à la réponse par défaut.. ce fichier est créé et sera utilisé dans le cas ou la 
	// demande d'auto-découverte n'aboutie pas..
	// création du document XML en mémoire
    psRequest->psXMLResultDocument = xmlNewDoc(BAD_CAST XML_VERSION);
	if ( psRequest->psXMLResultDocument )
	{
		// Création du noeud Root = DevioUpdate
		psRequest->psXMLNodeDevIOUpdate = xmlNewNode(NULL, BAD_CAST XML_NODE_DEVIO_DB_UPDATE);

		if(psRequest->psXMLNodeDevIOUpdate)
		{
			TelyoImportResult(psRequest, psDevioEquipment, usErreurModel, TRUE );
		}
	}
}


VOID TelyoXMLParse(PCHAR pcXmlFileName,PTELYO_XML_DEVICE_REQUEST *ppsDevice,
				   _PDEVIO_EQUIPMENT psDevioEquipment,  xmlNode *psNodeStart,PUSHORT pusErreur, PSZ pszErrorMsg)
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;
_DEVIO_ID sDevIOId;
PSZ  pszDirRequest;
PSZ  pszExtension;
_DEVIO_PASSPORT sEquipmentPassport;

	for (psNode = psNodeStart; psNode; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			if (_stricmp(psNode->name, XML_NODE_DEVICE) == 0)
			{
				CHAR achPassword[DEVIO_LEN_PASSWORD + 1];
				CHAR achUser[DEVIO_LEN_USER + 1];
				BOOL bFind;
				int i;

				// Noeud DEVICE
				*ppsDevice = (PTELYO_XML_DEVICE_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_DEVICE_REQUEST));
				if (!*ppsDevice)
				{
					*pusErreur = DEVIO_SYSTEM_ERROR;
					return;
				}

				memset(*ppsDevice, 0, sizeof(TELYO_XML_DEVICE_REQUEST)); // pas d'équipement au départ de l'analyse
				strcpy((*ppsDevice)->achName, "????");
				strcpy((*ppsDevice)->achModel, "????");
				for (i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i)
				{
					(*ppsDevice)->usCallKind[i] = TELYO_UNKNOWN_KIND;
					strcpy((*ppsDevice)->achCallAddress[i], "????");
				}

				// les fonctions de génération des comptes rendus d'auto découverte et d'import sont similaire
				// il faut distinguer les cas 
				(*ppsDevice)->usDiscoveryImportSetup = TELYO_IMPORT;


				// On extrait les attributs de l'équipement :
				// son nom de jeune fille	
				pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_NAME);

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
				pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PIN);


				strcpy(achUser, "??");
				strcpy(achPassword, "??");

				if (pchPropertie)
				{
					strcpy((*ppsDevice)->achPin, pchPropertie);

					bFind = TelyoExtractUserPasswordPsz((*ppsDevice)->achPin, achUser, achPassword);

					if (bFind)
					{
						strcpy((*ppsDevice)->achUser, achUser);
						strcpy((*ppsDevice)->achPassword, achPassword);
					}

					xmlFree(pchPropertie);
				}

				// Son modèle d'équipement : Exemple : S50, S500, CLIP, FORCE...
				pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_MODEL);

				if (pchPropertie)
				{
					strcpy((*ppsDevice)->achModel, pchPropertie);
					xmlFree(pchPropertie);
				}
			}
			else if((*ppsDevice) && (_stricmp(psNode->name,XML_NODE_DEVICE_PARAMETERS) == 0 ))
			{
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);

				if(pchPropertie)
				{
					strcpy((*ppsDevice)->achProtocolAddress,pchPropertie);
					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);

				if(pchPropertie)
				{
					if (strlen((*ppsDevice)->achProtocolParameters) + strlen(pchPropertie) <= DEVIO_LEN_PARAMETERS)
						strcat((*ppsDevice)->achProtocolParameters,pchPropertie);
					xmlFree(pchPropertie);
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
			else  if((*ppsDevice) && (_stricmp(psNode->name,XML_NODE_IMPORT) == 0 ))
			{
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_TOOL);

				if(pchPropertie)
				{
					strcpy((*ppsDevice)->achImportTool,pchPropertie);
					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PATHFILE);
				if(pchPropertie)
				{
					UTF82Latin( pchPropertie, MAX_PATH, (*ppsDevice)->achImportPathFile );
					xmlFree(pchPropertie);
				}

			}
		}
	
		if(!*pusErreur)
			TelyoXMLParse(pcXmlFileName,ppsDevice,psDevioEquipment,psNode->children,pusErreur,pszErrorMsg);
		else
			break; // sortie du "for" de parse des noeuds

		if (psNode->type == XML_ELEMENT_NODE && _stricmp( psNode->name, XML_NODE_DEVICE ) == 0 )
		{
			// mettre d'équerre les adresses, paramètres... en fonction des types d'équipements, pour faciliter la vie
			// à CGI
			TelyoSetAddressAndParameters((*ppsDevice)->achModel,
											(*ppsDevice)->achImportTool,
											0,
											(*ppsDevice)->achProtocolAddress,
											(*ppsDevice)->achProtocolParameters,
											TELYO_UNKNOWN_KIND, "");

			if( strlen( (*ppsDevice)->achName) && strlen( (*ppsDevice)->achModel ))
			{
				// call address vide autorisee uniquement dans le cas TELYO_NULL_KIND
				if( strlen( (*ppsDevice)->achCallAddress[0] ) ||
					( !strlen( (*ppsDevice)->achCallAddress[0] ) && ( (*ppsDevice)->usCallKind[0] == TELYO_NULL_KIND ) ))
				{
					// On déclenche la procédure d'auto découverte de l'équipement :
					// - recherche du modèle de l'équipement
					// - Création d'une structure équipement contenant l'ensemble des infos extraite du fichier XML et du modèle, avec lien vers 
					//   les entités de communication contenues dans la base (paramètres de com, port de com..)
					// - Demande à DevI/O de Création d'un équipement vide d'E/S 
					//   (l'équipement peut exister déjà et dans ce cas il reste tel quel à ce stade)
					//   et de connexion à l'équipement, puis transfert de la demande à l'IE. 
					*pusErreur = TelyoGetModelDeviceImport((*ppsDevice)->achModel, psDevioEquipment);

					if(!*pusErreur)
					{
						// Ok on a le modèle équipement : le modèle contient les liens vers les canaux, paramètres d'appels,
						// et vers l'IE. Il renferme éventuellement des paramètres par défaut pour l'équipement (pour l'IE et l'IC)

						// On complète le modèle avec les paramètres issus de la demande.
						strcpy(psDevioEquipment->sHeader.aucName,(*ppsDevice)->achName);
						// adress of the equipment.
						strcpy(psDevioEquipment->aucAddress,(*ppsDevice)->achProtocolAddress);
						// parameters
						if(strlen((*ppsDevice)->achProtocolParameters) + strlen(psDevioEquipment->aucParameters) <= DEVIO_LEN_PARAMETERS)
							strcat(psDevioEquipment->aucParameters,(*ppsDevice)->achProtocolParameters); 
						strcpy(psDevioEquipment->aucUser, (*ppsDevice)->achUser);
						strcpy(psDevioEquipment->aucPassword, (*ppsDevice)->achPassword);

						TelyoSetCallAddress( ppsDevice, psDevioEquipment );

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

						TelyoImportResultDocumentEmpty((*ppsDevice),psDevioEquipment,*pusErreur);
					}
					else
					{
						TelyoImportResultDocumentEmpty((*ppsDevice),psDevioEquipment,*pusErreur);
						// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
						sprintf(pszErrorMsg,"Model %s not found.",(*ppsDevice)->achModel);
						*pusErreur = TELYO_BAD_MODEL;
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
			}

			if( *pusErreur )
				return;

			// on identifie l'IE 
			TelyoNumType2Id(DEVIO_EQUIPMENT_INTERFACE,
					psDevioEquipment->ulEquipmentInterfaceNumber,
					&sDevIOId);

			strcpy((*ppsDevice)->achInterfaceEquipment,sDevIOId.aucName);
			
			// on considère à ce stade que l'équipement est totalement défini, HORS ADRESSE PROTOCOLE...

			// Existe-il déjà dans la base ?
			*pusErreur = DevIOGetPassport(psDevioEquipment->sHeader.aucName,DEVIO_NO_HANDLE,
									&sEquipmentPassport) ;

			// On le soumet à DevI/O en création. s'il n'existe pas
			if( *pusErreur == DEVIO_NOT_FOUND )
				*pusErreur = DevIoDBCreate(psDevioEquipment->sHeader.aucName, // nom de l'entité (entrée)
									   DEVIO_EQUIPMENT, // type d'entité (entrée)
									   psDevioEquipment,		 // données de configuration
	  								   &sDevIOId);

			if(!*pusErreur)
			{
				// on relit le passport car comme l'équipement n'était pas créé, il n'est pas complé : i n'y a pas
				// les liens..
				*pusErreur = DevIOGetPassport(psDevioEquipment->sHeader.aucName,DEVIO_NO_HANDLE,
									&sEquipmentPassport) ;
			}

			if(!*pusErreur)
			{
				TelyoSetCallAddress( ppsDevice, sEquipmentPassport.psEquipment );
				TelyoSetCallAddress( ppsDevice, psDevioEquipment );

				strcpy(sEquipmentPassport.psEquipment->aucAddress,(*ppsDevice)->achProtocolAddress);
				strcpy(psDevioEquipment->aucAddress,(*ppsDevice)->achProtocolAddress);

				strcpy(sEquipmentPassport.psEquipment->aucParameters, psDevioEquipment->aucParameters);
				strcpy(psDevioEquipment->aucParameters, psDevioEquipment->aucParameters);


				// indiquer le début d'import..
				// indiquer le début d'auto découverte de l'équipement.
				DevIOApplicationSetEquipementStatut("",sEquipmentPassport.sId.hObjectHandle,DEVIO_IMPORT_START);

				if ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_SINCOM ) == 0 )
				{
					*pusErreur = StartSincomScvarsetEquipmentImport((*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile);
				}
				else if ( (strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_CSV_IMPORT ) == 0) || 
						(strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_S7 ) == 0))
				{
					*pusErreur = StartFocasEquipmentImport((*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile);
				}
				else if ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_IJINUS ) == 0 )
				{
					*pusErreur = StartIjinusEquipmentImport((*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile);
				}
				else if ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_PERAXML ) == 0 )
				{
					PCHAR p = strrchr( (*ppsDevice)->achImportPathFile, '.' );
					if (p != 0 && ( p - (*ppsDevice)->achImportPathFile ) == strlen( (*ppsDevice)->achImportPathFile ) - 4 && _stricmp( p, ".xml" ) == 0 )
						*pusErreur = TelyoStartPeraxEquipmentImport((*ppsDevice),*psDevioEquipment,
																	(*ppsDevice)->achImportPathFile);
					else
						*pusErreur = TelyoStartPeraxCSVEquipmentImport((*ppsDevice),*psDevioEquipment,
																	(*ppsDevice)->achImportPathFile);
				}
				else if ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_PCTEXT ) ==  0 )
				{ 
					//  import PC TEXT
					*pusErreur = TelyoStartPCTextEquipmentImport((*ppsDevice),*psDevioEquipment,
														(*ppsDevice)->achImportPathFile);
				}
				else if ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_VT ) ==  0 )
				{
					// import virtual transmitter
					*pusErreur = TelyoStartVTEquipmentImport( (*ppsDevice), psDevioEquipment, (*ppsDevice)->achImportPathFile );
				}
				else if ( strstr((*ppsDevice)->achModel,MODEL_LS) !=  0 || strstr((*ppsDevice)->achModel,MODEL_LACBUS) !=  0 )
				{
					*pusErreur = StartLACBUSEquipmentImport( (*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile );
				}
				else if ( ( strcmp( (*ppsDevice)->achImportTool, IMPORT_TOOL_SMS_SOFREL ) == 0 && strstr((*ppsDevice)->achModel,MODEL_CELLBOX) !=  0 ) )
				{
					*pusErreur = TelyoStartSofToolsEquipmentImport((*ppsDevice),*psDevioEquipment,
														(*ppsDevice)->achImportPathFile, TRUE);
				}
				else if ( strstr((*ppsDevice)->achModel,MODEL_S10) !=  0 ||
						strstr((*ppsDevice)->achModel,MODEL_S15) !=  0  ||
						strstr((*ppsDevice)->achModel,MODEL_S50) !=  0  ||
						strstr((*ppsDevice)->achModel,MODEL_S500) !=  0 ||
						strstr((*ppsDevice)->achModel,MODEL_S550) !=  0 ||
						strstr((*ppsDevice)->achModel,MODEL_CELLBOX) !=  0 ||
						strstr((*ppsDevice)->achModel,MODEL_TELBOX) !=  0 )
				{
					// import SOFTOOLS de Lacroix SOFREL
					*pusErreur = TelyoStartSofToolsEquipmentImport((*ppsDevice),*psDevioEquipment,
														(*ppsDevice)->achImportPathFile, FALSE);
				}
				else if( strcmp((*ppsDevice)->achImportTool, IMPORT_TOOL_TBOX)== 0)
				{
					*pusErreur = StartTboxEquipmentImport( (*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile );
				}
				else if( strcmp((*ppsDevice)->achImportTool, IMPORT_TOOL_LERNE)== 0)
				{
					*pusErreur = StartLerneEquipmentImport( (*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile );
				}
				else if( (strcmp((*ppsDevice)->achImportTool, IMPORT_TOOL_KEP_FOCAS)== 0) ||
						(strcmp((*ppsDevice)->achImportTool, IMPORT_TOOL_KEP_S7)== 0))
				{
					*pusErreur = StartKepwareEquipmentImport((*ppsDevice), *psDevioEquipment, (*ppsDevice)->achImportPathFile);
				}
				else
				{
					*pusErreur = DEVIO_BAD_PARAMETERS ;
				}


				DevIOApplicationSetEquipementStatut("",sEquipmentPassport.sId.hObjectHandle,*pusErreur);
				DevIOApplicationSetEquipementStatut("",sEquipmentPassport.sId.hObjectHandle,DEVIO_IMPORT_STOP);

				// Les fonctions TelyoStartXXXXImport finalisent le fichier de réponse, même en cas d'erreur =>
				// vu d'ici, plus d'erreur
				*pusErreur = DEVIO_OK;
			}

		}
	}
			
}

VOID TelyoProcessImportRequest(PCHAR pcXmlFileName)
{
USHORT usErreur = DEVIO_OK;
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
PTELYO_XML_DEVICE_REQUEST psDevice;
_DEVIO_EQUIPMENT sDevioEquipment;

	psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(psXMLDocument)
	{
		psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		if(psXMLRootElement)
		{
/* ED le 22/4 : pour faciliter le Debug et éviter l'entrelacement trace AD, IMORT et AC..*/
			usErreur = DevIoDBRequest( "DevIOFileImportXML.dll" );

			if(!usErreur)
			{
				TelyoXMLParse(pcXmlFileName,&psDevice,&sDevioEquipment,psXMLRootElement,&usErreur,pszErrorMsg);			

/* ED le 22/4 : pour faciliter le Debug et éviter l'entrelacement trace AD, IMORT et AC..*/
				DevIoDBRelease( "DevIOFileImportXML.dll" ,DEVIO_OK );


				if(usErreur)
				{
					if(psDevice && psDevice->psXMLResultDocument && psDevice->psXMLResultRootElement) 
					{
						// on a compris le fichier de demande, mais il y a un erreur..
						TelyoDiscoveryResult(pcXmlFileName,psDevice->psXMLResultDocument,psDevice->psXMLResultRootElement,psDevice,usErreur,pszErrorMsg);
					}
					else
					{
						// on n'a pas compris le fichier de demande
						TelyoDiscoveryResult(pcXmlFileName,psXMLDocument,psXMLRootElement,psDevice,usErreur,pszErrorMsg);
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

			}
		}
		else
		{
			// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
			sprintf(pszErrorMsg,"Root not found in %s",pcXmlFileName);
//			DevIOSetErrorTags(TELYO_BAD_MODEL,pszErrorMsg);
		}

		xmlFreeDoc(psXMLDocument);
	}
	else
	{
		// PB... on n'a pas tout...
		sprintf(pszErrorMsg,"XML File %s syntax error.",pcXmlFileName);
//		DevIOSetErrorTags(TELYO_FILE_XML_ERROR,pszErrorMsg);
	}
}

// Thread d'interception des demandes d'auto découverte, reçues sous forme de fichier XML.

DWORD WINAPI ImportThreadProcessRequest(LPVOID unused)
{
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileImportDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
HANDLE hSem;
LONG oldCount;

	hSem = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, "Global\\DEVIO_XML_SEM");

	// ce thread vient d'être activé par la fonction DevIOImportSetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes d'import

	while(1)
	{
		if (WaitForSingleObject(TelyoImport.hsemStop,  1000) != WAIT_TIMEOUT)
			break;

		if (hSem != NULL && WaitForSingleObject( hSem, 1000 ) == WAIT_TIMEOUT)
			continue;

		sprintf(achRepFileImportDll,"%s\\%s\\%s\\*%s",TelyoImport.achRootPathXml,
														DIR_IMPORT_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileImportDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileImportDll,"%s\\%s\\%s\\%s",TelyoImport.achRootPathXml,
										DIR_IMPORT_XML,DIR_REQUEST_XML,sJobInfos.cFileName);
			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileImportDll ))
			{
				DevIOLogMsg("ImportThreadProcessRequest","Processing %s", achRepFileImportDll);


				// on a trouvé au moins un fichier de demande...
				// on traite la demande
				TelyoProcessImportRequest(achRepFileImportDll);

				// on renomme le fichier en ".BUSY"
				strcpy(achFileRename,achRepFileImportDll);
				pchDot = strstr(achFileRename,FILE_REQUEST_XML);
				
				if(pchDot)
				{
					strcpy(pchDot,FILE_REQUEST_DONE);
					DevIOLogMsg("ImportThreadProcessRequest","FILE_REQUEST_DONE");

					iRet = TelyoFileRename( achRepFileImportDll,achFileRename );
				}
			}
		}		

		ReleaseSemaphore(hSem, 1, &oldCount);
	}

	CloseHandle(hSem);
	CloseHandle(TelyoImport.hsemStop);

	TelyoImport.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}


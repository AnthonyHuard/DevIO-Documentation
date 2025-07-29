/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlTimeZoneDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des programmes hoarires, 
//   pilotés par DEVIO dans le cadre du projet TELYO III 
// 	(ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlTimeZoneDll.dwp sous Visual Studio V6 Microsoft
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

#include "DevIOKitXMLTimeZone.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"

#define DEVIO_XML_TIME_ZONE_NODE_DEVIOFILEORDER					"DevIOFileOrder"
#define DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS					"Exceptions"
#define DEVIO_XML_TIME_ZONE_NODE_PLANNINGS					"Plannings"
#define DEVIO_XML_TIME_ZONE_NODE_PLANNING					"Planning"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING			"IDPlanning"

#define _DEVIO_DISCOVERY_SETUP_TimeZone_ // pour exportation des fonctions génériques et interface de DEVIO API



VOID TelyoXMLSetErrorOnNode(xmlNode *psNode,USHORT usErreur)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achAttributValue,"%u",usErreur);
	psAttribute =  xmlSetProp(psNode, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS,
					BAD_CAST  achAttributValue);

	if(!psAttribute)
	{
		// l'attribut n'existe pas => on le crée...
		psAttribute =  xmlNewProp(psNode, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS,
							BAD_CAST  achAttributValue);
	}
}

VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  USHORT usErreur)
{
CHAR achFileXmlResponse[MAX_PATH+1];
CHAR achFileBusyResponse[MAX_PATH+1];
PSZ pszDirRequest;
PCHAR pchDot;
INT iRet;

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

		// on descent la demande XML d'auto configuration dans le fichier résultat,
		// après avoir mis à jour le compte rendu..
		TelyoXMLSetErrorOnNode(psXMLRootElement,usErreur);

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
}

USHORT TelyoTimeZoneGetPlanningWriteAllByName(xmlNode *psNodeStart,  PCHAR achName,PCHAR achIdPlanningWriteAll, xmlNode **ppsNodePlanning, PBOOL pbDone)
{
USHORT usErreur=DEVIO_NOT_FOUND;
xmlNode *psNode = NULL;
PCHAR pchPropertie;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achAttributValue,"%u",usErreur);

	for (psNode = psNodeStart; psNode && !(*pbDone) ; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_FILE) == 0 )
			{
				// Le fichier natif est issu d'une lecture => l'IOTRCL FILE spécifie un UNLOAD (ou un LOAD si l'on est déjà passé ici..
				// il faut indiquer la fonction d'écriture LOAD.
				sprintf(achAttributValue,"%u",DEVIO_LOAD);
				psAttribute = xmlSetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL, BAD_CAST  achAttributValue);

			}
			else if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_PLANNING) == 0 )
			{
				// définition du fichier associé au programme horaire

				pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING);

				if(pchPropertie)
				{
					if(_stricmp(pchPropertie,achName) == 0)
					{
						// c'est le nom du Planning qui va être modifié
						// Son ID pour ne pas le perdre, car il dépend du fichier XML
						xmlFree(pchPropertie);
						pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING);
						
						if(pchPropertie)
						{
							strcpy(achIdPlanningWriteAll,pchPropertie);
							*ppsNodePlanning = psNode;
							*pbDone = TRUE;
							usErreur=DEVIO_OK;
							xmlFree(pchPropertie);
						}
					}
					else
						xmlFree(pchPropertie);
				}
			}
		}

		if(!(*pbDone))
		{
			usErreur=TelyoTimeZoneGetPlanningWriteAllByName(psNode->children, achName,achIdPlanningWriteAll, ppsNodePlanning, pbDone);
		}
	}
	

return(usErreur);
}

VOID TelyoTimeZoneGetException(xmlNode *psNodeStart,xmlNode **ppsNodeExceptions)
{
	xmlNode *psNode = NULL;
	BOOL bDone = FALSE;
	for (psNode = psNodeStart; psNode && !bDone ; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS) == 0 )
			{
				if((psNode->parent != NULL)&&(_stricmp(psNode->parent->name,DEVIO_XML_TIME_ZONE_NODE_DEVIOFILEORDER) == 0 ))
				{
					*ppsNodeExceptions = psNode;
				    bDone = TRUE;
				}
			}
		}

		if(!bDone)
		{
			TelyoTimeZoneGetException(psNode->children,ppsNodeExceptions);
		}
	}
}

USHORT TelyoTimeZoneGetNameWriteOne(xmlNode *psNodeStart, xmlNode **ppsNodePlanningWriteOne, PCHAR achNameWriteOne, PBOOL pbDone)
{
USHORT usErreur=DEVIO_NOT_FOUND;
xmlNode *psNode = NULL;
PCHAR pchPropertie;

	for (psNode = psNodeStart; psNode && !(*pbDone) ; psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_PLANNING) == 0 )
			{
				// définition du fichier associé au programme horaire

				pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING);

				if(pchPropertie)
				{
					// on récupère le nom du Planning
					strcpy(achNameWriteOne, pchPropertie);
					// et le noeud
					*ppsNodePlanningWriteOne = psNode;
					usErreur=DEVIO_OK;
					*pbDone = TRUE;
					xmlFree(pchPropertie);
				}
			}
		}

		if(!(*pbDone))
		{
			usErreur = TelyoTimeZoneGetNameWriteOne(psNode->children,ppsNodePlanningWriteOne, achNameWriteOne, pbDone);
		}
	}
	

return(usErreur);
}

USHORT TelyoTimeZoneSetIdPlanningWriteAll(xmlNode *psNodePlanningWriteOne, CHAR achIdPlanningWriteAll[])
{
USHORT usErreur = DEVIO_NOT_FOUND ;
xmlAttrPtr	psAttribute;

	psAttribute = xmlSetProp(psNodePlanningWriteOne,DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING, BAD_CAST  achIdPlanningWriteAll);

	if(psAttribute)
	{
		usErreur = DEVIO_OK;
	}

return(usErreur);
}


USHORT TelyoTimeZoneUpDateLastEquipmentFileSave(PCHAR pchEquipmentName,PCHAR pcXmlFileName,PCHAR achFileEquipmentLoadNew)
{
USHORT usErreur = DEVIO_ERROR_OPEN;
CHAR achFileEquipmentSave[MAX_PATH+1];
CHAR achNameWriteOne[MAX_PATH+1];
CHAR achIdPlanningWriteAll[MAX_PATH+1];
xmlDocPtr psXMLDocumentWriteOne, psXMLDocumentWriteAll;
xmlNode *psXMLRootElementWriteOne, *psXMLRootElementWriteAll,*psNodePlanningWriteOne,*psNodePlanningWriteOneInAll ;
xmlNode *psNodeExceptionsWriteOne, *psNodeExceptionsWriteOneInAll;
BOOL bDone = FALSE;
INT iRet;

	sprintf(achFileEquipmentSave,"%s\\%s%s",TelyoTimeZone.achTimeZoneUnloadSave,pchEquipmentName,FILE_REQUEST_XML);
	sprintf(achFileEquipmentLoadNew,"%s\\%s%s",TelyoTimeZone.achTimeZoneUnloadSave,pchEquipmentName,FILE_REQUEST_BUSY);

	iRet = CopyFile(achFileEquipmentSave,achFileEquipmentLoadNew,FALSE);


	// On ouvre le fichier contenant la totalité des programmes horaires et on met à jour le programme.
	psXMLDocumentWriteOne = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(iRet && psXMLDocumentWriteOne)
	{
		psXMLRootElementWriteOne = xmlDocGetRootElement(psXMLDocumentWriteOne);

		if(psXMLRootElementWriteOne)
		{
			psXMLDocumentWriteAll = xmlReadFile( achFileEquipmentLoadNew, NULL, 1 );

			if(psXMLDocumentWriteAll)
			{
				psXMLRootElementWriteAll = xmlDocGetRootElement(psXMLDocumentWriteAll);

				if(psXMLRootElementWriteAll)
				{
					psNodePlanningWriteOne = NULL;
					psNodeExceptionsWriteOne = NULL;
					strcpy(achNameWriteOne,"");

					// On extrait le nom du planning à écrire
					usErreur = TelyoTimeZoneGetNameWriteOne(psXMLRootElementWriteOne, &psNodePlanningWriteOne, achNameWriteOne, &bDone);
					TelyoTimeZoneGetException(psXMLRootElementWriteOne, &psNodeExceptionsWriteOne);

					if(!usErreur)
					{
						bDone = FALSE;
						psNodeExceptionsWriteOneInAll = NULL;
						// On extrait le noeud de ce même nom planning dans le fichier contenant l'ensemble des planning : on repère aussi son
						usErreur = TelyoTimeZoneGetPlanningWriteAllByName(psXMLRootElementWriteAll,achNameWriteOne, achIdPlanningWriteAll,
																		&psNodePlanningWriteOneInAll, &bDone);
						TelyoTimeZoneGetException(psXMLRootElementWriteAll, &psNodeExceptionsWriteOneInAll);

						if(!usErreur)
						{
							
							// On positionne l'ID du planning à écrire, au sein du fichier "mémoire" du planning unique, pour le retrouver au
							// sein du fichier d'écriture de l'ensemble des planning...
							usErreur = TelyoTimeZoneSetIdPlanningWriteAll(psNodePlanningWriteOne,achIdPlanningWriteAll);

							if(!usErreur)
							{
								xmlReplaceNode(psNodePlanningWriteOneInAll,psNodePlanningWriteOne);
								if((psNodeExceptionsWriteOneInAll != NULL)&&(psNodeExceptionsWriteOne != NULL))
									xmlReplaceNode(psNodeExceptionsWriteOneInAll,psNodeExceptionsWriteOne);
								
								// Sauvegarde sur disque du fichier contenant l'ensemble des programmes horaires, dont le programme
								// mis à jour.
								xmlSaveFormatFileEnc(achFileEquipmentLoadNew,psXMLDocumentWriteAll, "UTF-8",1);
							}
						}
					}
				}
			}
		}
	}	

return(usErreur);
}

VOID TelyoSaveAllTimeZoneXml(CHAR aucDirFileBusy[])
{
CHAR aucDirFileXML[MAX_PATH+1];
PCHAR pchDot;

	// le fichier BUSY passe en XML	
	strcpy(aucDirFileXML,aucDirFileBusy);

	pchDot = strstr(aucDirFileXML,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		strcpy(pchDot,FILE_REQUEST_XML);
		CopyFile(aucDirFileBusy,aucDirFileXML,FALSE);
		DeleteFile(aucDirFileBusy);
	}
}

PCHAR FindXMLPlanningsType(xmlNode *psNodeStart)
{
	xmlNode *psNode = NULL;

	for (psNode = psNodeStart; psNode ; psNode = psNode->next) 
	{
		PCHAR pchType;

		if ( psNode->type == XML_ELEMENT_NODE && _stricmp(psNode->name, DEVIO_XML_TIME_ZONE_NODE_PLANNINGS) == 0 )
		{
			if (pchType = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_TYPE))
				return pchType; // Nécessite un xmlFree(pchType) à l'extérieur de cette fonction
		}
		if (pchType = FindXMLPlanningsType(psNode->children))
			return pchType; // Nécessite un xmlFree(pchType) à l'extérieur de cette fonction
	}
	
	return 0;
}

VOID TelyoXMLParse(PCHAR pcXmlFileName,xmlNode *psNodeStart,PUSHORT pusErreur,PBOOL pbDone,PBOOL pbUnLoad,PCHAR achDevIOEquipmentName)
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;
PCHAR pchVersion;
PCHAR pchType;
USHORT usVersion;
CHAR   achDevIOFileName[DEVIO_LEN_OBJECT_NAME+1];
CHAR   achDevIOFileLongName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_FILE_ATTRIBUTS sFileAttributs;
BOOL	bConnect = FALSE;
CHAR  achFileLoad[MAX_PATH+1];
BOOL bWorkDirectelyFile = FALSE;

	memset(&sFileAttributs,0,sizeof(sFileAttributs));

	// on a trouvé un fichier de demande de chargement ou déchargement de programmes horaires
	// on transmet ce fichier à l'interface concernée, qui gère l'équipement, 
	// qui gère ce programme.... bref pas de quoi fouetter un chat (tant que c'est un chat qu'on
	// fouette... ha ha ha...
	//
	for (psNode = psNodeStart; psNode && !(*pbDone) && (!*pusErreur); psNode = psNode->next) 
	{
		if (psNode->type == XML_ELEMENT_NODE) 
		{
			if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_FILE) == 0 )
			{
				// définition du fichier associé au programme horaire

				pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME);

				if(pchPropertie)
				{
					// nom du programme horaire dans la base DEVIO
					strcpy(achDevIOFileName,pchPropertie);
					xmlFree(pchPropertie);
					pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT);

					if(pchPropertie)
					{
						// nom de l'équipement gérant le programme
						strcpy(achDevIOEquipmentName,pchPropertie);
						xmlFree(pchPropertie);

						// création du nom de fichier unique
						sprintf(achDevIOFileLongName,"%s%c%s",achDevIOEquipmentName,DEVIO_LONG_NAME_SEPARATION_CHAR,
															 achDevIOFileName);

						// lecture de l'orde de transfert : UNLOAD or LOAD ?
						pchPropertie = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL);
						pchVersion	 = xmlGetProp(psNode,DEVIO_XML_TIME_ZONE_ATTRIBUT_VERSION);
						if(pchVersion)
						{
							usVersion = (USHORT)atoi(pchVersion);
							xmlFree(pchVersion);
						}
						else
							usVersion = 1;
						
						if(pchPropertie)
						{
							USHORT usIoCtrl = atoi(pchPropertie);
							xmlFree(pchPropertie);

							switch(usIoCtrl)
							{
							case DEVIO_LOAD:
								*pbUnLoad = FALSE;
								sFileAttributs.usIoCtrl = DEVIO_LOAD;
								pchType = FindXMLPlanningsType(psNode);
								if(pchType)
								{
									if(strcmp(pchType,"IQ3")==0)
										bWorkDirectelyFile = TRUE;
									xmlFree(pchType);
								}
								if((usVersion >= 2)||bWorkDirectelyFile)
								{
									strcpy(sFileAttributs.aucDirFileSource,pcXmlFileName);
									*pusErreur = DEVIO_OK; 

								}
								else
								{
									// vu d'ElyoVision, les écritures se font programme par programme. Pour homogénéiser tout transmetteur
									// confondu, on transfert l'ensemble des programmes lus après mise à jour dans le XML du programme modifié.
									*pusErreur = TelyoTimeZoneUpDateLastEquipmentFileSave(achDevIOEquipmentName,pcXmlFileName,achFileLoad);

									// Ed avant UpDate programme/programme 
									// strcpy(sFileAttributs.aucDirFileSource,pcXmlFileName);
									strcpy(sFileAttributs.aucDirFileSource,achFileLoad);
									
								}

								break;
							case DEVIO_UNLOAD:
								*pbUnLoad  = TRUE;
								sFileAttributs.usIoCtrl = DEVIO_UNLOAD;
								strcpy(sFileAttributs.aucDirFileSource,pcXmlFileName);
								*pusErreur = DEVIO_OK;
								break;
							default:
								*pusErreur = DEVIO_ILLEGAL;
								break;
							}
						}
							
						if(!(*pusErreur))
						{
							PTELYO_XML_PLANNING_REQUEST psPlanning;
							_DEVIO_EQUIPMENT sDevioEquipment;

							psPlanning = (PTELYO_XML_PLANNING_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_PLANNING_REQUEST) );
							memset(psPlanning,0,sizeof(TELYO_XML_PLANNING_REQUEST));
							strcpy(psPlanning->achRepFileTimeZoneDll,pcXmlFileName);
							strcpy(psPlanning->achEquipmentName,achDevIOEquipmentName);
							strcpy(psPlanning->achDevIOFileLongName,achDevIOFileLongName);
							psPlanning->sFileAttributs = sFileAttributs;
							strcpy(sDevioEquipment.sHeader.aucName,achDevIOEquipmentName);
							psPlanning->bConnect = FALSE;
							
							*pusErreur = DevIODBStartEquipmentPlanning(TelyoTimeZone.sParameters.hDiscoveryDLL,
															psPlanning,
															sDevioEquipment);
							if(*pusErreur)
								DevIOMemFree((PCHAR)psPlanning);
						}
					}
				}

				// mettre le status à jour pour le fichier dans XML
				if(*pusErreur)
				{
					// Erreur système
					TelyoXMLSetErrorOnNode(psNode,*pusErreur);
				}
			}			
		}
	
		if((!*pusErreur) && !(*pbDone))
		{
			// pas d'erreur et pas fait.. "et ça continue encore et encore" dirait Cabrel..
			TelyoXMLParse(pcXmlFileName,psNode->children,pusErreur,pbDone,pbUnLoad,achDevIOEquipmentName);
		}
	}
}

VOID TelyoProcessTimeZoneRequest(PCHAR pcXmlFileName,PUSHORT pusErreur,PBOOL pbUnLoad,PCHAR achEquipmentName)
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
BOOL bDone = FALSE;

	psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(psXMLDocument)
	{
		psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		if(psXMLRootElement)
		{
			TelyoXMLParse(pcXmlFileName,psXMLRootElement,pusErreur,&bDone,pbUnLoad,achEquipmentName);		
			
			if(*pusErreur)
			{
				//  Qui l'eut cru ? une erreur dans un programme de TECHNILOG..
				// Ca doit être à cause de CGI.. ou peut-être ADVANCE-IT (Pub Gratuite pour
				// ces sociétés qui, face à ce geste de bonté peuvent adresser leurs dons 
				// à TECHNILOG: (en réalité ceux sont de très bons partenanires..mais il faut bien rire un peu !!..)
				//
				// création du fichier associé à la réponse XML de traitement du programme hoarire
				// qui n'aura pas lieu...
				//
				TelyoSetupResult(pcXmlFileName,psXMLDocument,psXMLRootElement,*pusErreur);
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

// Thread d'interception des demandes de lecture/écriture des programmes horaires
// reçues sous forme de fichier XML.
//
DWORD WINAPI PlanningThreadProcessRequest(LPVOID unused)
{
USHORT usErreur=DEVIO_OK;
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileTimeZoneDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
BOOL bUnLoad;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1];


	// ce thread vient d'être activé par la fonction DevIOTimeZoneSetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes de programmes horaires

	while(1)
	{
		sprintf(achRepFileTimeZoneDll,"%s\\%s\\%s\\*%s",TelyoTimeZone.achRootPathXml,
														DIR_TIMEZONE_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileTimeZoneDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileTimeZoneDll,"%s\\%s\\%s\\%s",TelyoTimeZone.achRootPathXml,
										DIR_TIMEZONE_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileTimeZoneDll ))
			{
				usErreur = DEVIO_OK;

				DevIOLogMsg("TelyoThreadProcessRequestTimeZone","Start %s",sJobInfos.cFileName);


				// on renomme le fichier en ".BUSY"
				strcpy(achFileRename,achRepFileTimeZoneDll);
				pchDot = strstr(achFileRename,FILE_REQUEST_XML);
				
				if(pchDot)
				{
					strcpy(pchDot,FILE_REQUEST_BUSY);
					iRet = TelyoFileRename( achRepFileTimeZoneDll, achFileRename );
				}

				// on a trouvé au moins un fichier de demande...
				// on traite la demande qui est en BUSY
				strcpy(achRepFileTimeZoneDll,achFileRename);

				bUnLoad = FALSE; // on sura si c'est un chargement ou déchargement de programmes horaires

				TelyoProcessTimeZoneRequest(achRepFileTimeZoneDll,&usErreur,&bUnLoad,achEquipmentName);
				
				if(usErreur)
				{
					// on renomme le fichier en ".ENDED"
					pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
					
					if(pchDot)
					{
						pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
						strcpy(pchDot,FILE_REQUEST_DONE);
						iRet = TelyoFileRename( achRepFileTimeZoneDll, achFileRename );
					}
				}
			}
		}		

		if (WaitForSingleObject(TelyoTimeZone.hsemStop,  1000) != WAIT_TIMEOUT)
			break;
	}

	CloseHandle(TelyoTimeZone.hsemStop);

	TelyoTimeZone.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}


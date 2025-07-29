//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: SincomDNCDLLRequest.c			V1.0						 **/	
/**																		     **/
/******************************************************************************/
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

#include "Shlwapi.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "DevIOKitXmlDnc.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"

#define _DEVIO_DISCOVERY_SETUP_Dnc_ // pour exportation des fonctions génériques et interface de DEVIO API

extern INT TelyoCreateDir(CHAR achPathXml[]);

VOID TelyoXMLSetErrorOnNode(xmlNode *psXMLRootElement,USHORT usErreur)
{
CHAR achNodeValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlNodePtr	psNodeResult = 0;
xmlNodePtr	psNodeStart;
xmlNode *psNode = NULL;
BOOL Found = FALSE;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achNodeValue,"%u",usErreur);
	psNodeStart = psXMLRootElement->xmlChildrenNode;
	if(psNodeStart)
	{
		for (psNode = psNodeStart; psNode && (!Found); psNode = psNode->next) 
		{			
			if (psNode->type == XML_ELEMENT_NODE && _stricmp(psNode->name,DEVIO_XML_DNC_NODE_RESULT) == 0) 
			{
				psNodeResult = psNode;
				Found = TRUE;
			}		
		}
	}

	if(!Found)
	{
		// le node Result n'existe pas => on le crée...
		psNodeResult =  xmlNewChild(psXMLRootElement,NULL, DEVIO_XML_DNC_NODE_RESULT,BAD_CAST  achNodeValue);
	}
	else
		xmlNodeSetContent(psNodeResult,BAD_CAST  achNodeValue);
}

VOID TelyoDeleteDir(CHAR repertoire[])
{
CHAR Path[MAX_PATH+1] ;
CHAR ChildPath[MAX_PATH+1];
WIN32_FIND_DATA sSAPfileInfo;
HANDLE hFileFind = NULL;

	sprintf(Path,"%s\\*",repertoire);
	hFileFind = FindFirstFile(Path, &sSAPfileInfo); // Recherche du premier fichier du répertoire
	if(hFileFind != INVALID_HANDLE_VALUE) 
	{
		  sprintf(ChildPath,"%s\\%s",repertoire,sSAPfileInfo.cFileName);
		  DeleteFile(ChildPath);

		while(FindNextFile(hFileFind, &sSAPfileInfo)) // Tant qu'il y a de nouveaux fichiers
		{
			 sprintf(ChildPath,"%s\\%s",repertoire,sSAPfileInfo.cFileName);
			 DeleteFile(ChildPath); 
		}
		FindClose(hFileFind); // Fermeture du dossier de recherche
	}
	 _rmdir(repertoire);
}

VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,USHORT usErreur)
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

VOID TelyoXMLParse(xmlDocPtr psXMLDocument,PCHAR pcXmlFileName,xmlNode *psNodeStart,PUSHORT pusErreur,PBOOL pbDone,PBOOL pbUnLoad,PCHAR achDevIOEquipmentName)
{
HANDLE hFileFind = NULL  ;// Handle de la recherche sur les fichiers SAP.
WIN32_FIND_DATA	 sSAPfileInfo ;// Informations sur le fichier SAP trouvé.
xmlNode *psNode = NULL;
PCHAR pchPropertie;
PCHAR achtype;
PCHAR achpart;
PCHAR achversion;
PCHAR achFIDNumber;

CHAR   achFileEquipmentSave[MAX_PATH+1];
CHAR   achDevIOFileLongName[DEVIO_LEN_OBJECT_LONG_NAME+1];
CHAR   achDevIOObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1]; 
CHAR   achCommandeSAP[DEVIO_LEN_OBJECT_LONG_NAME+1];
CHAR   achRootPathSAP[MAX_PATH+1];
CHAR   achPathSAP[MAX_PATH+1];
_DEVIO_FILE_ATTRIBUTS sFileAttributs;
BOOL	bConnect = FALSE;
BOOL	bFileExiste = FALSE;
INT fileType,systemRes;
USHORT usErreur1 = DEVIO_OK, usErreur2 = DEVIO_OK, usErreur3 = DEVIO_OK;


	memset(&sFileAttributs,0,sizeof(sFileAttributs));

	// on a trouvé un fichier de demande de chargement ou déchargement
	// on transmet ce fichier à l'interface concernée, qui gère l'équipement, 
	psNodeStart = psNodeStart->xmlChildrenNode;
	if(psNodeStart)
	{
		for (psNode = psNodeStart; psNode && !(*pbDone) && (!*pusErreur); psNode = psNode->next) 
		{
			if (psNode->type == XML_ELEMENT_NODE) 
			{	
				if (_stricmp(psNode->name,DEVIO_XML_DNC_NODE_MACHINE) == 0) 
				{
					// nom de l'équipement gérant le programme
					pchPropertie = xmlNodeListGetString(psXMLDocument, psNode->xmlChildrenNode, 1);
					if(pchPropertie)
					{
						strcpy(achDevIOEquipmentName,pchPropertie);
						xmlFree(pchPropertie);

						sprintf( achDevIOObjectName, "%s%c%s", achDevIOEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, "FILE_TYPE" );

						// création du nom de fichier unique	
						sprintf(achDevIOFileLongName,"%s%c%s",achDevIOEquipmentName,DEVIO_LONG_NAME_SEPARATION_CHAR,"DncOperation");	
													
					}
				}
				else if(_stricmp(psNode->name,DEVIO_XML_DNC_NODE_FILEOPERATION) == 0 )
				{
					// lecture de l'operation de transfert :Download, Upload, Delete.
					pchPropertie = xmlNodeListGetString(psXMLDocument, psNode->xmlChildrenNode, 1);
					if(pchPropertie)
					{
						if(_stricmp(pchPropertie,"Download")==0)
						{
							*pbUnLoad  = FALSE;
				 			sFileAttributs.usIoCtrl = DEVIO_LOAD;

						}
						else if(_stricmp(pchPropertie,"Upload")==0)
						{
							*pbUnLoad  = TRUE;
							sFileAttributs.usIoCtrl = DEVIO_UNLOAD;

						}
						else if(_stricmp(pchPropertie,"Delete")==0)
						{	
							*pbUnLoad  = FALSE;
							sFileAttributs.usIoCtrl = DEVIO_DEL;

						}
						else
						{
							usErreur1 = DEVIO_ILLEGAL;
							break;
						}

						xmlFree(pchPropertie);
					}
				}
				else if(psNode->type == XML_ELEMENT_NODE && _stricmp(psNode->name,DEVIO_XML_DNC_NODE_ORIGIN) == 0)
				{
					xmlNode *psOriginNode = psNode->xmlChildrenNode;
					// nom du fichier DNC dans la base DEVIO.
					for (psOriginNode ; psOriginNode; psOriginNode = psOriginNode->next) 
					{
						if(psOriginNode->type == XML_ELEMENT_NODE)
						{			
							if(_stricmp(psOriginNode->name,DEVIO_XML_DNC_NODE_FILE) == 0 && sFileAttributs.usIoCtrl == DEVIO_LOAD)
							{
								//file path on DevIO side for Download (file already accessible by DevI/O)
								pchPropertie = xmlNodeListGetString(psXMLDocument, psOriginNode->xmlChildrenNode, 1);
								if(pchPropertie)
								{	
									 bFileExiste = PathFileExists(pchPropertie);
									if(!bFileExiste)
									{
										usErreur2 = DEVIO_BAD_PARAMETERS;
										break;
									}

									strcpy(sFileAttributs.aucDirFileSource,pchPropertie);
									xmlFree(pchPropertie);
								}
							}
							else if(_stricmp(psOriginNode->name,DEVIO_XML_DNC_NODE_MACHINE) == 0 && (sFileAttributs.usIoCtrl == DEVIO_UNLOAD || sFileAttributs.usIoCtrl == DEVIO_DEL))
							{
								//Machine Path / ID for Upload . Machine/Protocol dependant
								pchPropertie = xmlNodeListGetString(psXMLDocument, psOriginNode->xmlChildrenNode, 1);
								if(pchPropertie)
								{
									strcpy(sFileAttributs.aucDirFileEquipment,pchPropertie);
									xmlFree(pchPropertie);
								}
							}
							else if(_stricmp(psOriginNode->name,DEVIO_XML_DNC_NODE_SAP) == 0 && sFileAttributs.usIoCtrl == DEVIO_LOAD)
							{
								// création d'un répertoire SAP de sauvegarde temporaire des fichiers.
								sprintf(achRootPathSAP,"%s\\%s\\%s\\%s",TelyoDnc.achRootPathXml,DIR_DNC_XML,
																		DIR_REQUEST_XML,DIR_REQUEST_SAP_XML);	
								if( TelyoCreateDir(achRootPathSAP) )
								{
									if( errno != EEXIST )
										usErreur2 = DEVIO_BAD_PARAMETERS;
								}
								
								TelyoDnc.bIsSAP = TRUE;

								achFIDNumber = xmlGetProp(psOriginNode,DEVIO_XML_DNC_ATTRIBUT_FIDNUMBER);
								achpart = xmlGetProp(psOriginNode,DEVIO_XML_DNC_ATTRIBUT_PART);		
								achtype = xmlGetProp(psOriginNode,DEVIO_XML_DNC_ATTRIBUT_TYPE);			
								achversion= xmlGetProp(psOriginNode,DEVIO_XML_DNC_ATTRIBUT_VERSION);
									
								if(achRootPathSAP && achFIDNumber && achpart && achtype && achversion && !usErreur2)
								{
									// création de la commande SAP
									sprintf(achCommandeSAP,"%s%c%s%c%s%c%s%c%s%c%s","GetFIDDocument.exe",DEVIO_DNC_CMD_SEP_CHAR,
												 achFIDNumber,DEVIO_DNC_CMD_SEP_CHAR,achpart,DEVIO_DNC_CMD_SEP_CHAR,achtype,DEVIO_DNC_CMD_SEP_CHAR,
												 achversion,DEVIO_DNC_CMD_SEP_CHAR,achRootPathSAP);
									
									systemRes = system(achCommandeSAP);
									if(systemRes ==0)
									{
										sprintf(achPathSAP,"%s/*",achRootPathSAP);
										hFileFind = FindFirstFile(achPathSAP,&sSAPfileInfo);
										if(hFileFind != INVALID_HANDLE_VALUE)
										{
											if ((_stricmp(sSAPfileInfo.cFileName,".")) && (_stricmp(sSAPfileInfo.cFileName,"..")))
											{
												sprintf(achFileEquipmentSave,"%s/%s",achRootPathSAP,sSAPfileInfo.cFileName);
												strcpy(sFileAttributs.aucDirFileSource,achFileEquipmentSave);
											}

											while(FindNextFile(hFileFind, &sSAPfileInfo))
											{
												if ((_stricmp(sSAPfileInfo.cFileName,".")) && (_stricmp(sSAPfileInfo.cFileName,"..")))
												{
													sprintf(achFileEquipmentSave,"%s/%s",achRootPathSAP,sSAPfileInfo.cFileName);
													strcpy(sFileAttributs.aucDirFileSource,achFileEquipmentSave);
												}
											}
											FindClose(hFileFind);	
										}	
									}

									bFileExiste = PathFileExists(sFileAttributs.aucDirFileSource);
									if(!bFileExiste)
										usErreur2 = DEVIO_BAD_PARAMETERS;
								}		
							}
						}
					}	
				}
				else if(psNode->type == XML_ELEMENT_NODE && _stricmp(psNode->name,DEVIO_XML_DNC_NODE_DESTINATION) == 0)
				{
					xmlNode *psOriginNode = psNode->xmlChildrenNode;
					// nom du fichier DNC dans la base DEVIO.
					for (psOriginNode ; psOriginNode; psOriginNode = psOriginNode->next) 
					{
						if(psOriginNode->type == XML_ELEMENT_NODE)
						{			
							if(_stricmp(psOriginNode->name,DEVIO_XML_DNC_NODE_FILE) == 0 && sFileAttributs.usIoCtrl == DEVIO_UNLOAD)
							{
								//file path on DevIO side for Upload
								pchPropertie = xmlNodeListGetString(psXMLDocument, psOriginNode->xmlChildrenNode, 1);
								if(pchPropertie)
								{
									strcpy(sFileAttributs.aucDirFileSource,pchPropertie);
									xmlFree(pchPropertie);
								}
							}
							else if(_stricmp(psOriginNode->name,DEVIO_XML_DNC_NODE_MACHINE) == 0 && sFileAttributs.usIoCtrl == DEVIO_LOAD)
							{
								//Machine Path / ID for Download
								pchPropertie = xmlNodeListGetString(psXMLDocument, psOriginNode->xmlChildrenNode, 1);
								if(pchPropertie)
								{
									strcpy(sFileAttributs.aucDirFileEquipment,pchPropertie);
									xmlFree(pchPropertie);
								}
							}
						}
					}
				}
				else if(_stricmp(psNode->name,DEVIO_XML_DNC_NODE_TRANSFERMODE) == 0)
				{
					// lecture du mode de transfert :NC Storage, NC Memory or Drip Feed.
					pchPropertie = xmlNodeListGetString(psXMLDocument, psNode->xmlChildrenNode, 1);
					if(pchPropertie)
					{
						if(_stricmp(pchPropertie,"NC Memory")==0)
						{
							fileType = DEVIO_TYPE_FILE_DNC_MEM;
						}
						else if(_stricmp(pchPropertie,"Drip Feed")==0)
						{
							fileType = DEVIO_TYPE_FILE_DNC_PASS;
						}
						else if(_stricmp(pchPropertie,"NC Storage")==0)
						{
							fileType = DEVIO_TYPE_FILE_DNC_STORAGE;
						}
						else
						{
							usErreur3 = DEVIO_ILLEGAL;
							break;
						}

						xmlFree(pchPropertie);
					}		
				}
			}
		}
	}

	if(!(usErreur1))
	{
		if(!(usErreur2))
		{
			if(!(usErreur3))
			{
			
				PTELYO_XML_DNC_REQUEST dncRequest;
				_DEVIO_EQUIPMENT sDevioEquipment;

				dncRequest = (PTELYO_XML_DNC_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_DNC_REQUEST) );
				memset(dncRequest,0,sizeof(TELYO_XML_DNC_REQUEST));
				strcpy(dncRequest->achRepFileDncDll,pcXmlFileName);
				strcpy(dncRequest->achEquipmentName,achDevIOEquipmentName);
				strcpy(dncRequest->achDevIOFileLongName,achDevIOFileLongName);
				strcpy(dncRequest->achDevIOObjectName,achDevIOObjectName);
				dncRequest->fileType = fileType;
				dncRequest->sFileAttributs = sFileAttributs;
				strcpy(sDevioEquipment.sHeader.aucName,achDevIOEquipmentName);
				dncRequest->bConnect = FALSE;
				
				*pusErreur = DevIODBStartEquipmentDnc(TelyoDnc.sParameters.hDiscoveryDLL,
												dncRequest,
												sDevioEquipment);
				if(*pusErreur)
				{
					DevIOMemFree((PCHAR)dncRequest);
				}
			}
			else
				*pusErreur = usErreur3;
		}
		else
			*pusErreur = usErreur2;
	}
	else
		*pusErreur = usErreur1;
}

VOID TelyoProcessDncRequest(PCHAR pcXmlFileName,PUSHORT pusErreur,PBOOL pbUnLoad,PCHAR achEquipmentName)
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
BOOL bDone = FALSE;
CHAR achPathSAP[MAX_PATH+1];

	psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(psXMLDocument)
	{
		psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		if(psXMLRootElement)
		{			
			TelyoXMLParse(psXMLDocument,pcXmlFileName,psXMLRootElement,pusErreur,&bDone,pbUnLoad,achEquipmentName);		
			
			if(*pusErreur)
			{
				//  Qui l'eut cru ? une erreur dans un programme de TECHNILOG..
				// Ca doit être à cause de CGI.. ou peut-être ADVANCE-IT (Pub Gratuite pour
				// ces sociétés qui, face à ce geste de bonté peuvent adresser leurs dons 
				// à TECHNILOG: (en réalité ceux sont de très bons partenanires..mais il faut bien rire un peu !!..)
				//
				// création du fichier associé à la réponse XML
				// qui n'aura pas lieu...
				//
				TelyoSetupResult(pcXmlFileName,psXMLDocument,psXMLRootElement,*pusErreur);

				if(TelyoDnc.bIsSAP)
				{
					sprintf(achPathSAP,"%s\\%s\\%s\\%s",TelyoDnc.achRootPathXml,DIR_DNC_XML,
							DIR_REQUEST_XML,DIR_REQUEST_SAP_XML);
					TelyoDeleteDir(achPathSAP);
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

// Thread d'interception des demandes de lecture/écriture des programmes horaires
// reçues sous forme de fichier XML.
//
DWORD WINAPI DncThreadProcessRequest(LPVOID unused)
{
USHORT usErreur=DEVIO_OK;
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileDncDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
BOOL bUnLoad;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1];

	// ce thread vient d'être activé par la fonction DevIOSetup de cette DLL

	// On vérifie cliquement si une demande est placée sous le répertoire
	// dédié

	while(1)
	{
		sprintf(achRepFileDncDll,"%s\\%s\\%s\\*%s",TelyoDnc.achRootPathXml,
														DIR_DNC_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileDncDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileDncDll,"%s\\%s\\%s\\%s",TelyoDnc.achRootPathXml,
										DIR_DNC_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileDncDll ))
			{
				usErreur = DEVIO_OK;

				DevIOLogMsg("DncThreadProcessRequest","Start %s",sJobInfos.cFileName);


				// on renomme le fichier en ".BUSY"
				strcpy(achFileRename,achRepFileDncDll);
				pchDot = strstr(achFileRename,FILE_REQUEST_XML);
				
				if(pchDot)
				{
					strcpy(pchDot,FILE_REQUEST_BUSY);
					iRet = TelyoFileRename( achRepFileDncDll, achFileRename );
				}

				// on a trouvé au moins un fichier de demande...
				// on traite la demande qui est en BUSY
				strcpy(achRepFileDncDll,achFileRename);

				bUnLoad = FALSE; // on sura si c'est un chargement ou déchargement.

				TelyoProcessDncRequest(achRepFileDncDll,&usErreur,&bUnLoad,achEquipmentName);
				
				if(usErreur)
				{
					// on renomme le fichier en ".ENDED"
					pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
					
					if(pchDot)
					{
						pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
						strcpy(pchDot,FILE_REQUEST_DONE);
						iRet = TelyoFileRename( achRepFileDncDll, achFileRename );
					}
				}
			}
		}		

		if (WaitForSingleObject(TelyoDnc.hsemStop,  1000) != WAIT_TIMEOUT)
			break;
	}

	CloseHandle(TelyoDnc.hsemStop);

	TelyoDnc.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...
	return 0;
}

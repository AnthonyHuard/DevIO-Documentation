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

extern VOID TelyoXMLSetMsgErrorOnNode(xmlNode *psNode,USHORT usErreur,PSZ pszErrorMsg);
extern DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);
extern VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8);

USHORT TelyoNumType2Id(USHORT usObjectType,DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevIOId)
{
USHORT usErreur;
_DEVIO_OBJECT_HANDLE hHandle;

	usErreur = DevIONumType2Handle(usObjectType,usObjectNumber,&hHandle);

	if(!usErreur)
		usErreur = DevIOGetIdentity(DEVIO_NO_NAME,hHandle,psDevIOId);

return(usErreur);
}


VOID GetSuffix(PSZ pszSuffix,ULONG ulInfoFlag)
{
	sprintf(pszSuffix,"");

	if(ulInfoFlag != DEVIO_NO_FLAG)
	{
		strcat(pszSuffix,"_");
	
		if( ulInfoFlag & DEVIO_FLAG_ALARM)
			strcat(pszSuffix,"A");
		else if(ulInfoFlag & DEVIO_FLAG_AL_MIN)
			strcat(pszSuffix,"AMin");
		else if(ulInfoFlag & DEVIO_FLAG_AL_MAX)
			strcat(pszSuffix,"AMax");
		else if(ulInfoFlag & DEVIO_FLAG_AL_EXCEPT_RANGE)
			strcat(pszSuffix,"ARang");
		else if(ulInfoFlag & DEVIO_FLAG_AL_HARD_FAILURE)
			strcat(pszSuffix,"AFail");
		else if(ulInfoFlag & DEVIO_FLAG_AL_READ_BACK)
			strcat(pszSuffix,"ABack");
		else if(ulInfoFlag & DEVIO_FLAG_AL_MAINTENANCE)
			strcat(pszSuffix,"ATech");

		if( ulInfoFlag & DEVIO_FLAG_HISTORICAL)
			strcat(pszSuffix,"H");
		else if(ulInfoFlag & DEVIO_FLAG_SUMMARY)
			strcat(pszSuffix,"B");
	}
}


VOID CramSetName(PTELYO_XML_DEVICE_REQUEST psRequest,PSZ pszName,PSZ pszDescription,PSZ pszAddress,ULONG ulInfoFlag,BOOL bUnic)
{
UCHAR	aucSuffix[10];

	if (pszDescription[0] != '\0')
		strncpy(pszName, pszDescription, min(DEVIO_LEN_OBJECT_NAME, strlen(pszDescription)));
	else
		strncpy(pszName, pszAddress, min(DEVIO_LEN_OBJECT_NAME, strlen(pszAddress)));
	pszName[DEVIO_LEN_OBJECT_NAME] = '\0';

	CleanName(pszName, pszName);
	GetSuffix(aucSuffix, ulInfoFlag);
	CreateRealName(pszName, pszName, aucSuffix, psRequest, bUnic, pszAddress);
}

VOID TelyoSetName(PSZ pszName,PSZ pszLibelle)
{
USHORT usCmp;

	strcpy(pszName,pszLibelle);

	for(usCmp = 0 ; usCmp < strlen(pszName) ; usCmp++)
	{
		if((pszName[usCmp] == 'é')||(pszName[usCmp] == 'è')||(pszName[usCmp] == 'ê'))
		{
			pszName[usCmp] = 'e';
		}
		else if(pszName[usCmp] == 'à')
		{
			pszName[usCmp] = 'a';
		}
		else if((pszName[usCmp] == '/')||(pszName[usCmp] == '\\'))
		{
			pszName[usCmp] = '_';
		}
		else if(!(
				((pszName[usCmp] >= 'a') && (pszName[usCmp] <= 'z')) ||
				((pszName[usCmp] >= 'A') && (pszName[usCmp] <= 'Z')) ||
				((pszName[usCmp] >= '0') && (pszName[usCmp] <= '9'))))
		{
			pszName[usCmp] = '_' ;
		}
	}
}

VOID TelyoSetNameHistoLink(PSZ pszName,PSZ pszLibelle)
{
USHORT usCmp;
USHORT usIndiceDebutName = 0;

	strcpy(pszName,pszLibelle);

	for(usCmp = 0 ; usCmp < strlen(pszName) ; usCmp++)
	{
		// on recherche le dernier ":", séparateur des noms EQ:BOC:IO
		if(pszName[usCmp] == ':')
			usIndiceDebutName = usCmp+1; // le nom est derrière..
	}

	for(usCmp = usIndiceDebutName ; usCmp < strlen(pszName) ; usCmp++)
	{
		if((pszName[usCmp] == 'é')||(pszName[usCmp] == 'è')||(pszName[usCmp] == 'ê'))
		{
			pszName[usCmp] = 'e';
		}
		else if(pszName[usCmp] == 'à')
		{
			pszName[usCmp] = 'a';
		}
		else if((pszName[usCmp] == '/')||(pszName[usCmp] == '\\'))
		{
			pszName[usCmp] = '_';
		}
		else if(!(
				((pszName[usCmp] >= 'a') && (pszName[usCmp] <= 'z')) ||
				((pszName[usCmp] >= 'A') && (pszName[usCmp] <= 'Z')) ||
				((pszName[usCmp] >= '0') && (pszName[usCmp] <= '9'))))
		{
			pszName[usCmp] = '_' ;
		}
	}
}

BOOL TelyoAsLogiquesParameters(USHORT usNumberOfOthersParameters,
									PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters)
{
USHORT usCmp;
BOOL bLogique = FALSE ;

	for(usCmp = 0 ; usCmp < usNumberOfOthersParameters ; usCmp++)
	{
		if((psParameters[usCmp].usID == DEVIO_ID_PARAMETER_LOW_STATE) ||			
			(psParameters[usCmp].usID == DEVIO_ID_PARAMETER_HIGHT_STATE) ||			
			(psParameters[usCmp].usID == DEVIO_ID_PARAMETER_NORMAL_STATE))		
		{
			bLogique = TRUE ;
			break;
		}
	}

return(bLogique);
}


USHORT TelyoGetParameterAsciiValue(USHORT usIdLookFor,
								 USHORT usNumberOfOthersParameters,
								 PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters,
								 PSZ pszAsciiValue)
{
USHORT usErreur=DEVIO_NOT_FOUND;
USHORT usCmp;

	strcpy(pszAsciiValue,"");

	for(usCmp = 0 ; usCmp < usNumberOfOthersParameters ; usCmp++)
	{
		if(psParameters[usCmp].usID == usIdLookFor)
		{
			// c'est notre paramètre
			usErreur = DEVIO_OK;
			strncpy(pszAsciiValue, psParameters[usCmp].pszValue, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES + 1);
			pszAsciiValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES] = 0;
			break;
		}
	}

return(usErreur);
}

USHORT DevIOXmlSaveFile(PTELYO_XML_DEVICE_REQUEST psRequest)
{
USHORT usErreur = DEVIO_OK;

	// deux cas de figure : on a pu créer un document résulat conforme à la XSD  => c'est
	// celui là qu'on utilise bien sûr...
	if(psRequest->psXMLResultDocument)
	{
		xmlSaveFormatFileEnc(psRequest->achFileXmlResponse,psRequest->psXMLResultDocument, "UTF-8",1);
	}
	else if(psRequest->psXMLDocument)
	{
		// on n'a pas pu analyser la demande donc créer l'ombre d'un documenta r ésultat valide =>
		// par défaut, on répercupe la demande.. pour trace..
		xmlSaveFormatFileEnc(psRequest->achFileXmlResponse,psRequest->psXMLDocument, "UTF-8",1);
	}

return(usErreur);
}


USHORT DevIOXmlDebugFile(PTELYO_XML_DEVICE_REQUEST psRequest)
{
USHORT usErreur = DEVIO_OK;

	// descendre le document dans le fichier réponse dans 
	psRequest->hFileResponse = fopen(psRequest->achFileXmlResponse,"w+t");

	if(psRequest->hFileResponse)
	{
//		xmlDocDump(psRequest->hFileResponse,psRequest->psXMLDocument);
//		xmlDebugCheckDocument(psRequest->hFileResponse,psRequest->psXMLDocument);
//		xmlDebugDumpDocument(psRequest->hFileResponse,psRequest->psXMLDocument);		
		fclose(psRequest->hFileResponse);
	}

return(usErreur);
}

VOID TelyoXMLSetErrorOnNode(xmlNode *psNode,USHORT usErreur)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achAttributValue,"%u",usErreur);
	psAttribute =  xmlSetProp(psNode, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
					BAD_CAST achAttributValue);

	if(!psAttribute)
	{
		// l'attribut n'existe pas => on le crée...
		psAttribute =  xmlNewProp(psNode, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
							BAD_CAST achAttributValue);
	}
}

DEVIO_DISCOVERY USHORT DevIODiscoveryGetImportFile(PTELYO_XML_DEVICE_REQUEST psRequest,PSZ pszDiscoveryArguments)
{
	USHORT usErreur = DEVIO_NOT_FOUND ;
	if(strlen(psRequest->achImportTool)&&strlen(psRequest->achImportPathFile))
	{
		if(	(strlen(psRequest->achImportTool) + strlen(psRequest->achImportPathFile)) > (DEVIO_LEN_ARGUMENTS - 4) )
			return DEVIO_TOO_SMALL;

		sprintf(pszDiscoveryArguments,"-%s \"%s\"", psRequest->achImportTool , psRequest->achImportPathFile );
		usErreur = DEVIO_OK;
	}
	return usErreur;
}




DEVIO_DISCOVERY USHORT DevIODiscoveryStop(PTELYO_XML_DEVICE_REQUEST psRequest,_DEVIO_EQUIPMENT sDevioEquipment,
						   USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achFileRequestBusy[MAX_PATH+1];
CHAR achFileRequestDone[MAX_PATH+1];
PSZ pszExtension;
xmlAttrPtr	psAttribute;
time_t ulHoro;
struct tm*  pstTime;

	DevIOLogMsg("DevIODiscoveryStop","%s",psRequest->achFileXmlResponse);


	time(&ulHoro);
	pstTime = localtime(&ulHoro);

	// arret de l'auto découverte d'un équipement
	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate)
	{
		DevIOLogMsg("DevIODiscoveryStop","Status %u",usStatus);

		// statut final de l'auto découverte
		sprintf(achAttributValue,"%u",usStatus);
//		psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
//								BAD_CAST achAttributValue);

		TelyoXMLSetMsgErrorOnNode(psRequest->psXMLNodeDevIOUpdate,usStatus,DevIOStatus2Text(usStatus));
		TelyoXMLSetMsgErrorOnNode(psRequest->psXMLNodeDevice,usStatus,DevIOStatus2Text(usStatus));
		TelyoXMLSetMsgErrorOnNode(psRequest->psXMLNodeOthersEquipement,usStatus,DevIOStatus2Text(usStatus));

		// Date et Heure de l'auto découverte
		sprintf(achAttributValue,"%04u/%02u/%02u %02u:%02u:%02u", 
								 1900+pstTime->tm_year,pstTime->tm_mon+1,
								 pstTime->tm_mday,pstTime->tm_hour,pstTime->tm_min,pstTime->tm_sec);
		
		psAttribute =  xmlSetProp(psRequest->psXMLNodeDevIOUpdate, BAD_CAST XML_ATTRIBUT_DATETIME, BAD_CAST achAttributValue);

		if(!psAttribute)
		{
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DATETIME,
									BAD_CAST achAttributValue);
		}

		// on crée le fichier final associé à la réponse, le XML étant en mémoire.
		// le fichier réponse est de même nom que le fichier demande
							
		pszExtension = strstr(psRequest->achFileXmlResponse,FILE_REQUEST_BUSY);

		if(pszExtension)
		{
			// le fichier va se créer au fil de l'eau en ".busy"... avant d'être créée
			// en ".xml"
			// on supprime le .busy
			DevIOLogMsg("DevIODiscoveryStop","remove %s",psRequest->achFileXmlResponse);

			remove(psRequest->achFileXmlResponse);
			strcpy(pszExtension,FILE_REQUEST_XML);
		}

		// Descente du fichier en XML : 
		DevIOXmlSaveFile(psRequest)		; // la réponse est créée....



		// on renomme le fichier de la demande "xx.busy" en "xx.ended" pour traçabilité des demandes
		// le fichier d'origine est un ".xml" renommé sur le disque en ".busy"
		strcpy(achFileRequestBusy,psRequest->achFileXmlRequest);

		pszExtension = strstr(achFileRequestBusy,FILE_REQUEST_XML);

		if(pszExtension)
		{
			// le fichier xml a été renommé en .busy
			strcpy(pszExtension,FILE_REQUEST_BUSY);

			strcpy(achFileRequestDone,psRequest->achFileXmlRequest);

			pszExtension = strstr(achFileRequestDone,FILE_REQUEST_XML);

			if(pszExtension)
			{
				strcpy(pszExtension,FILE_REQUEST_DONE);
				DevIOLogMsg("DevIODiscoveryStop","FILE_REQUEST_DONE");

				TelyoFileRename( achFileRequestBusy, achFileRequestDone );
			}

		}


		// libérer les prisonniers !!!
		// l'extension DECOUVERTE sur l'équipement.

		if(psRequest->psXMLDocument )
		{
			// on libère le document à l'origine de la demande
			DevIOLogMsg("DevIODiscoveryStop","xmlFreeDoc psXMLDocument %p",psRequest->psXMLDocument);

			xmlFreeDoc(psRequest->psXMLDocument);
			psRequest->psXMLDocument = NULL;
		}

		if(psRequest->psXMLResultDocument )
		{
			DevIOLogMsg("DevIODiscoveryStop","xmlFreeDoc psXMLResultDocument %p",psRequest->psXMLResultDocument);
			// on libère le document associé à la réponse par défaut
			xmlFreeDoc(psRequest->psXMLResultDocument);
			psRequest->psXMLResultDocument = NULL;
		}
		// 
		// on libère ce que l'on a alloué :
		DevIOLogMsg("DevIODiscoveryStop","DevIOMemFree psRequest");

		DevIOMemFree((PCHAR)psRequest);
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStartFile(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_FILE_DATA  psFile, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNodeFile, psXMLNode = 0;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if(psRequest->psXMLNodeBlock)
		{
			// la donnée est en bloc
			psXMLNode = psRequest->psXMLNodeBlock;
		}
		else
		{
			// la donnée est directement dans l'équipement
			psXMLNode = psRequest->psXMLNodeAllFiles;
		}

		// création d'un Noeud "File" sous l'équipement.
		//
		psXMLNodeFile = xmlNewChild(psXMLNode, NULL,
												BAD_CAST XML_NODE_FILES, NULL);

		if(psXMLNodeFile)
		{
			TelyoSetName(psFile->sHeader.aucName,psFile->sHeader.aucName);

			Latin2UTF8(psFile->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_MNEMONIC,
											BAD_CAST achAttributValueUTF8);

			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psFile->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_ADDRESS,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psFile->sHeaderIO.aucParameters,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_PARAMETERS,
					BAD_CAST achAttributValueUTF8);

			// périodicité d'acquisition
			sprintf(achAttributValue,"%lu",psFile->sHeaderIO.ulPeriodicity);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_PERIODICITY,
					BAD_CAST achAttributValue);
		
			// type E/S
			sprintf(achAttributValue,"%u",psFile->sHeaderIO.usIOType);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_IOTYPE,
					BAD_CAST achAttributValue);

			// Famille d'événement
			sprintf(achAttributValue,"%u",psFile->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);

			// toujours OPC pour TELYO
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psFile->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psFile->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

//			if(psFile->sFileAttributs.aucDirFileSource[0] != '\0')
			{
				Latin2UTF8(psFile->sFileAttributs.aucDirFileSource,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_INPUTFOLDER,
						BAD_CAST achAttributValueUTF8);
			}
/*			else
			{
				sprintf(achAttributValue,"%s//%s",TelyoDiscovery.sParameters.achDataBase,
										TELYO_FOLDER_HISTORICAL);

				Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				// le chemin est imposé : c'est sous le répertoire des ARCHIVE DevIO
				psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_INPUTFOLDER,
						BAD_CAST achAttributValueUTF8);
			}
*/
//			if(psFile->sFileAttributs.aucDirFileEquipment[0] != '\0')
			{
				Latin2UTF8(psFile->sFileAttributs.aucDirFileEquipment,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_OUTPUTFOLDER,
						BAD_CAST achAttributValueUTF8);
			}
/*			else
			{
				sprintf(achAttributValue,"%s//%s",TelyoDiscovery.sParameters.achDataBase,
										TELYO_FOLDER_HISTORICAL);
				Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				// le chemin est imposé : c'est sous le répertoire des ARCHIVE DevIO
				psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_OUTPUTFOLDER,
						BAD_CAST achAttributValueUTF8);
			}
*/
			// Status de la découverte
			TelyoXMLSetErrorOnNode(psXMLNodeFile,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStartHistoricalLink(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_HISTORICAL_LINK  psHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus,ULONG ulInfoFlags) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNodeHistoLink;
xmlAttrPtr	psAttribute;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR linkDataName[DEVIO_LEN_OBJECT_NAME+1];

	memset(linkDataName,0,DEVIO_LEN_OBJECT_NAME+1);

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice && 
		psRequest->psXMLNodeHisto)
	{
		// création d'un Noeud "Historical Link" sous l'historique
		//
		psXMLNodeHistoLink = xmlNewChild(psRequest->psXMLNodeHisto, NULL,
												BAD_CAST XML_ATTRIBUT_HISTORIC_LINK, NULL);


		if(psXMLNodeHistoLink)
		{

			/*TelyoSetNameHistoLink(psHistoLink->aucName,psHistoLink->aucName);

			Latin2UTF8(psHistoLink->aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);*/


			psAttribute =  xmlNewProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST "");


			Latin2UTF8(psHistoLink->aucBlocAddress,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_BLOCHISTOADDR,
										BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psHistoLink->aucDataAddress,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_DATAHISTOADDR,
										BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psHistoLink->aucLinkAddress,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_DATALINKADDR,
										BAD_CAST achAttributValueUTF8);

			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

			CramSetName(psRequest,linkDataName,achAttributValue,psHistoLink->aucLinkAddress,ulInfoFlags,FALSE);

			sprintf(psHistoLink->aucName,"%s%c%s",psRequest->achName,DEVIO_LONG_NAME_SEPARATION_CHAR,linkDataName);

			Latin2UTF8(psHistoLink->aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlSetProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST achAttributValueUTF8);

			// Flags
			sprintf(achAttributValue,"%lu",ulInfoFlags);
			psAttribute =  xmlNewProp(psXMLNodeHistoLink, BAD_CAST XML_ATTRIBUT_FLAGS,
					BAD_CAST achAttributValue);

			// Status de la découverte
			TelyoXMLSetErrorOnNode(psXMLNodeHistoLink,usStatus);
		}
	}


return(usErreur);
}



USHORT DevIODiscoveryObjectStartHistorical(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_HISTORICAL_DATA  psHistorical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
xmlNodePtr psXMLIOOthers;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		// création d'un Noeud "Historical" sous l'équipement.
		//
		psRequest->psXMLNodeHisto = xmlNewChild(psRequest->psXMLNodeAllHistos, NULL,
												BAD_CAST XML_NODE_HISTORICAL, NULL);

		if(psRequest->psXMLNodeHisto)
		{
			TelyoSetName(psHistorical->sHeader.aucName,psHistorical->sHeader.aucName);

			Latin2UTF8(psHistorical->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST achAttributValueUTF8);
		
			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psHistorical->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_ADDRESS,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psHistorical->sHeaderIO.aucParameters,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_PARAMETERS,
					BAD_CAST achAttributValueUTF8);

			// périodicité d'acquisition
			sprintf(achAttributValue,"%lu",psHistorical->sHeaderIO.ulPeriodicity);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_PERIODICITY,
					BAD_CAST achAttributValue);
		
			// type E/S
			sprintf(achAttributValue,"%u",psHistorical->sHeaderIO.usIOType);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_IOTYPE,
					BAD_CAST achAttributValue);



			// Famille d'événement
			sprintf(achAttributValue,"%u",psHistorical->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);
			
			// toujours OPC pour TELYO
			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psHistorical->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psHistorical->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			if(psHistorical->sHistoAttributs.aucDirFileSource)
			{
				Latin2UTF8(psHistorical->sHistoAttributs.aucDirFileSource,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_STORAGEFOLDER,
						BAD_CAST achAttributValueUTF8);
			}
			else
			{
				sprintf(achAttributValue,"%s//%s",TelyoDiscovery.sParameters.achDataBase,
										TELYO_FOLDER_HISTORICAL);
				Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				// le chemin est imposé : c'est sous le répertoire des ARCHIVE DevIO
				psAttribute =  xmlNewProp(psRequest->psXMLNodeHisto, BAD_CAST XML_ATTRIBUT_STORAGEFOLDER,
						BAD_CAST achAttributValueUTF8);
			}

			psXMLIOOthers = xmlNewChild(psRequest->psXMLNodeOthersHisto, NULL, BAD_CAST XML_NODE_HISTORICAL, NULL);

			if(psXMLIOOthers)
			{
				Latin2UTF8(psHistorical->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
				psAttribute =  xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_NUMERO,
						BAD_CAST achAttributValueUTF8);
				
				usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
									usNumberOfOthersParameters,psParameters,achAttributValue);
				if(!usErreur)
				{
					Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

					psAttribute =  xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_LIBELLE,
									BAD_CAST achAttributValueUTF8);
				}

				Latin2UTF8(psHistorical->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
				psAttribute = xmlHasProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC);
				if (psAttribute == 0)
					xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC, BAD_CAST achAttributValueUTF8);
			}

			// Status de la découverte
			TelyoXMLSetErrorOnNode(psRequest->psXMLNodeHisto,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStartDayTime(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_DAY_TIME_DATA  psDateTime, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNodeDateTime, psXMLNode = 0;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if(psRequest->psXMLNodeBlock)
		{
			// la donnée est en bloc
			psXMLNode = psRequest->psXMLNodeBlock;
		}
		else
		{
			// la donnée est directement dans l'équipement
			psXMLNode = psRequest->psXMLNodeNoBlock;
		}

		// création d'un Noeud "File" sous l'équipement.
		//
		psXMLNodeDateTime = xmlNewChild(psXMLNode, NULL,
												BAD_CAST XML_NODE_DATETIME, NULL);

		if(psXMLNodeDateTime)
		{
			TelyoSetName(psDateTime->sHeader.aucName,psDateTime->sHeader.aucName);

			Latin2UTF8(psDateTime->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_MNEMONIC,
											BAD_CAST achAttributValueUTF8);

			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psDateTime->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_ADDRESS,
					BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psDateTime->sHeaderIO.aucParameters,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_PARAMETERS,
					BAD_CAST achAttributValueUTF8);

			// périodicité d'acquisition
			sprintf(achAttributValue,"%lu",psDateTime->sHeaderIO.ulPeriodicity);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_PERIODICITY,
					BAD_CAST achAttributValue);
		
			// type E/S
			sprintf(achAttributValue,"%u",psDateTime->sHeaderIO.usIOType);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_IOTYPE,
					BAD_CAST achAttributValue);

			// Famille d'événement
			sprintf(achAttributValue,"%u",psDateTime->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);

			// toujours OPC pour TELYO
			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psDateTime->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psDateTime->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

#define SET_DATE_TIME_ADDRESS(address,attrib) \
	if(psDateTime->address[0] != '\0') { \
		Latin2UTF8(psDateTime->address, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8); \
		psAttribute =  xmlNewProp(psXMLNodeDateTime, BAD_CAST attrib, BAD_CAST achAttributValueUTF8); \
	}

			SET_DATE_TIME_ADDRESS(aucYearAddress,     XML_ATTRIBUT_YEAR_ADDRESS      )
			SET_DATE_TIME_ADDRESS(aucMonthAddress,    XML_ATTRIBUT_MONTH_ADDRESS     )
			SET_DATE_TIME_ADDRESS(aucDayAddress,      XML_ATTRIBUT_DAY_ADDRESS       )
			SET_DATE_TIME_ADDRESS(aucHourAddress,     XML_ATTRIBUT_HOUR_ADDRESS      )
			SET_DATE_TIME_ADDRESS(aucMinuteAddress,   XML_ATTRIBUT_MINUTE_ADDRESS    )
			SET_DATE_TIME_ADDRESS(aucSecondAddress,   XML_ATTRIBUT_SECOND_ADDRESS    )
			SET_DATE_TIME_ADDRESS(aucNumDayInWeek,    XML_ATTRIBUT_WEEKDAY_ADDRESS   )
			SET_DATE_TIME_ADDRESS(aucNumWeekAddress,  XML_ATTRIBUT_WEEKNUMBER_ADDRESS)
#undef SET_DATE_TIME_ADDRESS

			// Status de la découverte
			TelyoXMLSetErrorOnNode(psXMLNodeDateTime,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

VOID TelyoSetFloatPoint(CHAR achFloatAscii[])
{
PCHAR pcCharPoint;

	pcCharPoint = strchr(achFloatAscii,',');

	if(pcCharPoint)
		*pcCharPoint = '.';

}


USHORT TelyoSetEquation(USHORT usIOType,
						USHORT usNumberOfOthersParameters,
						PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
						xmlNodePtr psXMLIO,
						PSZ pszMinMax, USHORT usSizeMinMax )

{
USHORT usErreur=DEVIO_OK;
xmlAttrPtr	psAttribute;
CHAR achAttributMinElec[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributMaxElec[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributMinPhys[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributMaxPhys[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributCoefficient[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achFormule[128];// les formule A * X + B ne dépassent pas 128 caractères
DOUBLE dA, dB;		// Y = dA * X + dB
DOUBLE dEmin, dEmax, dPmin, dPmax;

//	EN PSEUDO CODE DEVIO: exemple avec A=9999.9 et B = 888.8 : Y = "0|2,9.9999000000e+003|1|-1|3|33|0|2,8.8880000000e+002|30|150"
//															   X = "1|-1|3|0|2,8.8880000000e+002|30|0|2,9.9999000000e+003|32|150"

	// on extrait les Min-Max elec et physique pour en faire une formule PSEUDO CODE DEVIO
	usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MINIMUM_ELEC,usNumberOfOthersParameters,psParameters,achAttributMinElec);

	if(!usErreur)
	{
		TelyoSetFloatPoint(achAttributMinElec); // evolution Visogyr: il y a des virgules aux lieu des points

		usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MAXIMUM_ELEC,usNumberOfOthersParameters,psParameters,achAttributMaxElec);

		if(!usErreur)
		{
			TelyoSetFloatPoint(achAttributMaxElec); // evolution Visogyr: il y a des virgules aux lieu des points


			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MINIMUM_PHYS,usNumberOfOthersParameters,psParameters,achAttributMinPhys);

			if(!usErreur)
			{
				TelyoSetFloatPoint(achAttributMinPhys); // evolution Visogyr: il y a des virgules aux lieu des points


				usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MAXIMUM_PHYS,usNumberOfOthersParameters,psParameters,achAttributMaxPhys);


				if(!usErreur)
				{
					TelyoSetFloatPoint(achAttributMaxPhys); // evolution Visogyr: il y a des virgules aux lieu des points
					
					// Emin vaut toujours 0
					// Emax est un USHORT
					dEmin = atof( achAttributMinElec );
					dEmax = atof( achAttributMaxElec );
					dPmin = atof( achAttributMinPhys );
					dPmax = atof( achAttributMaxPhys );

					_snprintf( pszMinMax, usSizeMinMax, "-O %.10g -E %.10g -N %.10g -X %.10g", dEmin, dEmax, dPmin, dPmax );
					pszMinMax[usSizeMinMax - 1] = 0;


					// on a trouvé les points (MinElec,MinPhys)(MaxElec,MaxPhys). 
					
					// Equation d'ENTREE : on calcule Y en fonction de l'intervale et de X.
					// Y = MinPhys + ((X - MinElec) * (MaxPhys - MinPhys) / (MaxElec - MinElec))
					//	 = X * ((MaxPhys - MinPhys) / (MaxElec - MinElec)) - (MinElec * ((MaxPhys - MinPhys) / (MaxElec - MinElec)) + MinPhys)
					//   = (X * A) + B
					
					// Equation de sortie : on calcule X en fonction de Y.
				
					//  X = (Y - B) / A

					// dA ne doit pas etre nul ( division par A en sortie )
					if(( dEmax != 0 ) && ( dPmax != dPmin ))
					{
						dA = (dPmax - dPmin) / ( dEmax - dEmin );
						//dB = (atof(achAttributMinElec) * dA ) + atof(achAttributMinPhys);
						// la formule de dB ci dessus est archi fausse mais il se trouve qu'elle fonctionne pour ELYO
						// CT: la formule theorique pour le passage d'une plage electrique quelquonque à une autre plage physique est la suivante:
						dB = (( dPmax + dPmin ) - ( dA * ( dEmax + dEmin ))) / 2;
						// si MinElec vaut 0 (ELYO): 2*dB = MaxP + MinP - (MaxE + MinE)*(MaxP - MinP)/(MaxE - MinE) = 2*MinP -> CQFD

						// pas d'equation si dA = 1 et dB = 0 (inutile)
						if(( dA != 1 ) || ( dB != 0 ))
						{
							if (usIOType == DEVIO_INPUT || usIOType == DEVIO_INPUT_OUTPUT)
							{
								if (dA != 1 && dB != 0)
									sprintf(achFormule,"1|-1|3|0|2,%.10g|32|0|2,%.10g|30|150",1/dA,dB); // Y = X/(1/A) + B
								else if (dB != 0)
									sprintf(achFormule,"1|-1|3|0|2,%.10g|30|150",dB); // Y = X + B
								else
									sprintf(achFormule,"1|-1|3|0|2,%.10g|32|150",1/dA); // Y = X/(1/A) -> lisibilité formule générée
								psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_INPUTEQUATION,BAD_CAST achFormule);
							}
							if (usIOType == DEVIO_OUTPUT || usIOType == DEVIO_INPUT_OUTPUT)
							{
								if (dA != 1 && dB != 0)
									sprintf(achFormule,"1|-1|3|0|2,%.10g|31|0|2,%.10g|33|150",dB,1/dA); // X = (Y - B) * (1/A)
								else if (dB != 0)
									sprintf(achFormule,"1|-1|3|0|2,%.10g|31|150",dB); // X = Y - B
								else
									sprintf(achFormule,"1|-1|3|0|2,%.10g|33|150",1/dA); // X = Y / A
								psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_OUTPUTEQUATION,BAD_CAST achFormule);
							}
						}
					}
				}
			}
		}
	}
	else
	{
		// on extrait le coefficient multiplicateur pour en faire une formule PSEUDO CODE DEVIO (cas des compteur)
		usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_COEFFICIENT,usNumberOfOthersParameters,psParameters,achAttributCoefficient);

		if(!usErreur)
		{
			float coef;

			TelyoSetFloatPoint(achAttributCoefficient); // evolution Visogyr: il y a des virgules aux lieu des points

			switch(usIOType)
			{
			// les compteurs sont des entrées..
			case DEVIO_INPUT:
				coef = (float)atof(achAttributCoefficient);
				if ( coef != 1.0 )
				{
					sprintf(achFormule,"1|-1|3|0|2,%.10e|33|150",coef);
					psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_INPUTEQUATION,BAD_CAST achFormule);

					if ( coef >= 1.f )
						_snprintf( pszMinMax, usSizeMinMax, "-E 1 -N 0 -X %.10g", coef );
					else
						_snprintf( pszMinMax, usSizeMinMax, "-E %.10g -N 0 -X 1", 1.f/coef );
					pszMinMax[usSizeMinMax - 1] = 0;
				}
				break;
			}			
		}
	}

return(usErreur);
}

xmlNodePtr DevIOGetOrCreateOtherIOChild(xmlNodePtr parent, char* key1, char* key2, BOOL* created)
{
	xmlNodePtr theChild = 0, psNode = 0;

	for (psNode = parent->children; psNode; psNode = psNode->next)
	{
		char* prop1 = (char*)xmlGetProp(psNode, XML_ATTRIBUT_NUMERO);
		char* prop2 = (char*)xmlGetProp(psNode, XML_ATTRIBUT_LIBELLE);

		if (prop1 && prop2 && strcmp(prop1, key1) == 0 && strcmp(prop2, key2) == 0)
		{
			xmlFree(prop1);
			xmlFree(prop2);
			theChild = psNode;
			break;
		}

		if(prop1)
			xmlFree(prop1);
		if(prop2)
			xmlFree(prop2);
	}

	if (theChild == 0)
	{
		theChild = xmlNewChild(parent, NULL, BAD_CAST XML_NODE_IO, NULL);
		*created = TRUE;
	}
	else
		*created = FALSE;
	return theChild;
}


USHORT DevIODiscoveryObjectStartData(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   USHORT usObjectType,	
							   _PDEVIO_DATA  psData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLNode = 0,psXMLIO = 0,psXMLIOOthers = 0;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute = 0;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
BOOL bOtherIOCreated = FALSE;
time_t datetimeOffset;
time_t ulTime, timeNow;
struct tm *pgmtime;

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if(psRequest->psXMLNodeBlock)
		{
			// la donnée est en bloc
			psXMLNode = psRequest->psXMLNodeBlock;
		}
		else
		{
			// la donnée est directement dans l'équipement
			psXMLNode = psRequest->psXMLNodeNoBlock;
		}

		// création d'un Noeud "IO" sous l'équipement ou le bloc en cours
		//
		psXMLIO = xmlNewChild(psXMLNode, NULL, BAD_CAST XML_NODE_IO, NULL);

		if(psXMLIO)
		{
			// ED le 18122007 : on trouve des E/S sans nom dans NAPAC
			/*if(strlen(psData->sHeader.aucName) == 0)
			{
				// pas de nom, le pauvre...
				sprintf(psData->sHeader.aucName,"Inconnu%lu",GetTickCount());
			}

			TelyoSetName(psData->sHeader.aucName,psData->sHeader.aucName);

			Latin2UTF8(psData->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);*/

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST "");
			
			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

			/*if(strlen(achAttributValue) == 0)
			{
				strcpy(achAttributValue,psData->sHeader.aucName);
			}*/


			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
										BAD_CAST achAttributValueUTF8 );

			Latin2UTF8(psData->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_ADDRESS,
					BAD_CAST achAttributValueUTF8);

			CramSetName(psRequest,psData->sHeader.aucName,achAttributValue,psData->sHeaderIO.aucAddress,ulInfoFlags,TRUE);

			Latin2UTF8(psData->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlSetProp(psXMLIO, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST achAttributValueUTF8);

			// decallage de la propriete parametres plus loin car peut contenir les valeurs min/max pour les equations

			// périodicité d'acquisition
			sprintf(achAttributValue,"%lu",psData->sHeaderIO.ulPeriodicity);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_PERIODICITY,
					BAD_CAST achAttributValue);
			
			// type E/S
			sprintf(achAttributValue,"%u",psData->sHeaderIO.usIOType);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_IOTYPE,
					BAD_CAST achAttributValue);

			sprintf(achAttributValue,"%u",usObjectType);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_TYPE,
					BAD_CAST achAttributValue);

			TelyoSetEquation(psData->sHeaderIO.usIOType,usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
							 psXMLIO, psData->sHeaderIO.aucParameters, sizeof( psData->sHeaderIO.aucParameters ));
			Latin2UTF8( psData->sHeaderIO.aucParameters, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8 );

			// parametres
			psAttribute = xmlNewProp( psXMLIO, BAD_CAST XML_ATTRIBUT_PARAMETERS, BAD_CAST achAttributValueUTF8 );

			switch(usObjectType)
			{
				case DEVIO_DATA_ARRAY:		// array of I/O with same type
				case DEVIO_DATA_STRUCTURE:	// structures
				case DEVIO_DATA_STRING:		// String 
					sprintf(achAttributValue,"%u",psData->sElectricalValue.sBuffer.usLengthMax);
					psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_ELEMENTS,
							BAD_CAST achAttributValue );

					sprintf(achAttributValue,"%u",psData->sElectricalValue.sBuffer.usObjectType);
					psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_FORMAT,
							BAD_CAST achAttributValue );
					break;
				default:
					break;
			}

			// Famille d'événement
			sprintf(achAttributValue,"%u",psData->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);
			
			// attribut du bloc
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psData->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psData->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_START,
						BAD_CAST XML_ASCII_START_WARM);

			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_SUBSAMPLING_MIN,
						BAD_CAST "0");

			timeNow = time(0);
			pgmtime = gmtime(&timeNow);
			ulTime = mktime(pgmtime); // mktime converti une structure locale. En passant une structure utc, on va obtenir le décalage local - utc
			datetimeOffset = ulTime - timeNow;
			sprintf(achAttributValue, "%lld", datetimeOffset / 60);

			psAttribute = xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_SUBSAMPLING_TIME_OFF,
				BAD_CAST achAttributValue);

			// valeur par défaut
			//psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_DEFAULTVALUE,
			//		BAD_CAST DevIOValue2Text(usObjectType,psData->sDefaultValue));


			// paramètres spécifiques à ELYO
			// création d'un Noeud "IO" sous OTHERS ANA ou LOG
			//
			bOtherIOCreated = FALSE;
			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
								usNumberOfOthersParameters,psParameters,achAttributValue);

			if(strlen(achAttributValue) == 0)
			{
				strcpy(achAttributValue,psData->sHeader.aucName);
			}

			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			switch(usObjectType)
			{
				case DEVIO_DATA_BOOL:
					psXMLIOOthers = DevIOGetOrCreateOtherIOChild(psRequest->psXMLNodeOthersLog, psData->sHeaderIO.aucAddress, achAttributValueUTF8, &bOtherIOCreated);
					break;
				case DEVIO_DATA_ARRAY:		// array of I/O with same type
				case DEVIO_DATA_STRUCTURE:	// structures
				case DEVIO_DATA_STRING:		// String 
					psXMLIOOthers = 0;      // en ATTENTE CGI...
					break;
				default:
					if(TelyoAsLogiquesParameters(usNumberOfOthersParameters,psParameters))
					{
						psXMLIOOthers = DevIOGetOrCreateOtherIOChild(psRequest->psXMLNodeOthersLog, psData->sHeaderIO.aucAddress, achAttributValueUTF8, &bOtherIOCreated);
					}
					else
					{
						psXMLIOOthers = DevIOGetOrCreateOtherIOChild(psRequest->psXMLNodeOthersAna, psData->sHeaderIO.aucAddress, achAttributValueUTF8, &bOtherIOCreated);
					}
					break;
			}

			if(psXMLIOOthers)
			{
				if (bOtherIOCreated)
				{
					Latin2UTF8(psData->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
					xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_NUMERO, BAD_CAST achAttributValueUTF8);
					
					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
										usNumberOfOthersParameters,psParameters,achAttributValue);

					if(strlen(achAttributValue) == 0)
					{
						strcpy(achAttributValue,psData->sHeader.aucName);
					}

					Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

					xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_LIBELLE, BAD_CAST achAttributValueUTF8);


// Suite BUG à préparation recette: mettre le nom sous forme "Equipement.E/S"

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MINIMUM_PHYS,
										usNumberOfOthersParameters,psParameters,achAttributValue);
					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_MINIMUM_PHYS, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_MINIMUM_PHYS, BAD_CAST achAttributValueUTF8);
					}

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_MAXIMUM_PHYS,
										usNumberOfOthersParameters,psParameters,achAttributValue);

					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_MAXIMUM_PHYS, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_MAXIMUM_PHYS, BAD_CAST achAttributValueUTF8);
					}

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_UNIT,
										usNumberOfOthersParameters,psParameters,achAttributValue);
					
					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_UNITES, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_UNITES, BAD_CAST achAttributValueUTF8);
					}

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_LOW_STATE,
										usNumberOfOthersParameters,psParameters,achAttributValue);
					
					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_SUFFIXE_ETAT0, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_SUFFIXE_ETAT0, BAD_CAST achAttributValueUTF8);
					}

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_HIGHT_STATE,
										usNumberOfOthersParameters,psParameters,achAttributValue);
					
					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_SUFFIXE_ETAT1, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_SUFFIXE_ETAT1, BAD_CAST achAttributValueUTF8);
					}

					usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_NORMAL_STATE,
										usNumberOfOthersParameters,psParameters,achAttributValue);
					
					if(strlen(achAttributValue))
					{
						Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ETAT_NORMAL, BAD_CAST achAttributValueUTF8);
						if (TelyoDiscovery.bExportToCSV)
							xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_ETAT_NORMAL, BAD_CAST achAttributValueUTF8);
					}

					switch(usObjectType)
					{
						case DEVIO_DATA_BOOL:		
							strcpy(achAttributValue,TELYO_FORMAT_BOOLEEN);
							break;

						case DEVIO_DATA_BYTE:
						case DEVIO_DATA_UCHAR:
						case DEVIO_DATA_CHAR:
						case DEVIO_DATA_USHORT:
						case DEVIO_DATA_SHORT:       
						case DEVIO_DATA_UINT:
						case DEVIO_DATA_INT:
						case DEVIO_DATA_ULONG:
						case DEVIO_DATA_LONG:
							strcpy(achAttributValue,TELYO_FORMAT_ENTIER);
							break;

						case DEVIO_DATA_FLOAT:
						case DEVIO_DATA_DOUBLE:	
							strcpy(achAttributValue,TELYO_FORMAT_REEL);
							break;

						case DEVIO_DATA_ARRAY:		// array of I/O with same type
						case DEVIO_DATA_STRUCTURE:	// structures
						case DEVIO_DATA_STRING:		// String 
							strcpy(achAttributValue,TELYO_FORMAT_ENTIER);		// en ATTENTE CGI...
							break;
					}

					xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_FORMAT, BAD_CAST achAttributValue);
				}

				sprintf(achAttributValue,"%s.%s",psRequest->achName,psData->sHeader.aucName);

				Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

				if (ulInfoFlags == DEVIO_NO_FLAG)
				{
					psAttribute = xmlHasProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC);
					if (psAttribute == 0)
						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC, BAD_CAST achAttributValueUTF8);
					psAttribute = xmlHasProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_HISTO);
					if (psAttribute == 0)
						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_HISTO, BAD_CAST achAttributValueUTF8);
				}

				if (ulInfoFlags == DEVIO_FLAG_HISTORICAL)
				{
					psAttribute = xmlHasProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_HISTO);
					if (psAttribute == 0)
						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_HISTO, BAD_CAST achAttributValueUTF8);
					else
						xmlSetProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_HISTO, BAD_CAST achAttributValueUTF8);
				}

				if (ulInfoFlags == DEVIO_FLAG_SUMMARY)
				{
					psAttribute = xmlHasProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_SUMMARY);
					if (psAttribute == 0)
						xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_SUMMARY, BAD_CAST achAttributValueUTF8);
					else
						xmlSetProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_SUMMARY, BAD_CAST achAttributValueUTF8);
				}

				if (ulInfoFlags == DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_ALARM)
					xmlNewProp(psXMLIOOthers, BAD_CAST XML_ATTRIBUT_ITEMOPC_ALARM, BAD_CAST achAttributValueUTF8);
			}
			// Flags
			sprintf(achAttributValue,"%lu",ulInfoFlags);
			psAttribute =  xmlNewProp(psXMLIO, BAD_CAST XML_ATTRIBUT_FLAGS,
					BAD_CAST achAttributValue);

			// Status de la découverte
			TelyoXMLSetErrorOnNode(psXMLIO,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}


USHORT DevIODiscoveryObjectStartLogical(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   USHORT usObjectType,	
							   _PDEVIO_LOGICAL_DATA psLogical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLLogical = 0, psXMLIOOthers = 0;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute = 0;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if (psRequest->psXMLNodeAllVariables == 0)
		{
			// on crée une branche  All Variables sous le Device
			psRequest->psXMLNodeAllVariables = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_ALL_VARIABLES, NULL);
		}

		// création d'un Noeud "Logical" sous l'équipement ou le bloc en cours
		//
		psXMLLogical = xmlNewChild(psRequest->psXMLNodeAllVariables, NULL, BAD_CAST XML_NODE_LOGICAL, NULL);

		if(psXMLLogical)
		{
			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST "");
			
			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters, psParameters, achAttributValue);


			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
										BAD_CAST achAttributValueUTF8 );


			CramSetName(psRequest, psLogical->sHeader.aucName, achAttributValue, "", ulInfoFlags, TRUE);

			Latin2UTF8(psLogical->sHeader.aucName, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);

			psAttribute =  xmlSetProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST achAttributValueUTF8);


			// Famille d'événement
			sprintf(achAttributValue, "%u", psLogical->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);
			
			// attribut du bloc
			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psLogical->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psLogical->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLLogical, BAD_CAST XML_ATTRIBUT_EQUATION,
						BAD_CAST psLogical->pcEquationBin);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}


USHORT DevIODiscoveryObjectStartPhysical(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   USHORT usObjectType,	
							   _PDEVIO_PHYSICAL_DATA psPhysical, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)
{
USHORT usErreur = DEVIO_OK ;
xmlNodePtr psXMLPhysical = 0, psXMLIOOthers = 0;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute = 0;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if (psRequest->psXMLNodeAllVariables == 0)
		{
			// on crée une branche  All Variables sous le Device
			psRequest->psXMLNodeAllVariables = xmlNewChild(psRequest->psXMLNodeDevice, NULL,
												BAD_CAST XML_NODE_ALL_VARIABLES, NULL);
		}

		// création d'un Noeud "Analog" sous l'équipement ou le bloc en cours
		//
		psXMLPhysical = xmlNewChild(psRequest->psXMLNodeAllVariables, NULL, BAD_CAST XML_NODE_PHYSICAL, NULL);

		if(psXMLPhysical)
		{
			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST "");
			
			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters, psParameters, achAttributValue);


			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
										BAD_CAST achAttributValueUTF8 );


			CramSetName(psRequest, psPhysical->sHeader.aucName, achAttributValue, "", ulInfoFlags, TRUE);

			Latin2UTF8(psPhysical->sHeader.aucName, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);

			psAttribute =  xmlSetProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_MNEMONIC,
					BAD_CAST achAttributValueUTF8);


			// Famille d'événement
			sprintf(achAttributValue, "%u", psPhysical->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);
			
			// attribut du bloc
			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psPhysical->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psPhysical->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psXMLPhysical, BAD_CAST XML_ATTRIBUT_EQUATION,
						BAD_CAST psPhysical->pcEquationBin);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStopBloc(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_BLOC  psBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if(psRequest->psXMLNodeBlock)
		{
			sprintf(achAttributValue,"%u",usStatus);
			psAttribute =  xmlSetProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
				BAD_CAST achAttributValue);

			/// plus de bloc en cours : on mémorise pour les DATA 
			psRequest->psXMLNodeBlock = NULL ;
			strcpy(psRequest->achBlockName,"");
		}
		else
		{
			usErreur = DEVIO_ILLEGAL ;
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}


USHORT DevIODiscoveryObjectStartBloc(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_BLOC  psBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)
{
USHORT usErreur = DEVIO_OK ;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		// création d'un Noeud "Bloc" sous l'équipement.
		//
		psRequest->psXMLNodeBlock = xmlNewChild(psRequest->psXMLNodeAllBlocks, NULL,
												BAD_CAST XML_NODE_BLOCKS, NULL);

		if(psRequest->psXMLNodeBlock)
		{
			/*TelyoSetName(psBloc->sHeader.aucName,psBloc->sHeader.aucName);

			// attribut du bloc
			Latin2UTF8(psBloc->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST achAttributValueUTF8);

			// mémoriser pour les noms longs...
			strcpy(psRequest->achBlockName,psBloc->sHeader.aucName);*/

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST "");

			TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);

		/*	if(strlen(achAttributValue) == 0)
			{
				strcpy(achAttributValue,psBloc->sHeader.aucName);
			}*/

			Latin2UTF8(achAttributValue,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_DESCRIPTION,
									BAD_CAST achAttributValueUTF8);

			Latin2UTF8(psBloc->sHeaderIO.aucAddress, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_ADDRESS,
					BAD_CAST achAttributValueUTF8);

			CramSetName(psRequest,psBloc->sHeader.aucName,achAttributValue,psBloc->sHeaderIO.aucAddress,ulInfoFlags,TRUE);

			Latin2UTF8(psBloc->sHeader.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);
			psAttribute =  xmlSetProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_MNEMONIC,
										BAD_CAST achAttributValueUTF8);

			// attribut du bloc
			// mémoriser pour les noms longs...
			strcpy(psRequest->achBlockName,psBloc->sHeader.aucName);



			Latin2UTF8(psBloc->sHeaderIO.aucParameters,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_PARAMETERS,
										BAD_CAST achAttributValueUTF8);

			// périodicité d'acquisition
			sprintf(achAttributValue,"%lu",psBloc->sHeaderIO.ulPeriodicity);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_PERIODICITY,
					BAD_CAST achAttributValue);
			
			// type E/S
			sprintf(achAttributValue,"%u",psBloc->sHeaderIO.usIOType);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_IOTYPE,
					BAD_CAST achAttributValue);
			
			// Famille d'événement
			sprintf(achAttributValue,"%u",psBloc->sHeader.usEvenFamilly);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_EVENT,
					BAD_CAST achAttributValue);
			
			// toujours OPC pour TELYO
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_OPC,
						BAD_CAST XML_ASCII_BOOL_TRUE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_SNMP,
						BAD_CAST XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_ARCHIVE,
						BAD_CAST (psBloc->sHeader.ulClients & DEVIO_EXCEL) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_LAST_VALUE,
						BAD_CAST (psBloc->sHeader.ulClients & DEVIO_ARCHIVES_REALTIME) ? XML_ASCII_BOOL_TRUE : XML_ASCII_BOOL_FALSE);

			// Flags
			sprintf(achAttributValue,"%lu",ulInfoFlags);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeBlock, BAD_CAST XML_ATTRIBUT_FLAGS,
					BAD_CAST achAttributValue);
		
			// Status de la découverte
			TelyoXMLSetErrorOnNode(psRequest->psXMLNodeBlock,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStopEquipment(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_EQUIPMENT  psEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	if(psRequest->psXMLResultDocument && psRequest->psXMLNodeDevIOUpdate && psRequest->psXMLNodeDevice)
	{
		if(psRequest->psXMLNodeDevice)
		{
			sprintf(achAttributValue,"%u",usStatus);
			psAttribute =  xmlSetProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
				BAD_CAST achAttributValue);

			/// plus d'équipement en cours 
			psRequest->psXMLNodeDevice = NULL ;
		}
		else
		{
			usErreur = DEVIO_ILLEGAL ;
		}


		DevIOXmlSaveFile(psRequest);

		/// ED le 28/11/2007 on déconnecte l'équipement en fin d'auto découverte
		DevIODisconnect2(psRequest->achName,DEVIO_NO_HANDLE,DEVIO_ASYNCHRONE,NULL,NULL,NULL,NULL,NULL);
	}
	else
	{
		usErreur = DEVIO_ILLEGAL ;
	}

return(usErreur);
}


USHORT DevIODiscoveryObjectStartEquipment(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   _PDEVIO_EQUIPMENT  psEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus) // status OK ou non de la découverte..
{
USHORT usErreur = DEVIO_OK ;
xmlDtdPtr psXMLDtd = NULL;       // DTD pointer 
//CHAR achNodeName[MAX_PATH+1];
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
//USHORT usCmpConnexion;
//_DEVIO_ID sDevIOId;
xmlAttrPtr	psAttribute;
//xmlNodePtr  psNode;
//_DEVIO_PASSPORT sEquipmentPassport;
//CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
//_DEVIO_VERSION sDevIOVersion;

	// Début de découverte d'un équipement : dans le cas de TELYO III, lors de l'autodécouverte
	// un seul équipement est décrit par fichier réponse XML

	if(psRequest->psXMLDocument )
	{
		// on libère le document à l'origine de la demande
		xmlFreeDoc(psRequest->psXMLDocument);
		psRequest->psXMLDocument = NULL;
	}
/*
	if(psRequest->psXMLResultDocument )
	{
		// on libère le document associé à la réponse par défaut
		xmlFreeDoc(psRequest->psXMLResultDocument);
		psRequest->psXMLResultDocument = NULL;
	}

	// On  créé donc le fichier XML :
	// création du document XML en mémoire
    psRequest->psXMLResultDocument = xmlNewDoc(BAD_CAST XML_VERSION);
*/
	if(psRequest->psXMLResultDocument)
	{
/*
		// Création du noeud Root = DevioUpdate
	    psRequest->psXMLNodeDevIOUpdate = xmlNewNode(NULL, BAD_CAST XML_NODE_DEVIO_DB_UPDATE);
*/
		if(psRequest->psXMLNodeDevIOUpdate)
		{
/*
			// Version de DevI/O
			DevIOGetVersion(&sDevIOVersion);
			sprintf(achAttributValue,"%u.%u.%s",
				sDevIOVersion.usVersion,sDevIOVersion.usRevision,sDevIOVersion.achPackNumber);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DEVIO,
									BAD_CAST achAttributValue);

			// Version de la Dll ayant réalisé l'auto découverte
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_DLL,
									BAD_CAST TELYO_DISCOVERY_DLL_VERSION);

			/// plus de bloc en cours : on mémorise pour les DATA 
			psRequest->psXMLNodeBlock = NULL ;

			psNode = xmlDocSetRootElement(psRequest->psXMLResultDocument, psRequest->psXMLNodeDevIOUpdate);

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

			usErreur = DevIOGetPassport(psRequest->achName,DEVIO_NO_HANDLE,&sEquipmentPassport);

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
*/
			
			// IE ayant réalisé l'auto découverte : mise à jour car dans le document par défaut, elle n'était pas encore identifiée, avant lecture du modèle
			sprintf(achAttributValue,"%s%s",DevIOSetGetServerName(NULL),psRequest->achInterfaceEquipment);
			
			psAttribute =  xmlSetProp(psRequest->psXMLNodeDevIOUpdate, BAD_CAST XML_ATTRIBUT_IE_INTERFACE, BAD_CAST achAttributValue);

			if(!psAttribute)
			{
				psAttribute =  xmlNewProp(psRequest->psXMLNodeDevIOUpdate,BAD_CAST XML_ATTRIBUT_IE_INTERFACE,
									BAD_CAST achAttributValue);
			}

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_DESCRIPTION,
						usNumberOfOthersParameters,psParameters,achAttributValue);
			if ( usErreur == DEVIO_OK && strlen(achAttributValue) )
			{
				Latin2UTF8(achAttributValue, DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES, achAttributValueUTF8);
				psAttribute = xmlNewProp(psRequest->psXMLNodeOthersEquipement,BAD_CAST XML_ATTRIBUT_DESCRIPTION,
									BAD_CAST achAttributValueUTF8);
			}

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_SOFTWARE_VERSION,
										usNumberOfOthersParameters,psParameters,achAttributValue);
			if(strlen(achAttributValue))			
				psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_VERSION_LOGICIELLE,
					BAD_CAST achAttributValue);

			sprintf(achAttributValue,"%u",usStatus);
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
				BAD_CAST achAttributValue);

			if (psEquipment->aucParameters[0] != 0)
				psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_PARAMETERS,
					BAD_CAST  psEquipment->aucParameters);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_RESULTAT_DECOUVERTE,
				BAD_CAST achAttributValue);

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_SUMMER_WINTER_TIME_ONOFF,
										usNumberOfOthersParameters,psParameters,achAttributValue);
			if(strlen(achAttributValue))
				psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_GESTION_HEURE_ETE_HIVER,
					BAD_CAST achAttributValue);

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_TEST_CALL_ONOFF,
										usNumberOfOthersParameters,psParameters,achAttributValue);

			if(strlen(achAttributValue))
				psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_GESTION_HEURE_TEST_CYCLIQUE,
					BAD_CAST achAttributValue);

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_TEST_CALL_PERIODICITY,
										usNumberOfOthersParameters,psParameters,achAttributValue);
			if(strlen(achAttributValue))
				psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_GESTION_PERIODICITE_TEST_CYCLIQUE,
					BAD_CAST achAttributValue);

			usErreur = TelyoGetParameterAsciiValue(DEVIO_ID_PARAMETER_NUMBER_OF_IO,
										usNumberOfOthersParameters,psParameters,achAttributValue);
			if(strlen(achAttributValue))
				psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_NOMBRE_ES,
					BAD_CAST achAttributValue);
/*
			psAttribute =  xmlNewProp(psRequest->psXMLNodeDevice, BAD_CAST XML_ATTRIBUT_NUMERO_TELEPHONE,
				BAD_CAST psRequest->achCallAddress);

			psAttribute =  xmlNewProp(psRequest->psXMLNodeOthersEquipement, BAD_CAST XML_ATTRIBUT_NUMERO_TELEPHONE,
				BAD_CAST psRequest->achCallAddress);


			if(sEquipmentPassport.psEquipment)
			{
				for(usCmpConnexion = 0 ; usCmpConnexion < 8 ; usCmpConnexion++)
				{
					if(sEquipmentPassport.psEquipment->ausChannelNumber[usCmpConnexion] != DEVIO_UNSIGNIFIANT) 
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
									sEquipmentPassport.psEquipment->ausChannelNumber[usCmpConnexion],
									&sDevIOId);

							psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_CHANNEL,
																BAD_CAST sDevIOId.aucName);
							
							// les paramètres associé sur ce canal en appel sortant
							TelyoNumType2Id(DEVIO_CHANNEL_PARAMETERS,
									sEquipmentPassport.psEquipment->ausChannelParametersNumber[usCmpConnexion],
									&sDevIOId);

							Latin2UTF8(sDevIOId.aucName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

							psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_ATTRIBUT_PARAMETERS,
										BAD_CAST achAttributValueUTF8);
							
							// le numéro de téléphone sur ce canal	
							psAttribute =  xmlNewProp(psXMLNodeConnection, BAD_CAST XML_NODE_DEVICE_CALL,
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
*/			
			// Status de la découverte équipement
			TelyoXMLSetErrorOnNode(psRequest->psXMLNodeDevice,usStatus);
		}
	}

return(usErreur);
}


USHORT DevIODiscoveryObjectStart(HANDLE psRequest, // Handle du contexte de découverte
							   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)


{
USHORT usErreur = DEVIO_OK ;

	DevIOLogMsg("DevIODiscoveryObjectStart","psRequest %p ",psRequest);

	switch(usObjectType)
	{
	case DEVIO_EQUIPMENT:		// Equipment
		DevIOLogMsg("DevIODiscoveryObjectStart","DevIODiscoveryObjectStartEquipment %s ",((PTELYO_XML_DEVICE_REQUEST)psRequest)->achName);

		DevIODiscoveryObjectStartEquipment(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		break;	
	case DEVIO_BLOC:
		DevIOLogMsg("DevIODiscoveryObjectStart","DevIODiscoveryObjectStartBloc %s ",((PTELYO_XML_DEVICE_REQUEST)psRequest)->achName);
		// blocs of I/O 
		DevIODiscoveryObjectStartBloc(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlags); // status OK ou non de la découverte..
		break;

	
	case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
		DevIOLogMsg("DevIODiscoveryObjectStart","DevIODiscoveryObjectStartHistorical %s ",((PTELYO_XML_DEVICE_REQUEST)psRequest)->achName);

		DevIODiscoveryObjectStartHistorical(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		break;			

	case DEVIO_DATA_FILE:		// files echange with equipments
		DevIOLogMsg("DevIODiscoveryObjectStart","DevIODiscoveryObjectStartFile %s ",((PTELYO_XML_DEVICE_REQUEST)psRequest)->achName);

		DevIODiscoveryObjectStartFile(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		break;
	}

return(usErreur);
}

USHORT DevIODiscoveryObjectStop(PTELYO_XML_DEVICE_REQUEST psRequest, // Handle du contexte de découverte
							   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus, // status OK ou non de la découverte..
							   ULONG  ulInfoFlags)


{
USHORT usErreur = DEVIO_OK ;
SIZE_T size = 1;
INT i = 0, nb = 0;
PCHAR pszLogParams = 0, pt = 0;

	for ( i = 0; i < usNumberOfOthersParameters; ++i )
	{
		size += strlen( psParameters[i].pszValue );
	}
	size += ( usNumberOfOthersParameters * 15 );
	pt = pszLogParams = DevIOMemAlloc( size );
	pszLogParams[0] = '\0';
	for ( i = 0; i < usNumberOfOthersParameters; ++i )
	{
		nb = sprintf( pt, " (%u)'%s'", psParameters[i].usID, psParameters[i].pszValue );
		pt += nb;
	}

	DevIOLogMsg("DevIODiscoveryObjectStop","psRequest %p %s",psRequest,pszLogParams);

	DevIOMemFree( pszLogParams );

	switch(usObjectType)
	{
	case DEVIO_EQUIPMENT:			// Equipment
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStopEquipment %s ",psRequest->achName);

		DevIODiscoveryObjectStopEquipment(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		FreeNamesMap(psRequest);
		break;	
	case DEVIO_BLOC:				// blocs of I/O 
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStopBloc %s ",psRequest->achName);


		DevIODiscoveryObjectStopBloc(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		break;

	case DEVIO_DATA_BOOL:		
	case DEVIO_DATA_BYTE:
	case DEVIO_DATA_UCHAR:
	case DEVIO_DATA_CHAR:
	case DEVIO_DATA_USHORT:
	case DEVIO_DATA_SHORT:       
	case DEVIO_DATA_UINT:
	case DEVIO_DATA_INT:
	case DEVIO_DATA_ULONG:
	case DEVIO_DATA_LONG:
	case DEVIO_DATA_FLOAT:
	case DEVIO_DATA_DOUBLE:	
	case DEVIO_DATA_ARRAY:		// array of I/O with same type
	case DEVIO_DATA_STRUCTURE:	// structures
	case DEVIO_DATA_STRING:		// String 
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStartData %s ", psRequest->achName);

		DevIODiscoveryObjectStartData(psRequest, usObjectType, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlags); // status OK ou non de la découverte..
		break;

	case DEVIO_DATA_DAY_TIME:	// equipment time and day
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStartDayTime %s ", psRequest->achName);

		DevIODiscoveryObjectStartDayTime(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus); // status OK ou non de la découverte..
		break;

	case DEVIO_LINK_HISTORICAL:
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStartHistoricalLink %s ", psRequest->achName);

		DevIODiscoveryObjectStartHistoricalLink(psRequest, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus,ulInfoFlags); // status OK ou non de la découverte..
		break;

	case DEVIO_DATA_LOGICAL:
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStartLogical %s ", psRequest->achName);

		DevIODiscoveryObjectStartLogical(psRequest, usObjectType, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlags); // status OK ou non de la découverte..
		break;

	case DEVIO_DATA_PHYSICAL:
		DevIOLogMsg("DevIODiscoveryObjectStop","DevIODiscoveryObjectStartPhysical %s ", psRequest->achName);

		DevIODiscoveryObjectStartPhysical(psRequest, usObjectType, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlags); // status OK ou non de la découverte..
		break;
	}

return(usErreur);
}


DEVIO_DISCOVERY USHORT DevIODiscoveryObject(HANDLE psHandle, // Handle du contexte de découverte
							   PSZ    pszEquipmentInterface,
							   USHORT usStartStop, // début ou fin de découverte de l'objet (ex un bloc)
							   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							   USHORT usNumberOfOthersParameters,
							   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
							   USHORT usStatus,  // status OK ou non de la découverte..
							   ULONG  ulInfoFlag	)

{
USHORT usErreur = DEVIO_OK ;
PTELYO_XML_DEVICE_REQUEST psRequest;

	// début ou fin de découverte d'une entité.

	// le Handle pointe sur une structure ALLOUEE (cf TelyoProcessDiscoveryRequest) 
	// de type PTELYO_XML_DEVICE_REQUEST qui contient l'ensemble des paramètres natifs de la demande

	psRequest = (PTELYO_XML_DEVICE_REQUEST)psHandle;

	DevIOLogMsg("DevIODiscoveryObject","psRequest %p ",psRequest);

	switch(usStartStop)
	{
	case DEVIO_START :
		DevIODiscoveryObjectStart(psRequest, usObjectType, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlag ); // status OK ou non de la découverte..
		break;

	case DEVIO_STOP :
		DevIODiscoveryObjectStop(psRequest, usObjectType, psDBStruct, 
									usNumberOfOthersParameters,	psParameters, // paramètres suplémentaire associé à l'objet.
									usStatus, ulInfoFlag); // status OK ou non de la découverte..
		break;
	}

return(usErreur);
}

/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlSetupDllRequest			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des demandes d'auto configuration d'équipements
//   pilotés par DEVIO dans le cadre du projet TELYO III 
// 	(ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlSetupDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib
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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <io.h>
#include <time.h>
#include <math.h>

#include <sys\types.h>
#include <sys\stat.h>
 
#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIOKitXMLTimeZone.h"

#include "DevIODbManagement.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"
#include "DevIOKitScrambleText.h"

#define TEST

extern USHORT TelyoNumType2Id(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevioId);
extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;
extern DEVIO_API USHORT DevIOEndRegisterOPC();

extern VOID UTF82Latin( PCHAR achAttributValueUTF8, INT iLen, PCHAR achAttributValue );
extern VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8);

#define DEVIO_START_SETUP			0L		// pour contrôle de la hierarchie des liens
#define DEVIO_EQUIPMENT_CREATED		0x01
#define DEVIO_BLOC_CREATED			0x02
#define DEVIO_HISTO_CREATED			0x04
#define DEVIO_CNX_CREATED			0x08
#define DEVIO_FILE_CREATED			0x10

#define MAX_LEN_DEFAULT_VALUE		256		// valeur par défaut toutjour numérique donc < 256

#define DEVIO_REFERENCE_EXTENSION_DISCOVERY	2	// normalement, interne à DevIO: en accord avec devio_srh.h qui ne doit pas être utilisé..

#ifdef TEST
_DEVIO_ID sDevIOIdCreated;
_DEVIO_ID sDevIOIdSuppressed;

	USHORT DevIoDBCreateTest(PSZ pszName, 
								  enum e_DEVIO_Objects usObjectType, 
								   PVOID		psDBStruct,	
								 _PDEVIO_ID psDevIOId)
	{
	
		sDevIOIdCreated.usObjectType = usObjectType;
		sDevIOIdCreated.hObjectHandle += 100;
		sDevIOIdCreated.ulObjectNumber += 1;
		strcpy(sDevIOIdCreated.aucName,pszName);
		sDevIOIdCreated.usObjectType2Double = usObjectType;

		*psDevIOId = sDevIOIdCreated;

	return(DEVIO_OK);
	}

	USHORT DevIoDBSuppressTest(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   _PDEVIO_ID psDevIOId,		  // retour : identité complète	
							   BOOL	bForced) // retrait forcé, on supprime l'entité et ses liens
	{

		sDevIOIdSuppressed.hObjectHandle = hDevIOHandle;
		sDevIOIdSuppressed.ulObjectNumber += 1;
		strcpy(sDevIOIdSuppressed.aucName,pszName);

		*psDevIOId = sDevIOIdSuppressed;

	return(DEVIO_OK);
	}


//#define DevIoDBCreate DevIoDBCreateTest
//#define DevIoDBSuppress DevIoDBSuppressTest

#endif

typedef struct {
	_PDEVIO_BLOC			psDevioBloc;
	_DEVIO_DATA				sDevioData;
	_DEVIO_HISTORICAL_DATA	sDevioHisto;
	_DEVIO_HISTORICAL_LINK	sDevioHistoLink;
	_DEVIO_FILE_DATA		sDevioFile;
	_DEVIO_DAY_TIME_DATA	sDevioDTime;
	_DEVIO_LOGICAL_DATA		sDevioLogical;
	_DEVIO_PHYSICAL_DATA	sDevioPhysical;
	_DEVIO_ALARM_DATA		sDevioAlarm;
	_DEVIO_EQUIPMENT_INTERFACE sDevioIE;
	_DEVIO_CHANNEL_INTERFACE sDevioIC;
	_DEVIO_CHANNEL			sDevioChannel;
	_PDEVIO_DB_EQ_DATA		psEquipmentData;
	ULONG					ulNumberOfEqData;
	DEVIO_OBJECT_NUMBER		usCurrentBloc;
	DEVIO_OBJECT_NUMBER		usCurrentIC;
	DEVIO_OBJECT_NUMBER		usCurrentChannel;
	DEVIO_OBJECT_NUMBER		usCurrentInput;
	DEVIO_OBJECT_NUMBER		usRequestedEquipementInterface;
	DEVIO_OBJECT_NUMBER		usModelNumber;
} UPDATE_CONTEXT, *PUPDATE_CONTEXT;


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

VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  USHORT usErreur)
{
CHAR achFileXmlResponse[MAX_PATH+1];
PSZ pszDirRequest;
_DEVIO_VERSION sDevIOVersion;
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;
time_t ulHoro;
struct tm*  pstTime;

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

	// Version de DevI/O
	DevIOGetVersion(&sDevIOVersion);
	sprintf(achAttributValue,"%u.%u.%s",
		sDevIOVersion.usVersion,sDevIOVersion.usRevision,sDevIOVersion.achPackNumber);
	psAttribute = xmlSetProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DEVIO,
							BAD_CAST  achAttributValue);
	if ( !psAttribute )
		psAttribute = xmlNewProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DEVIO,
								BAD_CAST  achAttributValue);

	// Version de la Dll ayant réalisé l'auto découverte
	psAttribute = xmlSetProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DLL,
							BAD_CAST  TELYO_DISCOVERY_DLL_VERSION);
	if ( !psAttribute )
		psAttribute = xmlNewProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DLL,
								BAD_CAST  TELYO_DISCOVERY_DLL_VERSION);

	// Date et Heure de l'auto configuration
	time(&ulHoro);
	pstTime = localtime(&ulHoro);
	sprintf(achAttributValue,"%04u/%02u/%02u %02u:%02u:%02u", 
							 1900+pstTime->tm_year,pstTime->tm_mon+1,
							 pstTime->tm_mday,pstTime->tm_hour,pstTime->tm_min,pstTime->tm_sec);
	psAttribute = xmlSetProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DATETIME,
							BAD_CAST  achAttributValue);
	if ( !psAttribute )
		psAttribute = xmlNewProp(psXMLRootElement,BAD_CAST XML_ATTRIBUT_DATETIME,
								BAD_CAST  achAttributValue);

	// on descent la demande XML d'auto configuration dans le fichier résultat,
	// après avoir mis à jour le compte rendu..
	TelyoXMLSetErrorOnNode(psXMLRootElement,usErreur);

	xmlSaveFormatFileEnc(achFileXmlResponse,psXMLDocument, "UTF-8",1);
}

USHORT TelyoGetModelDeviceDiscovery(PCHAR pchEquipmentModel, _PDEVIO_EQUIPMENT psDevioEquipment, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
USHORT usErreur = DEVIO_NOT_FOUND;
FILE *hFileModelsEquipments;
CHAR achFileModelsEquipments[MAX_PATH+1];
INT iNbRead;
DEVIO_OBJECT_NUMBER usObjectNumber = 0;

	// Dans le cadre de TELYO III, les équipements soumis à une auto découverte sont pré-définis sous
	// la forme de "modèles" contenus dans une base de données dédiée à leur sauvegarde. Cette base
	// de données au format binaire DevIO (.dvo) est sauvegardé sous un répertoire fourni au Setup de 
	// la présente DLL (cf DevIODiscoverySetup).
	
	// Les équipements de la base de données des modéles sont de mnémoniques identiques aux mnémoniques
	// des modèles.

	// on parcourt le fichier des équipements pour trouver le modèle..
	sprintf(achFileModelsEquipments,"%s\\%s",TelyoSetup.achDirDbModels,DEVIO_DB_FILE_EQUIPMENT);
	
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
					*pusObjectNumber = usObjectNumber;
					break; // on sort du  do{}while..
				}

				usObjectNumber += 1;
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

// traitement de la demande d'auto configuration, fournie sous forme d'un fichier XML dédié à TELYO III
//
/* EXEMPLE de fichier 

<?xml version="1.0" encoding="UTF-8"?>
<DevioDbUpdate ResultatDecouverte="0" DateTime="2007/9/28 20:7:20" Interface="DEVIOSRVIE1" DevIO="6.0.070620" DLL="0.0">
  <Device Mnemonic="DeviceTestXML" Modele="EQ_MODEL1" VersionLogicielle="V1.23.456" ResultatDecouverte="0" GestionHeureEteHiver="01" HeureTestCyclique="1" PeriodiciteTestCyclique="24" NombreES="6" NumeroTelephone="0169187300">
    <Connection Channel="IC1" Parameters="P2_IC1" DeviceCall="0169187300"/>
    <Connection Channel="IC2" Parameters="P2_IC1" DeviceCall="0169187300"/>
    <Connection Channel="IC3" Parameters="P2_IC1" DeviceCall="0169187300"/>
    <Others>
      <IO Numero="@1" Libelle="description de Bloc1IO1" ItemOPC="Bloc1.Bloc1IO1" ItemOPCHistorique="Bloc1.Bloc1IO1" SuffixeEtat0="ARRET IO1" SuffixeEtat1="MARCHE" EtatNormal="0"/>
      <IO Numero="@2/2" Libelle="description de Bloc1IO2" ItemOPC="Bloc1.Bloc1IO2" ItemOPCHistorique="Bloc1.Bloc1IO2" SuffixeEtat0="BAS" SuffixeEtat1="HAUT" EtatNormal="1"/>
      <IO Numero="@M3" Libelle="description de Bloc2IO1" ItemOPC="Bloc2.Bloc2IO1" ItemOPCHistorique="Bloc2.Bloc2IO1" Minimum="0" Maximum="1024" Unites="m3"/>
      <IO Numero="@4/7/75" Libelle="description plus longue du Bloc2IO2" ItemOPC="Bloc2.Bloc2IO2" ItemOPCHistorique="Bloc2.Bloc2IO2" Minimum="0" Maximum="65535" Unites="KW-h"/>
      <IO Numero="@5/104.263" Libelle="description encore plus longue que la description pré£©dente du Bloc2IO3" ItemOPC="Bloc2.Bloc2IO3" ItemOPCHistorique="Bloc2.Bloc2IO3" Minimum="1024" Maximum="2048" Unites="AgeDuCapitaine"/>
      <IO Numero="@6" Libelle="description de Bloc2IO4" ItemOPC="Bloc2.Bloc2IO4" ItemOPCHistorique="Bloc2.Bloc2IO4" Unites="m3"/>
      <Files Numero="hebdo" Libelle="sans idé¥ pour la description...." ItemOPC="ProgrammeHebdo"/>
      <Historical Numero="@UI_H" Libelle="Historiques" ItemOPC="UI_H"/>
      <Historical Numero="@TRACE01" Libelle="Historiques traces 01" ItemOPC="TRACE01"/>
      <Historical Numero="@TRACE02" Libelle="Historiques traces 02" ItemOPC="TRACE02"/>
    </Others>
    <Blocks Mnemonic="Bloc1" Description="Description Bloc1" Address="@Bloc1" Parameters="Param Bloc1" Periodicity="0" IOType="0" Event="0" OPC="1" DDE="0" SNMP="0" ResultatDecouverte="0">
      <IO Mnemonic="Bloc1IO1" Description="description de Bloc1IO1" Address="@1" Parameters="Paramé´²es Bloc1IO1 x/xx/yy" Periodicity="0" IOType="0" Type="8" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
      <IO Mnemonic="Bloc1IO2" Description="description de Bloc1IO2" Address="@2/2" Parameters="Paramé´²es Bloc1IO2 -X -VV -ZZ" Periodicity="0" IOType="2" Type="8" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
    </Blocks>
    <Blocks Mnemonic="Bloc2" Description="Description Bloc2" Address="@Bloc2" Parameters="Param Bloc2" Periodicity="0" IOType="3" Event="0" OPC="1" DDE="0" SNMP="0" ResultatDecouverte="0">
      <IO Mnemonic="Bloc2IO1" Description="description de Bloc2IO1" Address="@M3" Parameters="Paramé´²es Bloc2IO1" Periodicity="0" IOType="0" Type="9" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
      <IO Mnemonic="Bloc2IO2" Description="description plus longue du Bloc2IO2" Address="@4/7/75" Parameters="Paramé´²es Bloc2IO2" Periodicity="0" IOType="1" Type="10" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
      <IO Mnemonic="Bloc2IO3" Description="description encore plus longue que la description pré£©dente du Bloc2IO3" Address="@5/104.263" Parameters="Paramé´²es Bloc2IO3" Periodicity="0" IOType="1" Type="11" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
      <IO Mnemonic="Bloc2IO4" Description="description de Bloc2IO4" Address="@6" Parameters="Paramé´²es Bloc2IO4" Periodicity="0" IOType="2" Type="12" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>
    </Blocks>
    <Files Mnemonic="ProgrammeHebdo" Description="sans idé¥ pour la description...." Address="hebdo" Parameters="Paramè´²es du programme horaire" Periodicity="0" Event="0" OPC="1" DDE="0" SNMP="0" InputFolder="&quot;c:\devio\data\download\programmes horaires\Hedo01.pgm&quot;" OutputFolder=""/>
    <Historical Mnemonic="UI_H" Description="Historiques" Address="@UI_H" Parameters="-All" Periodicity="0" Event="0" OPC="1" DDE="0" SNMP="0" StorageFolder=""/>
    <Historical Mnemonic="TRACE01" Description="Historiques traces 01" Address="@TRACE01" Parameters="-All TRACE01" Periodicity="0" Event="0" OPC="1" DDE="0" SNMP="0" StorageFolder=""/>
    <Historical Mnemonic="TRACE02" Description="Historiques traces 02" Address="@TRACE02" Parameters="-All TRACE02" Periodicity="0" Event="0" OPC="1" DDE="0" SNMP="0" StorageFolder=""/>
  </Device>
</DevioDbUpdate>
*/

VOID TelyoXMLParseConnection(xmlNode *psNode,_PDEVIO_EQUIPMENT psDevioEquipment,
							 PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSVEq)
{
PCHAR pchPropertie, pchPropertie2;
USHORT usCmpChannel;
_DEVIO_ID sId;

	// Dans le cas de TELYO III V1, les équipements sont tous sur RTC
	for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
	{
		if(psDevioEquipment->ausChannelNumber[usCmpChannel] == DEVIO_UNSIGNIFIANT)
			// un canal à initialiser
			break;
	}


	if(usCmpChannel < DEVIO_MAX_CHANNEL_EQ)
	{
		// récupérer le Call Address
		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DEVICE_CALL);

		if(pchPropertie)
		{
			strcpy(psDevioEquipment->aucCallAddress[usCmpChannel],pchPropertie);
			xmlFree(pchPropertie);
		}

		// récupérer le nom des paramètres associés aux appels sortants
		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);

		if(pchPropertie)
		{
			*pusErreur = DevIOGetIdentity(pchPropertie,DEVIO_NO_HANDLE,&sId);
			xmlFree(pchPropertie);
		}
		else
			*pusErreur = DEVIO_NOT_FOUND;

		if(!(*pusErreur))
		{
			psDevioEquipment->ausChannelParametersNumber[usCmpChannel] = sId.ulObjectNumber ;

			// récupérer le canal associé aux appels sortants
			pchPropertie2 = xmlGetProp(psNode,XML_ATTRIBUT_CHANNEL);

			if(pchPropertie2)
			{
				*pusErreur = DevIOGetIdentity(pchPropertie2,DEVIO_NO_HANDLE,&sId);
				xmlFree(pchPropertie2);
			}
			else
				*pusErreur = DEVIO_NOT_FOUND;

			if(!(*pusErreur))
			{
				psDevioEquipment->ausChannelNumber[usCmpChannel] = sId.ulObjectNumber ;

				if (fExportCSVEq)
					fprintf(fExportCSVEq, ";%s;%s;%s"
							,psDevioEquipment->aucCallAddress[usCmpChannel]
							,pchPropertie
							,pchPropertie2
							);
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode, *pusErreur);
}


USHORT TelyoXMLParseDeviceCheck(PCHAR pchMnemonic, _PDEVIO_PASSPORT psDevicePassport, _PDEVIO_EQUIPMENT psDevioEquipment, PUPDATE_CONTEXT pUC)
{
USHORT usError;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;

	if (pUC->usRequestedEquipementInterface == DEVIO_UNSIGNIFIANT)
	{
		DevIOLogMsg("TelyoXMLParseDeviceCheck", "Interface not specified");
		return DEVIO_BAD_PARAMETERS;
	}

	usError = DevIOGetPassport(pchMnemonic, DEVIO_NO_HANDLE, psDevicePassport);

	if (!usError)
	{
		*psDevioEquipment = *(psDevicePassport->psEquipment);

		psDevioEquipment->ulEquipmentInterfaceNumber = pUC->usRequestedEquipementInterface;

		strcpy(psDevioEquipment->sHeader.aucName, pchMnemonic);

		// l'équipement a été créé initialement lors de l'import ou de l'auto découverte =>
		// on retrouve son adresse protocole dans la base..
		
		// L'équipement est-il en connexion ? ou en autodécouverte ?
		if ((psDevicePassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION) ||
			(psDevicePassport->psEquipment->usStateConnection == DEVIO_CONNECTION) ||
			(psDevicePassport->psEquipment->usStateConnection == DEVIO_BUSY) ||
			(psDevicePassport->psEquipment->usStateConnection == DEVIO_PROCESS_EQUIPMENT_CONNECTION)||
			(psDevicePassport->psEquipment->usStateConnection == DEVIO_PROCEEDING))
		{
			// interdire l'auto-configuration
			DevIOLogMsg("TelyoXMLParseDeviceCheck", "Setup Error %s Connected !!", psDevioEquipment->sHeader.aucName);
			usError = DEVIO_EQUIPMENT_CONNECTION ;
		}
		else
		{
			// ED le 24/8/2007 : on vérifie si pas déja un autodécouverte en cours...
			usError = DevIOGetExtension(DEVIO_NO_NAME,
										 psDevicePassport->sId.hObjectHandle,
										 DEVIO_UNSIGNIFIANT_S,
										 DEVIO_REFERENCE_EXTENSION_DISCOVERY,
										 &psDiscoveryExtension);
			
			if (usError == DEVIO_NOT_FOUND)
			{
				usError = DEVIO_OK;
			}
			else
			{
				DevIOLogMsg("TelyoXMLParseDeviceCheck", "Setup Error %s discovery in process !!", psDevioEquipment->sHeader.aucName);
				usError = DEVIO_DISCOVERY_START;
			}
		}
	}
	else if (pUC->usRequestedEquipementInterface == psDevioEquipment->ulEquipmentInterfaceNumber)
		usError = DEVIO_OK;
	else
	{
		DevIOLogMsg("TelyoXMLParseDeviceCheck", "Setup Error %s model not in interface !!", psDevioEquipment->sHeader.aucName);
		usError = DEVIO_BAD_CONFIG; // Le modèle ne correspond pas à l'IE
	}

	return usError;
}

VOID TelyoXMLParseDevice(xmlNode *psNode, _PDEVIO_EQUIPMENT psDevioEquipment, PUPDATE_CONTEXT pUC, PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSVEq)
{
PCHAR pchPropertie = 0, pchModelName = 0, pchMnemonic = 0;
USHORT usCmpChannel;
_DEVIO_PASSPORT sDevicePassport;
CHAR achPassword[DEVIO_LEN_PASSWORD + 1];
CHAR achUser[DEVIO_LEN_USER + 1];
CHAR aucModelParameters[DEVIO_LEN_PARAMETERS+1];

	pchMnemonic = xmlGetProp(psNode, XML_ATTRIBUT_MNEMONIC);
	if (pchMnemonic != NULL)
	{
		char* pt = pchMnemonic;
		while (*pt != 0 && (isalnum(*pt) || *pt == '_')) pt += 1;
		if (*pt != 0 || (pt - pchMnemonic) > DEVIO_LEN_OBJECT_NAME)
		{
			xmlFree(pchMnemonic);
			pchMnemonic = NULL;
		}
	}

	if (pchMnemonic)
	{
		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_IE_INTERFACE);

		if (pchPropertie)
		{
		_DEVIO_ID sId;
		PCHAR pchIEName;

			// attention le nom est du type <NomServeur><NomIE> => il faut isoler le nom de l'IE
			pchIEName = &pchPropertie[strlen(DevIOSetGetServerName(NULL))];

			*pusErreur = DevIOGetIdentity(pchIEName,DEVIO_NO_HANDLE,&sId);

			if(!(*pusErreur))
			{
				pUC->usRequestedEquipementInterface =
						psDevioEquipment->ulEquipmentInterfaceNumber = 
								sId.ulObjectNumber ;
			}
			xmlFree(pchPropertie);
		}
		else if (psDevioEquipment->ulEquipmentInterfaceNumber == DEVIO_UNSIGNIFIANT)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
		}

		// Son modèle d'équipement : Exemple : S50, S500, CLIP, FORCE...
		pchModelName = xmlGetProp(psNode, XML_ATTRIBUT_MODELE);

		if(!(*pusErreur) && pchModelName)
		{
			// on récupère l'équipement par défaut, associé au model, pour connaitre
			// ses paramètres par défaut..
			if (_stricmp(pchMnemonic, pchModelName) == 0)
			{
				// cas où le XML est généré par Studio : paramétres de l'équipement dans DeviceParameters

				// Pas de canaux par défaut : 
				for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
				{
					psDevioEquipment->ausChannelNumber[usCmpChannel] = DEVIO_UNSIGNIFIANT;
				}

				*pusErreur = TelyoXMLParseDeviceCheck(pchMnemonic, &sDevicePassport, psDevioEquipment, pUC);
				if (!*pusErreur)
				{
					if (TelyoSetup.bNoDifferential)
					{
						pUC->ulNumberOfEqData = 0;
						pUC->psEquipmentData = 0;
					}
					else
						DevIODBEnumerateEquipment( sDevicePassport.sId.ulObjectNumber, &pUC->psEquipmentData, &pUC->ulNumberOfEqData );

					// On complète le modèle avec les paramètres issus de la demande.
					strncpy(psDevioEquipment->sHeader.aucName, pchMnemonic, DEVIO_LEN_OBJECT_NAME);

					// adresse obligatoire dans le cas du Studio
					pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);
					if (pchPropertie)
					{
						UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS_EQUIPMENT, psDevioEquipment->aucAddress);
						//strncpy(psDevioEquipment->aucAddress, pchPropertie, DEVIO_LEN_ADDRESS_EQUIPMENT);
						xmlFree(pchPropertie);
					}
					else
						*pusErreur = DEVIO_BAD_PARAMETERS ;
				}
			}
			else
			{
				*pusErreur = TelyoGetModelDeviceDiscovery(pchModelName, psDevioEquipment, &pUC->usModelNumber);

				if (*pusErreur == DEVIO_OK && psDevioEquipment->ulEquipmentInterfaceNumber != pUC->usRequestedEquipementInterface)
				{
					DevIOLogMsg("TelyoXMLParseDevice", "Setup Error %s model not in interface !!", psDevioEquipment->sHeader.aucName);
					*pusErreur = DEVIO_BAD_CONFIG;
				}

				if(!(*pusErreur))
				{
					// Pas de canaux par défaut : 
					for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
					{
						psDevioEquipment->ausChannelNumber[usCmpChannel] = DEVIO_UNSIGNIFIANT;
					}

					strcpy(aucModelParameters, psDevioEquipment->aucParameters);

					*pusErreur = TelyoXMLParseDeviceCheck(pchMnemonic, &sDevicePassport, psDevioEquipment, pUC);

					if(!*pusErreur)
					{
						if (TelyoSetup.bNoDifferential)
						{
							pUC->ulNumberOfEqData = 0;
							pUC->psEquipmentData = 0;
						}
						else
							DevIODBEnumerateEquipment( sDevicePassport.sId.ulObjectNumber, &pUC->psEquipmentData, &pUC->ulNumberOfEqData );

						// On complète le modèle avec les paramètres issus de la demande.
						strcpy(psDevioEquipment->sHeader.aucName, pchMnemonic);
						// address of the equipment.

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);
						if(pchPropertie)
						{
							UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS_EQUIPMENT, psDevioEquipment->aucAddress);
							//strcpy( psDevioEquipment->aucAddress, pchPropertie );
							xmlFree(pchPropertie);
							strcpy( psDevioEquipment->aucParameters, aucModelParameters );
							TelyoSetAddressAndParameters(pchModelName, 0, 0, psDevioEquipment->aucAddress, psDevioEquipment->aucParameters, TELYO_UNKNOWN_KIND, "");

							// son code d'accès
							pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PIN);
							
							strcpy(achUser,"??");
							strcpy(achPassword,"??");

							if(pchPropertie && TelyoExtractUserPasswordPsz(pchPropertie,achUser,achPassword) )
							{
								strcpy(psDevioEquipment->aucUser, achUser);
								strcpy(psDevioEquipment->aucPassword, achPassword);

								xmlFree(pchPropertie);
							}
						}

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);
						if(pchPropertie)
						{
							MergeParameters(psDevioEquipment->aucParameters, pchPropertie);
							xmlFree(pchPropertie);
						}

						*pusErreur = DEVIO_OK;
					}
				}
				else
				{
					*pusErreur = DEVIO_BAD_CONFIG ;
				}
			}
		}
		else
		{
			*pusErreur = DEVIO_BAD_PARAMETERS ;
		}
	}				
	else
	{
		*pusErreur = DEVIO_BAD_PARAMETERS ;
	}

	if (!(*pusErreur) && fExportCSVEq)
	{
		fprintf(fExportCSVEq, "%s;%s;%s"
			,pchMnemonic,pchModelName,psDevioEquipment->aucAddress);
	}

	if(pchMnemonic)
		xmlFree(pchMnemonic);
	if(pchModelName)
		xmlFree(pchModelName);

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}


USHORT TelyoXMLSearchNameScan( PUPDATE_CONTEXT pUC, PCHAR pchEntityName, PULONG pulIndex )
{
	ULONG ulIndex = 0;

	if (pUC->psEquipmentData == 0 || pUC->ulNumberOfEqData == 0)
		return DEVIO_NOT_FOUND;

	while (TRUE)
	{
		if (pUC->psEquipmentData[ulIndex].hHandle != DEVIO_NO_HANDLE && _stricmp(pUC->psEquipmentData[ulIndex].achName, pchEntityName) == 0)
		{
			*pulIndex = ulIndex;
			return DEVIO_OK;
		}

		ulIndex += 1;
		if (ulIndex >= pUC->ulNumberOfEqData)
			return DEVIO_NOT_FOUND;
	}
}

USHORT TelyoXMLSearchEntity( PUPDATE_CONTEXT pUC, USHORT usObjectType, PCHAR pchEntityName, PCHAR pchBlocName, PULONG pulIndex, PULONG pulIndexBloc );

USHORT TelyoXMLSearchEntityScan( PUPDATE_CONTEXT pUC, USHORT usObjectType, PCHAR pchEntityName, PCHAR pchBlocName, ULONG ulFirst, BOOL bDir, PULONG pulIndex, PULONG pulIndexBloc )
{
	ULONG ulIndex = ulFirst;

	if (pUC->psEquipmentData == 0 || pUC->ulNumberOfEqData == 0)
		return DEVIO_NOT_FOUND;

	while (TRUE)
	{
		if (!bDir)
		{
			if (ulIndex == 0)
				return DEVIO_NOT_FOUND;
			ulIndex -= 1;
		}

		if (pUC->psEquipmentData[ulIndex].usObjectType != usObjectType)
			return DEVIO_NOT_FOUND;
		else if (pUC->psEquipmentData[ulIndex].hHandle != DEVIO_NO_HANDLE && _stricmp(pUC->psEquipmentData[ulIndex].achName, pchEntityName) == 0)
		{
			*pulIndex = ulIndex;
			*pulIndexBloc = DEVIO_UNSIGNIFIANT;
			pchBlocName[0] = '\0';

			if (pUC->psEquipmentData[ulIndex].ulBlocNumber != DEVIO_UNSIGNIFIANT)
			{
				ULONG ulTmp;
				for (ulTmp = 0; ulTmp < pUC->ulNumberOfEqData && pUC->psEquipmentData[ulTmp].usObjectType == DEVIO_BLOC; ++ulTmp)
				{
					if (pUC->psEquipmentData[ulTmp].ulObjectNumber == pUC->psEquipmentData[ulIndex].ulBlocNumber)
					{
						*pulIndexBloc = ulTmp;
						strcpy(pchBlocName, pUC->psEquipmentData[ulTmp].achName);
						break;
					}
				}
			}
			else
				pchBlocName[0] = '\0';
			return DEVIO_OK;
		}

		if (bDir)
		{
			ulIndex += 1;
			if (ulIndex >= pUC->ulNumberOfEqData)
				return DEVIO_NOT_FOUND;
		}
	}
}


USHORT TelyoXMLSearchEntityRange( PUPDATE_CONTEXT pUC, USHORT usObjectType, PCHAR pchEntityName, PCHAR pchBlocName, ULONG ulFirst, ULONG ulLast, PULONG pulIndex, PULONG pulIndexBloc )
{
	ULONG ulIndex = (ulFirst + ulLast) / 2;

	if (pUC->psEquipmentData == 0 || pUC->ulNumberOfEqData == 0)
		return DEVIO_NOT_FOUND;

	if (pUC->psEquipmentData[ulIndex].usObjectType == usObjectType)
	{
		if (TelyoXMLSearchEntityScan( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, FALSE, pulIndex, pulIndexBloc ) != DEVIO_OK &&
			TelyoXMLSearchEntityScan( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, TRUE, pulIndex, pulIndexBloc ) != DEVIO_OK)
			return DEVIO_NOT_FOUND;
		return DEVIO_OK;
	}
	else if (usObjectType < pUC->psEquipmentData[ulIndex].usObjectType)
	{
		if (ulIndex != ulLast)
			return TelyoXMLSearchEntityRange( pUC, usObjectType, pchEntityName, pchBlocName, ulFirst, ulIndex, pulIndex, pulIndexBloc );

		return DEVIO_NOT_FOUND;
	}
	else
	{
		if (ulIndex != ulFirst)
			return TelyoXMLSearchEntityRange( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, ulLast, pulIndex, pulIndexBloc );

		return DEVIO_NOT_FOUND;
	}

	return DEVIO_NOT_FOUND;
}


USHORT TelyoXMLSearchEntity( PUPDATE_CONTEXT pUC, USHORT usObjectType, PCHAR pchEntityName, PCHAR pchBlocName, PULONG pulIndex, PULONG pulIndexBloc )
{
	ULONG ulIndex = pUC->ulNumberOfEqData / 2;

	if (pUC->psEquipmentData == 0 || pUC->ulNumberOfEqData == 0)
		return DEVIO_NOT_FOUND;

	if (pUC->psEquipmentData[ulIndex].usObjectType == usObjectType)
	{
		if (TelyoXMLSearchEntityScan( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, FALSE, pulIndex, pulIndexBloc ) != DEVIO_OK &&
			TelyoXMLSearchEntityScan( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, TRUE, pulIndex, pulIndexBloc ) != DEVIO_OK)
			return DEVIO_NOT_FOUND;
		return DEVIO_OK;
	}
	else if (usObjectType < pUC->psEquipmentData[ulIndex].usObjectType)
	{
		return TelyoXMLSearchEntityRange( pUC, usObjectType, pchEntityName, pchBlocName, 0, ulIndex, pulIndex, pulIndexBloc );
	}
	else
	{
		return TelyoXMLSearchEntityRange( pUC, usObjectType, pchEntityName, pchBlocName, ulIndex, pUC->ulNumberOfEqData, pulIndex, pulIndexBloc );
	}
}


VOID TelyoXMLEntityLinks(_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)

{
_DEVIO_ID sId;

	if( ! ((*pulCtrlSetup) & DEVIO_EQUIPMENT_CREATED))
	{
		// Au premier jour, Dieu créa l'équipement..
		// Bon dans le cas ou il avait déjà fait le boulot.. il gomme..
		if (TelyoSetup.bNoDifferential)
		{
			DevIoDBSuppress(psDevioEquipment->sHeader.aucName,  // nom de l'entité (entrée)
								   DEVIO_NO_HANDLE, //handle (entrée)
								   &sId,		  // retour : identité complète	
								   TRUE); // retrait forcé, on supprime l'entité et ses liens
		}

		*pusErreur = DevIoDBCreate(psDevioEquipment->sHeader.aucName,
							  DEVIO_EQUIPMENT, 
							   psDevioEquipment,	
							   &sId);
		
		if(!(*pusErreur))
		{
			// Ouf un petit pas pour l'homme, un grand pas pour DevIO !!..
			// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
			psDevioEquipment->sHeader.hHandle = sId.hObjectHandle ;

			// le SETUP démarre pour l'équipement
			DevIOApplicationSetEquipementStatut("",psDevioEquipment->sHeader.hHandle,DEVIO_DB_UPDATE_START);

			DevIODBCopyConnections(pUC->usModelNumber, sId.ulObjectNumber);
		}
		
		// on mémorise que l'équipement a été créé.
		(*pulCtrlSetup) |= DEVIO_EQUIPMENT_CREATED ;

		// on démarre de zéro
		memset(pUC->psDevioBloc,0,sizeof(_DEVIO_BLOC));
		memset(&pUC->sDevioData,0,sizeof(_DEVIO_DATA));
		memset(&pUC->sDevioHisto,0,sizeof(_DEVIO_HISTORICAL_DATA));
		memset(&pUC->sDevioHistoLink,0,sizeof(_DEVIO_HISTORICAL_LINK));
		memset(&pUC->sDevioFile,0,sizeof(_DEVIO_FILE_DATA));
		memset(&pUC->sDevioDTime,0,sizeof(_DEVIO_DAY_TIME_DATA));
		memset(&pUC->sDevioLogical,0,sizeof(_DEVIO_LOGICAL_DATA));
		memset(&pUC->sDevioPhysical,0,sizeof(_DEVIO_LOGICAL_DATA));
		memset(&pUC->sDevioAlarm,0,sizeof(_DEVIO_ALARM_DATA));
		pUC->usModelNumber = DEVIO_UNSIGNIFIANT;
		
		// toutes les entités à venir seront dans cet équipement
		pUC->psDevioBloc->sHeaderIO.ulEquipmentNumber = sId.ulObjectNumber;
		
		pUC->sDevioData.sHeaderIO.ulEquipmentNumber = sId.ulObjectNumber;

		pUC->sDevioHisto.sHeaderIO.ulEquipmentNumber = sId.ulObjectNumber;
		pUC->sDevioFile.sHeaderIO.ulEquipmentNumber = sId.ulObjectNumber;
		pUC->sDevioDTime.sHeaderIO.ulEquipmentNumber = sId.ulObjectNumber;

		pUC->sDevioLogical.ulEquipmentNumber = sId.ulObjectNumber;
		pUC->sDevioPhysical.ulEquipmentNumber = sId.ulObjectNumber;
		pUC->sDevioAlarm.sLogical.ulEquipmentNumber = sId.ulObjectNumber;
	}

	if( ! ((*pulCtrlSetup) & DEVIO_BLOC_CREATED))
	{
		// pas de bloc créé => plus de lien DATA - BLOC tant que l'on ne découvre pas un bloc
		pUC->sDevioData.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT ;
		pUC->sDevioFile.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT ;
		pUC->sDevioDTime.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT ;
		pUC->usCurrentBloc = DEVIO_UNSIGNIFIANT;
	}
}


USHORT TelyoXMLGetIdentity(xmlNode* psNode, PCHAR pchName, PUSHORT pusObjectType)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;
PCHAR pchProperty;

	pchProperty = xmlGetProp(psNode, XML_ATTRIBUT_MNEMONIC);
	if (pchProperty)
	{
		char* pt = pchProperty;
		while (*pt != 0 && (isalnum(*pt) || *pt == '_')) pt += 1;
		if (*pt != 0 || (pt - pchProperty) > DEVIO_LEN_OBJECT_NAME)
		{
			xmlFree( pchProperty );
			return DEVIO_BAD_PARAMETERS;
		}

		strcpy(pchName, pchProperty);
		xmlFree( pchProperty );
		usErreur = DEVIO_OK;

		pchProperty = xmlGetProp(psNode, XML_ATTRIBUT_TYPE);
		if (pchProperty)
		{
			*pusObjectType = atoi(pchProperty);
			xmlFree(pchProperty);
		}
	}

	return usErreur;
}


USHORT TelyoXMLParseHeaderIO(xmlNode *psNode,_PDEVIO_OBJECT_HEADER_IO psHeaderIO, PCHAR pchExportCSV)
{
USHORT usErreur = DEVIO_OK;
PCHAR pchPropertie;

	pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);

	if(pchPropertie)
	{
		// l'adresse de la donnée
		UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS, psHeaderIO->aucAddress);
		//strcpy(psHeaderIO->aucAddress,pchPropertie);
		xmlFree(pchPropertie);
		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PARAMETERS);

		if(pchPropertie)
		{
			// les paramètres de la donnée
			strcpy(psHeaderIO->aucParameters,pchPropertie);
			xmlFree(pchPropertie);
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_PERIODICITY);

			if(pchPropertie)
			{
				// la période de lecture cyclique
				psHeaderIO->ulPeriodicity = atol(pchPropertie);
				xmlFree(pchPropertie);
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_IOTYPE);

				if(pchPropertie)
				{
					// le type de donnée
					psHeaderIO->usIOType = (USHORT)atoi(pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					return DEVIO_BAD_PARAMETERS ;
				}
			}
			else
				return DEVIO_BAD_PARAMETERS ;
		}
		else
			return DEVIO_BAD_PARAMETERS ;
	}
	else
		return DEVIO_BAD_PARAMETERS ;


	if (pchExportCSV)
	{
		size_t len = strlen(pchExportCSV);
		sprintf(pchExportCSV + len, ";%s;\"%s\";%lu;%d", 
				psHeaderIO->aucAddress,
				psHeaderIO->aucParameters,
				psHeaderIO->ulPeriodicity,
				psHeaderIO->usIOType );
	}

return(usErreur);
}

USHORT  TelyoXMLParseHeader(xmlNode *psNode, _PDEVIO_OBJECT_HEADER psHeader, PCHAR pchExportCSV, PCHAR pchDevice)
{
USHORT usErreur = DEVIO_OK;
PCHAR pchPropertie;
int value;

	do {
		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_MNEMONIC);
		if (pchPropertie == 0)
		{
			usErreur = DEVIO_BAD_PARAMETERS;
			break;
		}
		char* pt = pchPropertie;
		while (*pt != 0 && (isalnum(*pt) || *pt == '_')) pt += 1;
		if (*pt != 0 || (pt - pchPropertie) > DEVIO_LEN_OBJECT_NAME)
		{
			xmlFree(pchPropertie);
			usErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strcpy(psHeader->aucName, pchPropertie);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_OPC);
		if(pchPropertie)
		{
			value = atoi(pchPropertie);
			if (value)
				psHeader->ulClients |= DEVIO_OPC ;
			else
				psHeader->ulClients &= ~DEVIO_OPC ;

			xmlFree(pchPropertie);
		} 

		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ARCHIVE);
		if(pchPropertie)
		{
			value = atoi(pchPropertie);
			if (value)
				psHeader->ulClients |= DEVIO_EXCEL;
			else
				psHeader->ulClients &= ~DEVIO_EXCEL;
			xmlFree(pchPropertie);
		}

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_SNMP);
		if (pchPropertie)
		{
			value = atoi(pchPropertie);
			if (value)
				psHeader->ulClients |= DEVIO_SNMP;
			else
				psHeader->ulClients &= ~DEVIO_SNMP;
			xmlFree(pchPropertie);
		}

		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_LAST_VALUE);
		if(pchPropertie)
		{
			value = atoi(pchPropertie);
			if (value)
				psHeader->ulClients |= DEVIO_ARCHIVES_REALTIME;
			else
				psHeader->ulClients &= ~DEVIO_ARCHIVES_REALTIME;
			xmlFree(pchPropertie);
		}

		if (pchExportCSV)
		{
			CHAR achDesc[2048];
			PCHAR pchDesc = xmlGetProp(psNode, XML_ATTRIBUT_DESCRIPTION);
			if (pchDesc)
				UTF82Latin( pchDesc, 2048, achDesc );

			sprintf(pchExportCSV, "%s;%s;\"%s\";%u;%d;%d;%d;%d;%d", 
					psHeader->aucName,
					pchDevice,
					pchDesc ? achDesc : "",
					psHeader->usEvenFamilly,
					(psHeader->ulClients & DEVIO_OPC) ? 1 : 0,
					(psHeader->ulClients & DEVIO_EXCEL) ? 1 : 0,
					(psHeader->ulClients & DEVIO_DDE) ? 1 : 0,
					(psHeader->ulClients & DEVIO_SNMP) ? 1 : 0,
					(psHeader->ulClients & DEVIO_ARCHIVES_REALTIME) ? 1 : 0);

			if (pchDesc)
				xmlFree(pchDesc);
		}
	} while (0);

return(usErreur);
}

VOID TelyoXMLParseDeviceParameters(xmlNode *psNode, _PDEVIO_EQUIPMENT psDevioEquipment, PUSHORT pusErreur)
{
PCHAR pchPropertie = 0;

	pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PARAMETERS);
	if (pchPropertie)
	{
		strncpy(psDevioEquipment->aucParameters, pchPropertie, DEVIO_LEN_PARAMETERS);
		xmlFree(pchPropertie);
	}

	if (DEVIO_OK != TelyoXMLParseHeader(psNode, &(psDevioEquipment->sHeader), NULL, psDevioEquipment->sHeader.aucName))
		return;

	pchPropertie = xmlGetProp(psNode, ATTRIBUT_DEVICE_TIMEOUT);
	if(pchPropertie)
	{
		psDevioEquipment->ulTimeOut = atol(pchPropertie);
		xmlFree(pchPropertie);
	}

	pchPropertie = xmlGetProp(psNode, ATTRIBUT_DEVICE_RETRIES);
	if(pchPropertie)
	{
		psDevioEquipment->usMaxRetry = atoi(pchPropertie);
		xmlFree(pchPropertie);
	}
}


VOID TelyoXMLFinaliseDevice(PUPDATE_CONTEXT pUC, _PDEVIO_EQUIPMENT psDevioEquipment, PULONG pulCtrlSetup, PUSHORT pusErreur)
{
ULONG ulIndex;
//return;

	TelyoXMLEntityLinks(psDevioEquipment, pUC, pulCtrlSetup, pusErreur);

	for (ulIndex = 0; ulIndex < pUC->ulNumberOfEqData; ++ulIndex)
	{
		if (pUC->psEquipmentData[ulIndex].hHandle != DEVIO_NO_HANDLE && pUC->psEquipmentData[ulIndex].achName[0] != '_')
		{
			_DEVIO_ID sId;
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sId, FALSE);
		}
	}
}


VOID TelyoXMLFinaliseBloc(PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
_DEVIO_ID sId;

	if((*pulCtrlSetup) & DEVIO_BLOC_CREATED )
	{
		// le bloc a été créé initialement avec 1 élément "vide"..
		// on a détecté la fin de la configuration du bloc => on le crée avec toutes les E/S associées
		// le 06/01/2008 : Ed pourr aller plus vite, par handle
/*		DevIoDBSuppress(DEVIO_NO_NAME,						//		pUC->psDevioBloc->sHeader.aucName,  // nom de l'entité (entrée)
						pUC->psDevioBloc->sHeader.hHandle,	//		DEVIO_NO_HANDLE, //handle (entrée)
							   &sId,		  // retour : identité complète	
							   TRUE); // retrait forcé, on supprime l'entité et ses liens
*/

		// attention, ace stade, le bloc contient toujours un element d'avance non renseigne
		// on le supprime SI LE BLOC N'EST PAS DEJA VIDE
		if (pUC->psDevioBloc->usNumberOfObjects > 1 || pUC->psDevioBloc->asIdElt[0].usObjectType != DEVIO_UNSIGNIFIANT_S)
			pUC->psDevioBloc->usNumberOfObjects -= 1;

		// valider le bloc en lecture périodique
		switch(pUC->psDevioBloc->sHeaderIO.usIOType)  
		{
		case DEVIO_INPUT:
		case DEVIO_INPUT_OUTPUT:
			if(pUC->psDevioBloc->sHeaderIO.ulPeriodicity)
			{
				// le protocole a indiqué que c'était scrutable..
				pUC->psDevioBloc->sHeader.ulClients |= DEVIO_PERIODIC_READ;
			}
			else
				pUC->psDevioBloc->sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
			break;
		default:
			pUC->psDevioBloc->sHeaderIO.ulPeriodicity = 0;
			pUC->psDevioBloc->sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
			break;
		}

/*		*pusErreur = DevIoDBCreate(pUC->psDevioBloc->sHeader.aucName,
							  DEVIO_BLOC, 
							   pUC->psDevioBloc,	
							   &sId);
*/
		*pusErreur = DevIoDBUpdate(pUC->psDevioBloc->sHeader.aucName, pUC->psDevioBloc->sHeader.hHandle, pUC->psDevioBloc, &sId, DEVIO_START_HOT);

		*pulCtrlSetup &= ~DEVIO_BLOC_CREATED; // il n'y a plus de bloc en cours		
		pUC->sDevioData.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		pUC->sDevioFile.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		pUC->sDevioDTime.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		pUC->usCurrentBloc = DEVIO_UNSIGNIFIANT;
	}
}

VOID TelyoXMLParseBloc(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
_DEVIO_ID sId;

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		USHORT usObjectType = DEVIO_BLOC;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			*pUC->psDevioBloc = *sPassport.sMem.psBloc;
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}


		// <Blocks Mnemonic="Bloc1" Description="Description Bloc1" Address="@Bloc1" 
		//	       Parameters="Param Bloc1" Periodicity="0" IOType="0" Event="0" 
		//			OPC="1" DDE="0" SNMP="0" ResultatDecouverte="0">

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->psDevioBloc->sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			if ( pUC->psDevioBloc->sHeader.usEvenFamilly == 0 )
				pUC->psDevioBloc->sHeader.usEvenFamilly = DEVIO_BLOC;

			*pusErreur = TelyoXMLParseHeaderIO(psNode,&(pUC->psDevioBloc->sHeaderIO), NULL);

			if(!(*pusErreur))
			{
				// les blocs sont dynamiques : on réalloue un bloc de base	
				pUC->psDevioBloc = (_PDEVIO_BLOC)DevIOMemReAlloc(pUC->psDevioBloc, sizeof(_DEVIO_BLOC));

				if(pUC->psDevioBloc)
				{
					// par défaut : un élément insignifiant.
					pUC->psDevioBloc->usNumberOfObjects = 1 ;

					pUC->psDevioBloc->asIdElt[0].usObjectType = DEVIO_UNSIGNIFIANT_S;
					pUC->psDevioBloc->asIdElt[0].ulObjectNumber = DEVIO_UNSIGNIFIANT;

					if (bExists)
					{
						*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->psDevioBloc->sHeader.hHandle, pUC->psDevioBloc, &sId, DEVIO_START_HOT);
					}
					else
					{
						// C'est OK... on crée le bloc
						*pusErreur = DevIoDBCreate(pUC->psDevioBloc->sHeader.aucName,
											  DEVIO_BLOC, 
											   pUC->psDevioBloc,	
											   &sId);
					}
					
					if(!(*pusErreur))
					{
						// Ouf un petit pas pour l'homme, un grand pas pour DevIO !!..
						// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
						pUC->psDevioBloc->sHeader.hHandle = sId.hObjectHandle ;
					}

					// on mémorise qu'un bloc a été créé.
					(*pulCtrlSetup) |= DEVIO_BLOC_CREATED ;

					// les I/O a venir seront pour ce bloc
					pUC->usCurrentBloc = sId.ulObjectNumber;
					pUC->sDevioData.sHeaderIO.ulBlocNumber = sId.ulObjectNumber;
					pUC->sDevioFile.sHeaderIO.ulBlocNumber = sId.ulObjectNumber;
					pUC->sDevioDTime.sHeaderIO.ulBlocNumber = sId.ulObjectNumber;
				}
				else
				{
					*pusErreur = DEVIO_SYSTEM_ERROR ;
				}
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}


VOID TelyoXMLParseDateTime(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV)
{
PCHAR pchPropertie;
_DEVIO_ID sId;
CHAR achDefaultValue[MAX_LEN_DEFAULT_VALUE+1];
CHAR achDeltaValue[MAX_LEN_DEFAULT_VALUE+1];
CHAR achExportCSV[2048];

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		USHORT usObjectType = DEVIO_MAX_OBJECTS;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(usObjectType == DEVIO_MAX_OBJECTS)
			usObjectType = DEVIO_DATA_DAY_TIME;
		if(*pusErreur || usObjectType == DEVIO_MAX_OBJECTS)
		{
			if (usObjectType == DEVIO_MAX_OBJECTS)
				*pusErreur = DEVIO_BAD_PARAMETERS;
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioDTime, sPassport.sMem.psDayTime, sizeof(_DEVIO_DAY_TIME_DATA));
			pUC->sDevioDTime.sHeaderIO.ulBlocNumber = pUC->usCurrentBloc;
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		// <DateTime Mnemonic="SYNCHRO" Description="SYNCHRO" Address="" Parameters="" 
		//   Periodicity="0" IOType="2" Event="0" OPC="1" SNMP="0" Archive="0" LastValue="0" 
		//   YearAddress="YYYY" MonthAddress="MO" DayAddress="DD" HourAddress="HH" 
		//   MinuteAddress="MI" SecondAddress="SS" WeekDayAddress="WD" WeekNumberAddress="WN" />

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioDTime.sHeader), achExportCSV, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			*pusErreur = TelyoXMLParseHeaderIO(psNode,&(pUC->sDevioDTime.sHeaderIO), achExportCSV);

			if(!(*pusErreur))
			{
				// valider l'E/S en lecture périodique
				if(pUC->sDevioDTime.sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT)
				{
					switch(pUC->sDevioDTime.sHeaderIO.usIOType)  
					{
					case DEVIO_INPUT:
					case DEVIO_INPUT_OUTPUT:
						if(pUC->sDevioDTime.sHeaderIO.ulPeriodicity)
						{
							// le protocole a indiqué que c'était scrutable..
							pUC->sDevioDTime.sHeader.ulClients |= DEVIO_PERIODIC_READ;
						}
						else
							pUC->sDevioDTime.sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
						break;
					default:
						pUC->sDevioDTime.sHeaderIO.ulPeriodicity = 0;
						pUC->sDevioDTime.sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
						break;
					}
				}

				if ( pUC->sDevioDTime.sHeader.usEvenFamilly == 0 )
					pUC->sDevioDTime.sHeader.usEvenFamilly = usObjectType;

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DEFAULTVALUE);

				if(pchPropertie)
				{
					strcpy(achDefaultValue,pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					strcpy(achDefaultValue,"");
					*pusErreur = DEVIO_OK;
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DELTA);

				if(pchPropertie)
				{
					strcpy(achDeltaValue,pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					strcpy(achDeltaValue,"");
					*pusErreur = DEVIO_OK;
				}

#define SET_DATE_TIME_ADDRESS(address,attrib) \
				pchPropertie = xmlGetProp(psNode, attrib); \
				if (pchPropertie) { \
					strcpy(pUC->sDevioDTime.address, pchPropertie); \
					xmlFree(pchPropertie); \
				} else { \
					strcpy(pUC->sDevioDTime.address, ""); \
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

				if (bExists)
				{
					*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioDTime.sHeader.hHandle, &pUC->sDevioDTime, &sId, DEVIO_START_HOT);
				}
				else
				{
					// C'est OK... on crée la donnée
					*pusErreur = DevIoDBCreate(pUC->sDevioDTime.sHeader.aucName,
										   usObjectType, 
										   &pUC->sDevioDTime,	
										   &sId);
				}
					
				if(!(*pusErreur))
				{
					// Ouf un petit pas pour l'homme, un grand pas pour DevIO !!..
					// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
					pUC->sDevioDTime.sHeader.hHandle = sId.hObjectHandle ;

					if (fExportCSV)
					{
						fprintf(fExportCSV, "%s;%u;%s;%s;;;;", achExportCSV
								,usObjectType
								,achDefaultValue
								,achDeltaValue);

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_FLAGS);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						fprintf(fExportCSV, "\n");
					}
				}
					
				if(pUC->sDevioDTime.sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
				{
					// l'IO est dans un bloc => on crée le lien bloc..
					// par défault, le bloc a été créé avec une donnée de base
					pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].ulObjectNumber = sId.ulObjectNumber;
					pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].usObjectType = sId.usObjectType;

					// les blocs sont dynamiques : on réalloue un bloc avec un élément en plus
					pUC->psDevioBloc = (_PDEVIO_BLOC)DevIOMemReAlloc(pUC->psDevioBloc, sizeof(_DEVIO_BLOC) +
											pUC->psDevioBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));

					if(pUC->psDevioBloc)
					{
						// une place en plus dispo : attention, il y a toujours un
						// élément d'avance.. non renseigné
						pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].usObjectType = DEVIO_UNSIGNIFIANT_S;
						pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].ulObjectNumber = DEVIO_UNSIGNIFIANT;
						pUC->psDevioBloc->usNumberOfObjects += 1 ;
					}
				}
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}


VOID TelyoXMLParseIO(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV)
{
PCHAR pchPropertie;
_DEVIO_ID sId;
CHAR achDefaultValue[MAX_LEN_DEFAULT_VALUE+1];
CHAR achDeltaValue[MAX_LEN_DEFAULT_VALUE+1];
CHAR achOutputEquation[1024]; // formule A*X+B maxi sur 1024
CHAR achInputEquation[1024]; // formule A*X+B maxi sur 1024
CHAR achExportCSV[2048];
BOOL bSubsamplingSec = FALSE;

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		USHORT usObjectType = DEVIO_MAX_OBJECTS;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur || usObjectType == DEVIO_MAX_OBJECTS)
		{
			if (usObjectType == DEVIO_MAX_OBJECTS)
				*pusErreur = DEVIO_BAD_PARAMETERS;
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioData, sPassport.sMem.psData, sizeof(_DEVIO_DATA));
			pUC->sDevioData.sHeaderIO.ulBlocNumber = pUC->usCurrentBloc;
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

	   // <IO Mnemonic="Bloc2IO1" Description="description de Bloc2IO1"
		// Address="@M3" Parameters="Paramé´²es Bloc2IO1" Periodicity="0" IOType="0"
		// Type="9" Event="0" OPC="1" DDE="0" SNMP="0" Start="0"/>

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioData.sHeader), achExportCSV, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			*pusErreur = TelyoXMLParseHeaderIO(psNode,&(pUC->sDevioData.sHeaderIO), achExportCSV);

			if(!(*pusErreur))
			{
				// valider l'E/S en lecture périodique
				if(pUC->sDevioData.sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT)
				{
					switch(pUC->sDevioData.sHeaderIO.usIOType)  
					{
					case DEVIO_INPUT:
					case DEVIO_INPUT_OUTPUT:
						if(pUC->sDevioData.sHeaderIO.ulPeriodicity)
						{
							// le protocole a indiqué que c'était scrutable..
							pUC->sDevioData.sHeader.ulClients |= DEVIO_PERIODIC_READ;
						}
						else
							pUC->sDevioData.sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
						break;
					default:
						pUC->sDevioData.sHeaderIO.ulPeriodicity = 0;
						pUC->sDevioData.sHeader.ulClients &= ~DEVIO_PERIODIC_READ;
						break;
					}
				}

				if ( pUC->sDevioData.sHeader.usEvenFamilly == 0 )
					pUC->sDevioData.sHeader.usEvenFamilly = usObjectType;

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DEFAULTVALUE);

				if(pchPropertie)
				{
					strcpy(achDefaultValue,pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					strcpy(achDefaultValue,"");
					*pusErreur = DEVIO_OK;
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DELTA);

				if(pchPropertie)
				{
					strcpy(achDeltaValue,pchPropertie);
					xmlFree(pchPropertie);
				}
				else
				{
					strcpy(achDeltaValue,"");
					*pusErreur = DEVIO_OK;
				}

				strcpy(achInputEquation,"");
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_INPUTEQUATION);

				if(pchPropertie)
				{
					if(strlen(pchPropertie))
					{
						strcpy(achInputEquation,pchPropertie);
						pUC->sDevioData.pcEquationBinElec2Phys = achInputEquation;
					}
					else
						pUC->sDevioData.pcEquationBinElec2Phys = NULL;

					xmlFree(pchPropertie);
				}
				else
				{
					pUC->sDevioData.pcEquationBinElec2Phys = NULL;
				}


				strcpy(achOutputEquation,"");
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_OUTPUTEQUATION);

				if(pchPropertie)
				{
					if(strlen(pchPropertie))
					{
						strcpy(achOutputEquation,pchPropertie);
						pUC->sDevioData.pcEquationBinPhys2Elec = achOutputEquation;
					}
					else
						pUC->sDevioData.pcEquationBinElec2Phys = NULL;

					xmlFree(pchPropertie);
				}
				else
				{
					pUC->sDevioData.pcEquationBinPhys2Elec = NULL;
				}


				pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_SUBSAMPLING_MIN);
				if (pchPropertie == 0)
				{
					pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_SUBSAMPLING_SEC);
					bSubsamplingSec = TRUE;
				}
				if (pchPropertie)
				{
					char* endpt;
					long value = strtol(pchPropertie, &endpt, 10);

					if (endpt != pchPropertie && *endpt == '\0')
					{
						if (!bSubsamplingSec)
							value *= 60;

						if (value <= 60 && value >= 0)
							pUC->sDevioData.usSubsamplingRate = value;
						else if (value <= 3600 && (value / 60) * 60 == value)
						{
							pUC->sDevioData.usSubsamplingRate = value / 60 + 256;
						}
						else if (value <= 3600 * 24 && (value / 3600) * 3600 == value)
						{
							pUC->sDevioData.usSubsamplingRate = value / 3600 + 2 * 256;
						}
						else if (value <= 256 * 3600 * 24 && (value / 24 * 3600) * 24 * 3600 == value)
						{
							pUC->sDevioData.usSubsamplingRate = value / 24 * 3600 + 3 * 256;
						}
						else
							*pusErreur = DEVIO_BAD_PARAMETERS;
					}
					else
						*pusErreur = DEVIO_BAD_PARAMETERS;

					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_SUBSAMPLING_TIME_OFF);
				if (pchPropertie != 0)
				{
					if (_stricmp(pchPropertie, "auto") == 0)
						pUC->sDevioData.usSubsamplingTimeOffsetMin = 0xFFFF;
					else
					{
						char* endpt;
						long value = strtol(pchPropertie, &endpt, 10);
						if (endpt != pchPropertie && *endpt == '\0' && ((value / 30) * 30) == value && value >= (-12 * 60) && value <= (-12 * 60))
							pUC->sDevioData.usSubsamplingTimeOffsetMin = (USHORT)value;
						else
							*pusErreur = DEVIO_BAD_PARAMETERS;
					}
					xmlFree(pchPropertie);
				}

				switch(usObjectType)
				{
					case DEVIO_DATA_ARRAY:		// array of I/O with same type
					case DEVIO_DATA_STRUCTURE:	// structures
					case DEVIO_DATA_STRING:		// String 
						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_FORMAT);

						if(pchPropertie)
						{
							pUC->sDevioData.sElectricalValue.sBuffer.usObjectType = (USHORT)atoi(pchPropertie);
							pUC->sDevioData.sPhysicalValue.sBuffer.usObjectType = (USHORT)atoi(pchPropertie);
							xmlFree(pchPropertie);
							pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ELEMENTS);

							if(pchPropertie)
							{
								pUC->sDevioData.sElectricalValue.sBuffer.usLengthMax = (USHORT)atoi(pchPropertie);
								pUC->sDevioData.sPhysicalValue.sBuffer.usLengthMax = (USHORT)atoi(pchPropertie);
								xmlFree(pchPropertie);
							}	
							else
							{
								*pusErreur = DEVIO_BAD_PARAMETERS;
							}
						}
						else
						{
							// ED suite modif demandée par CGI : pas d'array
							// *pusErreur = DEVIO_BAD_PARAMETERS;
							// Implique créé en interne AUTOCONf - DEVIO, avec valeur par défaut
							usObjectType = DEVIO_DATA_STRING;
							pUC->sDevioData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
							pUC->sDevioData.sPhysicalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
							pUC->sDevioData.sElectricalValue.sBuffer.usLengthMax = 128;
							pUC->sDevioData.sPhysicalValue.sBuffer.usLengthMax = 128;
							*pusErreur = DEVIO_OK;
						}
						break;
					default:
						TelyoSetAsciiValue(usObjectType,&(pUC->sDevioData.sDefaultValue),achDefaultValue);
						TelyoSetAsciiValue(usObjectType,&(pUC->sDevioData.sDelta),achDeltaValue);
						*pusErreur = DEVIO_OK;
						break;
				}

				if (bExists)
				{
					*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioData.sHeader.hHandle, &pUC->sDevioData, &sId, DEVIO_START_HOT);
				}
				else
				{
					// C'est OK... on crée la donnée
					*pusErreur = DevIoDBCreate(pUC->sDevioData.sHeader.aucName,
										   usObjectType, 
										   &pUC->sDevioData,	
										   &sId);
				}
					
				if(!(*pusErreur))
				{
					// Ouf un petit pas pour l'homme, un grand pas pour DevIO !!..
					// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
					pUC->sDevioData.sHeader.hHandle = sId.hObjectHandle ;

					if (fExportCSV)
					{
						CHAR achUnite[128];

						fprintf(fExportCSV, "%s;%u;%s;%s;%s;%s", achExportCSV
								,usObjectType
								,achDefaultValue
								,achDeltaValue
								,achInputEquation
								,achOutputEquation);

						switch(usObjectType)
						{
							case DEVIO_DATA_ARRAY:		// array of I/O with same type
							case DEVIO_DATA_STRUCTURE:	// structures
							case DEVIO_DATA_STRING:		// String 
								fprintf(fExportCSV, ";%u;%u",
										pUC->sDevioData.sElectricalValue.sBuffer.usObjectType,
										pUC->sDevioData.sElectricalValue.sBuffer.usLengthMax);
								break;
							default:
								fprintf(fExportCSV, ";;");
								break;
						}

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MINIMUM_PHYS);

						if(pchPropertie)
						{
							fprintf(fExportCSV, ";%s", pchPropertie);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MAXIMUM_PHYS);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_UNITES);

						if(pchPropertie) 
						{
							UTF82Latin( pchPropertie, 128, achUnite );
							fprintf(fExportCSV, ";%s", achUnite);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_SUFFIXE_ETAT0);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie); 
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_SUFFIXE_ETAT1);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie); 
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ETAT_NORMAL);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_FLAGS);

						if(pchPropertie) 
						{
							fprintf(fExportCSV, ";%s", pchPropertie);
							xmlFree(pchPropertie);
						}
						else 
							fprintf(fExportCSV, ";");

						fprintf(fExportCSV, "\n");
					}
				}
					
				if(pUC->sDevioData.sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
				{
					// l'IO est dans un bloc => on crée le lien bloc..
					// par défault, le bloc a été créé avec une donnée de base
					pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].ulObjectNumber = sId.ulObjectNumber;
					pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].usObjectType = sId.usObjectType;

					// les blocs sont dynamiques : on réalloue un bloc avec un élément en plus
					pUC->psDevioBloc = (_PDEVIO_BLOC)DevIOMemReAlloc(pUC->psDevioBloc, sizeof(_DEVIO_BLOC) +
											pUC->psDevioBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));

					if(pUC->psDevioBloc)
					{
						// une place en plus dispo : attention, il y a toujours un
						// élément d'avance.. non renseigné
						pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].usObjectType = DEVIO_UNSIGNIFIANT_S;
						pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].ulObjectNumber = DEVIO_UNSIGNIFIANT;
						pUC->psDevioBloc->usNumberOfObjects += 1 ;
					}
				}
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

VOID TelyoXMLParseFile(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
PCHAR pchPropertie;
_DEVIO_ID sId;

	// on trouve un fichier : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		USHORT usObjectType = DEVIO_DATA_FILE;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioFile, sPassport.sMem.psFile, sizeof(_DEVIO_FILE_DATA));
			pUC->sDevioFile.sHeaderIO.ulBlocNumber = pUC->usCurrentBloc;
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		// <Files Mnemonic="ProgrammeHebdo" Description="sans idéé pour la description...."
		//		  Address="hebdo" Parameters="Paramètres du programme horaire" 
		//		  Periodicity="0" Event="0" OPC="1" DDE="0" SNMP="0"
		//		  InputFolder="&quot;c:\devio\data\download\programmes horaires\Hedo01.pgm&quot;" 
		//		  OutputFolder=""/>
		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioFile.sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			if( pUC->sDevioFile.sHeader.usEvenFamilly == 0 )
				pUC->sDevioFile.sHeader.usEvenFamilly = DEVIO_DATA_FILE;

			*pusErreur = TelyoXMLParseHeaderIO(psNode,&(pUC->sDevioFile.sHeaderIO), NULL);

			if(!(*pusErreur))
			{
				// pas de bloc associé aux fichiers
				pUC->sDevioFile.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_INPUTFOLDER);

				if(pchPropertie)
				{
					strcpy(pUC->sDevioFile.sFileAttributs.aucDirFileEquipment,pchPropertie);
					xmlFree(pchPropertie);
					pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_OUTPUTFOLDER);

					if(pchPropertie)
					{
						strcpy(pUC->sDevioFile.sFileAttributs.aucDirFileSource,pchPropertie);
						xmlFree(pchPropertie);
						if (bExists)
						{
							*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioFile.sHeader.hHandle, &pUC->sDevioFile, &sId, DEVIO_START_HOT);
						}
						else
						{
							// C'est OK... on crée le bloc
							*pusErreur = DevIoDBCreate(pUC->sDevioFile.sHeader.aucName,
												  DEVIO_DATA_FILE, 
												   &pUC->sDevioFile,	
												   &sId);
						}

						if(pUC->sDevioFile.sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
						{
							// l'IO est dans un bloc => on crée le lien bloc..
							// par défault, le bloc a été créé avec une donnée de base
							pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].ulObjectNumber = sId.ulObjectNumber;
							pUC->psDevioBloc->asIdElt[(pUC->psDevioBloc->usNumberOfObjects - 1)].usObjectType = sId.usObjectType;

							// les blocs sont dynamiques : on réalloue un bloc avec un élément en plus
							pUC->psDevioBloc = (_PDEVIO_BLOC)DevIOMemReAlloc(pUC->psDevioBloc, sizeof(_DEVIO_BLOC) +
											pUC->psDevioBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));

							if(pUC->psDevioBloc)
							{
								// une place en plus dispo : attention, il y a toujours un
								// élément d'avance.. non renseigné
								pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].usObjectType = DEVIO_UNSIGNIFIANT_S;
								pUC->psDevioBloc->asIdElt[pUC->psDevioBloc->usNumberOfObjects].ulObjectNumber = DEVIO_UNSIGNIFIANT;
								pUC->psDevioBloc->usNumberOfObjects += 1 ;
							}
						}

						if(!(*pusErreur))
						{
							pUC->sDevioFile.sHeader.hHandle = sId.hObjectHandle ;
							if (_stricmp(pUC->sDevioFile.sHeaderIO.aucAddress, "planning") == 0)
								*pulCtrlSetup |= DEVIO_FILE_CREATED;
						}
					}
				}
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

VOID TelyoXMLParseHistoricalLink(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
PCHAR pchPropertie;
_DEVIO_PASSPORT sPassportIO, sPassportHisto;
_DEVIO_OBJECTHISTO_LINK sHistoLink;
PCHAR pchPoint;
USHORT usCmp=0;

	// on trouve un histo : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		// <HistoricLink Mnemonic="DeviceTestXML.Bloc1.Bloc1IO1" BlockHistoricalAddress="@HB4" DataHistoricalAddress="@HD4" /> 
		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MNEMONIC);

		if(pchPropertie)
		{
			pchPoint = pchPropertie;
			// on remplace les "." par des ":"..(DEVIO_LONG_NAME_SEPARATION_CHAR)
			while((pchPoint = strchr(pchPoint,'.')) && (usCmp++ < 2) )
			{
				*pchPoint = DEVIO_LONG_NAME_SEPARATION_CHAR;
				pchPoint+=1;
			}


			// il faut trouver le passport de l'I/O... pour être en rêgle..
			*pusErreur = DevIOGetPassport(pchPropertie,DEVIO_NO_HANDLE,&sPassportIO);

			if(!*pusErreur)
			{
				// le passport de l'histo
				*pusErreur = DevIOGetPassport(DEVIO_NO_NAME,pUC->sDevioHisto.sHeader.hHandle,&sPassportHisto);

				if(!*pusErreur)
				{
					// tout est en règle..on peut passer..
					// Numéro de l'historique
					sHistoLink.ulHistoNumber = sPassportHisto.sId.ulObjectNumber;
					sHistoLink.usDataNumber = sPassportIO.sId.ulObjectNumber ;
					sHistoLink.usDataType = sPassportIO.sId.usObjectType ;

					if (sHistoLink.usDataType >= DEVIO_DATA_BOOL && sHistoLink.usDataType <= DEVIO_DATA_STRING)
					{
						pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_BLOCHISTOADDR);
						if(pchPropertie)
						{
							UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS, sHistoLink.aucBlocAddress);
							xmlFree(pchPropertie);

							pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DATAHISTOADDR);
							if(pchPropertie)
							{
								UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS, sHistoLink.aucDataAddress);
								xmlFree(pchPropertie);

								// C'est OK... on crée
								*pusErreur = DevIoDBCreate(sPassportHisto.sId.aucName,
													  DEVIO_LINK_HISTORICAL, 
													   &sHistoLink,	
													   NULL);
							}
						}
					}
					else
					{
						// Type d'objet non autorisé dans un lien d'historique
						*pusErreur = DEVIO_BAD_CONFIG;
					}
				}
			}
			else
			{
				// On considère pas d'erreur car pour CGI on a volontairement oter les ARRAY...on considère donc désormais
				// que si une erreur arrive.. ça ne peut -être qu'à cause d'une entité ARRAY..
				*pusErreur = DEVIO_OK;
			}
		}		
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

VOID TelyoXMLParseHistorical(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
PCHAR pchPropertie;
_DEVIO_ID sId;

	// on trouve un histo : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		USHORT usObjectType = DEVIO_DATA_HISTORICAL;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioHisto, sPassport.sMem.psHistorical, sizeof(_DEVIO_HISTORICAL_DATA));
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		//  <Historical Mnemonic="UI_H" Description="Historiques"
		//				Address="@UI_H" Parameters="-All" Periodicity="0" Event="0" 
		//				OPC="1" DDE="0" SNMP="0" StorageFolder=""/>

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioHisto.sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			// pas de bloc associé aux historiques
			pUC->sDevioHisto.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

			if( pUC->sDevioHisto.sHeader.usEvenFamilly == 0 )
				pUC->sDevioHisto.sHeader.usEvenFamilly = DEVIO_DATA_HISTORICAL ;

			*pusErreur = TelyoXMLParseHeaderIO(psNode,&(pUC->sDevioHisto.sHeaderIO), NULL);

			if(!(*pusErreur))
			{
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ADDRESS);

				if(pchPropertie)
				{
					UTF82Latin(pchPropertie, DEVIO_LEN_ADDRESS, pUC->sDevioHisto.sHistoAttributs.aucDirFileEquipment);
					//strcpy(pUC->sDevioHisto.sHistoAttributs.aucDirFileEquipment,pchPropertie);
					xmlFree(pchPropertie);
				}

				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_STORAGEFOLDER);

				if(pchPropertie)
				{
					strcpy(pUC->sDevioHisto.sHistoAttributs.aucDirFileSource,pchPropertie);
					xmlFree(pchPropertie);

					if (bExists)
					{
						*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioHisto.sHeader.hHandle, &pUC->sDevioHisto, &sId, DEVIO_START_HOT);

						// Suppression des liens
						DevIoDBSuppress(sId.aucName, DEVIO_NO_HANDLE,
													   &sId,
													   FALSE);
					}
					else
					{
						// C'est OK... on crée le bloc
						*pusErreur = DevIoDBCreate(pUC->sDevioHisto.sHeader.aucName,
											  DEVIO_DATA_HISTORICAL, 
											   &pUC->sDevioHisto,	
											   &sId);
					}
					if(!(*pusErreur))
					{
						// Ouf un petit pas pour l'homme, un grand pas pour DevIO !!..
						// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
						pUC->sDevioHisto.sHeader.hHandle = sId.hObjectHandle ;
					}
				}
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}


SHORT TelyoXMLAscii2ComparisonCode(PCHAR pchComparison)
{
	// 0= aucun, 1= egal, 2= different, 3= strict (< borne inf, > borne sup), 4= strict ou egal (<= borne inf, >= borne sup)

	if (strcmp(pchComparison, "") == 0)
		return 0;
	else if (_stricmp(pchComparison, "EQUAL") == 0)
		return 1;
	else if (_stricmp(pchComparison, "DIFFERENT") == 0)
		return 2;
	else if (_stricmp(pchComparison, "GREATER THAN") == 0)
		return 3;
	else if (_stricmp(pchComparison, "GREATER THAN OR EQUAL") == 0)
		return 4;
	else if (_stricmp(pchComparison, "LESS THAN") == 0)
		return 3;
	else if (_stricmp(pchComparison, "LESS THAN OR EQUAL") == 0)
		return 4;

	return -1;
}

USHORT TelyoXMLAlarmBoundsChecking(DOUBLE dBound1, _DEVIO_OBJECT_HANDLE hBound1, PCHAR achComparison1, 
								   DOUBLE dBound2, _DEVIO_OBJECT_HANDLE hBound2, PCHAR achComparison2, 
								   _PDEVIO_ALARM_DATA psDevioAlarm)
{
	USHORT usErreur = DEVIO_OK;

	// Recherche des cas impossibles ou ambigus
	// et établissement de l'équation de déclenchement de l'alarme

	if (strcmp(achComparison1,"") == 0)
	{
		// BORNE 1 = "" 

		// Borne 2 uniquement 
		psDevioAlarm->usLogicalOperator = 0;

		if (_stricmp(achComparison2,"EQUAL") == 0 || _stricmp(achComparison2,"DIFFERENT") == 0 ||
			_stricmp(achComparison2,"LESS THAN") == 0 || _stricmp(achComparison2,"LESS THAN OR EQUAL") == 0)
		{
			// La borne 2 est la borne inférieure
			psDevioAlarm->sBoundInferior.dValue = dBound2;
			psDevioAlarm->sBoundInferior.hHandle = hBound2;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			psDevioAlarm->sBoundSuperior.dValue = 0;
			psDevioAlarm->sBoundSuperior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundSuperior.shSignCompare = 0;
		}
		else if (_stricmp(achComparison2,"GREATER THAN") == 0 || _stricmp(achComparison2,"GREATER THAN OR EQUAL") == 0)
		{
			// La borne 2 est la borne supérieure
			psDevioAlarm->sBoundInferior.dValue = 0;
			psDevioAlarm->sBoundInferior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundInferior.shSignCompare = 0;
			psDevioAlarm->sBoundSuperior.dValue = dBound2;
			psDevioAlarm->sBoundSuperior.hHandle = hBound2;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
		}
		else
			// Opérateur de comparaison inconnu
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else if (_stricmp(achComparison1,"EQUAL") == 0)
	{
		// BORNE 1 = "="

		if (strcmp(achComparison2, "") == 0)
		{
			// Borne 1 uniquement 
			psDevioAlarm->usLogicalOperator = 0;

			// La borne 1 est la borne inférieure
			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = 0;
			psDevioAlarm->sBoundSuperior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundSuperior.shSignCompare = 0;
		}
		else if (_stricmp(achComparison2, "EQUAL") == 0)
		{
			// alarme si source = borne 1 OU borne 2
			psDevioAlarm->usLogicalOperator = 2; // OU

			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = dBound2;
			psDevioAlarm->sBoundSuperior.hHandle = hBound2;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
		}
		else if (_stricmp(achComparison2, "DIFFERENT") == 0)
		{
			// cas ambigu
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2, "GREATER THAN") == 0 || _stricmp(achComparison2, "GREATER THAN OR EQUAL") == 0 )
		{
			// alarme si source = borne 1 OU ]borne 2, infini[ (ou [borne 2, infini[)
			psDevioAlarm->usLogicalOperator = 2; // OU

			// La borne 2 est la borne supérieure
			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = dBound2;
			psDevioAlarm->sBoundSuperior.hHandle = hBound2;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
		}
		else if (_stricmp(achComparison2,"LESS THAN") == 0 || _stricmp(achComparison2,"LESS THAN OR EQUAL") == 0)
		{
			// alarme si source = borne 1 OU ]infini, borne 2[ (ou ]infini, borne 2])
			psDevioAlarm->usLogicalOperator = 2; // OU

			// La borne 2 est la borne inférieure
			psDevioAlarm->sBoundInferior.dValue = dBound2;
			psDevioAlarm->sBoundInferior.hHandle = hBound2;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			psDevioAlarm->sBoundSuperior.dValue = dBound1;
			psDevioAlarm->sBoundSuperior.hHandle = hBound1;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
		}
		else
			// Opérateur de comparaison inconnu
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else if (_stricmp(achComparison1,"DIFFERENT") == 0)
	{
		// BORNE 1 = "<>"

		if (strcmp(achComparison2, "") == 0)
		{
			// Borne 1 uniquement 
			psDevioAlarm->usLogicalOperator = 0;

			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = 0;
			psDevioAlarm->sBoundSuperior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundSuperior.shSignCompare = 0;
		}
		else if (_stricmp(achComparison2, "EQUAL") == 0)
		{
			// cas ambigu
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2, "DIFFERENT") == 0)
		{
			// alarme si source <> borne 1 ET borne 2
			psDevioAlarm->usLogicalOperator = 1; // ET

			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = dBound2;
			psDevioAlarm->sBoundSuperior.hHandle = hBound2;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
		}
		else if (_stricmp(achComparison2, "GREATER THAN") == 0 || _stricmp(achComparison2, "GREATER THAN OR EQUAL") == 0 )
		{
			// alarme si source <> borne 1 ET ]borne 2, infini[ (ou [borne 2, infini[) 
			// mais seulement si borne 1 > borne 2
			if (dBound1 > dBound2)
			{
				psDevioAlarm->usLogicalOperator = 1; // ET

				// La borne 2 est la borne supérieure
				psDevioAlarm->sBoundInferior.dValue = dBound1;
				psDevioAlarm->sBoundInferior.hHandle = hBound1;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
				psDevioAlarm->sBoundSuperior.dValue = dBound2;
				psDevioAlarm->sBoundSuperior.hHandle = hBound2;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2,"LESS THAN") == 0 || _stricmp(achComparison2,"LESS THAN OR EQUAL") == 0)
		{
			// alarme si source <> borne 1 ET ]infini, borne 2[ (ou ]inifini, borne 2]), 
			// mais seulement si borne 1 < borne 2
			if (dBound1 < dBound2 || hBound1 != DEVIO_NO_HANDLE || hBound2 != DEVIO_NO_HANDLE)
			{
				psDevioAlarm->usLogicalOperator = 1; // ET

				// La borne 2 est la borne inférieure
				psDevioAlarm->sBoundInferior.dValue = dBound2;
				psDevioAlarm->sBoundInferior.hHandle = hBound2;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
				psDevioAlarm->sBoundSuperior.dValue = dBound1;
				psDevioAlarm->sBoundSuperior.hHandle = hBound1;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;
		}
		else
			// Opérateur de comparaison inconnu
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else if (_stricmp(achComparison1,"GREATER THAN") == 0 || _stricmp(achComparison1,"GREATER THAN OR EQUAL") == 0)
	{
		// BORNE 1 = ">" ou ">="

		if (strcmp(achComparison2, "") == 0)
		{
			// Borne 1 uniquement 
			psDevioAlarm->usLogicalOperator = 0;

			// La borne 1 est la borne supérieure
			psDevioAlarm->sBoundInferior.dValue = 0;
			psDevioAlarm->sBoundInferior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundInferior.shSignCompare = 0;
			psDevioAlarm->sBoundSuperior.dValue = dBound1;
			psDevioAlarm->sBoundSuperior.hHandle = hBound1;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
		}
		else if (_stricmp(achComparison2, "EQUAL") == 0)
		{
			// alarme si source = borne 2 OU ]borne 1, infini[ (ou [borne 1, infini[)
			psDevioAlarm->usLogicalOperator = 2; // OU

			// La borne 1 est la borne supérieure
			psDevioAlarm->sBoundInferior.dValue = dBound2;
			psDevioAlarm->sBoundInferior.hHandle = hBound2;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			psDevioAlarm->sBoundSuperior.dValue = dBound1;
			psDevioAlarm->sBoundSuperior.hHandle = hBound1;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
		}
		else if (_stricmp(achComparison2, "DIFFERENT") == 0)
		{
			// alarme si source <> borne 2 ET ]borne 1, infini[ (ou [borne 1, infini[) 
			// mais seulement si borne 2 > borne 1
			if (dBound2 > dBound1 || hBound1 != DEVIO_NO_HANDLE || hBound2 != DEVIO_NO_HANDLE)
			{
				psDevioAlarm->usLogicalOperator = 1;// ET

				// La borne 1 est la borne supérieure
				psDevioAlarm->sBoundInferior.dValue = dBound2;
				psDevioAlarm->sBoundInferior.hHandle = hBound2;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
				psDevioAlarm->sBoundSuperior.dValue = dBound1;
				psDevioAlarm->sBoundSuperior.hHandle = hBound1;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2, "GREATER THAN") == 0 || _stricmp(achComparison2, "GREATER THAN OR EQUAL") == 0 )
		{
			// Deux bornes supérieures ça n'a pas de sens
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2,"LESS THAN") == 0 || _stricmp(achComparison2,"LESS THAN OR EQUAL") == 0)
		{
			// Si borne 1 < borne 2 : alarme si source |borne 1, borne2| (|borne 1, infini[ ET ]infini, borne2|)
			// Si borne 1 > borne 2 : alarme si source ]infini, borne2| OU |borne 1, infini[
			// Si borne 1 = borne 2 : pas de sens
			if ((dBound1 == dBound2 && hBound1 == DEVIO_NO_HANDLE && hBound2 == DEVIO_NO_HANDLE) ||(hBound1 != DEVIO_NO_HANDLE && hBound1 == hBound2))
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
			else
			{
				if (dBound1 < dBound2 && hBound1 == DEVIO_NO_HANDLE && hBound2 == DEVIO_NO_HANDLE)
				{
					psDevioAlarm->usLogicalOperator = 1; // ET
				}
				else
				{
					psDevioAlarm->usLogicalOperator = 2; // OU
				}

				// La borne 1 est la borne supérieure
				psDevioAlarm->sBoundInferior.dValue = dBound2;
				psDevioAlarm->sBoundInferior.hHandle = hBound2;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
				psDevioAlarm->sBoundSuperior.dValue = dBound1;
				psDevioAlarm->sBoundSuperior.hHandle = hBound1;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			}
		}
		else
			// Opérateur de comparaison inconnu
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else if (_stricmp(achComparison1,"LESS THAN") == 0 || _stricmp(achComparison1,"LESS THAN OR EQUAL") == 0)
	{
		// BORNE 1 = "<" ou "<="

		if (strcmp(achComparison2, "") == 0)
		{
			// Borne 1 uniquement 
			psDevioAlarm->usLogicalOperator = 0;

			// La borne 1 est la borne inférieure
			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = 0;
			psDevioAlarm->sBoundSuperior.hHandle = DEVIO_NO_HANDLE;
			psDevioAlarm->sBoundSuperior.shSignCompare = 0;
		}
		else if (_stricmp(achComparison2, "EQUAL") == 0)
		{
			// alarme si source = borne 2 OU ]infini, borne 1] (ou ]infini, borne 1[)
			psDevioAlarm->usLogicalOperator = 2; // OU

			// La borne 1 est la borne inférieure
			psDevioAlarm->sBoundInferior.dValue = dBound1;
			psDevioAlarm->sBoundInferior.hHandle = hBound1;
			psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
			psDevioAlarm->sBoundSuperior.dValue = dBound2;
			psDevioAlarm->sBoundSuperior.hHandle = hBound2;
			psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
		}
		else if (strcmp(achComparison2, "<>") == 0)
		{
			// alarme si source <> borne 2 ET ]infini, borne 1] (ou ]infini, borne 1[) 
			// mais seulement si borne 1 > borne 2
			if (dBound1 > dBound2 || hBound1 != DEVIO_NO_HANDLE || hBound2 != DEVIO_NO_HANDLE)
			{
				psDevioAlarm->usLogicalOperator = 1;// ET

				// La borne 1 est la borne inférieure
				psDevioAlarm->sBoundInferior.dValue = dBound1;
				psDevioAlarm->sBoundInferior.hHandle = hBound1;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
				psDevioAlarm->sBoundSuperior.dValue = dBound2;
				psDevioAlarm->sBoundSuperior.hHandle = hBound2;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;
		}
		else if (_stricmp(achComparison2, "GREATER THAN") == 0 || _stricmp(achComparison2, "GREATER THAN OR EQUAL") == 0 )
		{
			// Si borne 1 > borne 2 : alarme si source |borne 2, borne1| (|borne 2, infini[ ET ]infini, borne1|)
			// Si borne 1 < borne 2 : alarme si source ]infini, borne1| OU |borne 2, infini[
			// Si borne 1 = borne 2 : pas de sens
			if ((dBound1 == dBound2 && hBound1 == DEVIO_NO_HANDLE && hBound2 == DEVIO_NO_HANDLE) ||(hBound1 != DEVIO_NO_HANDLE && hBound1 == hBound2))
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
			else
			{
				if (dBound1 > dBound2 && hBound1 == DEVIO_NO_HANDLE && hBound2 == DEVIO_NO_HANDLE)
				{
					psDevioAlarm->usLogicalOperator = 1; // ET
				}
				else
				{
					psDevioAlarm->usLogicalOperator = 2; // OU
				}

				// La borne 1 est la borne inférieure
				psDevioAlarm->sBoundInferior.dValue = dBound1;
				psDevioAlarm->sBoundInferior.hHandle = hBound1;
				psDevioAlarm->sBoundInferior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison1);
				psDevioAlarm->sBoundSuperior.dValue = dBound2;
				psDevioAlarm->sBoundSuperior.hHandle = hBound2;
				psDevioAlarm->sBoundSuperior.shSignCompare = TelyoXMLAscii2ComparisonCode(achComparison2);
			}
		}
		else if (_stricmp(achComparison2,"LESS THAN") == 0 || _stricmp(achComparison2,"LESS THAN OR EQUAL") == 0)
		{
			// Deux bornes inférieures ça n'a pas de sens
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		else
			// Opérateur de comparaison inconnu
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else
		// Opérateur de comparaison inconnu
		usErreur = DEVIO_BAD_PARAMETERS;

	return usErreur;
}

USHORT TelyoXMLParseAlarmBounds(xmlNode *psNode, _PDEVIO_ALARM_DATA psDevioAlarm, UCHAR szEquipmentName[])
{
	USHORT usErreur = DEVIO_OK;
	PCHAR pchPropertie, pchPropertie2;
	_DEVIO_ID sId;
	CHAR pszLongName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszEquipmentName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszBlocName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszVarName [DEVIO_LEN_OBJECT_LONG_NAME + 1];

	// Dans le cas où l'information source de l'alarme est analogique, 
	// on cherche les bornes 1 et 2 avec les opérateurs de comparaison associés

	if (psDevioAlarm->usSourceType != DEVIO_DATA_BOOL && 
		psDevioAlarm->usSourceType != DEVIO_DATA_LOGICAL && 
		psDevioAlarm->usSourceType != DEVIO_DATA_ALARM)
	{
		CHAR achComparison1[MAX_PATH];
		CHAR achComparison2[MAX_PATH];
		DOUBLE dBound1 = 0;
		DOUBLE dBound2 = 0;
		_DEVIO_OBJECT_HANDLE hBound1 = DEVIO_NO_HANDLE;
		_DEVIO_OBJECT_HANDLE hBound2 = DEVIO_NO_HANDLE;

		memset(achComparison1, 0, sizeof(achComparison1));
		memset(achComparison2, 0, sizeof(achComparison2));

		// recherche de l'opérateur de comparaison 1 (aucun par défaut)
		pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_COMPARISON1);
		if(pchPropertie)
		{
			if (TelyoXMLAscii2ComparisonCode(pchPropertie)==-1)
				// opérateur de comparaison incorrect
				usErreur = DEVIO_BAD_PARAMETERS;
			else
				strncpy(achComparison1, pchPropertie, min(strlen(pchPropertie), sizeof(achComparison1) - 1));

			xmlFree(pchPropertie);		
		}

		if(usErreur == DEVIO_OK)
		{
			// recherche de la borne 1
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_BOUND1);

			if(pchPropertie)
			{
				if( strcmp(achComparison1,"")!=0 )
				{
					pchPropertie2 = xmlGetProp(psNode,XML_ATTRIBUT_BOUND1TYPE);
					if (pchPropertie2)
					{
						if(_stricmp(pchPropertie2,"VARIABLE")==0)
						{
							// La borne est une info
							// Dans le cas où l'équipement n'est pas précisé dans le nom de la source, on considère que c'est l'équipement en cours
							strcpy(pszLongName, pchPropertie);
							if (DevIOLongName2ShortName(pszLongName, pszEquipmentName, pszBlocName, pszVarName) == 0)
								sprintf(pszLongName, "%s:%s", szEquipmentName, pszVarName);
							else
								strcpy(pszLongName, pchPropertie);

							if ((usErreur=DevIOGetIdentity(pszLongName, DEVIO_NO_HANDLE, &sId)) == DEVIO_OK)
								// On a son handle
								hBound1 = sId.hObjectHandle;
							else
								// L'info n'existe pas
								usErreur = DEVIO_BAD_PARAMETERS;
						}
						else
						{
							// La borne est une valeur constante (par défaut)
							dBound1 = atof(pchPropertie);
						}

						xmlFree(pchPropertie2);
					}
					else
						// La borne est une valeur constante (par défaut)
						dBound1 = atof(pchPropertie);

				}
				else
				{
					usErreur = DEVIO_BAD_PARAMETERS;
				}

				xmlFree(pchPropertie);
			}
		}

		if(usErreur == DEVIO_OK)
		{
			// recherche de l'opérateur de comparaison 2 (aucun par défaut)
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_COMPARISON2);
			if(pchPropertie)
			{
				if (TelyoXMLAscii2ComparisonCode(pchPropertie)==-1)
					// opérateur de comparaison incorrect
					usErreur = DEVIO_BAD_PARAMETERS;
				else
					strncpy(achComparison2, pchPropertie, min(strlen(pchPropertie), sizeof(achComparison2) - 1));

				xmlFree(pchPropertie);		
			}
		}

		if(usErreur == DEVIO_OK)
		{
			// recherche de la borne 2
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_BOUND2);

			if(pchPropertie )
			{
				if (strcmp(achComparison2,"")!=0)
				{
					pchPropertie2 = xmlGetProp(psNode,XML_ATTRIBUT_BOUND2TYPE);

					if (pchPropertie2 )
					{
						if(_stricmp(pchPropertie2,"VARIABLE")==0)
						{
						// La borne est une info
							// Dans le cas où l'équipement n'est pas précisé dans le nom de la source, on considère que c'est l'équipement en cours
							strcpy(pszLongName, pchPropertie);
							if (DevIOLongName2ShortName(pszLongName, pszEquipmentName, pszBlocName, pszVarName) == 0)
								sprintf(pszLongName, "%s:%s", szEquipmentName, pszVarName);
							else
								strcpy(pszLongName, pchPropertie);

							if ((usErreur=DevIOGetIdentity(pszLongName, DEVIO_NO_HANDLE, &sId)) == DEVIO_OK)
								// On a son handle
								hBound2 = sId.hObjectHandle;
							else
								// L'info n'existe pas
								usErreur = DEVIO_BAD_PARAMETERS;
						}
						else
							// La borne est une valeur constante (par défaut)
							dBound2 = atof(pchPropertie);

						xmlFree(pchPropertie2);	
					}
					else
						// La borne est une valeur constante (par défaut)
						dBound2 = atof(pchPropertie);

				}
				else
				{
					if(pchPropertie || strcmp(achComparison2,"")!=0)
						// Soit l'opérateur 2 a été défini mais sans borne 2,
						// soit la borne 2 a été défini mais sans opérateur 2
						usErreur = DEVIO_BAD_PARAMETERS;
				}

				xmlFree(pchPropertie);	
			}
		}

		if(usErreur == DEVIO_OK)
		{
			// Dans le cas d'une source analogique, il faut au moins une borne avec un opérateur associé
			if (strcmp(achComparison1,"") == 0 && strcmp(achComparison2,"") == 0)
				usErreur = DEVIO_BAD_PARAMETERS;
		}

		if(usErreur == DEVIO_OK)
		{
			usErreur = TelyoXMLAlarmBoundsChecking(dBound1, hBound1, achComparison1, dBound2, hBound2, achComparison2, psDevioAlarm);
		}
	}
	else
	{
		// Cas d'une source logique
		psDevioAlarm->sBoundInferior.dValue = 0;
		psDevioAlarm->sBoundInferior.hHandle = DEVIO_NO_HANDLE;
		psDevioAlarm->sBoundInferior.shSignCompare = 0;
		psDevioAlarm->sBoundSuperior.dValue = 0;
		psDevioAlarm->sBoundSuperior.hHandle = DEVIO_NO_HANDLE;
		psDevioAlarm->sBoundSuperior.shSignCompare = 0;
	}

	return usErreur;
}

USHORT TelyoXMLComparisonCodeConversion (BOOL bBorneInf, SHORT shCodeConfig, SHORT *pshCodeCompil)
{
	// shCodeConfig : code d'opérateur de comparaison dans la base de données DevIO
	// pshCodeCompil : code d'opérateur de comparaison dans une équation binaire (pseudo code) DevIO
	// bBorneInf : traitement d'une borne inférieure ou supérieure

	switch (shCodeConfig)
	{
		case 1: // =
			*pshCodeCompil = 70;
			break;
		case 2: // <>
			*pshCodeCompil = 75;
			break;
		case 3: // < ou >
			if (bBorneInf)
				*pshCodeCompil = 74; // <
			else
				*pshCodeCompil = 72; // >
			break;
		case 4: // <= ou >=
			if (bBorneInf)
				*pshCodeCompil = 73; // <=
			else
				*pshCodeCompil = 71; // >=
			break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	return DEVIO_OK;
}

USHORT TelyoXMLLLogicalOperatorCodeConversion (USHORT usCodeConfig, USHORT *pusCodeCompil)
{
	// usCodeConfig : code de l'opérateur logique (ET/OU) dans la base de données DevIO
	// pusCodeCompil : code de l'opérateur logique (ET/OU) dans une équation binaire (pseudo code) DevIO

	switch (usCodeConfig)
	{
		case 1: // ET
			*pusCodeCompil = 50;
			break;
		case 2: // OU
			*pusCodeCompil = 51;
			break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	return DEVIO_OK;
}

USHORT TelyoXMLAlarmEquation(_PDEVIO_ALARM_DATA psDevioAlarm)
{
	USHORT usErreur = DEVIO_OK;

	//	SI l'info source est logique
	//		SI Etat 1 ou sur front (montant, descendant ou les deux) :
	//			= <Source>
	//			--> 1|<Hdl source>|3|150
	//		SI Etat 0
	//			= Not <Source>
	//			--> 1|<Hdl source>|3|10|150
	//
	//	SI l'info source est analogique
	//		SI une seule borne (inférieure ou supérieure)
	//			IF (<Source> <opérateur de comparaison> <val borne>) THEN = TRUE ELSE = FALSE FINSI
	//			Borne constante positive ou nulle
	//				90|11|14|17|1|<Hdl source>|3|0|2,<val borne>|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//			Borne constante négative
	//				90|12|15|18|1|<Hdl source>|3|0|2,<val borne>|11|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//			Borne variable
	//				90|12|15|18|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//		SI deux bornes (inférieure et supérieure)
	//			IF (<Source> <opérateur de comparaison inf> <val borne inf> AND/OR 
	//				<Source> <opérateur de comparaison sup> <val borne sup>) THEN = TRUE ELSE = FALSE FINSI
	//			2 Bornes constantes positives ou nulles
	//				90|18|21|24|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//			1 Borne constante positive ou nulle et une borne constante négative
	//				90|19|22|25|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//			2 Bornes constantes négatives
	//				90|20|23|26|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          2 Bornes variables
	//				90|20|23|26|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          1 Borne variable et 1 Borne constante positive (l'ordre n'a pas d'importance)
	//				90|19|22|25|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          1 Borne variable et 1 Borne constante négative (l'ordre n'a pas d'importance)
	//				90|20|23|26|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//
	//	<val borne> 
	//		si >= 0 : valeur avec 10 digits et exposant. exemple : 5 --> 5.0000000000e+000
	//		si < 0 : valeur positive avec 10 digits et exposant suivi du code "11".  exemple : -5 --> 5.0000000000e+000|11
	//
	//	<code opérateur de comparaison> : 70 =
	//									  71 >=
	//									  72 >
	//									  73 <=
	//									  74 <
	//									  75 <>
	//
	//	Dans la structure _PDEVIO_ALARM_DATA, les code pour les opérateurs de comparaison sont :
	//									  1 =
	//									  2 <>
	//									  3 > pour borne inf, < pour borne sup
	//									  4 >= pour borne inf, <= pour borne sup


	if (psDevioAlarm->sBoundInferior.shSignCompare == 0 && psDevioAlarm->sBoundSuperior.shSignCompare == 0)
	{
		// Pas de borne : la source est logique
		sprintf(psDevioAlarm->sLogical.pcEquationBin, "1|%ld|3|", psDevioAlarm->ulSourceHandle);
		if (psDevioAlarm->shOnStateAlarm == 0)
			strcat(psDevioAlarm->sLogical.pcEquationBin, "10|");
		strcat(psDevioAlarm->sLogical.pcEquationBin, "150");
	}
	else if (psDevioAlarm->sBoundInferior.shSignCompare == 0 || psDevioAlarm->sBoundSuperior.shSignCompare == 0)
	{
		// Une seule borne pour une source analogique

		BOOL bBorneInf = (psDevioAlarm->sBoundInferior.shSignCompare == 0) ? FALSE : TRUE;
		DOUBLE dBorne = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.dValue : psDevioAlarm->sBoundSuperior.dValue;
		_DEVIO_OBJECT_HANDLE hBorne = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.hHandle : psDevioAlarm->sBoundSuperior.hHandle;
		SHORT shSignCompare = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.shSignCompare : psDevioAlarm->sBoundSuperior.shSignCompare;
		SHORT shCodeComparisonOperator;

		usErreur = TelyoXMLComparisonCodeConversion(bBorneInf, shSignCompare, &shCodeComparisonOperator);

		if (usErreur == DEVIO_OK)
		{
			sprintf(psDevioAlarm->sLogical.pcEquationBin, "90|");
			if (dBorne >= 0 && hBorne == DEVIO_NO_HANDLE)
				// Borne constante positive
				strcat(psDevioAlarm->sLogical.pcEquationBin, "11|14|17|");
			else
				// Borne constante négative ou Borne variable
				strcat(psDevioAlarm->sLogical.pcEquationBin, "12|15|18|");

			sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
					 "1|%ld|3|", psDevioAlarm->ulSourceHandle);

			if(hBorne == DEVIO_NO_HANDLE)
				// Borne constante (positive ou négative)
				sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
						 "0|2,%.10e|", fabs(dBorne));
			else
				// Borne variable
				sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
						 "1|%ld|3|", hBorne);

			if (dBorne < 0 && hBorne == DEVIO_NO_HANDLE)
				// Borne constante négative
				strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");

			sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
					 "%d|91|0|2,1|91|0|2,0|91|150", shCodeComparisonOperator);
		}
		
	}
	else
	{
		// Deux bornes pour une source analogique

		SHORT shCodeComparisonOperatorInf;
		SHORT shCodeComparisonOperatorSup;
		USHORT usCodeLogicalOperator;

		usErreur = TelyoXMLComparisonCodeConversion(TRUE, psDevioAlarm->sBoundInferior.shSignCompare, &shCodeComparisonOperatorInf);

		if(usErreur == DEVIO_OK)
		{
			usErreur = TelyoXMLComparisonCodeConversion(FALSE, psDevioAlarm->sBoundSuperior.shSignCompare, &shCodeComparisonOperatorSup);

			if(usErreur == DEVIO_OK)
			{
				usErreur = TelyoXMLLLogicalOperatorCodeConversion (psDevioAlarm->usLogicalOperator, &usCodeLogicalOperator);

				if(usErreur == DEVIO_OK)
				{
					sprintf(psDevioAlarm->sLogical.pcEquationBin, "90|");
					if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						//
						// 2 Bornes constantes
						//
						if (psDevioAlarm->sBoundInferior.dValue >= 0 && psDevioAlarm->sBoundSuperior.dValue >= 0)
							// Deux bornes constantes positives
							strcat(psDevioAlarm->sLogical.pcEquationBin, "18|21|24|");
						else if ((psDevioAlarm->sBoundInferior.dValue >= 0) || (psDevioAlarm->sBoundSuperior.dValue >= 0))
							// une borne constante négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "19|22|25|");
						else
							// deux bornes constante négatives
							strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
					}
					else if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE || psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						//
						// 1 Borne variable et 1 Borne constante (positive ou négative)
						//
						if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundInferior.dValue >= 0 ||
							psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundSuperior.dValue >= 0)
						{
							// La Borne constante est positive
							strcat(psDevioAlarm->sLogical.pcEquationBin, "19|22|25|");
						}
						else
						{
							// La Borne constante est négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
						}
					}
					else
					{
						//
						// 2 Bornes variables
						//
						strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
					}

					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "1|%ld|3|", psDevioAlarm->ulSourceHandle);

					if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE)
					{
						// La borne inférieure est constante
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "0|2,%.10e|", fabs(psDevioAlarm->sBoundInferior.dValue));

						if (psDevioAlarm->sBoundInferior.dValue < 0)
							// La borne inférieure est constante et négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");
					}
					else
						// La borne inférieure est variable
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "1|%ld|3|", psDevioAlarm->sBoundInferior.hHandle);



					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "%d|1|%ld|3|", shCodeComparisonOperatorInf, psDevioAlarm->ulSourceHandle);

					if (psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						// La Borne supérieure est constante
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "0|2,%.10e|", fabs(psDevioAlarm->sBoundSuperior.dValue));

						if (psDevioAlarm->sBoundSuperior.dValue < 0)
							// La borne supérieure est constante et négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");
					}
					else
						// La borne supérieure est variable
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "1|%ld|3|", psDevioAlarm->sBoundSuperior.hHandle);


					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "%d|%d|91|0|2,1|91|0|2,0|91|150", shCodeComparisonOperatorSup, usCodeLogicalOperator);
				}
			}
		}
	}

	return usErreur;
}


USHORT TelyoXmlParseEquation(PCHAR achEquipment, PCHAR *ppcEquationBin, PCHAR pchProperty, PCHAR achEquation)
{
	PCHAR p0 = pchProperty;
	PCHAR d = achEquation;
	int inside = 0;

	while (p0 != 0)
	{
		PCHAR p = strchr(p0, '@');
		if (p == 0)
		{
			strcpy(d, p0);
			break;
		}
		else
		{
			if (inside == 0)
			{
				strncpy(d, p0, p - p0);
				d += (p - p0);
				*d = '\0';
			}
			else
			{
				int nb;
				USHORT usErreur;
				_DEVIO_PASSPORT sPassportInfo ;
				CHAR achMnemo[3*DEVIO_LEN_OBJECT_NAME+1];

				sprintf(achMnemo, "%s:%*.*s", achEquipment, (int)(p - p0), (int)(p - p0), p0);
				usErreur = DevIOGetPassport(achMnemo,DEVIO_NO_HANDLE,&sPassportInfo);
				if (usErreur != DEVIO_OK)
					return usErreur;

				nb = sprintf(d, "%lu", sPassportInfo.sId.hObjectHandle);
				d += nb;
			}
			inside = 1 - inside;
		}

		p0 = p + 1;
	}

	if (inside == 0)
		*ppcEquationBin = achEquation;

	return inside == 0 ? DEVIO_OK : DEVIO_BAD_PARAMETERS;
}

//      <Logical Mnemonic="LOG_TEST_C1" Event="5" OPC="1" DDE="0" SNMP="0" Archive="0" Equation="..." />
VOID TelyoXMLParseLogical(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV)
{
PCHAR pchPropertie;
_DEVIO_ID sId;
CHAR achEquation[1024];

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		USHORT usObjectType = DEVIO_DATA_LOGICAL;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioLogical, sPassport.sMem.psLogical, sizeof(_DEVIO_LOGICAL_DATA));
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioLogical.sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			strcpy(achEquation,"");
			pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_EQUATION);

			if(pchPropertie)
			{
				if(strlen(pchPropertie))
				{
					*pusErreur = TelyoXmlParseEquation(psDevioEquipment->sHeader.aucName, &pUC->sDevioLogical.pcEquationBin, pchPropertie, achEquation);
				}
				else
					*pusErreur = DEVIO_BAD_PARAMETERS;

				xmlFree(pchPropertie);
			}
			else
			{
				*pusErreur = DEVIO_BAD_PARAMETERS;
			}

			if(!(*pusErreur))
			{
				if (bExists)
				{
					*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioLogical.sHeader.hHandle, &pUC->sDevioLogical, &sId, DEVIO_START_HOT);
				}
				else
				{
					// C'est OK... on crée la variable
					*pusErreur = DevIoDBCreate(pUC->sDevioLogical.sHeader.aucName,
										   DEVIO_DATA_LOGICAL, 
										   &pUC->sDevioLogical,	
										   &sId);
				}
			}
							
			if(!(*pusErreur))
			{
				// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
				pUC->sDevioLogical.sHeader.hHandle = sId.hObjectHandle ;
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

//      <Analog Mnemonic="LOG_TEST_C1" Event="5" OPC="1" DDE="0" SNMP="0" Archive="0" Equation="..." />
VOID TelyoXMLParsePhysical(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV)
{
	PCHAR pchPropertie;
	_DEVIO_ID sId;
	CHAR achEquation[1024];

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		USHORT usObjectType = DEVIO_DATA_PHYSICAL;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioPhysical, sPassport.sMem.psPhysical, sizeof(_DEVIO_PHYSICAL_DATA));
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioPhysical.sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			// Valeur par défaut et de référence à 0.0 (? pour l'instant)
			strcpy(achEquation,"");
			pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_EQUATION);

			if(pchPropertie)
			{
				if(strlen(pchPropertie))
				{
					*pusErreur = TelyoXmlParseEquation(psDevioEquipment->sHeader.aucName, &pUC->sDevioPhysical.pcEquationBin, pchPropertie, achEquation);
				}
				else
					*pusErreur = DEVIO_BAD_PARAMETERS;

				xmlFree(pchPropertie);
			}
			else
			{
				*pusErreur = DEVIO_BAD_PARAMETERS;
			}

			if(!(*pusErreur))
			{
				if (bExists)
				{
					*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioPhysical.sHeader.hHandle, &pUC->sDevioPhysical, &sId, DEVIO_START_HOT);
				}
				else
				{
					// C'est OK... on crée la variable
					*pusErreur = DevIoDBCreate(pUC->sDevioPhysical.sHeader.aucName,
										   DEVIO_DATA_PHYSICAL, 
										   &pUC->sDevioPhysical,	
										   &sId);
				}
			}
							
			if(!(*pusErreur))
			{
				// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
				pUC->sDevioPhysical.sHeader.hHandle = sId.hObjectHandle ;
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}


// Dans le XML, une alarme est définie comme dans l'exemple qui suit :
//
//	....
//	<AllVariables>
//      <Alarm Mnemonic="ALARM_TEST_C1" Event="253" OPC="1" DDE="0" SNMP="0" Archive="0" Source="EQ_Modbus_Esclave:E_C1" Condition="STATE_1" LifeCycle="NO_ACK" ActivationDelay="5" DeactivationDelay="10" />
//      <Alarm Mnemonic="ALARM_TEST_C2" Event="253" OPC="1" DDE="0" SNMP="0" Archive="0" Source="EQ_Modbus_Esclave:E_C2" Condition="STATE_1" LifeCycle="NO_ACK" />
//      <Alarm Mnemonic="ALARM_TEST_C3" Event="253" OPC="1" DDE="0" SNMP="0" Archive="0" Source="EQ_Modbus_Esclave:E_C3" Condition="STATE_1" LifeCycle="NO_ACK" />
//      <Alarm Mnemonic="ALARM_TEST_C4" Event="253" OPC="1" DDE="0" SNMP="0" Archive="0" Source="EQ_Modbus_Esclave:E_C4" Condition="STATE_1" LifeCycle="NO_ACK" />
//	    <Alarm Mnemonic="ALARM_TEST_H1" Event="253" OPC="1" DDE="0" SNMP="0" Archive="0" Source="EQ_Modbus_Esclave:E_H1" Bound1="10"  Comparison1="GREATER THAN OR EQUAL" Bound2="20" Comparison2="LESS THAN" LifeCycle="NO_ACK"/>
//	</AllVariables>
//	.......
//
//	Source : information (logique ou analogique) qui est à l'origine de la condition d'alarme. Elle est désignée par son "nom long" ou "court". Dans le cas
//           d'un "nom court", on considère que l'information est rattachée à l'équipement en cours).
//	Condition : lorsque la source est une information logique, ce paramètre indique comment la condition d'alarme varie (STATE_1 par défaut).
//						STATE_0 : la condition d'alarme est à 1 lorsque la source est à 0
//						STATE_1 : la condition d'alarme est à 1 lorsque la source est à 1. C'est la valeur par défaut.
//						PULSE_UP : une instance de l'alarme apparaît sur front montant de la source (l'alarme est donc multiple).
//						PULSE_DOWN : une instance de l'alarme apparaît sur front descendant de la source (l'alarme est donc multiple).
//						PULSE_UP_DOWN : une instance de l'alarme apparaît sur front descendant ou descendant de la source (l'alarme est donc multiple).
//				Lorsque la source est une information analogique, la condition d'alarme est le résultat logique d'une équation appliquée à la source.
//				Dans ce cas, ce paramètre n'est pas pris en compte.
//	LifeCycle : type de cycle de vie pour l'alarme (ACK par défaut)
//						NO_ACK : sans acquittement. Lorsque la condition d'alarme disparaît (repasse à 0), l'alarme est terminée.
//						ACK : avec acquittement. L'alarme est terminée lorsque la condition est repassée à 0 et qu'elle a été acquittée.
//							  L'acquittement peut être réalisé avant ou après la disparition de la condition d'alarme.
//							  C'est la valeur par défaut.
//						ACK_END : avec acquittement et fin d'intervention. L'alarme est terminée lorsque la condition est repassée à 0, qu'elle a été acquittée
//								  et qu'une fin d'intervention a été déclarée.
//								  L'acquittement peut être réalisé avant ou après la disparition de la condition d'alarme.
//								  Une fin d'intervention peut être effective uniquement si l'alarme est acquittée et que sa condition est à 0.
//	ActivationDelay : délai d'activation de l'alarme exprimé en secondes. Lorsque la condition d'alarme passe à 1, l'alarme devient active une fois le delai écoulé
//					  sans repassage à 0 de la condition. La valeur par défaut est 0s.
//	DeactivationDelay : délai de désactivation de l'alarme exprimé en secondes. Lorsque la condition d'alarme repasse à 0, l'alarme redevient inactive une fois le delai
//						écoulé sans repassage à 1 de la condition. La valeur par défaut est 0s.
//	ActiveStateMessage : message texte associé à l'état actif de l'alarme. La valeur par défaut est un message vide.
//	UnactiveStateMessage : message texte associé à l'état inactif de l'alarme. La valeur par défaut est un message vide.
//	Masking : information logique pouvant masquer automatiquement l'activation de l'alarme (aucune information de masquage par défaut). Elle est désignée par son "nom long".
//			  L'activation d'une alarme est masquée lorsque l'information de masquage est à 1 au moment du passage à 1 de la condition d'alarme.
//  Bound1Type : type de seuil 1 (CONSTANT par défaut)
//                       CONSTANT : la valeur du seuil 1 est une valeur constante
//                       VARIABLE : la valeur du seuil 1 est renseignée dans une info (variable)
//	Bound1 : seuil 1 pour une alarme dont l'information source est analogique (non pris en compte si la source est logique).
//           Renseigné par une valeur numérique si son type (Bound1Type) est "CONSTANT", par le mnémonique d'une information si son type est "VARIABLE"
//			 Par défaut, il n'y a pas de seuil 1. Si un seuil 1 est spécifié, son opérateur de comparaison (Comparison1) doit l'être également.
//  Bound2Type : type de seuil 2 (CONSTANT par défaut)
//                       CONSTANT : la valeur du seuil 2 est une valeur constante
//                       VARIABLE : la valeur du seuil 2 est renseignée dans une info (variable)
//	Bound2 : seuil 2 pour une alarme dont l'information source est analogique (non pris en compte si la source est logique).
//           Renseigné par une valeur numérique si son type (Bound2Type) est "CONSTANT", par le mnémonique d'une information si son type est "VARIABLE"
//			 Par défaut, il n'y a pas de seuil 2. Si un seuil 2 est spécifié, son opérateur de comparaison (Comparison2) doit l'être également.
//	Comparison1 : opérateur de comparaison appliquée au seuil 1. 
//						EQUAL : la valeur de la source doit être égale au seuil 1
//						DIFFERENT : la valeur de la source doit être différente du seuil 1
//						GREATER THAN : la valeur de la source doit supérieure au seuil 1
//						GREATER THAN OR EQUAL : la valeur de la source doit supérieure ou égale au seuil 1
//						LESS THAN : la valeur de la source doit inférieure au seuil 1
//						LESS THAN OR EQUAL : la valeur de la source doit inférieure ou égale au seuil 1
//				  Par défaut, il n'y a pas d'opérateur de comparaison 1. Si un opérateur de comparaison 1 est spécifié, son seuil (Bound1) doit l'être également.
//	Comparison2 : idem Comparison2 mais pour le seuil 2.
//
//
VOID TelyoXMLParseAlarm(xmlNode *psNode,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV)
{
	PCHAR pchPropertie;
	_DEVIO_ID sId;
	CHAR achEquation[1024];
	CHAR pszLongName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszEquipmentName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszBlocName [DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR pszVarName [DEVIO_LEN_OBJECT_LONG_NAME + 1];

	// on trouve un bloc : cela veut dire que l'on a fini de parser tous les noeuds définissant
	// au préalable l'équipement.
	
	// Est-ce le premier noeud trouvé après les noeuds définissant l'équipement ? 
	// si oui, il faut créer l'équipement....et faire les liens par défaut
	// pour les entités à venir
	TelyoXMLEntityLinks(psDevioEquipment,pUC,pulCtrlSetup,pusErreur);

	if(!(*pusErreur))
	{
		CHAR achMnemonic[DEVIO_LEN_OBJECT_NAME+1];
		CHAR achBlocName[DEVIO_LEN_OBJECT_NAME+1];
		BOOL bExists;
		ULONG ulIndex, ulBlocIndex;
		USHORT usObjectType = DEVIO_DATA_ALARM;

		*pusErreur = TelyoXMLGetIdentity(psNode, achMnemonic, &usObjectType);
		if(*pusErreur)
		{
			TelyoXMLSetErrorOnNode(psNode,*pusErreur);
			return;
		}

		if (bExists = (TelyoXMLSearchEntity(pUC, usObjectType, achMnemonic, achBlocName, &ulIndex, &ulBlocIndex) == DEVIO_OK))
		{
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			memcpy(&pUC->sDevioAlarm, sPassport.sMem.psAlarm, sizeof(_DEVIO_ALARM_DATA));
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // ne pas supprimer
		}
		else if (TelyoXMLSearchNameScan(pUC, achMnemonic, &ulIndex) == DEVIO_OK)
		{
			// Changement de type
			_DEVIO_PASSPORT sPassport;
			DevIOGetPassport(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle, &sPassport);
			DevIoDBSuppress(DEVIO_NO_NAME, pUC->psEquipmentData[ulIndex].hHandle,
							&sId,
							FALSE);
			pUC->psEquipmentData[ulIndex].hHandle = DEVIO_NO_HANDLE; // déjà supprimé
		}

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioAlarm.sLogical.sHeader), NULL, psDevioEquipment->sHeader.aucName);

		if(!(*pusErreur))
		{
			// La famille est toujours forcée à 253
			pUC->sDevioAlarm.sLogical.sHeader.usEvenFamilly = 253;

			// Valeur par défaut et de référece de la condition d'alarme toujours à false
			pUC->sDevioAlarm.sLogical.bDefaultValue = FALSE;
			pUC->sDevioAlarm.sLogical.bReference = FALSE;

			// Détection de l'information source de l'alarme par son nom long (obligatoire)
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_SOURCE);
			if(pchPropertie)
			{
				// Dans le cas où l'équipement n'est pas précisé dans le nom de la source, on considère que c'est l'équipement en cours
				strcpy(pszLongName, pchPropertie);
				if (DevIOLongName2ShortName(pszLongName, pszEquipmentName, pszBlocName, pszVarName) == 0)
					sprintf(pszLongName, "%s:%s", psDevioEquipment->sHeader.aucName, pszVarName);
				else
					strcpy(pszLongName, pchPropertie);

				xmlFree(pchPropertie);	

				if ((*pusErreur=DevIOGetIdentity(pszLongName, DEVIO_NO_HANDLE, &sId)) == DEVIO_OK)
				{
					pUC->sDevioAlarm.ulSourceHandle = sId.hObjectHandle;
					pUC->sDevioAlarm.usSourceID = sId.ulObjectNumber;
					pUC->sDevioAlarm.usSourceType = sId.usObjectType;
				}
				else
					// L'info n'existe pas
					*pusErreur = DEVIO_BAD_PARAMETERS;
			}
			else
				// L'info n'est pas précisée
				*pusErreur = DEVIO_BAD_PARAMETERS;

			if(!(*pusErreur))
			{
				// Détection de la condition d'alarme (sur Etat 1 par défaut = STATE_1)
				pUC->sDevioAlarm.bPulseFront = FALSE;
				pUC->sDevioAlarm.bPulseBack = FALSE;
				pUC->sDevioAlarm.shOnStateAlarm = 1;
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_CONDITION);
				if (pchPropertie)
				{
					if (_stricmp(pchPropertie, "STATE_0") == 0)
					{
						// Alarme sur état 0
						pUC->sDevioAlarm.shOnStateAlarm = 0;
					}
					else if (_stricmp(pchPropertie, "STATE_1") == 0)
					{
						// Alarme sur état 1 (par défaut)
					}
					else if (_stricmp(pchPropertie, "PULSE_UP") == 0)
					{
						// Alarme multiple sur front montant
						pUC->sDevioAlarm.bPulseFront = TRUE;
						pUC->sDevioAlarm.shOnStateAlarm = -1;
					}
					else if (_stricmp(pchPropertie, "PULSE_DOWN") == 0)
					{
						// Alarme multiple sur front descendant
						pUC->sDevioAlarm.bPulseBack = TRUE;
						pUC->sDevioAlarm.shOnStateAlarm = -1;
					}
					else if (_stricmp(pchPropertie, "PULSE_UP_DOWN") == 0)
					{
						// Alarme multiple sur front montant et descendant
						pUC->sDevioAlarm.bPulseFront = TRUE;
						pUC->sDevioAlarm.bPulseBack = TRUE;
						pUC->sDevioAlarm.shOnStateAlarm = -1;
					}
					else
						*pusErreur = DEVIO_BAD_PARAMETERS;

					xmlFree(pchPropertie);
				}
			}

			if(!(*pusErreur))
			{
				// Détection du cycle de vie de l'alarme (avec acquittement et sans fin d'intervention par défaut = ACK)
				pUC->sDevioAlarm.shAcknowledgement = 1;
				pUC->sDevioAlarm.shEndIntervention = 0;
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_LIFECYCLE);
				if (pchPropertie)
				{
					if (_stricmp(pchPropertie, "NO_ACK") == 0)
					{
						// Cycle de vie sans acquittement : possible uniquement pour une alarme sur état
						if (pUC->sDevioAlarm.shOnStateAlarm != -1)
							pUC->sDevioAlarm.shAcknowledgement = 0;
						else
							*pusErreur = DEVIO_BAD_PARAMETERS;
					}
					else if (_stricmp(pchPropertie, "ACK") == 0)
					{
						// Cycle de vie avec acquittement et sans fin d'intervention (par défaut)
					}
					else if (_stricmp(pchPropertie, "ACK_END") == 0)
					{
						// Cycle de vie avec acquittement et avec fin d'intervention
						pUC->sDevioAlarm.shEndIntervention = 1;
					}
					else
						*pusErreur = DEVIO_BAD_PARAMETERS;

					xmlFree(pchPropertie);
				}
			}


			if(!(*pusErreur))
			{
				// Détection du délai d'activation en secondes (0 par défaut)
				pUC->sDevioAlarm.ulDelayAlarmActivation = 0;
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ACTIVATIONDELAY);
				if (pchPropertie)
				{
					pUC->sDevioAlarm.ulDelayAlarmActivation = atol(pchPropertie);
					xmlFree(pchPropertie);
				}

				// Détection du délai de désactivation en secondes (0 par défaut)
				pUC->sDevioAlarm.ulDelayAlarmDeactivation = 0;
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_DEACTIVATIONDELAY);
				if (pchPropertie)
				{
					pUC->sDevioAlarm.ulDelayAlarmDeactivation = atol(pchPropertie);
					xmlFree(pchPropertie);
				}

				// Détection du message associée à l'alarme active ("" par défaut)
				memset(pUC->sDevioAlarm.achAlarmMessageActive,0,sizeof(pUC->sDevioAlarm.achAlarmMessageActive));
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_ACTIVESTATEMESSAGE);
				if (pchPropertie)
				{
					strncpy(pUC->sDevioAlarm.achAlarmMessageActive, pchPropertie, min(strlen(pchPropertie), sizeof(pUC->sDevioAlarm.achAlarmMessageActive) -1));
					xmlFree(pchPropertie);
				}

				// Détection du message associée à l'alarme inactive ("" par défaut)
				memset(pUC->sDevioAlarm.achAlarmMessageUnactive,0,sizeof(pUC->sDevioAlarm.achAlarmMessageUnactive));
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_UNACTIVESTATEMESSAGE);
				if (pchPropertie)
				{
					strncpy(pUC->sDevioAlarm.achAlarmMessageUnactive, pchPropertie, min(strlen(pchPropertie), sizeof(pUC->sDevioAlarm.achAlarmMessageUnactive) -1));
					xmlFree(pchPropertie);
				}

				// Détection de l'information de masquage à partir de son nom long (aucune par défaut)
				pUC->sDevioAlarm.ulMaskHandle = DEVIO_NO_HANDLE;
				pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_MASKING);
				if(pchPropertie)
				{
					if (DevIOGetIdentity(pchPropertie, DEVIO_NO_HANDLE, &sId) == DEVIO_OK)
					{
						// L'info existe bien. Elle doit être logique
						if (sId.usObjectType == DEVIO_DATA_BOOL || 
							sId.usObjectType == DEVIO_DATA_LOGICAL  || 
							sId.usObjectType == DEVIO_DATA_ALARM)
						{
							pUC->sDevioAlarm.ulMaskHandle = sId.hObjectHandle;
							pUC->sDevioAlarm.usMaskID = sId.ulObjectNumber;
							pUC->sDevioAlarm.usMaskType = sId.usObjectType;
						}
						else
							*pusErreur = DEVIO_BAD_PARAMETERS;
					}
					else
						// L'info n'existe pas
						*pusErreur = DEVIO_BAD_PARAMETERS;

					xmlFree(pchPropertie);
				}
			}

			if(!(*pusErreur))
			{
				// Recherche des bornes pour l'établissement de la condition d'alarme
				*pusErreur = TelyoXMLParseAlarmBounds(psNode, &pUC->sDevioAlarm, psDevioEquipment->sHeader.aucName);
			}

			if(!(*pusErreur))
			{
				// Affectation de l'équation pour l'établissement de la condition d'alarme
				pUC->sDevioAlarm.sLogical.pcEquationBin = achEquation;
				*pusErreur = TelyoXMLAlarmEquation(&pUC->sDevioAlarm);
			}

			if(!(*pusErreur))
			{
				if (bExists)
				{
					*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, pUC->sDevioAlarm.sLogical.sHeader.hHandle, &pUC->sDevioAlarm, &sId, DEVIO_START_HOT);
				}
				else
				{
					// C'est OK... on crée l'alarme
					*pusErreur = DevIoDBCreate(pUC->sDevioAlarm.sLogical.sHeader.aucName,
										   DEVIO_DATA_ALARM, 
										   &pUC->sDevioAlarm,	
										   &sId);
				}
			}
							
			if(!(*pusErreur))
			{
				// on mémorise les ID pour la suite des liens entre entités à venir (Blocs, histo, E/S, fichiers..)
				pUC->sDevioAlarm.sLogical.sHeader.hHandle = sId.hObjectHandle ;
			}
		}
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

/*
  <IE Mnemonic="IE_ONETOO" Description="" Program="DevIOIEOneToo.exe" Arguments="-LOG -KA 30" Timeout="5000" Retries="0" Services="1" Trace="1" Event="5" OPC="1" Archive="0" LastValue="0" />
*/
VOID TelyoXMLParseIE(xmlNode *psNode, PUPDATE_CONTEXT pUC, PUSHORT pusErreur)
{
PCHAR pchPropertie = 0;
USHORT usErreur;
ULONG shortData;
_DEVIO_PASSPORT sPassport;
_DEVIO_ID sId;

	memset(&pUC->sDevioIE, 0, sizeof pUC->sDevioIE);

	do {
		char* p = 0;
		BOOL pok;

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioIE.sHeader), NULL, pUC->sDevioIE.sHeader.aucName);

		if(*pusErreur)
			break;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PROGRAM);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		if (strstr(pchPropertie, "DevIOIE") != pchPropertie || (p = strstr(pchPropertie, ".exe")) == 0 || p[4] != '\0')
		{
			xmlFree(pchPropertie);
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioIE.aucDirFile, pchPropertie, sizeof pUC->sDevioIE.aucDirFile);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_ARGUMENTS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioIE.aucArguments, pchPropertie, sizeof pUC->sDevioIE.aucArguments);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_TIMEOUT);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		pUC->sDevioIE.ulTimeOut = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_RETRIES);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		shortData = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok || shortData > USHRT_MAX)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioIE.usMaxRetry = (USHORT)shortData;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_SERVICES);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		shortData = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok || shortData > USHRT_MAX)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioIE.usNbMaxServices = (USHORT)shortData;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_TRACE);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		shortData = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok || shortData > 1)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioIE.bScreen = (BOOL)shortData;

		usErreur = DevIOGetPassport(pUC->sDevioIE.sHeader.aucName, DEVIO_NO_HANDLE, &sPassport);
		if (usErreur == DEVIO_OK)
		{
			if (sPassport.sId.usObjectType != DEVIO_EQUIPMENT_INTERFACE)
			{
				*pusErreur = DEVIO_BAD_PARAMETERS;
				break;
			}

			*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, sPassport.sId.hObjectHandle, &pUC->sDevioIE, &sId, DEVIO_START_HOT);
		}
		else
		{
			// C'est OK... on crée l'IE
			*pusErreur = DevIoDBCreate(pUC->sDevioIE.sHeader.aucName,
								   DEVIO_EQUIPMENT_INTERFACE, 
								   &pUC->sDevioIE,
								   &sId);
		}

	} while (0); // Point de sortie par break

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

/*
  <IC Mnemonic="IC_SOCKET" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="1" Archive="0" LastValue="0" >
*/
VOID TelyoXMLParseIC(xmlNode *psNode, PUPDATE_CONTEXT pUC, PUSHORT pusErreur)
{
PCHAR pchPropertie = 0;
USHORT usErreur;
ULONG shortData;
_DEVIO_PASSPORT sPassport;
_DEVIO_ID sId;

	memset(&pUC->sDevioIC, 0, sizeof pUC->sDevioIC);

	do {
		char* p = 0;
		BOOL pok;

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioIC.sHeader), NULL, pUC->sDevioIC.sHeader.aucName);

		if(*pusErreur)
			break;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PROGRAM);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		if (strstr(pchPropertie, "DevIOIC") != pchPropertie || (p = strstr(pchPropertie, ".exe")) == 0 || p[4] != '\0')
		{
			xmlFree(pchPropertie);
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioIC.aucDirFile, pchPropertie, sizeof pUC->sDevioIC.aucDirFile);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_ARGUMENTS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioIC.aucArguments, pchPropertie, sizeof pUC->sDevioIC.aucArguments);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_LINKTYPE);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		shortData = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok || shortData > DEVIO_MAX_LNK)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioIC.usType = (USHORT)shortData;

		usErreur = DevIOGetPassport(pUC->sDevioIC.sHeader.aucName, DEVIO_NO_HANDLE, &sPassport);
		if (usErreur == DEVIO_OK)
		{
			if (sPassport.sId.usObjectType != DEVIO_CHANNEL_INTERFACE)
			{
				*pusErreur = DEVIO_BAD_PARAMETERS;
				break;
			}

			*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, sPassport.sId.hObjectHandle, &pUC->sDevioIC, &sId, DEVIO_START_HOT);
		}
		else
		{
			// C'est OK... on crée l'IC
			*pusErreur = DevIoDBCreate(pUC->sDevioIC.sHeader.aucName,
								   DEVIO_CHANNEL_INTERFACE, 
								   &pUC->sDevioIC,
								   &sId);
		}

	} while (0); // Point de sortie par break

	if (!(*pusErreur))
	{
		pUC->sDevioIC.sHeader.hHandle = sId.hObjectHandle;
		pUC->usCurrentIC = sId.ulObjectNumber;
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

/*
	<Channel Mnemonic="CANAL_T1" Description="" Address="t1" Parameters="" Arguments="-NBCNX 1" ChannelParameters="0" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" />
*/
VOID TelyoXMLParseChannel(xmlNode *psNode, PUPDATE_CONTEXT pUC, PUSHORT pusErreur)
{
PCHAR pchPropertie = 0;
USHORT usErreur;
ULONG shortData;
_DEVIO_PASSPORT sPassport;
_DEVIO_ID sId;

	memset(&pUC->sDevioChannel, 0, sizeof pUC->sDevioChannel);

	do {
		char* p = 0;
		BOOL pok;

		if (pUC->usCurrentIC == DEVIO_UNSIGNIFIANT)
		{
			*pusErreur = DEVIO_BAD_CONFIG;
			break;
		}

		pUC->sDevioChannel.usChannelInterfaceNumber = pUC->usCurrentIC;

		*pusErreur = TelyoXMLParseHeader(psNode, &(pUC->sDevioChannel.sHeader), NULL, pUC->sDevioChannel.sHeader.aucName);

		if(*pusErreur)
			break;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_ADDRESS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioChannel.aucAddress, pchPropertie, sizeof pUC->sDevioChannel.aucAddress);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_ARGUMENTS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioChannel.aucArguments, pchPropertie, sizeof pUC->sDevioChannel.aucArguments);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PARAMETERS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioChannel.aucParameters, pchPropertie, sizeof pUC->sDevioChannel.aucParameters);
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_CHANNELPARAMETERS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		usErreur = DevIOGetPassport(pchPropertie, DEVIO_NO_HANDLE, &sPassport);
		if (usErreur != DEVIO_OK || sPassport.sId.usObjectType != DEVIO_CHANNEL_PARAMETERS)
		{
			xmlFree(pchPropertie);
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioChannel.usChannelParametersNumber = sPassport.sId.ulObjectNumber;
		xmlFree(pchPropertie);

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_TRACE);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		p = 0;
		shortData = strtoul(pchPropertie, &p, 10);
		pok = (p != 0 && p[0] == '\0');
		xmlFree(pchPropertie);
		if (!pok || shortData > 1)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioChannel.bScreen = (BOOL)shortData;

		usErreur = DevIOGetPassport(pUC->sDevioChannel.sHeader.aucName, DEVIO_NO_HANDLE, &sPassport);
		if (usErreur == DEVIO_OK)
		{
			if (sPassport.sId.usObjectType != DEVIO_CHANNEL)
			{
				*pusErreur = DEVIO_BAD_PARAMETERS;
				break;
			}

			*pusErreur = DevIoDBUpdate(DEVIO_NO_NAME, sPassport.sId.hObjectHandle, &pUC->sDevioChannel, &sId, DEVIO_START_HOT);
		}
		else
		{
			// C'est OK... on crée le canal
			*pusErreur = DevIoDBCreate(pUC->sDevioChannel.sHeader.aucName,
								   DEVIO_CHANNEL, 
								   &pUC->sDevioChannel,
								   &sId);
		}

	} while (0); // Point de sortie par break

	if (!(*pusErreur))
	{
		pUC->sDevioChannel.sHeader.hHandle = sId.hObjectHandle;
		pUC->usCurrentChannel = sId.ulObjectNumber;
		pUC->usCurrentInput = 0;
	}

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

VOID TelyoXMLFinaliseChannel(PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur)
{
_DEVIO_ID sId;

	if (pUC->usCurrentChannel == DEVIO_UNSIGNIFIANT)
		return;

	*pusErreur = DevIoDBUpdate(pUC->sDevioChannel.sHeader.aucName, DEVIO_NO_HANDLE, &pUC->sDevioChannel, &sId, DEVIO_START_HOT);
	pUC->usCurrentChannel = DEVIO_UNSIGNIFIANT;
	pUC->usCurrentInput = DEVIO_UNSIGNIFIANT;
}

/*
	<In Interface="IE_ONETOO" Parameters="-TCP 10002" />
*/
VOID TelyoXMLParseChannelIn(xmlNode *psNode, PUPDATE_CONTEXT pUC, PUSHORT pusErreur)
{
PCHAR pchPropertie = 0;
USHORT usErreur;
_DEVIO_PASSPORT sPassport;

	do {
		if (pUC->usCurrentChannel == DEVIO_UNSIGNIFIANT || pUC->usCurrentInput > DEVIO_MAX_INCOMING_CALL_DESTINATION)
		{
			*pusErreur = DEVIO_BAD_CONFIG;
			break;
		}

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_IE_INTERFACE);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		usErreur = DevIOGetPassport(pchPropertie, DEVIO_NO_HANDLE, &sPassport);
		xmlFree(pchPropertie);
		if (usErreur != DEVIO_OK || sPassport.sId.usObjectType != DEVIO_EQUIPMENT_INTERFACE)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		pUC->sDevioChannel.ausEquipmentInterfaceNumber[pUC->usCurrentInput] = sPassport.sId.ulObjectNumber;

		pchPropertie = xmlGetProp(psNode, XML_ATTRIBUT_PARAMETERS);
		if (pchPropertie == 0)
		{
			*pusErreur = DEVIO_BAD_PARAMETERS;
			break;
		}

		strncpy(pUC->sDevioChannel.aucEquipmentInterfaceParameters[pUC->usCurrentInput], pchPropertie, DEVIO_LEN_PARAMETERS);
		xmlFree(pchPropertie);

		pUC->usCurrentInput += 1;

	} while (0); // Point de sortie par break

	// mettre à jour le compte rendu de la configuration
	TelyoXMLSetErrorOnNode(psNode,*pusErreur);
}

VOID TelyoXMLParse(PCHAR pcXmlFileName,xmlNode *psNodeStart,
						_PDEVIO_EQUIPMENT psDevioEquipment,
						PUPDATE_CONTEXT pUC,
						PULONG pulCtrlSetup, PUSHORT pusErreur, FILE* fExportCSV, FILE* fExportCSVEq)
{
xmlNode *psNode = NULL;
PCHAR pchPropertie;

	if(*pusErreur)	// la fonction est réentrante => on vérifie si les appels
		return;		// précédants n'ont pas générés d'erreurs...

	for (psNode = psNodeStart; psNode && !*pusErreur; psNode = psNode->next) 
	{
		if (psNode->type != XML_ELEMENT_NODE) 
			continue;

		if ( _stricmp(psNode->name,XML_NODE_DEVIO_DB_UPDATE) == 0 )
		{
			// on démarre un nouvel équipement
			memset(psDevioEquipment,0,sizeof(_DEVIO_EQUIPMENT));

			// quelle est la sympatique interface d'échange qui aura l'honneur de planter
			// lorsqu'elle devra communiquer avec cet équipement ?... vous le saurez
			// en suivant le prochain épisode de la saison 3 de la sage de l'"auto découverte"
			pchPropertie = xmlGetProp(psNode,XML_ATTRIBUT_IE_INTERFACE);

			if (pchPropertie)
			{
			_DEVIO_ID sId;
			PCHAR pchIEName;

				// attention le nom est du type <NomServeur><NomIE> => il faut isoler le nom de l'IE
				pchIEName = &pchPropertie[strlen(DevIOSetGetServerName(NULL))];

				*pusErreur = DevIOGetIdentity(pchIEName,DEVIO_NO_HANDLE,&sId);

				if(!(*pusErreur))
				{
					pUC->usRequestedEquipementInterface =
							psDevioEquipment->ulEquipmentInterfaceNumber = 
									sId.ulObjectNumber ;
				}
				xmlFree(pchPropertie);
			}
			else
			{
				pUC->usRequestedEquipementInterface =
						psDevioEquipment->ulEquipmentInterfaceNumber = 
								DEVIO_UNSIGNIFIANT;
			}
		}
		else if(_stricmp(psNode->name, XML_NODE_DEVICE) == 0 )
		{
			*pulCtrlSetup = DEVIO_START_SETUP ; // on mémorise que l'on rédémarre une config..
			// On a attrapé l'équipement.. on le tient
			TelyoXMLParseDevice( psNode, psDevioEquipment, pUC, pulCtrlSetup, pusErreur, fExportCSVEq );
		}
		else if ( _stricmp(psNode->name,XML_NODE_EQUIPEMENT) == 0 && fExportCSVEq )
		{
			CHAR achDesc[2048];
			PCHAR pchDesc = xmlGetProp(psNode, XML_ATTRIBUT_DESCRIPTION);
			if (pchDesc)
			{
				UTF82Latin( pchDesc, 2048, achDesc );
				fprintf(fExportCSVEq, ";\"%s\"", achDesc);
				xmlFree(pchDesc);
			}
			else
				fprintf(fExportCSVEq, ";");
		}
		else if(_stricmp(psNode->name, XML_NODE_DEVICE_PARAMETERS) == 0)
		{
			TelyoXMLParseDeviceParameters(psNode, psDevioEquipment, pusErreur);
		}
		else if(_stricmp(psNode->name,XML_NODE_CONNECTION) == 0 )
		{
			// définition des canaux et paramètres d'appels sortants
			// lorsqu'il sont definis dans le XML, on ecrase ceux deja presents dans la base.
			if( !( *pulCtrlSetup & DEVIO_CNX_CREATED ))
			{
				USHORT usCmpChannel;
				for( usCmpChannel = 0; usCmpChannel < DEVIO_MAX_CHANNEL_EQ; usCmpChannel++ )
				{
					psDevioEquipment->ausChannelNumber[ usCmpChannel ] = DEVIO_UNSIGNIFIANT;
					psDevioEquipment->ausChannelParametersNumber[ usCmpChannel ] = DEVIO_UNSIGNIFIANT;
					memset( psDevioEquipment->aucCallAddress[ usCmpChannel ], 0, DEVIO_LEN_CALL_ADDRESS + 1 );
				}
				*pulCtrlSetup |= DEVIO_CNX_CREATED;
			}
			TelyoXMLParseConnection(psNode,psDevioEquipment,pulCtrlSetup,pusErreur, fExportCSVEq);
		}
		else if(_stricmp(psNode->name,XML_NODE_BLOCKS) == 0 )
		{
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre un bloc, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un bloc d'I/O dans l'équipement.
			TelyoXMLParseBloc(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur);

			if (psNode->children == 0)
				TelyoXMLFinaliseBloc(pUC,pulCtrlSetup,pusErreur);
		}
		else  if(_stricmp(psNode->name,XML_NODE_NOBLOCKS) == 0 ) 
		{
			// on aborde les entrées / sorties non en bloc
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une IO, c'est qu'il n'y a
												 // plus d'histo en cours		
		}
		else if(psNode->parent && psNode->parent->name && ((_stricmp(psNode->parent->name,XML_NODE_BLOCKS) == 0 ) ||
					(_stricmp(psNode->parent->name,XML_NODE_NOBLOCKS) == 0 ))
					&& (_stricmp(psNode->name,XML_NODE_IO) == 0 ) )
		{
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une IO, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un bloc d'I/O dans l'équipement.
			TelyoXMLParseIO(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur, fExportCSV);
		}
		else if(psNode->parent && psNode->parent->name && ((_stricmp(psNode->parent->name,XML_NODE_BLOCKS) == 0 ) ||
					(_stricmp(psNode->parent->name,XML_NODE_NOBLOCKS) == 0 ))
					&& (_stricmp(psNode->name,XML_NODE_DATETIME) == 0 ) )
		{
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une IO, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un bloc d'I/O dans l'équipement.
			TelyoXMLParseDateTime(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur, fExportCSV);
		}
		else if(psNode->parent && psNode->parent->name 
					&& (_stricmp(psNode->parent->name,XML_NODE_BLOCKS) == 0 || _stricmp(psNode->parent->name,XML_NODE_ALL_FILES) == 0) 
					&& (_stricmp(psNode->name,XML_NODE_FILES) == 0 ))
		{
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une IO, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un bloc d'I/O dans l'équipement.
			TelyoXMLParseFile(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur);
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_HISTORICALS) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_HISTORICAL) == 0 ))
		{
			// finaliser l'éventuel bloc précédent et indiquer plus de bloc en cours
			//TelyoXMLFinaliseBloc(pUC->psDevioBloc,&pUC->sDevioData,pulCtrlSetup,pusErreur);

			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une IO, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un historique dans l'équipement.
			TelyoXMLParseHistorical(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur);
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_HISTORICAL) == 0 ) 
					&& (_stricmp(psNode->name,XML_ATTRIBUT_HISTORIC_LINK) == 0 ))
		{
			// définition d'un lien I/O dans l'historique
			TelyoXMLParseHistoricalLink(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur);
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_VARIABLES) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_LOGICAL) == 0 ))
		{
			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une variable, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'une variable logique.
			TelyoXMLParseLogical(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur, fExportCSV);
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_VARIABLES) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_PHYSICAL) == 0 ))
		{
			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une variable, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'une variable physique.
			TelyoXMLParsePhysical(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur, fExportCSV);
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_VARIABLES) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_COUNTER) == 0 ))
		{
			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une variable, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un compteur.
			*pusErreur = DEVIO_NOT_SUPPORTED;
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_VARIABLES) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_CHRONOMETER) == 0 ))
		{
			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une variable, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'un chronomètre.
			*pusErreur = DEVIO_NOT_SUPPORTED;
		}
		else if(psNode->parent && psNode->parent->name && (_stricmp(psNode->parent->name,XML_NODE_ALL_VARIABLES) == 0 ) 
					&& (_stricmp(psNode->name,XML_NODE_ALARM) == 0 ))
		{
			*pulCtrlSetup &= ~DEVIO_HISTO_CREATED; // puisque l'on démarre une variable, c'est qu'il n'y a
												 // plus d'histo en cours		

			// définition d'une alarme.
			TelyoXMLParseAlarm(psNode,psDevioEquipment,
								pUC,
								pulCtrlSetup,pusErreur, fExportCSV);
		}
		else if (psNode->parent && psNode->parent->name && _stricmp(psNode->name, XML_NODE_IE) == 0)
			TelyoXMLParseIE(psNode, pUC, pusErreur);
		else if (psNode->parent && psNode->parent->name && _stricmp(psNode->name, XML_NODE_IC) == 0)
			TelyoXMLParseIC(psNode, pUC, pusErreur);
		else if (psNode->parent && psNode->parent->name && _stricmp(psNode->name, XML_NODE_CHANNEL) == 0)
			TelyoXMLParseChannel(psNode, pUC, pusErreur);
		else if (psNode->parent && psNode->parent->name && _stricmp(psNode->name, XML_NODE_IN) == 0)
			TelyoXMLParseChannelIn(psNode, pUC, pusErreur);

		if(!(*pusErreur))
		{
			if (psNode->children)
			{
				TelyoXMLParse(pcXmlFileName, psNode->children,
									psDevioEquipment,
									pUC,
									pulCtrlSetup, pusErreur, fExportCSV, fExportCSVEq);
			}
			if (psNode && psNode->name && _stricmp(psNode->name, XML_NODE_IC) == 0)
			{
				pUC->usCurrentIC = DEVIO_UNSIGNIFIANT;
				pUC->usCurrentChannel = DEVIO_UNSIGNIFIANT;
				pUC->usCurrentInput = DEVIO_UNSIGNIFIANT;
			}

			if (psNode && psNode->name && _stricmp(psNode->name, XML_NODE_CHANNEL) == 0)
			{
				USHORT usErreur = 0;
				TelyoXMLFinaliseChannel(pUC, pulCtrlSetup, &usErreur);
				if (*pusErreur == 0 && usErreur != 0)
					*pusErreur = usErreur;
				pUC->usCurrentChannel = DEVIO_UNSIGNIFIANT;
				pUC->usCurrentInput = DEVIO_UNSIGNIFIANT;
			}

			// si on est dans un noeud bloc, et qu'il est fini (pas de suivants)
			// il faut finaliser le bloc
			if (psNode && psNode->name && _stricmp(psNode->name, XML_NODE_BLOCKS) == 0)
			{
				USHORT usErreur = 0;
				TelyoXMLFinaliseBloc(pUC, pulCtrlSetup, &usErreur);
				if (*pusErreur == 0 && usErreur != 0)
					*pusErreur = usErreur;
			}

			if (psNode && psNode->name && _stricmp(psNode->name, XML_NODE_DEVICE) == 0)
			{
				USHORT usErreur = 0;
				TelyoXMLFinaliseDevice(pUC, psDevioEquipment, pulCtrlSetup, &usErreur);
				if (*pusErreur == 0 && usErreur != 0)
					*pusErreur = usErreur;
				DevIOEndRegisterOPC();
			}
		}
	}
	if (*pusErreur)
		TelyoXMLSetErrorOnNode(psNode, *pusErreur);
}

VOID TelyoProcessDiscoveryRequest(PCHAR pcXmlFileName,_PDEVIO_EQUIPMENT	psDevioEquipment,PULONG pulCtrlSetup, PUSHORT pusErreur)
{
xmlDocPtr psXMLDocument;
xmlNode *psXMLRootElement = NULL;
CHAR pszErrorMsg[1024];
UPDATE_CONTEXT updateContext;

	*pusErreur = DEVIO_OK;
	pszErrorMsg[0] = '\0';

	memset(&updateContext, 0, sizeof updateContext);
	updateContext.usModelNumber = DEVIO_UNSIGNIFIANT;

	memset(psDevioEquipment,0,sizeof(*psDevioEquipment));
	psDevioEquipment->sHeader.hHandle = DEVIO_NO_HANDLE;

	psXMLDocument = xmlReadFile( pcXmlFileName, NULL, 1 );

	if(psXMLDocument)
	{
		psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		if(psXMLRootElement)
		{
			// les blocs sont dynamiques : on réalloue un bloc de base	
			updateContext.psDevioBloc = (_PDEVIO_BLOC)DevIOMemAlloc(sizeof(_DEVIO_BLOC));

			if(updateContext.psDevioBloc)
			{
				FILE* fExportCSV = NULL, *fExportCSVEq = NULL;

				// par défaut : un élément.
				updateContext.psDevioBloc->usNumberOfObjects = 1 ;

				if (TelyoSetup.bExportToCSV)
				{
					CHAR achFileCsvResponse[MAX_PATH+1];
					PSZ pszDirRequest;

					strcpy( achFileCsvResponse, pcXmlFileName );
					pszDirRequest = strstr(	achFileCsvResponse,DIR_REQUEST_XML);
					
					if(pszDirRequest)
					{
						*(pszDirRequest) = 0;
						strcat( achFileCsvResponse, DIR_RESPONSE_CSV );
						strcat( achFileCsvResponse, "\\");
						strcat( achFileCsvResponse, &pszDirRequest[strlen(DIR_REQUEST_XML)+1] );
						achFileCsvResponse[ strlen(achFileCsvResponse) - strlen(FILE_REQUEST_XML) ] = '\0';
						strcat( achFileCsvResponse, FILE_REQUEST_CSV);

						fExportCSV = fopen( achFileCsvResponse, "w" );
						if (fExportCSV)
							fprintf(fExportCSV, "%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s\n"
									,XML_ATTRIBUT_MNEMONIC,XML_NODE_DEVICE,XML_ATTRIBUT_DESCRIPTION,XML_ATTRIBUT_EVENT,XML_ATTRIBUT_OPC,XML_ATTRIBUT_ARCHIVE,XML_ATTRIBUT_DDE,XML_ATTRIBUT_SNMP,XML_ATTRIBUT_LAST_VALUE
									,XML_ATTRIBUT_ADDRESS,XML_ATTRIBUT_PARAMETERS,XML_ATTRIBUT_PERIODICITY,XML_ATTRIBUT_IOTYPE
									,XML_ATTRIBUT_TYPE,XML_ATTRIBUT_DEFAULTVALUE,XML_ATTRIBUT_DELTA,XML_ATTRIBUT_INPUTEQUATION,XML_ATTRIBUT_OUTPUTEQUATION,XML_ATTRIBUT_FORMAT,XML_ATTRIBUT_ELEMENTS
									,XML_ATTRIBUT_MINIMUM_PHYS,XML_ATTRIBUT_MAXIMUM_PHYS,XML_ATTRIBUT_UNITES,XML_ATTRIBUT_SUFFIXE_ETAT0,XML_ATTRIBUT_SUFFIXE_ETAT1,XML_ATTRIBUT_ETAT_NORMAL,XML_ATTRIBUT_FLAGS
							);

						achFileCsvResponse[ strlen(achFileCsvResponse) - strlen(FILE_REQUEST_CSV) ] = '\0';
						strcat( achFileCsvResponse, FILE_REQUEST_CSV_EQ);
						fExportCSVEq = fopen( achFileCsvResponse, "w" );
						if (fExportCSVEq)
						{
							INT i;

							fprintf(fExportCSVEq, "%s;%s;%s;%s"
									,XML_ATTRIBUT_MNEMONIC,XML_ATTRIBUT_MODEL,XML_ATTRIBUT_ADDRESS,XML_ATTRIBUT_DESCRIPTION
							);
							for (i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i)
								fprintf(fExportCSVEq, ";%s_%d;%s_%d;%s_%d"
										,XML_ATTRIBUT_DEVICE_CALL,i
										,XML_ATTRIBUT_PARAMETERS,i
										,XML_ATTRIBUT_CHANNEL,i
										);
							fprintf(fExportCSVEq, "\n");
						}
					}
				}

				TelyoXMLParse( pcXmlFileName, psXMLRootElement,
							psDevioEquipment,
							&updateContext, pulCtrlSetup, pusErreur,
							fExportCSV, fExportCSVEq );			

				// création du fichier associé à la réponse XML d'auto configuration
				TelyoSetupResult( pcXmlFileName, psXMLDocument, psXMLRootElement, *pusErreur );

				if (fExportCSV != NULL)
					fclose(fExportCSV);

				if (fExportCSVEq != NULL)
				{
					if (!(*pusErreur))
					{
						USHORT usCmpChannel;
						for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
						{
							if(psDevioEquipment->ausChannelNumber[usCmpChannel] == DEVIO_UNSIGNIFIANT)
								break;
						}
						for(; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
						{
							fprintf(fExportCSVEq, ";;;");
						}
						fprintf(fExportCSVEq, "\n");
					}
					fclose(fExportCSVEq);
				}

				//DevIOApplicationSetEquipementStatut("",psDevioEquipment->sHeader.hHandle,*pusErreur);
				DevIOApplicationSetEquipementStatut("",psDevioEquipment->sHeader.hHandle,DEVIO_DB_UPDATE_STOP);

				DevIOMemFree((char*)updateContext.psDevioBloc);
			}
			else
			{
				// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
				sprintf(pszErrorMsg,"System alloc error for blocs %s",pcXmlFileName);
//				DevIOSetErrorTags(DEVIO_SYSTEM_ERROR,pszErrorMsg);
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
	if (pszErrorMsg[0] != '\0')
		DevIOLogMsg("TelyoProcessDiscoveryRequest", pszErrorMsg);
}

VOID TelyoXMLSetErrorOnNodeFilePlanning(xmlNode *psNode,USHORT usErreur)
{
CHAR achAttributValue[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlAttrPtr	psAttribute;

	// mettre à jour le "ResultatDecouverte" sur le Noeud
	sprintf(achAttributValue,"%u",usErreur);
	psAttribute =  xmlSetProp(psNode, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS,	BAD_CAST  achAttributValue);

	if(!psAttribute)
	{
		// l'attribut n'existe pas => on le crée...
		psAttribute =  xmlNewProp(psNode, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS,	BAD_CAST  achAttributValue);
	}


}


/*
#define DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER					"DevIOFileOrder"

#define DEVIO_XML_TIME_ZONE_NODE_FILE						"File"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME					"Name"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_PATH					"Path"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT				"Equipment"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL					"IOControl"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS					"Status"


  <DevIOFileOrder xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xsd="http://www.w3.org/2001/XMLSchema">
	<File Name="Planning" Path="" Equipment="S50_ELYO" IOControl="3" />
</DevIOFileOrder>

*/
xmlNodePtr TelyoCreateFileRequestReadPlanning(PUCHAR pucDirFileSource,PUCHAR  pchDevIOEquipmentName,xmlDocPtr *ppsXMLResultDocument)
{
CHAR achAttributValueUTF8[DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES+1];
xmlNodePtr psXMLNodeRoot;	// noeud racine
xmlNodePtr psXMLNode; // Noeud XML Sur l'update = root
xmlNodePtr psXMLNodeFile; // Noeud XML Sur l'update = root
xmlAttrPtr	psAttribute;

	// Créer un fichier résultat dans le cas d'un erreur

	psXMLNodeFile = NULL ;

	*ppsXMLResultDocument = xmlNewDoc(BAD_CAST XML_VERSION);

	if(*ppsXMLResultDocument)
	{
		// Création du noeud Root = DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER
	    psXMLNodeRoot= xmlNewNode(NULL, BAD_CAST DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER );

		if(psXMLNodeRoot)
		{
			psXMLNode = xmlDocSetRootElement(*ppsXMLResultDocument, psXMLNodeRoot);

			// création du noeud Device
			psXMLNodeFile = xmlNewChild(psXMLNodeRoot, NULL, BAD_CAST DEVIO_XML_TIME_ZONE_NODE_FILE, NULL);
		
			Latin2UTF8(pchDevIOEquipmentName,DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES,achAttributValueUTF8);

			// Name = "planning"
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST XML_ATTRIBUT_NAME, BAD_CAST "Planning");

			// Path=""
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_PATH, BAD_CAST "");

			// Name = "planning"
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT, BAD_CAST achAttributValueUTF8);

 			// IOControl="3" (=DEVIO_UNLOAD)
			psAttribute =  xmlNewProp(psXMLNodeFile, BAD_CAST DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL, BAD_CAST "3");

		}
		
		// créer le fichier de demande
		xmlSaveFormatFileEnc(pucDirFileSource,*ppsXMLResultDocument, "UTF-8",1);
	}

return(psXMLNodeFile);
}

USHORT TelyoReadPlanning(PCHAR achFileRequestDiscovery, PCHAR achDevIOEquipmentName)
{
CHAR achDevIOFileLongName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_FILE_ATTRIBUTS sFileAttributs;
CHAR achRepFileDiscoveryPlanningRequest[MAX_PATH+1];
CHAR achFileRequestDiscoveryBusy[MAX_PATH+1];
USHORT usErreur= DEVIO_OK;
//_DEVIO_STATUS sDevIOStatus;
BOOL bConnect = FALSE;
xmlNodePtr psXMLNodeFile; // Noeud XML Sur l'update = root
xmlDocPtr psXMLResultDocument ;  // Document XML associé à la réponse par défaut  ou finale
PCHAR pchDot;
INT iRet;
PTELYO_XML_PLANNING_REQUEST psPlanning;
_DEVIO_EQUIPMENT sDevioEquipment;


	memset( &sFileAttributs, 0, sizeof( _DEVIO_FILE_ATTRIBUTS ));
	memset( &sDevioEquipment, 0, sizeof( _DEVIO_EQUIPMENT ));

	strcpy(achFileRequestDiscoveryBusy,achFileRequestDiscovery);

	pchDot = strstr(achFileRequestDiscoveryBusy,FILE_REQUEST_XML);
	
	if(pchDot)
	{
		strcpy(pchDot,FILE_REQUEST_BUSY);
	}

	// création du nom Devio de fichier : les programmes horaires sont appelée "planning" sous DevIO
	sprintf(achDevIOFileLongName,"%s%c%s",achDevIOEquipmentName,DEVIO_LONG_NAME_SEPARATION_CHAR, "Planning");

	sFileAttributs.usIoCtrl = DEVIO_UNLOAD ;

	sprintf(achRepFileDiscoveryPlanningRequest,"%s\\%s\\%s\\%s",TelyoSetup.achRootPathXml,
										DIR_DISCOVERY_XML,DIR_TIMEZONE_XML,achFileRequestDiscoveryBusy);

	// fichier de réponse créé par les protocoles
	sprintf(sFileAttributs.aucDirFileSource,"%s\\%s\\%s\\%s",TelyoSetup.achRootPathXml,
										DIR_DISCOVERY_XML,DIR_TIMEZONE_XML,achFileRequestDiscoveryBusy);


	// créer par défaut en mémoire un fichier résultat..
	psXMLNodeFile = TelyoCreateFileRequestReadPlanning(sFileAttributs.aucDirFileSource,achDevIOEquipmentName,&psXMLResultDocument);

	

	psPlanning = (PTELYO_XML_PLANNING_REQUEST)DevIOMemAlloc(sizeof(TELYO_XML_PLANNING_REQUEST) );
	memset(psPlanning,0,sizeof(TELYO_XML_PLANNING_REQUEST));
	strcpy(psPlanning->achRepFileTimeZoneDll,sFileAttributs.aucDirFileSource);
	strcpy(psPlanning->achEquipmentName,achDevIOEquipmentName);
	strcpy(psPlanning->achDevIOFileLongName,achDevIOFileLongName);
	psPlanning->sFileAttributs = sFileAttributs;
	strcpy(sDevioEquipment.sHeader.aucName,achDevIOEquipmentName);
	psPlanning->bConnect = FALSE;

	usErreur = DevIODBStartEquipmentPlanning(TelyoSetup.sParameters.hDiscoveryDLL,
															psPlanning,
															sDevioEquipment);

	if(usErreur)
		DevIOMemFree((PCHAR)psPlanning);

	if(psXMLNodeFile && psXMLResultDocument)
	{
		// mettre le status à jour pour le fichier dans XML dans le cas d'une erreur en amont à la communication protocole
		// sinon le fichier a été mis à jourpar le protocole
		if(usErreur)
		{
			// Erreur système
			TelyoXMLSetErrorOnNodeFilePlanning(psXMLNodeFile, usErreur);
			xmlSaveFormatFileEnc(sFileAttributs.aucDirFileSource, psXMLResultDocument, "UTF-8", 1);

			pchDot = strstr(achRepFileDiscoveryPlanningRequest,FILE_REQUEST_BUSY);	
			if(pchDot)
			{
				strcpy(pchDot,FILE_REQUEST_XML);
				iRet = TelyoFileRename( sFileAttributs.aucDirFileSource, achRepFileDiscoveryPlanningRequest );
			}

		}

		xmlFreeDoc(psXMLResultDocument);
	}

	return(usErreur);
}


// Thread d'interception des demandes d'auto configuration, reçues sous forme de fichier XML.

DWORD WINAPI SetupThreadProcessRequest(LPVOID unused)
{
USHORT usErreur;
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileDiscoveryDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
_DEVIO_EQUIPMENT	sDevioEquipment;
CHAR achPollingName[DEVIO_LEN_OBJECT_LONG_NAME+1];
ULONG ulCtrlSetup;
HANDLE hSem;
LONG oldCount;

	hSem = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, "Global\\DEVIO_XML_SEM");

	// ce thread vient d'être activé par la fonction DevIODiscoverySetup de cette DLL

	// On vérifie cliquement si une demande issue de TELYO III est placée sous le répertoire
	// dédié aux demandes.

	while(1)
	{
		if (WaitForSingleObject(TelyoSetup.hsemStop,  1000) != WAIT_TIMEOUT)
			break;

		if (hSem != NULL && WaitForSingleObject( hSem, 1000 ) == WAIT_TIMEOUT)
			continue;

		sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\*%s",TelyoSetup.achRootPathXml,
														DIR_SETUP_XML,DIR_REQUEST_XML,
														FILE_REQUEST_XML);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileDiscoveryDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			sprintf(achRepFileDiscoveryDll,"%s\\%s\\%s\\%s",TelyoSetup.achRootPathXml,
										DIR_SETUP_XML,DIR_REQUEST_XML,sJobInfos.cFileName);

			FindClose(hFileFind);

			if( TelyoCheckFindFile( achRepFileDiscoveryDll ))
			{
				// on a trouvé au moins un fichier de demande...
				// on traite la demande
				DevIOLogMsg("SetupThreadProcessRequest","Request Setup %s",sJobInfos.cFileName);

				usErreur = DevIoDBRequest( "DevIODbUpdateXML.dll" );

				if(!usErreur)
				{
					DevIOLogMsg("SetupThreadProcessRequest","Start Setup %s",sJobInfos.cFileName);

					TelyoProcessDiscoveryRequest(achRepFileDiscoveryDll,&sDevioEquipment,&ulCtrlSetup,&usErreur);
					DevIoDBRelease( "DevIODbUpdateXML.dll" ,usErreur);
					DevIOLogMsg("SetupThreadProcessRequest","End Setup %s",sJobInfos.cFileName);

					// ED le 11/1/2008 : ajout de la demande de lecture des programmes horaires
					//optionnel
					if( !TelyoSetup.bNoTimeZone && (ulCtrlSetup & DEVIO_FILE_CREATED) )
					{
						if(!usErreur)
						{
							USHORT usErreurPlanning;
							_DEVIO_PASSPORT sPassportInfo ;
							sprintf( achPollingName, "%s%c%s", sDevioEquipment.sHeader.aucName, DEVIO_LONG_NAME_SEPARATION_CHAR, "_Polling" );
							usErreur = DevIOGetPassport(achPollingName,DEVIO_NO_HANDLE,&sPassportInfo);
							DevIOLogMsg("SetupThreadProcessRequest", "Start TelyoReadPlanning %s %s %d", sDevioEquipment.sHeader.aucName, sJobInfos.cFileName, usErreur == DEVIO_OK ? sPassportInfo.sMem.psData->sPhysicalValue.b : -1);

							DevIODesactivePeriodic(sDevioEquipment.sHeader.aucName, DEVIO_NO_HANDLE, NULL);

							// - Laisser la zone des programmes horaires dans le fichier l'autodécouvrte mais ne rien y écrire (rester conforme au format XSD)
							// - Déclencher lors de l'autoconfiguration (c'est à dire lors de l'acception de l'autodécouvrte par l'utilisateur) une lecture des programmes horaires
							// - Déposer dans le répertoire de d'autodécouverte du serveur OPC (/Discovery/TimeZone) le fichier (même nom que celui utilisé pour les fichiers d'autodécouverte)
							usErreurPlanning = TelyoReadPlanning(sJobInfos.cFileName, sDevioEquipment.sHeader.aucName);	
			
							if(usErreurPlanning)
							{
								if (usErreur == DEVIO_OK && sPassportInfo.sMem.psData->sPhysicalValue.b)
									DevIOActivePeriodic(sDevioEquipment.sHeader.aucName, DEVIO_NO_HANDLE, NULL);

								DevIOLogMsg("SetupThreadProcessRequest", "End TelyoReadPlanning %s %s erreur %d", sDevioEquipment.sHeader.aucName, sJobInfos.cFileName, usErreurPlanning);
							}
							else
								DevIOLogMsg("SetupThreadProcessRequest", "Process TelyoReadPlanning %s %s", sDevioEquipment.sHeader.aucName, sJobInfos.cFileName);

						}
					}
				}

				// on renomme le fichier en ".BUSY"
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
	CloseHandle(TelyoSetup.hsemStop);

	TelyoSetup.bDevIOStopRequest = FALSE ; // on indique que l'on est arrété...

	return 0;
}

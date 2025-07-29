/******************************************************************************/
//
// NOM DU FICHIER: init.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation de DEVIO
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"

#include "DevioRD.h"

#include "indexes.h"


extern USHORT DevIoGetDataServerOPC(POPCINFOVAR psDevioOPCServerData, BOOL bNoEvents);
extern USHORT DevIoGetPollingServerOPC(POPCINFOVAR psDevioOPCServerData, ULONG periodicity);
extern USHORT DevIoGetBoundServerOPC(POPCINFOVAR pInfoVar, BOOL bLowerBound, DOUBLE dValue);

extern USHORT ItpGetValHandle(_DEVIO_OBJECT_HANDLE hDevioHandle, PVALEUR pValeur, PBOOL pbArray);
extern USHORT ItpGetValSymbole(PSZ pszSymbole, PVALEUR pValeur);    
extern USHORT ItpSetValHandle(_DEVIO_OBJECT_HANDLE hDevioHandle, VALEUR Valeur);
extern USHORT ItpSetValSymbole(PSZ pszSymbole, VALEUR Valeur);    
extern VOID	  DevIOItpStateHoro2Ope(ITPELTSTACK Op1,ITPELTSTACK Op2,PITPELTSTACK pOp3);
extern USHORT DevIOGetEtatAlgo( PSZ pszAlgoName, 
							   _DEVIO_OBJECT_HANDLE hDevioHandle, 
							   PVALEUR pValeur );
extern BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ pszValue);

extern USHORT DevioArchivesStop ();

extern CHAR pszRepertoireArchive[MAX_PATH+1]; // répertoire des fichiers archives.

extern USHORT DevIOInitTime(_PDEVIO_TIME psDevioTime);

extern USHORT DevioRedundancyStart (PSZ pszDataBase, _DEVIO_CLIENT_HANDLE hDevIOClient);
extern USHORT DevioRedundancyStop (VOID);
extern VOID DevioRedundancyCheckParameters (VOID);
extern USHORT DevioRedundancyCheckFileVersion (PSZ pszDataBase);

extern DEVIO_API BOOL DevioSearchInRegistryPathDevIO (PSZ pszPath, PSZ pszCle,PSZ pszValue);
extern USHORT DevioGetTaskList (PS_TASK_LIST tlist);
extern VOID DevioProcExtKill (PSZ pszProcExt, USHORT usTaskCount, PS_TASK_LIST psTaskList);

extern DWORD WINAPI DevIOThreadAutoCnx (LPVOID unused);

extern VOID DevIOSendInitIncomingCall( DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumEqInterface );

extern USHORT DevIOAlarmEquation(_PDEVIO_ALARM_DATA psDevioAlarm);

VOID DevIOInitPointerDataBloc( DEVIO_OBJECT_NUMBER usBlocNumber );
VOID DevIOInitOpcFunctions();
USHORT DevIODbAllocHistoLink(ULONG ulNumber, PCHAR pszDataBase);

USHORT DevIODbInitArray(VOID) ;

#define NOM_PRODUIT			"DEVIO" // nom du produit pour clé de protection soft
#define DEVIO_MAX_FILE_LOAD	105000	// nombre de caractères lus dans les fichiers par FREAD

#define DEVIO_LEN_SHR_MEM		11

// Algorithmes
extern _PDEVIO_ALGO		G_psDevioAlgo;
extern USHORT			G_usNbAlgo;

// Historiques
extern HANDLE hHistoQueueEvent;
extern CRITICAL_SECTION hmutHistoQueue;

extern _DEVIO_ALARM_INSTANCE sDevioAlarmInstance;

BOOL	bVersionDemo = FALSE;

//HSYSSEM hDevIOAcces; // handles du semaphore pour la gestion des accès multi-cjients
HSYSSEM hDevIOAccesDB; // handles du semaphore pour la gestion des accès base de données mémoire
HSYSSEM hDevIOAccesDBEvent; // handles du semaphore pour la gestion des accès base de données mémoire

// Nom du serveur. Par défaut met il peut être moddifié par l'appli avant le Start
// cf DevIOSetNameServer();

CHAR pszDevIONameServeur[LENMNEMO+1] = DEVIO_NAME_SERVEUR ;

//Modif CF 25/10/04
CHAR pszDevIOOPCCommonName[LENMNEMO+1] = OPC_COMMON_NAME ;
#define VERSION_SERVEUROPC			"58" // version du serveur vu en OPC

SECURITY_ATTRIBUTES SecurityAttributes;

#pragma data_seg("DevIO")
// Segment de données globales à la DLL donc gloabla à tout les clients
// Attention ces donnéessont donc partagées par plusieurs process !!
_DEVIO_SERVER_INFOS	sDevIOInfoServeur ;
_DEVIO_INITIALISATION sDevIOInitialisation;		// Informtions pour l'initialisation
_DEVIO_CLIENTS_LIST sDevIOClientList; // liste des clients paratgées en mémoire nommée.
#pragma data_seg()

_DEVIO_CLIENT sDevIOClient ;	// définition du client couant.

DWORD DevIOIdThreadDDE ; // Id du thead DDE
/*
// data acquisition objects. Don't change it !!. (see enum DEVIO_Objects DEVIO.H)
enum DEVIO_Objects		       
	{
	DEVIO_CHANNEL_INTERFACE,
	.....
	DEVIO_MAX_OBJECTS        
	};
*/
// data base in memory.
//
// !!!! ATTENTION !!!!!!!!!!!
//
// en accord avec l'enum DEVIO_ pour l'ordre pour permettre un
// indexage IMMEDIAT par les DEFINE de l'enum...Faire évoluer en même tant que l'enum.
// 

_DEVIO_MEMORY sDevIODb[] = {
	{DEVIO_DB_FILE_VERSION_DB,			"VERSIONDB",	DEVIO_SERVER,				sizeof(_DEVIO_VERSION_DB) },
	{DEVIO_DB_FILE_CHANNEL_INTERFACE,	"CHANNELEXE",	DEVIO_CHANNEL_INTERFACE,	sizeof(_DEVIO_CHANNEL_INTERFACE)},
	{DEVIO_DB_FILE_CHANNEL_PARAMETERS,	"CHANNELPARAM",	DEVIO_CHANNEL_PARAMETERS,	sizeof(_DEVIO_CHANNEL_PARAMETERS)},
	{DEVIO_DB_FILE_BOARD,				"BOARD",		DEVIO_BOARD,				sizeof(_DEVIO_BOARD)},
	{DEVIO_DB_FILE_CHANNEL,				"CHANNEL",		DEVIO_CHANNEL,				sizeof(_DEVIO_CHANNEL)},
	{DEVIO_DB_FILE_EQUIPMENT_INTERFACE,	"EQUIPTEXE",	DEVIO_EQUIPMENT_INTERFACE,	sizeof(_DEVIO_EQUIPMENT_INTERFACE)},
	{DEVIO_DB_FILE_EQUIPMENT,			"EQUIPMENT",	DEVIO_EQUIPMENT,			sizeof(_DEVIO_EQUIPMENT)},
	{DEVIO_DB_FILE_BLOCK,				"BLOCK",		DEVIO_BLOC,					sizeof(_DEVIO_BLOC),					TRUE},
	{DEVIO_DB_FILE_DATA_BOOL,			"BOOL",			DEVIO_DATA_BOOL,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_BYTE,			"BYTE",			DEVIO_DATA_BYTE,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_UCHAR,			"UCHAR",		DEVIO_DATA_UCHAR,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_CHAR,			"CHAR",			DEVIO_DATA_CHAR,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_USHORT,			"USHORT",		DEVIO_DATA_USHORT,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_SHORT,			"SHORT",		DEVIO_DATA_SHORT,  			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_UINT,			"UINT",			DEVIO_DATA_UINT,  			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_INT,			"INT",			DEVIO_DATA_INT,  			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_ULONG,			"ULONG",		DEVIO_DATA_ULONG,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_LONG,			"LONG",			DEVIO_DATA_LONG,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_FLOAT,			"FLOAT",		DEVIO_DATA_FLOAT,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_DOUBLE,			"DOUBLE",		DEVIO_DATA_DOUBLE,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_ARRAY,			"ARRAY",		DEVIO_DATA_ARRAY,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_STRUCTURE,		"STRUCTURE",	DEVIO_DATA_STRUCTURE,		sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_STRING,			"STRING",		DEVIO_DATA_STRING,			sizeof(_DEVIO_DATA),					TRUE},
	{DEVIO_DB_FILE_DATA_DAY_TIME,		"DAYTIME",		DEVIO_DATA_DAY_TIME,		sizeof(_DEVIO_DAY_TIME_DATA)},
	{DEVIO_DB_FILE_DATA_HISTORICAL,		"HISTO",		DEVIO_DATA_HISTORICAL,		sizeof(_DEVIO_HISTORICAL_DATA),			TRUE},
	{""}, // historical records, not in DB memory...
	{DEVIO_DB_FILE_DATA_FILE,			"FILE",			DEVIO_DATA_FILE,			sizeof(_DEVIO_FILE_DATA)},
	{DEVIO_DB_FILE_DATA_PHYSICAL,		"PHYSICAL",		DEVIO_DATA_PHYSICAL,		sizeof(_DEVIO_PHYSICAL_DATA)},
	{DEVIO_DB_FILE_DATA_LOGICAL,		"LOGICAL",		DEVIO_DATA_LOGICAL,			sizeof(_DEVIO_LOGICAL_DATA)},
	{DEVIO_DB_FILE_DATA_COUNTER,		"CUONTER",		DEVIO_DATA_COUNTER,			sizeof(_DEVIO_COUNTERS_DATA)},
	{DEVIO_DB_FILE_DATA_CHRONOMETER,	"CHRONO",		DEVIO_DATA_CHRONOMETER,		sizeof(_DEVIO_CHRONOMETERS_DATA)},
	{DEVIO_DB_FILE_TASK,				"TASK",			DEVIO_TASK,					sizeof(_DEVIO_TASK)},
	{DEVIO_DB_FILE_GROUP,				"GROUP",		DEVIO_GROUP,				sizeof(_DEVIO_GROUP)},
	{DEVIO_DB_FILE_SCRIPT,				"SCRIPT",		DEVIO_SCRIPT,				sizeof(_DEVIO_SCRIPT)},
	{DEVIO_DB_FILE_CONTEXT,				"CONTEXT",		DEVIO_GROUP_CONTEXT,		sizeof(_DEVIO_GROUP_CONTEXT)},
	{DEVIO_DB_FILE_DATA_ALARM,			"ALARM",		DEVIO_DATA_ALARM,			sizeof(_DEVIO_ALARM_DATA)},
	{DEVIO_DB_NAME_CLOSE}
};


// dictionnaire des entités
// Correspondances : HANDLE (offset dans le dico) <-> Name <-> TypeObect <-> NumObject
_PDEVIO_RECORD_DICTIONNARY psDevIODico ;
_DEVIO_DICTIONNARY sDevIODico ;
_PDEVIO_OTHER_ID psDevIOOtherId;	// handle pour OPC , DDE, en phase avec HANDLE DICO
_DEVIO_OUTPUTLINK sDevIOOutpLink;	// table des liens de routage E -> S, VL -> S, VP -> S

//ED le 28/10/2007 : les champs sont mis dans la structyure équipement _PDEVIO_EQUIPMENT_CONTROL psDevioEquipmentControl;	// données de contrôle des équipements
																															// internes au serveur.	

// table interne pour les taches de connection
_PDEVIO_EQUIPMENT_CONNECTION_TASK psDevioEquipmentConnectionTask;

// table interne pour l'historisation des cnx/dcnx des equipements
_PDEVIO_CNX_HISTO psCnxHisto;

// 
_PDEVIO_CHANNEL_CNX psDevIoChannelCnx;

// semaphore de protection de cette table (permet aussi de savoir si les traitements sont a faire
HANDLE	G_hMutexConnectionTask = 0;
BOOL	G_bConnectionTask; // pour la gestion des taches de connection

// Handle du process Serveur OPC UA
HANDLE G_hOpcUaServerHandle = NULL;

extern ULONG nbHistoInQueue;

VOID DevIOReInitEquipmentCallConnectTask2(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus, BOOL bLock)
{
	if (bLock && WaitForSingleObject (G_hMutexConnectionTask, INFINITE) == WAIT_FAILED) 
	{
		return;
	}

	psDevioEquipmentConnectionTask[usEquipmentNumber].ulInterval = 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].ulCount = 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].usMaxRetry = 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].usAttempt = 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].bCallConnectTask = FALSE;
	psDevioEquipmentConnectionTask[usEquipmentNumber].bTaskActive = FALSE;

	DevIOLogMsg ("DevIOReInitEquipmentCallConnectTask", "Equipment %s : %s", sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.aucName, DevIOStatus2Text(usStatus) );

	if (bLock)
	{
		ReleaseMutex (G_hMutexConnectionTask);
	}
}

VOID DevIOReInitEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus)
{
	DevIOReInitEquipmentCallConnectTask2(usEquipmentNumber, usStatus, FALSE);
}

// Retourne le Process ID du process appelant
DWORD	DevIOGetCurrentPID ()
{
	static DWORD dwPID = 0;

	if(dwPID==0)
	{
		dwPID = GetCurrentProcessId();
	}

	return dwPID;
}


USHORT DevIOLoadPseudoCode(PSZ pszEquipmentName,
						   PSZ pszVarName, PCHAR *ppcEquationBin, PSZ pszExtension, BOOL bVariable)
{
USHORT usErreur= DEVIO_OK;
FILE *hFile;
CHAR pszRepFile[MAX_PATH];
USHORT   usNoFile;
struct   stat StatFile;

	// ouverture du fichier pseudo code
	if(strlen(pszEquipmentName))
	{
		// ED23112005 Variables équipements : nom fichier = <equipement>!<variable>.<extension>
		sprintf(pszRepFile,"%s\\%s\\%s!%s%s",sDevIOInitialisation.pszDataBase,DEVIO_PATH_PSEUDO,
											pszEquipmentName,pszVarName,pszExtension);
	}
	else
	{
		// ED23112005 Variables non liées aux équipements <variable>.<extension>
		sprintf(pszRepFile,"%s\\%s\\%s%s",sDevIOInitialisation.pszDataBase,DEVIO_PATH_PSEUDO,
											pszVarName,pszExtension);
	}

	hFile = fopen(pszRepFile,"r+t");

	if(hFile)
	{
		PCHAR pchBuffer;

      	usNoFile	= _fileno(hFile);
      	usErreur	= fstat(usNoFile,&StatFile);

		pchBuffer = MemAlloc( StatFile.st_size + 1 );
		if( pchBuffer )
		{
			fgets( pchBuffer, StatFile.st_size + 1, hFile );

			// regarder si l'équation est cohérente, car le suffixe peut être confondu avec la fin du mnémonique)
			//  une mise à l'échelle doit référencer la donnée courante (1|-1|) et un variable n'en a pas
			if ((!bVariable && strstr(pchBuffer, "1|-1|") != 0) || (bVariable && strstr(pchBuffer, "1|-1|") == 0))
			{
				// le fichier contient le pseudo code et peut etre aussi l'equation en ascii
				// fgets s'est arrete  a la fin du pseudo code
				*ppcEquationBin = MemAlloc( strlen( pchBuffer ) + 1 );
				memcpy( *ppcEquationBin, pchBuffer, strlen( pchBuffer ));
			}
			else
				*ppcEquationBin = NULL ;
			MemFree( pchBuffer );
		}

		fclose(hFile);
	}
	else
	{
		//ED28112005 : il peut ne pas y avoir d'équation, pour les E/S
		*ppcEquationBin = NULL ;
	}

return(usErreur);
}



USHORT DevIOInitDefaultInfosServeur(usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;
USHORT usCnt;

	// Création de l'info associée à la surveillance des clients OPC, DDE...
	// 
	// Au démarrage du serveur, pas de surveillance..
	sDevIOInitialisation.lLastClientWatchdogValue =
			sValue.ul = sDevIOInfoServeur.sValue.lClientWatchdog = 
							DEVIO_CLIENT_WATCHDOG_VALUE_NO_WATCHDOG ;

	// datation
	DevIOGetTime(&sTime);

	// On crée les données OPC associées au buffer de commande et réponse en ligne
	// ces commandes sont des chaînes ASCII, des STRING en OPC DA...
	
	sDevIOInfoServeur.sHandle.hOPCClientWatchdog = DEVIO_OPC_CLIENT_WATCHDOG_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_CLIENT_WATCHDOG,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_CLIENT_WATCHDOG,	DEVIO_NO_HANDLE,
										DEVIO_DATA_LONG,	DEVIO_INPUT_OUTPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCClientWatchdog),
										aucGroupOPC,
										aucNameChange);

	// Création des infos associées au reflet des codes et messages systéme et d'erreurs..
	// 
	// Au démarrage du serveur, pas de messages système
	// on pointe sur les infos internes au serveur
	sValue.sBuffer.usLengthMax = DEVIO_LEN_MSG_SYSTEM;
	sValue.sBuffer.usLength = 0;
	sValue.sBuffer.pvData = sDevIOInfoServeur.sValue.achMsgSystem ;
	strcpy( sDevIOInfoServeur.sValue.achMsgSystem,""); 

	// On crée les données OPC associées au buffer de messages système
	sDevIOInfoServeur.sHandle.hOPCMsgSystem = DEVIO_OPC_MSG_SYSTEM_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_MSG_SYSTEM,DEVIO_NO_HANDLE,DEVIO_DATA_ARRAY,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_MSG_SYSTEM,	DEVIO_NO_HANDLE,
										DEVIO_DATA_ARRAY,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCMsgSystem),
										aucGroupOPC,
										aucNameChange);

	// Au démarrage du serveur, pas d'erreur
	// on pointe sur les infos internes au serveur
	sValue.us = DEVIO_OK;

	strcpy( sDevIOInfoServeur.sValue.achMsgSystem,""); 

	// On crée les données OPC associées au buffer de messages système
	sDevIOInfoServeur.sHandle.hOPCError = DEVIO_OPC_ERROR_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_MSG_SYSTEM,DEVIO_NO_HANDLE,DEVIO_DATA_USHORT,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_ERROR,	DEVIO_NO_HANDLE,
										DEVIO_DATA_USHORT,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCError),
										aucGroupOPC,
										aucNameChange);

	// Au démarrage du serveur, pas de messages indiquant une connexion entrante inconnue
	// on pointe sur les infos internes au serveur
	sValue.sBuffer.usLengthMax = DEVIO_LEN_MSG_UNKNOW_CNX;
	sValue.sBuffer.usLength = 0;
	sValue.sBuffer.pvData = sDevIOInfoServeur.sValue.achMsgUnKnownCnx ;
	strcpy( sDevIOInfoServeur.sValue.achMsgUnKnownCnx,""); 

	// On crée les données OPC associées au buffer de messages système
	sDevIOInfoServeur.sHandle.hOPCMsgUnKnownCnx = DEVIO_OPC_UNKNOWN_CNX_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_UNKNOWN_CNX,DEVIO_NO_HANDLE,DEVIO_DATA_ARRAY,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_UNKNOWN_CNX,	DEVIO_NO_HANDLE,
										DEVIO_DATA_ARRAY,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCMsgUnKnownCnx),
										aucGroupOPC,
										aucNameChange);


	// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
	sValue.us = DEVIO_OK;

	// On crée les données OPC associées à la redondance
	sDevIOInfoServeur.sHandle.hOPCRedundancyIoCtrl = DEVIO_OPC_REDUNDANCY_IOCTRL_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_REDUNDANCY_IOCTRL,DEVIO_NO_HANDLE,DEVIO_DATA_USHORT,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_REDUNDANCY_IOCTRL,	DEVIO_NO_HANDLE,
										DEVIO_DATA_USHORT,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCRedundancyIoCtrl),
										aucGroupOPC,
										aucNameChange);

	// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
	sValue.us = DEVIO_OK;

	// On crée les données OPC associées à la redondance
	sDevIOInfoServeur.sHandle.hOPCRedundancyState = DEVIO_OPC_REDUNDANCY_STATE_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_REDUNDANCY_STATE,DEVIO_NO_HANDLE,DEVIO_DATA_USHORT,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_REDUNDANCY_STATE,	DEVIO_NO_HANDLE,
										DEVIO_DATA_USHORT,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCRedundancyState),
										aucGroupOPC,
										aucNameChange);

	// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
	sValue.b = sDevIOInitialisation.bAutoCNXMask;

	// On crée les données OPC associées à la redondance
	sDevIOInfoServeur.sHandle.hOPCAutocnxDisabled = DEVIO_OPC_AUTOCNX_DISABLED_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_AUTOCNX_DISABLED, DEVIO_NO_HANDLE, DEVIO_DATA_BOOL,
								aucGroupOPC, aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_AUTOCNX_DISABLED,	DEVIO_NO_HANDLE,
										DEVIO_DATA_BOOL, DEVIO_INPUT_OUTPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCAutocnxDisabled),
										aucGroupOPC,
										aucNameChange);

	// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
	sValue.l = 0;

	// On crée les données OPC associées à la redondance
	sDevIOInfoServeur.sHandle.hOPCServerWatchdog = DEVIO_OPC_SERVER_WATCHDOG_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_SERVER_WATCHDOG,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_SERVER_WATCHDOG,	DEVIO_NO_HANDLE,
										DEVIO_DATA_LONG,	DEVIO_INPUT_OUTPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCServerWatchdog),
										aucGroupOPC,
										aucNameChange);


	sValue.l = 0;

	// On crée les données OPC
	sDevIOInfoServeur.sHandle.hOPCHistoPending = DEVIO_OPC_HISTO_PENDING_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_HISTO_PENDING,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_HISTO_PENDING,	DEVIO_NO_HANDLE,
										DEVIO_DATA_LONG,	DEVIO_INPUT_OUTPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCHistoPending),
										aucGroupOPC,
										aucNameChange);


	sValue.l = 0;

	// On crée les données OPC
	sDevIOInfoServeur.sHandle.hOPCDataUpdated = DEVIO_OPC_DATA_UPDATED_HANDLE;

	DevIOFindGroupServerOPC(DEVIO_DATA_UPDATED,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_DATA_UPDATED,	DEVIO_NO_HANDLE,
										DEVIO_DATA_LONG,	DEVIO_INPUT_OUTPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCDataUpdated),
										aucGroupOPC,
										aucNameChange);


	// On crée les données OPC associées a la version de la base
	sDevIOInfoServeur.sHandle.hOPCVersionDB = DEVIO_OPC_VERSION_DB;

	// valeur
	sValue.us = sDevIOInitialisation.usDBVersion;

	DevIOFindGroupServerOPC (DEVIO_VERSION_DB, DEVIO_NO_HANDLE, DEVIO_DATA_USHORT,
								aucGroupOPC,aucNameChange);

	usErreur = DevIORegisterServerOPC (DEVIO_VERSION_DB, DEVIO_NO_HANDLE,
										DEVIO_DATA_USHORT, DEVIO_INPUT,
										sValue, DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCVersionDB),
										aucGroupOPC, aucNameChange);

	// ecriture de la variable OPC (vaut DBSTATUS_BIN_LOADED)
	usErreur = DevioDBSetServerVersionOPC (&sDevIOInitialisation.usDBVersion);
	

	// On crée les données OPC associées au chemin de la base
	sDevIOInfoServeur.sHandle.hOPCPathBase = DEVIO_OPC_PATH_BASE;

	// valeur
	//sValue.sBuffer.usLengthMax = MAX_PATH + 1;
	// CT 26032008: pb taille avec panorama (mise à jour periodique)
	sValue.sBuffer.usLengthMax = 250;
	sValue.sBuffer.usLength = (USHORT)(strlen(sDevIOInitialisation.pszDataBase));
	sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	sValue.sBuffer.pvData = sDevIOInitialisation.pszDataBase;

	DevIOFindGroupServerOPC (DEVIO_PATH_BASE, DEVIO_NO_HANDLE, DEVIO_DATA_ARRAY,
								aucGroupOPC, aucNameChange);

	usErreur = DevIORegisterServerOPC (DEVIO_PATH_BASE, DEVIO_NO_HANDLE,
										DEVIO_DATA_ARRAY, DEVIO_INPUT,
										sValue, DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCPathBase),
										aucGroupOPC, aucNameChange);

	// renseignement de sa valeur
	memset (&sPassport, 0, sizeof(sPassport));
	//sPassport.sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCPathBase;
	sPassport.sId.hObjectHandle = DEVIO_OPC_PATH_BASE;
	DevIOGetTime(&sTime);
	usErreur = DevIOSetDataServerOPC (DEVIO_PATH_BASE,
									  &sPassport,
									  DEVIO_DATA_ARRAY,
									  sValue,
									  DEVIO_OK,
									  sTime, HISTO_RECORD_TYPE_MAX, FALSE);

	for (usCnt = 0; usCnt < DEVIO_MAX_OBJECTS - 4; ++usCnt)
	{
		CHAR achVolumeName[MAX_PATH];
		size_t i;

		if (usCnt == DEVIO_SCRIPT)
			continue;

		// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
		sValue.ul = sDevIOInfoServeur.aulVolumes[usCnt];

		// On crée les données OPC associées à la redondance
		sDevIOInfoServeur.sHandle.hOPCVolumes[usCnt] = DEVIO_OPC_VOLUME_SERVER + usCnt;

		if (usCnt == 0)
			sprintf( achVolumeName, DEVIO_VOLUMES_PFX "_%s", "DICTIONNARY" );
		else
			sprintf( achVolumeName, DEVIO_VOLUMES_PFX "_%s", DevIOObjectType2Text(usCnt) );
		for (i = 0; i < strlen(achVolumeName); ++i)
		{
			achVolumeName[i] = toupper(achVolumeName[i]);
			if (achVolumeName[i] == ' ')
				achVolumeName[i] = '_';
		}
		DevIOFindGroupServerOPC(achVolumeName, DEVIO_NO_HANDLE, DEVIO_DATA_ULONG, aucGroupOPC, aucNameChange);

		usErreur = DevIORegisterServerOPC(achVolumeName,	DEVIO_NO_HANDLE,
											DEVIO_DATA_ULONG,	DEVIO_INPUT,
											sValue,	DEVIO_OK,
											sTime, &(sDevIOInfoServeur.sHandle.hOPCVolumes[usCnt]),
											aucGroupOPC,
											aucNameChange);
	}

	// on pointe sur les infos internes au serveur : commande et status de la fonction de redondance
	sValue.ul = sDevIOInfoServeur.aulVolumes[DEVIO_MAX_OBJECTS];

	// On crée les données OPC associées à la redondance
	sDevIOInfoServeur.sHandle.hOPCVolumes[DEVIO_MAX_OBJECTS] = DEVIO_OPC_VOLUME_TOTAL;

	DevIOFindGroupServerOPC(DEVIO_VOLUMES_PFX DEVIO_VOLUMES_TOTAL, DEVIO_NO_HANDLE, DEVIO_DATA_ULONG, aucGroupOPC, aucNameChange);

	usErreur = DevIORegisterServerOPC(DEVIO_VOLUMES_PFX DEVIO_VOLUMES_TOTAL,	DEVIO_NO_HANDLE,
										DEVIO_DATA_ULONG,	DEVIO_INPUT,
										sValue,	DEVIO_OK,
										sTime, &(sDevIOInfoServeur.sHandle.hOPCVolumes[DEVIO_MAX_OBJECTS]),
										aucGroupOPC,
										aucNameChange);


return(usErreur);
}


USHORT DevIOInitDefaultChronometer(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpValue ;
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_CHRONOMETERS_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue ;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1] ; // >= 5.9 : les variables peuvent être dans des équipements
UCHAR  aucNomTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+3]; // 1 + Longueur prefixe totalisateur
													// sur deux caractères (CR, SC, MN, HR..			
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
USHORT usReal = 0;

	// pour chaque entité dans le type VARIABLE CHRONOMETRE
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ; usCmp++)
	{
		psData = &(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmp]);

		if( _stricmp( psData->sHeader.aucName, "" ))
			usReal++;

		// ED28112005 : évolution des models équipements qui peuvent intégrer des variables
		if(psData->ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
		{
			// la variable est interne à un équipement => on recherche le nom de l'équipement
			strcpy(achEquipmentName,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->ulEquipmentNumber].sHeader.aucName);
		}
		else
		{
			// pas d'équipement attaché => variable globale au projet DevI/O
			strcpy(achEquipmentName,"");
		}
		
		// Deux équations pour les chronos
		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,&(psData->pcEquationStartBin),"_1.psd", TRUE);
		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,&(psData->pcEquationStopBin),"_2.psd", TRUE);

		// les totalisateurs sont vus comme d'autres variables.
		psData->sValue.sBuffer.pvData = psData->adValue;
		psData->sValue.sBuffer.usObjectType = DEVIO_DATA_DOUBLE;
		psData->sValue.sBuffer.usLengthMax = DEVIO_MAX_HOURS * sizeof(DOUBLE) ;
		psData->sValue.sBuffer.usLength= DEVIO_MAX_HOURS * sizeof(DOUBLE) ;;

		if((usTypeInitialisation == DEVIO_START_COLD) ||
		  ((psData->sHeader.ulClients & DEVIO_COLD_START) && 
								(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
		{
			// On démarre avec la valeur à zéro
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
				psData->adValue[usCmpValue] = 0.0;
			// le chronomètre est arrété
			psData->bRun = FALSE ;
			psData->bEquationStartResult = FALSE ;
			psData->bEquationStopResult  = FALSE ;
		}
		else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
		  ((psData->sHeader.ulClients & DEVIO_DEFAULT_START) && 
					(usTypeInitialisation == DEVIO_START_CONFIGURATION)))

		{
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
			{
				psData->adValue[usCmpValue] = psData->adDefaultValue[usCmpValue];  	
			}
		}

		// Valeur de référerence
		memcpy(psData->adReference, psData->adValue, sizeof(psData->adValue));

		// Ajout CF 05/03/07 pour initialisation de la date
		DevIOInitTime(&psData->sHeader.sTime);

		if(!sDevIOInitialisation.bDDEInhibe && (psData->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// Huit variables sont générées : une par totalisateur : appelées :
			// 	aucName_CT, auchName_SC auchName_MN auchName_HR auchName_DY 
			//  auchName_WE, auchName_MO, auchName_YR, auchName_IF
			// chaque variable a une valeur initiale
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
			{
				sprintf(aucNomTotalisateur,"%s_%s",psData->sHeader.aucName,
							DevIOHour2Text(usCmpValue) );

				sValue.d = psData->adValue[usCmpValue];

				DevIORegisterServerDDE(aucNomTotalisateur,
						DEVIO_DATA_CHRONOMETER,
						DEVIO_INPUT,
						sValue,psData->sHeader.usStatus,
						psData->sHeader.sTime);
			}

		}

		if(!sDevIOInitialisation.bOPCInhibe && (psData->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			// Huit variables sont générées : une par totalisateur : appelées :
			// 	aucName_CT, auchName_SC auchName_MN auchName_HR auchName_DY 
			//  auchName_WE, auchName_MO, auchName_YR, auchName_IF
			// chaque variable a une valeur initiale
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
			{
				sprintf(aucNomTotalisateur,"%s_%s",
					psData->sHeader.aucName,DevIOHour2Text(usCmpValue) );
				sValue.d = psData->adValue[usCmpValue];

				DevIOFindGroupServerOPC(aucNomTotalisateur,psData->sHeader.hHandle,DEVIO_DATA_CHRONOMETER,aucGroupOPC,aucNameChange);

			
				DevIORegisterServerOPC(aucNomTotalisateur,
									   psData->sHeader.hHandle,
										DEVIO_DATA_CHRONOMETER,
										DEVIO_INPUT_OUTPUT,
										sValue,
										psData->sHeader.usStatus,
										psData->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
				
			}
		}
		

		psData->sHeader.pExtension = NULL ;
		psData->sHeader.psFctCallBack = NULL ;
		psData->sHeader.psOutputLink = NULL ;
	}

	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_CHRONOMETER] = usReal;
	DevIOLogMsg( "DevIOInitDefaultChronometer", "Nb = %u (real = %u)", sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber, usReal );

return(usErreur);
}

USHORT DevIOInitDefaultCounter(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpValue ;
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_COUNTERS_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue ;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1] ; // >= 5.9 : les variables peuvent être dans des équipements
UCHAR  aucNomTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+3]; // 1 + Longueur prefixe totalisateur
													// sur deux caractères (CR, SC, MN, HR..			
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
USHORT usReal = 0;

	// pour chaque entité dans le type VARIABLE COMPTEUR
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ; usCmp++)
	{
		psData = &(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmp]);

		if( _stricmp( psData->sHeader.aucName, "" ))
			usReal++;

		// ED28112005 : évolution des models équipements qui peuvent intégrer des variables
		if(psData->ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
		{
			// la variable est interne à un équipement => on recherche le nom de l'équipement
			strcpy(achEquipmentName,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->ulEquipmentNumber].sHeader.aucName);
		}
		else
		{
			// pas d'équipement attaché => variable globale au projet DevI/O
			strcpy(achEquipmentName,"");
		}

		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,&(psData->pcEquationBin),".psd", TRUE);

		// les totalisateurs sont vus comme d'autres variables.
		psData->sValue.sBuffer.pvData = psData->adValue;
		psData->sValue.sBuffer.usObjectType = DEVIO_DATA_DOUBLE;
		psData->sValue.sBuffer.usLengthMax = DEVIO_MAX_HOURS * sizeof(DOUBLE) ;
		psData->sValue.sBuffer.usLength= DEVIO_MAX_HOURS * sizeof(DOUBLE) ;;

		if((usTypeInitialisation == DEVIO_START_COLD) ||
		  ((psData->sHeader.ulClients & DEVIO_COLD_START) && 
								(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
		{
			// On démarre avec la valeur à zéro
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
				psData->adValue[usCmpValue] = 0.0;

		}
		else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
		  ((psData->sHeader.ulClients& DEVIO_DEFAULT_START) && 
					(usTypeInitialisation == DEVIO_START_CONFIGURATION)))

		{
			// on démarre avec les valeurs configurées par défaut.
			for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
				psData->adValue[usCmpValue] = 	psData->adDefaultValue[usCmpValue] ;	
		}

		// Valeur de référerence
		memcpy(psData->adReference, psData->adValue, sizeof(psData->adValue));

		// Ajout CF 05/03/07 pour initialisation de la date
		DevIOInitTime(&psData->sHeader.sTime);

		if(!sDevIOInitialisation.bDDEInhibe && (psData->sHeader.ulClients & DEVIO_DDE))
			{
				// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
				// Huit variables sont générées : une par totalisateur : appelées :
				// 	aucName_CT, auchName_SC auchName_MN auchName_HR auchName_DY 
				//  auchName_WE, auchName_MO, auchName_YR, auchName_IF
				// chaque variable a une valeur initiale
				for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
				{
					sprintf(aucNomTotalisateur,"%s_%s",
						psData->sHeader.aucName,DevIOHour2Text(usCmpValue) );
					sValue.d = psData->adValue[usCmpValue];

					DevIORegisterServerDDE(aucNomTotalisateur,
									DEVIO_DATA_COUNTER,
									DEVIO_INPUT,
									sValue,psData->sHeader.usStatus,
									psData->sHeader.sTime);
				}
			}


		if(!sDevIOInitialisation.bOPCInhibe && (psData->sHeader.ulClients & DEVIO_OPC))
			{
				// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
				// la variable a une valeur initiale
				// Huit variables sont générées : une par totalisateur : appelées :
				// 	aucName_CT, auchName_SC auchName_MN auchName_HR auchName_DY 
				//  auchName_WE, auchName_MO, auchName_YR, auchName_IF
				// chaque variable a une valeur initiale
				for(usCmpValue = 0 ; usCmpValue < DEVIO_MAX_HOURS ; usCmpValue++)
				{
					sprintf(aucNomTotalisateur,"%s_%s",
						psData->sHeader.aucName,DevIOHour2Text(usCmpValue) );
					sValue.d = psData->adValue[usCmpValue];


					DevIOFindGroupServerOPC(aucNomTotalisateur,psData->sHeader.hHandle,DEVIO_DATA_COUNTER,aucGroupOPC,aucNameChange);

					
					DevIORegisterServerOPC(aucNomTotalisateur,
											psData->sHeader.hHandle,
											DEVIO_DATA_COUNTER,
											DEVIO_INPUT_OUTPUT,
											sValue,
											psData->sHeader.usStatus,
											psData->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
					
				}
			}


		psData->sHeader.pExtension = NULL ;
		psData->sHeader.psFctCallBack = NULL ;
		psData->sHeader.psOutputLink = NULL ;
	}

	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_COUNTER] = usReal;
	DevIOLogMsg( "DevIOInitDefaultCounter", "Nb = %u (real = %u)", sDevIODb[DEVIO_DATA_COUNTER].ulNumber, usReal );

return(usErreur);
}


USHORT DevIOInitDefaultLogicalUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_LOGICAL_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME + 1] ; // >= 5.9 : les variables peuvent être dans des équipements
UCHAR aucGroupOPC[MAX_PATH + 1];
UCHAR aucNameChange[MAX_PATH + 1];

	psData = &(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usCmp]);

	if( _stricmp( psData->sHeader.aucName, "" ))
		(*pusReal)++;

	// ED28112005 : évolution des models équipements qui peuvent intégrer des variables
	if( psData->ulEquipmentNumber != DEVIO_UNSIGNIFIANT )
		// la variable est interne à un équipement => on recherche le nom de l'équipement
		strcpy( achEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->ulEquipmentNumber].sHeader.aucName );
	else
		// pas d'équipement attaché => variable globale au projet DevI/O
		strcpy( achEquipmentName,"" );

	DevIOLoadPseudoCode( achEquipmentName, psData->sHeader.aucName, &(psData->pcEquationBin), ".psd", TRUE );

	if(( usTypeInitialisation == DEVIO_START_COLD ) ||
	(( psData->sHeader.ulClients & DEVIO_COLD_START ) && ( usTypeInitialisation == DEVIO_START_CONFIGURATION )))
		// On démarre avec la valeur à zéro
		psData->bValue = FALSE;

	else if(( usTypeInitialisation == DEVIO_START_DEFAULT ) ||
	(( psData->sHeader.ulClients & DEVIO_DEFAULT_START ) && ( usTypeInitialisation == DEVIO_START_CONFIGURATION )))
		// on démarre avec les valeurs configurées par défaut.
		psData->bValue = psData->bDefaultValue;	

	// Valeur de référerence
	psData->bReference = psData->bValue;

	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime(&psData->sHeader.sTime);

	if( !sDevIOInitialisation.bDDEInhibe && ( psData->sHeader.ulClients & DEVIO_DDE ))
	{
		sValue.b = psData->bValue;
		// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
		// la variable a une valeur initiale
		DevIORegisterServerDDE( psData->sHeader.aucName,
								DEVIO_DATA_LOGICAL,
								DEVIO_INPUT_OUTPUT,
								sValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime );
	}

	if( !sDevIOInitialisation.bOPCInhibe && ( psData->sHeader.ulClients & DEVIO_OPC ))
	{
		sValue.b = psData->bValue ;
		// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
		// la variable a une valeur initiale
		DevIOFindGroupServerOPC( psData->sHeader.aucName, psData->sHeader.hHandle, DEVIO_DATA_LOGICAL, aucGroupOPC, aucNameChange );
		
		DevIORegisterServerOPC( psData->sHeader.aucName,
								psData->sHeader.hHandle,
								DEVIO_DATA_LOGICAL,
								DEVIO_INPUT_OUTPUT,
								sValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime,
								NULL,
								aucGroupOPC,
								aucNameChange );
	}

	psData->sHeader.pExtension = NULL;
	psData->sHeader.psFctCallBack = NULL;
	psData->sHeader.psOutputLink = NULL;

	return usErreur;
}


USHORT DevIOInitDefaultLogical( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
DEVIO_OBJECT_NUMBER usReal = 0;

	// pour chaque entité dans le type VARIABLE LOGIQUE
	for( usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_LOGICAL].ulNumber; usCmp++ )
	{
		DevIOInitDefaultLogicalUnit(usTypeInitialisation, usCmp, &usReal, TRUE);
	}

	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_LOGICAL] = usReal;
	DevIOLogMsg( "DevIOInitDefaultLogical", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_DATA_LOGICAL].ulNumber, usReal );

return( usErreur );
}


USHORT DevIOInitDefaultAlarmUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_LOGICAL_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME + 1]; // >= 5.9 : les variables peuvent être dans des équipements
UCHAR aucGroupOPC[MAX_PATH+1];
UCHAR aucNameChange[MAX_PATH+1];
ULONG ulIndex;

	psData = &(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].sLogical);

	if( _stricmp( psData->sHeader.aucName, "" ))
		(*pusReal)++;

	// ED28112005 : évolution des models équipements qui peuvent intégrer des variables
	if( psData->ulEquipmentNumber != DEVIO_UNSIGNIFIANT )
		// la variable est interne à un équipement => on recherche le nom de l'équipement
		strcpy( achEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->ulEquipmentNumber].sHeader.aucName );
	else
		// pas d'équipement attaché => variable globale au projet DevI/O
		strcpy( achEquipmentName, "" );

//	DevIOLoadPseudoCode( achEquipmentName, psData->sHeader.aucName, &(psData->pcEquationBin), ".psd", TRUE );
	psData->pcEquationBin = MemAlloc(1024);
	if (psData->pcEquationBin == 0)
		return DEVIO_SYSTEM_ERROR;
	DevIOAlarmEquation( &sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp] );
	psData->pcEquationBin = MemRealloc(psData->pcEquationBin, strlen(psData->pcEquationBin) + 1);

	// on supprime les instances multiples dont l'alarme a été compilee
	if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].bResetInstances )
	{
		for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
		{
			if( sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm == usCmp )
				memset( &sDevioAlarmInstance.psInstance[ulIndex], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
		}
		sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].bResetInstances = FALSE;
	}

	if(( usTypeInitialisation == DEVIO_START_COLD ) ||
	(( psData->sHeader.ulClients & DEVIO_COLD_START ) && ( usTypeInitialisation == DEVIO_START_CONFIGURATION )))
		// On démarre avec la valeur à zéro
		psData->bValue = FALSE;

	else if(( usTypeInitialisation == DEVIO_START_DEFAULT ) ||
	(( psData->sHeader.ulClients & DEVIO_DEFAULT_START ) && ( usTypeInitialisation == DEVIO_START_CONFIGURATION )))
		// on démarre avec les valeurs configurées par défaut.
		psData->bValue = psData->bDefaultValue;	

	// Valeur de référerence
	psData->bReference = psData->bValue;

	if (psData->sHeader.sTime.ulTimeT == 0 )
	{
		psData->bValue = FALSE;
		psData->sHeader.usStatus = DEVIO_NO_DATA;
	}

	if( !sDevIOInitialisation.bDDEInhibe && ( psData->sHeader.ulClients & DEVIO_DDE ))
	{
		sValue.b = psData->bValue;
		// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
		// la variable a une valeur initiale
		DevIORegisterServerDDE( psData->sHeader.aucName,
								DEVIO_DATA_ALARM,
								DEVIO_INPUT_OUTPUT,
								sValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime );
	}

	if( !sDevIOInitialisation.bOPCInhibe && ( psData->sHeader.ulClients & DEVIO_OPC ))
	{
		sValue.b = psData->bValue;
		// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
		// la variable a une valeur initiale
		DevIOFindGroupServerOPC( psData->sHeader.aucName, psData->sHeader.hHandle, DEVIO_DATA_ALARM, aucGroupOPC, aucNameChange );
		
		DevIORegisterServerOPC( psData->sHeader.aucName,
								psData->sHeader.hHandle,
								DEVIO_DATA_ALARM,
								DEVIO_INPUT_OUTPUT,
								sValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime,
								NULL,
								aucGroupOPC,
								aucNameChange );	
	}

	psData->sHeader.pExtension = NULL;
	psData->sHeader.psFctCallBack = NULL;
	psData->sHeader.psOutputLink = NULL;


return( usErreur );
}

USHORT DevIOInitDefaultAlarm( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_ALARM].ulNumber ; usCmp++)
	{
		usErreur = DevIOInitDefaultAlarmUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_ALARM] = usReal;
	DevIOLogMsg( "DevIOInitDefaultAlarm", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_DATA_ALARM].ulNumber, usReal );

return(usErreur);
}


USHORT DevIOInitDefaultPhysicalUnit(USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad)
{
USHORT usErreur = DEVIO_OK ;
_PDEVIO_PHYSICAL_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue ;
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1] ; // >= 5.9 : les variables peuvent être dans des équipements
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
USHORT usReal = 0;

	psData = &(sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usCmp]);

	if( _stricmp( psData->sHeader.aucName, "" ))
		usReal++;

	// ED28112005 : évolution des models équipements qui peuvent intégrer des variables
	if(psData->ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
	{
		// la variable est interne à un équipement => on recherche le nom de l'équipement
		strcpy(achEquipmentName,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->ulEquipmentNumber].sHeader.aucName);
	}
	else
	{
		// pas d'équipement attaché => variable globale au projet DevI/O
		strcpy(achEquipmentName,"");
	}

	DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,&(psData->pcEquationBin),".psd", TRUE);

	if((usTypeInitialisation == DEVIO_START_COLD) ||
	  ((psData->sHeader.ulClients & DEVIO_COLD_START) && 
							(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
	{
		// On démarre avec la valeur à zéro
		psData->dValue = 0.0;

	}
	else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
	  ((psData->sHeader.ulClients & DEVIO_DEFAULT_START) && 
				(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
	{
		// on démarre avec les valeurs configurées par défaut.
		psData->dValue = psData->dDefaultValue ;	
	}
	
	// Valeur de référerence
	psData->dReference = psData->dValue;

	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime(&psData->sHeader.sTime);

	if(!sDevIOInitialisation.bDDEInhibe && (psData->sHeader.ulClients & DEVIO_DDE))
	{
		sValue.d = psData->dValue ;
		// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
		// la variable a une valeur initiale
		DevIORegisterServerDDE(psData->sHeader.aucName,
								DEVIO_DATA_PHYSICAL,
								DEVIO_INPUT_OUTPUT,
								sValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime);
	}

	if(!sDevIOInitialisation.bOPCInhibe && (psData->sHeader.ulClients & DEVIO_OPC))
	{
		sValue.d = psData->dValue ;
		// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
		// la variable a une valeur initiale
		DevIOFindGroupServerOPC(psData->sHeader.aucName,psData->sHeader.hHandle,DEVIO_DATA_PHYSICAL,aucGroupOPC,aucNameChange);
		
		DevIORegisterServerOPC(psData->sHeader.aucName,
									psData->sHeader.hHandle,
									DEVIO_DATA_PHYSICAL,
									DEVIO_INPUT_OUTPUT,
									sValue,
									psData->sHeader.usStatus,
									psData->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
	
	}

	psData->sHeader.pExtension = NULL ;
	psData->sHeader.psFctCallBack = NULL ;
	psData->sHeader.psOutputLink = NULL ;

return(usErreur);
}


USHORT DevIOInitDefaultPhysical(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;

	// pour chaque entité dans le type VARIABLE PHYSIQUE
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_PHYSICAL].ulNumber ; usCmp++)
	{
		DevIOInitDefaultPhysicalUnit(usTypeInitialisation, usCmp, &usReal, TRUE);
	}

	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_PHYSICAL] = usReal;
	DevIOLogMsg( "DevIOInitDefaultPhysical", "Nb = %u (real = %u)", sDevIODb[DEVIO_DATA_PHYSICAL].ulNumber, usReal );
	
return(usErreur);
}

VOID DevIOSetElementInBlock(DEVIO_OBJECT_NUMBER ulBlocNumber, USHORT usObjectType, DEVIO_OBJECT_NUMBER ulObjectNumber, PVOID pMem)
{
	if (ulBlocNumber != DEVIO_UNSIGNIFIANT)
	{
		_PDEVIO_BLOC psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[ulBlocNumber];

		if (psBloc->usNumberOfObjects == 0)
		{
			// erreur base : pas d'emplacement prévu => on corrige
			DevIOLogMsg("DevIOSetElementInBlock", "Error number of objects %u for bloc %u : creating element", psBloc->usNumberOfObjects, ulBlocNumber);
			psBloc->psIdElt = MemAlloc(sizeof(_DEVIO_ELT_BLOC));
			psBloc->psIdElt[psBloc->usNumberOfObjects].usObjectType = DEVIO_UNSIGNIFIANT_S;
			psBloc->usNumberOfObjects++;
		}

		for (DEVIO_OBJECT_NUMBER i = 0; i < psBloc->usNumberOfObjects; i++)
		{
			if (psBloc->psIdElt[i].usObjectType == DEVIO_UNSIGNIFIANT_S)
			{
				psBloc->psIdElt[i].usObjectType = usObjectType;
				psBloc->psIdElt[i].ulObjectNumber = ulObjectNumber;
				psBloc->psIdElt[i].sMem.pVoid = pMem;
				break;
			}

			if (i == psBloc->usNumberOfObjects - 1)
			{
				// erreur base : plus d'emplacement libre => on corrige
				DevIOLogMsg("DevIOSetElementInBlock", "Error number of objects %u for bloc %u : adding 1 more element", psBloc->usNumberOfObjects, ulBlocNumber);
				psBloc->psIdElt = MemRealloc(psBloc->psIdElt, (psBloc->usNumberOfObjects + 1) * sizeof(_DEVIO_ELT_BLOC));
				psBloc->psIdElt[psBloc->usNumberOfObjects].usObjectType = DEVIO_UNSIGNIFIANT_S;
				psBloc->usNumberOfObjects++;
			}
		}
	}
}

USHORT DevIOInitDefaultFileUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_ID	sDevIOId;
_PDEVIO_FILE_DATA psFile; // pointeur sur les structures mémoires d'E/S
_DEVIO_VALUE sValue ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	psFile = &(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCmp]);

	if( _stricmp( psFile->sHeader.aucName, "" ))
		(*pusReal)++;

	if( psFile->sHeader.aucName[0] != 0 )
	{
		if((psFile->sHeader.ulClients & DEVIO_PERIODIC_READ) &&
			(!sDevIOInitialisation.bPeriodicInhibe))
		{
			// la variable doit être placée en cycle Read dès démarrage
			DevIOReadPeriodic2("",psFile->sHeader.hHandle,
					DEVIO_START,psFile->sHeaderIO.ulPeriodicity,
					&sDevIOId);
		}

		// indiquer le premier acces pour l'interface equipement		
		psFile->sHeader.ulClients |= DEVIO_FIRST_ACCESS;

		psFile->sHeader.pExtension = NULL ;
		psFile->sHeader.psFctCallBack = NULL ;
		psFile->sHeader.psOutputLink = NULL ;

		// initialisation de la date et du status
		DevIOInitTime(&psFile->sHeader.sTime);
		sValue.us = psFile->sHeader.usStatus;

		if(!sDevIOInitialisation.bDDEInhibe && (psFile->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale
			DevIORegisterServerDDE (psFile->sHeader.aucName,
									DEVIO_DATA_FILE,
									psFile->sHeaderIO.usIOType,
									sValue,
									psFile->sHeader.usStatus,
									psFile->sHeader.sTime);
		}

		if(!sDevIOInitialisation.bOPCInhibe && (psFile->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC (psFile->sHeader.aucName, psFile->sHeader.hHandle, DEVIO_DATA_FILE, aucGroupOPC, aucNameChange);

			DevIORegisterServerOPC (psFile->sHeader.aucName,
									psFile->sHeader.hHandle,
									DEVIO_DATA_FILE,
									psFile->sHeaderIO.usIOType,
									sValue,
									psFile->sHeader.usStatus,
									psFile->sHeader.sTime,
									NULL,
									aucGroupOPC,
									aucNameChange);
		}

		if (_stricmp(psFile->sHeader.aucName, ""))
			if (bLoad)
				DevIOSetElementInBlock(psFile->sHeaderIO.ulBlocNumber, DEVIO_DATA_FILE, usCmp, psFile);
	}

	DevIOIndexData(DEVIO_DATA_FILE, usCmp, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psFile);

return(usErreur);
}

USHORT DevIOInitDefaultFile (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;

	// pour chaque entité dans le type
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_FILE].ulNumber ; usCmp++)
	{
		usErreur = DevIOInitDefaultFileUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_FILE] = usReal;
	DevIOLogMsg( "DevIOInitDefaultFile", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_DATA_FILE].ulNumber, usReal );

return(usErreur);
}


USHORT DevIOInitDefaultHistoricalUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK ;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
_DEVIO_ID	sDevIOId;
_DEVIO_VALUE sValue ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp]);

	if( _stricmp( psHisto->sHeader.aucName, "" ))
		(*pusReal)++;

	if( psHisto->sHeader.aucName[0] != 0 )
	{
		if((psHisto->sHeader.ulClients & DEVIO_PERIODIC_READ) &&
			(!sDevIOInitialisation.bPeriodicInhibe))
		{
			// la variable doit être placée en cycle Read dès démarrage
			DevIOReadPeriodic2("",psHisto->sHeader.hHandle,
					DEVIO_START,psHisto->sHeaderIO.ulPeriodicity,
					&sDevIOId);
		}

		// initialisation de la date et du status
		DevIOInitTime(&psHisto->sHeader.sTime);
		sValue.us = psHisto->sHeader.usStatus;

		if(!sDevIOInitialisation.bDDEInhibe && (psHisto->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale
			DevIORegisterServerDDE (psHisto->sHeader.aucName,
									DEVIO_DATA_HISTORICAL,
									DEVIO_INPUT,
									sValue,
									psHisto->sHeader.usStatus,
									psHisto->sHeader.sTime);
		}

		if(!sDevIOInitialisation.bOPCInhibe && (psHisto->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC (psHisto->sHeader.aucName, psHisto->sHeader.hHandle, DEVIO_DATA_HISTORICAL, aucGroupOPC, aucNameChange);

			DevIORegisterServerOPC (psHisto->sHeader.aucName,
									psHisto->sHeader.hHandle,
									DEVIO_DATA_HISTORICAL,
									DEVIO_INPUT,
									sValue,
									psHisto->sHeader.usStatus,
									psHisto->sHeader.sTime,
									NULL,
									aucGroupOPC,
									aucNameChange);
		}
	}

	DevIOIndexHistorical(usCmp, psHisto);

return(usErreur);
}

USHORT DevIOInitDefaultHistorical (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;


	// pour chaque entité dans le type
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber ; usCmp++)
	{
		usErreur = DevIOInitDefaultHistoricalUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_HISTORICAL] = usReal;
	DevIOLogMsg( "DevIOInitDefaultHistorical", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber, usReal );

return(usErreur);
}

USHORT DevIOInitDefaultDayTimeUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_ID	sDevIOId;
_PDEVIO_DAY_TIME_DATA psDayTime; // pointeur sur les structures mémoires d'E/S
struct tm*  pstTime;
time_t ulHoro;
_DEVIO_VALUE sValue; // pour contenir le time T et les Ms
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

    // Lire la date et l'heure.
	time(&ulHoro);
    pstTime = localtime(&ulHoro);

	psDayTime = &(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCmp]);

	if( _stricmp( psDayTime->sHeader.aucName, "" ))
		(*pusReal)++;

	if( psDayTime->sHeader.aucName[0] != 0 )
	{
		if((usTypeInitialisation == DEVIO_START_COLD) ||
		  ((psDayTime->sHeader.ulClients & DEVIO_COLD_START) && 
								(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
		{
			// On démarre avec la valeur à zéro soit le 1/1/1980
			DevIOGetTime(&psDayTime->sDayTime.sTime);  // 1/1/1980

			// mettre la date
			psDayTime->sDayTime.usDay			= pstTime->tm_mday ;
			psDayTime->sDayTime.usMonth			= pstTime->tm_mon + 1;
			psDayTime->sDayTime.usYear			= pstTime->tm_year + 1900;
			psDayTime->sDayTime.usHour			= pstTime->tm_hour ;
			psDayTime->sDayTime.usMinute		= pstTime->tm_min ;
			psDayTime->sDayTime.usSecond		= pstTime->tm_sec ;
			psDayTime->sDayTime.usNumDayInWeek = pstTime->tm_wday ;
			psDayTime->sDayTime.usNumWeekInYear= 1 ;

		}
		else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
		  ((psDayTime->sHeader.ulClients & DEVIO_DEFAULT_START) && 
					(usTypeInitialisation == DEVIO_START_CONFIGURATION)))

		{
			// jour et heure courante
			// CT 270907: deja recup en debut de fonction !?
			//time(&ulHoro);
			//pstTime = localtime(&ulHoro);

			// on démarre avec la date courante .
			// mettre la date
			psDayTime->sDayTime.usDay			= pstTime->tm_mday ;
			psDayTime->sDayTime.usMonth			= pstTime->tm_mon + 1;
			psDayTime->sDayTime.usYear			= pstTime->tm_year + 1900;
			psDayTime->sDayTime.usHour			= pstTime->tm_hour ;
			psDayTime->sDayTime.usMinute		= pstTime->tm_min ;
			psDayTime->sDayTime.usSecond		= pstTime->tm_sec ;
			psDayTime->sDayTime.usNumDayInWeek = pstTime->tm_wday ;
			psDayTime->sDayTime.usNumWeekInYear= 0 ; // non pris e ncompte dans cette version
		}

		// pour OPC,DDE...
		sValue.sTime = psDayTime->sDayTime.sTime ;

		if(!sDevIOInitialisation.bDDEInhibe && (psDayTime->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale
			DevIORegisterServerDDE(psDayTime->sHeader.aucName,
									DEVIO_DATA_DAY_TIME,
									psDayTime->sHeaderIO.usIOType,
									sValue,
									psDayTime->sHeader.usStatus,
									psDayTime->sHeader.sTime);
		}

		if(!sDevIOInitialisation.bOPCInhibe && (psDayTime->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC(psDayTime->sHeader.aucName,psDayTime->sHeader.hHandle,DEVIO_DATA_DAY_TIME,aucGroupOPC,aucNameChange);
			
			DevIORegisterServerOPC(psDayTime->sHeader.aucName,
									psDayTime->sHeader.hHandle,
									DEVIO_DATA_DAY_TIME,
									psDayTime->sHeaderIO.usIOType,
									sValue,
									psDayTime->sHeader.usStatus,
									psDayTime->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
			
		}


		if((psDayTime->sHeader.ulClients & DEVIO_PERIODIC_READ) &&
			(!sDevIOInitialisation.bPeriodicInhibe))
		{
			// la variable doit être placée en cycle Read dès démarrage
			DevIOReadPeriodic2("",psDayTime->sHeader.hHandle,
					DEVIO_START,psDayTime->sHeaderIO.ulPeriodicity,
					&sDevIOId);
		}

		if (_stricmp(psDayTime->sHeader.aucName, ""))
			if (bLoad)
				DevIOSetElementInBlock(psDayTime->sHeaderIO.ulBlocNumber, DEVIO_DATA_DAY_TIME, usCmp, psDayTime);

		// indiquer le premier acces pour l'interface equipement		
		psDayTime->sHeader.ulClients |= DEVIO_FIRST_ACCESS;

		psDayTime->sHeader.pExtension = NULL ;
		psDayTime->sHeader.psFctCallBack = NULL ;
		psDayTime->sHeader.psOutputLink = NULL ;
	}

	DevIOIndexData(DEVIO_DATA_DAY_TIME, usCmp, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psDayTime);

return(usErreur);
}

USHORT DevIOInitDefaultDayTime (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;
//struct tm*  pstTime;
//time_t ulHoro;

    // Lire la date et l'heure.
	//time(&ulHoro);
    //pstTime = localtime(&ulHoro);

	// pour chaque entité dans le type
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber ; usCmp++)
	{
		usErreur = DevIOInitDefaultDayTimeUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_DATA_DAY_TIME] = usReal;
	DevIOLogMsg( "DevIOInitDefaultDayTime", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber, usReal );

return(usErreur);
}


USHORT DevIOInitDefaultESUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, USHORT usTypeObject, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_ID	sDevIOId;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1] ; // >= 5.9 : les E/S peuvent avoir une équation de conversion...
_DEVIO_PASSPORT sPassport;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
ULONG ulPeriodicity;

	psData = &(sDevIODb[usTypeObject].sMem.psData[usCmp]);

	if(usTypeObject == DEVIO_DATA_STRING || usTypeObject == DEVIO_DATA_ARRAY || usTypeObject == DEVIO_DATA_STRUCTURE)
	{
		psData->sPhysicalValue.sBuffer = psData->sElectricalValue.sBuffer;
		psData->sElectricalValue.sBuffer.pvData = psData->sPhysicalValue.sBuffer.pvData = 0;
		psData->sElectricalValue.sBuffer.usLength = psData->sPhysicalValue.sBuffer.usLength = 0;
	}

	if( _stricmp( psData->sHeader.aucName, "" ))
		(*pusReal)++;

	DevIOGetPassport(DEVIO_NO_NAME,psData->sHeader.hHandle,&sPassport);

	// ED28112005 : évolution des E/S qui peuvent avoir une formule de mise à l'échelle
	strcpy(achEquipmentName,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->sHeaderIO.ulEquipmentNumber].sHeader.aucName);
	
	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime(&psData->sHeader.sTime);

	switch(psData->sHeaderIO.usIOType)
	{
	case DEVIO_INPUT:
		// physicalValue = fct(electricalvalue) ;
		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,
					&(psData->pcEquationBinElec2Phys),".psd", FALSE);

		if((usTypeObject == DEVIO_DATA_BOOL) && 
			(strncmp(psData->sHeader.aucName,DEVIO_CNX_STATE_PREFIXE,strlen(DEVIO_CNX_STATE_PREFIXE) )==0) )
		{
			// info associée à l'état de connexion de l'équipement => à FALSE
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );

			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
		}
		if((usTypeObject == DEVIO_DATA_USHORT) && 
			(strncmp(psData->sHeader.aucName,DEVIO_EQPT_CHANNEL_STATE,strlen(DEVIO_EQPT_CHANNEL_STATE) )==0) )
		{
			// info associée à l'état de connexion de l'équipement => à 0
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			psData->sElectricalValue.us = psData->sPhysicalValue.us = psData->sReference.us = DEVIO_DISCONNECTION;

		}
		if((usTypeObject == DEVIO_DATA_USHORT) && 
			(strncmp(psData->sHeader.aucName,DEVIO_ENTITY_IOCTRL_STATE,strlen(DEVIO_ENTITY_IOCTRL_STATE) )==0) )
		{
			// info associée à l'état de l'ioctrl de l'équipement => à 0
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			psData->sElectricalValue.us = psData->sPhysicalValue.us = psData->sReference.us = DEVIO_OK;

		}
		if((usTypeObject == DEVIO_DATA_ARRAY) && 
			(strncmp(psData->sHeader.aucName,DEVIO_EQPT_CHANNEL_NAME,strlen(DEVIO_EQPT_CHANNEL_NAME) )==0) )
		{
			// info associée à l'état de connexion de l'équipement => à FALSE
			// à l'init
			psData->sElectricalValue.sBuffer.usLength = 0;
			psData->sPhysicalValue.sBuffer.usLength = 0;
			psData->sPhysicalValue.sBuffer.usLength = 0;
		}
		if((usTypeObject == DEVIO_DATA_USHORT) && 
			(strncmp(psData->sHeader.aucName,DEVIO_CNX_CHANNEL,strlen(DEVIO_CNX_CHANNEL) )==0) )
		{
			// info associée à l'état de l'ioctrl de l'équipement => à 0
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			psData->sElectricalValue.us = psData->sPhysicalValue.us = psData->sReference.us = DEVIO_UNSIGNIFIANT;

		}

		break;
	case DEVIO_OUTPUT :
		// electricalvalue  = fct(physicalValue) ;
		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,
						&(psData->pcEquationBinPhys2Elec),".psd", FALSE);

		if((usTypeObject == DEVIO_DATA_BOOL) && 
			(strncmp(psData->sHeader.aucName,DEVIO_CNX_STATE_PREFIXE,strlen(DEVIO_CNX_STATE_PREFIXE) )==0) )
		{
			// info associée à l'état de connexion de l'équipement => à FALSE
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );

			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
		}
		if((usTypeObject == DEVIO_DATA_BOOL) && 
			(strncmp(psData->sHeader.aucName,DEVIO_POLLING_COMMAND,strlen(DEVIO_POLLING_COMMAND) )==0) )
		{
			BOOL bNoPolling = sDevIOInitialisation.bPollingInhibe;
			if (!bNoPolling)
			{
				PCHAR p = strstr( sPassport.psEquipmentInterface->aucArguments, "-NOP" );
				if (p != 0 && (p[4] == '\0' || p[4] == ' '))
					bNoPolling = TRUE;
			}

			if(bNoPolling)
			{
				memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
				memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );

				memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			}
		}

		break;
	case DEVIO_INPUT_OUTPUT :
		// physicalValue = fct(electricalvalue) ;
		DevIOLoadPseudoCode(achEquipmentName,psData->sHeader.aucName,
					&(psData->pcEquationBinElec2Phys),"_1.psd", FALSE);
		// electricalvalue  = fct(physicalValue) ;
		DevIOLoadPseudoCode(achEquipmentName,
			psData->sHeader.aucName,&(psData->pcEquationBinPhys2Elec),"_2.psd", FALSE);

		if((usTypeObject == DEVIO_DATA_BOOL) && 
			(strncmp(psData->sHeader.aucName,DEVIO_CNX_STATE_PREFIXE,strlen(DEVIO_CNX_STATE_PREFIXE) )==0) )
		{
			// info associée à l'état de connexion de l'équipement => à FALSE
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );

			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
		}
		if((usTypeObject == DEVIO_DATA_BOOL) && 
			(strncmp(psData->sHeader.aucName,DEVIO_POLLING_COMMAND,strlen(DEVIO_POLLING_COMMAND) )==0) )
		{
			BOOL bNoPolling = sDevIOInitialisation.bPollingInhibe;
			if (!bNoPolling)
			{
				PCHAR p = strstr( sPassport.psEquipmentInterface->aucArguments, "-NOP" );
				if (p != 0 && (p[4] == '\0' || p[4] == ' '))
					bNoPolling = TRUE;
			}

			if(bNoPolling)
			{
				memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
				memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );

				memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			}
		}
		if((usTypeObject == DEVIO_DATA_USHORT) && 
			(strncmp(psData->sHeader.aucName,DEVIO_CNX_CHANNEL,strlen(DEVIO_CNX_CHANNEL) )==0) )
		{
			// info associée à l'état de l'ioctrl de l'équipement => à 0
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			psData->sElectricalValue.us = psData->sPhysicalValue.us = psData->sReference.us = DEVIO_UNSIGNIFIANT;

		}
		if((usTypeObject == DEVIO_DATA_USHORT) && 
			(strncmp(psData->sHeader.aucName,DEVIO_ENTITY_IOCTRL,strlen(DEVIO_ENTITY_IOCTRL) )==0) )
		{
			// info associée à l'état de l'ioctrl de l'équipement => à 0
			// à l'init
			memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
			memset(&psData->sReference,0,sizeof(_DEVIO_VALUE) );
			psData->sElectricalValue.us = psData->sPhysicalValue.us = psData->sReference.us = DEVIO_OK;

		}
		break;
	}

	if( psData->sHeader.aucName[0] != 0 )
	{
		if((usTypeInitialisation == DEVIO_START_COLD) ||
		  ((psData->sHeader.ulClients & DEVIO_COLD_START) && 
								(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
		{
			psData->sHeader.usStatus = DEVIO_OK;

			// On démarre avec la valeur à zéro
			if(usTypeObject != DEVIO_DATA_ARRAY && usTypeObject != DEVIO_DATA_STRUCTURE &&
				usTypeObject != DEVIO_DATA_STRING)
			{
				if ( usTypeObject == DEVIO_DATA_DOUBLE )
					psData->sElectricalValue.d = 0.0;
				else
					memset(&psData->sElectricalValue,0,sizeof(_DEVIO_VALUE) );

				usErreur = DevIOInputDataConvert( &sPassport, &psData->sElectricalValue, 
									&psData->sPhysicalValue);
				if ( usErreur )
				{
					if ( usTypeObject == DEVIO_DATA_DOUBLE )
						psData->sPhysicalValue.d = 0.0;
					else
						memset(&psData->sPhysicalValue,0,sizeof(_DEVIO_VALUE) );
				}

				memcpy( &psData->sReference, &psData->sPhysicalValue, sizeof(_DEVIO_VALUE) );
			}
			else
			{
				// les données à zéro.
				//ED05122005 psData->sValue.sBuffer.usLength = 0 ;
				psData->sPhysicalValue = psData->sElectricalValue;
				psData->sElectricalValue.sBuffer.usLength = 0 ;
				psData->sPhysicalValue.sBuffer.usLength = 0 ;

				//ED BG le 05/04/2005 : attention le InitArray n'est pas encore fait donc on ne 
				// peut pas remettre à zéro la mémoire
				//memset(psData->sValue.sBuffer.pvData,0,psData->sValue.sBuffer.usLengthMax);				
			}
		}
		else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
		  ((psData->sHeader.ulClients & DEVIO_DEFAULT_START) && 
					(usTypeInitialisation == DEVIO_START_CONFIGURATION)))

		{
			psData->sHeader.usStatus = DEVIO_OK;
			
			if((usTypeObject != DEVIO_DATA_ARRAY) && (usTypeObject != DEVIO_DATA_STRUCTURE) &&
				(usTypeObject != DEVIO_DATA_STRING)  )
			{
				// on démarre avec les valeurs configurées par défaut.
				//ED05122005 psData->sReference = psData->sValue =  psData->sDefaultValue ;

				// en sortie de la configuration, les valeurs par défaut sont mémorisées dans
				// la valeur DOUBLE, quelque soit le type ELECTRIQUE de la donnée...
				// suivant le fait qu'il y ai une équation ou non, on affecte la champs de la valeur
				// qui reflète le type de la donnée...
				// 
				if(!psData->pcEquationBinPhys2Elec && !psData->pcEquationBinElec2Phys)
				{
					// il n'y a pas de formule de conversion, donc les résultats seront 
					// suivant le type de la donnée.
					// on convertit la valeur par défaut mémorisée en DOUBLE par le configurateur
					// en valeur suivant le type..
					DevIoDouble2Value(usTypeObject,psData->sDefaultValue.d,
														&psData->sDefaultValue);
				}
				else
				{
					// une équation donc les résultats seront en DOUBLE et le configurateur
					// et le configurateur place la valeur par défaut dans un double =>
					// rien à faire
					psData->sDefaultValue  = psData->sDefaultValue ;
				}
										
				psData->sReference = psData->sPhysicalValue =  psData->sDefaultValue ;

				// ED le 11/4/2006
				// pour les sorties, il faut calculer les valeurs par défaut Electriques :
				switch(psData->sHeaderIO.usIOType)
				{
				case DEVIO_OUTPUT :
				case DEVIO_INPUT_OUTPUT :
					DevIOOutputDataConvert(&sPassport,
							 &(psData->sPhysicalValue),
							 &(psData->sElectricalValue));
					break;
				}						
			}
			else
			{
				// les données à zéro.
				//ED05122005 psData->sValue.sBuffer.usLength = 0 ;
				psData->sPhysicalValue = psData->sElectricalValue;
				psData->sElectricalValue.sBuffer.usLength = 0 ;
				psData->sPhysicalValue.sBuffer.usLength = 0 ;

				//ED BG le 05/04/2005 : attention le InitArray n'est pas encore fait donc on ne 
				// peut pas remettre à zéro la mémoire
				//memset(psData->sValue.sBuffer.pvData,0,psData->sValue.sBuffer.usLengthMax);				
			}
		}

		if(!sDevIOInitialisation.bDDEInhibe && (psData->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale

			DevIORegisterServerDDE(psData->sHeader.aucName,
								usTypeObject ,
								psData->sHeaderIO.usIOType,
								psData->sPhysicalValue,
								psData->sHeader.usStatus,
								psData->sHeader.sTime);
		}

		if(!sDevIOInitialisation.bOPCInhibe && (psData->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			//ED05122005 
			DevIOFindGroupServerOPC(psData->sHeader.aucName,psData->sHeader.hHandle,usTypeObject,aucGroupOPC,aucNameChange);
			
			DevIORegisterServerOPC(psData->sHeader.aucName,
										psData->sHeader.hHandle,
										usTypeObject,
										psData->sHeaderIO.usIOType,
										//ED05122005 psData->sValue,
										psData->sPhysicalValue,
										psData->sHeader.usStatus,
										psData->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
			
		}

		ulPeriodicity = psData->sHeaderIO.ulPeriodicity;

		// on vérifie si les cycles de lectures ou écritures sont forcés au lancement (DevioArgument)
		// par -ALL_PERIODIC xxx
		if(sDevIOInitialisation.ulPeriodicityRW && psData->sHeader.aucName[0] != '_')
		{
			// périodicité forcée
			switch(psData->sHeaderIO.usIOType)
			{
			case DEVIO_INPUT:
			case DEVIO_INPUT_OUTPUT:
				// on force en lecture périodique
				psData->sHeader.ulClients |= DEVIO_PERIODIC_READ ;
				ulPeriodicity = sDevIOInitialisation.ulPeriodicityRW;
				break;
			}
		}

		if((psData->sHeader.ulClients & DEVIO_PERIODIC_READ) != 0 && !sDevIOInitialisation.bPeriodicInhibe &&
			ulPeriodicity != 0 && psData->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT)
		{
			// la variable doit être placée en cycle Read dès démarrage
			DevIOReadPeriodic2("",psData->sHeader.hHandle,
					DEVIO_START, ulPeriodicity,
					&sDevIOId);
		}

		if (_stricmp(psData->sHeader.aucName, ""))
			if (bLoad)
				DevIOSetElementInBlock(psData->sHeaderIO.ulBlocNumber, usTypeObject, usCmp, psData);

		// indiquer le premier acces pour l'interface equipement		
		psData->sHeader.ulClients |= DEVIO_FIRST_ACCESS;

		psData->sHeader.pExtension = NULL ;
		psData->sHeader.psFctCallBack = NULL ;
		psData->sHeader.psOutputLink = NULL ;

	}

	DevIOIndexData(usTypeObject, usCmp, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psData);

return(usErreur);
}

USHORT DevIOInitDefaultES (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
USHORT usTypeObject;
DEVIO_OBJECT_NUMBER usCmp, usReal = 0;

	// pour tout les types d'object data simple
	for(usTypeObject = DEVIO_DATA_BOOL ; usTypeObject <= DEVIO_DATA_STRING ; usTypeObject++)
	{
		usReal = 0;
		// pour chaque entité dans le type
		for(usCmp = 0 ; usCmp < sDevIODb[usTypeObject].ulNumber ; usCmp++)
		{
			usErreur = DevIOInitDefaultESUnit( usTypeInitialisation, usCmp, usTypeObject, &usReal, TRUE );
		}
		sDevIOInfoServeur.aulVolumes[usTypeObject] = usReal;
		DevIOLogMsg( "DevIOInitDefaultES", "Type %s Nb = %lu (real = %lu)", DevIOObjectType2Text(usTypeObject),
																		  sDevIODb[usTypeObject].ulNumber,
																		  usReal );
	}

return(usErreur);
}


USHORT DevIOInitDefaultBlocUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
_PDEVIO_BLOC psBloc;
USHORT usErreur = DEVIO_OK;
_DEVIO_VALUE sValue;
_DEVIO_ID sDevIOId;
UCHAR aucGroupOPC[MAX_PATH + 1];
UCHAR aucNameChange[MAX_PATH + 1];
ULONG ulPeriodicity;

	// le bloc n'a pas de valeur => 0
	sValue.us =  0 ;

	psBloc = &(sDevIODb[DEVIO_BLOC].sMem.psBloc[usCmp]);

	if( psBloc )
	{
		if( _stricmp( psBloc->sHeader.aucName, "" ))
			(*pusReal)++;

		// Ajout CF 05/03/07 pour initialisation de la date
		DevIOInitTime(&psBloc->sHeader.sTime);
		
		if(!sDevIOInitialisation.bDDEInhibe && (psBloc->sHeader.ulClients & DEVIO_DDE))
		{
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale
			DevIORegisterServerDDE(psBloc->sHeader.aucName,
									DEVIO_DATA_USHORT,
									psBloc->sHeaderIO.usIOType,
									sValue,
									psBloc->sHeader.usStatus,
									psBloc->sHeader.sTime);
		}

		if(!sDevIOInitialisation.bOPCInhibe && (psBloc->sHeader.ulClients & DEVIO_OPC))
		{
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC(psBloc->sHeader.aucName,psBloc->sHeader.hHandle,DEVIO_BLOC,aucGroupOPC,aucNameChange);
			
			DevIORegisterServerOPC(psBloc->sHeader.aucName,
									psBloc->sHeader.hHandle,
										DEVIO_DATA_USHORT,
										psBloc->sHeaderIO.usIOType,
										sValue,
										psBloc->sHeader.usStatus,
										psBloc->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
			
		}

		ulPeriodicity = psBloc->sHeaderIO.ulPeriodicity;
		// on vérifie si les cycles de lectures ou écritures sont forcés au lancement (DevioArgument)
		// par -ALL_PERIODIC xxx
		if(sDevIOInitialisation.ulPeriodicityRW)
		{
			switch(psBloc->sHeaderIO.usIOType)
			{
			case DEVIO_INPUT:
			case DEVIO_INPUT_OUTPUT:
				// on force en lecture périodique
				psBloc->sHeader.ulClients |= DEVIO_PERIODIC_READ ;
				ulPeriodicity = sDevIOInitialisation.ulPeriodicityRW;
				break;
			}
		}

		if(!sDevIOInitialisation.bPeriodicInhibe && ulPeriodicity != 0)
		{
			// bloc en lecture périodique
			DevIOReadPeriodic2("",psBloc->sHeader.hHandle,
					DEVIO_START, ulPeriodicity,
					&sDevIOId);
		}

		// pour indiquer le premier accès sur une période ou un read sur le bloc
		psBloc->sHeader.ulClients |= DEVIO_FIRST_ACCESS;

		// F.D 28/01/2003 : Ajout des 3 init suivants
		psBloc->sHeader.pExtension = NULL ;
		psBloc->sHeader.psFctCallBack = NULL ;
		psBloc->sHeader.psOutputLink = NULL ;

		if (bLoad)
		{
			// allocation de la mémoire nécessaire
			if (psBloc->usNumberOfObjects)
			{
				psBloc->psIdElt = MemAlloc(psBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));
				for (DEVIO_OBJECT_NUMBER i = 0; i < psBloc->usNumberOfObjects; i++)
				{
					psBloc->psIdElt[i].usObjectType = DEVIO_UNSIGNIFIANT_S;
					psBloc->psIdElt[i].ulObjectNumber = DEVIO_UNSIGNIFIANT;
	}
			}
			else
				psBloc->psIdElt = NULL;
		}

	}

	DevIOIndexBloc(usCmp, psBloc);

return(usErreur);
}

USHORT DevIOInitDefaultBloc( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
DEVIO_OBJECT_NUMBER usReal = 0;

	for( usCmp = 0 ; usCmp < sDevIODb[DEVIO_BLOC].ulNumber ; usCmp++ )
	{
		usErreur = DevIOInitDefaultBlocUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_BLOC] = usReal;
	DevIOLogMsg( "DevIOInitDefaultBloc","Nb = %lu (real = %lu)", sDevIODb[DEVIO_BLOC].ulNumber, usReal );

return( usErreur );
}


USHORT DevIOInitDefaultEqUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
_PDEVIO_EQUIPMENT psEquipment;
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	// pour chaque entité dans le type EQUIPEMENT
	// a l'init tout est déconnecté.
	psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp]);
	
	if( _stricmp( psEquipment->sHeader.aucName, "" ))
		(*pusReal)++;

	// @@ ED le 8/10/2002 : le flap connexionphysique dans IHM DevioStudio impose l'état
	// de départ..
	//psEquipment->usStateConnection  = DEVIO_DISCONNECTION ;
	// les traitements (périodic, read..) seront inopérants tant que l'interface ne  sera
	// aps chargée et OK..

	// ED 29032006 plus vrais en 2006 : il faut toujours connnecter et pour les équipements 
	// de type RS232... pour lesquels on ne veut pas de connection, on peut mettre -CNXALL
	psEquipment->usStateConnection = DEVIO_DISCONNECTION ;
	if (!sDevIOInitialisation.bPersistAutoConnectMask)
		psEquipment->sHeader.ulClients &= ~DEVIO_AUTOCNX_MASK;
	else if ((psEquipment->sHeader.ulClients & DEVIO_AUTOCNX_MASK) != 0)
		DevIOLogMsg( "DevIOInitDefaultEqUnit", "Equipment <%s> has Auto Connection mask set", psEquipment->sHeader.aucName );

	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime(&psEquipment->sHeader.sTime);

	if(!sDevIOInitialisation.bDDEInhibe && (psEquipment->sHeader.ulClients & DEVIO_DDE))
	{
			sValue.us = psEquipment->sHeader.usStatus;
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale

			DevIORegisterServerDDE(psEquipment->sHeader.aucName,
									DEVIO_EQUIPMENT_INTERFACE,
									DEVIO_INPUT,
									sValue,
									psEquipment->sHeader.usStatus,
									psEquipment->sHeader.sTime);

	}

	if(!sDevIOInitialisation.bOPCInhibe && (psEquipment->sHeader.ulClients & DEVIO_OPC))
	{
		sValue.us = psEquipment->sHeader.usStatus;
		// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
		// la variable a une valeur initiale
		DevIOFindGroupServerOPC(psEquipment->sHeader.aucName,psEquipment->sHeader.hHandle,DEVIO_EQUIPMENT,aucGroupOPC,aucNameChange);
		
		DevIORegisterServerOPC(psEquipment->sHeader.aucName,
								psEquipment->sHeader.hHandle,
									DEVIO_EQUIPMENT,
									DEVIO_INPUT,
									sValue,
									psEquipment->sHeader.usStatus,
									psEquipment->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
	

	}
	
	psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT;

	if(sDevIOInitialisation.bPollingInhibe)
		psEquipment->sHeader.ulClients &= ~DEVIO_ACTIVE_PERIODE;
	else
	{
		_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface = &(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber]);
		PCHAR	pch = strstr(psEquipmentInterface->aucArguments, "-NOP");
		if (pch != 0 && (pch[4] == '\0' || pch[4] == ' '))
			psEquipment->sHeader.ulClients &= ~DEVIO_ACTIVE_PERIODE;
		else
			psEquipment->sHeader.ulClients |= DEVIO_ACTIVE_PERIODE;
	}

	// ED le 16/10/2007 : pour gestion des IOCTRL équipement
	psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL = 0;
	psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL = 0 ;
	psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL = 0;
	psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL =0;
	psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL  =0;
	psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL=0;

	//ED14122005
	psEquipment->usEquipmentChannelOffset = 0 ; // indice sur les tableaux d'association
	// canaux / paramètres / numéro d'appels...

	// F.D 28/01/2003 : Ajout des 3 init suivants
	psEquipment->sHeader.pExtension = NULL ;
	psEquipment->sHeader.psFctCallBack = NULL ;
	psEquipment->sHeader.psOutputLink = NULL ;


	//ED 12/05/2006 : régulation de flux par équipement
	// ED le 28/10/2007 psDevioEquipmentControl[usCmp].usNbMaxServices 	= 
	psEquipment->usNbMaxServices=
		sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber].usNbMaxServices;
	psEquipment->usNbCurrentServices = 0;

	DevIOIndexEquipment(usCmp, psEquipment);

return(usErreur);
}

USHORT DevIOInitDefaultEq (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		usErreur = DevIOInitDefaultEqUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_EQUIPMENT] = usReal;
	DevIOLogMsg( "DevIOInitDefaultEq", "Nb = %lu (real = %u)", sDevIODb[DEVIO_EQUIPMENT].ulNumber, usReal );

return(usErreur);
}

USHORT DevIOInitDefaultEqInterfaceUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad )
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	// mettre tout les interfaces équipments en état d'attente d'initialisation
	psEquipmentInterface = 
		&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp];
	// les traitements (périodic, read..) seront inopérants tant que l'interface ne  sera
	// aps chargée et OK..

	if( _stricmp( psEquipmentInterface->sHeader.aucName, "" ))
		(*pusReal)++;

	sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].pPeriodicAcces 
													= NULL ;
	// Statut à WAIT_INIT ;
	sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.usStatus =
					DEVIO_NOT_FOUND ;

	sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].usNbCurrentServices = 0;

	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime(&psEquipmentInterface->sHeader.sTime);

	// ED CT le 13/6/2007 : pour synchro avec les tâches de connexion
	psEquipmentInterface->sHeader.usStatus = DEVIO_WAIT_INIT ;

	if(!sDevIOInitialisation.bDDEInhibe && (psEquipmentInterface->sHeader.ulClients & DEVIO_DDE))
	{
			sValue.us = psEquipmentInterface->sHeader.usStatus;
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale

			DevIORegisterServerDDE(psEquipmentInterface->sHeader.aucName,
									DEVIO_EQUIPMENT_INTERFACE,
									DEVIO_INPUT,
									sValue,
									psEquipmentInterface->sHeader.usStatus,
									psEquipmentInterface->sHeader.sTime);
	}

	if(!sDevIOInitialisation.bOPCInhibe && (psEquipmentInterface->sHeader.ulClients & DEVIO_OPC))
	{
			sValue.us = psEquipmentInterface->sHeader.usStatus;
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC(psEquipmentInterface->sHeader.aucName,psEquipmentInterface->sHeader.hHandle,DEVIO_EQUIPMENT_INTERFACE,aucGroupOPC,aucNameChange);
			
			DevIORegisterServerOPC(psEquipmentInterface->sHeader.aucName,
									psEquipmentInterface->sHeader.hHandle,
									DEVIO_EQUIPMENT_INTERFACE,
									DEVIO_INPUT,
									sValue,
									psEquipmentInterface->sHeader.usStatus,
									psEquipmentInterface->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
			
	}
	// F.D 28/01/2003 : Ajout des 3 init suivants
	psEquipmentInterface->sHeader.pExtension = NULL ;
	psEquipmentInterface->sHeader.psFctCallBack = NULL ;
	psEquipmentInterface->sHeader.psOutputLink = NULL ;

return(usErreur);
}

USHORT DevIOInitDefaultEqInterface(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
DEVIO_OBJECT_NUMBER usReal = 0;

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ;		usCmp++)
	{
		usErreur = DevIOInitDefaultEqInterfaceUnit( usTypeInitialisation, usCmp, &usReal, TRUE );
	}
	sDevIOInfoServeur.aulVolumes[DEVIO_EQUIPMENT_INTERFACE] = usReal;
	DevIOLogMsg( "DevIOInitDefaultEqInterface", "Nb = %lu (real = %lu)", sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber, usReal );

return(usErreur);
}

USHORT DevIOInitDefaultChannelUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PUSHORT pusReal, BOOL bLoad )
{
_PDEVIO_CHANNEL psChannel;
USHORT usErreur = DEVIO_OK;
_DEVIO_VALUE sValue ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	// mettre tout les interfaces équipments en état d'attente d'initialisation
	psChannel = &sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp];

	if( _stricmp( psChannel->sHeader.aucName, "" ))
		(*pusReal)++;

	// Statut à WAIT_INIT ;
	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp].sHeader.usStatus = DEVIO_NOT_FOUND;

	// Ajout CF 05/03/07 pour initialisation de la date
	DevIOInitTime (&psChannel->sHeader.sTime);

	// ED CT le 13/6/2007 : pour synchro avec les tâches de connexion
	psChannel->sHeader.usStatus = DEVIO_WAIT_INIT;

	if (!sDevIOInitialisation.bDDEInhibe && (psChannel->sHeader.ulClients & DEVIO_DDE))
	{
			sValue.us = psChannel->sHeader.usStatus;
			// declarer la variable pour le SERVEUR interne DDE (librairie DevIODDE).
			// la variable a une valeur initiale

			DevIORegisterServerDDE(psChannel->sHeader.aucName,
									DEVIO_CHANNEL,
									DEVIO_INPUT,
									sValue,
									psChannel->sHeader.usStatus,
									psChannel->sHeader.sTime);
	}

	if (!sDevIOInitialisation.bOPCInhibe && (psChannel->sHeader.ulClients & DEVIO_OPC))
	{
			sValue.us = psChannel->sHeader.usStatus;
			// declarer la variable pour le SERVEUR interne OPC (librairie DevIOOPCServer).
			// la variable a une valeur initiale
			DevIOFindGroupServerOPC ( psChannel->sHeader.aucName,
										psChannel->sHeader.hHandle,
										DEVIO_CHANNEL,
										aucGroupOPC,
										aucNameChange);
			
			DevIORegisterServerOPC (psChannel->sHeader.aucName,
									psChannel->sHeader.hHandle,
									DEVIO_CHANNEL,
									DEVIO_INPUT,
									sValue,
									psChannel->sHeader.usStatus,
									psChannel->sHeader.sTime,
									NULL,
									aucGroupOPC,
									aucNameChange);
			
	}

return(usErreur);
}

/*USHORT DevIOInitDefaultChannel (USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp ;

	DevIOLogMsg("DevIOInitDefaultChannel","Nb = %u",sDevIODb[DEVIO_CHANNEL].ulNumber);												

	for(usCmp = 0; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber; usCmp++)
	{
		usErreur = DevIOInitDefaultChannelUnit (usTypeInitialisation, usCmp);
	}

return (usErreur);
}*/


/*USHORT DevIOInitDefaultChannelUnit( USHORT usTypeInitialisation, USHORT usCmp, PUSHORT pusReal )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_CHANNEL psMem;

	psMem = &sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp];
	if( _stricmp( psMem->sHeader.aucName, "" ))
		(*pusReal)++;

return( usErreur );
}*/

USHORT DevIOInitDefaultChannel( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
USHORT usReal = 0;

	for( usCmp = 0; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber; usCmp++ )
		usErreur = DevIOInitDefaultChannelUnit( usTypeInitialisation, usCmp, &usReal, TRUE );

	sDevIOInfoServeur.aulVolumes[DEVIO_CHANNEL] = usReal;
	DevIOLogMsg( "DevIOInitDefaultChannel", "Nb = %u (real = %u)", sDevIODb[DEVIO_CHANNEL].ulNumber, usReal );

return( usErreur );
}


USHORT DevIOInitDefaultCParametersUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PUSHORT pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_CHANNEL_PARAMETERS psMem;

	psMem = &sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[usCmp];
	if( _stricmp( psMem->sHeader.aucName, "" ))
		(*pusReal)++;

return( usErreur );
}

USHORT DevIOInitDefaultCParameters( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
USHORT usReal = 0;

	for( usCmp = 0; usCmp < sDevIODb[DEVIO_CHANNEL_PARAMETERS].ulNumber; usCmp++ )
		usErreur = DevIOInitDefaultCParametersUnit( usTypeInitialisation, usCmp, &usReal, TRUE );

	sDevIOInfoServeur.aulVolumes[DEVIO_CHANNEL_PARAMETERS] = usReal;
	DevIOLogMsg( "DevIOInitDefaultCParameters", "Nb = %u (real = %u)", sDevIODb[DEVIO_CHANNEL_PARAMETERS].ulNumber, usReal );

return( usErreur );
}

USHORT DevIOInitDefaultChannelInterfaceUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PUSHORT pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_CHANNEL_INTERFACE psMem;

	psMem = &sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usCmp];
	if( _stricmp( psMem->sHeader.aucName, "" ))
		(*pusReal)++;

return( usErreur );
}

USHORT DevIOInitDefaultChannelInterface( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
USHORT usReal = 0;

	for( usCmp = 0; usCmp < sDevIODb[DEVIO_CHANNEL_INTERFACE].ulNumber; usCmp++ )
		usErreur = DevIOInitDefaultChannelInterfaceUnit( usTypeInitialisation, usCmp, &usReal, TRUE );

	sDevIOInfoServeur.aulVolumes[DEVIO_CHANNEL_INTERFACE] = usReal;
	DevIOLogMsg( "DevIOInitDefaultChannelInterface", "Nb = %u (real = %u)", sDevIODb[DEVIO_CHANNEL_INTERFACE].ulNumber, usReal );

return( usErreur );
}

USHORT DevIOInitDefaultBoardUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PUSHORT pusReal, BOOL bLoad )
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_BOARD psMem;

	psMem = &sDevIODb[DEVIO_BOARD].sMem.psBoard[usCmp];
	if( _stricmp( psMem->sHeader.aucName, "" ))
		(*pusReal)++;

return( usErreur );
}

USHORT DevIOInitDefaultBoard( USHORT usTypeInitialisation )
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
USHORT usReal = 0;

	for( usCmp = 0; usCmp < sDevIODb[DEVIO_BOARD].ulNumber; usCmp++ )
		usErreur = DevIOInitDefaultBoardUnit( usTypeInitialisation, usCmp, &usReal, TRUE );

	sDevIOInfoServeur.aulVolumes[DEVIO_BOARD] = usReal;
	DevIOLogMsg( "DevIOInitDefaultBoard", "Nb = %u (real = %u)", sDevIODb[DEVIO_BOARD].ulNumber, usReal );

return( usErreur );
}

USHORT DevIOInitDefaultTask(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
_PDEVIO_TASK psTask; // pointeur sur les structures task
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread
_DEVIO_VALUE sValue;
FILETIME	sFileCurrentTime, sFileTaskEndTime;
SYSTEMTIME	sSystTaskEndTime;
_DEVIO_TIME  sTime;
_DEVIO_STATE usState;
_DEVIO_PASSPORT sPassport ;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
USHORT usReal = 0;

	// pour chaque entité dans le type TASK
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_TASK].ulNumber ; usCmp++)
	{
		psTask = &(sDevIODb[DEVIO_TASK].sMem.psTask[usCmp]);

		if( _stricmp( psTask->sHeader.aucName, "" ))
			usReal++;

		if((usTypeInitialisation == DEVIO_START_COLD) ||
		  ((psTask->sHeader.ulClients & DEVIO_COLD_START) && 
								(usTypeInitialisation == DEVIO_START_CONFIGURATION)))
		{
			// On démarre avec la tâche à l'arrét
			psTask->ulControl &= ~DEVIO_TASK_CTRL_START;

		}
		else if((usTypeInitialisation == DEVIO_START_DEFAULT) ||
		  ((psTask->sHeader.ulClients & DEVIO_DEFAULT_START) && 
					(usTypeInitialisation == DEVIO_START_CONFIGURATION)))

		{

		}
		else
		{
			// Récupération de l'horodatage courant
			GetSystemTimeAsFileTime(&sFileCurrentTime);

			// Convertion de l'horodatage de fin de tache en FILETIME
			sSystTaskEndTime.wYear = psTask->sDayTimeStop.usYear;
			sSystTaskEndTime.wMonth = psTask->sDayTimeStop.usMonth;
			sSystTaskEndTime.wDayOfWeek = psTask->sDayTimeStop.usNumDayInWeek;
			sSystTaskEndTime.wDay = psTask->sDayTimeStop.usDay;
			sSystTaskEndTime.wHour = psTask->sDayTimeStop.usHour;
			sSystTaskEndTime.wMinute = psTask->sDayTimeStop.usMinute;
			sSystTaskEndTime.wSecond = psTask->sDayTimeStop.usSecond;
			sSystTaskEndTime.wMilliseconds = 0;
			SystemTimeToFileTime( &sSystTaskEndTime, &sFileTaskEndTime );

			// on redémarre à chaud: si la tâche tournait... on la relance
			// SM : et si l'horodatage courant n'est pas supérieur à celui de la fin de la tache
			if(psTask->ulControl & DEVIO_TASK_CTRL_START 
				&& CompareFileTime( &sFileCurrentTime, &sFileTaskEndTime ) < 0 )
			{
				// la tâche était démarrée avant l'arrêt de DEvIO : on la relance.
				
				// mettre à l'arrêt pour que la fonction TaskStart fontionne
				psTask->ulControl = psTask->ulControl ^ DEVIO_TASK_CTRL_START;
				//démarrer la tâche
				usErreur = DevIOTaskStart(usCmp);
			}

			// SM le 03/06/2004
			// Il faut vérifier si l'horodatage de fin de la tache n'est pas expiré
			// Il faut alors supprimer la tache si elle est "one shot"
			if( CompareFileTime( &sFileCurrentTime, &sFileTaskEndTime ) >= 0 )
			{
				// Tache arrêtée
				psTask->ulControl = psTask->ulControl ^ DEVIO_TASK_CTRL_START;
				DevIODbSetTaskStatut(psTask->sHeader.aucName,usCmp,DEVIO_TASK_STOP);

				usErreur = DevIOGetPassport(NULL,
											psTask->sHeader.hHandle,
											&sPassport);

				if(usErreur != DEVIO_NOT_FOUND)
				{
					// Pour les taches d'inhibition
					if( psTask->usType == DEVIO_TASK_INHIBITION )
					{
						// Desinhiber toutes les vars associees a cette tache
						sValue.b = FALSE;
						usState = DEVIO_OK;
						DevIOGetTime(&sTime);

						DevIOSetTriggerInhibition(&sPassport,
											sPassport.sId.aucName,
											sPassport.sId.hObjectHandle,
											sPassport.sId.usObjectType,
											sValue,
											usState,
											sTime,
											DEVIO_TASK_INHIBITION_ON,
											DEVIO_TASK_INHIBITION_OFF);
					}
                 
					// si One Shot
					if(psTask->ulControl & DEVIO_TASK_CTRL_APERIODIC)
					{
						// Suppression de la tache
						usErreur = DevIoDBSuppressTask(sPassport, TRUE);
					}
				}
			}
		}

		// valeur pour OPC et DDE status run .. stop ..
		sValue.us = psTask->sHeader.usStatus;
		// Ajout CF 05/03/07 pour initialisation de la date
		DevIOInitTime(&psTask->sHeader.sTime);

		if(!sDevIOInitialisation.bDDEInhibe && (psTask->sHeader.ulClients & DEVIO_DDE))
			{
				DevIORegisterServerDDE(psTask->sHeader.aucName,
							DEVIO_TASK,
							DEVIO_INPUT_OUTPUT,
							sValue,DEVIO_OK,
							psTask->sHeader.sTime);			
			}

		if(!sDevIOInitialisation.bOPCInhibe && (psTask->sHeader.ulClients & DEVIO_OPC))
			{
				DevIOFindGroupServerOPC(psTask->sHeader.aucName,psTask->sHeader.hHandle,DEVIO_TASK,aucGroupOPC,aucNameChange);
				

				DevIORegisterServerOPC(psTask->sHeader.aucName,
								psTask->sHeader.hHandle,
								DEVIO_TASK,
								DEVIO_INPUT_OUTPUT,
								sValue,DEVIO_OK,
								psTask->sHeader.sTime,NULL,aucGroupOPC,aucNameChange);
				

			}

		psTask->sHeader.pExtension = NULL ;
		psTask->sHeader.psFctCallBack = NULL ;
		psTask->sHeader.psOutputLink = NULL ;

	}
	// si au moins une tache on lance le thread de traitement des taches
	if(sDevIODb[DEVIO_TASK].ulNumber > 0)
	{
		// Lancement du thread de gestion des taches
		hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
							0, 
							DevIOThreadTask,
							NULL,				// paramètres du thread
							0,	
							&dwDevIOThreadID);
		DevIOLogMsg( "DevIOInitDefaultTask", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadTask" );

		if(hDevIOThread)
		{

		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	}

	sDevIOInfoServeur.aulVolumes[DEVIO_TASK] = usReal;
	DevIOLogMsg( "DevIOInitDefaultTask", "Nb = %u (real = %u)", sDevIODb[DEVIO_TASK].ulNumber, usReal );												

return(usErreur);
}

void DevIODbIniDicoMap()
{
	_DEVIO_OBJECT_HANDLE hDevIOHandle;
	DEVIO_OBJECT_NUMBER NumObject;
	DEVIO_OBJECT_NUMBER NumEquipement;
	_PDEVIO_BLOC psBloc;
	CHAR	pszLongNameId[DEVIO_LEN_OBJECT_LONG_NAME + 1];

	for (hDevIOHandle = 0; hDevIOHandle < sDevIODico.ulNumberOfObjects; hDevIOHandle++)
	{
		NumEquipement = DEVIO_UNSIGNIFIANT;
		if(psDevIODico[hDevIOHandle].aucName[0] != '\0')
		{
			// numéro dans le type
			NumObject = psDevIODico[hDevIOHandle].ulObjectNumber;
			switch (psDevIODico[hDevIOHandle].usObjectType)
			{
				case DEVIO_BLOC:		
					// on recherche l'entite dans dans un equipement precis
					psBloc = DevioGetBlocHeader_NoLoop(psDevIODico[hDevIOHandle].ulObjectNumber);

					if (psBloc && (psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT))
					{
						NumEquipement = psBloc->sHeaderIO.ulEquipmentNumber;
					}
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
				case DEVIO_DATA_ARRAY:
				case DEVIO_DATA_STRUCTURE:
				case DEVIO_DATA_STRING:	
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[NumObject].sHeaderIO.ulEquipmentNumber;			
					break;

				case DEVIO_DATA_DAY_TIME:
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psDayTime[NumObject].sHeaderIO.ulEquipmentNumber;
					break;

				case DEVIO_DATA_FILE:
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psFile[NumObject].sHeaderIO.ulEquipmentNumber;
					break;

				case DEVIO_DATA_HISTORICAL:			
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psHistorical[NumObject].sHeaderIO.ulEquipmentNumber;
					break;

				case DEVIO_DATA_PHYSICAL:		
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psPhysical[NumObject].ulEquipmentNumber;
					break;

				case DEVIO_DATA_LOGICAL:			
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psLogical[NumObject].ulEquipmentNumber;
					break;

				case DEVIO_DATA_ALARM:			
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psAlarm[NumObject].sLogical.ulEquipmentNumber;
					break;

				case DEVIO_DATA_COUNTER:		
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psCounter[NumObject].ulEquipmentNumber;
					break;

				case DEVIO_DATA_CHRONOMETER:			
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psChronometer[NumObject].ulEquipmentNumber;				
					break;

				case DEVIO_GROUP:	
					NumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psGroup[NumObject].usEquipmentNumber;
					break;

				default:
					break;
			}
			memset(pszLongNameId, 0, DEVIO_LEN_OBJECT_LONG_NAME);
			if (NumEquipement < sDevIODb[DEVIO_EQUIPMENT].ulNumber)
			{
				strcpy(pszLongNameId, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[NumEquipement].sHeader.aucName);
				pszLongNameId[strlen(pszLongNameId)] = DEVIO_LONG_NAME_SEPARATION_CHAR;
				strcat(pszLongNameId, psDevIODico[hDevIOHandle].aucName);
			}
			else
				strcpy(pszLongNameId, psDevIODico[hDevIOHandle].aucName);
			DevIODicoMapInsertInit(pszLongNameId, psDevIODico[hDevIOHandle].usObjectType, hDevIOHandle);
		}
		else
			DevIODicoMapSetUnused(hDevIOHandle, psDevIODico[hDevIOHandle].usObjectType);
	}
}
//
// Initialisation des champs par défaut.
//
USHORT DevIODbInitDefault(USHORT usTypeInitialisation)
{
USHORT usErreur = DEVIO_OK ;

	//@@ S.M.
	// DevioAllocArrayOfNbCnxByChannel( sDevIODb[DEVIO_CHANNEL].ulNumber);
	//@@

	DevIOInitDefaultBoard( usTypeInitialisation );
	DevIOInitDefaultChannelInterface( usTypeInitialisation );
	DevIOInitDefaultCParameters( usTypeInitialisation );
	DevIOInitDefaultChannel( usTypeInitialisation );

	DevIOInitDefaultEqInterface(usTypeInitialisation);
	DevIOInitDefaultEq(usTypeInitialisation);
	DevIOInitDefaultBloc(usTypeInitialisation);
	DevIOInitDefaultES(usTypeInitialisation);
	DevIOInitDefaultDayTime(usTypeInitialisation);
	DevIOInitDefaultFile(usTypeInitialisation);
	DevIOInitDefaultHistorical(usTypeInitialisation);
	// initialisation des variables physiques par défaut : valeur, périodicité...OPC, DDE...
	DevIOInitDefaultPhysical(usTypeInitialisation);
	// initialisation des variables logiques par défaut : valeur, périodicité...OPC, DDE...
	DevIOInitDefaultLogical(usTypeInitialisation);
	// initialisation des variables alarmes par défaut : valeur, périodicité...OPC, DDE...
	DevIOInitDefaultAlarm( usTypeInitialisation );
	// initialisation des variables logiques par défaut : valeur, périodicité...OPC, DDE...
	DevIOInitDefaultCounter(usTypeInitialisation);
	// initialisation des variables logiques par défaut : valeur, périodicité...OPC, DDE...
	DevIOInitDefaultChronometer(usTypeInitialisation);
	// initialisation des task
	DevIOInitDefaultTask(usTypeInitialisation);
	// initialisation des infos internes serveur
	DevIOInitDefaultInfosServeur(usTypeInitialisation);

	// ED le 22/03/2005 
	usErreur = DevIODbInitArray();
	if(!usErreur)
	{
		// POur chaque object de chaque bloc , on cree les pointeurs d'accès à la mémoire 
		// image pour obtimiser les temps par suite.
		// ED le 22/03/2005 
		DevIOInitPointerDataBloc( DEVIO_UNSIGNIFIANT );

		// initialisation des routages.
		usErreur = DevIOInitOutpLink();
	}
	DevIODbIniDicoMap();

	DevIOLogMsg("DevIODbInitDefault", "Empty equipments :");
	DevIOIndexStats(0, 11);
	DevIOLogMsg("DevIODbInitDefault", "Equipments with data:");
	DevIOIndexStats(11, (ULONG)-1);

	DevIOSetVolumesServerOPC(0);

return DEVIO_OK;
}

/******************************************************************************/
/**									     
/** FONCTION:  DevIOInitArray();			
/**						
/**		    
/**   COMMENTAIRES:						
/**
/**   Allocation de la m‚moire pour les variables de type tableau.	   
/**									    
/**   PARAMETRES: aucun 				
/**									    
/**   CODE DE RETOUR:					
/**									    
/**									     
/******************************************************************************/
USHORT DevIODbInitArray(VOID) 						 
{
DEVIO_OBJECT_NUMBER   usCmp    ;
USHORT   usError  = DEVIO_OK ;
size_t    ulTailleData=0;
PBYTE	 psData	;			
  
	if(sDevIODb[DEVIO_DATA_ARRAY].ulNumber != 0 || sDevIODb[DEVIO_DATA_STRUCTURE].ulNumber != 0
		|| sDevIODb[DEVIO_DATA_STRING].ulNumber !=0)
	{
		// Il y a des MESSAGES.
		// on calcule la taille totale utile aux tableaux et structure
		// ED 05122005
		/*
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_ARRAY].ulNumber ; usCmp++)
			ulTailleData += (ULONG)sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sValue.sBuffer.usLengthMax ;

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRUCTURE].ulNumber ; usCmp++)
			ulTailleData += (ULONG)sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sValue.sBuffer.usLengthMax ;

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRING].ulNumber ; usCmp++)
			ulTailleData += (ULONG)sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sValue.sBuffer.usLengthMax ;
		*/
		for (usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_ARRAY].ulNumber; usCmp++)
			ulTailleData += (sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax + sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax);

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRUCTURE].ulNumber ; usCmp++)
			ulTailleData += (sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax + sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax);

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRING].ulNumber ; usCmp++)
			ulTailleData += (sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax + sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax);

		// on aloue la zone de données totale
		psData = (PBYTE)MemAlloc(ulTailleData) ;

		if(psData)
		{
			_DEVIO_PASSPORT sPassport;

			ulTailleData = 0L;

			for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_ARRAY].ulNumber ; usCmp++)
			{
				sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sElectricalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax;

				sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sPhysicalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax ;

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);
			}

			for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRUCTURE].ulNumber ; usCmp++)
			{
				sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sElectricalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax;

				sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sPhysicalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax;

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);
			}

			for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRING].ulNumber ; usCmp++)
			{
				sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sElectricalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sElectricalValue.sBuffer.usLengthMax;

				sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sPhysicalValue.sBuffer.pvData = psData + ulTailleData;
				ulTailleData += sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sPhysicalValue.sBuffer.usLengthMax;

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);

				DevIOGetPassport(DEVIO_NO_NAME, sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp].sHeader.hHandle, &sPassport);
				// mettre à jour la donnée dans le server OPC
				DevIOSetDataServerOPC(sPassport.sId.aucName,
					&sPassport,
					sPassport.sId.usObjectType,
					sPassport.sMem.psData->sPhysicalValue,
					sPassport.sMem.psData->sHeader.usStatus,
					sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);
			}

		}
		else
		{
			usError=DEVIO_NO_OK ;
		}
   }

return usError;
}



//****************************************************************************
//
// FONCTION:  DevIOLoadFile()		
//
//   COMMENTAIRES:							 
//	 
//	Cette fonction initialise la mémoire IMAGE avec le contenu des fichiers 
// reflet de la base de configuration de DEVIO, issus du configurateur
//
//   PARAMETRES:
//
//	pszNameShrMemory : nom de la mémoire partagée associée au fichier.
//	 pucPathName : adresse du chemin et du nom du fichier des données.  	 
//	 ppvAdr      : pointeur des données stockées en mémoire
//
//   CODE DE RETOUR:		
//
//    DEVIO_OK:			fonction correstement utilisé.	
//    DEVIO_NO_OK:		problème d'ouverture de fichiers. 
//
//*****************************************************************************
DEVIO_API USHORT DevIOLoadFile(	PUCHAR   pszNameShrMemory,
						PUCHAR   pucPathName,			 
		      			PCHAR    *ppvAdr, 			     
		      			SIZE_T*   pulTailleFile)			 
{
SIZE_T   ulTaille ;
SIZE_T    ulLenFile ;
FILE     *pFile ;
struct   stat StatFile;
USHORT   usNoFile;
USHORT   usError = DEVIO_OK;

   	*pulTailleFile = 0L ;

   	pFile = fopen(pucPathName,"rb");

   	if (pFile != NULL)
   	{
      	usNoFile	= _fileno(pFile);
      	usError	= fstat(usNoFile,&StatFile);
      	ulLenFile = StatFile.st_size ;

      	if(ulLenFile)
	    {
			// Apiric est limité en taille de noms
			if(strlen(pszNameShrMemory) > DEVIO_LEN_SHR_MEM)
			{
				pszNameShrMemory[DEVIO_LEN_SHR_MEM] = 0 ;
			}

	 		//PB taille ALLOC	*ppvAdr = MemShrAlloc(pszNameShrMemory,ulLenFile);
			*ppvAdr = MemAlloc(ulLenFile);
	 		
	 		if (*ppvAdr)
	 			{  // On a notre pointeur
	    		do{
					// on lit le fichier...
	       			ulTaille = fread((PCHAR)*ppvAdr+*pulTailleFile,
										1,DEVIO_MAX_FILE_LOAD, pFile) ;
	       		
					if (ulTaille)
	       				{							
			  			*pulTailleFile += ulTaille;
		    			}
					else 
						{
						//@@ F.D 28/01/2003 : Pour lire la fin du fichier ???
	       				ulTaille = fread((PCHAR)*ppvAdr+*pulTailleFile,
											1,ulLenFile-*pulTailleFile, pFile) ;
						if(ulTaille)
							{
			  				*pulTailleFile += ulTaille;
							}
						}

	    
					}while( ulTaille);
	 			}
      		}
      	else
      		{
			// fichier vide ?
			usError = DEVIO_ERROR_LOAD ;
      		}

   	    fclose(pFile) ;
   		}
    else
    	{
		// pas de fichier.....
		usError = DEVIO_ERROR_LOAD ;
		}

return   usError;
}

USHORT DevIOCreateFileMapping(PUCHAR pucPathName, PUCHAR pucName, PHANDLE phMappedFile, PHANDLE phFileMapping, PVOID* ppVoid, SIZE_T* pulTailleFile)
{
	UCHAR	aucNameFile[MAX_PATH + 1];

	sprintf(aucNameFile, "%s\\%s", pucPathName, pucName);


	*phMappedFile = CreateFile(aucNameFile, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, *pulTailleFile == 0 ? OPEN_EXISTING : OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

	if (*phMappedFile == INVALID_HANDLE_VALUE)
		return DEVIO_ERROR_LOAD;

	if (*pulTailleFile == 0)
		*pulTailleFile = GetFileSize(*phMappedFile, 0);
			else
			{
		SetFilePointer(*phMappedFile, (LONG)*pulTailleFile, ((PLONG)pulTailleFile) + 1, FILE_BEGIN);
		SetEndOfFile(*phMappedFile);
			}

	*phFileMapping = CreateFileMapping(*phMappedFile, NULL, PAGE_READWRITE, 0, (DWORD)*pulTailleFile, NULL);

	if (*phFileMapping == 0)
			{
		CloseHandle(*phMappedFile);
		*phMappedFile = 0;
		return DEVIO_ERROR_LOAD;
				}

	*ppVoid = MapViewOfFile(*phFileMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
	if (*ppVoid == 0)
			{
		CloseHandle(*phFileMapping);
		*phFileMapping = 0;
		CloseHandle(*phMappedFile);
		*phMappedFile = 0;
		return DEVIO_ERROR_LOAD;
			}

	return DEVIO_OK;
}

USHORT DevIOLoadFileDb(PUCHAR pucPathName, USHORT usTypeObject, SIZE_T* pulTailleFile)
{
	*pulTailleFile = 0;
	return DevIOCreateFileMapping(	pucPathName,
									sDevIODb[usTypeObject].aucName,
									&sDevIODb[usTypeObject].hMappedFile,
									&sDevIODb[usTypeObject].hFileMapping,
									&sDevIODb[usTypeObject].sMem.pVoid,
									pulTailleFile);
}

/******************************************************************************/
/**									     
/**   FONCTION: DevIOFreeBase				
/**									    
/**   COMMENTAIRES: Libération de la mémoire image
/**									     
/**   PARAMETRES:						
/**									    
/**   CODE DE RETOUR:					
/**									    
/**									    
/******************************************************************************/
VOID	 DevIODbFree(VOID)			
   {

   }

VOID DevIOInitPointerDataBloc(DEVIO_OBJECT_NUMBER ulBlocNumber )
{
DEVIO_OBJECT_NUMBER usCmp, i;
DEVIO_OBJECT_NUMBER usStart, usStop;
	
	if( ulBlocNumber == DEVIO_UNSIGNIFIANT )
	{
		usStart = 0;
		usStop = sDevIODb[DEVIO_BLOC].ulNumber;
	}
	else
	{
		usStart = ulBlocNumber;
		usStop = usStart + 1;
	}

	for( i = usStart; i < usStop; i++ )
	{
		// pour gagnier du temps d'exécution par suite, chaque objet dans le bloc
		// contient son adresse dans la mémoire image (les structures chargéés à partir des fichiers)
		for( usCmp = 0; usCmp < sDevIODb[DEVIO_BLOC].sMem.psBloc[i].usNumberOfObjects; usCmp++ )
		{
			// si element non supprime du bloc ou bloc non vide (= bloc avec 1 element insignifiant)
			if(( sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].usObjectType != DEVIO_UNSIGNIFIANT_S )
			&& ( sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].ulObjectNumber != DEVIO_UNSIGNIFIANT ))
			{
				switch (sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].usObjectType)
				{
				case DEVIO_DATA_FILE:
					sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].sMem.pVoid =
						&(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].ulObjectNumber]);
					break;

				case DEVIO_DATA_DAY_TIME:
					sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].sMem.pVoid =
						&(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].ulObjectNumber]);
					break;

				default: // donnée
					sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].sMem.pVoid =
						&(sDevIODb[sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].usObjectType].sMem.psData[sDevIODb[DEVIO_BLOC].sMem.psBloc[i].psIdElt[usCmp].ulObjectNumber]);
					break;
			}
		}
	}
	}
}


USHORT DevIODbLoadDictionnary(PSZ pucPathNameDico)
{
USHORT   usErreur = DEVIO_ERROR_LOAD;
FILE     *pFile	  ;
SIZE_T      iNumRecord;
SIZE_T      iNbRecordTotal = 0  ;
_PDEVIO_RECORD_DICTIONNARY psDevIODicoRecord ;

	// on ouvre le fichier BLOC.DEVIO
   	pFile = fopen(pucPathNameDico,"rb");

	if(pFile)
	{
		SIZE_T iDicoCapacity = DEVIO_MAX_ENREG_DICO_LOAD;
		iNbRecordTotal = 0;
		// on alloue le pointeur
		psDevIODicoRecord = MemAlloc(sizeof(_DEVIO_RECORD_DICTIONNARY)
										* iDicoCapacity);

		// chargement complet d'une base
		if (sDevIOInitialisation.bClearDB == FALSE)
		{
			do
			{
				// on lit le fichier...
	       		iNumRecord = fread(psDevIODicoRecord + iNbRecordTotal,
								sizeof(_DEVIO_RECORD_DICTIONNARY),
								iDicoCapacity - iNbRecordTotal,pFile) ;

				if ( iNumRecord == 0 )
					break;
				if ( iNumRecord == ( iDicoCapacity - iNbRecordTotal ) )
	       		{						
					// on a lu le nombre demandé = > il y en a encore peut-être
					// incrémenter le pointeur sur le dico pour la lecture suivante
					// et allouer plus.
					iDicoCapacity += ( iDicoCapacity / 10 );
				
					// on réalloue le pointeur
					psDevIODicoRecord = MemRealloc(psDevIODicoRecord,sizeof(_DEVIO_RECORD_DICTIONNARY)*iDicoCapacity);

					if(!psDevIODicoRecord)
					{
						usErreur = DEVIO_ERROR_LOAD ;
					}
		    	}
				iNbRecordTotal += iNumRecord;

			} while( TRUE );

			{
				INT i, iReal = 0;
				for( i = 0; i < iNbRecordTotal; i++ )
				{
					if( _stricmp( psDevIODicoRecord[i].aucName, "" ))
						iReal++;
				}
				sDevIOInfoServeur.aulVolumes[DEVIO_MAX_OBJECTS] = iReal;
				DevIOLogMsg( "DevIODbLoadDictionnary", "Entities number = %lu (real= %lu)", iNbRecordTotal, iReal );
			}
		}
		else
		{
			// chargement d'une base vide
			// la compilation genere un dico dont les 5 1er enregistrements sont les entites Null
			// on lit le fichier...
	       	iNbRecordTotal = fread (psDevIODicoRecord,
								sizeof(_DEVIO_RECORD_DICTIONNARY),
								NB_NULL_HANDLE,
								pFile);

		}

		// Ajout de 5% de sécurité
		if ( iDicoCapacity < ( iNbRecordTotal + ( iNbRecordTotal / 20 ) ) )
		{
			iDicoCapacity = ( iNbRecordTotal + ( iNbRecordTotal / 20 ) );

			psDevIODicoRecord = MemRealloc(psDevIODicoRecord,sizeof(_DEVIO_RECORD_DICTIONNARY)*iDicoCapacity);

			if(!psDevIODicoRecord)
			{
				usErreur = DEVIO_ERROR_LOAD;
				iNbRecordTotal = 0;
			}
		}

		// allouer la table pour les handlee DDE et OPC
		if (iNbRecordTotal)
		{
			//ED le 1/11/2007 Pb pour la création dynamique AutoConf psDevIOOtherId = MemAlloc(iNumRecord * sizeof( _DEVIO_OTHER_ID) );
			psDevIOOtherId = MemAlloc(iDicoCapacity * sizeof( _DEVIO_OTHER_ID) );

			if(psDevIOOtherId)
			{
				psDevIODico =  psDevIODicoRecord ;
				sDevIODico.ulNumberOfObjects = (ULONG)iNbRecordTotal;
				sDevIODico.ulCapacity = (ULONG)iDicoCapacity;

				sDevIOInfoServeur.aulVolumes[0] = iNbRecordTotal;

				usErreur = DEVIO_OK;
			}
			else
			{
				psDevIODico = NULL;
				sDevIODico.ulNumberOfObjects =  0 ;
				sDevIODico.ulCapacity = (ULONG)iDicoCapacity;
				usErreur = DEVIO_ERROR_LOAD ;
			}
		}
		else
		{
			psDevIODico = NULL;
			sDevIODico.ulNumberOfObjects =  0 ;
			sDevIODico.ulCapacity = (ULONG)iDicoCapacity;
			usErreur = DEVIO_ERROR_LOAD ;
		}

		fclose(pFile);
	}
	else
	{
		usErreur = DEVIO_ERROR_LOAD ;
	}


	return usErreur;
}

VOID DevIoInitlinkWithNoDB(PUCHAR   pucPathName)
{
UCHAR					aucNameFile[MAX_PATH+1] ;
SIZE_T					ulTailleFile;
USHORT usError;

	// on ouvre le fichier des routages
	sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_OUTPUTLINK);

	usError = DevIOLoadFile("IOLINK",aucNameFile,
								(PCHAR *)&(sDevIOOutpLink.psOutpLinks),
							&ulTailleFile);
   				
	sDevIOOutpLink.ulNumber  = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECT_LINK));
}


VOID DevIoInitlinkWithDB(PUCHAR   pucPathName)
{
//UCHAR					aucNameFile[MAX_PATH+1] ;
_PDEVIO_OBJECT_HEADER	psHeaderInhibant;
ULONG					ulCmp;
DEVIO_OBJECT_NUMBER		usNumObject;
_DEVIO_PASSPORT			sPassport;
_PDEVIO_OBJECT_HEADER	psHeaderTrigger;
//_PDEVIO_OBJECT_HEADER	psHeaderTriggerRead;
_DEVIO_OBJECT_HANDLE	hHandle;
_PDEVIO_GROUP_CONTEXT	psGrpContext;
USHORT					usError = DEVIO_OK;
//ULONG					ulTailleFile;

// idem ci dessous : jusqu'au marquage dans ulClient

	// marquer les inhibants.. dans les flag fonctions clientes;
	for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
	{
		// numéro de l'inhibant dans le type
		usNumObject = sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber ;

		// si inhibant significatif
		if(usNumObject != DEVIO_UNSIGNIFIANT)
		{
			// Extraire le header de l'information source de l'inhibition : elles ne peuvent être 
			// que des BOOL ou des VAR LOGIQUES ou Type TASK
			switch(sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType)
			{
			case DEVIO_DATA_BOOL :
				psHeaderInhibant = &(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[usNumObject].sHeader);
				psHeaderInhibant->ulClients |= DEVIO_TRIGGER_INHIBITION ;
				break;

			case DEVIO_DATA_LOGICAL :
				psHeaderInhibant = &(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usNumObject].sHeader);
				psHeaderInhibant->ulClients |= DEVIO_TRIGGER_INHIBITION ;
				break;

			case DEVIO_DATA_ALARM:
				psHeaderInhibant = &(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumObject].sLogical.sHeader);
				psHeaderInhibant->ulClients |= DEVIO_TRIGGER_INHIBITION ;
				break;

			default:
				// ne rien faire : cela ne peut pas être un inhibant..
				break;
			}
				
		}
	}

	// marquer les inhibants.. dans les flag fonctions clientes;
	for(ulCmp = 0 ; ulCmp < sDevIOTaskLink.ulNumber ; ulCmp++)
	{
		// numéro de l'inhibant dans le type
		usNumObject = sDevIOTaskLink.psTaskLink[ulCmp].ulOriginObjectNumber ;

		// si inhibant significatif
		if(usNumObject != DEVIO_UNSIGNIFIANT)
		{
			// Extraire le header de l'information source de l'inhibition : elles ne peuvent être 
			// que des BOOL ou des VAR LOGIQUES
			switch(sDevIOTaskLink.psTaskLink[ulCmp].usOriginObjectType)
			{
			case DEVIO_DATA_BOOL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_TASK ;
				break;

			case DEVIO_DATA_LOGICAL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_TASK ;
				break;

			case DEVIO_DATA_ALARM:
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumObject].sLogical.sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_TASK ;
				break;

			default:
				// ne rien faire : cela ne peut pas être un trigger ..
				break;
			}
				
		}
	}

	// créer les fichiers de suivis individuels des objets (archives de courtes durée pour remonter
	// dans les X secondes avant trigger
	for(ulCmp = 0 ; ulCmp < DevioLinkContextes.ulNumber ; ulCmp++)
	{
		// convertir en HANDLE l'object associé au trigger du groupe

		// le groupe est identifié dans l'origine
		// le trigger est un attribut du groupe
		psGrpContext = sDevIODb[DEVIO_GROUP_CONTEXT].sMem.psContext;

		usError = DevIONumType2Handle(
			psGrpContext[DevioLinkContextes.psGroupLink[ulCmp].usGroupNumber].usTriggerType,
			psGrpContext[DevioLinkContextes.psGroupLink[ulCmp].usGroupNumber].usTriggerNumber,
			&hHandle);

		if(!usError)
		{
			// on précise que l'objet est un trigger de groupe
			DevIOGetPassport(NULL, hHandle, &sPassport) ;
		
			if(sPassport.sMem.psHeader)
			{
				sPassport.sMem.psHeader->ulClients |= DEVIO_TRIGGER_CONTEXT;
			}
		}

		// convertir en HANDLE l'object inclu dans le groupe
		usError = DevIONumType2Handle(
					DevioLinkContextes.psGroupLink[ulCmp].usObjectType,
					DevioLinkContextes.psGroupLink[ulCmp].ulObjectNumber,
					&hHandle);

		if(!usError)
		{
			// initialiser les fichiers suivis tournant qui serviront à retrouver les X valeurs en
			// amont des événements trigger
			usError = DevIOOpenContextData(NULL,hHandle);

			if(!usError)
			{
				// on précise que l'objet est liée au groupe de contexte, lorsque le TRIGGER
				// "claque"
				DevIOGetPassport(NULL, hHandle, &sPassport) ;
			
				if(sPassport.sMem.psHeader)
				{
					sPassport.sMem.psHeader->ulClients |= DEVIO_DATA_CONTEXT;
				}
			}
		}
	}


	// CT 210607: Trigger de connexion
	for(ulCmp = 0; ulCmp < sDevIOTriggerConnection.ulNumber; ulCmp++)
	{
		// numéro du trigger dans le type
		usNumObject = sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.ulOriginObjectNumber ;

		// si inhibant significatif
		if (usNumObject != DEVIO_UNSIGNIFIANT)
		{
			// Extraire le header de l'information source du déclenchement : elles ne peuvent être 
			// que des BOOL ou des VAR LOGIQUES ou des Type TASK
			switch (sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.usOriginObjectType)
			{
			case DEVIO_DATA_BOOL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_CONNECT ;
				break;

			case DEVIO_DATA_LOGICAL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_CONNECT ;
				break;

			case DEVIO_DATA_ALARM:
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumObject].sLogical.sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_CONNECT ;
				break;

			default:
				// ne rien faire : cela ne peut pas être un trigger ..
				break;
			}
		}
	}

// Modif CF 27/10/06

	// marquer les "trigger Read" dans les flag fonctions clientes;
	for(ulCmp = 0 ; ulCmp < sDevIOTriggerRead.ulNumber ; ulCmp++)
	{
		// numéro du trigger dans le type
		usNumObject = sDevIOTriggerRead.psLink[ulCmp].ulOriginObjectNumber ;

		// si inhibant significatif
		if(usNumObject != DEVIO_UNSIGNIFIANT)
		{
			// Extraire le header de l'information source du déclenchement : elles ne peuvent être 
			// que des BOOL ou des VAR LOGIQUES ou des Type TASK
			switch(sDevIOTriggerRead.psLink[ulCmp].usOriginObjectType)
			{
			case DEVIO_DATA_BOOL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_READ ;
				break;

			case DEVIO_DATA_LOGICAL :
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usNumObject].sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_READ ;
				break;

			case DEVIO_DATA_ALARM:
				psHeaderTrigger = &(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumObject].sLogical.sHeader);
				psHeaderTrigger->ulClients |= DEVIO_TRIGGER_READ ;
				break;

			default:
				// ne rien faire : cela ne peut pas être un trigger ..
				break;
			}
		}
	}

//fin en cours @@ED

	// Pour tous les liens
	for(ulCmp=0; ulCmp<sDevIOEquationLink.ulNumber; ulCmp++)
	{
		// Si le lien est significatif
		if(sDevIOEquationLink.psEquationLink[ulCmp].ulOriginObjectNumber != DEVIO_UNSIGNIFIANT)
		{
			// Si le lien n'est pas indiqué
			if(sDevIOEquationLink.psEquationLink[ulCmp].hOriginObjectHandle == DEVIO_NO_HANDLE)
			{
				DevIONumType2Handle(sDevIOEquationLink.psEquationLink[ulCmp].usOriginObjectType,
									sDevIOEquationLink.psEquationLink[ulCmp].ulOriginObjectNumber,
									&sDevIOEquationLink.psEquationLink[ulCmp].hOriginObjectHandle);
			}

			// on précise que l'opérande (origine) est liée au langage
			DevIOGetPassport(NULL,
							 sDevIOEquationLink.psEquationLink[ulCmp].hOriginObjectHandle,
							 &sPassport) ;
			if(sPassport.sMem.psHeader)
			{
				sPassport.sMem.psHeader->ulClients |= DEVIO_LANGUAGE;
			}
		}
	}

	for (ulCmp = 0; ulCmp < sDevioHistoLink.ulNumber; ++ulCmp)
	{
		_DEVIO_OBJECT_HANDLE hHandleData;
		usError = DevIONumType2Handle ( sDevioHistoLink.psHistoLink[ulCmp].usDataType,
										sDevioHistoLink.psHistoLink[ulCmp].usDataNumber,
										&hHandleData);

		if (!usError)
		{
			DevIOIndexHistoricalLink(&sDevioHistoLink.psHistoLink[ulCmp]);

			DevIOGetPassport(NULL, hHandleData, &sPassport);
			if(sPassport.sMem.psHeader)
			{
				sPassport.sMem.psHeader->ulClients |= DEVIO_HAS_HISTORICAL;

				if(sPassport.sMem.psHeader->ulClients & DEVIO_OPC)
				{
					// mettre à jour la donnée dans le server OPC
					DevIOSetDataServerOPC(	sPassport.sId.aucName,
											&sPassport,
											sPassport.sId.usObjectType,
											sPassport.sMem.psData->sPhysicalValue,
											sPassport.sMem.psData->sHeader.usStatus,
											sPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);
				}
			}
		}
	}
}

USHORT DevIOMigrateDatabase_1(PUCHAR pucPathName)
{
	USHORT usObjectType;
	for (usObjectType = DEVIO_DATA_BOOL; usObjectType <= DEVIO_DATA_STRING; ++usObjectType)
	{
		CHAR achNewName[MAX_PATH + 1], achNewShortName[MAX_PATH + 1], achOldName[MAX_PATH + 1];
		PCHAR p = strchr(sDevIODb[usObjectType].aucName, '.');
		INT l = p - sDevIODb[usObjectType].aucName;
		HANDLE mappedFile, fileMapping;
		struct s_DEVIO_DATA_1* pOldData = 0;
		_DEVIO_DATA* pNewData = 0;
		SIZE_T oldFileLength, newFileLength;
		DEVIO_OBJECT_NUMBER num;

		sprintf(achNewName, "%s\\%*.*s_1.dvo", pucPathName, l, l, sDevIODb[usObjectType].aucName);
		sprintf(achOldName, "%s\\%s", pucPathName, sDevIODb[usObjectType].aucName);
		MoveFile(achOldName, achNewName);

		sprintf(achNewShortName, "%*.*s_1.dvo", l, l, sDevIODb[usObjectType].aucName);

		oldFileLength = 0;
		if (DevIOCreateFileMapping(pucPathName, achNewShortName, &mappedFile, &fileMapping, &pOldData, &oldFileLength) != DEVIO_OK)
		{
			MoveFile(achNewName, achOldName);
			continue;
		}

		newFileLength = (oldFileLength * sizeof(_DEVIO_DATA)) / sizeof(struct s_DEVIO_DATA_1);
		DevIOCreateFileMapping(pucPathName, sDevIODb[usObjectType].aucName, &sDevIODb[usObjectType].hMappedFile, &sDevIODb[usObjectType].hFileMapping, &pNewData, &newFileLength);

		for (num = 0; num < oldFileLength / sizeof(struct s_DEVIO_DATA_1); ++num)
		{
			memset(&pNewData[num], 0, sizeof(_DEVIO_DATA));
			memcpy(&pNewData[num], &pOldData[num], sizeof(struct s_DEVIO_DATA_1));
			pNewData[num].dInputScalingFactor = 1.0;
			pNewData[num].usSubsamplingTimeOffsetMin = 0xFFFF;
		}

		UnmapViewOfFile(pOldData);
		CloseHandle(fileMapping);
		CloseHandle(mappedFile);

		UnmapViewOfFile(pNewData);
		CloseHandle(sDevIODb[usObjectType].hFileMapping);
		CloseHandle(sDevIODb[usObjectType].hMappedFile);
	}
	return DEVIO_OK;
}

USHORT DevIOMigrateDatabase(PULONG pulCurrentVersion, PUCHAR pucPathName)
{
	USHORT usError = DEVIO_SYSTEM_ERROR;
	if (*pulCurrentVersion == 1)
	{
		usError = DevIOMigrateDatabase_1(pucPathName);
		if (usError == DEVIO_OK)
			*pulCurrentVersion = 2;
	}

	if (usError == DEVIO_OK)
	{
		CHAR achNewName[MAX_PATH + 1];
		sprintf(achNewName, "%s\\%s", pucPathName, sDevIODb[DEVIO_SERVER].aucName);
		DevIOUnLoadFile(achNewName, DEVIO_SERVER, (PUCHAR)pulCurrentVersion, sizeof(*pulCurrentVersion), 0, TRUE);
	}
	return usError;
}

/******************************************************************************/
//									    									
// FONCTION:  DevIODbLoad()						 
//									    									
//   COMMENTAIRES:							    							
//	 cette fonctions permet d'initialiser la memoire
//	 avec l'ensemble des variables de l'application.          
//   le dictionnaire des entités est chargé en mémoire
//
//   PARAMETRES:							     							
//
//	 pPathName : adresse du chemin et du nom du fichier.		     		
//
//   CODE DE RETOUR:							     	     				 
//
//    DEVIO_OK:       init effectué.					     				 
//
//    DEVIO_BAD_CONFIG:    probléme d'ouverture de fichiers.                
//
//
/******************************************************************************/
USHORT DevIODbLoad(PUCHAR   pucPathName)				      
	{
   	USHORT					usError = DEVIO_OK; // retour fonction
	USHORT					error; // temporaire, à ne pas retourner
   	UCHAR					aucNameFile[MAX_PATH+1] ;
   	SIZE_T					ulTailleFile;
	USHORT					usCmpType = 0 ;
	USHORT					usCmp;


   	// Chargement en mémoire IMAGE des structures :
	// - de description des protocoles :le protocole est implanté sur une carte avec les ports
	// pouvant être l'UC ou une RIC.
	// - de descriton des ports, station.........
	while(strcmp(sDevIODb[usCmpType].aucName,DEVIO_DB_NAME_CLOSE)!=0)
	{
		// attention, certain type n'ont pas de fichier dans la base:
		// TYPE_FICHIER par exemple.
		if(_stricmp(sDevIODb[usCmpType].aucName,DEVIO_DB_NO_NAME)!=0)
		{
			if (usCmpType == 0)
			{
				sprintf(aucNameFile, "%s\\%s", pucPathName,
					sDevIODb[usCmpType].aucName);

				error = DevIOLoadFile(sDevIODb[usCmpType].aucMemShrName, aucNameFile,
					&sDevIODb[usCmpType].sMem.pChar,
					&ulTailleFile);

				if (error == 0 && sDevIODb[usCmpType].sMem.psVersionDb->ulVersionDb < DEVIO_CURRENT_DB_VERSION)
				{
					error = DevIOMigrateDatabase(&sDevIODb[usCmpType].sMem.psVersionDb->ulVersionDb, pucPathName);
				}

				if (error != 0 || sDevIODb[usCmpType].sMem.psVersionDb->ulVersionDb != DEVIO_CURRENT_DB_VERSION)
					return DEVIO_SYSTEM_ERROR;
			}
			else if (sDevIODb[usCmpType].bFileMapped)
			{
				error = DevIOLoadFileDb(pucPathName, usCmpType, &ulTailleFile);

				if (!error)
				{
					// calculer le nombre d'objets = nombre de structures dans le fichier.
					sDevIODb[usCmpType].ulNumber = (ULONG)(ulTailleFile / sDevIODb[usCmpType].usSizeofStruct);
					sDevIODb[usCmpType].ulCapacity = sDevIODb[usCmpType].ulNumber;

					while (sDevIODb[usCmpType].ulNumber > 0)
					{
						PCHAR pch = sDevIODb[usCmpType].sMem.pChar + (sDevIODb[usCmpType].ulNumber - 1) * sDevIODb[usCmpType].usSizeofStruct;
						if (pch[0] != 0)
							break;

						sDevIODb[usCmpType].ulNumber -= 1;
					}
				}
			}
			else
			{
				// on ouvre le fichier
				sprintf(aucNameFile,"%s\\%s", pucPathName,
									sDevIODb[usCmpType].aucName);

	   			error = DevIOLoadFile(sDevIODb[usCmpType].aucMemShrName,aucNameFile,
							&sDevIODb[usCmpType].sMem.pChar,
							&ulTailleFile);
   				
				if (!error)
   				{
					// calculer le nombre d'objets = nombre de structures dans le fichier.
      				sDevIODb[usCmpType].ulNumber   = (DEVIO_OBJECT_NUMBER)(ulTailleFile / sDevIODb[usCmpType].usSizeofStruct);
					sDevIODb[usCmpType].ulCapacity = sDevIODb[usCmpType].ulNumber;
				}

			}
				}

	usCmpType += 1 ;
	}

	// ouverture fichier des instance d'alarme (contient au moins la 1ere instance de chaque alarme)
	sprintf( aucNameFile, "%s\\%s", pucPathName, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );
	error = DevIOLoadFile( "AL_INSTANCE",
							 aucNameFile,
							 (PCHAR *)&(sDevioAlarmInstance.psInstance),
							 &ulTailleFile );

	if (error)
		sDevioAlarmInstance.ulNumber = 0;
	else
		sDevioAlarmInstance.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
	
	// il doit y avoir au moins autant d'instance que d'alarme
	if( sDevioAlarmInstance.ulNumber < sDevIODb[DEVIO_DATA_ALARM].ulNumber )
		usError = DEVIO_SYSTEM_ERROR;

	DevIOLogMsg( "DevIODbLoad", "usError = %d", usError );
	if ( !usError )
	{
		// on ouvre le fichier des inhibitions
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_INHIBITION );

		DevIOLoadFile("INHIBE",aucNameFile,
								(PCHAR *)&(sDevIOInhibition.psInhibition),
								&ulTailleFile);

		sDevIOInhibition.ulNumber =	(ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECT_LINK));


		// on ouvre le fichier des liens vers les connexions automatiques
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_TRIGGER_CONNECTION);

		DevIOLoadFile("TCONNECTION",aucNameFile,
								(PCHAR *)&(sDevIOTriggerConnection.psLink),
								&ulTailleFile);

		sDevIOTriggerConnection.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_LINK_CONNECTION));


		// on ouvre le fichier des liens vers les lectures sur trigger
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_TRIGGER_READ);

		DevIOLoadFile("TREAD",aucNameFile,
								(PCHAR *)&(sDevIOTriggerRead.psLink),
								&ulTailleFile);

		sDevIOTriggerRead.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECT_LINK));

		// on ouvre le fichier des link tache
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_TASKLINK);

		DevIOLoadFile("TASKLINK",aucNameFile,
								(PCHAR *)&(sDevIOTaskLink.psTaskLink ),
								&ulTailleFile);

		// ED le 5/4/2005 :  group LINK au lieu d'object LINK
		sDevIOTaskLink.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECTGROUP_LINK));
		// CF et ED le 18/05/2005 :  on revient à object LINK temporairement (GROUP_LINK n'avait pas été pris
		// en compte totalement notamment dans le DevIOLoadFile ci-dessus
		// il faudra repasser à GROUP_LINK par souci de cohérence dès que possible
		sDevIOTaskLink.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECT_LINK));

		// on ouvre le fichier des liens entre objects et groupes de contextes
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_CONTEXTLINK);

		DevIOLoadFile("CTXLINK",aucNameFile,
								(PCHAR *)&(DevioLinkContextes.psGroupLink ),
								&ulTailleFile);

		// ED le 5/4/2005 :  group LINK au lieu d'object LINK
		DevioLinkContextes.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECTGROUP_LINK));

		// on ouvre le fichier des liaisons groupes
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_GROUPLINK);

		DevIOLoadFile("GROUPLINK",aucNameFile,
								(PCHAR *)&(sDevIOGroupLink.psGroupLink),
								&ulTailleFile);

		sDevIOGroupLink.ulNumber = (ULONG)(ulTailleFile / sizeof( _DEVIO_OBJECTGROUP_LINK));

		// Chargement des HISTO LINK
		DevIODbAllocHistoLink(0, pucPathName);

		// on ouvre le fichier des liens pour équations
		sprintf(aucNameFile,"%s\\%s", pucPathName,DEVIO_DB_FILE_EQLINK);

		error = DevIOLoadFile("EQLINK",aucNameFile,
								(PCHAR *)&(sDevIOEquationLink.psEquationLink),
								&ulTailleFile);
		if(error==DEVIO_OK)
		{
			sDevIOEquationLink.ulNumber = (ULONG)(ulTailleFile / sizeof(_DEVIO_OBJECT_LINK2));
		}
		else
		{
			sDevIOEquationLink.ulNumber = 0;
			sDevIOEquationLink.psEquationLink = NULL;	
		}

	/* ED le 28/10/2007 : mis dans la table équipement
		// ED le 12/05/2006 : on crée une table de paramètres pour les équipements, parallèle
		// à la table issue de  DevI/O Studio
		if(sDevIODb[DEVIO_EQUIPMENT].ulNumber)
		{
			// au moins un équipement : on alloue
			psDevioEquipmentControl = MemAlloc(sDevIODb[DEVIO_EQUIPMENT].ulNumber 
												* sizeof(_DEVIO_EQUIPMENT_CONTROL));
		}
	*/

		// CT 25/04/07: creation d'une table pour la connexion auto d'equipements avec les taches,
		// parallele a la table issue de  DevI/O Studio
		// seulement si c'est necessaire
		if (sDevIODb[DEVIO_EQUIPMENT].ulNumber && sDevIOTriggerConnection.ulNumber)
		{
			// au moins un équipement : on alloue
			psDevioEquipmentConnectionTask = MemAlloc(sDevIODb[DEVIO_EQUIPMENT].ulNumber 
												* sizeof(_DEVIO_EQUIPMENT_CONNECTION_TASK));

			if (psDevioEquipmentConnectionTask)
			{
				G_hMutexConnectionTask = CreateMutex (NULL, FALSE, "MUTEX_CONNECTION_TASK_TABLE");

				if (G_hMutexConnectionTask)
				{
					DevIOLogMsg ("DevIODbLoad", "Connection tasks mutex: wait");
					if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED)
					{
						DevIOLogMsg ("DevIODbLoad", "Connection tasks mutex: taken");
						// initialisation de cette table
						for (usCmp = 0; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber; usCmp++)
						{
							psDevioEquipmentConnectionTask[usCmp].usStatut = DEVIO_OK;
							DevIOReInitEquipmentCallConnectTask( usCmp, DEVIO_WAIT_INIT );
						}

						// rendre mutex
						DevIOLogMsg ("DevIODbLoad", "Connection tasks mutex: release");
						ReleaseMutex (G_hMutexConnectionTask);
					}
					else
					{
						usError = DEVIO_SYSTEM_ERROR;
						G_hMutexConnectionTask = 0;
					}
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}

		// il y a toujours au moins 1 canal (canal_null)
		psCnxHisto = MemAlloc( sDevIODb[DEVIO_CHANNEL].ulNumber * sizeof( _DEVIO_CNX_HISTO ));
		if( psCnxHisto )
			memset( psCnxHisto, 0, sDevIODb[DEVIO_CHANNEL].ulNumber * sizeof( _DEVIO_CNX_HISTO ));
		else
			usError = DEVIO_SYSTEM_ERROR;

		psDevIoChannelCnx = MemAlloc(sizeof(_DEVIO_CHANNEL_CNX) * sDevIODb[DEVIO_CHANNEL].ulNumber);
		if( psDevIoChannelCnx )
			memset( psDevIoChannelCnx, 0, sDevIODb[DEVIO_CHANNEL].ulNumber * sizeof( _DEVIO_CHANNEL_CNX ));
		else
			usError = DEVIO_SYSTEM_ERROR;
	}

return(usError);
}


USHORT DevIODbLoadClear (PUCHAR pucPathName)				      
{
USHORT					usError = DEVIO_OK;
UCHAR					aucNameFile[MAX_PATH + 1];
USHORT					usCmpType;
FILE					*pFile;
CHAR					achDescription[(NB_NULL_HANDLE * DEVIO_LEN_OBJECT_DESCRIPTION) + 1];

   	// Chargement en mémoire IMAGE des structures :
	// d'une base vierge (entites Null)
	for (usCmpType = DEVIO_CHANNEL_INTERFACE; usCmpType <= DEVIO_EQUIPMENT_INTERFACE; usCmpType++)
	{
		if (_stricmp(sDevIODb[usCmpType].aucName, DEVIO_DB_NO_NAME) != 0)
		{
			// on ouvre le fichier
			sprintf (aucNameFile, "%s\\%s", pucPathName,
											sDevIODb[usCmpType].aucName);

   			pFile = fopen (aucNameFile, "rb");

   			if (pFile != NULL)
   			{
				// Apiric est limité en taille de noms
				if (strlen(sDevIODb[usCmpType].aucMemShrName) > DEVIO_LEN_SHR_MEM)
				{
					sDevIODb[usCmpType].aucMemShrName[DEVIO_LEN_SHR_MEM] = 0;
				}

	 			//PB taille ALLOC	*ppvAdr = MemShrAlloc(pszNameShrMemory,ulLenFile);
				sDevIODb[usCmpType].sMem.pVoid = MemAlloc (sDevIODb[usCmpType].usSizeofStruct);
	 			
	 			if (sDevIODb[usCmpType].sMem.pVoid)
	 			{  // On a notre pointeur
					// lecture de l'enregistrement
	       			fread ((PCHAR)sDevIODb[usCmpType].sMem.pVoid,
							1,
							sDevIODb[usCmpType].usSizeofStruct,
							pFile);
	 			}

   				fclose (pFile);
				pFile = NULL;

 				// calculer le nombre d'objets = nombre de structures dans le fichier.
      			sDevIODb[usCmpType].ulNumber = 1;
			}
			else
      		{
				// pas de fichier.....
				usError = DEVIO_ERROR_LOAD ;
				sDevIODb[usCmpType].ulNumber = 0;
			}
		}
	}

	// nettoyage du fichier des descriptions
	sprintf (aucNameFile, "%s\\%s", pucPathName,
									DEVIO_DB_FILE_DESCRIPTION);

	// ouverture pour lecture
	pFile = fopen (aucNameFile, "rb");
   	if (pFile != NULL)
   	{
		memset (&achDescription, 0, (NB_NULL_HANDLE * DEVIO_LEN_OBJECT_DESCRIPTION) + 1);

	    fread (achDescription,
				1,
				NB_NULL_HANDLE * DEVIO_LEN_OBJECT_DESCRIPTION,
				pFile);

		fclose (pFile);

		// ouverture pour ecrasement
		pFile = fopen (aucNameFile, "wb");
		fwrite (achDescription, 1, NB_NULL_HANDLE * DEVIO_LEN_OBJECT_DESCRIPTION, pFile);
		fclose (pFile);
	}



return (DEVIO_OK);
}


// enregistre N caractère dans le fichier spécifié
// CT 24/09/07: a partir d'une position
USHORT DevIOUnLoadFile(PCHAR pucPathName, USHORT usObjectType, PCHAR pcData, SIZE_T ulTailleFile, SIZE_T ulPosition, BOOL bEraseFile)
{
FILE     *pFile = NULL;
USHORT   usError = DEVIO_OK;
SIZE_T    ulTailleEcrite=0L;
SIZE_T    ulTaille;

	if (sDevIODb[usObjectType].bFileMapped)
		return DEVIO_OK; // Déjà fait par file mapping

	if ( !bEraseFile )
   		pFile = fopen(pucPathName,"r+b");
	if (pFile == NULL)
		pFile = fopen(pucPathName,"wb");

	if (pFile != NULL)
	{
		//JR 05/03/2008 on ecrit toujours à la position indiquée
		fseek (pFile, (long)ulPosition, SEEK_SET);
		do
		{
			// on écrit le fichier...
			if((ulTailleFile - ulTailleEcrite) >= DEVIO_MAX_FILE_LOAD )
			{
				// on peut y aller par paquet
	       		ulTaille = fwrite((pcData + ulTailleEcrite),
									1, DEVIO_MAX_FILE_LOAD, pFile) ;
			}
			else
			{
	       		ulTaille = fwrite((pcData + ulTailleEcrite),
									1, ulTailleFile - ulTailleEcrite, pFile) ;
			}
	       		
			if ( ulTaille >= 0 )
				ulTailleEcrite += (ULONG)(ulTaille);
		
		}while( ulTailleEcrite < ulTailleFile);
   	    
		fclose(pFile) ;
	}
    else
    {
		// fichier vide ?
		usError = DEVIO_ERROR_LOAD ;
	}

return(usError);
}

/******************************************************************************/
//									    									
// FONCTION:  DevIODbUnload()						 
//									    									
//   COMMENTAIRES:							    							
//	 cette fonctions permet de sauvegarder
//	 l'ensemble des entités de l'application          
//   sur disque
//
//   PARAMETRES:							     							
//
//	 pPathName : adresse du chemin et du nom du fichier.		     		
//
//   CODE DE RETOUR:							     	     				 
//
//    DEVIO_OK:       init effectué.					     				 
//
//    DEVIO_BAD_CONFIG:    probléme d'ouverture de fichiers.                
//
//
/******************************************************************************/
USHORT DevIODbUnLoad(PCHAR   pcPathName)				      
	{
   	USHORT   usError = DEVIO_OK;
   	UCHAR    aucNameFile[MAX_PATH+1] ;
   	ULONG    ulTailleFile;
	USHORT	 usCmpType = 0 ;
	CHAR	chNull[] = "\0";


   	// Chargement en mémoire IMAGE des structures :
	// - de description des protocoles :le protocole est implanté sur une carte avec les ports
	// pouvant être l'UC ou une RIC.
	// - de descriton des ports, station.........
	while(strcmp(sDevIODb[usCmpType].aucName,DEVIO_DB_NAME_CLOSE)!=0)
	{
		// attention, certain type n'ont pas de fichier dans la base:
		// TYPE_FICHIER par exemple.
		if(_stricmp(sDevIODb[usCmpType].aucName,DEVIO_DB_NO_NAME)!=0)
		{
			if (usCmpType == 0)
			{
				usCmpType += 1;
				continue;
			}
			if (!sDevIOInitialisation.bClearDB)
			{
				if (sDevIODb[usCmpType].bFileMapped)
				{
					if (sDevIODb[usCmpType].sMem.pVoid != 0)
						UnmapViewOfFile(sDevIODb[usCmpType].sMem.pVoid);
					if (sDevIODb[usCmpType].hFileMapping != 0)
					{
						CloseHandle(sDevIODb[usCmpType].hFileMapping);
						sDevIODb[usCmpType].hFileMapping = 0;
					}
					if (sDevIODb[usCmpType].hMappedFile != 0)
					{
						CloseHandle(sDevIODb[usCmpType].hMappedFile);
						sDevIODb[usCmpType].hMappedFile = 0;
					}
				}
				else if (sDevIOInitialisation.bPersistAutoConnectMask || sDevIODb[usCmpType].usType != DEVIO_EQUIPMENT)
				{
					// on ouvre le fichier
					sprintf(aucNameFile,"%s\\%s", pcPathName,
										sDevIODb[usCmpType].aucName);

   					ulTailleFile = (ULONG)(sDevIODb[usCmpType].ulNumber) *
									(ULONG)(sDevIODb[usCmpType].usSizeofStruct) ;

	   				usError = DevIOUnLoadFile(aucNameFile, usCmpType,
											(PCHAR)(sDevIODb[usCmpType].sMem.pVoid),
											ulTailleFile,
											0,TRUE);
				}
			}
			else
			{
				// on ouvre le fichier
				sprintf(aucNameFile,"%s\\%s", pcPathName,
									sDevIODb[usCmpType].aucName);

				// sauvegarde des fichiers elementaires d'une base vierge
				switch (sDevIODb[usCmpType].usType)
				{
				case DEVIO_BOARD:
				case DEVIO_CHANNEL_INTERFACE:
				case DEVIO_CHANNEL_PARAMETERS:
				case DEVIO_CHANNEL:
				case DEVIO_EQUIPMENT_INTERFACE:
					// sauvegarde du 1er enregistrement de l'entite
					ulTailleFile = (ULONG)(sDevIODb[usCmpType].usSizeofStruct);
					break;

				default:
					// pas d'entite dans le fichier
					ulTailleFile = 0;
					break;
				}

	   			usError = DevIOUnLoadFile (aucNameFile, usCmpType,
										(PCHAR)(sDevIODb[usCmpType].sMem.pVoid),
										ulTailleFile,
										0,TRUE);
			}
		}

	usCmpType += 1 ;
	}

	// lors de la destruction de la base, il faut aussi detruire certains fichers
	// qui ne sont pas gerer dans la memoire sDevIODb
	// et conserver une partie d'autres (dico, ...)
	if (sDevIOInitialisation.bClearDB)
	{
		// la compilation genere un dico dont les 5 1er enregistrements sont les entites null
		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_DICTIONNARY);
		DevIOUnLoadFile (aucNameFile, 0, (PCHAR)psDevIODico, NB_NULL_HANDLE * sizeof(_DEVIO_RECORD_DICTIONNARY), 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_INHIBITION);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_TRIGGER_CONNECTION);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_TRIGGER_READ);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_TASKLINK);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_CONTEXTLINK);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_GROUPLINK);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_HISTOLINK);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_EQLINK);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);

		sprintf (aucNameFile,"%s\\%s", pcPathName, DEVIO_DB_FILE_DATA_ALARM_INSTANCE);
		DevIOUnLoadFile (aucNameFile, 0, chNull, 0, 0,TRUE);
	}
	else
	{
		sprintf( aucNameFile, "%s\\%s", pcPathName, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );
   		ulTailleFile = sDevioAlarmInstance.ulNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE );
		DevIOUnLoadFile( aucNameFile, 0, (PCHAR)(sDevioAlarmInstance.psInstance), ulTailleFile, 0, TRUE );
	}

return(DEVIO_OK);
}


/******************************************************************************/
/**									    									
/** FONCTION:  GestionCle()						 
/**									    									
/**   COMMENTAIRES:							    							 
/**									     	    							 
/**	Cette fonction vérifie la présence de la clé dans le registre
/**	
/**	
/**   PARAMETRES:							     							 **/
/**									     	     							 **/
/**									     				     				 **/
/**   CODE DE RETOUR:							     	     				 **/
/**									     				     				 **/
/**									     				     				 **/
/******************************************************************************/

USHORT GestionCle(VOID)
{
USHORT usError = DEVIO_OK;

	// on fixe le nom du produit
	usError = SecureFixeNomProduit(NOM_PRODUIT);

	if (sDevIOInitialisation.achOpcService[0] != '\0')
	{
		SecureSilenceMB(TRUE);
	}

	if (usError == SECURE_OK)
	{
		// on vérifie l'état de sécurité
		usError = SecureVerifState();

		switch (usError) 
		{
		case SECURE_STATE_OK:
			// c'est OK
			usError = DEVIO_OK;
			break;
		case SECURE_STATE_DEMO :
			// On est en version de démo
			bVersionDemo = TRUE;
			usError = DEVIO_OK;
			if (sDevIOInitialisation.achOpcService[0] != '\0')
			{
				DevIOLogMsg("GestionCle", "DEMO mode incompatible with service mode. Stopping");
				usError = DEVIO_ILLEGAL;
			}
			break;
		case SECURE_STATE_NOT_OK :
			// L'installation n'a pas été faite correctement
			usError = DEVIO_ILLEGAL;
			break;
		default :
			usError = DEVIO_ILLEGAL;
			break;
		}
	}
	else
	{
		usError = DEVIO_NO_OK;
	}

return(usError);
}


/******************************************************************************/
/**									    									
/** FONCTION:  DEVIOArgument						 
/**									    									
/** COMMENTAIRES:							    							 
/** 
/** Cette fonction perment de récupérer les arguments de fonctionnement
/** anciennement passés à l'executable SERVEUR
/**									     	    							 
/**	
/**   PARAMETRES:							     							 **/
/**									     	     							 **/
/**									     				     				 **/
/**   CODE DE RETOUR:							     	     				 **/
/**									     				     				 **/
/******************************************************************************/
DEVIO_API VOID DevIOArgument(INT iArgc,CHAR	  *pcArgv[])
{
USHORT iCmp = 0 ;
USHORT usNbMaxServices	= 3 ; // par défaut trois services par protocole anticipés.
CHAR	pszNomProtocole[DEVIO_LEN_OBJECT_LONG_NAME+1];
BOOL	bArgumentBin = FALSE;
BOOL	bArgumentLog = FALSE;
CHAR	szBuffer[MAX_PATH+1];

	// Activer le watchdog par défaut. pas de retry
	sDevIOInitialisation.bWatchDogProcess = TRUE;
	sDevIOInitialisation.usRetryWatchDogProcess = 0;
	sDevIOInitialisation.ulDelayWatchDogProcess = 3600UL * 24UL;

	while(iCmp < iArgc )
	{
		if(strcmp(pcArgv[iCmp],"-S") == 0 )
		{	
			// On modifie le nombre de services empilables à un instant donné
			// pour toutes les queues protocoles
			sscanf(pcArgv[iCmp+1],"%hu",&usNbMaxServices);
			DevIOQuInterfaceEqActivityAll(usNbMaxServices);
			
			iCmp+=1;
		}

		if(strcmp(pcArgv[iCmp],"-s") == 0 )
		{	
			// On modifie le nombre de services empilables à un instant donné
			// pour un protocole
			sscanf(pcArgv[iCmp+1],"%hu",&usNbMaxServices);
			sscanf(pcArgv[iCmp+2],"%s",pszNomProtocole);
			
			DevIOQuInterfaceEqActivity(pszNomProtocole,usNbMaxServices);

			iCmp+=2;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_SNMP") == 0 )
		{
			// on ve veut pas activer la fonction SNMP
			sDevIOInitialisation.bSNMPInhibe = TRUE ;
		}
		if(_stricmp(pcArgv[iCmp],"-NO_OPC") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bOPCInhibe = TRUE ;
		}
		if(_stricmp(pcArgv[iCmp],"-CMD_TCPIP") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bInterpreteCmdTcpIp = TRUE ;
		}
		if(_stricmp(pcArgv[iCmp],"-NO_GROUP_OPC") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bOPCGroupInhibe = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_DDE") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bDDEInhibe = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_ARCHIVE") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bArchiveInhibe = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_INTERPRETER") == 0 )
		{
			// on ve veut pas activer la fonction d'interprétation des variables
			sDevIOInitialisation.bInterpreteInhibe = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_PERIODIC") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.bPeriodicInhibe = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-ALL_PERIODIC") == 0 )
		{
			// on ve veut pas activer la fonction OPC
			sDevIOInitialisation.ulPeriodicityRW =  atol(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}


		if(_stricmp(pcArgv[iCmp],"-CHRONO_RESOLUTION") == 0 )
		{
			// base de temps pour les chronos
			ulDevIOChronoResolution = atol(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-DB_SAVE") == 0 )
		{
			// base de temps pour les chronos
			 sDevIOInitialisation.ulPeriodicDbSaveSc= atol(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-ARCHIVE_XML") == 0 )
		{
			// choix de l'archivage en XML
			 sDevIOInitialisation.usArchiveXML = atoi(pcArgv[iCmp+1]);
 			iCmp += 1 ;

		}

		if(_stricmp(pcArgv[iCmp],"-SERVER") == 0 )
		{
			// modification du nom du serveur
			DevIOSetGetServerName(pcArgv[iCmp+1]);
 			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-SIMUL") == 0 )
		{
			// on est en mode simulation de la base : pas de contrôles sur les READ/WRITE et
			// INPUT-UTPUT
			sDevIOInitialisation.bSimulation = TRUE ;
		}

		if (_stricmp(pcArgv[iCmp], "-LR") == 0)
		{
			//pas de contrôles de changement de valeur, on force les MAJ DDE,OPC,... avec le dernier évenement reçu
			sDevIOInitialisation.bLastReadPushEven = TRUE;
			sDevIOInitialisation.bOPCWriteSameValue = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-WD") == 0 )
		{
			// surveillance des interfaces avec relance
			sDevIOInitialisation.bWatchDogProcess = TRUE ;
			sDevIOInitialisation.usRetryWatchDogProcess = (USHORT)atoi(pcArgv[iCmp+1]);

			if(sDevIOInitialisation.usRetryWatchDogProcess == 0)
			{
				// on veut relancer de manière infinie =>
				sDevIOInitialisation.usRetryWatchDogProcess = DEVIO_UNSIGNIFIANT_S ;
			}

			sDevIOInitialisation.ulDelayWatchDogProcess= atol(pcArgv[iCmp+2]);
			iCmp += 2 ;
		}

		if (_stricmp(pcArgv[iCmp], KEYCMD_RD_CLIENT) == 0)
		{
			// si l'annulation n'a pas ete demandee dans la ligne de commande
			// pour forcer le fonctionnement en secours (pour debug par exemple)
			if (sDevIOInitialisation.sRedundancy != (USHORT)DEVIO_RD_CANCEL)
			{
				sDevIOInitialisation.sRedundancy = (USHORT)atoi(pcArgv[iCmp+1]);
			}

			iCmp += 1 ;

			// a priori, le serveur est 1 principal (a confirmer par la lecture de la cle en base de registre)
			sDevIOInitialisation.cRedundancy = DEVIO_RD_CHAR_CLIENT_MAIN;
		}
		if (_stricmp(pcArgv[iCmp], KEYCMD_RD_SERVER) == 0)
		{
			// si l'annulation n'a pas ete demandee dans la ligne de commande
			// pour forcer le fonctionnement en secours (pour debug par exemple)
			if (sDevIOInitialisation.sRedundancy != (USHORT)DEVIO_RD_CANCEL)
			{
				sDevIOInitialisation.sRedundancy = (USHORT)atoi(pcArgv[iCmp+1]);
			}

			iCmp += 1 ;

			// a priori, le serveur est 1 secours (a confirmer par la lecture de la cle en base de registre)
			sDevIOInitialisation.cRedundancy = DEVIO_RD_CHAR_SERVER_BACKUP;
		}

		if(_stricmp(pcArgv[iCmp], KEYCMD_RD_HOST) == 0 )
		{
			strcpy (sDevIOInitialisation.achRDHostName, pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp], KEYCMD_RD_PORT) == 0 )
		{
			sDevIOInitialisation.iIpPortListen = atoi(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp], KEYCMD_RD_WD) == 0 )
		{
			sDevIOInitialisation.usRDWatchdogDevio = (USHORT)atoi(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp], KEYCMD_RD_SNMP) == 0 )
		{
			sDevIOInitialisation.bRDSNMP = TRUE;
		}

		if(_stricmp(pcArgv[iCmp], KEYCMD_RD_DBARCHIVE) == 0 )
		{
			sDevIOInitialisation.bRDArchiveMainDB = TRUE;
		}

		if (_stricmp (pcArgv[iCmp],"-NORECREG") == 0)
		{
			sDevIOInitialisation.bNoRegistryRecord = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-DBDELAY") == 0 )
		{
			sDevIOInitialisation.ulDBLoadDelay = (ULONG)(atoi(pcArgv[iCmp+1]) * 1000);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_TOTMIN") == 0 )
		{	
			// Les totalisateurs ne sont pas remontés toutes les minutes
			sDevIOInitialisation.bNoRefreshTotByMinute = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_ITPALLMIN") == 0 )
		{	
			// Les équations ne sont pas interprétées toutes les minutes
			sDevIOInitialisation.bNoItpAllEquByMinute = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-ITPALLSEC") == 0 )
		{	
			// Les équations ne sont pas interprétées toutes les minutes
			sDevIOInitialisation.bItpAllEquBySecond = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-PORTCMD") == 0 )
		{	
			// le port pour les commandes en ligne n'est pas par défaut
			 sDevIOInitialisation.iNumeroPortCmdInLineTCPIP = atoi(pcArgv[iCmp+1]);
 			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-CNXALL") == 0 )
		{	
			// Tous les équipements de type LD et ETHERNET Sont connectés automatiquement
			/// au lancement du serveur, avec les paramètres configurés (temps de surveillance et nombre de reprises)
			 sDevIOInitialisation.usAutoCnx = DEVIO_AUTOCNX_ALL;
		}

		if(_stricmp(pcArgv[iCmp],"-BIN") == 0 )
		{	
			// le port pour les commandes en ligne n'est pas par défaut
			DevIOSetGetBinPath(pcArgv[iCmp+1]);
			bArgumentBin = TRUE;
 			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-LONGNAME") == 0 )
		{	
			// on fonctionne en noms longs de type Equipement:bloc:data
			DevIOSetIdentityLongName(TRUE);
		}

		//Ajout CF 02/05/06
		if(_stricmp(pcArgv[iCmp],"-SINGLEWRITE") == 0 )
		{	
			// Toutes les données sont écrites de façon unitaire
			/// même si elles appartiennent à un bloc
			 sDevIOInitialisation.bSingleWrite = TRUE ;
		}

		if(_stricmp(pcArgv[iCmp],"-LOG") == 0 )
		{	
			//DevIOLog(TRUE,TRUE);
			bArgumentLog = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-LOGCNX") == 0 )
		{	
			sDevIOInitialisation.bLogCNX = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OLCNX") == 0 )
		{	
			sDevIOInitialisation.bLogCNX = TRUE;
			sDevIOInitialisation.bOldLogCNX = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_POLLING") == 0 )
		{	
			sDevIOInitialisation.bPollingInhibe = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_AUTOCNX") == 0 )
		{	
			sDevIOInitialisation.bNoAutomaticConnection = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-PACM") == 0 )
		{	
			sDevIOInitialisation.bPersistAutoConnectMask = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-MAC") == 0 )
		{	
			sDevIOInitialisation.usMonitorAutoConnect = atoi(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-IEFLUX") == 0 )
		{	
			sDevIOInitialisation.bControlFluxInterfaceEquipment = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-ITO") == 0 )
		{	
			sDevIOInitialisation.ulTimeOutInterface = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCSH") == 0 )
		{	
			// vision "short" des nom des E/S sous OPC : "EQ:E/S"
			//
			sDevIOInitialisation.bOPCShortName = TRUE;
		}
		if(_stricmp(pcArgv[iCmp],"-OPCLT") == 0 )
		{	
			// conversion "local time" pour OPC 
			//
			sDevIOInitialisation.bOPCLocalTime= TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCWH") == 0 )
		{	
			// temporisation des mise à jour des Histo vus sous OPC DA
			sDevIOInitialisation.ulOpcHistoWait= atol(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCSVAL") == 0 )
		{	
			// pour forcer l'écriture OPC des valeurs identiques d'une donnée 
			//
			sDevIOInitialisation.bOPCWriteSameValue= TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCIDX") == 0 )
		{	
			// temporisation des mise à jour des Histo vus sous OPC DA
			sDevIOInitialisation.usOPCIndex = atoi(pcArgv[iCmp+1]);
			iCmp += 1 ;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCPOL") == 0 )
		{	
			sDevIOInitialisation.bOPCPolling = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCQH") == 0 )
		{	
			sDevIOInitialisation.bQueuedHisto = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCFW") == 0 )
		{	
			// pour forcer l'écriture OPC des valeurs identiques d'une donnée 
			//
			sDevIOInitialisation.bOPCWriteSameValue= TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCNH") == 0 )
		{	
			sDevIOInitialisation.bOPCNoHisto = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCSF") == 0 )
		{	
			sDevIOInitialisation.bOPCStoreForward = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCLOG") == 0 )
		{
			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				sDevIOInitialisation.usOPCLogging = atoi(pcArgv[iCmp+1]);
				iCmp += 1;
			}
			else
				sDevIOInitialisation.usOPCLogging = 10; // Max log
		}

		if(_stricmp(pcArgv[iCmp],"-OPCSTOP") == 0 )
		{
			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
				sDevIOInitialisation.usOPCStop = atoi(pcArgv[++iCmp]);
			else
				sDevIOInitialisation.usOPCStop = 1;
		}

		if(_stricmp(pcArgv[iCmp],"-NO_UNK") == 0 )
		{	
			sDevIOInitialisation.bArchNoUnknown = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-1970") == 0 )
		{	
			// initialisation des dates à 1970
			sDevIOInitialisation.bInitDate1970 = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-CW") == 0 )
		{	
			// Surveillance de l'activité des "clients"  (OPC, DDE, SNMP, à travers un WATCHDOG)
			// pack 070320 : uniquement via OPC 
			sDevIOInitialisation.ulPeriodeClientWatchdog = atol(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-CWACT") == 0 )
		{	
			// Action en cas de perte du watchdog client :
			//  -4 arrêt de DevIO, -3 arrêt des interfaces, -2 déconnexion des équipements, -1 ne rien faire
			sDevIOInitialisation.isActionClientWatchdog = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-LOADALL") == 0 )
		{	
			// initialisation des dates à 1970
			sDevIOInitialisation.bLoadAll = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-PSTAT") == 0 )
		{	
			// initialisation des dates à 1970
			sDevIOInitialisation.bProcessStatistics = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-DBCLEAR") == 0 )
		{	
			// indique que l'on ne sauvegarde rien lors de la fermeture de la base
			// c'est a dire demarrer d'une base vierge
			sDevIOInitialisation.bClearDB = TRUE;
			// il faudra verifier que la base chargee est bien minimale !!!
		}

		if(_stricmp(pcArgv[iCmp],"-NOVARAUTO") == 0 )
		{	
			// indique que l'on cree automatiquement les variables automatiques attachees aux equipements
			// lors d'une autoconfiguration
			sDevIOInitialisation.bNoAutoCreateVar= TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-DBG") == 0 )
		{
			// trave visuel du process Redundancy
			sDevIOInitialisation.bVisual = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-EXCEL") == 0 )
		{
			// forçage archive EXCEL de tout !!
			sDevIOInitialisation.bForceExcel = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-CNXINACQALARM") == 0 )
			sDevIOInitialisation.bCnxInReadHistoAlarm = TRUE;

		if(_stricmp(pcArgv[iCmp],"-CNXINEQ") == 0 )
			sDevIOInitialisation.bCnxInOptEq = TRUE;

		if(_stricmp(pcArgv[iCmp],"-CNXOUTEQ") == 0 )
			sDevIOInitialisation.bCnxOutOptEq = TRUE;

		if(_stricmp(pcArgv[iCmp],"-IOCTRLALARM") == 0 )
		{
			sDevIOInitialisation.usIoctrlHistoAlarms = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-ACP") == 0 )
		{
			sDevIOInitialisation.ulAutoCNXPeriod = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-ACD") == 0 )
		{
			sDevIOInitialisation.ulAutoCNXDelay = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-ACM") == 0 )
		{
			sDevIOInitialisation.bAutoCNXMask = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-ACB") == 0 )
		{
			sDevIOInitialisation.bAutoCNXBeep = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-CNXCHANNEL") == 0 )
			sDevIOInitialisation.bCnxChannel = TRUE;

		if ( _stricmp(pcArgv[iCmp],"-ARCHIVE_LIFE") == 0 )
		{
			sDevIOInitialisation.ulArchiveLife = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}
		if(_stricmp(pcArgv[iCmp],"-OPCUASERVERMODULE") == 0 || _stricmp(pcArgv[iCmp],"-UASM") == 0 || _stricmp(pcArgv[iCmp],"-UAEVT") == 0 )
		{
			BOOL bEmptyPath = TRUE;

			if (_stricmp(pcArgv[iCmp],"-UAEVT") == 0)
				// OPC UA utilisé pour les événements
				sDevIOInitialisation.bOPCUAEvent = TRUE;
			else
				// OPC UA à la place de l'OPC Classic
				sDevIOInitialisation.bOPCUA = TRUE;

			if( sDevIOInitialisation.achOpcUaServerModule[0] != '\0')
				bEmptyPath = FALSE;

			if(iCmp+1 < iArgc)
			{
				if(pcArgv[iCmp+1][0] != '-')
				{
					// Emplacement et nom du module OPC UA Server (TechnilogOpcUAServer.exe)
					strcpy(sDevIOInitialisation.achOpcUaServerModule, pcArgv[iCmp+1]);
					iCmp += 1;
					bEmptyPath = FALSE;
				}
			}
			if(bEmptyPath)
			{
				CHAR	szBinPath[MAX_PATH+1];
				if(strlen(sDevIOInitialisation.pszRepBin))
					strcpy(szBinPath,sDevIOInitialisation.pszRepBin);
				else
					DevioSearchInRegistryDevIO("PATH_BIN",szBinPath);

				if(strlen(szBinPath))
				{
					strcpy(sDevIOInitialisation.achOpcUaServerModule, szBinPath);
					strcat(sDevIOInitialisation.achOpcUaServerModule, "\\DevIOOpcUAServer.exe");
				}
				else
					strcpy(sDevIOInitialisation.achOpcUaServerModule, "DevIOOpcUAServer.exe");
			}
		}

		if(_stricmp(pcArgv[iCmp],"-UAH") == 0 )
		{	
			// Sauvegarde des infos dans UPCUA pour le traitement des histos
			//
			sDevIOInitialisation.bOPCUAHisto= TRUE;
		}

		if(stricmp(pcArgv[iCmp],"-OPCDA") == 0 )
		{	
			// Sauvegarde des infos dans UPCUA pour le traitement des histos
			//
			sDevIOInitialisation.bOpcDA = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCUASERVERADD") == 0 || _stricmp(pcArgv[iCmp],"-UASA") == 0 )
		{	
			// Adresse du serveur OPC UA (nom Machine ou adresse IP)
			strcpy(sDevIOInitialisation.achOpcUaServerAddress, pcArgv[iCmp+1]);
			if (sDevIOInitialisation.iOpcUaServerIpPort == 0)
				sDevIOInitialisation.iOpcUaServerIpPort = 2525; // Valeur par défaut pour le port OPC UA
			sDevIOInitialisation.bOPCUA = TRUE;
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCUASERVERPORT") == 0 || _stricmp(pcArgv[iCmp],"-UASP") == 0 )
		{	
			// Port IP pour connecter le serveur OPC UA
			sDevIOInitialisation.iOpcUaServerIpPort = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-OPCSVC") == 0)
		{	
			// Nom du service pour enregistrement du serveur OPC. Positionné dynamiquement par DevIOSvc
			//    ou par DevAlarm (à faire)
			//  NE DOIT PAS ETRE FORCE DANS LA REGISTRY OU LA BASE
			strcpy(sDevIOInitialisation.achOpcService, pcArgv[iCmp+1]);
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-LERNE") == 0 )
		{	
			// le serveur est Frontal Lerne
			sDevIOInitialisation.bLerneFront=TRUE;
		}
		if (_stricmp(pcArgv[iCmp], "-RNB") == 0)
		{
			// autorise les Lecture de data unitaire sans bloc via IOCTRL
			sDevIOInitialisation.bReadNoBlockRealTime = TRUE;
		}

		if (_stricmp(pcArgv[iCmp], "-WSGEVT") == 0)
		{
			// autorise le positionnement automatique de la variable GRP_EVT à 12345 pour WIT.
			sDevIOInitialisation.bWitSetGrpEvt = TRUE;
		}

		if (_stricmp(pcArgv[iCmp], "-UBI") == 0)
		{
			// autorise le positionnement automatique de la variable GRP_EVT à 12345 pour WIT.
			sDevIOInitialisation.bUseIndexes = TRUE;
		}

		if(_stricmp(pcArgv[iCmp],"-ATXT") == 0)
		{
			if(_stricmp(pcArgv[iCmp+1],"D") == 0)
				sDevIOInitialisation.bArchTxtContainsDay = TRUE;
			else
				sDevIOInitialisation.bArchTxtContainsDay = FALSE;
			iCmp += 1;

			DevIOSetArchiveLife(atoi(pcArgv[iCmp+1]));
			iCmp += 1;
		}

		if(_stricmp(pcArgv[iCmp],"-TW") == 0 )
		{	
			// le serveur est Frontal Lerne
			sDevIOInitialisation.bThingworx = TRUE;

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				strcpy(sDevIOInitialisation.achThwxServerAddress, pcArgv[iCmp+1]);
				iCmp += 1;
				sDevIOInitialisation.iThwxServerIpPort = 80;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				sDevIOInitialisation.iThwxServerIpPort = atoi(pcArgv[iCmp+1]);
				iCmp += 1;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				strcpy(sDevIOInitialisation.achThwxServerModule, pcArgv[iCmp+1]);
				iCmp += 1;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				sDevIOInitialisation.bThwxEncryption = (_stricmp(pcArgv[iCmp+1], "yes") == 0 || _stricmp(pcArgv[iCmp+1], "1") == 0);
				iCmp += 1;
			}
		}


		if(_stricmp(pcArgv[iCmp],"-MQTT") == 0 )
		{	
			sDevIOInitialisation.bMQTT = TRUE;

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				strcpy(sDevIOInitialisation.achMqttServerAddress, pcArgv[iCmp+1]);
				iCmp += 1;
				sDevIOInitialisation.iMqttServerIpPort = 1883;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				sDevIOInitialisation.iMqttServerIpPort = atoi(pcArgv[iCmp+1]);
				iCmp += 1;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				strcpy(sDevIOInitialisation.achMqttServerModule, pcArgv[iCmp+1]);
				iCmp += 1;
			}

			if (iCmp + 1 < iArgc && pcArgv[iCmp + 1][0] != '-')
			{
				sDevIOInitialisation.bMqttWebsockets = (_stricmp(pcArgv[iCmp+1], "yes") == 0 || _stricmp(pcArgv[iCmp+1], "1") == 0);
				iCmp += 1;
			}

		}

		if(stricmp(pcArgv[iCmp],"-IOTHUB") == 0 )	
			sDevIOInitialisation.bIOTHUB = TRUE;

		if(stricmp(pcArgv[iCmp],"-LUA") == 0 )
			sDevIOInitialisation.bLUA = TRUE;

		if(stricmp(pcArgv[iCmp],"-EVTHUB") == 0 )	
			sDevIOInitialisation.bEVTHUB = TRUE;

		if(stricmp(pcArgv[iCmp],"-SIA") == 0 )	
			sDevIOInitialisation.bSIA = TRUE;

		if(stricmp(pcArgv[iCmp],"-DU") == 0)
		{	
			// surveillance de la place sur le disque local de la base de donnée (Disk Usage)
			// -DU 90 98
			// 90% du disque plein = log un message de WARNING
			// 98% du disque plein => arret du serveur sans enregistrement de la base + sans arret du module de redondance.
			sDevIOInitialisation.usWarningDisk = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
			sDevIOInitialisation.usCriticalDisk = atoi(pcArgv[iCmp+1]);
			iCmp += 1;
			if((sDevIOInitialisation.usCriticalDisk >= sDevIOInitialisation.usWarningDisk)&&(sDevIOInitialisation.usWarningDisk > 0))
				sDevIOInitialisation.bDiskUsage = TRUE;	
			sDevIOInitialisation.bStoppedByDiskUsage = FALSE;
		}

		iCmp+=1;
	}// fin de while argument

	if (bArgumentLog)
	{
		DevIOLog(TRUE,TRUE);
	}

	if (sDevIOInitialisation.bUseIndexes)
		DevIOLogMsg( "DevIOArgument", "***** Using EXPERIMENTAL FEATURE Database Index (-UBI) *****" );
	else
		DevIOLogMsg( "DevIOArgument", "NOT using Database Index (-UBI)" );

	DevIOInitOpcFunctions();

	// verif des parametres de redondance
	DevioRedundancyCheckParameters ();

	// Ajout CF 26/02/07
	// pour dll archive, fichier deviolog...
	if(!bArgumentBin && sDevIOInitialisation.pszRepBin[0] == '\0') // si argument -BIN est précisé, il reste prioritaire
	{
		if(DevioSearchInRegistryDevIO("PATH_BIN",szBuffer))
		{
			DevIOSetGetBinPath(szBuffer);
		}
	}

	DevIODiscoveryImportUpdateArguments(iArgc,pcArgv);

}


VOID DevIORestart(VOID)
{
//struct  s_ProcDeclare  *pListProcess;
//USHORT usCmp;

	// ED le 15/12/2007 : si l'argument -WD x y  est précisé, sur relance de DevIO, tout les exe présents dans le segment partagé
	// débuttant par le nom du serveur sont tués au préalable..
	if(sDevIOInitialisation.bWatchDogProcess)
	{
		//DevIOProcKill (pszDevIONameServeur, pszDevIONameServeur);
		DevIOProcKill (pszDevIONameServeur, "");
	}
}

USHORT DevIODeclareClient(_PDEVIO_CLIENT_HANDLE phDevIOClientHandle, BOOL bServer)
{
USHORT	usErreur= DEVIO_SYSTEM_ERROR;
UCHAR	auchPrefixeName[LENMNEMO+1];
UCHAR	pszDevIOClient[LENMNEMO+1];			 // boite de réception des requêtes application
UCHAR	pszDevIOClientEvenement[LENMNEMO+1]; // boite de réception des événements
DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..

	// initialisation OK....
	// on se déclare dans DEVIO, via APIRIC
	sprintf(auchPrefixeName,"%s",DEVIO_NAME_CLIENT);
	
	if(!bServer)
	{
		usErreur = ProcCreeDeclare(auchPrefixeName,pszDevIOClient);
	}
	else
	{
		// le 30/04/2003 : pour multi server
		//sprintf(pszDevIOClient,"%s_SRV",DEVIO_NAME_CLIENT);
		sprintf(pszDevIOClient,"%s%lx",DEVIO_NAME_CLIENT,DevIOGetCurrentPID());
		usErreur = DEVIO_OK ;
	}

	if(!usErreur)
	{
		// on crée une bôite par client pour recevoir les réponses READ, WRITE
		// les demandes sont gérées par priorités : les sorties sont prioritaires.
		
		//@@ED le 30 : pas utile cette boite ?
		usErreur = DEVIO_OK ;

		//usErreur = MbxCreate(pszDevIOClient,MBX_PRIO);

		if(usErreur)
		{
			usErreur = DEVIO_BAD_OBJECT ;
		}
		else
		{
			// on crée une bôite par client pour recevoir les événements
			// même terminaison que la première boite, établie dynamiquement.
			// e = event dans le nom

			//@@ED le 30/4/2003 : pour multi serveur
			//sprintf(pszDevIOClientEvenement,"%se%s",DEVIO_NAME_CLIENT,
			//							&pszDevIOClient[strlen(DEVIO_NAME_CLIENT)+1]);
			//sprintf(pszDevIOClientEvenement,"%se%s",pszDevIONameServeur,
			//							&pszDevIOClient[strlen(DEVIO_NAME_CLIENT)+1]);
			sprintf(pszDevIOClientEvenement,"E%s%lx",
									DEVIO_NAME_CLIENT,DevIOGetCurrentPID());
		
			// les événements sont chronologiques donc FIFO
			usErreur = MbxCreate(pszDevIOClientEvenement,MBX_FIFO);

			if(!usErreur)
			{
				// on enregistre le client dans la liste PARTAGEE pour les diffusion d'événements
				if(sDevIOClientList.usNumber < DEVIO_MAX_CLIENTS) 
				{
					strcpy(sDevIOClientList.sInformations[sDevIOClientList.usNumber].achName,
																	pszDevIOClient);
					strcpy(sDevIOClientList.sInformations[sDevIOClientList.usNumber].achEvent,
																	pszDevIOClientEvenement);

					// mémoriser notre handle client :
					*phDevIOClientHandle = sDevIOClient.hHandle = 
												sDevIOClientList.usNumber++ ;
					
					// démarrer le thread d'écoute événements pour le client.
					// Ecoute des événements protocoles et liaisons
					hDevIOThreadEvenements = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
									0, 
									DevIOThreadFctEventClient,
									NULL,				// paramètres du thread
									0,	
									&dwDevIOThreadEvenementID);
					DevIOLogMsg( "DevIODeclareClient", "DevIOCreateThread %u : %s", dwDevIOThreadEvenementID, "DevIOThreadFctEventClient" );

					if(hDevIOThreadEvenements)
					{
						// un thread en plus..
						sDevIOClient.usNumberOfThreads += 1 ;

						// creer le sémaphore INTERNE au client pour les READ / WRITE Synchrone
						// utiliser dans le thread de réception des événement (evenement.c)
						// et les READ/WRITE (readdata.c et writedata.c)
						// On crée le sémaphore de partage des accès multi applications clientes		
						// ouf on a créé tout pour ce noveau client, qui est heureux 
						// d'utiliser DEVIO !!!
						usErreur = DEVIO_OK ;
					}

				}
				else
				{
					// Trop de clients, les affaires marchent.........
					usErreur = DEVIO_TOO_SMALL ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_OBJECT ;
			}	
		}
	}
	else
	{
		usErreur = DEVIO_BAD_OBJECT ;
	}

return(usErreur);
}

//
//	Activer par le premier client de DEVIO, cette fonction crée l'ensemble des ressources
// SERVEUR : mamoire partagée pour la DB, thread chronomètres
//

USHORT DevIOServerFirstMemoryAndThread(VOID)
{
USHORT  usErreur = DEVIO_SYSTEM_ERROR ;
DWORD	dwDevIOThreadID;	// ID du thread .
HANDLE  hDevIOThread;		// Handle du thread 

	// ED le 15/12/2007 : si l'argument -WD x y est précisé, sur relance de DevIO, tout les exe présents dans le segment partagé
	// débuttant par le nom du serveur sont tués au préalable..
	DevIORestart();

	// déclaration du serveur (interne au premier client)
	usErreur = ProcDeclare2(pszDevIONameServeur, FALSE);
	DevIOLogMsg("DevIOServerFirstMemoryAndThread","ProcDeclare %s error = %u", pszDevIONameServeur, usErreur);

	// F.D 09/01/2003 : Si PROC_ALREADY, on considère que c'est bon
	// SI OK (il est possible que le process soit déjà déclaré)
	if((!usErreur) || (usErreur == PROC_ALREADY))
	{
		// boite aux lettres de réceptions des données non sollicité SERVEUR
					// les événements sont chronologiques donc FIFO
		usErreur = MbxCreate(pszDevIONameServeur,MBX_FIFO);
		DevIOLogMsg("DevIOServerFirstMemoryAndThread","MbxCreate %s error = %u", pszDevIONameServeur, usErreur);

		if(!usErreur)
		{
			// Thread écoute des requêtes émises vers le serveur
			hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
								0, 
								DevIOThreadFctReceptionServeur,
								NULL,				// paramètres du thread
								0,	
								&dwDevIOThreadID);
			DevIOLogMsg( "DevIOServerFirstMemoryAndThread", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadFctReceptionServeur" );

			if(hDevIOThread)
			{
				hHistoQueueEvent = CreateEvent( 0, FALSE, FALSE, 0 );
				if(hHistoQueueEvent != 0)
				{
					InitializeCriticalSection( &hmutHistoQueue );

					sDevIOInitialisation.hDevIOThreadHisto = DevIOCreateThread((LPSECURITY_ATTRIBUTES) NULL,
											0, 
											DevIOThreadHisto,
											NULL,				// paramètres du thread
											0,	
											&dwDevIOThreadID);
					DevIOLogMsg( "DevIOServerFirstMemoryAndThread", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadHisto" );

					// deux thread en plus..
					sDevIOClient.usNumberOfThreads += 2 ;
				}
			}
		}
	}
return(usErreur);
}

USHORT DevIOServerLastMemoryAndThread(VOID)
{
USHORT  usErreur = DEVIO_SYSTEM_ERROR ;
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread

	// calcul des totoalisateurs (RA et chronomètres
	// déclenchement des scrutations périodiques
	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						0, 
						DevIOThreadFctCyclique,
						NULL,				// paramètres du thread
						0,	
						&dwDevIOThreadID);
	DevIOLogMsg( "DevIOServerLastMemoryAndThread", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadFctCyclique" );

	if(hDevIOThread)
	{
		// un thread en plus..
		sDevIOClient.usNumberOfThreads += 1 ;

		// creation d'un 2eme thread de fonction cyclique indépendante du semaphore de la DB
		hDevIOThread = DevIOCreateThread ((LPSECURITY_ATTRIBUTES)NULL,
									 0,
									 DevIOThreadFctCyclique2,
									 NULL,			// paramètres du thread
									 0,
									 &dwDevIOThreadID);
		DevIOLogMsg( "DevIOServerLastMemoryAndThread", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadFctCyclique2" );

		if(hDevIOThread)
		{
			// un thread en plus.
			sDevIOClient.usNumberOfThreads += 1;

			usErreur = DEVIO_OK;
		}

	}

return(usErreur);
}

/******************************************************************************/
//									    									 
// FONCTION:  DevIOServerStartEvalDemo() 						    						 
//									    									 
//   COMMENTAIRES:							    							 
//
//  Lancement du calcul du temps restant en demo.
//									    									 
//   PARAMETRES:							    							 
//
//   phDevIOClient : handle du client créé
//									    									
//   CODE DE RETOUR:							    						
//
//	DEVIO_SYSTEM_ERROR : erreur lors de la création du thread
//	DEVIO_OK
//									    									
/******************************************************************************/
USHORT DevIOServerStartEvalDemo(_PDEVIO_CLIENT_HANDLE phDevIOClient)
{
USHORT  usErreur = DEVIO_SYSTEM_ERROR ;
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread

	// déclenchement du calcul du temps restant en demo
	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						0, 
						DevIOThreadEvalDemo,
						phDevIOClient,				// paramètres du thread
						0,	
						&dwDevIOThreadID);
	DevIOLogMsg( "DevIOServerStartEvalDemo", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadEvalDemo" );

	if(hDevIOThread)
	{
		// un thread en plus..
		sDevIOClient.usNumberOfThreads += 1 ;

		usErreur = DEVIO_OK ;

	}

return(usErreur);
}
/******************************************************************************/
//									    									 
// FONCTION:  DevIOServerStartDiskMonitoring() 						    						 
//									    									 
//   COMMENTAIRES:							    							 
//
//  Lancement de la surveillance de l'espace disque disponible.
//									    									 
//   PARAMETRES:							    							 
//
//   phDevIOClient : handle du client créé
//									    									
//   CODE DE RETOUR:							    						
//
//	DEVIO_SYSTEM_ERROR : erreur lors de la création du thread
//	DEVIO_OK
//									    									
/******************************************************************************/
USHORT DevIOServerStartDiskMonitoring(_PDEVIO_CLIENT_HANDLE phDevIOClient)
{
USHORT  usErreur = DEVIO_SYSTEM_ERROR ;
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread

	// déclenchement du calcul du temps restant en demo
	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
						0, 
						DevIOThreadDiskMonitoring,
						phDevIOClient,				// paramètres du thread
						0,	
						&dwDevIOThreadID);
	DevIOLogMsg( "DevIOServerStartDiskMonitoring", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadDiskMonitoring" );

	if(hDevIOThread)
	{
		// un thread en plus..
		sDevIOClient.usNumberOfThreads += 1 ;

		usErreur = DEVIO_OK ;

	}

return(usErreur);
}

DEVIO_API VOID DevIOAbortStart()
{
	if (sDevIOInitialisation.hDevIODelayEvent)
		SetEvent(sDevIOInitialisation.hDevIODelayEvent);
}


/*******************************************************************************
//
//	FONCTION:  MutexProjectOpen() 						    						 
//
//  COMMENTAIRES:							    							 
//  Ouverture du mutex du projet.
//  Si déjà ouvert, ne poursuit pas le démarrage du serveur
//
//  PARAMETRES:							    							 
//   pathBase : chemin de la base binaire
//
//  CODE DE RETOUR:							    						
//	 DEVIO_OK : création du sémaphore => poursuite chargement serveur
//	 DEVIO_ALREADY : sémaphore déjà ouvert ou erreur
//
//
*******************************************************************************/
HSYSSEM mutexProject = NULL;

USHORT MutexProjectOpen(PSZ pathBase)
{
CHAR mutexName[MAX_PATH];
BOOL notExist = FALSE;
USHORT index;
SECURITY_DESCRIPTOR sSecurityDescriptor;      
SECURITY_ATTRIBUTES sSecurityAttributs;
	
	sprintf(mutexName, "Global\\%s", pathBase);

	// mutex de la base: remplacement des \ non autorisés dans sémaphore
	// par des caractères non autorisés dans les noms de fichiers
	for(index = 7; index < strlen(mutexName); index++)
	{
		if (mutexName[index] == '\\')
			mutexName[index] = SEP_SEMAPHORE_PROJECT_BACKSLASH;
	}

	// Initialisation du descripteur de sécurité
	InitializeSecurityDescriptor( &sSecurityDescriptor, SECURITY_DESCRIPTOR_REVISION );      
	// Ajout d'une liste de contrôle d'accès nulle
	SetSecurityDescriptorDacl( &sSecurityDescriptor, TRUE, (PACL)NULL, FALSE );      
	
	// Positionnement du flag pour pouvoir hériter du handle
	sSecurityAttributs.bInheritHandle = TRUE;
	sSecurityAttributs.nLength = sizeof( SECURITY_ATTRIBUTES );
	sSecurityAttributs.lpSecurityDescriptor = &sSecurityDescriptor;

	mutexProject = CreateMutex(&sSecurityAttributs, FALSE, mutexName);

	if (mutexProject)
	{
		DevIOLogMsg("MutexProjectOpen", "Created DB project mutex %s", mutexName);

		if (WaitForSingleObject(mutexProject, 0) == WAIT_OBJECT_0)
		{
			DevIOLogMsg("MutexProjectOpen", "DB project mutex %s successfully acquired", mutexName);
			return DEVIO_OK;
		}
		else
		{
			DWORD dw = GetLastError();
			DevIOLogMsg("MutexProjectOpen", "ERROR %lu acquiring DB project mutex %s", dw, mutexName);
		}
	}
	else
	{
		DWORD dw = GetLastError();
		DevIOLogMsg("MutexProjectOpen", "ERROR %lu creating DB project mutex %s", dw, mutexName);
	}

return DEVIO_ALREADY;
}

VOID MutexProjectClose()
{
	if (mutexProject != NULL)
	{
		ReleaseMutex(mutexProject);

		if (CloseHandle(mutexProject))
			DevIOLogMsg("MutexProjectClose", "Close DB project mutex");
		else
		{
			DWORD dw = GetLastError();
			DevIOLogMsg( "MutexProjectClose", "ERROR %lu close DB project mutex", dw);
		}
	}
}


/******************************************************************************/
//									    									 
// FONCTION:  DevIOStart() 						    						 
//									    									 
//   COMMENTAIRES:							    							 
//
//  Chargement de la base en memoire pour le premier client. Pour les autres clients
//  OK si même base demandée.
//									    									 
//   PARAMETRES:							    							 
//
//   pszDataBase : adresse du chemin ou se trouve la base (les fichiers)
//   pszClientName : nom logique du client
//									    									
//   CODE DE RETOUR:							    						
//
//	DEVIO_BAD_PARAMETERS : base déja chargée, non identique à celle demandée
//									    									
/******************************************************************************/
DEVIO_API USHORT DevIOStart(PSZ pszDataBase,USHORT usInitialisationType,
							_PDEVIO_CLIENT_HANDLE phDevIOClient)
{
USHORT   usError = 0;
CHAR	aucDEVIONameFile[MAX_PATH];
OPCINIT sDevIoOPCInit;
DDEINIT sDevIoDDEInit;

_DEVIO_VALUE sValue;
_DEVIO_TIME  sTime;
ITPINIT sItpInitialisation;
CHAR   pszSem[MAX_PATH];
DWORD	dwDevIOThreadIDWatchDog;	// ID du thread 
HANDLE  hDevIOThreadWatchDog;		// Handle du thread
DWORD	dwDevIOThreadIDAutoCnx;
HANDLE	hDevIOThreadAutoCnx;
//UCHAR	ucIndex;
ULONG	ulCumul = 0;

	DevIOLogMsg("DevIOStart","DevIOStart");
	DevIOLogMsg("DevIOStart", "Starting DevIO version %d.%d-%s", sDevIOVersion.usVersion, sDevIOVersion.usRevision, sDevIOVersion.achPackNumber);
	DevIOLogMsg( "DevIOStart", "pszRepBin=%s", sDevIOInitialisation.pszRepBin );

	sDevIOInitialisation.hDevIODelayEvent = CreateEvent(0, FALSE, FALSE, 0);
	
	sDevIOInitialisation.usNbClients += 1 ;

   	if(sDevIOInitialisation.bLoad 
			&& (_stricmp(pszDataBase,sDevIOInitialisation.pszDataBase)==0) )
   	{
		// système déja configuré par une autre application cliente
		// On ouvre le sémaphore de partage des accès multi applications clientes		
//		usError =  DosOpenSem(&hDevIOAcces,DEVIO_HSEM_PUBLIC);
		usError = DEVIO_OK;

		if(usError)
			usError = DEVIO_SYSTEM_ERROR ;
		else
		{
			// bloquer les accès
//			usError = DosSemRequest(hDevIOAcces,DEVIO_WAIT_MUTEX_INFINI);
			usError = DEVIO_OK;
			
			if(!usError)
			{
				usError = DevIODeclareClient(phDevIOClient,FALSE);
				// libérer les accès
//				DosSemClear(hDevIOAcces);	
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR ;
			}
		}

   	}
	else if (sDevIOInitialisation.bLoad && (_stricmp(pszDataBase,
										sDevIOInitialisation.pszDataBase)!=0) )
	{        // L'init a déjà été effectuée par un autre client mais pas avec cette base : NOK !!
        usError = DEVIO_BAD_PARAMETERS;
	}
	else
   	{
		// ED pour Dll archives dynamiques
		sDevIOInitialisation.usDevIONumberOfDllArchives = 0 ;

		if(sDevIOInitialisation.ulPeriodeClientWatchdog == 0L)
			sDevIOInitialisation.ulPeriodeClientWatchdog = DEVIO_CLIENT_WATCHDOG_PERIOD;	// par défaut 10 secondes

		// On crée le sémaphore de partage des accès A la base de données.
		sDevIOInitialisation.dwServerPID = DevIOGetCurrentPID();
		sprintf( pszSem, "DB%s%x", DEVIO_HSEM_PUBLIC, (_DEVIO_CLIENT_HANDLE)sDevIOInitialisation.dwServerPID );
		usError = DosCreateSemGlobal( CSEM_PUBLIC, &hDevIOAccesDB, pszSem ); 

		// sémaphore de partage des accès multi applications clientes
		if(!usError && hDevIOAccesDB)
		{
			DevIOLogMsg( "DevIOStart", "Create global semaphore DevIO access DB \"%s\" PID= %lu/%x", pszSem, sDevIOInitialisation.dwServerPID, sDevIOInitialisation.dwServerPID );
			// libérer le sémaphore
			DosSemClear(hDevIOAccesDB);
		}


		// On crée le sémaphore de partage des accès EVENT A la base de données.
		sprintf(pszSem,"DBE%s%x",DEVIO_HSEM_PUBLIC,(_DEVIO_CLIENT_HANDLE)sDevIOInitialisation.dwServerPID );
		usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesDBEvent,pszSem);

		// sémaphore de partage des accès multi applications clientes
		if(!usError && hDevIOAccesDBEvent)
		{
			// libérer le sémaphore
			DosSemClear(hDevIOAccesDBEvent);
		}


		// On crée le sémaphore de partage des accès multi applications clientes
		sprintf(pszSem,"%s%x",DEVIO_HSEM_PUBLIC,(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());
//		usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAcces,pszSem); 
		usError = DEVIO_OK;

		// sémaphore de partage des accès multi applications clientes
		if(!usError /*&& hDevIOAcces*/)
		{
			// libérer le sémaphore
//			DosSemClear(hDevIOAcces);
			// bloquer les accès
//			DevIOLogMsg("DevIOStart","Sem Request");
//			DosSemRequest(hDevIOAcces,DEVIO_WAIT_MUTEX_INFINI);

			// Démarage du thread de réception des événements protocoles et liaisons.
			// Thread calcul des totalisateurs
			// Thread écoute événements
			/// Création des mémoires partagée :
			//			liste des clients application
			//			Data base mémoire. 
			DevIOLogMsg("DevIOStart","DevIOServerFirstMemoryAndThread");
			usError = DevIOServerFirstMemoryAndThread();
				
			if (usError == DEVIO_OK)
			{
				// gestion de la clé des licence
				usError = GestionCle();

				if (usError == DEVIO_OK)
				{
					// ouverture du mutex sur le projet
					usError = MutexProjectOpen(pszDataBase);
					if (usError == DEVIO_OK)
					{
					DevIOLogMsg("DevIOStart","DevioRedundancyStart");
					DevioRedundancyStart (pszDataBase, *phDevIOClient);
					
					DevIOLogMsg("DevIOStart","DevIODbLoad");

					if (sDevIOInitialisation.bClearDB == FALSE)
					{
						// verif si la base sur le secours n'est pas plus recente
						usError = DevioRedundancyCheckFileVersion( pszDataBase );

						// chargement d'une base normalement
						if( !usError )
							usError = DevIODbLoad( pszDataBase);
						else
							DevIOLogMsg( "DevIOStart", "Impossible to check DB integrity" );
					}
					else
					{
						// chargement d'une base vide
						usError = DevIODbLoadClear (pszDataBase);
					}

					if(!usError)
					{
						// delai d'attente avant chargement lancement de la base
						// (utile en redondance pour que les canaux soit liberes par l'autre serveur)
						if (sDevIOInitialisation.ulDBLoadDelay)
						{
							DevIOLogMsg ("DevIOStart","Delay before starting DB: %lu ms", sDevIOInitialisation.ulDBLoadDelay);
							if (WaitForSingleObject(sDevIOInitialisation.hDevIODelayEvent, sDevIOInitialisation.ulDBLoadDelay) == WAIT_OBJECT_0)
							{
								CloseHandle(sDevIOInitialisation.hDevIODelayEvent);
								sDevIOInitialisation.hDevIODelayEvent = 0;

								DevIOLogMsg( "DevIOStart", "Aborted by DevIOStop" );

								return DEVIO_TASK_STOP; // Stop demandé
							}

							CloseHandle(sDevIOInitialisation.hDevIODelayEvent);
							sDevIOInitialisation.hDevIODelayEvent = 0;
						}
						else
						{
							CloseHandle(sDevIOInitialisation.hDevIODelayEvent);
							sDevIOInitialisation.hDevIODelayEvent = 0;
						}

						// initialisation des zone de données des tableaux et structures et chaine (string)
						// ED le 22/03/2005 usError = DevIODbInitArray();
						usError = DEVIO_OK ;

						if(!usError)
						{
							// déclarer le client qui est le sreveur lui même.
							usError = DevIODeclareClient(phDevIOClient,TRUE);

							if(!usError)
							{
//								DevIOLogMsg("DevIOStart","Sem Clear");
								// libérer le sémaphore
//								DosSemClear(hDevIOAcces);

								if(!usError)
								{
									// ED 10/11/2007 version des tables, valide depuis le lancement du serveur et modifiée à chaque
									// auto configuration. Permet de valider les passports en retour des IC et IE
									sDevIOInitialisation.usDBVersion = DBSTATUS_BIN_LOADED ;

									// chargement du dictionnaire des correspondances
									// HANDLE (offset dans le dico) <-> Name <-> TypeObect <-> NumObject
									sprintf(aucDEVIONameFile,"%s\\%s",pszDataBase,DEVIO_DB_FILE_DICTIONNARY);
									usError = DevIODbLoadDictionnary(aucDEVIONameFile);

									if (!usError)
									{
										// sauvegarde des fichiers reels dans le cas d'une base vierge
										if (sDevIOInitialisation.bClearDB == TRUE)
										{
											usError = DevIODbUnLoad (pszDataBase);
										}
									}
									else
										DevIOLogMsg( "DevIOStart", "Error %u DevIODbLoadDictionnary", usError );

									if(!usError)
									{
										// initialisation du répertoire de sauvegarde des fichiers
										// de suivi des objects pour les contextes.
										sprintf(aucDEVIONameFile,"%s\\%s",pszDataBase,
																		  DEVIO_PATH_ARCHIVE_CONTEXT);

										DevIOSuiviContextStart(aucDEVIONameFile);

										if(!sDevIOInitialisation.bOPCInhibe && !sDevIOInitialisation.bOPCServerRunning)
										{
											// création du serveur OPC
											// nom du serveur
											//Modif CF 25/10/04
											sprintf(sDevIoOPCInit.achNomServeur,"%s.%s.%s",
															pszDevIONameServeur,pszDevIOOPCCommonName,
															VERSION_SERVEUROPC); // la version sera tjs 58 pour des raisons de comptatibilité
															//sDevIOVersion.usVersion,
															//sDevIOVersion.usRevision);
											// version crée à partir de la structure du fichier version.c
											sprintf(sDevIoOPCInit.achVersion,"%s.%s",
															pszDevIONameServeur,
															pszDevIOOPCCommonName);
											// Description = DEVIO + achVersion
											sprintf(sDevIoOPCInit.achDescription,"%s %s",sDevIOVersion.achName,sDevIoOPCInit.achVersion);

											// @@ a compléter
											sDevIoOPCInit.pFctEcrOPC = DevIoGetDataServerOPC ;
											sDevIoOPCInit.pFctSetPollingOpc = DevIoGetPollingServerOPC ;
											sDevIoOPCInit.pFctSetBoundOpc = DevIoGetBoundServerOPC ;

											// Ajout CF 30/05/07  pour forcer l'écriture OPC des valeurs identiques d'une donnée
											sDevIoOPCInit.bWriteSameValue = sDevIOInitialisation.bOPCWriteSameValue;

											sDevIoOPCInit.usGUIDIndex = sDevIOInitialisation.usOPCIndex;
											sDevIoOPCInit.bPolling = sDevIOInitialisation.bOPCPolling;
											sDevIoOPCInit.usOPCStop = sDevIOInitialisation.usOPCStop;
											sDevIoOPCInit.bQueuedHisto = sDevIOInitialisation.bQueuedHisto;
											sDevIoOPCInit.usLogging = sDevIOInitialisation.usOPCLogging;

											strncpy(sDevIoOPCInit.achPathBin, sDevIOInitialisation.pszRepBin, sizeof(sDevIoOPCInit.achPathBin)-1);

											strncpy(sDevIoOPCInit.achOpcService, sDevIOInitialisation.achOpcService, sizeof(sDevIoOPCInit.achOpcService)-1);
											sDevIoOPCInit.bOPCLocalTime = sDevIOInitialisation.bOPCLocalTime;
											strcpy(sDevIoOPCInit.achPathBase, pszDataBase);

											// OPC n'est pas inhibé (cf DevIoArgument -NO_OPC)
											DevIOLogMsg("DevIOStart","OPC");
											usError = OPCInitServer(sDevIoOPCInit);
											if (!usError)
											{
												sDevIOInitialisation.bOPCServerRunning = TRUE;
											}
										}
										else
										{
											// OPC Inhibé
											usError = DEVIO_OK;
										}

										//JR initialisation du manager pour s'interfacer avec l'agent DEVIOsnmp
										if(!sDevIOInitialisation.bSNMPInhibe)
										{
											if(!sDevIOInitialisation.bSNMPInit)
											{								
												DevIOLogMsg("DevIOStart","SNMP");												

												if(DevIOInitSNMP()==DEVIO_OK)
												sDevIOInitialisation.bSNMPInit = TRUE;
											}
										}

										if(!usError)
										{
											// démarrer le server DDE
											sprintf(sDevIoDDEInit.achNomServeur,"%s",
															pszDevIONameServeur);
											sprintf(sDevIoDDEInit.achTopic,"%s_%s",
																	sDevIOVersion.achName,"DDE");
											
											// @@ a compléter
											sDevIoDDEInit.pFctEcrDDE = NULL ;

											if(!sDevIOInitialisation.bDDEInhibe)
											{
												DevIOLogMsg("DevIOStart","DDE");												
												// DDE n'est pas inhibé (cf DevIoArgument -NO_DDE)
												usError = DDEInitServer(sDevIoDDEInit);
											}
											else
												// DDE Inhibé
												usError = DEVIO_OK;


											if(!usError)
											{
/* ED	le 11/04/2006 : pour pouvoir interprétée les valeurs par défauts électrique, lors de l'init DB */
												// initialisation de l'interpréteur de 
												// variables physiques, logiques,
												// compteurs et chronos
												sItpInitialisation.pItpFctGetValHandle =
															ItpGetValHandle ;
												sItpInitialisation.pItpFctGetValSymb =
															ItpGetValSymbole;
												sItpInitialisation.pItpFctSetValHandle =
															ItpSetValHandle ;
												sItpInitialisation.pItpFctSetValSymb = 
															ItpSetValSymbole;
												sItpInitialisation.pItpGetAlgoState = 
															DevIOGetEtatAlgo;

												DevIOLogMsg("DevIOStart","ITP");												
												usError = ItpInitialisation(sItpInitialisation);
												
												if( usError )
													DevIOLogMsg( "DevIOStart", "Error %u ItpInitialisation", usError );

												// Fonction spécifique à DevIO pour faire suivre 
												// les états et les horodatage dans les équations
												ItpSetFctStateHoro(DevIOItpStateHoro2Ope);

												// mémoriser la base en cours
												strcpy(sDevIOInitialisation.pszDataBase,pszDataBase);

												// charger les tables de liens utiles à DevIODbInitDefault (routage)
												DevIoInitlinkWithNoDB(pszDataBase);
			
												// Ok, initialisation des valeurs par défaut :
												// RAZ des Valeurs ?, START CYCLE ? 
												DevIOLogMsg("DevIOStart","Init Default");												
												DevIODbInitDefault(usInitialisationType); 

												// S.M. 05/01/2005
												// Initialisation des algo
												DevIOLogMsg("DevIOStart","Init Algos");												
												DevIOInitDefaultAlgo( pszDataBase, usInitialisationType, FALSE );

												// initialisation des liens inhibitions, contextes...
												DevIOLogMsg("DevIOStart","Init link With DB");												
												DevIoInitlinkWithDB(pszDataBase);

												// démarrer les fonctions cycliques..
												DevIOLogMsg("DevIOStart","Init Last Memory And Thread");												
												DevIOServerLastMemoryAndThread();

												// initialisation en cours		
												sDevIOInitialisation.bEndInitialisation = FALSE ;

												sValue.us = DEVIO_OK; // valeur de l'état
												// du serveur DEVIO, par défaut
												// déclarer la variable  DEVIO pour OPC
												// elle sert au statut du serveur
												DevIOGetTime(&sTime);

												// Création de l'environnement de Commande en ligne du serveur
												// les commandes en lignes sont acessibles à partir d'OPC DA 
												// ou à partir (V6.0) de TCP/IP socket...
												// (en V5.8 : à partir d'OPC DA)
												DevIOLogMsg("DevIOStart","Init InterpreteurCommandesEnLigne");												
												DevIOInitInterpreteurCommandesEnLigne();

												DevIOEndRegisterOPC(); // _CMD_LINE créé juste avant

												
												if(!sDevIOInitialisation.bOPCInhibe)
												{
													DevIOLogMsg("DevIOStart","OPC Start");												
													// OPC n'est pas inhibé (cf DevIoArgument -NO_OPC)
													usError = OPCStartServer();
													if (usError == OPC_ERR_LOAD) usError = DEVIO_ERROR_LOAD;
												}
												else
													usError = DEVIO_OK;

												if(!usError)
												{

													if(!sDevIOInitialisation.bDDEInhibe)
													{
														DevIOLogMsg("DevIOStart","DDE Start");												
													// DDE n'est pas inhibé (cf DevIoArgument -NO_DDE)
														usError = DDEStartServer(&DevIOIdThreadDDE);
													}
													else
														usError = DEVIO_OK;

													if(!usError)
													{
														// initialisation des contextes pour l'archivage
														// THREAD, CACHE MEOIRE..
														sprintf(aucDEVIONameFile,"%s\\%s",pszDataBase,
																						  DEVIO_PATH_ARCHIVE);

														// ED le 20/3/2006 : les archives peuvent être
														// initialiser par la fonctions SetGetArchivePath, avant de faire
														// un DevIoStart()...
														if(!strlen(pszRepertoireArchive))
														{
															// initialisation des archives TEXTE tabulés
															DevIOArchiveStart(aucDEVIONameFile);
														}
														else
														{
															// initialisation des archives TEXTE tabulés
															DevIOArchiveStart(pszRepertoireArchive);
														}
/* ED	le 11/04/2006 : pour pouvoir interprétée les valeurs par défauts électrique, lors de l'init DB

														// initialisation de l'interpréteur de 
														// variables physiques, logiques,
														// compteurs et chronos
														sItpInitialisation.pItpFctGetValHandle =
																	ItpGetValHandle ;
														sItpInitialisation.pItpFctGetValSymb =
																	ItpGetValSymbole;
														sItpInitialisation.pItpFctSetValHandle =
																	ItpSetValHandle ;
														sItpInitialisation.pItpFctSetValSymb = 
																	ItpSetValSymbole;
														sItpInitialisation.pItpGetAlgoState = 
																	DevIOGetEtatAlgo;

														usError = ItpInitialisation(sItpInitialisation);	
														// Fonction spécifique à DevIO pour faire suivre 
														// les états et les horodatage dans les équations
														ItpSetFctStateHoro(DevIOItpStateHoro2Ope);
*/
														if(!usError)
														{
															DevIOLogMsg("DevIOStart","Channel Start");												
															// initialisation des ports
															DevIOChannelInterfaceInitialisation(DEVIO_UNSIGNIFIANT); 
															
															DevIOLogMsg("DevIOStart","Interface Start");																									
															// initialisation des interfaces de dialogue éuipements
															DevIOEqInterfaceInitialisation(DEVIO_UNSIGNIFIANT);

															DevIOSendInitIncomingCall(DEVIO_UNSIGNIFIANT, DEVIO_UNSIGNIFIANT); 


															// ED le 28/5/2004 : surveillance des process lancés
															hDevIOThreadWatchDog = 
																DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
																				0, 
																				DevIOThreadWatchDogProcess,
																				NULL,				// paramètres du thread
																				0,	
																				&dwDevIOThreadIDWatchDog);
															DevIOLogMsg( "DevIOStart", "DevIOCreateThread %u : %s", dwDevIOThreadIDWatchDog, "DevIOThreadWatchDogProcess" );

															// on indique la fin d'initialisation :
															// les cycles peuvent démarrer
															sDevIOInitialisation.bEndInitialisation = TRUE;


															// un cycle d'interprétation de toutes les équations
															// sValue et sTime non utilisée
															DevIOLogMsg("DevIOStart","All equations");																									
															DevIOInterpreteAllEquations(
																				NULL,DEVIO_OK,
																				sTime,sValue);
															
															// on réalise les connexions logiques équipements
															// pour les équipements qui sont implicitement connectés physiquement
#ifndef _DEVIO_V6_
															DevIOLogMsg("DevIOStart","Connections");																									
															DevIOInitConnexionEquipement();
#endif

															// ED le 24/03/2005 : Auto Connexion des équipements... 
															// début de la fonction : les mécanismes restent à définir et finir..
															DevIOAutoConnection(sDevIOInitialisation.usAutoCnx);		

															hDevIOThreadAutoCnx = 
																DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
																				0, 
																				DevIOThreadAutoCnx,
																				NULL,				// paramètres du thread
																				0,	
																				&dwDevIOThreadIDAutoCnx);
															DevIOLogMsg( "DevIOStart", "DevIOCreateThread %u : %s", dwDevIOThreadIDAutoCnx, "dwDevIOThreadIDAutoCnx" );

															// CF le 01/02/2005 : surveillance du temps restant en demo
															if(bVersionDemo)
																// on est en version de demo
																DevIOServerStartEvalDemo(phDevIOClient);

															
															if(sDevIOInitialisation.bDiskUsage)
																DevIOServerStartDiskMonitoring(phDevIOClient);


															// ED 10/9/2007 Démarrage des services d'auto découverte, import et
															// auto configuration
															DevIODiscoveryImportUpdateStart(
																sDevIOInitialisation.pszRepBin,
																pszDataBase,usInitialisationType);
														}
															
													}
													else
														DevIOLogMsg( "DevIOStart", "Error %u DDEStartServer", usError );

												}
												else
													DevIOLogMsg( "DevIOStart", "Error %u OPCStartServer", usError );

											}
											else
												DevIOLogMsg( "DevIOStart", "Error %u DDEInitServer", usError );

										}
										else
										{
											// OPC non chargé !!
											DevIOLogMsg( "DevIOStart", "Error %u OPCInitServer", usError );
											usError = DEVIO_ERROR_LOAD ;
										}
										// interface chargées (ou non sur erreur..)
										sDevIOInitialisation.bLoad = TRUE ;
									}
								}
							}
							else
								DevIOLogMsg( "DevIOStart", "Error %u DevIODeclareClient", usError );

						}
					}
					else
						DevIOLogMsg( "DevIOStart", "Error %u DevIODbLoad/DevIODbLoadClear", usError );
				}
				}
				else // erreur de lecture de la clé de protection
				{
					DevIOLogMsg( "DevIOStart", "Error %u GestionCle", usError );
					usError = DEVIO_SYSTEM_ERROR ;
				}
			}
			else
				DevIOLogMsg( "DevIOStart", "Error %u DevIOServerFirstMemoryAndThread", usError );

		}
		else // erreur de création du sémaphoe de contrôle d'accès multi clients
		{
			usError = DEVIO_SYSTEM_ERROR ;
		}
	}

	DevIOLogMsg( "DevIOStart", "End of DevIOStart. Error = %u", usError );

return usError;
}

/******************************************************************************/
//									    									 
//   FONCTION: DEVIOEnd                                                      
//
//   COMMENTAIRES:  Commande d'arrêt de DEVIO
//					Libération des ressources si plus aucun utilisateurs
//					Suspension des interfaces
//					Arret des exécutables.
//
//   PARAMETRES:							  
//
//		hDevIOClient : handle du client qui s'arrête. Lui est fournit à la fonction
//						d'initialisation.
//
//   CODE DE RETOUR:							    						 
//
//
/******************************************************************************/
DEVIO_API USHORT	 DevIOStop(_DEVIO_CLIENT_HANDLE hDevIOClient)
{
	BOOL cleanStop = TRUE;
	return DevIOStop2(hDevIOClient, cleanStop, TRUE);
}

DEVIO_API USHORT	 DevIOStop2(_DEVIO_CLIENT_HANDLE hDevIOClient, BOOL cleanStop, BOOL stopOPC)
{
USHORT	  usError=DEVIO_ERROR_LOAD;
USHORT	 usCmpType = 0 ;
ULONG    ulNbreBlocs = 0 ;
USHORT	 usCmp, usFamillyNumber;
UCHAR	 aucParamFileName[MAX_PATH+1];

CHAR	achProcExt[MAX_PATH + 1];
CHAR	achRegPath[MAX_PATH + 1];
USHORT	usTaskCount;
S_TASK_LIST sTaskList[PROC_MAX]; // contient toutes les tâches

	if(sDevIOInitialisation.bLoad)
	{
		DevIOLogMsg("DevIOStop","");

		// Arret du client courant ;
		sDevIOClient.bStop = TRUE ;

		// un seul client ? donc arrêt total
        if(sDevIOInitialisation.usNbClients == 1 )
		{
			// le 01/03/2007 : on déconnecte tous les équipements éventuellement connectés..
			DevIODisconnectAllEq();

			// L'init devra être réeffectuée:
			sDevIOInitialisation.bEndInitialisation = FALSE ;
			sDevIOInitialisation.bLoad = FALSE;

			DevIOLogMsg("DevIOStop","event...");
			// arrêt de la prise en compte des événements.
			for(usFamillyNumber = DEVIO_NO_EVENT ; usFamillyNumber <= DEVIO_ALWAY_EVENT ; 
						usFamillyNumber++)
			{
				DevIOStopEvent(usFamillyNumber);
			}

            // liberation des semaphores et mutex pour requetes 

			// Emettre un message  de fin d'application aux protocoles
			// message de plus haute priorité : DevIOSuspend();

			// arrêt propres des interfaces
			sDevIOInitialisation.bWatchDogProcess = FALSE ; // plus de surveillance..

			DevIOLogMsg("DevIOStop","IE...");
			DevIOEqInterfaceStop (DEVIO_UNSIGNIFIANT);
			DevIOLogMsg("DevIOStop","IC...");
			DevIOCanalInterfaceStop (DEVIO_UNSIGNIFIANT);

			// arrêt du thread d'événement.
			DevIOLogMsg("DevIOStop","DevIOEventEnd...");
			DevIOEventEnd();

			sDevIOInitialisation.usNbClients -=1;

			// arret des services d'auto conf
			// CT 060608: deplacement ici, apres l'arret du thread de reception des events
			DevIOLogMsg("DevIOStop","DevIODiscoveryImportUpdateStop...");
			DevIODiscoveryImportUpdateStop ();

			// Supprimer les processus interfaces équipements et interfaces canaux
			DevIOLogMsg("DevIOStop","DevIOStopAllProcess...");
			DevIOStopAllProcess();

			// attendre l'arrêt des threads
	//		while(sDevIOClient.usNumberOfThreads) ;

			if ( sDevIOInitialisation.hDevIOThreadHisto )
			{
				ULONG lastHistoPending = 0;
				SetEvent( hHistoQueueEvent );
				while (	WaitForSingleObject( sDevIOInitialisation.hDevIOThreadHisto, 1000 ) == WAIT_TIMEOUT )
				{
					if (lastHistoPending != nbHistoInQueue)
					{
						DevIOLogMsg("DevIOStop", "Waiting historical thread (%lu historical data pending)...", nbHistoInQueue);
						lastHistoPending = nbHistoInQueue;
					}
				}
			}
			sDevIOInitialisation.bStopLifeMsgThread = TRUE;
			Sleep(1100);

			// Arrêt du Serveur OPC UA (si lancé)
			if(!sDevIOInitialisation.bOPCInhibe && stopOPC && sDevIOInitialisation.bOPCServerRunning)
			{
				OPCStopServer();
				sDevIOInitialisation.bOPCServerRunning = FALSE;
			}

			// tuer tous les process externes utilises par DevIO, mentionnes dans la registry
			sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOParameters");
			if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
			{
				if (strlen (achProcExt))
				{
					// recup de la liste des taches
					usTaskCount = DevioGetTaskList (sTaskList);

					if (usTaskCount)
					{
						DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
					}
				}
			}

			
			// la base est sauvegardee en entier (cf demarrage vide
			sDevIOInitialisation.bClearDB = FALSE;

			//ne pas sauvegarder la base si c'est le module de redondance qui arrete le DevIO
			if ((!sDevIOInitialisation.bRDServerBackupStop)&&(!sDevIOInitialisation.bStoppedByDiskUsage))
			{
				// sauvegarder la base pour les démarrage à chaud
				DevIOLogMsg("DevIOStop","DevIODbUnLoad...");
				usError = DevIODbUnLoad( sDevIOInitialisation.pszDataBase);
			}

			if ( psCnxHisto )
				MemFree( psCnxHisto );
			if ( psDevIoChannelCnx )
				MemFree( psDevIoChannelCnx );

			// fin des archives
			DevIOLogMsg("DevIOStop","DevioArchivesStop...");
			DevioArchivesStop ();

			// libérer la mémoire image.
			DevIOLogMsg("DevIOStop","DevIODbFree...");
			DevIODbFree();

			// arret pour le module de redondance
			// CT 060608: deplacement ici, apres le dechargement des DLL dynamique d'auto conf
			if (cleanStop)
			{
				DevIOLogMsg("DevIOStop", "DevioRedundancyStop...");
				DevioRedundancyStop();
			}
			else
			{
				DevIOLogMsg("DevIOStop", "No clean stop : DevioRedundancyStop skipped");
			}

			// fermeture du mutex sur le projet
			MutexProjectClose();

			// Se déenregistré d'APIRIC...
			DevIOLogMsg("DevIOStop","ProcEnd...");
			usError = ProcEnd();

			if(usError)
			{
				usError = DEVIO_SYSTEM_ERROR ;
			}

			// S'il y a des algorithmes
			if( G_usNbAlgo != 0 && G_psDevioAlgo )
			{
				// Liberation de ttes les dlls charges
				for( usCmp=0; usCmp<G_usNbAlgo; usCmp++ )
				{
					DevIOLogMsg("DevIOStop","Algo %s...",G_psDevioAlgo[usCmp].aucParamFileName);

					FreeLibrary( G_psDevioAlgo[usCmp].hIDDll );
					// Sauvegarde du fichier de paramètres
					sprintf(	aucParamFileName, "%s\\%s", 
								sDevIOInitialisation.pszDataBase,
								G_psDevioAlgo[usCmp].aucParamFileName );
									
					DevIOUnLoadFile(	aucParamFileName, 
										0,
										G_psDevioAlgo[usCmp].pvParamFile, 
										G_psDevioAlgo[usCmp].ulSize,
										0,TRUE);
				}

				// Libération de la liste des algos
				DevIOLogMsg("DevIOStop","MemFree(G_psDevioAlgo)...");
				MemFree(G_psDevioAlgo);
			}

		}
		else
		{
			// attendre l'arrêt des threads
	//		while(sDevIOClient.usNumberOfThreads) ;

			sDevIOInitialisation.usNbClients -=1;

			// Se déenregistré d'APIRIC...
			usError = ProcEnd();

			if(usError)
				usError = DEVIO_SYSTEM_ERROR ;
			else
				// on indique que DevIO reste actif car d'autres clients
				usError = DEVIO_BUSY ;
		}	
	}
	else if(!sDevIOInitialisation.bOPCInhibe && stopOPC && sDevIOInitialisation.bOPCServerRunning)
	{
		OPCStopServer();
		sDevIOInitialisation.bOPCServerRunning = FALSE;
	}

return usError;
}

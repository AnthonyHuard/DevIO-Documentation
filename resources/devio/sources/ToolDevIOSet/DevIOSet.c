/******************************************************************************/
//
// NOM DU FICHIER: DevIOSet.C			
//								
//   COMMENTAIRES:				
//
//   Fichier C de l'utilitaire permettant le forcage de données
//  
//	
//   DevIOSet.exe et DevIOEISet.exe communiquent par service MBX APIRIC.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			29/03/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"


#include "servren.h"
#include "serv.h"

#define MAX_CAR_VALUE 1024

// struture d'informations globales
typedef struct _sDevIoContext{
	UCHAR auchBase[MAX_PATH];
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucIEName[DEVIO_NAME_LAYER+1];		// nom de l'interface equipement de type DevIOIESet.exe
	_DEVIO_OBJECT_HANDLE hObjectHandle;
	UCHAR aucObjectName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR aucObjectAddress[3*DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR aucValue[MAX_CAR_VALUE+1];
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

DEVIO_CONTEXT sDevIoContext;						// context de la simulation.

#define DEVIO_SET_HANDLE	1
#define DEVIO_SET_NAME		2
#define DEVIO_SET_ADR		3

#define DEVIO_MAX_ENREG_DICO_LOAD	100000// nombre d'enregistrement du dictionnaire par FREAD

_PDEVIO_RECORD_DICTIONNARY psDevIODicoRecord ;
ULONG ulNumberOfObjects;


//!!!!!!!!!!! A mettre en phase avec API DEVIO......si évolution
_DEVIO_MEMORY sDevIODb[] = {
	{""}, // server informations : not in DB
	{DEVIO_DB_FILE_CHANNEL_INTERFACE,		"CHANNELEXE",		DEVIO_CHANNEL_INTERFACE,		sizeof(_DEVIO_CHANNEL_INTERFACE)},
	{DEVIO_DB_FILE_CHANNEL_PARAMETERS,	"CHANNELPARAM",	DEVIO_CHANNEL_PARAMETERS,		sizeof(_DEVIO_CHANNEL_PARAMETERS)},
	{DEVIO_DB_FILE_BOARD,				"BOARD",		DEVIO_BOARD,				sizeof(_DEVIO_BOARD)},
	{DEVIO_DB_FILE_CHANNEL,				"CHANNEL",		DEVIO_CHANNEL,				sizeof(_DEVIO_CHANNEL)},
	{DEVIO_DB_FILE_EQUIPMENT_INTERFACE,	"EQUIPTEXE",	DEVIO_EQUIPMENT_INTERFACE,	sizeof(_DEVIO_EQUIPMENT_INTERFACE)},
	{DEVIO_DB_FILE_EQUIPMENT,			"EQUIPMENT",	DEVIO_EQUIPMENT,			sizeof(_DEVIO_EQUIPMENT)},
	{DEVIO_FILE_BLOCSINGLE,				"BLOC",			DEVIO_BLOC,					sizeof(_DEVIO_BLOC)},
	{DEVIO_DB_FILE_DATA_BOOL,			"BOOL",			DEVIO_DATA_BOOL,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_BYTE,			"BYTE",			DEVIO_DATA_BYTE,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_UCHAR,			"UCHAR",		DEVIO_DATA_UCHAR,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_CHAR,			"CHAR",			DEVIO_DATA_CHAR,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_USHORT,			"USHORT",		DEVIO_DATA_USHORT,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_SHORT,			"SHORT",		DEVIO_DATA_SHORT,  			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_UINT,			"UINT",			DEVIO_DATA_UINT,  			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_INT,			"INT",			DEVIO_DATA_INT,  			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_ULONG,			"ULONG",		DEVIO_DATA_ULONG,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_LONG,			"LONG",			DEVIO_DATA_LONG,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_FLOAT,			"FLOAT",		DEVIO_DATA_FLOAT,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_DOUBLE,			"DOUBLE",		DEVIO_DATA_DOUBLE,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_ARRAY,			"ARRAY",		DEVIO_DATA_ARRAY,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_STRUCTURE,		"STRUCTURE",	DEVIO_DATA_STRUCTURE,		sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_STRING,			"STRING",		DEVIO_DATA_STRING,			sizeof(_DEVIO_DATA)},
	{DEVIO_DB_FILE_DATA_DAY_TIME,		"DAYTIME",		DEVIO_DATA_DAY_TIME,		sizeof(_DEVIO_DAY_TIME_DATA)},
	{DEVIO_DB_FILE_DATA_HISTORICAL,		"HISTO",		DEVIO_DATA_HISTORICAL,		sizeof(_DEVIO_DATA)},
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


/*DEVIO_API USHORT 	DevIOGetIdentity(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
						 _PDEVIO_ID psId) 
{
USHORT usErreur = DEVIO_NOT_FOUND;

	if(psDevIODicoRecord)
	{
		if((hDevIOHandle == DEVIO_NO_HANDLE )&& (pszName) )	
		{
			///on recherche par nom. Trouver le HANDLE
			// Intégrer ici une recherche par H-Coding
			for(hDevIOHandle = 0 ; hDevIOHandle < ulNumberOfObjects ; hDevIOHandle++)
			{
				if(stricmp(pszName,psDevIODicoRecord[hDevIOHandle].aucName) == 0 )
				{
					// on a trouvé
					usErreur = DEVIO_OK;
					break;
				}
			}

		}
		else if((hDevIOHandle > 0 ) && (hDevIOHandle < ulNumberOfObjects ) )
		{
			// le HANDLE pointe sur un objet
			usErreur = DEVIO_OK;
		}

		if(psId && !usErreur)
		{
			*psId = psDevIODicoRecord[hDevIOHandle] ;	// identité de l'objet
		}
	
		if((pszName)  && !usErreur )
		{
			strcpy(pszName,psDevIODicoRecord[hDevIOHandle].aucName);
		}
	}
	else
	{
		strcpy(psId->aucName,"???");
		if(psId)
		{
			psId->hObjectHandle = DEVIO_NO_HANDLE ;
			psId->usObjectNumber = DEVIO_UNSIGNIFIANT ;
			psId->usObjectType = DEVIO_UNSIGNIFIANT ;
		}
	}


return(usErreur);
}
*/


USHORT DevIODbLoadDictionnary(PSZ pszPathBD)
{
USHORT   usErreur = DEVIO_OK;
FILE     *pFile	  ;
INT      iNumRecord;
INT      iNbRecordTotal = 0  ;
UCHAR  aucPathFileDico[MAX_PATH+1];
	
	// on ouvre le fichier DICO DE DEVIO
   	sprintf(aucPathFileDico,"%s\\%s",pszPathBD,DEVIO_DB_FILE_DICTIONNARY);

	pFile = fopen(aucPathFileDico,"rb");

	if(pFile)
	{
		iNbRecordTotal = DEVIO_MAX_ENREG_DICO_LOAD ;
		// on alloue le pointeur
		psDevIODicoRecord = MemAlloc(sizeof(_DEVIO_RECORD_DICTIONNARY)
										* (ULONG)iNbRecordTotal);
	
	    do{
			// on lit le fichier...
	       	iNumRecord = fread(psDevIODicoRecord,
							sizeof(_DEVIO_RECORD_DICTIONNARY),
							DEVIO_MAX_ENREG_DICO_LOAD,pFile) ;
			
			if (iNumRecord == DEVIO_MAX_ENREG_DICO_LOAD )
	       		{						
					// on a lu le nombre demandé = > il y en a encore peut-être
					// incrémenter le pointeur sur le dico pour la lecture suivante
					// et allouer plus.
					iNbRecordTotal += DEVIO_MAX_ENREG_DICO_LOAD ;
				
					// on réalloue le pointeur
					psDevIODicoRecord = NULL ;
					//psDevIODicoRecord = MemShrRealloc(psDevIODicoRecord,usNbRecordTotal);

					if(psDevIODicoRecord)
					{
						psDevIODicoRecord += DEVIO_MAX_ENREG_DICO_LOAD ;
					}
					else
					{
						usErreur = DEVIO_ERROR_LOAD ;
						printf("\nError 3");
					}
		    	}

			}while( iNumRecord == DEVIO_MAX_ENREG_DICO_LOAD);
	
			ulNumberOfObjects = iNumRecord;

		fclose(pFile);
	}
	else
	{
		usErreur = DEVIO_ERROR_LOAD ;
	}
	
return(usErreur);
}

USHORT DevioSetGetAdr(_DEVIO_ID sId,PSZ pszAdrEq,PSZ pszAdrBloc,PSZ pszAdrES)
{
USHORT usErreur =DEVIO_OK;
UCHAR aucNameFile[MAX_PATH];
FILE     *pFileData	  ;
FILE     *pFileBloc	  ;
FILE     *pFileEq	  ;
_DEVIO_DATA sObject   ;
_DEVIO_EQUIPMENT sEq  ;
_DEVIO_BLOC		 sBloc;
INT iNumRecord;
	// ouvrir la base
	sprintf(aucNameFile,"%s\\%s",sDevIoContext.auchBase,sDevIODb[sId.usObjectType].aucName);

	switch(sId.usObjectType)
	{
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
		pFileData = fopen(aucNameFile,"rb");
		
		if(pFileData)
		{
			// se placer sur l'élément
			fseek(pFileData,sizeof(_DEVIO_DATA) * sId.usObjectNumber, SEEK_SET);
			// lecture de la description
			iNumRecord = fread(&sObject,sizeof(_DEVIO_DATA),1,pFileData);

			if(iNumRecord)
			{
				// adresse de l'entrée / sortie
				strcpy(pszAdrES,sObject.sHeaderIO.aucAddress);
				fclose(pFileData);

				// on a la description de l'objet : on regarde Si dans un bloc
				if(sObject.sHeaderIO.usBlocNumber != DEVIO_UNSIGNIFIANT)
				{
					sprintf(aucNameFile,"%s\\%s",sDevIoContext.auchBase,sDevIODb[DEVIO_BLOC].aucName);
					// l'objet appartient à un bloc
					// il faut trouver l'adresse du bloc
					pFileBloc = fopen(aucNameFile,"rb");
					
					if(pFileBloc)
					{
						// se placer sur l'élément
						fseek(pFileBloc,sizeof(_DEVIO_BLOC) * sObject.sHeaderIO.usBlocNumber, SEEK_SET);
						// lecture de la description
						iNumRecord = fread(&sBloc,sizeof(_DEVIO_BLOC),1,pFileBloc);

						if(iNumRecord)
						{
							strcpy(pszAdrBloc,sBloc.sHeaderIO.aucAddress);

						}	
					fclose(pFileBloc);					
					}

				}
				else
				{
					// pas d'adresse bloc
					strcpy(pszAdrBloc,"");
				}

				// on récupère l'adresse équipement.
				sprintf(aucNameFile,"%s\\%s",sDevIoContext.auchBase,sDevIODb[DEVIO_EQUIPMENT].aucName);
				// l'objet appartient à un bloc
				// il faut trouver l'adresse du bloc
				pFileEq = fopen(aucNameFile,"rb");
				
				if(pFileEq)
				{
					// se placer sur l'élément
					fseek(pFileEq,sizeof(_DEVIO_EQUIPMENT) * sObject.sHeaderIO.usEquipmentNumber, SEEK_SET);
					// lecture de la description
					iNumRecord = fread(&sEq,sizeof(_DEVIO_EQUIPMENT),1,pFileEq);

					if(iNumRecord)
					{
						strcpy(pszAdrEq,sEq.aucAddress);
						fclose(pFileEq);
					}	

				fclose(pFileEq);
				}					
			}
		}
		break;
	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

return(usErreur);
}

USHORT DevIoSet(USHORT usTypeId,
				CHAR aucObjectName[],
				_DEVIO_OBJECT_HANDLE hObjectHandle,
				CHAR aucObjectAddress[],
				CHAR aucValue[])
{
USHORT usErreur = DEVIO_OK;
_DEVIO_ID sId;
UCHAR auchAdrEq[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
UCHAR auchAdrBloc[DEVIO_LEN_ADDRESS+1];
UCHAR auchAdrES[DEVIO_LEN_ADDRESS+1];
DEVIO_SRV_READ sReadData;


	switch(usTypeId)
	{
	case DEVIO_SET_HANDLE :
		usErreur = DevIOGetIdentity(NULL, hObjectHandle,&sId) ;

		if(!usErreur)
		{
			// obtenir les adresses eq, bloc etE/S.
			usErreur = DevioSetGetAdr(sId,auchAdrEq,auchAdrBloc,auchAdrES);
		}
		break;
	case DEVIO_SET_NAME :
		usErreur = DevIOGetIdentity(aucObjectName,DEVIO_NO_HANDLE,&sId) ;
	
		if(!usErreur)
		{
			// obtenir les adresses eq, bloc etE/S.
			usErreur = DevioSetGetAdr(sId,auchAdrEq,auchAdrBloc,auchAdrES);
		}
		break;
	case DEVIO_SET_ADR :
		usErreur = DEVIO_NOT_SUPPORTED ;
		break;
	}

	if(!usErreur)
	{
		sReadData.sHeader.sStatus.usEquipment = DEVIO_OK;
		sReadData.sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		sReadData.sHeader.sStatus.usChannelInterface = DEVIO_OK;
		sReadData.sHeader.usAcces  = 0 ;
		sReadData.sHeader.usClientRid = 0 ;
		memset(&sReadData.sHeader.sPassport.sId,0,sizeof(sReadData.sHeader.sPassport.sId) );

		sReadData.hEquipmentHandle = 0 ;
		strcpy(sReadData.aucEquipmentAddress,auchAdrEq);
		strcpy(sReadData.aucEquipmentParameters,"");
		sReadData.hBlocHandle = 0 ;
		strcpy(sReadData.aucBlocAddress,auchAdrBloc);
		strcpy(sReadData.aucBlocParameters,"");
		sReadData.usBlocTypeIO = 
		sReadData.usNumberOfData = 1 ;
	
		// forcément une entree pour l'instant....
		sReadData.sObject[0].usTypeIO = 0 ;

		// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		// dans un premier temps seul les BOOL supportés.
		sReadData.sObject[0].usType = DEVIO_DATA_BOOL ;
		sReadData.sObject[0].sValue.b = atoi(aucValue);
		
		sReadData.sObject[0].usState = DEVIO_OK;		
		time(&sReadData.sObject[0].sTime.ulTimeT);
		// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		
		strcpy(sReadData.sObject[0].aucAddress,auchAdrES);

		usErreur = DevIOReqSend(sDevIoContext.aucIEName,DEVIO_RID_UNSOLLICITED_READ,
						&sReadData,sizeof(sReadData),DEVIO_PRIORITY_MIDLE_HIGHT);

	}

return(usErreur);
}



VOID main(INT Argc,CHAR *Argv[] )
{
USHORT usCmp =0 ;
USHORT usErreur = DEVIO_BAD_PARAMETERS; 
USHORT usTypeId;

	usErreur = ProcCreeDeclare("DSET",sDevIoContext.aucInternalName);

	if(!usErreur)
	{
		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-IE")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé et prefixé par X comme dans DevIOIESet.exe
				sprintf(sDevIoContext.aucIEName,"X%s",Argv[usCmp+1]);

				usErreur = MbxOpen(sDevIoContext.aucIEName);

				if(usErreur)
				{
					printf("\n Erreur : Interface <%s> non active...",sDevIoContext.aucIEName);
					exit(1);
				}

				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-H")==0)
			{
				// les interfaces reçoivent en argument le handle, pour information à positionner
				sDevIoContext.hObjectHandle = atoi(Argv[usCmp+1]);
				strcpy(sDevIoContext.aucValue,Argv[usCmp+2]);
				usTypeId = DEVIO_SET_HANDLE ;
				usCmp += 2 ;
			}

			if(stricmp(Argv[usCmp],"-N")==0)
			{
				// les interfaces reçoivent en argument le nom de l'information a positionner
				strcpy(sDevIoContext.aucObjectName,Argv[usCmp+1]);
				strcpy(sDevIoContext.aucValue,Argv[usCmp+2]);
				usTypeId = DEVIO_SET_NAME ;
				usCmp += 2 ;
			}

			if(stricmp(Argv[usCmp],"-@")==0)
			{
				// les interfaces reçoivent en argument l'adresse complète
				// de l'information "eq.bloc.e/s"
				strcpy(sDevIoContext.aucObjectAddress,Argv[usCmp+1]);
				strcpy(sDevIoContext.aucValue,Argv[usCmp+2]);
				usTypeId = DEVIO_SET_ADR ;
				usCmp += 2 ;
			}


			if(stricmp(Argv[usCmp],"-BASE")==0)
			{
				strcpy(sDevIoContext.auchBase,Argv[usCmp+1]);
				DevIODbLoadDictionnary(sDevIoContext.auchBase);
				usCmp += 1 ;
			}

		usCmp += 1 ;	
		}

		if(!usErreur)
		{
			// positionnement de la donnée
			usErreur = DevIoSet(usTypeId,
								sDevIoContext.aucObjectName,
								sDevIoContext.hObjectHandle,
								sDevIoContext.aucObjectAddress,
								sDevIoContext.aucValue);
		}
	}

	ProcEnd();
}
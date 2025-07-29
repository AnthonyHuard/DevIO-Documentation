//****************************************************************************
//
// NOM DU FICHIER: testconfiguration.c
//
//   COMMENTAIRES:
//
//	Fichiers exemple d'utilisation de l'API de Devio.
//
// test des fonctions de configuration : modification d'attributs en ligne
// changement de base à chaud, ajout / supression d'objects.
//
//   COMPILATION :	
//
//   LIBRAIRIE   :	
//
//	DevIOApi.Lib (DevIOApi.dll) servnt.lib (servnt.dll) nsecure.lib 
//	(nsecure.dll)
//
//   REFERENCES  :
//
// Technilog - Gif Sur Yvette -									27/11/2000
//	
//*****************************************************************************
#define INCL_BASE

#include <windows.h>	    
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>


#include "DevIO.h"
#include "DevIODBmanagement.h"


VOID TestConfiguration(VOID)
{
USHORT usErreur;
ULONG	ulStartTickCount;
ULONG	ulStopTickCount;
USHORT usChoix;
USHORT usCmp;
ULONG ulCmp;
USHORT usObjectType,usIOType;
ULONG  ulNumberOfDay ;
ULONG  ulNumberOfObject;
CHAR   pszArchivePath[MAX_PATH+1];
PSZ   pszGetArchivePath ;
PSZ   pszBoardName;
PSZ   pszInterfaceEquipmentName;
PSZ	  pszEquipmentName;
PSZ	  pszBlocName;
CHAR  pszBoard[DEVIO_LEN_OBJECT_NAME+1];
CHAR  pszEquipmentInterface[DEVIO_LEN_OBJECT_NAME+1];
CHAR  pszEquipment[DEVIO_LEN_OBJECT_NAME+1];
CHAR  pszBloc[DEVIO_LEN_OBJECT_NAME+1];
PCHAR acListOfObjectName;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_NAME+1];
CHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
USHORT usIoCrtl;
_DEVIO_ID sDevIOId;
_DEVIO_DB_INFOS sDevIOInfos;

	do{
		printf("\n\n\n Fonctions de configuration dynamique:");
		printf("\n -----------------------------------------");
		printf("\n 1  : Repertoire des archives		(DevIOSetGetArchivePath) ");
		printf("\n 2  : Duree de vie des archives	(DevIOSetArchiveLife)");

		printf("\n 10 : Liste d'objets");
		printf("\n 11 : Description d'objets");
		printf("\n 12 : Archivage d'objets");
		printf("\n 13 : Informations generales ");


		printf("\n\n 100 : (menu) Principal ->");
		
		printf("\n\n Choix :");
		scanf("%hu",&usChoix);

		switch(usChoix)
		{
		case 1 :
			printf("\n Repertoire des fichiers archive ('?' = Get)");
			scanf("%s",pszArchivePath);

			if(strcmp(pszArchivePath,"?")==0)
			{
				pszGetArchivePath = DevIOSetGetArchivePath(NULL);
			}
			else
			{
				pszGetArchivePath = DevIOSetGetArchivePath(pszArchivePath);
			}

			printf("\n Répertoire = (%s)",pszGetArchivePath);
			break;
		case 2 :
			printf("\n Duree de vie des fichiers archive en jours :");
			scanf("%u",&ulNumberOfDay);
			DevIOSetArchiveLife( ulNumberOfDay);
			break;
		case 10 :
			printf("\n Carte (0=toutes)					? ");
			scanf("%s",pszBoard);
			if(_stricmp(pszBoard,"0")==0)
				pszBoardName = 0 ;
			else
				pszBoardName = pszBoard;
			
			printf("\n Interface equipement (0=toutes)	? ");
			scanf("%s",pszEquipmentInterface);
			if(_stricmp(pszEquipmentInterface,"0")==0)
				pszInterfaceEquipmentName = 0 ;
			else
				pszInterfaceEquipmentName = pszEquipmentInterface;

			printf("\n Equipement (0=tous)				? ");
			scanf("%s",pszEquipment);
			if(_stricmp(pszEquipment,"0")==0)
				pszEquipmentName = 0 ;
			else
				pszEquipmentName = pszEquipment;

			printf("\n Bloc (0=tous)				? ");
			scanf("%s",pszBloc);
			if(_stricmp(pszBloc,"0")==0)
				pszBlocName = 0 ;
			else
				pszBlocName = pszBloc;

			printf("\n Type d'objets :");
			for(usCmp = 0 ; usCmp < DEVIO_MAX_OBJECTS ; usCmp++)
			{
				printf("\n %s	%u",DevIOObjectType2Text(usCmp),usCmp);

			}

			printf("\n Class d'objets :");
			for(usCmp = DEVIO_OBJECTS_ANALOG ; usCmp < DEVIO_MAX_OBJECTS_CLASS ; usCmp++)
			{
				printf("\n %s	%u",DevIOObjectType2Text(usCmp),usCmp);

			}

			printf("Tous = %u",DEVIO_MAX_OBJECTS);

			printf("\n ?:");
			scanf("%hu",&usObjectType);

			printf("\n Type d'IO (si non E/S = %u ",DEVIO_MAX_IOTYPE);
			for(usCmp = 0 ; usCmp < DEVIO_MAX_IOTYPE ; usCmp++)
			{
				printf("\n %s	%u",DevIOIoType2Text(usCmp),usCmp);

			}
			printf("\n ?:");
			scanf("%hu",&usIOType);


			ulStartTickCount = GetTickCount();
			usErreur = DevIoGetObjectList(pszBoardName,
							pszInterfaceEquipmentName,
							pszEquipmentName,pszBlocName,
							usObjectType,usIOType,
							&ulNumberOfObject,
							&acListOfObjectName);
			ulStopTickCount = GetTickCount();

			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Nombre d'objects : %lu \n",ulNumberOfObject);
			for(ulCmp = 0 ; ulCmp < ulNumberOfObject ; ulCmp++)
				printf("<%s> ",&acListOfObjectName[ulCmp * (DEVIO_LEN_OBJECT_NAME+1)]);
				
			break;
		case 11 :
			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
					
			}

			ulStartTickCount = GetTickCount();
			usErreur = DevIOGetDescription(pszObjectName,hDevIOHandle,
											pszDescription);	
			ulStopTickCount = GetTickCount();
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Description <%s>",pszDescription);
			break;
		case 12 :
			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
					
			}

			printf("\n controle :");
			printf("\n		DEVIO_START		%u",DEVIO_START);
			printf("\n		DEVIO_STOP		%u",DEVIO_STOP);
			printf("\n						");
			scanf("%hu",&usIoCrtl); 

			ulStartTickCount = GetTickCount();
			usErreur = DevIOArchive(pszObjectName,hDevIOHandle,usIoCrtl,&sDevIOId);	

			ulStopTickCount = GetTickCount();
			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			break;
		case 13 :
			usErreur = DevIoDBGetGeneralInfos(&sDevIOInfos);
			printf("\n La taille maximale d'une valeur est de %u octets ", sDevIOInfos.usMaxSizeArray);			
			break;

		}
	}while(usChoix != 100);
}
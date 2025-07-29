//****************************************************************************
//
// NOM DU FICHIER: testcommunication.c
//
//   COMMENTAIRES:
//
//	Fichiers exemple d'utilisation de l'API de Devio.
//
// test des fonctions de communication : connexion, déconnexion, lecture et
// écriture object de tout type, cycles..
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
// Technilog - Gif Sur Yvette -										27/11/2000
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

#define MAX_DATA_BUFFER_TEST 1024	// pour test des entités de type "buffer" = tableau, fichier...


ULONG ulCmpWrite;

extern BOOL bSuspendEvent ; // pour suspendre les affichages écrans des événement dans le thread

extern HANDLE	G_hMutexMsgEvt;

VOID DevIOScanfValue(CHAR pszObjectName[], _DEVIO_OBJECT_HANDLE hDevIOHandle,
						_PDEVIO_VALUE psValue)
{
USHORT usErreur;
CHAR   cByte;
USHORT usCmp;
_DEVIO_ID sDevIOId;
CHAR   pvDataTest[MAX_DATA_BUFFER_TEST+1];
FLOAT fValue;
DOUBLE dValue;

	usErreur = DevIOGetIdentity(pszObjectName,hDevIOHandle,&sDevIOId);

	if(!usErreur)
	{
		printf("\n TYPE : %s",DevIOObjectType2Text(sDevIOId.usObjectType));
		printf(" ?= ");

		switch(sDevIOId.usObjectType)
		{
			case DEVIO_BOARD :
			case DEVIO_CHANNEL :
			case DEVIO_EQUIPMENT_INTERFACE :
			case DEVIO_EQUIPMENT :
				// Statut 
				scanf("%hu",&psValue->us);
				break;
			case DEVIO_DATA_BOOL :
				scanf("%u",&psValue->b);
				break;
			case DEVIO_DATA_BYTE :
				scanf("%hhu",&psValue->by);
				break;
			case DEVIO_DATA_UCHAR :
				scanf("%hhu",&psValue->uc);
				break;
			case DEVIO_DATA_CHAR :
				scanf("%hhu",&psValue->uc);
				break;
			case DEVIO_DATA_USHORT : 
				scanf("%hu",&psValue->us);
				break;
			case DEVIO_DATA_SHORT :       
				scanf("%hu",&psValue->us);
				break;
			case DEVIO_DATA_UINT :
				scanf("%u",&psValue->ui);
				break;
			case DEVIO_DATA_INT :
				scanf("%u",&psValue->i);
				break;
			case DEVIO_DATA_ULONG :
				scanf("%lu",&psValue->ul);
				break;
			case DEVIO_DATA_LONG :
				scanf("%lu",&psValue->ul);
				break;
			case DEVIO_DATA_FLOAT :
				scanf("%e",&fValue);
				psValue->f = fValue;
				break;
			case DEVIO_DATA_DOUBLE :	
				scanf("%le",&dValue);
				psValue->d = dValue;
				break;
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRUCTURE :
			case DEVIO_DATA_STRING :
				// on veut la valeur : tester si l'appli a bien dimentionné.
				psValue->sBuffer.pvData = pvDataTest;
				printf(" (ARRAY/STRUCTURE/STRING[x]=CHAR= ) ");
				scanf("%hhu",&cByte);

				printf(" \n Length = ");
				scanf("%hu",&(psValue->sBuffer.usLength ))  ;	

				// copier les éléments du tableaux
				memset(pvDataTest,cByte,sizeof(pvDataTest));

				break;
			case DEVIO_DATA_PHYSICAL:
				scanf("%f",&fValue);
				psValue->d = (DOUBLE)fValue;
				usErreur = DEVIO_OK ;
				break ;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				scanf("%u",&psValue->b);
				usErreur = DEVIO_OK ;
				break ;
			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				{
					printf("\n %s= ",DevIOHour2Text(usCmp));
					scanf("%lf",&(psValue[usCmp].d));
				}
				usErreur = DEVIO_OK ;
				break ;
			default :
				psValue->ul = 0L;
				// on  ne peut pas écrire ce type d'object..
				usErreur = DEVIO_BAD_OBJECT ;
				break;
		}
	}
}


VOID TestCommunication(VOID)
{
USHORT usErreur ;
USHORT usChoix,usCmp,usOctet;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_NAME+1];
_DEVIO_OBJECT_HANDLE hDevIOHandle;
_DEVIO_ID sDevIOId;
_DEVIO_STATUS sDevIOStatus;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
USHORT usDevIOState;
USHORT usDevIOAcces;
CHAR   pszConnectionName[ DEVIO_LEN_OBJECT_NAME+1];
USHORT usDevIORetryNumber;
ULONG  ulDevIOSessionTime,ulDevIOInactivityDelay;
CHAR   pvDataTest[MAX_DATA_BUFFER_TEST+1];
ULONG  ulPeriodicity;
USHORT usIoCrtl;
ULONG	ulStartTickCount;
ULONG	ulStopTickCount;
_DEVIO_DAY_TIME_VALUE sDevIODayTime;
_DEVIO_FILE_ATTRIBUTS sFileAttributs;
_DEVIO_HISTORICAL_ATTRIBUTS sHistoAttributs;
_DEVIO_IOCTRL sIoCtrl;
_PDEVIO_FILE_ATTRIBUTS psFileAttributs;
_PDEVIO_HISTORICAL_ATTRIBUTS psHistoAttributs;
INT iReference;
CHAR cIoCtrlDataOut[MAX_DATA_BUFFER_TEST];
CHAR cIoCtrlDataIn[MAX_DATA_BUFFER_TEST];

	do{
		printf("\n\n\n Fonctions de communication:");
		printf("\n -------------------------------");
		printf("\n 0  : Affichage ou non des evenements");
		printf("\n 1  : DevIOConnect");
		printf("\n 2  : DevIODisConnect");
		printf("\n 3  : DevIORead");
		printf("\n 4  : DevIOWrite");
		printf("\n 5  : DevIOReadPeriodic");		
		printf("\n 7  : DevIOReadDayTime");
		printf("\n 8  : DevIOWriteDayTime...");
		printf("\n 9  : DevIOIoControl");
		printf("\n 10 : DevIOFile");
		printf("\n 11 : DevIOHistorical");
		printf("\n 100 : (menu) Principal ->");

		printf("\n\n Choix :");
		scanf("%hu",&usChoix);

		switch(usChoix)
		{
		case 0 :				
				// pour voir la main à l'affichage
				bSuspendEvent = !bSuspendEvent ;
				break;
		case 1 :
			printf("\n Connexion");

			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n							");
			scanf("%hu",&usDevIOAcces);
			printf("\n Nombre de tentatives de connexion : ");
			scanf("%hu",&usDevIORetryNumber);
			printf("\n Temps de session (en secondes, 0 = INFINI) : ");
			scanf("%u",&ulDevIOSessionTime);
			printf("\n Délai maximal d'inactivité (en secondes, 0 = INFINI) : ");
			scanf("%u",&ulDevIOInactivityDelay);

			ulStartTickCount = GetTickCount();
			usErreur = DevIOConnect(pszObjectName,hDevIOHandle,
								  usDevIOAcces,
								 usDevIORetryNumber,ulDevIOSessionTime,ulDevIOInactivityDelay,
								 &sDevIOStatus,&usDevIOState,&sDevIOTime,
								 &sDevIOId,
								 pszConnectionName);
			ulStopTickCount = GetTickCount();
			
			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));
			printf("\n CHANNEL  %s",pszConnectionName);

			break;
		case 2 :
			printf("\n Deconnexion");
			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n							");

			ulStartTickCount = GetTickCount();
			usErreur = DevIODisconnect(pszObjectName,hDevIOHandle,usDevIOAcces,
								 &sDevIOStatus,&usDevIOState,&sDevIOTime,
								 &sDevIOId,
								 pszConnectionName);
			ulStopTickCount = GetTickCount();
			
			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));
			printf("\n CHANNEL  %s",pszConnectionName);
			break;
		case 3 :
			printf("\n Lecture de données");
			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);

			// pour test, le buffer est pré-défini
			sDevIOValue.sBuffer.usLength = 0 ;
			sDevIOValue.sBuffer.pvData = pvDataTest;
			sDevIOValue.sBuffer.usLengthMax = sizeof(pvDataTest);

			ulStartTickCount = GetTickCount();
			usErreur = DevIORead(pszObjectName,hDevIOHandle,
								usDevIOAcces,&sDevIOValue,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));
			printf("\n Valeur %s",DevIOValue2Text(sDevIOId.usObjectType,sDevIOValue));
			break;
		case 4 :
			printf("\n Ecriture de données");
			printf("\n Handle de l'objet (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("%hu",&usDevIOAcces);

			// pour test, le buffer est pré-défini
			sDevIOValue.sBuffer.usLength = 0 ;
			sDevIOValue.sBuffer.pvData = pvDataTest;
			sDevIOValue.sBuffer.usLengthMax = sizeof(pvDataTest);

			// saisir la valeur
			DevIOScanfValue(pszObjectName,hDevIOHandle,&sDevIOValue);



			ulStartTickCount = GetTickCount();
			
//do{
			//@@ Prise du mutex de synchro
//			WaitForSingleObject( G_hMutexMsgEvt, INFINITE );

			usErreur = DevIOWrite(pszObjectName,hDevIOHandle,
								usDevIOAcces,&sDevIOValue,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			//@@ Relâche du mutex de synchro
//			ReleaseMutex( G_hMutexMsgEvt );
/*
			ulCmpWrite += 1 ;
			sDevIOValue.d += 1;
			ulStopTickCount = GetTickCount();
*/
			printf("\n CmpWrite %lu",ulCmpWrite);
			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);

			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));
			printf("\n Valeur %s",DevIOValue2Text(sDevIOId.usObjectType,sDevIOValue));

//}while(TRUE);

			break;
		case 5 :
			printf("\n Lecture periodique");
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

			if(usIoCrtl == DEVIO_START)
			{
				printf("\n période (milli secondes)");
				scanf("%lu",&ulPeriodicity); 
			}
			else
			{
				ulPeriodicity = 0L ; // non pris en compte dans le cas du STOP
			}



			ulStartTickCount = GetTickCount();
			usErreur= DevIOReadPeriodic(pszObjectName,hDevIOHandle,usIoCrtl,
										ulPeriodicity,&sDevIOId);
			ulStopTickCount = GetTickCount();


			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			break;

		case 7 :
			{
			printf("\n Lecture de l'horloge equipement");
			printf("\n Handle de l'objet horloge (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);

			ulStartTickCount = GetTickCount();
			usErreur = DevIOReadDayTime(pszObjectName,hDevIOHandle,
								usDevIOAcces,&sDevIODayTime,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n Free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));
			printf("\n\n DateTime TimeT			%lu",sDevIODayTime.sTime.ulTimeT) ; 
			printf("\n DateTime usDay			%lu",sDevIODayTime.usDay) ;
			printf("\n DateTime usMonth			%lu",sDevIODayTime.usMonth) ;
			printf("\n DateTime usYear			%lu",sDevIODayTime.usYear );
			printf("\n DateTime usHour			%lu",sDevIODayTime.usHour) ;
			printf("\n DateTime usMinute		%lu",sDevIODayTime.usMinute) ;
			printf("\n DateTime usSecond		%lu",sDevIODayTime.usSecond) ;
			printf("\n DateTime usNumDayInWeek	%lu",sDevIODayTime.usNumDayInWeek) ;
			printf("\n DateTime usNumWeekInYear %lu",sDevIODayTime.usNumWeekInYear) ;

			}
			break;
		case 8 :
			{
			printf("\n Mise à l'heure equipement");
			printf("\n Handle de l'objet horloge (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);

			printf("\n DateTime TimeT			");
			scanf("%lu",&sDevIODayTime.sTime.ulTimeT) ; 
			printf("\n DateTime usDay			");
			scanf("%hu",&sDevIODayTime.usDay) ;
			printf("\n DateTime usMonth			");
			scanf("%hu",&sDevIODayTime.usMonth) ;
			printf("\n DateTime usYear			");
			scanf("%hu",&sDevIODayTime.usYear );
			printf("\n DateTime usHour			");
			scanf("%hu",&sDevIODayTime.usHour) ;
			printf("\n DateTime usMinute		");
			scanf("%hu",&sDevIODayTime.usMinute) ;
			printf("\n DateTime usSecond		");
			scanf("%hu",&sDevIODayTime.usSecond) ;
			printf("\n DateTime usNumDayInWeek	");
			scanf("%hu",&sDevIODayTime.usNumDayInWeek) ;
			printf("\n DateTime usNumWeekInYear ");
			scanf("%hu",&sDevIODayTime.usNumWeekInYear) ;

			ulStartTickCount = GetTickCount();
			usErreur = DevIOWriteDayTime(pszObjectName,hDevIOHandle,
								usDevIOAcces,&sDevIODayTime,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n Free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));

			}
			break;
		case 9:
			{
			printf("\n IO Control");
			printf("\n Handle de l'équipement ou de l'interface d'echanges ou canux");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);

			printf("\n	IoCtrl Classe			:");
			scanf("\n%hu",&sIoCtrl.usClass);
			printf("\n	IoCtrl Fonction	in class		:");
			scanf("\n%hu",&sIoCtrl.usFunction);

			printf("\n	Longueur des donnees d'entree en caracteres	:");
			scanf("\n%u",&sIoCtrl.usInputLength);

			if(sIoCtrl.usInputLength > MAX_DATA_BUFFER_TEST)
				sIoCtrl.usInputLength = MAX_DATA_BUFFER_TEST;

			printf("\n  Donnees en entrees		N[octets] , octet =?:");
			scanf("%hu",&usOctet);
			sIoCtrl.pvInput = cIoCtrlDataIn;
			for(usCmp = 0 ; usCmp < sIoCtrl.usInputLength ; usCmp++)
				((PUCHAR)(sIoCtrl.pvInput))[usCmp] = (UCHAR)usOctet;

			printf("\n	Longueur des donnees de sortie en caracteres :");
			scanf("\n%hu",&sIoCtrl.usOutputLength);

			if(sIoCtrl.usOutputLength > MAX_DATA_BUFFER_TEST)
				sIoCtrl.usOutputLength = MAX_DATA_BUFFER_TEST;


			sIoCtrl.pvOutput = cIoCtrlDataOut;
			for(usCmp = 0 ; usCmp < sIoCtrl.usOutputLength ; usCmp++)
				((PUCHAR)(sIoCtrl.pvOutput))[usCmp] = (UCHAR)0;
		

			ulStartTickCount = GetTickCount();

			usErreur = DevIOIoControl(pszObjectName,hDevIOHandle,
								usDevIOAcces,&sIoCtrl,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n Free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));

			}
			break;
		case 10 :
			{
			printf("\n Transfert de fichiers");
			printf("\n Handle de l'objet fichier (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);


			ulStartTickCount = GetTickCount();

			printf("\n		References fichier en memoire = 0");
			printf("\n		References fichiers saisies   = 1");
			printf("\n -> ");
			scanf("\n%u",&iReference);

			switch(iReference)
			{
			case 0:
				psFileAttributs = NULL ;
				break;
			default:
				{
				printf("\n Chemin et nom du fichier local   : ");
				scanf("%s",sFileAttributs.aucDirFileSource);
				printf("\n  Référence du fichier équipement : ");
				scanf("%s",sFileAttributs.aucDirFileEquipment);
				printf("\n Opération : ");
				printf("\n		DEVIO_START			%u",DEVIO_START);
				printf("\n		DEVIO_STOP			%u",DEVIO_STOP);
				printf("\n		DEVIO_LOAD			%u",DEVIO_LOAD);
				printf("\n		DEVIO_UNLOAD		%u",DEVIO_UNLOAD);
				printf("\n		DEVIO_STATUS		%u",DEVIO_STATUS);
				printf("\n		DEVIO_DEL			%u",DEVIO_DEL);
				printf("\n		DEVIO_DIR			%u",DEVIO_DIR);
				printf("\n		DEVIO_CHGDIR		%u",DEVIO_CHGDIR);
				printf("\n      ou autre...");
				printf("\n -> ");
				sFileAttributs.usIoCtrl = 0 ;
				scanf("%u",&sFileAttributs.usIoCtrl);
				psFileAttributs = &sFileAttributs;
				}
			}

			usErreur = DevIOFile(pszObjectName,hDevIOHandle,
								usDevIOAcces,psFileAttributs,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));

			}
			break;
		case 11:
			{
			printf("\n Transfert d'historiques");
			printf("\n Handle de l'objet historiques (0=inconnu) : ");
			scanf("%u",&hDevIOHandle);
			
			if(!hDevIOHandle)
			{
				hDevIOHandle = DEVIO_NO_HANDLE;
				printf("\n Nom de l'objet     : ");
				scanf("%s",pszObjectName);
			}
			printf("\n Type d'accès ");
			printf("\n		DEVIO_SYNCHRONE		%u",DEVIO_SYNCHRONE);
			printf("\n		DEVIO_ASYNCHRONE,	%u",DEVIO_ASYNCHRONE);
			printf("\n		DEVIO_MEMORY		%u",DEVIO_MEMORY);
			printf("\n							");
			scanf("\n%hu",&usDevIOAcces);

			printf("\n		References historique en memoire = 0");
			printf("\n		References historique saisies    = 1");
			printf("\n -> ");
			scanf("\n%u",&iReference);

			switch(iReference)
			{
			case 0:
				psHistoAttributs = NULL ;
				break;
			default:
				{
				printf("\n Chemin et nom du fichier local des historiques  : ");
				scanf("%s",sHistoAttributs.aucDirFileSource);
				printf("\n  Référence des hhistoriques équipement : ");
				scanf("%s",sHistoAttributs.aucDirFileEquipment);
				printf("\n Opération : ");
				printf("\n		DEVIO_START			%u",DEVIO_START);
				printf("\n		DEVIO_STOP			%u",DEVIO_STOP);
				printf("\n		DEVIO_LOAD			%u",DEVIO_LOAD);
				printf("\n		DEVIO_UNLOAD		%u",DEVIO_UNLOAD);
				printf("\n		DEVIO_STATUS		%u",DEVIO_STATUS);
				printf("\n		DEVIO_DEL			%u",DEVIO_DEL);
				printf("\n		DEVIO_DIR			%u",DEVIO_DIR);
				printf("\n		DEVIO_CHGDIR		%u",DEVIO_CHGDIR);
				printf("\n      ou autre...");
				printf("\n -> ");
				sHistoAttributs.usIoCtrl = 0 ;
				scanf("%u",&sHistoAttributs.usIoCtrl);
				psHistoAttributs = &sHistoAttributs;
				}
			}

			ulStartTickCount = GetTickCount();

			usErreur = DevIOHistorical(pszObjectName,hDevIOHandle,
								usDevIOAcces,psHistoAttributs,
								&sDevIOStatus,&usDevIOState,&sDevIOTime,
								&sDevIOId);
			ulStopTickCount = GetTickCount();

			printf("\n Nom de l'objet: <%s> ",sDevIOId.aucName);
			printf("\n Handle de l'objet: <%lu> ",sDevIOId.hObjectHandle);
			printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),ulStopTickCount-ulStartTickCount);
			printf("\n Status %s",DevIOStructStatus2Text(sDevIOStatus));
			printf("\n free status %u",sDevIOStatus.iFreeCodification);
			printf("\n Etat   %s",DevIOState2Text(usDevIOState));

			}
			break;
		case 12 :
			{

			}
			break;
		case 13 :
			{

			}
			break;

		}


	}while(usChoix != 100);
}

/******************************************************************************/
//
// NOM DU FICHIER: grpcontextes.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de traitements des enregistrements des groupes de contextes
//   les groupes de contextes sont des enregisttrements d'E/S, variables, statuts 
//	 X secondes avant et Y secondes après front montant d'un "triger" = Entrée BOOL 
//	 ou une variable LOGIQUE.
//	
//	 les groupes de contextes sont des entités de type DEVIO_CONTEXT et les liens entre
//   Groupes et entités sont émorisés dans un fichier de type _DEVIO_OBJECT_LINK
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			9/07/2004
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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#define FILE_GPR_CONTEXT_EXTENSION "gpx"	// extension des fichiers groupes de contexte

CHAR pszRepRecordData[MAX_PATH+1]; // répertoire de sauvegarde des suivis


_DEVIO_CONTEXTLINK DevioLinkContextes;

typedef struct _DevIoArchiveContexte{
	time_t					ulEndTime;	
	CHAR					achFileName[MAX_PATH+1];
	FILE					*pfGroupeContexte;
	_PDEVIO_GROUP_CONTEXT	psGrpContext;
	PVOID					pNext;
}DEVIO_ARCHIVE_CONTEXTE,*PDEVIO_ARCHIVE_CONTEXTE;

typedef struct _DevIoInfoContexte{
	time_t	ulFileStartTime; // le suivi des information est tournant sur deux fichiers : chaque
							// "suivi" a une durée égale au maximum des "X" secondes avant trigger
							// de tout les groupes dans lesquels peut être insérée la variable.
	ULONG	ulFileTimeLife;
	FILE	*pfFileSuivi;	// le suivi est un fichier pour la "persistance" entre relance.
	USHORT	usFileNumber;	// le suivi est un flip/flop <InfoName>.<svN> avec N=0 ou 1
	PDEVIO_ARCHIVE_CONTEXTE psArchive;
}DEVIO_INFO_CONTEXTE,*PDEVIO_INFO_CONTEXTE;


DEVIO_API USHORT DevIoGetObjectExtension(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										 _DEVIO_CLIENT_HANDLE	hDevIOClient,
										 ULONG			ulReference,
										 PVOID			*ppvData,
										_PDEVIO_ID psDevIOId)
{
USHORT usErreur;
_DEVIO_PASSPORT sPassport;
_PDEVIO_EXTENSION psExtension ;

	usErreur =	DevIOGetPassport( pszName,hDevIOHandle,&sPassport) ;
	
	if(!usErreur)
	{
		if(psDevIOId)
		{
			// identité de l'object.
			*psDevIOId = sPassport.sId ;
		}
		
		// par défaut : extension non trouvée
		usErreur = DEVIO_NOT_FOUND ;

		// extension chainées sur l'objet
		psExtension = sPassport.sMem.psHeader->pExtension ;

		while( (psExtension) && usErreur)
		{
			// une extension appartient à une "application cliente", et une "utilisation"
			// repérée par une reference.
			if(((psExtension)->hDevIOClient == hDevIOClient) 
				&& ((psExtension)->ulReference == ulReference ) )
			{
				usErreur = DEVIO_OK ;
			}
			else
			{
				psExtension = psExtension->pNext ;
			}
		}

		if(usErreur)
			*ppvData = NULL;
		else
			*ppvData = psExtension->pData ;
	}

return(usErreur);
}

DEVIO_API USHORT DevIoSetObjectExtension(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										 _DEVIO_CLIENT_HANDLE	hDevIOClient,
										 ULONG			ulReference,
										 PVOID			pvData, 
										 _PDEVIO_ID psDevIOId)
{
USHORT usErreur;
_DEVIO_PASSPORT sPassport;
_PDEVIO_EXTENSION psLast,psExtension ;

	usErreur =	DevIOGetPassport( pszName,hDevIOHandle,&sPassport) ;
	
	if(!usErreur)
	{
		if(psDevIOId)
		{
			// identité de l'object.
			*psDevIOId = sPassport.sId ;
		}
		
		// par défaut possible
		usErreur = DEVIO_OK ;

		// extension chainées sur l'objet
		psLast = psExtension = sPassport.sMem.psHeader->pExtension ;

		while( (psExtension) )
		{
			// une extension appartient à une "application cliente", et une "utilisation"
			// repérée par une reference.
			if((psExtension->hDevIOClient == hDevIOClient) 
					&& (psExtension->ulReference == ulReference ) )
			{
				// cette extension de même référence pour ce même client existe déjà
				usErreur = DEVIO_ALREADY ;
				break;
			}
			else
			{
				// mémoriser la dernière extension de la liste
				psLast = psExtension ;
				// passer à la suivante
				psExtension = psExtension->pNext ;
			}
		}

		if(!usErreur)
		{
			// ok pas d'erreur donc on a blayé toutes les extensions et il n'y en a pas de
			// similaire => on ajoute à la fin de la liste

			// on alloue la structure extension
			psExtension = MemAlloc(sizeof(_DEVIO_EXTENSION) );
	
			if(psExtension)
			{
				psExtension->pNext = NULL ;
				psExtension->pData = pvData;
				psExtension->ulReference = ulReference ;
				psExtension->hDevIOClient = hDevIOClient  ;

				if(psLast )
				{
					// il y a au moins une extension
					psLast->pNext = psExtension;
				}
				else
				{
					sPassport.sMem.psHeader->pExtension = psExtension;
				}
			}
			else
			{
				// Pb allocation
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}

return(usErreur);
}


DEVIO_API USHORT DevIoFreeObjectExtension(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										 _DEVIO_CLIENT_HANDLE	hDevIOClient,
										 ULONG			ulReference,
										 _PDEVIO_ID psDevIOId)
{
USHORT usErreur;
_DEVIO_PASSPORT sPassport;
_PDEVIO_EXTENSION psExtension, psPrevious ;

	usErreur =	DevIOGetPassport( pszName,hDevIOHandle,&sPassport) ;
	
	if(!usErreur)
	{
		if(psDevIOId)
		{
			// identité de l'object.
			*psDevIOId = sPassport.sId ;
		}
		
		// par défaut : extension non trouvée
		usErreur = DEVIO_NOT_FOUND ;

		// extension chainées sur l'objet
		psPrevious = psExtension = sPassport.sMem.psHeader->pExtension ;

		while( (psExtension) && usErreur)
		{
			// une extension appartient à une "application cliente", et une "utilisation"
			// repérée par une reference.
			if(((psExtension)->hDevIOClient == hDevIOClient) 
				&& ((psExtension)->ulReference == ulReference ) )
			{
				usErreur = DEVIO_OK ;
			}
			else
			{
				// mémoriser la dernière extension de la liste
				psPrevious = psExtension ;
				psExtension = psExtension->pNext ;
			}
		}

		if(usErreur)
		{
			// assurer le chaînage...
			if(psPrevious == sPassport.sMem.psHeader->pExtension)
			{
				sPassport.sMem.psHeader->pExtension = psExtension->pNext ;
			}
			else
			{
				psPrevious->pNext = psExtension->pNext ;
			}

			MemFree(psExtension) ;
		}
	}

return(usErreur);
}

USHORT DevIoOpenFileRecordDataContexte(PSZ pszName,PDEVIO_INFO_CONTEXTE psContexte)
{
USHORT usErreur = DEVIO_OK;
time_t  ulTime;
struct stat sFileState0,sFileState1;
FILE *pFile0,*pFile1;
USHORT usNoFile;
CHAR pszFile[MAX_PATH+1];

	ulTime = time(0); // heure courante.

	memset(&sFileState0,0,sizeof(sFileState0)); // tout a 0, y compris les dates
	memset(&sFileState1,0,sizeof(sFileState1)); // tout a 0, y compris les dates

	// le fichier de suivi à une durée de vie de  psContexte->ulFileTimeLife
	// on ouvre le fichier sur disque pour la première fois ... 
	// Quel fichier doit-on ouvrir entre le X = 0 et le 1 <infoName>.<svX>

	// on ouvre les fichiers contextes sous le répertoires des suivis.
	// premier fichier tournant
	sprintf(pszFile,"%s\\%s.sv0",pszRepRecordData,pszName);

   	pFile0 = fopen(pszFile,"r+b");

   	if (pFile0 != NULL)
   	{
      	usNoFile	= _fileno(pFile0);
      	usErreur	= fstat(usNoFile,&sFileState0);

		// second fichier tournant
		// on ouvre les fichiers contextes sous le répertoires des suivis.
		sprintf(pszFile,"%s\\%s.sv1",pszRepRecordData,pszName);

		pFile1 = fopen(pszFile,"r+b");

   		if (pFile1 != NULL)
   		{
      		usNoFile	= _fileno(pFile1);
      		usErreur	= fstat(usNoFile,&sFileState1);
		}

		// comparaison des dates de création des fichiers
		if(sFileState1.st_ctime  > sFileState0.st_ctime)
		{
			// fichier 1 plus récent
			if((sFileState1.st_ctime + psContexte->ulFileTimeLife) > ulTime)
			{
				// le fichier 1 est le plus récent mais sa durée de vie est atteinte =>
				// on passe sur le 0 après sa RAS
				if(pFile0)
					fclose(pFile0);
				if(pFile1)
					fclose(pFile1);

				sprintf(pszFile,"%s\\%s.sv0",pszRepRecordData,pszName);
				
				// RAZ du fichier 0
   				pFile0 = fopen(pszFile,"w+b");

   				if (pFile0 != NULL)
   				{
					// fichier 0 en guise de suivi
					psContexte->usFileNumber = 0 ;
					psContexte->pfFileSuivi = pFile0;

					psContexte->ulFileStartTime = time(0) ; // création à cette heure
				}
			}
			else
			{
				// fichier 1 plus réecent mais pas encore en bout de durée de vie
				// => on l'utilise
				if(pFile0)
					fclose(pFile0);

				// fichier 1 en guise de suivi
				psContexte->usFileNumber = 1 ;
				psContexte->pfFileSuivi = pFile1;
				psContexte->ulFileStartTime = sFileState1.st_ctime ; // date de création
			}
		}
		else
		{
			// fichier 0 plus récent..
			if((sFileState0.st_ctime + psContexte->ulFileTimeLife) > ulTime)
			{
				// le fichier 0 est le plus récent mais sa durée de vie est atteinte =>
				// on passe sur le 1 après sa RAS
				if(pFile0)
					fclose(pFile0);
				if(pFile1)
					fclose(pFile1);

				sprintf(pszFile,"%s\\%s.sv1",pszRepRecordData,pszName);
				
				// RAZ du fichier 1
   				pFile1 = fopen(pszFile,"w+b");

   				if (pFile1 != NULL)
   				{
					// fichier 0 en guise de suivi
					psContexte->usFileNumber = 1 ;
					psContexte->pfFileSuivi = pFile1;

					psContexte->ulFileStartTime = time(0) ; // création à cette heure
				}
			}
			else
			{
				// fichier 0 plus réecent mais pas encore en bout de durée de vie
				// => on l'utilise
				if(pFile1)
					fclose(pFile1);

				// fichier 0 en guise de suivi
				psContexte->usFileNumber = 0 ;
				psContexte->pfFileSuivi = pFile0;
				psContexte->ulFileStartTime = sFileState0.st_ctime ; // date de création
			}
		}
	}
	else
	{
		// fichier 0 innexistant => pas de fichier 1 => on crée le fichier 0
		// RAZ du fichier 0
   		pFile0 = fopen(pszFile,"w+b");

   		if (pFile0 != NULL)
   		{
			// fichier 0 en guise de suivi
			psContexte->usFileNumber = 0 ;
			psContexte->pfFileSuivi = pFile0;

			psContexte->ulFileStartTime = time(0) ; // création à cette heure
		}
	}

return(usErreur);
}


USHORT DevIoGetFileRecordDataContexte(PSZ pszName,PDEVIO_INFO_CONTEXTE psContexte)
{
USHORT usErreur = DEVIO_OK;
CHAR pszFile[MAX_PATH+1];
time_t ulTime;

	// un fichier de "suivi" de contexte a normalement été créé pour cette information
	// on vérifie s'il est toujours d'actualité en fonction de sa dure de vie calculé en
	// fonction des X avant trigger... tout groupe confondu.
	time_t ullTime = 0;
	ulTime = time(&ullTime);
	
	if( (psContexte->ulFileStartTime + psContexte->ulFileTimeLife) < ulTime)
	{
		// durée de vie expirée, on commute de fichier
		fclose(psContexte->pfFileSuivi);

		// flip flop 0/1
		psContexte->usFileNumber = !psContexte->usFileNumber ;
		// 
		sprintf(pszFile,"%s\\%s.sv%u",pszRepRecordData,pszName,psContexte->usFileNumber);
		
		// on par de cet instant
		psContexte->ulFileStartTime = ulTime;

		psContexte->pfFileSuivi = fopen(pszFile,"w+b");

		if(psContexte->pfFileSuivi == NULL)
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	}

	// le fichier contexte ne change pas

return(usErreur);
}


USHORT DevIoRecordDataSuviContexte(PDEVIO_INFO_CONTEXTE psContexte,
							PUSHORT pusObjectState, _PDEVIO_TIME psTime, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_CONTEXT_RECORD sRecord;

	if(psContexte->pfFileSuivi)
	{
		// on enregistre les informations dans le suivi de contexte		
		sRecord.sTime = *psTime ;
		sRecord.sValue = *psValue;
		sRecord.usState = *pusObjectState;

		// écriture dans le fichier
		fwrite(&sRecord,sizeof(_DEVIO_CONTEXT_RECORD),1,psContexte->pfFileSuivi);
	}
	
return(usErreur);
}

USHORT DevIOFreeGroupeAfterYSeconds(PDEVIO_INFO_CONTEXTE psContexte)
{
USHORT usErreur=DEVIO_OK;	
PDEVIO_ARCHIVE_CONTEXTE  pArchive ,pBefore, pArchiveSuite ;
time_t ulTime;
CHAR pszNameFileExtension[MAX_PATH+1];

	// quelle heure
	time_t ullTime = 0;
	ulTime = time(&ullTime);

	// se positionner sur le dernier de la file (qui peut inexistant)
	pBefore = pArchive = psContexte->psArchive;

	while(pArchive)
	{
		if(pArchive->ulEndTime < ulTime)
		{
			// les Y secondes sont écoulées
			// le fichier de context est terminé !! bravo !!
			if(pBefore == psContexte->psArchive)
			{
				// c'est le premier élément
				psContexte->psArchive = pArchive->pNext ;
			}
			else
			{
				// on rechaîne
				pBefore->pNext = pArchive->pNext ;	
			}
			
			
			//@@ ED attention : la fermeture est propre au groupe et non pas à l'information
			// a voir dans le futur pour

			//DevIODbSetGroupContextStatut("", hGroupHandle,DEVIO_TASK_STOP);

			// plus rien à voire ! on ferme..
			//@@ ED attention : la fermeture est propre au groupe et non pas à l'information
			/// hors ici on est appelé dans le cadre d'une information.. a voit dans le futur
			fclose(pArchive->pfGroupeContexte);

			// on renome le fichier pour lui associer une extension qui indique que
			// l'enregistrement est fini
			sprintf(pszNameFileExtension,"%s.%s",pArchive->achFileName,
									FILE_GPR_CONTEXT_EXTENSION);
			rename(pArchive->achFileName,pszNameFileExtension);
			

			// pour passer à la suite, après libération
			pArchiveSuite = pArchive->pNext ;			
			// fini,
			MemFree(pArchive);

			pArchive = pArchiveSuite ;

		}
		else
		{
			pBefore = pArchive ;
			pArchive = pArchive->pNext ;
		}
	}

return(usErreur);
}


USHORT DevIORecordContextDuringYSeconds(PSZ pszObjectName,
										_DEVIO_OBJECT_HANDLE hObjectHandle,
										USHORT usDevioOjectType,
										_DEVIO_TIME  sTime,
										_DEVIO_VALUE sValue,
										USHORT		 usDevIoState)
{
USHORT usErreur=DEVIO_OK;	
_DEVIO_ID sDevIOId;
PDEVIO_INFO_CONTEXTE psContexte;
PDEVIO_ARCHIVE_CONTEXTE  pArchive;

	// informations sur le fichier de suivi en cours
	usErreur = DevIoGetObjectExtension(NULL,hObjectHandle,
									DEVIO_UNSIGNIFIANT_S, // pour le serveur = pas de client
									DEVIO_REFERENCE_EXTENSION_CONTEXTE,
									&psContexte, &sDevIOId);
	if(!usErreur)
	{
		// y-a-il un groupe actif intégrant cet object.
		pArchive = psContexte->psArchive ;

		while(pArchive)
		{
			if(pArchive->ulEndTime >= sTime.ulTimeT)
			{
				fprintf(pArchive->pfGroupeContexte,"Y_RECORD=%s,%lu,%llu,%u,%s,%u\n",
													pszObjectName,hObjectHandle,
													sTime.ulTimeT,sTime.usMs,
													DevIOValue2Text(usDevioOjectType,sValue),
													usDevIoState);
				fflush(pArchive->pfGroupeContexte);
				// groupe suivant actif
				pArchive = pArchive->pNext ;
			}
			else
			{
				// ce groupe est enregistré..
				pArchive = pArchive->pNext ;
			}
		}

		DevIOFreeGroupeAfterYSeconds(psContexte);
	}

return(usErreur);
}


// les données sont enregistrées dans un buffer tournant, appelé "suivi", établi par information
USHORT DevIODataForContext(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							PUSHORT pusObjectState, _PDEVIO_TIME psTime, _PDEVIO_VALUE psValue)
{
USHORT usErreur ;
PDEVIO_INFO_CONTEXTE psContexte;
_DEVIO_ID sDevIOId;

	// utiliser le fichier "suivi" associé au contexte de l'information = <InfoName>.<svN> 
	// avec N=0 ou 1 pour assurer l'enregistrement tournant sur flip/flop sur deux fichiers.
	// le fichier reste ouvert tant que sa durée de vie permet son utilisation : le HANDLE
	// du fichier est mémorisé pour héviter les open, seek, close... un fichier "suivi" est associé 
	// par information soumise à un éventuel "contexte"
		
	// le serveur utilise les extensions de structures de la base pour associé les informations 
	// sur le contexte de sauvegarde de la variable
	usErreur = DevIoGetObjectExtension( pszName,hDevIOHandle,
										 DEVIO_UNSIGNIFIANT_S, // pour le serveur = pas de client
										 DEVIO_REFERENCE_EXTENSION_CONTEXTE,
										&psContexte, &sDevIOId);

	if(!usErreur)
	{
		// on récupère le handle du fichier suivi tournant associé à la sauvegarde de contexte.
		usErreur =  DevIoGetFileRecordDataContexte(sDevIOId.aucName,psContexte);
	
		if(!usErreur)
		{
		// le fichier suivi est cré ou réouvert.
		// On enregistre la donnée à la fin du fichier
		usErreur = DevIoRecordDataSuviContexte(psContexte, pusObjectState, psTime, psValue );

		if(!usErreur)
			{
			// pour les groupes actifs, on enregistre dans les fichiers d'archives associé au groupe
			DevIORecordContextDuringYSeconds(pszName,hDevIOHandle,
											sDevIOId.usObjectType,
											*psTime,
											*psValue,
											*pusObjectState);
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}

return(usErreur);
}

USHORT DevIOOpenContextData(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle)
{
USHORT usErreur ;
PDEVIO_INFO_CONTEXTE psContexte;
_DEVIO_ID sDevIOId;
ULONG ulCmp;
DEVIO_OBJECT_NUMBER usGrpNumber;

	// utiliser le fichier "suivi" associé au contexte de l'information = <InfoName>.<svN> 
	// avec N=0 ou 1 pour assurer l'enregistrement tournant sur flip/flop sur deux fichiers.
	// le fichier reste ouvert tant que sa durée de vie permet son utilisation : le HANDLE
	// du fichier est mémorisé pour héviter les open, seek, close... un fichier "suivi" est associé 
	// par information soumise à un éventuel "contexte"
		
	// l'information n'a pas encore été enregistrée dans le "suivi", depuis
	// le lancement du serveur.
	psContexte = MemAlloc(sizeof(DEVIO_INFO_CONTEXTE));

	if(psContexte)
	{
		// on crée l'extension associé au suivi de la donnée.
		usErreur = DevIoSetObjectExtension(pszName,hDevIOHandle,
										DEVIO_UNSIGNIFIANT_S, // pour le serveur = pas de client
										DEVIO_REFERENCE_EXTENSION_CONTEXTE,
										psContexte, &sDevIOId);
		if(!usErreur)
		{
			// on ouvre le fichier "suivi" le plus récent ou on le crée : la structure d'extension
			// associée au contexte est mise à jour en conséquence.
			usErreur = DevIoOpenFileRecordDataContexte(sDevIOId.aucName,psContexte);

			if(!usErreur)
			{
				// le "suivi" est ouvert : il faut initialiser sa "durée de vie" qui
				// dépend des X secondes avant trigger maximal de tout les groupes de contexte
				// référençant la variable.
				psContexte->ulFileTimeLife = 0L ;

				for(ulCmp = 0 ; ulCmp < DevioLinkContextes.ulNumber ; ulCmp++)
				{
					// est l'object ?
					if((DevioLinkContextes.psGroupLink[ulCmp].usObjectType 
														== sDevIOId.usObjectType) &&
						(DevioLinkContextes.psGroupLink[ulCmp].ulObjectNumber 
														== sDevIOId.ulObjectNumber))
					{
						// le groupe est indiqué par l'origine du lien
						usGrpNumber = 
							DevioLinkContextes.psGroupLink[ulCmp].usGroupNumber;	
						// il faut que le suivi puisse contenir X secondes avant le trigger, tout
						// groupe confondu.
						psContexte->ulFileTimeLife = max(psContexte->ulFileTimeLife,
							sDevIODb[DEVIO_GROUP_CONTEXT].sMem.psContext[usGrpNumber].ulTimeBefore);
					}
				}
			}
		}
	}	
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIOSuiviContextStart(PSZ pszPath)
{
USHORT usErreur = DEVIO_OK ;

	strcpy(pszRepRecordData,pszPath);

return(usErreur);
}


USHORT DevIoOpenNewGroupeContext(PSZ pszGroupeName, _DEVIO_OBJECT_HANDLE hGroupHandle,
								 PSZ pszTriggerName, _DEVIO_OBJECT_HANDLE hTriggerHandle,
								 _DEVIO_TIME sTime,FILE **ppfGroupeContext,
								 PCHAR	achFileName,
								 _PDEVIO_GROUP_CONTEXT	psGrpContext)

{
USHORT usErreur  = DEVIO_OK;
FILE *fGroupeContext;
ULONG ulCmp;
UCHAR  pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
_DEVIO_ID sIdGroupe, sIdObject;
_DEVIO_OBJECT_HANDLE hObjectHandle;

	// obtenir le Numéro dans le type
	usErreur = DevIOGetIdentity(NULL,hGroupHandle,&sIdGroupe); 

	if(!usErreur)
	{
		time_t ullTime = sTime.ulTimeT;
		sprintf(achFileName,"%s\\%s %s %s %03u.",pszRepRecordData,
				pszGroupeName,pszTriggerName,
				ctime(&ullTime),
				sTime.usMs);

		// oter les caractères ':' dans la date ctime()...
		for(ulCmp = 2 ; ulCmp < strlen(achFileName) ; ulCmp++)
		{
			if((achFileName[ulCmp] == ':' ) || (achFileName[ulCmp] == 0xA))
			{
				achFileName[ulCmp] = ' ';
			}
		}

		// ouvrir le fichier d'archive de contexte : attention le fichier reste ouvert en sortie de cette
		// fonction (ppfGroupeContext)
		fGroupeContext = fopen(achFileName,"w+t");

		if(fGroupeContext)
		{
			// pour fermeture utérieur.
			*ppfGroupeContext = fGroupeContext;

			// initialiser l'entête du fichier Groupe de contexte
			// identification du groupe qui déclenche
			fprintf(fGroupeContext,"GROUPE=%s,,",pszGroupeName);
			DevIOGetDescription("",hGroupHandle,  pszDescription);
			fprintf(fGroupeContext,"%s,",pszDescription);
			fprintf(fGroupeContext,"%lu\n",hGroupHandle);
			// identification du trigger
			fprintf(fGroupeContext,"TRIGGER=%s,",pszTriggerName);
			DevIOGetDescription("",hTriggerHandle,  pszDescription);
			fprintf(fGroupeContext,"%s,",pszDescription);
			fprintf(fGroupeContext,"%lu\n",hTriggerHandle);
			// Instant de déclenchement = front du trigger
			fprintf(fGroupeContext,"TIME=%llu,%u\n",sTime.ulTimeT,sTime.usMs);
			fprintf(fGroupeContext,"XY=%lu,%lu\n",psGrpContext->ulTimeBefore,psGrpContext->ulTimeAfter);

			// identification de tous les objets placés dans le groupe
			for(ulCmp = 0 ; ulCmp < DevioLinkContextes.ulNumber ; ulCmp++)
			{
				//est-ce ce groupe ?
				if(DevioLinkContextes.psGroupLink[ulCmp].usGroupNumber 
						== sIdGroupe.ulObjectNumber)
				{
					// l'objet placé dans le groupe est identifié par la destination
					// Obtenir son Handle
					usErreur = DevIONumType2Handle(
							DevioLinkContextes.psGroupLink[ulCmp].usObjectType,
							DevioLinkContextes.psGroupLink[ulCmp].ulObjectNumber,
							 &hObjectHandle);

					if(!usErreur)
					{
						// Obtenir son identité
						usErreur = DevIOGetIdentity(NULL,hObjectHandle,&sIdObject); 

						if(!usErreur)
						{
							// identification de l'objet historisé dans le contexte
							fprintf(fGroupeContext,"OBJECT=%s,",sIdObject.aucName);
							DevIOGetDescription("",hObjectHandle,  pszDescription);
							fprintf(fGroupeContext,"%s,",pszDescription);
							fprintf(fGroupeContext,"%u,",DevioLinkContextes.psGroupLink[ulCmp].usObjectType);
							fprintf(fGroupeContext,"%lu\n",hObjectHandle);
							fflush(fGroupeContext);
						}
					}
				}
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}

	if(!usErreur)
	{
		DevIODbSetGroupContextStatut(pszGroupeName,sIdGroupe.ulObjectNumber,DEVIO_TASK_START );
	}
	else
	{
		DevIODbSetGroupContextStatut(pszGroupeName,sIdGroupe.ulObjectNumber,DEVIO_SYSTEM_ERROR);
	}

return(usErreur);
}

BOOL DevIOReadSuiviAndWriteContext(PSZ pszObjectName, _DEVIO_OBJECT_HANDLE hObjectHandle,
								   USHORT usDevioOjectType,
								FILE *pfFileSuivi,time_t ulStartTimeBefore,FILE *fGroupeContext)
{
BOOL bFindSuivi = FALSE ;
_DEVIO_CONTEXT_RECORD sRecord;
USHORT usNbItem;

	do{
		// lire les enregistrements
		usNbItem = (USHORT)(fread(&sRecord,sizeof(_DEVIO_CONTEXT_RECORD),1,pfFileSuivi));

		if(usNbItem)
		{
			if(sRecord.sTime.ulTimeT >=  ulStartTimeBefore)
			{
				bFindSuivi = TRUE ;
				// on est dans les X secondes avant trigger => on enregistre dans l'archive
				// de contexte
				fprintf(fGroupeContext,"X_RECORD=%s,%lu,%llu,%u,%s,%u\n",
										pszObjectName,hObjectHandle,
										sRecord.sTime.ulTimeT,sRecord.sTime.usMs,
										DevIOValue2Text(usDevioOjectType,sRecord.sValue),
										sRecord.usState);
				fflush(fGroupeContext);
			}
		}
	
	}while(usNbItem);

return(bFindSuivi);
}

USHORT DevIOAddGroupeForYSeconds(CHAR achFileName[],
								 FILE *fGroupeContext,PDEVIO_INFO_CONTEXTE psContexte,
								time_t ulEndTime,_PDEVIO_GROUP_CONTEXT psGrpContext)
{
USHORT usErreur=DEVIO_OK;	
PDEVIO_ARCHIVE_CONTEXTE  pLast,pNext, pNew ;

	// se positionner sur le dernier de la file (qui peut inexistant)
	pNext = pLast= psContexte->psArchive;

	while(pNext)
	{
		pNext = pNext->pNext ;

		if(pNext)
		{
			pLast = pNext ;
		}
	}

	// on crée un nouvel élément
	pNew =  MemAlloc(sizeof(DEVIO_ARCHIVE_CONTEXTE));

	if(pNew)
	{
		strcpy(pNew->achFileName,achFileName);
		pNew->pfGroupeContexte	= fGroupeContext;
		pNew->psGrpContext		= psGrpContext;
		pNew->ulEndTime			= ulEndTime ;
	}


	// dans la file !!
	if(pLast)
	{
		pLast->pNext = pNew;
	}
	else
	{
		psContexte->psArchive = pNew;
	}


return(usErreur);
}




USHORT	DevIoGroupeContextExtractXSecondeAndStartY(CHAR achFileName[MAX_PATH+1],
										FILE *fGroupeContext,
										PSZ pszObjectName,_DEVIO_OBJECT_HANDLE hObjectHandle,
										USHORT usDevioOjectType,
										time_t ulStartTime,time_t ulEndTime,
										_PDEVIO_GROUP_CONTEXT psGrpContext)
{
USHORT usErreur;
_DEVIO_ID sDevIOId;
PDEVIO_INFO_CONTEXTE psContexte;
CHAR pszFile[MAX_PATH+1];
_DEVIO_CONTEXT_RECORD sRecord;
BOOL bFindSuivi1 = FALSE;
BOOL bFindSuivi2 = FALSE;
FILE *fSuivi;
_DEVIO_PASSPORT sPassport;

	// informations sur le fichier de suivi en cours
	usErreur = DevIoGetObjectExtension( pszObjectName,hObjectHandle,
										 DEVIO_UNSIGNIFIANT_S, // pour le serveur = pas de client
										 DEVIO_REFERENCE_EXTENSION_CONTEXTE,
										&psContexte, &sDevIOId);
	if(!usErreur)
	{
		// prendre le fichier de suivi précédent, donc le plus vieux
		sprintf(pszFile,"%s\\%s.sv%u",pszRepRecordData,pszObjectName,!psContexte->usFileNumber);		

		fSuivi = fopen(pszFile,"r+b");

		if(fSuivi)
		{
			// le fichier existe
			bFindSuivi1 = DevIOReadSuiviAndWriteContext(
								pszObjectName,hObjectHandle,usDevioOjectType,
								fSuivi,ulStartTime,fGroupeContext);

			fclose(fSuivi);
		}

		// passer au fichier en cours
		if(psContexte->pfFileSuivi)
		{
			// se placer au début
			fseek(psContexte->pfFileSuivi,0,SEEK_SET);

			bFindSuivi2 = DevIOReadSuiviAndWriteContext(
							pszObjectName,hObjectHandle,usDevioOjectType,
							psContexte->pfFileSuivi,ulStartTime,fGroupeContext);

			// se placer en fin de fichier
			fseek(psContexte->pfFileSuivi,0,SEEK_END);
		}
	
		if(!bFindSuivi1 && !bFindSuivi2)
		{
			usErreur = DevIOGetPassport(pszObjectName,hObjectHandle,&sPassport);

			if(!usErreur)
			{
				// pas d'enregistrement de l'object dans les fichiers de suivi.. donc la valeur actuelle
				// qui n'a pas changé depuis perpette est celle d'il y a X seconde avant..
				usErreur = DevIOReadWriteDataMemory(&sPassport,
											&sRecord.sValue,NULL,&sRecord.usState,
											&sRecord.sTime,DEVIO_RID_READ);

				if(!usErreur)
				{
					fprintf(fGroupeContext,"0_RECORD=%s,%lu,%llu,%u,%s,%u\n",
													pszObjectName,hObjectHandle,
													sRecord.sTime.ulTimeT,sRecord.sTime.usMs,
													DevIOValue2Text(usDevioOjectType,sRecord.sValue),
													sRecord.usState);
				}
			}
		}
	
	
		
		// placer dans les extensions sur les archives de context de la donnée, le fait que
		// le groupe de contexte est actif en plus d'éventuels autres groupes.
		// durant les Y secondes suivantes, les changements de valeurs seront enregistrée
		DevIOAddGroupeForYSeconds(achFileName,fGroupeContext,psContexte,ulEndTime,psGrpContext);
	}

return(usErreur);
}


USHORT DevIoGroupeContextXSecondes(CHAR achFileName[],
								   FILE *fGroupeContext,_PDEVIO_GROUP_CONTEXT psGrpContext,
								   _DEVIO_TIME sTime)
{
USHORT usErreur ;
_DEVIO_ID sIdGroupe, sIdObject;
ULONG ulCmp;
_DEVIO_OBJECT_HANDLE hObjectHandle;

	// on recherche pour tous les objects du groupes les valeurs et états dans les fichiers de suivi
	// associés à chaque object

	usErreur = DevIOGetIdentity(NULL,psGrpContext->sHeader.hHandle,&sIdGroupe);

	if(!usErreur)
	{
		// identification de tous les objets placés dans le groupe
		for(ulCmp = 0 ; ulCmp < DevioLinkContextes.ulNumber ; ulCmp++)
		{
			//est-ce ce groupe ?
			// le groupe est identifié dans l'origine
			if(DevioLinkContextes.psGroupLink[ulCmp].usGroupNumber 
					== sIdGroupe.ulObjectNumber)
			{
				// l'objet placé dans le groupe est identifié par la destination
				// Obtenir son Handle
				usErreur = DevIONumType2Handle(
						DevioLinkContextes.psGroupLink[ulCmp].usObjectType,
						DevioLinkContextes.psGroupLink[ulCmp].ulObjectNumber,
						 &hObjectHandle);

				if(!usErreur)
				{
					// identité de l'object : son nom permet de connaître le fichier de suivi
					usErreur = DevIOGetIdentity(NULL,hObjectHandle,&sIdObject);					

					if(!usErreur)
					{
						// extraire les valeurs du fichier de suivi associé à l'object.
						DevIoGroupeContextExtractXSecondeAndStartY(achFileName,
											fGroupeContext,
											sIdObject.aucName,hObjectHandle,
											DevioLinkContextes.psGroupLink[ulCmp].usObjectType,
											sTime.ulTimeT - psGrpContext->ulTimeBefore,
											sTime.ulTimeT + psGrpContext->ulTimeAfter,
											psGrpContext);
					}
				}
			}
		}
	}

return(usErreur);
}


USHORT DevIOActiveTriggerGroupContexte(_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,
									   _DEVIO_TIME sTime)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_GROUP_CONTEXT	psGrpContext;
_DEVIO_PASSPORT			sPassportTrigger;
//_DEVIO_PASSPORT			sPassportGroup;
FILE *fGroupeContext;
CHAR achFileName[MAX_PATH+1];

	// info sur le trigger
	usErreur = DevIOGetPassport(NULL, hDevIOTriggerHandle, &sPassportTrigger) ;

	if(!usErreur)
	{
		// quels sont les groupes qui déclenchent sur ce trigger
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_GROUP_CONTEXT].ulNumber ; usCmp++)
		{
			psGrpContext = &(sDevIODb[DEVIO_GROUP_CONTEXT].sMem.psContext[usCmp]);

			if((psGrpContext[usCmp].usTriggerType == sPassportTrigger.sId.usObjectType) &&
			(psGrpContext[usCmp].usTriggerNumber == sPassportTrigger.sId.ulObjectNumber))
			{
				// le groupe est piloté par ce trigger : on ouvre un nouveau fichier de trace
				// du déclenchement du groupe par ce trigger à cet instant, si le groupe n'est pas inhié
//				if(DevIOStatePassportInibit(sPassportGroup) != DEVIO_INHIBITION)
//				{				{		
					usErreur = DevIoOpenNewGroupeContext(psGrpContext->sHeader.aucName,
											  psGrpContext->sHeader.hHandle,
											  sPassportTrigger.sId.aucName,
											  sPassportTrigger.sId.hObjectHandle,
											  sTime,&fGroupeContext,achFileName,psGrpContext);

					if(!usErreur)
					{
						// Archiver dans le fichier tous les changements de valeurs et d'états des objets
						// du groupe, X seondes avant trigger.
						usErreur = DevIoGroupeContextXSecondes(achFileName,fGroupeContext,psGrpContext,sTime);
					}
//				}
			}
		}
	}

return(usErreur);
}

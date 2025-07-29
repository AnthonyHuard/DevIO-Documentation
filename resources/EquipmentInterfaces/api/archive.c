/******************************************************************************/
//
// NOM DU FICHIER: archive.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'archivage des données dans des fichiers TEXTE
//   de type tabulés EXCEL, avec durée de vie.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			29/07/2002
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

#include "lnk.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevioArchives.h"


USHORT	usConnectODBC = 0;
USHORT	usIdxTimerArchives = 0;

extern _PDEVIO_CNX_HISTO psCnxHisto;

extern DWORD	DevIOGetCurrentPID ();

extern PSZ DevIORid2Text(USHORT usRid);

extern VOID DevIOPushHisto( PDEVIO_SRV_HISTORICAL_RECORD histo, ULONG size, BOOL alarm );


/****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/
USHORT HdlTrc = 0;			// type de sortie des traces.
USHORT usErrGen = 0;		// Code d'erreur général retourné dans les requêtes
USHORT usTailleCache = 0;  // taille du tampon des blocs mémoires conservant les requêtes
ULONG  ulDureeVie = DEVIO_DEFAULT_ARCHIVE_LIFE * 24 * 3600 ;   // en secondes = 24 Heures * 3600 secondes
USHORT usPeriodeTimerCache = 0; // périodicité de transfert des CACHES sur disque..
ULONG  ulPeriodeTestDureeVie = 0;	// périodicité des tests de durée de vie.
ULONG  ulCmpSecondesEcoules=0; // nombre de secondes écoulées entre deux purges..
BOOL   bActive = FALSE;
ULONG  ulNbReqChgi = 0;		// pour comptage des requêtes de changement d'états.
ULONG  ulNbSecondesParCache = 0;	// nombre de secondes par cache.

CHAR pszRepertoireArchive[MAX_PATH+1]; // répertoire des fichiers archives.
							 

PDEVIO_ARCHIVE_CACHE pFirstCache; // pointe sur le premier élément de la liste
				    // si NULL: pas de liste

#define  MAX_CAR_FORMAT 50

#define DEVIO_HSEM_ARCHIVE	"DIOARCH"			// pour gestion des acces réentrants
HSYSSEM hDevIOSemArchive; // handles du semaphore pour la gestion des accès multi-cjients

#define XML_1 1 // format du fichier XML détaillé
#define XML_2 2 // format du fichier XML record sur une ligne

static time_t ulHoroCached = 0;
static FILE* HdlFichier = 0;
static char achCache[0x1000000];
static bHistoryOK = TRUE;

/****************************************************************************
 *                    Code des fonctions                                    *

  /***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH  										*
 *   Nom Fonction           : ArchEcrireFichier						    	*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : ecrit les requétes du bus sur l'unit logique après avoir*
 *                  été stocké dans la mémoire tampon que l'on a cré		*
 *																			*
 ****F2**********************************************************************/
 
USHORT ArchEcrireFichier(PDEVIO_ARCHIVE_CACHE pCache)
{
	FILE *HdlFichier = NULL;		//Nom donné au fichier
	USHORT usErreur = DEVIO_OK;
	CHAR  pszNomFichier[MAX_PATH];
	time_t ulHoro = 0;
    struct tm*  pstTime = NULL;
//	USHORT usCmpDllArchives;

	// ouvrir le répertoire archive
	//le fichier archive existe donc on ne fait que l'ouvrir,
	//réouverture d'un fichier existant en lecture seulement

	// l'horo du cache correspond au nombre d'heures écoulées depuis 1970 => on
	// convertit en nombre de secondes => *3600.

    // Lire la date et l'heure.
	time(&ulHoro);
    pstTime = localtime(&ulHoro);

    if(pstTime)
        {
		sprintf(pszNomFichier,"%s\\%04u%02u%02u%02u.",pszRepertoireArchive,
													 1900+pstTime->tm_year,pstTime->tm_mon+1,
													 pstTime->tm_mday,pstTime->tm_hour);

		// si EXecl OU tabule
		if(!sDevIOInitialisation.usArchiveXML)
		{
			strcat(pszNomFichier,"txt");
		}
		else
		{
			strcat(pszNomFichier,"xml");
		}

		// Ouvrir la liste des fichiers *.TXT présents
		HdlFichier=fopen(pszNomFichier,"rt");

		if(HdlFichier == NULL)
		{
			// le fichier n'existe pas: on le crée avec un entête.
			HdlFichier=fopen(pszNomFichier,"a+t");
			if(HdlFichier != NULL)
			{
				if(!sDevIOInitialisation.usArchiveXML)
				{
					fprintf(HdlFichier,"Type\tName\tDevice\tIO\tHandle\tDate\tState\tHex/NbMax/Nb\tValue\n");
				}
				else
				{
					switch(sDevIOInitialisation.usArchiveXML)
					{
					case XML_1:
						fprintf(HdlFichier,"<?xml version=\"1.0\" encoding=\"ISO-8859-1\" ?> \n");
						fprintf(HdlFichier,"<!DOCTYPE DEVIO_RECORD_TYPE [\n");
						fprintf(HdlFichier,"<!ELEMENT DEVIO_RECORD_TYPE  (DEVIO_RECORD+)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_RECORD     (DEVIO_DESCRIPTION, DEVIO_NAME, DEVIO_VALUES_BUFFER, DEVIO_STATE, DEVIO_STATE_TXT,DEVIO_DATETIME_TXT,DEVIO_TIMET,DEVIO_MS)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_DESCRIPTION (#PCDATA)>\n");
						fprintf(HdlFichier,"<!ELEMENT DEVIO_NAME        (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_VALUES_BUFFER      (DEVIO_VALUES_NB, DEVIO_VALUES)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_VALUES_NB   (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_VALUES      (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_STATE       (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_STATE_TXT   (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_DATETIME_TXT   (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_TIMET       (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ELEMENT DEVIO_MS	      (#PCDATA)>\n");
  						fprintf(HdlFichier,"<!ATTLIST DEVIO_RECORD DEVIO_HANDLE ID #REQUIRED>\n");
						fprintf(HdlFichier,"]>\n");
						fprintf(HdlFichier,"<DEVIO_RECORD_TYPE>\n");
						break;
					case XML_2:
						fprintf(HdlFichier,"<?xml version=\"1.0\" encoding=\"ISO-8859-1\" ?> \n");
						fprintf(HdlFichier,"<!DOCTYPE DEVIO_ARCHIVE [\n");
						fprintf(HdlFichier,"<!ELEMENT DEVIO_RECORD       (#PCDATA)>");
						fprintf(HdlFichier,"]>\n");
						fprintf(HdlFichier,"<DEVIO_ARCHIVE></DEVIO_ARCHIVE>\n" );
						break;
					}
				}
				fclose(HdlFichier);
			}
		}
		else
		{
			fclose(HdlFichier);
		}

		// Ouvrir la liste des fichiers *.TXT présents
		HdlFichier=fopen(pszNomFichier,"a+t");

		if(HdlFichier)
		{
			if(sDevIOInitialisation.usArchiveXML == XML_2)
				fseek(HdlFichier,-1L * (LONG)(strlen(" </DEVIO_ARCHIVE>\n")),SEEK_END);

			fwrite(pCache->achDATA,pCache->usIndiceEcriture,1,HdlFichier);
			fclose(HdlFichier);
			usErreur = DEVIO_OK;

//JR	on le fait ds archivesetdata avec la fonction record (1 seule fonction)		// Archivages dans d'autres formats que le format standard..
			/*for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
				usCmpDllArchives++)
			{

				sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBEventAscii(pCache->achDATA, pstTime);
			}*/
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}

	}
return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH  										*
 *   Nom Fonction           : ArchNewCache					     			*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :création de l'espace nécessaire pour stocker les			*
 *				   requètes sur la mémoire 				                    *
 *																			*
 ****F2**********************************************************************/
PDEVIO_ARCHIVE_CACHE ArchNewCache(DEVIO_ARCHIVE_CACHE **ppFirstCache,
								  PDEVIO_ARCHIVE_CACHE pLastCache,ULONG ulHoro)
{
PDEVIO_ARCHIVE_CACHE pCache = NULL ; // pour parcourt de la liste


	// on crée un nouveau cache
	pCache = (PDEVIO_ARCHIVE_CACHE)MemAlloc(sizeof(DEVIO_ARCHIVE_CACHE)+usTailleCache);
	if(pCache != NULL)
	{
		// ok on insère dans la liste
		if(*ppFirstCache == NULL)
		{
			// c'est le premier
			*ppFirstCache = pCache;
		}
		else
		{
			// il faut le mettre en dernier..
			pLastCache->pNextCache = pCache;
		}
	
    	pCache->pNextCache = NULL;
		pCache->ulHoro = ulHoro;
		pCache->usIndiceEcriture = 0;
		}

return(pCache);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH									    	*
 *   Nom Fonction           : ArchTestVieFichiers   					    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :															*
 *                                                                          *
 * Cette fonction ferme le fichier ouvert et vide la mémoire tampon associée*
 * au fichier																*
 ****F2**********************************************************************/
USHORT ArchTestVieFichiers(VOID)
{
	USHORT usErreur=DEVIO_OK;
	time_t  ulHoroCourant = 0;
    struct _finddata_t  stFileInfo;
	intptr_t  lHandle = 0;
	INT   iFin = 0;
	CHAR  pszMasqueFichiers[MAX_PATH];
	CHAR  pszNomFichier[MAX_PATH];
	
	// créer le masque de recherche des fichiers.
	strcpy(pszMasqueFichiers,pszRepertoireArchive);
	strcat(pszMasqueFichiers,"\\*.txt");

	// lire l'heure actuelle en seconde depuis 1980
	time(&ulHoroCourant);

	// ouvrir la liste des fichiers sous le répertoires d'archivage.
    lHandle = _findfirst(pszMasqueFichiers,&stFileInfo);
    
	iFin = FALSE;

	while((lHandle != -1)&&(iFin != -1))
	{
		if(((ULONG)ulHoroCourant - (ULONG)stFileInfo.time_write) >= ulDureeVie  )
		{
			// créer le nom complet du fichier à détruire
			sprintf(pszNomFichier,"%s\\%s",pszRepertoireArchive,stFileInfo.name);
			DeleteFile(pszNomFichier);
		}

        // Touver un éventuel fichier archive suivant.
       iFin = _findnext(lHandle,&stFileInfo);
	}
	        
	_findclose(lHandle);

	return (usErreur);
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH  										*
 *   Nom Fonction           : EcritureCache									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :ecriture des éléments de la requètes dans le fichier		*
 *                 tampon (stockage sur la mèmoire de l'ordinateur)jusqu'à	*
 *				   ce qu'il soit plein. 				                    *
 *																			*
 ****F2**********************************************************************/

USHORT EcritureCache(_DEVIO_OBJECT_HANDLE hDevIOHandle, DEVIO_ARCHIVE_RECORD* psDevIOArchive)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR;
PDEVIO_ARCHIVE_CACHE pCache; // pour parcourt de la liste
BOOL bTrouve = FALSE;
USHORT usNbCarEcrits;
PDEVIO_ARCHIVE_CACHE pLastCache;
time_t ulHoro = 0;
struct tm* pstTime = 0;
CHAR  pszNomFichier[MAX_PATH];

	if (!bHistoryOK)
		return DEVIO_SYSTEM_ERROR;

	ulHoro = (time_t)atol(psDevIOArchive->achTimeT);
	pstTime = localtime(&ulHoro);
	if(pstTime)
	{
		if ((ulHoro / 3600) != ulHoroCached)
		{
			if (HdlFichier != 0)
				fclose(HdlFichier);

			sprintf(pszNomFichier,"%s\\%04u%02u%02u%02u.txt",pszRepertoireArchive,
														 1900+pstTime->tm_year,pstTime->tm_mon+1,
														 pstTime->tm_mday,pstTime->tm_hour);

			HdlFichier=fopen(pszNomFichier, "rt");
			if(HdlFichier == NULL)
			{
				// le fichier n'existe pas: on le crée avec un entête.
				HdlFichier = fopen(pszNomFichier, "a+t");
				if (HdlFichier != NULL)
				{
					setvbuf(HdlFichier, achCache, _IOFBF, sizeof achCache);
					fprintf(HdlFichier, "Type\tName\tDevice\tIO\tHandle\tDate\tState\tHex/NbMax/Nb\tValue\n");
				}
			}
			else
			{
				fclose(HdlFichier);
				HdlFichier = fopen(pszNomFichier,"a+t");
				setvbuf(HdlFichier, achCache, _IOFBF, sizeof achCache);
			}

			ulHoroCached = ulHoro / 3600;
		}

		if(HdlFichier != NULL)
		{
			PCHAR pt = strchr(psDevIOArchive->achValueTxt + 1, '<');
			size_t len = pt ? strlen(pt+1) : 0;
			PCHAR pt2 = strchr(psDevIOArchive->aucName, '.');

			if (pt2) *pt2 = '\0';

			// on écrit dans le  cache les requètes venant du bus logiciel
			usNbCarEcrits = fprintf(HdlFichier,
				"%s\t%s.%s\t%s\t%s\t%s\t%4d-%02d-%02dT%02d:%02d:%02d.%s\t%s\t%s\t%*.*s\n",
				psDevIOArchive->achObjectTypeTxt,
				psDevIOArchive->aucName,
				pt2 ? pt2 + 1 : "",
				psDevIOArchive->aucName,
				pt2 ? pt2 + 1 : "",
				psDevIOArchive->achHandle,
				1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday,pstTime->tm_hour,pstTime->tm_min,pstTime->tm_sec,
				psDevIOArchive->achMilliSeconds,
				psDevIOArchive->achStateTxt,
				psDevIOArchive->achValueTxt,
				(int)(len ? len - 1 : len),
				(int)(len ? len - 1 : len),
				len ? pt + 1 : ""
				);

			if (pt2) *pt2 = '.';
//			fclose(HdlFichier);
		}
		else
			bHistoryOK = FALSE;

		usErreur = DEVIO_OK;
	}

return usErreur;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH  										*
 *   Nom Fonction           : ArchLiberecache						    	*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :permet de parcourir la liste chainé pour vide son tampon *
 *					de mémoire		                                        *
 *																			*
 ****F2**********************************************************************/

USHORT ArchLibereCache(VOID)
{   
	//enregister dans les fichiers tous les cache
	USHORT usErreur = DEVIO_OK;
	PDEVIO_ARCHIVE_CACHE pCacheSuivant= NULL;
	PDEVIO_ARCHIVE_CACHE pCache = NULL; // pour parcourt de la liste

	// libérer tous le cache
	pCache = pFirstCache; // début de liste dans PDEVIO_ARCHIVE_CACHE
	
	while(pCache != NULL)
	{
		// on a au moins un cache dans la liste
		usErreur = ArchEcrireFichier(pCache);	
		pCache = pCache->pNextCache;
	}
	
	// libérer tous le cache
	pCache = pFirstCache; // début de liste dans PDEVIO_ARCHIVE_CACHE

	while(pCache != NULL)
	{
		// on mémorise quel est le cache qui suit le cache courant

		pCacheSuivant = pCache->pNextCache;
		// on libère le cache courant
		MemFree(pCache);
		pCache = pCacheSuivant;
	}
	
	// il n'y a plus de liste..
	pFirstCache = NULL ;


return(usErreur);
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : Arch									    	*
 *   Nom Fonction           : HandlerTimer                                  *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :  declénche un timer déterminé pour						*
 *                   libérer le Cache et ecrire sur le disque               *
 *													                        *
 ***************************************************************************/
VOID HandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
	
USHORT usError = DEVIO_OK;

	// bloquer les accès
	usError = DosSemRequest(hDevIOSemArchive,DEVIO_WAIT_MUTEX_INFINI);
	
	if(!usError)
	{
		// on declénche la requête de demande de transfert des CACHE sur disque et
		// de libération des caches.
		//transfert sur le disque des tampons mémoire
		ArchLibereCache();

		//@@ remplacer par des get
		ulCmpSecondesEcoules += (ULONG)usPeriodeTimerCache ;

		if(ulCmpSecondesEcoules >= ulPeriodeTestDureeVie)
		{
			ulCmpSecondesEcoules = 0L;
		}

		// On vérifie s'il faut purger les fichiers..
		if(ulCmpSecondesEcoules==0)
		{
			ArchTestVieFichiers();
			ulCmpSecondesEcoules += (ULONG)usPeriodeTimerCache ;
		}

		// mettre le mutex à "disponible"...
		DosSemClear(hDevIOSemArchive);
	}
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH  										*
 *   Nom Fonction           : DevIOArchiveStart 							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *                                                                          *
 * Cette fonction est appelée sur demande d'activation INIE_ATV.			*            
 *  Elle réalise:															*
 *			la lecture des paramètres système								*
 *			le lancement du timer périodique de purge.						*
 *			l'émission de la requete INIR vers SE:INIT						*
 *																			*
 ****F2**********************************************************************/

HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile);

USHORT DevIOArchiveStart(PSZ pszPath)
{
USHORT			usIdxTimer = 0;
USHORT 			usErreur = DEVIO_OK;
CHAR			pszSem[MAX_PATH];
intptr_t  lHandle = 0;
INT   iFin = 0;
CHAR  pszMasqueFichiers[MAX_PATH];
CHAR  pszNomFichier[MAX_PATH];
CHAR  pszLigneFichier[10*MAX_PATH];
CHAR  pszNewPath[10*MAX_PATH];
CHAR  pszCurrentDirectory[MAX_PATH];
HANDLE hDllArchives = NULL;
FILE* fd;

	if ( sDevIOInitialisation.ulArchiveLife == 0 )
		sDevIOInitialisation.ulArchiveLife = DEVIO_DEFAULT_ARCHIVE_LIFE;

	// durée de vie en jour
	ulDureeVie = sDevIOInitialisation.ulArchiveLife * 24 * 3600 ;   // en secondes = 24 Heures * 3600 secondes

	// taille du buffer tampon
    usTailleCache = DEVIO_DEFAULT_ARCHIVE_CACHE_SIZE ;
	
	// Périodicité du timer Handler de gestion du CACHE
	// exprimée en secondes.. Période pour libération des caches 
    usPeriodeTimerCache = DEVIO_DEFAULT_PERIODE_ARCHIVE_CACHE2FILE; // en secondes

	// périodicité de test de la durée de vie.
	ulPeriodeTestDureeVie = 24 * 3600 ; // tous les jours, (en secondes)
	ulCmpSecondesEcoules = ulPeriodeTestDureeVie; // effectuer un premier test rapidement

    //lecture du répertoire des archives. 
   	strcpy(pszRepertoireArchive,pszPath);

	// Nombre de minutes maximum historisées dans un même cache..	
	// les minutes sont ramenées en secondes.
    ulNbSecondesParCache = DEVIO_DEFAULT_ARCHIVE_MN * 60 ; // en secondes => * 60 secondes

	// on alloue et on lance l'horloge périodique de RAZ  et LIBERATION des CACHES.
	usErreur =AllocTimer(HandlerTimer, &usIdxTimer,DEVIO_ARCHIVE_RESOLUTION_TIMER,NULL);
	if(!usErreur)
	{
		// On crée le sémaphore de partage des accès multi applications clientes
		sprintf(pszSem,"%s%x",DEVIO_HSEM_ARCHIVE,(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());
		usErreur = DosCreateSem(CSEM_PUBLIC,&hDevIOSemArchive,pszSem); 

		if(!usErreur)
		{
			// mettre le mutex à "disponible"...
			DosSemClear(hDevIOSemArchive);

			// Lancement d'un timer périodique=> TRUE la période est lue en secondes
			// mais la fonction attend des miliisecondes => 1000.
			StartTimer(usIdxTimer,TRUE,(ULONG)usPeriodeTimerCache*1000L);

			// memo du timer
			usIdxTimerArchives = usIdxTimer;
		}		
	}

	sprintf(pszMasqueFichiers,"%s\\%s.ini",sDevIOInitialisation.pszRepBin,DEVIO_ARCHIVE_DLL_PREFIX);
	fd = fopen(pszMasqueFichiers, "rt");

	if (fd == NULL)
	{
		struct _finddata_t  stFileInfo;

		// chargement dynamique des dll d'archivages..
		// les DLL sont de type DevIOArchivesXXX.dll	
		DevIOLogMsg("DevIOArchiveStart","File %s.ini not found. Loading archive libraries found in %s.", DEVIO_ARCHIVE_DLL_PREFIX, sDevIOInitialisation.pszRepBin);

		// créer le masque de recherche des fichiers.
		if (strlen(sDevIOInitialisation.pszRepBin))
			sprintf(pszMasqueFichiers, "%s\\%s*.dll", sDevIOInitialisation.pszRepBin, DEVIO_ARCHIVE_DLL_PREFIX);
		else if (GetCurrentDirectory(MAX_PATH, pszCurrentDirectory))
			sprintf(pszMasqueFichiers, "%s\\%s*.dll", pszCurrentDirectory, DEVIO_ARCHIVE_DLL_PREFIX);
		else
			sprintf(pszMasqueFichiers,"%s*.dll",DEVIO_ARCHIVE_DLL_PREFIX);

		// ouvrir la liste des fichiers sous le répertoires d'archivage.
		lHandle = _findfirst(pszMasqueFichiers, &stFileInfo);
		if (lHandle != (intptr_t)-1)
			strcpy(pszNomFichier, stFileInfo.name);
	}
	else
	{
		DevIOLogMsg("DevIOArchiveStart","File %s.ini found. Loading only specified archive libraries.", DEVIO_ARCHIVE_DLL_PREFIX);
	}

	iFin = 0;

	while (lHandle != (intptr_t)-1 && iFin != -1 && sDevIOInitialisation.usDevIONumberOfDllArchives < DEVIO_MAX_DLL_ARCHIVES)
	{
		BOOL ok = FALSE;

		if (fd != NULL)
		{
			// Chargement des DLLs à partir du fichier de configuration DevIOArchives.ini
			char* rc = fgets(pszLigneFichier, sizeof pszLigneFichier, fd);
			if (rc != NULL)
			{
				char* psep = strchr(pszLigneFichier, '\n');
				if (psep != 0)
					*psep = '\0';

				psep = strchr(pszLigneFichier, ':');
				if (psep == NULL)
				{
					strncpy(pszNomFichier, pszLigneFichier, sizeof pszNomFichier - 1);
					pszNomFichier[sizeof pszNomFichier - 1] = 0;
					if (pszNomFichier[0] == '#')
						continue;
				}
				else if ((psep - pszLigneFichier) < sizeof pszNomFichier)
				{
					strncpy(pszNomFichier, pszLigneFichier, psep - pszLigneFichier);
					pszNomFichier[psep - pszLigneFichier] = 0;
					if (pszNomFichier[0] == '#')
						continue;

					strcpy(pszNewPath, "PATH=");
					strcat(pszNewPath, psep+1);
					strcat(pszNewPath, ";");
					strcat(pszNewPath, getenv("PATH"));
					_putenv(pszNewPath);
				}
				else
				{
					fclose(fd);
					fd = NULL;
				}
			}
			else
				break;

			lHandle = 0;
		}

		_snprintf(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].achDevIOOpenArguments, 
					sizeof sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].achDevIOOpenArguments,
					"%s %s",
					DevIOSetGetServerName(0),
					sDevIOInitialisation.achComputerName);

		// on a une dll : on la charge :
		hDllArchives = DevIOLoadLibrary( "DevIOArchiveStart", pszNomFichier );  

		if(hDllArchives != NULL)
		{
			// rechercher les points d'entrées sur les fonction d'init, d'émission...
			sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBOpen = 
					(PDEVIOFUNCTIONARCHIVESDBOPEN)GetProcAddress(
								hDllArchives,    // handle to DLL module
								DEVIO_ARCHIVE_DLL_PREFIX_OPEN);	   // function name

			if(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBOpen)
			{
				sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBClose = 
						(PDEVIOFUNCTIONARCHIVESDBCLOSE)GetProcAddress(
									hDllArchives,    // handle to DLL module
									DEVIO_ARCHIVE_DLL_PREFIX_CLOSE);	   // function name

				if(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBClose)
				{
					sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBRecord = 
							(PDEVIOFUNCTIONARCHIVESDBRECORD)GetProcAddress(
										hDllArchives,    // handle to DLL module
										DEVIO_ARCHIVE_DLL_PREFIX_RECORD);	   // function name

					if(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBRecord)
					{
					//JR on utilise la meme fonction pour archiver les données histo ou les données archives
					/*	sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBEventAscii = 
							(PDEVIOFUNCTIONARCHIVESDBEVENTASCII)GetProcAddress(
										hDllArchives,    // handle to DLL module
										DEVIO_ARCHIVE_DLL_PREFIX_EVENTASCII);	   // function name

						// Libaririe OK
						if(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBEventAscii)*/
						//AJOUT de Realtime
						sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBRealTime = 
							(PDEVIOFUCTIONNARCHIVESDBREALTIME)GetProcAddress(
										hDllArchives,    // handle to DLL module
										DEVIO_ARCHIVE_DLL_PREFIX_REALTIME);	   // function name

						if(sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBRealTime)
						{
							USHORT usError = sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].DBOpen(
													sDevIOInitialisation.pszRepBin,
													sDevIOInitialisation.pszDataBase,
													sDevIOInitialisation.sDevIOArchivesFunctions[sDevIOInitialisation.usDevIONumberOfDllArchives].achDevIOOpenArguments);

							if (usError == DEVIO_OK)
							{
								sDevIOInitialisation.usDevIONumberOfDllArchives += 1 ;
								ok = TRUE;
								DevIOLogMsg("DevIOArchiveStart","  Library %s loaded successfully", pszNomFichier);
							}
							else
							{
								DevIOLogMsg("DevIOArchiveStart","  Library %s . " DEVIO_ARCHIVE_DLL_PREFIX_OPEN " returned <%s> - unloading", pszNomFichier, DevIOStatus2Text(usError));
							}
						}
					}
				}
			}

			if (!ok)
			{
				FreeLibrary(hDllArchives);
			}
		}
		else
		{
			DevIOLogMsg("DevIOArchiveStart","Unable to load archive library %s",pszNomFichier);
		}

		if (fd == NULL)
		{
			struct _finddata_t  stFileInfo;
			// Touver un éventuel fichier archive suivant.
			iFin = (INT)_findnext(lHandle,&stFileInfo);
			if (iFin != -1)
				strcpy(pszNomFichier, stFileInfo.name);
		}
	}
	        
	if (fd == NULL)
		_findclose(lHandle);
	else
		fclose(fd);

return(usErreur);		  		 
}

PCHAR GetObjectParameters(_PDEVIO_PASSPORT psPassport, enum e_DEVIO_Objects usDevioObjectType)
{
	switch (usDevioObjectType)
	{
	case DEVIO_EQUIPMENT:
		return (PCHAR)psPassport->sMem.psEquipment->aucParameters;
	case DEVIO_BLOC:
		return (PCHAR)psPassport->sMem.psBloc->sHeaderIO.aucParameters;
	case DEVIO_DATA_HISTORICAL:
		return (PCHAR)psPassport->sMem.psHistorical->sHeaderIO.aucParameters;
	case DEVIO_DATA_FILE:
		return (PCHAR)psPassport->sMem.psFile->sHeaderIO.aucParameters;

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
		return (PCHAR)psPassport->sMem.psData->sHeaderIO.aucParameters;
	}

	return "";
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH									    	*
 *   Nom Fonction           : DevIOSetDataToArchivesRealTime      					    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :															*
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
USHORT DevIOSetDataToArchivesRealTime(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime)
{
	USHORT usErreur = DEVIO_OK;
	USHORT	usCmpDllArchives = 0;
	PCHAR pchParameters = GetObjectParameters(psPassport, usDevioObjectType);

	if(!sDevIOInitialisation.bRealTimeArchivesInhibe)
	{
		if(sTime.ulTimeT == 0)
		{
			// l'horodatage si pas renseigné par le protocole
			DevIOGetTime(&sTime);
		}

		for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
					usCmpDllArchives++)
		{
			if( DevIOIsConvertedData(psPassport) )
				usDevioObjectType |= DEVIO_DATA_TYPE_2_DOUBLE;

			usErreur = sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRealTime(
					sTime,
					(ULONG)(psPassport->sId.hObjectHandle),
					pszName,
					(PCHAR)"",
					sValue,
					(USHORT)usObjectState,
					(USHORT)usDevioObjectType,
					pchParameters);
		}
	}
	else
	{
		// REALTIME inhibé cf fonction DevIOArgument -NO_REALTIME_ARCHIVES
		// REALTIME inhibé !!
		usErreur = DEVIO_OK;
	}

return(usErreur);	
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : ARCH									    	*
 *   Nom Fonction           : DevIOSetDataArchive      					    *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :															*
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
USHORT DevIOSetArchiveData(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
						   enum e_DEVIO_Objects usDevioObjectType,
							_DEVIO_VALUE sValue,
//							DOUBLE adTotalisateur[],
							_DEVIO_STATE usObjectState,
							_DEVIO_TIME  sTime)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR ;
DEVIO_ARCHIVE_RECORD  sDevIOArchive;		//type de la structure d'enregistrement
time_t ulMnEntiere = 0,ulHrEntiere = 0, ulMnRestantes = 0, ulSecRestantes = 0;
_DEVIO_PASSPORT sPassport ;
USHORT usArchiveObjectType, usArchiveDLLObjectType;
_DEVIO_ID sId;
USHORT	usCmpDllArchives = 0;
_DEVIO_HISTORICAL_ATTRIBUTS	sHistorical;
CHAR pszEquipmentName [DEVIO_LEN_OBJECT_NAME + 1];
CHAR pszLevel1Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR pszLevel0Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];

	memset(&sDevIOArchive, 0, sizeof sDevIOArchive);
	usArchiveDLLObjectType = usDevioObjectType;
	
	if(!sDevIOClient.bStop && hDevIOSemArchive && !sDevIOInitialisation.bArchiveInhibe && (bHistoryOK || sDevIOInitialisation.usDevIONumberOfDllArchives != 0))
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(DevIOIsConvertedData(&sPassport))
		{
			// les E/S converties deviennent des doubles pour les applications
			usArchiveObjectType = DEVIO_DATA_DOUBLE ;
			// Modif CF 06/06/2007 on postionne le type pour les formules 
			usArchiveDLLObjectType |= DEVIO_DATA_TYPE_2_DOUBLE ;
		}
		else
		{
			usArchiveObjectType = sPassport.sId.usObjectType;
		}

		if(!usErreur)
		{
			// bloquer les accès
			usErreur = DosSemRequest(hDevIOSemArchive,DEVIO_WAIT_MUTEX_INFINI);
			
			if(!usErreur)
			{
				PCHAR pchParameters = GetObjectParameters(&sPassport, usDevioObjectType);
				
				// ED en 21032006 : passage en noms longs
				if(!sDevIOInitialisation.bLongName)
				{
					// comme avant : noms courts
					strcpy(sDevIOArchive.aucName,pszName)	;
				}
				else
				{
					// ED : pour homogénéiser les conventions des séparateurs entre OPC et Archive
					// noms longs
					usErreur = DevIOGetIdentity(DEVIO_NO_NAME,hDevIOHandle, &sId);

					DevIOLongName2ShortName(sId.aucName,pszEquipmentName,
																	pszLevel1Name,	pszLevel0Name);

					sprintf(sDevIOArchive.aucName,"%s.%s",pszEquipmentName, pszLevel0Name);
				}

				// numéro dans le type
				sprintf(sDevIOArchive.achHandle,"%lu",hDevIOHandle);

				// valeur
				strncpy(sDevIOArchive.achValueTxt,
					DevIOValue2Text(usArchiveObjectType,sValue),DEVIO_LEN_ARCHIVE_VALUE_ASCII);
				strncpy(sDevIOArchive.achValue,
					DevIODecimalValue2Text(usArchiveObjectType,sValue),DEVIO_LEN_ARCHIVE_VALUE_ASCII);

				// état		
				strcpy(sDevIOArchive.achStateTxt,DevIOState2Text(usObjectState));
				sprintf(sDevIOArchive.achState,"%u",usObjectState);
				
				// type
				strcpy(sDevIOArchive.achObjectTypeTxt,
						DevIOObjectType2Text(usArchiveObjectType));
				sprintf(sDevIOArchive.achObjectType,"%u",usArchiveObjectType);
			
				// Date en secondes depuis 1970
				_i64toa(sTime.ulTimeT,sDevIOArchive.achTimeT,10);
				
				// calcul du nombre de minutes dans l'heures:
				// secondes écoulées depuis 1970	    :   Horo 	
				// minutes entières écoulées depuis 1980:   MnEntiere = Horo / 60 
				// heures entières  écoulées depuis 1980 :  HrEntière = MnEntiere / 60 
				// nombre de minutes de l'heures courantes: MnRestantes = MnEntiere - (HrEntiere * 60) 

				ulMnEntiere =  sTime.ulTimeT/ 60L; 
				ulHrEntiere = ulMnEntiere / 60L; 
				ulMnRestantes = ulMnEntiere - (ulHrEntiere * 60L) ;

				_i64toa(ulMnRestantes,sDevIOArchive.achMinutes,10);

				// secondes restantes dans la minute
				ulSecRestantes = sTime.ulTimeT - (ulMnEntiere * 60L);
				_i64toa(ulSecRestantes,sDevIOArchive.achSeconds,10);

				// millisecondes dans la secondes
				sprintf(sDevIOArchive.achMilliSeconds, "%03u", sTime.usMs);

				// on enregistre
				usErreur = EcritureCache(hDevIOHandle, &sDevIOArchive);
					// mettre le mutex à "disponible"...
				DosSemClear(hDevIOSemArchive);

// JR pour les ecriture dans la table HISTO (archive egelement)vers les DLLs
				for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
					usCmpDllArchives++)
				{
					memset( &sHistorical, 0, sizeof(sHistorical) ); //il sert à rien!

					sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRecord(
								sHistorical, //il sert à rien!
								sTime,
								hDevIOHandle,
								pszName,
								"REAL_TIME", // description : non utilisé dans cette version
								sValue,
								usObjectState,
								usArchiveDLLObjectType, //  Modif CF 06/06/2007 usDevioObjectType,
								pchParameters,
								HISTO_RECORD_TYPE_MEASURE_STATE);

					/*usReturn = sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRecord(
								psReqHistoRecord->sHistoricalRequest.sHistorical,
								psReqHistoRecord->sRecord[ucIndex].sTime,
								hHandleDataRealTime,
								sPassportRealTime.sId.aucName,
								"", // description : non utilisé dans cette version
								psReqHistoRecord->sRecord[ucIndex].sValue,
								psReqHistoRecord->sRecord[ucIndex].usState,
								sPassportRealTime.sId.usObjectType,
								""); // others parameters : non utilisé dans cette version*/
				}
			}
		}
	}

return(usErreur);
}

USHORT DevIOWriteCnxErrorToArchives( PSZ pszSource, PDEVIO_SRV_STATUS psSrvStatus )
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_HISTORICAL_RECORD psRecord;
_DEVIO_ID sDevIOId;
UCHAR aucPcChannelName[MAX_COMPUTERNAME_LENGTH+1+DEVIO_LEN_OBJECT_LONG_NAME+1]; 

	psRecord = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	memset( psRecord, 0, sizeof( DEVIO_SRV_HISTORICAL_RECORD ));

	sDevIOId = psSrvStatus->sObjectId;
	if ( psSrvStatus->sObjectId.aucName[0] == 0 )
	{
		usErreur = DevIOGetIdentity( NULL, psSrvStatus->sObjectId.hObjectHandle, &sDevIOId );
	}

	if ( !usErreur )
	{
		psRecord->sHistoricalRequest.sHeader.usClientRid = DEVIO_RID_INCOMING_CONNECTION_ERROR;
		psRecord->usNumberOfRecords = 1;
		strcpy( psRecord->sHistoricalRequest.aucEquipmentCallAddress, psSrvStatus->aucEquipmentCallAddress );

		memset(aucPcChannelName,0,MAX_COMPUTERNAME_LENGTH+1+DEVIO_LEN_OBJECT_LONG_NAME+1);
		strcpy(aucPcChannelName,sDevIOInitialisation.achComputerName);
		strcat(aucPcChannelName,"|");
		strcat(aucPcChannelName,psSrvStatus->sObjectId.aucName);
		memset( psRecord->sHistoricalRequest.sHeader.aucChannelInterface,0,DEVIO_NAME_LAYER+1);
		memcpy(	psRecord->sHistoricalRequest.sHeader.aucChannelInterface,aucPcChannelName,min(strlen(aucPcChannelName),DEVIO_NAME_LAYER));

		psRecord->sHistoricalRequest.hEquipmentHandle = 0;
		psRecord->sRecord[0].usRecordType = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
		DevIOGetTime( &psRecord->sRecord[0].sTime );
		psRecord->sRecord[0].usState = psSrvStatus->sStatus.usChannel;
		psRecord->sRecord[0].usObjectType = DEVIO_DATA_BOOL;
		psRecord->sRecord[0].sValue.b = TRUE;

		DevIOLogMsg( "DevIOWriteCnxErrorToArchives", "[RID=%s Source:%s Channel:%s Status:%s Call:'%s']",
					 DevIORid2Text( DEVIO_RID_INCOMING_CONNECTION_ERROR ),
					 pszSource,
					 sDevIOId.aucName,
					 DevIOStatus2Text( psSrvStatus->sStatus.usChannel ),
					 psSrvStatus->aucEquipmentCallAddress );

		DevIOPushHisto( psRecord, sizeof( DEVIO_SRV_HISTORICAL_RECORD ), FALSE );
	}

	return usErreur;
}

USHORT DevIOWriteCnxToArchives( _PDEVIO_CNX_HISTO pCnxHisto )
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_HISTORICAL_RECORD psRecord;

	psRecord = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	memset( psRecord, 0, sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	
	// au cas ou
	if( pCnxHisto->sCnxValue.sTime.ulTimeT == 0 )
		DevIOGetTime( &pCnxHisto->sCnxValue.sTime );
	
	// S'assurer que les statuts sont compatibles lors de l'enregistrement de la deconnexion:
	// lorsque la connexion ne suit pas le cheminement normal (erreur, echecs, ...),
	// que la requete est etablie par basculement de CNX->DCNX ou DCNX->CNX et 
	// que la requete de l'etat de depart est memorise et non enregistre,
	// il arrive que le status memorise de la requete soit incompatible avec le type
	if( pCnxHisto->sCnxValue.usMemory == HISTO_RECORD_TYPE_EQUIPMENT_DCNX )
	{
		// DEVIO_CONNEXION incompatible avec une deconnexion
		if(( pCnxHisto->usStatus == DEVIO_CONNECTION ) || ( pCnxHisto->usStatus == DEVIO_OK ))
			pCnxHisto->usStatus = DEVIO_DISCONNECTION;
	}

	// "simulation" d'un historique d'1 seul enregistrement (qui contiendra le status + l'information IN/OUT)
	// differenciation avec les Data: usClientRid
	// remplissage de la struct sHistoricalRequest avec ce qui sera envoye dans szValue
	psRecord->sHistoricalRequest.sHeader.usClientRid = pCnxHisto->usLastRid;
	psRecord->usNumberOfRecords = 1;

	// call
	strcpy( psRecord->sHistoricalRequest.aucEquipmentCallAddress, pCnxHisto->sCnxValue.achCallAddress );

	// canal
	strcpy( psRecord->sHistoricalRequest.sHeader.aucChannelInterface, pCnxHisto->sCnxValue.achChannel );

	// IE (retirer le nom du serveur de l'IE)
	if( strncmp( pCnxHisto->sCnxValue.achIE, pszDevIONameServeur, strlen( pszDevIONameServeur )) == 0 )
		strcpy( psRecord->sHistoricalRequest.aucEquipmentInterface, &pCnxHisto->sCnxValue.achIE[strlen( pszDevIONameServeur )] );
	else
		strcpy( psRecord->sHistoricalRequest.aucEquipmentInterface, pCnxHisto->sCnxValue.achIE );

	// passe le nom de l'équipement dans l'adresse (si inconnu, c'est deja son adresse )
	// si c'est son nom, c'est un nom court donc strcpy suffit
	strcpy( psRecord->sHistoricalRequest.aucEquipmentAddress, pCnxHisto->sCnxValue.achEquipmentName );

	// handle equipement
	psRecord->sHistoricalRequest.hEquipmentHandle = pCnxHisto->sCnxValue.ulHandle;

	// type d'enregistrement
	psRecord->sRecord[0].usRecordType = pCnxHisto->usTypeRecord;

	// horodatage
	memcpy( &psRecord->sRecord[0].sTime, &pCnxHisto->sCnxValue.sTime, sizeof( _DEVIO_TIME ));

	// status connexion
    psRecord->sRecord[0].usState = pCnxHisto->usStatus;

	// valeur IN/OUT
	psRecord->sRecord[0].usObjectType = DEVIO_DATA_BOOL;
	psRecord->sRecord[0].sValue.b = pCnxHisto->bIn;
	
	// push de l'histo
	DevIOPushHisto( psRecord, sizeof( DEVIO_SRV_HISTORICAL_RECORD ), FALSE );

	// enregistrement fait
	pCnxHisto->usLastRecord = pCnxHisto->sCnxValue.usMemory;

	// si deconnexion, clear des informations
	if( pCnxHisto->sCnxValue.usMemory == HISTO_RECORD_TYPE_EQUIPMENT_DCNX )
		memset( &pCnxHisto->sCnxValue, 0, sizeof( _DEVIO_CNX_VALUE ));
	else
	{
		pCnxHisto->sCnxValue.usMemory = 0;
		memset( &pCnxHisto->sCnxValue.sTime, 0, sizeof( _DEVIO_TIME ));
	}

return( usErreur );
}

USHORT DevIOWriteCtrlStatusToArchives( PSZ pszEqName, USHORT usStatus, _DEVIO_TIME sTime )
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_HISTORICAL_RECORD psRecord;

	psRecord = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	memset( psRecord, 0, sizeof( DEVIO_SRV_HISTORICAL_RECORD ));

	psRecord->sHistoricalRequest.sHeader.usClientRid = DEVIO_RID_UNSOLLICITED_IOCTRL;
	strcpy( psRecord->sHistoricalRequest.aucEquipmentAddress, pszEqName );

	psRecord->sRecord[0].sValue.us = usStatus;
	psRecord->sRecord[0].usState = DEVIO_OK;
	psRecord->sRecord[0].sTime = sTime;

	DevIOPushHisto( psRecord, sizeof( DEVIO_SRV_HISTORICAL_RECORD ), FALSE );

	return usErreur;
}

USHORT DevIOSetCnxToArchives( PDEVIO_SRV_CNX psCnx, USHORT usRid, PSZ pszSource )
{
USHORT	usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassportCnx;
BOOL bHisto = FALSE;
CHAR achAction[MAX_PATH + 1];

	// recup de l'Id du canal
	usErreur = DevIOGetPassport( psCnx->sChannel.sHeader.aucName, DEVIO_NO_HANDLE, &sPassportCnx );
	sprintf( achAction, "%s", "NO archive" );

	if( usErreur != DEVIO_NOT_FOUND )
	{
		if ( sPassportCnx.sId.ulObjectNumber == ID_NULL_ENTITY )
		{
			// Ne pas archiver le canal null
			return DEVIO_OK;
		}
	}

	if( usErreur != DEVIO_NOT_FOUND )
	{
		// traitement d'une eventuelle memorisation non envoyee
		switch( usRid )
		{
		case DEVIO_RID_CONNECTION:
		case DEVIO_RID_UNSOLLICITED_CONNECTION:
			// si deconnexion memorisee
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory == HISTO_RECORD_TYPE_EQUIPMENT_DCNX )
			{
				if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] != '\0' )
					// c'est bien un archivage de deconnexion !
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
				else
				{
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
					// remplacement nom par adresse
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] == '\0' )
						strncpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName, psCnx->aucEquipmentAddress, DEVIO_LEN_OBJECT_LONG_NAME );
					
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.ulHandle = 0;
				}

				usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
				DevIOLogMsg( "DevIOSetCnxToArchives", "Archive memory" );
			}

			break;

		case DEVIO_RID_DISCONNECTION:
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
			// si connexion memorisee
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory == HISTO_RECORD_TYPE_EQUIPMENT_CNX )
			{
				if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] != '\0' )
				{
					// c'est bien un archivage de connexion !
					// le nom ne suffit pas a determiner le type connu ou inconnu (pas d'identification par call address);
					// connu seulement si l'adresse equipement + nom sont connus
					if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress[0] != '\0' )
					&& ( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] != '\0' ))
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
					else
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
				}
				else
				{
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
					// remplacement nom par adresse
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] == '\0' )
						strncpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName, psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress, DEVIO_LEN_OBJECT_LONG_NAME );
					
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.ulHandle = 0;
				}

				usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
				DevIOLogMsg( "DevIOSetCnxToArchives", "Archive memory" );
			}

			break;
		}
		
		switch( usRid )
		{
		case DEVIO_RID_CONNECTION:
			// si le dernier enregistrement n'etait pas deja une connexion
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRecord != HISTO_RECORD_TYPE_EQUIPMENT_CNX )
			{
				// si requete issue d'1 equipement
				if( psCnx->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT )
				{
					// memo d'une connexion
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory = HISTO_RECORD_TYPE_EQUIPMENT_CNX; 

					// appel sortant
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].bIn = FALSE; 
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achChannel, psCnx->sChannel.sHeader.aucName );
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achIE, psCnx->aucEquipmentInterfaceName );
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achCallAddress, psCnx->aucEquipmentCallAddress );
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName, psCnx->aucEquipmentName );
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress, psCnx->aucEquipmentAddress );
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.ulHandle = psCnx->sHeader.sPassport.sId.hObjectHandle;
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;
					DevIOGetTime( &psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime );

					// memo RID
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid = usRid;

					// type d'enregistrement connexion
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;

					// envoie de l'enregistrement
					usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
					sprintf( achAction, "%s", "Archive request" );
				}
			}

			break;

		case DEVIO_RID_UNSOLLICITED_CONNECTION:
			// si le dernier enregistrement n'etait pas deja une connexion
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRecord != HISTO_RECORD_TYPE_EQUIPMENT_CNX )
			{
				// memo d'une connexion
				psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory = HISTO_RECORD_TYPE_EQUIPMENT_CNX;

				// memo RID
				psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid = usRid;

				// appel entrant
				psCnxHisto[sPassportCnx.sId.ulObjectNumber].bIn = TRUE;

				strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achChannel, psCnx->sChannel.sHeader.aucName );

				if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achIE[0] == '\0' ) && ( psCnx->aucEquipmentInterfaceName[0] != '\0' ))
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achIE, psCnx->aucEquipmentInterfaceName );

				if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achCallAddress[0] == '\0' ) && ( psCnx->aucEquipmentCallAddress[0] != '\0' ))
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achCallAddress, psCnx->aucEquipmentCallAddress );

				//if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress[0] == '\0' ) && ( psCnx->aucEquipmentAddress[0] != '\0' ))
				//	strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress, psCnx->aucEquipmentAddress );

				// le nom de l'equipement peut etre plus "a jour" lors de la 2nde reception (=> ecrasement)
				if( psCnx->aucEquipmentName[0] != '\0' )
				{
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName, psCnx->aucEquipmentName );
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.ulHandle = psCnx->sHeader.sPassport.sId.hObjectHandle;
				}
				// idem pour l'adresse equipement
				if( psCnx->aucEquipmentAddress[0] != '\0' )
					strcpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress, psCnx->aucEquipmentAddress );

				psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;

				if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime.ulTimeT == 0 )
					DevIOGetTime( &psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime );

				// type d'enregistrement connexion (par defaut)
				psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;

				// si requete issue d'1 equipement
				if( psCnx->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT )
				{
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] != '\0' )
					{
						// le nom ne suffit pas a determiner le type connu ou inconnu (pas d'identification par call address);
						// connu seulement si l'adresse equipement est connue
						if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress[0] != '\0' )
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
						else
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
					}
					else
					{
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
						// remplacement nom par adresse
						strncpy( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName, psCnx->aucEquipmentAddress, DEVIO_LEN_OBJECT_LONG_NAME );
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.ulHandle = 0;
					}

					// envoie de l'enregistrement seulement si adresse equipement + nom sont determines
					if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentAddress[0] != '\0' )
					&& ( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.achEquipmentName[0] != '\0' ))
					{
						usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
						sprintf( achAction, "%s", "Archive request" );
					}
				}
			}

			break;

		case DEVIO_RID_DISCONNECTION:
			// si le dernier enregistrement n'etait pas deja une deconnexion
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRecord != HISTO_RECORD_TYPE_EQUIPMENT_DCNX )
			{
				// si requete issue d'1 equipement
				if( psCnx->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT )
				{
					if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid == DEVIO_RID_CONNECTION )
					|| ( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid == DEVIO_RID_UNSOLLICITED_CONNECTION ))
					{

						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;

						if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime.ulTimeT == 0 )
							DevIOGetTime( &psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime );
					}

					// memo d'une deconnexion
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;

					// memo RID
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid = usRid;

					// status
					if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus == DEVIO_OK )
					|| ( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus == DEVIO_CONNECTION ))
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;

					// type d'enregistrement INCONNU si connexion INCONNU
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord != HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN )
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;

					// envoie de l'enregistrement
					usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
					sprintf( achAction, "%s", "Archive request" );
				}
			}

			break;

		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
			// si le dernier enregistrement n'etait pas deja une deconnexion
			if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRecord != HISTO_RECORD_TYPE_EQUIPMENT_DCNX )
			{
				if(( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid == DEVIO_RID_CONNECTION )
				|| ( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid == DEVIO_RID_UNSOLLICITED_CONNECTION ))
				{
					// memo d'une deconnexion
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.usMemory = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;

					// memo RID
					psCnxHisto[sPassportCnx.sId.ulObjectNumber].usLastRid = usRid;

					// type d'enregistrement INCONNU si connexion INCONNU
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord != HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN )
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;

					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime.ulTimeT == 0 )
						DevIOGetTime( &psCnxHisto[sPassportCnx.sId.ulObjectNumber].sCnxValue.sTime );

					// enregistrement maintenant dans les cas suivants:
					// - si le status de la connexion etait DISCONNECTION (pas de connexion)
					// - requete issue d'un equipement
					// - equipement inconnu
					if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus == DEVIO_DISCONNECTION )
					{
						// status: disconnection (deja)
						usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
						sprintf( achAction, "%s", "Archive request" );
					}
					else if( psCnx->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT )
					{
						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;
						usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
						sprintf( achAction, "%s", "Archive request" );
					}
					else if( psCnxHisto[sPassportCnx.sId.ulObjectNumber].usTypeRecord == HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN )
					{
						// si disconnection
						if( psCnx->sHeader.sStatus.usChannel == DEVIO_DISCONNECTION )
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sChannel.sHeader.usStatus; //raison de la disconnexion
						else
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = DEVIO_DISCONNECTION; // force a disconnection

						psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sChannel.sHeader.usStatus;
						usErreur = DevIOWriteCnxToArchives( &psCnxHisto[sPassportCnx.sId.ulObjectNumber] );
						sprintf( achAction, "%s", "Archive request" );
					}
					else
					{
						// memo du status pour envoie futur
						if(( psCnx->sChannel.sHeader.usStatus == DEVIO_OK )
						|| ( psCnx->sChannel.sHeader.usStatus == DEVIO_CONNECTION ))
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sHeader.sStatus.usChannel;
						else
							psCnxHisto[sPassportCnx.sId.ulObjectNumber].usStatus = psCnx->sChannel.sHeader.usStatus;
					}
				

				}
			}

			break;
		}
	}
	else
		DevIOLogMsg( "DevIOSetCnxToArchives", "Channel not found %s", psCnx->sChannel.sHeader.aucName );

	DevIOLogMsg( "DevIOSetCnxToArchives", "%s [RID=%s Source:%s Channel:%s Status:%s/%s Equipment:'%s' Address:'%s' Call:'%s' IE:'%s' type:%u]",
				 achAction,
				 DevIORid2Text( usRid ),
				 pszSource,
				 psCnx->sChannel.sHeader.aucName,
				 DevIOStatus2Text( psCnx->sChannel.sHeader.usStatus ),
				 DevIOStatus2Text( psCnx->sHeader.sStatus.usChannel ),
				 psCnx->aucEquipmentName,
				 psCnx->aucEquipmentAddress,
				 psCnx->aucEquipmentCallAddress,
				 psCnx->aucEquipmentInterfaceName,
				 psCnx->sHeader.sPassport.sId.usObjectType );


return( usErreur );	
}


DEVIO_API USHORT DevIOSetArchiveLife(ULONG ulNumberOfDay)
{
USHORT usErreur=DEVIO_OK;
	
	if(ulNumberOfDay == DEVIO_UNSIGNIFIANT)
	{
		ulDureeVie = DEVIO_UNSIGNIFIANT; // soit 49710 jours, soit 137 ans..
	}
	else
	{
		ulDureeVie = ulNumberOfDay * 24 * 3600 ; // en secondes
	}


return(usErreur);
}

DEVIO_API PSZ DevIOSetGetArchivePath(PSZ pszArchivePath)
{
	if(pszArchivePath && (strlen(pszArchivePath) < MAX_PATH ))
	{
		strcpy(pszRepertoireArchive,pszArchivePath);
	}

return(pszRepertoireArchive);
}

DEVIO_API USHORT DevIOArchive(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										   enum e_DEVIO_IOCTRL usStartStop,
										   _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;
			}

			switch(usStartStop)	
			{
			case DEVIO_START:
				sPassport.sMem.psHeader->ulClients |= DEVIO_EXCEL  ;
				break;
			case DEVIO_STOP:
				sPassport.sMem.psHeader->ulClients &= ~DEVIO_EXCEL ;
				break;
			default:
				usErreur = DEVIO_BAD_PARAMETERS;
				break;
			}
		}
	}

return(usErreur);
}


/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/
USHORT DevioArchivesStop ()
{
USHORT	usError = DEVIO_OK;
USHORT usCmpDllArchives = 0;

	// redescendre les dernieres archives en mémoire
	StopTimer (usIdxTimerArchives);

	if (HdlFichier != 0)
		fclose(HdlFichier);

	ArchLibereCache ();

	// Archivages dans d'autres formats que le format standard..
	for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
		usCmpDllArchives++)
	{
		// pas d'arguments supportés à ce jour, ouverture pour le futur
		sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBClose();
	}

return (usError);
}
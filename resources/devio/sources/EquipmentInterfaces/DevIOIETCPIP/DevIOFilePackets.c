/******************************************************************************/
//
// NOM DU FICHIER: DevIOTCPIPIESendFile.C			
//								
//   COMMENTAIRES:				
//
//   Fichier interfaces TCP/IP sur TCP/IP.
//
// Fonction d'émission de fichiers par FTP
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			08/02/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"

typedef struct _DevIOFileHeaderPaquet{
	UCHAR	pszFileSource[MAX_PATH+1];	// fichier source de la découpe
	ULONG	ulNumberOfPackets;			// nombre de fichiers après découpe
	UINT    uiSizeOfPacket;				// taille d'un fichier paquet en octets
}_DEVIO_FILE_HEADER_PACKET,*_PDEVIO_FILE_HEADER_PACKET;


PSZ DevIOPathFile2File(PSZ pszPathFileIn,PSZ pszFileOut)
{
PSZ		pszSlash = NULL;
PSZ		pszLastSlash = NULL;

	while(pszSlash = strstr(pszPathFileIn,"\\") )
	{
		pszLastSlash= pszSlash;
		pszPathFileIn = pszSlash+1 ;
	}

	if(pszLastSlash)
	{
		// on a le dernier slash de la chaîne : donc derrière le fichier
		strcpy(pszFileOut,pszLastSlash+1);
	}
	else
	{
		// pas de slash donc directement un fichier
		strcpy(pszFileOut,pszPathFileIn);
	}

return(pszFileOut);
}

PSZ DevIOPathFile2Path(PSZ pszPathFileIn,PSZ pszPathOut)
{
PSZ		pszSlash = NULL;
PSZ		pszLastSlash = NULL;
PSZ pszPathFileTmp = pszPathFileIn;

	while(pszSlash = strstr(pszPathFileTmp,"\\") )
	{
		pszLastSlash= pszSlash;
		pszPathFileTmp = pszSlash+1 ;
	}

	if(pszLastSlash)
	{
		// on a le dernier slash de la chaîne : donc  le répertoire est avant
		strncpy(pszPathOut,pszPathFileIn,pszLastSlash-pszPathFileIn);
	}
	else
	{
		// pas de slash donc directement un fichier : donc pa sde répertoire
		strcpy(pszPathOut,"");
	}

return(pszPathOut);
}

VOID DeleteAllFile(PSZ pszDirFileFiltered)
{
HANDLE      hRecherche  =NULL  ;// Handle de la recherche
UCHAR   achRepFileDelete[MAX_PATH+1] ;
UCHAR   achDir[MAX_PATH+1] ;
WIN32_FIND_DATA sFileInfos ;// Informations sur le fichier trouvé.
BOOL   bTrouve;
size_t usCmp;
			
	//  * recherche du premier job:
    hRecherche = FindFirstFile(pszDirFileFiltered,&sFileInfos);
		
	if(hRecherche != INVALID_HANDLE_VALUE)
	{
	    // Il existe au moins un fichier job.
		// on isole le répertoire, si existant
		strcpy(achDir,pszDirFileFiltered);

		for(usCmp =  strlen(pszDirFileFiltered-1); usCmp > 0 ; usCmp--)
		{
			if(achDir[usCmp] == '\\')
			{
				// on a trouvé la fin du répertoire.
				achDir[usCmp] = 0 ;
				break;
			}
		}

		if(usCmp == 0)
		{
			// il n'y a pas de répertoire
			strcpy(achDir,"");
		}

		do{
			// on détruit le fichier :
			sprintf(achRepFileDelete,"%s\\%s",achDir,sFileInfos.cFileName);
			DeleteFile(achRepFileDelete);

			// Suite de la recherche :
			bTrouve = FindNextFile(hRecherche,&sFileInfos);

		}while(bTrouve);

	// fermeture de la recherche
    FindClose(hRecherche);
	}
}

VOID DevIoFilePacketDelete(PSZ pszDirFilePacket)
{
UCHAR szDirFilePacketWithExtention[MAX_PATH+1];

	// vider le répertoire temporaire.. la découpe n'a pa eu lieu.
	// vider tous les fichiers avec extension = numéro du paquet..
	
	// !!! mettre un zéro dans 'extension pour ne pas détruire le fichier d'origine....
	//@@ED 29102003 pour les fenêtres 
	//sprintf(szDirFilePacketWithExtention,"del %s.0*",pszDirFilePacket);
	//system(szDirFilePacketWithExtention);
	
	sprintf(szDirFilePacketWithExtention,"%s.0*",pszDirFilePacket);
	DeleteAllFile(szDirFilePacketWithExtention);
}


// découpe d'un fichier (pszDirFileName) en N fichiers de taille paramétrable(ulSizePaket)
// Les fichiers son numérotés de 1 à N (dans leur extension ) et un fichier d'extension .000  contient
// toutes les informations utiles à la découpe et reconstitution par le récepteur DevIOIETCPIP.
// On peut préciser le premier fichier a génerer pour la découpe (dans le cas d'une reprise 
// sur erreur de transfert,pour éviter de recommencer au debut du fichier...
USHORT DevIOFile2Packets(PSZ pszDirFileSource,PSZ pszDirTmp,UINT uiSizePaket,PULONG pulStartPacket,
						 PULONG pulNumberOfPackets,PSZ pszDirFilePacket,BOOL bScreen)
{
USHORT usErreur = DEVIO_OK ;
FILE *hDirFileSource;
FILE *hDirFilePacket;
ULONG ulCmpPacket  ; // compteur des fichiers "paquets". le premier est d'extension ".00001"
time_t ulTimeT = 0; // heure en seconde
ULONG ulGetTickCount;
CHAR  szDirFilePacketWithExtention[MAX_PATH+1];
_DEVIO_FILE_HEADER_PACKET sFileHeader ;
PBYTE pbyPaquet;
UINT uiNbRead;
UINT uiNbWrite;
CHAR  szFile[MAX_PATH+1];
CHAR pszFileOut[MAX_PATH+1];
ULONG ulSizeFile = 0L;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Fichier <%s>, Taille des Paquets <%lu>, Start %lu",
				pszDirFileSource,uiSizePaket,*pulStartPacket);

	// pour la création d'un nom en fichier dynamique : date/heure en secondes et 
	// milliseconde depuis le lancement..
	time(&ulTimeT);
	ulGetTickCount = GetTickCount();

	// allocation mémoire pour la lecture des paquets
	pbyPaquet = DevIOMemAlloc((ULONG)uiSizePaket );

	if(pbyPaquet)
	{
		// ouverture du fichier à découper
		hDirFileSource = fopen(pszDirFileSource,"rb");

		if(hDirFileSource)
		{
			if(*pulStartPacket == 0 )
			{
				// le premier paquet est le 1 : le zéro est transmis en fin
				*pulStartPacket = 1 ;
			}

			ulCmpPacket = 1 ; // premier fichier paquet d'extension .00001

			do{
				// fichier paquet ouvert..
				// lecture d'un paquet d'octets dans le fichier
				uiNbRead = fread(pbyPaquet,1,uiSizePaket,hDirFileSource);

				if((ulCmpPacket >= *pulStartPacket) && (uiNbRead))
				{	
					// on demande ce paquet
					// on ouvre le fichier associé au paquet N (fichier sans extension)
//	@@				strcpy(pszDirFilePacket,pszDirFileSource);
					sprintf(pszDirFilePacket,"%s\\%s",pszDirTmp,
										DevIOPathFile2File(pszDirFileSource,pszFileOut));
													

					//sprintf(pszDirFilePacket,"%s\\%lu%lu",pszDirTmp,ulTimeT,ulGetTickCount%1000);
					// et fichier avec extension = numéro du paquet..
					sprintf(szDirFilePacketWithExtention,"%s.%05lu",pszDirFilePacket,ulCmpPacket);
					
					hDirFilePacket = fopen(szDirFilePacketWithExtention,"wb");

					if(hDirFilePacket)
					{
						if(uiNbRead)
						{
							// on a lu des données
							// on lécrit dans le fichier associé au paquet								
							uiNbWrite = fwrite(pbyPaquet,1,uiNbRead,hDirFilePacket);
							
							ulSizeFile += uiNbWrite ;

							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Paquet %lu Size %lu SizeFile %lu",
												ulCmpPacket,uiNbWrite,ulSizeFile);
							
							ulCmpPacket += 1 ;
						}

					// fermeture de ce paquet ;
					fclose(hDirFilePacket);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur sur le paquet <%s>",szDirFilePacketWithExtention);

						usErreur = DEVIO_SYSTEM_ERROR ;
					}
				}
				else
				{
					if(uiNbRead)
					{
						// on saute ce paquet... qui a déjà était transmis
						ulCmpPacket += 1 ;
					}
				}

			}while((uiNbRead) && (!usErreur) );


			if(!usErreur)
			{
				// découpe terminée, on construit un dernier paquet avec les informations utiles
				// a la recomposition du fichier sur le récepteur.
				// et fichier avec extension = numéro du paquet = 0..
				sprintf(szDirFilePacketWithExtention,"%s.%05lu",pszDirFilePacket,0);
				hDirFilePacket = fopen(szDirFilePacketWithExtention,"wb");

				if(hDirFilePacket)
				{
					// mémoriser le nom du fichier d'origine
					strcpy(sFileHeader.pszFileSource,DevIOPathFile2File(pszDirFileSource,szFile)) ;
					// mémoriser la taille des paquets
					sFileHeader.ulNumberOfPackets = ulCmpPacket ;
					//mémoriser le nombre de paquets
					sFileHeader.uiSizeOfPacket = uiSizePaket;

					uiNbWrite = fwrite(&sFileHeader,1,sizeof(sFileHeader),hDirFilePacket );

				fclose(hDirFilePacket);
				}
			}
			else
			{
				// vider le répertoire temporaire.. la découpe n'a pa eu lieu.
				// vider tous les fichiers avec extension = numéro du paquet..
				DevIoFilePacketDelete(pszDirFilePacket);
			}


			// fermeture du fichier à découper
			fclose(hDirFileSource);
		}
		else
		{
			usErreur = DEVIO_NO_DATA;
		}
	
		// libération du paquet en mémoire
		DevIOMemFree(pbyPaquet);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}


	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Decoupe de <%s>, status %s ", pszDirFileSource,DevIOStatus2Text(usErreur) );

	if(!usErreur)
	{
		*pulNumberOfPackets	= ulCmpPacket ;
	}
	else
	{
		*pulNumberOfPackets = 0 ;
	}

return(usErreur);
}


// cette fonction reconstitu une fichier source ( pszDirFileSource) à partir des paquets
// reçus. Les paquest sont de noms de fichiers (pszDirFilePacket) avec une extension de type
// .xxxxx ou xxxx représente le nombre de paquets résultant de la découpe de  ( pszDirFileSource).
// le fichier (pszDirFilePacket.00000), transmis en dernier, comporte les informations de la découpe.

USHORT DevIOPackets2File(PSZ pszFilePacket,PSZ pszDirTmp,PSZ pszDirFileReceive,BOOL bScreen)
{
USHORT usErreur = DEVIO_OK ;
FILE *hDirFileSource;
FILE *hDirFilePacket;
FILE *hDirFilePacket0;
ULONG ulCmpPacket  ; // compteur des fichiers "paquets". le premier est d'extension ".00001"
CHAR  szDirFilePacketWithExtention[MAX_PATH+1];
CHAR  szDirFilePacket[MAX_PATH+1];
_DEVIO_FILE_HEADER_PACKET sFileHeader ;
PBYTE pbyPaquet;
INT uiNbRead;
INT uiNbWrite;
ULONG ulSizeFile = 0L;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Reconstitution des paquets <%s>",pszFilePacket);
	
	// on ouvre le paquet entête d'extension .00000
	sprintf(szDirFilePacketWithExtention,"%s\\%s.%05lu",pszDirTmp,pszFilePacket,0);

	hDirFilePacket0 = fopen(szDirFilePacketWithExtention,"rb");

	if(hDirFilePacket0)
	{
		uiNbRead = fread(&sFileHeader,1,sizeof(sFileHeader),hDirFilePacket0 );

		// nom du fichier reçu, réassemblé
		sprintf(pszDirFileReceive,"%s\\%s",pszDirTmp,sFileHeader.pszFileSource) ;

		// l'ouvrir en écriture pour reconsititution...
		hDirFileSource = fopen(pszDirFileReceive,"wb");

		if(hDirFileSource)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Reconstitution de <%s> a partir de %lu paquets",pszDirFileReceive,
														sFileHeader.ulNumberOfPackets);

			// allocation mémoire pour la lecture des paquets
			pbyPaquet = DevIOMemAlloc((ULONG)sFileHeader.uiSizeOfPacket);

			if(pbyPaquet)
			{
				// le premier paquet est le fichier d'extension 00001...
				// le dernire est d'extension 0000 et ne sert pas au fichier recu.. 
				// ce sont les infos qui caractérisent le transfert
				for(ulCmpPacket = 1  ; ulCmpPacket < sFileHeader.ulNumberOfPackets ;ulCmpPacket++ )
				{
					// on ouvre le paquet N
					sprintf(szDirFilePacketWithExtention,"%s\\%s.%05lu",
											pszDirTmp,pszFilePacket,ulCmpPacket);

					hDirFilePacket = fopen(szDirFilePacketWithExtention,"rb");

					if(hDirFilePacket)
					{
						uiNbRead = fread(pbyPaquet,1,sFileHeader.uiSizeOfPacket,hDirFilePacket );

						if(uiNbRead)
						{
							// ok on restituer le fichier d'origine
							// on l'enregistre dans le fichier source								
							uiNbWrite = fwrite(pbyPaquet,1,uiNbRead,hDirFileSource);		

							ulSizeFile += uiNbWrite ;

							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Paquet %lu Size %lu SizeFile %lu",
												ulCmpPacket,uiNbWrite,ulSizeFile);
						}
					
					fclose(hDirFilePacket);
					}	
					else
					{
						usErreur = DEVIO_NO_DATA ;
						// un paquet manque, anormal.. on arrête et supprime tout...
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Il manque un paquet %s",
												szDirFilePacketWithExtention);

						break;
					}
				}
			
			// libéréer la memoire utile au paquet
			DevIOMemFree(pbyPaquet);
			}
			
		
		fclose(hDirFileSource);
		}
		else
		{
			//JR on n'a pas pu ouvrir le fichier en écriture
			usErreur = DEVIO_NO_DATA ;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Echec a l'ouverture du fichier : %s",pszDirFileReceive);

		}

	fclose(hDirFilePacket0);
	}
	else
	{
		usErreur = DEVIO_NO_DATA ;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Echec a l'ouverture du fichier : %s",szDirFilePacketWithExtention);

	}

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Reconsitution de <%s>, status %s ", pszFilePacket,DevIOStatus2Text(usErreur) );
	
	sprintf(szDirFilePacket,"%s\\%s",pszDirTmp,pszFilePacket);
	DevIoFilePacketDelete(szDirFilePacket);

return(usErreur);
}


// cette fonction indique si un fichier découpé est arrivé en entier
BOOL DevIONotifyEndOfPackets(PSZ pszDirTmp,PSZ pszDirFilePacket)
{
BOOL bTrouve = FALSE ;
WIN32_FIND_DATA sFilePaquetInfos ;// Informations sur le fichier trouvé.
CHAR achRepFilePacket[MAX_PATH+1];
HANDLE      hRecherche  =NULL  ;// Handle de la recherche
PCHAR pcExtention;
BOOL bNext;

	// Initialisation de la recherche 
	// on recherche les fichier de type xxxx.00000, entetes des découpes, transféres en fin..
    sprintf(achRepFilePacket,"%s\\*.00000",pszDirTmp);
    
	//  * recherche du premier job:
    hRecherche = FindFirstFile(achRepFilePacket,&sFilePaquetInfos);

    if(hRecherche != INVALID_HANDLE_VALUE)
    {
		bNext = FALSE ; // pour la scrutation de tout les fichiers tant que non complet

		do{
			// le fichier est-il complet : sa taille est connue puisque fixée par
			// la structure
			if(sFilePaquetInfos.nFileSizeLow == sizeof(_DEVIO_FILE_HEADER_PACKET ) )
			{
				// Il existe au moins un fichier job.
				bTrouve = TRUE;
				// fournir en sortie le nom sans extension
				strcpy(pszDirFilePacket,sFilePaquetInfos.cFileName);
				if(pcExtention = strstr(pszDirFilePacket,".00000") )
					{
					// on remplace par une fin de chaine
					*pcExtention =0 ;
					}
			}
			else
			{
				// le fichier ,'est pas complet... on passe au suivant
				bNext = FindNextFile(hRecherche,&sFilePaquetInfos);
			}

		}while(!bTrouve && bNext);
    }

	if(hRecherche != NULL )
    {
        // Fin de la recherche :
		FindClose(hRecherche);
    }

return(bTrouve);
}

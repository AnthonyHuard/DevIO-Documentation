/******************************************************************************/
//
// NOM DU FICHIER: Task.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des Groupes
//
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    B.GRECO			09/01/2004
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIODBManagement.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"

#define DEVIO_PREFIXE_FILE_GROUP "tsk"

_DEVIO_GROUPLINK sDevIOGroupLink;

USHORT DevIOUpDateGroupFile()
{
   	USHORT   usError = DEVIO_OK;
   	UCHAR    aucNameFile[MAX_PATH+1] ;
   	ULONG    ulTailleFile;

	if(_stricmp(sDevIODb[DEVIO_GROUP].aucName,DEVIO_DB_NO_NAME)!=0)
	{
		// on ouvre le fichier
		sprintf(aucNameFile,"%s\\%s", sDevIOInitialisation.pszDataBase,
							sDevIODb[DEVIO_GROUP].aucName);

   		ulTailleFile = (ULONG)(sDevIODb[DEVIO_GROUP].ulNumber) *
						(ULONG)(sDevIODb[DEVIO_GROUP].usSizeofStruct) ;

		usError = DevIOUnLoadFile(aucNameFile, DEVIO_GROUP,
								(PCHAR)(sDevIODb[DEVIO_GROUP].sMem.pVoid),
								ulTailleFile,
								0,TRUE);
	}
	return(usError);
}

USHORT DevIOUpDateGroupLinkFile()
{
CHAR	aucNameFile[MAX_PATH];
USHORT usErreur = DEVIO_OK;
ULONG	ulTailleFile;

	// on ouvre le fichier des grouplink
	sprintf(aucNameFile,"%s\\%s", sDevIOInitialisation.pszDataBase
								,DEVIO_DB_FILE_GROUPLINK);

   	ulTailleFile = (ULONG)(sDevIOGroupLink.ulNumber) *
					(ULONG)sizeof(_DEVIO_OBJECTGROUP_LINK) ;

	usErreur  = DevIOUnLoadFile(aucNameFile, 0,
							(PCHAR)(sDevIOGroupLink.psGroupLink),
							ulTailleFile,
							0,TRUE);
	return (usErreur);
}

USHORT	DevIOUpDateGroup(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_GROUP psDBGroup)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_GROUP	psGroup;						// mémoire image des groupes
time_t ullTime = 0;

	psGroup = &sDevIODb[DEVIO_GROUP].sMem.psGroup[sPassport.sId.ulObjectNumber] ;
	
	// header commun au entité
	strcpy(psGroup->sHeader.aucName,sPassport.sId.aucName);
	psGroup->sHeader.hHandle = sPassport.sId.hObjectHandle ;
	
	// pas d'extension, calback, routage : peuvent être initialisés avec les fonctions
	// de mise à jour associées...
	psGroup->sHeader.pExtension = NULL ;
	psGroup->sHeader.psFctCallBack = NULL ;
	psGroup->sHeader.psOutputLink = NULL;
	// datation de création
	ullTime = psGroup->sHeader.sTime.ulTimeT;
	psGroup->sHeader.sTime.ulTimeT = time(&ullTime);
	psGroup->sHeader.sTime.usMs = 0;

	// clients : OPC, DDE..
	psGroup->sHeader.ulClients = psDBGroup->sHeader.ulClients ;
	// famille pour les événements
	psGroup->sHeader.usEvenFamilly = psDBGroup->sHeader.usEvenFamilly ; 
	// statut par défaut
	psGroup->sHeader.usStatus = psDBGroup->sHeader.usStatus ;


	usErreur = DevIOUpDateGroupFile();

	// CT 090807: la maj du dico est faite a la fin de la fonction appelante
	//usErreur = DevIOUpDateDicoFile();


return(usErreur);
}

USHORT	DevIoDBSuppressGroup(_DEVIO_PASSPORT sPassport)		
{
USHORT usErreur = DEVIO_BAD_CONFIG ;
_PDEVIO_GROUP	psGroup;						// mémoire image des taches plannifiées 
ULONG ulCmp;

	psGroup = &sDevIODb[DEVIO_GROUP].sMem.psGroup[sPassport.sId.ulObjectNumber] ;

	// supprimer le groupe et l'entite associe dans la table GroupLink
	for(ulCmp = 0 ; ulCmp < sDevIOGroupLink.ulNumber ; ulCmp++)
	{
		// si c'est le groupe a supprimer
		if(sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber == sPassport.sId.ulObjectNumber ) 
		{
			// c'est le groupe : on élimine le lien 
			sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber = DEVIO_UNSIGNIFIANT;
			sDevIOGroupLink.psGroupLink[ulCmp].ulObjectNumber = DEVIO_UNSIGNIFIANT;
		}
	}
	// sauvegarder la table des liens
	usErreur = DevIOUpDateGroupLinkFile();

	// Supprimer le handle dans le dico 
	// cad mettre à vide le nom 
	psDevIODico[psGroup->sHeader.hHandle].aucName[0] = 0;

	// maj du fichier DICO
	// CT 090807: la maj du dico est faite a la fin de la fonction appelante
	//usErreur = DevIOUpDateDicoFile();

	psGroup->sHeader.hHandle = DEVIO_NO_HANDLE;	
	// maj du fichier Task
	usErreur = DevIOUpDateGroupFile();

return(usErreur);
}

DEVIO_API USHORT DevIOAddObjectGroup(
		PSZ pszGroupName,_DEVIO_OBJECT_HANDLE	hDevIOGroupHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
		BOOL bExclusively,
		_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
ULONG ulCmp,ulCmpFree;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport ;
UCHAR pszNameOrigine[DEVIO_LEN_OBJECT_LONG_NAME +1];

	ulCmpFree = DEVIO_UNSIGNIFIANT;

	usErreur = DevIoDBLock("DevIOAddObjectGroup");

	if(!usErreur)
	{
		// obtenir le passport de l'entité a ajouter au groupe
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			for(ulCmp = 0 ; ulCmp < sDevIOGroupLink.ulNumber ; ulCmp++)
			{
				// on regarde si l'entité est dans la table, 
				// il peut y avoir plusieurs enregistrement pour une même entité...
				if((sDevIOGroupLink.psGroupLink[ulCmp].ulObjectNumber == 
						sPassport.sId.ulObjectNumber ) &&
					(sDevIOGroupLink.psGroupLink[ulCmp].usObjectType == 
						sPassport.sId.usObjectType ))
				{
					if(bExclusively)
					{
						// on  veut que l'entite n'appartient à un seul groupe
						usErreur = DEVIO_GROUP_OBJECT_EXIST;
						// on ne peut pas le faire
						// on indique en retour le groupe
						if(psDevIOId)
						{
							// on retourne le groupe auquel appartient l'entite
							usErreur = DevIONumType2Handle(
								DEVIO_GROUP,
								sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber,
											&psDevIOId->hObjectHandle);
							if(!usErreur)
							{
								usErreur = DevIOGetIdentity(pszNameOrigine,
														psDevIOId->hObjectHandle,
														psDevIOId);
								usErreur = DEVIO_GROUP_OBJECT_EXIST;
							}
						}
						break;
					}
				}
				else
				{
					if(sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber == DEVIO_UNSIGNIFIANT)
					{
						// on repère cette place
						ulCmpFree = ulCmp ;
					}
				}
			}	
		}

		if(!usErreur)
		{
			if(ulCmpFree == DEVIO_UNSIGNIFIANT)
			{
				if(sDevIOGroupLink.ulNumber)
				{
					// pas de place de libre : il faut réalouer et prendre le dernier
					sDevIOGroupLink.psGroupLink = MemRealloc(sDevIOGroupLink.psGroupLink,
																(sDevIOGroupLink.ulNumber+1)*
																sizeof(_DEVIO_OBJECTGROUP_LINK));
				}
				else
				{
					// pas de place de libre : il faut allouer
					sDevIOGroupLink.psGroupLink = MemAlloc((sDevIOGroupLink.ulNumber+1)*
																sizeof(_DEVIO_OBJECTGROUP_LINK));
				}

				if(sDevIOGroupLink.psGroupLink )
				{
					ulCmpFree = sDevIOGroupLink.ulNumber; // le nouveau
					// un en plus
					sDevIOGroupLink.ulNumber += 1 ;
				}
			}

			usErreur = DevIOGetIdentity(pszGroupName,
											hDevIOGroupHandle,
											&sDevIOId);
			if(!usErreur)
			{
				sDevIOGroupLink.psGroupLink[ulCmpFree].usGroupNumber = sDevIOId.ulObjectNumber;
				sDevIOGroupLink.psGroupLink[ulCmpFree].usObjectType = sPassport.sId.usObjectType;
				sDevIOGroupLink.psGroupLink[ulCmpFree].ulObjectNumber = sPassport.sId.ulObjectNumber;

				//sauvegarder dans le fichier
				usErreur = DevIOUpDateGroupLinkFile();

				if(psDevIOId)
				{
					// on retourne le groupe
					*psDevIOId = sDevIOId;
				}
			}
		}

		DevIoDBUnLock("DevIOAddObjectGroup");
	}
return (usErreur);
}


DEVIO_API USHORT DevIOSuppressObjectGroup(
		PSZ pszGroupName,_DEVIO_OBJECT_HANDLE	hDevIOGroupHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
		_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport,sPassportGroup;
ULONG	ulCmp;

	usErreur = DevIoDBLock("DevIOSuppressObjectGroup");

	if(!usErreur)
	{
		// obtenir le passport de l'entite 
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			// obtenir le passport du group
			usErreur = DevIOGetPassport(pszGroupName,hDevIOGroupHandle,&sPassportGroup) ;

			if(usErreur != DEVIO_NOT_FOUND)
			{
				for(ulCmp = 0 ; ulCmp < sDevIOGroupLink.ulNumber ; ulCmp++)
				{
					// on cherche l'entite du groupe
					if((sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber == 
							sPassportGroup.sId.ulObjectNumber ) &&
						(sDevIOGroupLink.psGroupLink[ulCmp].ulObjectNumber == 
							sPassport.sId.ulObjectNumber ) &&
						(sDevIOGroupLink.psGroupLink[ulCmp].usObjectType == 
							sPassport.sId.usObjectType )) 					
					{
						// on supprime l'enregistrement 
						sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber = DEVIO_UNSIGNIFIANT;
						sDevIOGroupLink.psGroupLink[ulCmp].ulObjectNumber = DEVIO_UNSIGNIFIANT;
					}
				}
			}
		}

		DevIoDBUnLock("DevIOSuppressObjectGroup");
	}
return(usErreur);
}

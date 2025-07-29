/******************************************************************************/
//
// NOM DU FICHIER: DBAcces.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'accès aux tables de la mémoire data base
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			03/07/2003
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

#include "DevIO_srv.h"
#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"

#include "DevioArchives.h"


DEVIO_API USHORT DevIOGetObjectHeader(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
                                                  _PDEVIO_OBJECT_HEADER psObjectHeader,
                                                  _PDEVIO_ID psDevIOId)
{
USHORT usErreur= DEVIO_BAD_PARAMETERS;
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		usErreur = DevIoDBLock("DevIOGetObjectHeader");

		if(!usErreur)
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

				if(psObjectHeader)
				{
					*psObjectHeader = *(sPassport.sMem.psHeader) ;
				}
			}

		DevIoDBUnLock("DevIOGetObjectHeader");
		}
	}

return(usErreur);
}



/***E0***********************************************************************
 *																			*
 *  TECHNILOG                                                               *
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du fichier 			   : DEVIOMUTEX.C 							*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 10/032006								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description :	Gestion des Mutex sous Windows							*
 *																			*
 *																			*
 ****E5**********************************************************************

/****************************************************************************
 *							 Liste des Includes 							*
 ****************************************************************************/
#define _DEVIO_KIT_

#include <Windows.h>

#include <stdio.h>
#include <string.h>

#include "DevIO.h"
#include "DevIOKit.h"
VOID    ExtractBackslash(PCHAR  pchNom,
                         PCHAR  pchBuffer,
                         USHORT usTailleMax)
{
USHORT  usIdx;
USHORT  usCmp =0;

memset(pchBuffer,0,usTailleMax);

// extraction de tous les caractères '\'
for(usIdx=0;usIdx < usTailleMax;usIdx++)
    {
    if(pchNom[usIdx] != '\\' && pchNom[usIdx] != '.')
        {
        pchBuffer[usCmp] = pchNom[usIdx];
        usCmp++;
        }
    }
}


DEVIO_KIT USHORT DevIOMutexCreate(PSZ pszSemName, BOOL bGlobal,PHANDLE phMutex)
{
USHORT				usErreur;
PCHAR				pchSemName;
SECURITY_ATTRIBUTES *psSecurityAttributs;
SECURITY_ATTRIBUTES sSecurityAttributs;
SECURITY_DESCRIPTOR sSecurityDescriptor;      

	if(bGlobal)
	{
		pchSemName = (PCHAR)DevIOMemAlloc((ULONG)strlen("Global\\")+
				                     (ULONG)strlen(pszSemName)+1);
		if(pchSemName)
		{
			strcpy(pchSemName,"Global\\");
		}

		// Initialisation du descripteur de sécurité
		InitializeSecurityDescriptor (&sSecurityDescriptor, SECURITY_DESCRIPTOR_REVISION);      

		// Ajout d'une liste de contrôle d'accès nulle
		SetSecurityDescriptorDacl (&sSecurityDescriptor, TRUE, (PACL)NULL, FALSE);      
		

		// Positionnement du flag pour pouvoir hériter du handle
		sSecurityAttributs.bInheritHandle = TRUE;
		sSecurityAttributs.nLength = sizeof(SECURITY_ATTRIBUTES);
		sSecurityAttributs.lpSecurityDescriptor = &sSecurityDescriptor;

		psSecurityAttributs = &sSecurityAttributs;
	}
	else
	{
		pchSemName = (PCHAR)DevIOMemAlloc((ULONG)strlen(pszSemName)+1);
		if(pchSemName)
		{
			strcpy(pchSemName,"");
		}

		// On prend des attributs de sécurité par défaut
		psSecurityAttributs = NULL;
	}

    if(pchSemName  != NULL)
	{
        ExtractBackslash(pszSemName,
                         &pchSemName[strlen(pchSemName)],
                         (USHORT)strlen(pszSemName));

        *phMutex = CreateSemaphore(  psSecurityAttributs,  
                                   1/*0*/,          // sémaphore créé libre. 
                                   1,          // 1 utilisateur max
                                   pchSemName);// Name of the semaphore.
    
        usErreur =((*phMutex)!=NULL)? DEVIO_OK :DEVIO_SYSTEM_ERROR;

        DevIOMemFree(pchSemName);
        pchSemName = NULL;
	}
    else
	{
        usErreur = DEVIO_SYSTEM_ERROR;
	}

return usErreur;
}

DEVIO_KIT USHORT DevIOMutexOpen(PSZ pszSemName, BOOL bGlobal,PDEVIO_MUTEX phMutex)
{
USHORT  usErreur;
PCHAR   pchSemName;

	if(bGlobal)
	{
		pchSemName = (PCHAR)DevIOMemAlloc((ULONG)strlen("Global\\")+
				                     (ULONG)strlen(pszSemName)+1);
		if(pchSemName)
		{
			strcpy(pchSemName,"Global\\");
		}
	}
	else
	{
		pchSemName = (PCHAR)DevIOMemAlloc((ULONG)strlen(pszSemName)+1);
		if(pchSemName)
		{
			strcpy(pchSemName,"");
		}
	}

    if(pchSemName  != NULL)
	{
        ExtractBackslash(pszSemName,
                         &pchSemName[strlen(pchSemName)],
                         (USHORT)strlen(pszSemName));

        *phMutex = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE,
                               FALSE,
                               pchSemName);

        usErreur =((*phMutex)!=NULL)? DEVIO_OK : DEVIO_ERROR_OPEN;

        DevIOMemFree(pchSemName);
        pchSemName = NULL;
	}
    else
	{
        usErreur = DEVIO_SYSTEM_ERROR;
	}

return usErreur;
}


DEVIO_KIT USHORT DevIOMutexRelease(DEVIO_MUTEX hMutex)
{
BOOL    bSucces;

    bSucces = ReleaseSemaphore(hMutex,1,NULL);
    
return (bSucces == TRUE)? DEVIO_OK:DEVIO_SYSTEM_ERROR ;
}

/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : APIRIC           							    *
 *	 Nom Fonction			: DosCloseSem                                   *
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:                                                       *
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *		0                                                                   *
 *                                                                          *
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 *																			*
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOMutexClose(DEVIO_MUTEX hMutex)
{
BOOL    bSucces;

    bSucces   =  CloseHandle(hMutex);

return (bSucces == TRUE)?DEVIO_OK:DEVIO_SYSTEM_ERROR ;
}

DEVIO_KIT USHORT DevIOMutexRequest(DEVIO_MUTEX hMutex, LONG lTimeOut)
{
DWORD   dwEvent;
USHORT  usErreur;

    dwEvent = WaitForSingleObject(hMutex,lTimeOut);
    switch(dwEvent)
        {
    case    WAIT_FAILED:
        usErreur = DEVIO_SYSTEM_ERROR;
        break;
    case    WAIT_OBJECT_0:
        usErreur = DEVIO_OK;
        break;
    case    WAIT_TIMEOUT:
        usErreur = DEVIO_TIMEOUT_RESPONSE;
        break;
    default:
        usErreur = DEVIO_SYSTEM_ERROR;
        break;    
        }

return usErreur;
}

DEVIO_KIT USHORT DevIOMutexReserve(DEVIO_MUTEX hMutex)
{
DWORD   dwEvent;
USHORT  usErreur;

    dwEvent = WaitForSingleObject(hMutex,0);

    switch(dwEvent)
    {
    case    WAIT_FAILED:
        usErreur = DEVIO_SYSTEM_ERROR;
        break;
    case    WAIT_OBJECT_0:
        usErreur = DEVIO_OK;
        break;
    case    WAIT_TIMEOUT:
        usErreur = DEVIO_TIMEOUT_RESPONSE;
        break;
    default:
        usErreur = DEVIO_SYSTEM_ERROR;
        break;    
    }

return usErreur;
}

/****************************************************************************
 *																			*
 *	 Gestion des Sémaphores													*
 *																			*
 ****************************************************************************/

#define DEVIO_SEMAPHORE_MAXIMUM_COUNT 100000

DEVIO_KIT VOID DevIOSemaphoreCreate(PDEVIO_SEMAPHORE phSemaphore)
{
	*phSemaphore = CreateSemaphore(0, 0, DEVIO_SEMAPHORE_MAXIMUM_COUNT, 0);
}

DEVIO_KIT VOID DevIOSemaphoreClose(DEVIO_SEMAPHORE hSemaphore)
{
	CloseHandle(hSemaphore);
}

DEVIO_KIT BOOL DevIOSemaphoreWait(DEVIO_SEMAPHORE hSemaphore, DWORD dwMilliseconds)
{
	return WaitForSingleObject(hSemaphore, dwMilliseconds) == WAIT_OBJECT_0;
}

DEVIO_KIT VOID DevIOSemaphoreSignal(DEVIO_SEMAPHORE hSemaphore)
{
	ReleaseSemaphore(hSemaphore, 1, 0);
}

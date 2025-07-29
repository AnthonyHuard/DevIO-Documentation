/******************************************************************************/
/**									     									 **/
/** NOM DU FICHIER: utilitaires.c						    				 **/
/**									    									 **/
/**   COMMENTAIRES:							    							 **/
/**									    									 **/
/**   Fichier des fonctions utilitaires de DEVIO							 **/
/**									    									 **/
/**									    									 **/
/**   COMPILATION :									    					 **/
/**									    									 **/
/**   LIBRAIRIE   :									    					 **/
/**									    									 **/
/**   REFERENCES  :							    							 **/
/**									    									 **/
/** Technilog - Gif Sur Yvette -    E.DECKE			27/11/2000		    	 **/
/**									    									 **/
/******************************************************************************/
#define _DEVIO_API_


#include <windows.h>	       // déclarations OS2

#include <tlhelp32.h>
#include <stddef.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <time.h>

#include <direct.h>
#include <limits.h>
#include <math.h>
#include <errno.h>

#include <sys\types.h>
#include <sys\stat.h>

// pour ftime()
#include <sys/timeb.h>


#ifndef SAF

	#include "nsecure.h"
	#include "servren.h"

#endif

#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "DevIOlangage.h"

#include "DevioRD.h"
#include "indexes.h"

#include "DevIOCreateThread.h"

#ifdef DEVIO_CURRENT_DB_VERSION
#include <synchapi.h>
#endif

PSZ DevIORid2Text(USHORT usRid);

#define DEVIO_TERMINATE_PROCESS	1

#define MAX_TEXTE_HOUR2TEXTE		50	// pour recevoir les textes de type
CHAR pszHour2Text[MAX_TEXTE_HOUR2TEXTE+1];// Heure, jour,mois, année.. en différente langue	
#define  MAX_TEXTE_OBJECTTYPE2TEXTE 50	// pour recevoir les type d'object en texte
CHAR pszObjectType2Text[MAX_TEXTE_OBJECTTYPE2TEXTE+1];
#define  MAX_TEXTE_VALEURARRAY		 50	    // pour recevoir les valeurs des octets d'array en texte.
#define  MAX_TEXTE_VALEUR2TEXTE		 8192	// pour recevoir les valeurs d'object en texte
CHAR pszValeur2Text[MAX_TEXTE_VALEUR2TEXTE+1];
CHAR pszTxtValeur2Text[MAX_TEXTE_VALEUR2TEXTE+1];

USHORT usLangage = DEVIO_FRANCAIS ;

ULONG ulLogNbMsg = 0L;

LONG lMutLogCnxInitializing = 0;
BOOL bMutLogCnxInitialized = FALSE;
CRITICAL_SECTION hmutLogCnx;

// mémoire d'acces temporaire de creation d'un bloc en auto conf
extern _PDEVIO_BLOC psMemTempCreateBlock;

extern ULONG ulDevIOLenObjectName;

#ifndef SAF // quelques fonctions utilitaires sont compilée dans une librairie "réduite" pour SAF



USHORT DevIOGetTime(_PDEVIO_TIME psDevioTime)
{
USHORT usErreur = DEVIO_OK;
struct timeb sFTime;
	
	ftime(&sFTime);
	psDevioTime->ulTimeT = sFTime.time ;
	psDevioTime->usMs	= sFTime.millitm ;
	
return(usErreur);
}

USHORT DevIOInitTime(_PDEVIO_TIME psDevioTime)
{
USHORT usErreur = DEVIO_OK;
	
	if (psDevioTime->ulTimeT == 0 )
	{
		if (!sDevIOInitialisation.bInitDate1970)
		{
			// date courante
			DevIOGetTime(psDevioTime);
		}
	}
	
return(usErreur);
}

USHORT DevIOGetTimeDelta(_PDEVIO_TIME psDevioTime1, _PDEVIO_TIME psDevioTime2, _PDEVIO_TIME psDevioTimeDelta)
{
	psDevioTimeDelta->ulTimeT = 0;
	psDevioTimeDelta->usMs = 0;

	if (psDevioTime1->ulTimeT == 0 && psDevioTime1->usMs == 0)
		return DEVIO_NO_OK;

	if (psDevioTime2->ulTimeT < psDevioTime1->ulTimeT || (psDevioTime2->ulTimeT == psDevioTime1->ulTimeT && psDevioTime2->usMs < psDevioTime1->usMs))
		return DEVIO_NO_OK;

	if (psDevioTime2->usMs < psDevioTime1->usMs)
	{
		psDevioTime2->usMs += 1000;
		psDevioTime2->ulTimeT -= 1;
	}
	psDevioTimeDelta->ulTimeT = psDevioTime2->ulTimeT - psDevioTime1->ulTimeT;
	psDevioTimeDelta->usMs = psDevioTime2->usMs - psDevioTime1->usMs;
	if (psDevioTime2->usMs >= 1000)
	{
		psDevioTime2->usMs -= 1000;
		psDevioTime2->ulTimeT += 1;
	}
	return DEVIO_OK;
}

USHORT SupprimeCharFin(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar)
{
   USHORT sLongueur, sNbSupp;  // suppose /0 en fin de chaine

   sNbSupp = 0;

   sLongueur = (USHORT)(strlen(pcCharSrc));

   while (pcCharDest[sLongueur-sNbSupp-1] == cChar) 
      sNbSupp++;
 
   if (pcCharDest != pcCharSrc)
      strcpy(pcCharDest, pcCharSrc);
   
   pcCharDest[sLongueur-sNbSupp] = 0;

   return (sNbSupp);
}

USHORT SupprimeCharDebut(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar)
{
   USHORT sNbSupp;  // suppose /0 en fin de chaine

   sNbSupp = 0;

   while (pcCharDest[sNbSupp] == cChar) 
      sNbSupp++;

   strcpy(pcCharDest, &pcCharSrc[sNbSupp]);

   return (sNbSupp);
}

VOID SupprimeCharDebutFin(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar)
{
   SupprimeCharDebut(pcCharDest, pcCharSrc, cChar);
   SupprimeCharFin(pcCharDest, pcCharSrc, cChar);
}


USHORT SupprimeChar(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar)
{
   USHORT sLongueur, sCpt, sNbSupp;  // suppose /0 en fin de chaine

   sNbSupp = 0;

   sLongueur = (USHORT)(strlen(pcCharSrc));

   for (sCpt = 0; sCpt < sLongueur; sCpt++)
      if (pcCharSrc[sCpt] != cChar)
         pcCharDest[sCpt-sNbSupp] = pcCharSrc[sCpt];
      else
         sNbSupp++;
    
   pcCharDest[sLongueur-sNbSupp] = 0;

   return (sNbSupp);
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : AcquCtrlParamSys()                            *
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : 
 *                                                                          *
 *   Lit un paramètre dans le registre. paramètres système d'environnement  *                                                                       *
 *   du serveur PanoGcmo.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *																			*
 ****F2**********************************************************************/
LONG	DevIOCtrlParamSys(PSZ pszRubrique,PSZ pszCle,
				 PSZ pszValDefaut,PSZ pszValeur,ULONG ulTailleMax,
				 BOOL bLecture)
{
LONG lRetour;
HKEY     hHandleCle;
CHAR	 achRegPath[MAX_PATH];

	sprintf(achRegPath,"%s\\%s",DEVIO_REG_SUB_PATH,pszRubrique);

    lRetour = RegOpenKeyEx ( HKEY_LOCAL_MACHINE,achRegPath,
							 0,
							 KEY_QUERY_VALUE|KEY_SET_VALUE,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		if(bLecture)
		{
			// Lecture de la val
			lRetour = RegQueryValueEx (hHandleCle,
						            pszCle,
								    NULL,
								    NULL,
								    (BYTE*)pszValeur,
                                    &ulTailleMax);
		}
		else
		{
			// mise à jour de la registry 
			lRetour = RegSetValueEx ( hHandleCle,
									  pszCle,
								      0,
									  REG_SZ,
									  (BYTE*)pszValeur,
									  (DWORD)ulTailleMax);
		}

		RegCloseKey (hHandleCle);
    }
	else
	{
		// par défaut.
		strcpy(pszValeur,pszValDefaut);
	}

return (lRetour);
}


DEVIO_API USHORT DevIODebug(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							USHORT usControl)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
_DEVIO_ID sDevIOId;

	// trouver l'info dans le DICO
	if(hDevIOHandle == DEVIO_NO_HANDLE)
	{
		// retrouver le Handle dans le dico
		usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		hDevIOHandle = sDevIOId.hObjectHandle ;
	}
	else if(hDevIOHandle < sDevIODico.ulNumberOfObjects)
	{
		usErreur = DEVIO_OK ;
	}

return(usErreur);
}

BOOL DevIOFileIsTrusted(LPCSTR pszSourceFile);
BOOL DevIOCheckCertificate(LPCSTR pszSourceFile);

#ifdef _DEBUG
#	define _NO_SIGNATURE_CHECK
#endif

BOOL DevIOCheckFileSecurity2(LPSTR pszFunction, LPCSTR pszSourceFile)
{
	BOOL bSigned = DevIOFileIsTrusted(pszSourceFile) &&
		DevIOCheckCertificate(pszSourceFile);

	if (!bSigned && pszFunction != NULL)
		DevIOLogMsg( pszFunction, "Error: <%s> not signed or invalid certificate", pszSourceFile );

	return bSigned;
}

DEVIO_API BOOL DevIOCheckFileSecurity(LPCSTR pszSourceFile)
{
	return DevIOCheckFileSecurity2(NULL, pszSourceFile);
}

VOID DevIOLogFileVersion(LPSTR pszFunction, PSZ pszSourceFile, PSZ achPathName)
{
	DWORD  verHandle = 0;
	DWORD  verSize = GetFileVersionInfoSize(achPathName, &verHandle);
	if (verSize != 0)
	{
		LPSTR verData = MemAlloc(verSize);
		__try {
			if (GetFileVersionInfo(achPathName, verHandle, verSize, verData))
			{
				UINT   size = 0;
				LPBYTE lpBuffer = NULL;
				if (VerQueryValue(verData, "\\", (VOID FAR * FAR*) & lpBuffer, &size))
				{
					if (size)
					{
						VS_FIXEDFILEINFO* verInfo = (VS_FIXEDFILEINFO*)lpBuffer;
						if (verInfo->dwSignature == 0xfeef04bd)
						{

							// Doesn't matter if you are on 32 bit or 64 bit,
							// DWORD is always 32 bits, so first two revision numbers
							// come from dwFileVersionMS, last two come from dwFileVersionLS
							DevIOLogMsg(pszFunction, "Loading file %s, Version: %d.%d.%d.%d", pszSourceFile,
								(verInfo->dwFileVersionMS >> 16) & 0xffff,
								(verInfo->dwFileVersionMS >> 0) & 0xffff,
								(verInfo->dwFileVersionLS >> 16) & 0xffff,
								(verInfo->dwFileVersionLS >> 0) & 0xffff
							);
						}
					}
				}
			}
		}
		__finally {
			MemFree(verData);
		}
	}
}

HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile)
{
	CHAR achPathName[MAX_PATH+1];
	_snprintf(achPathName, sizeof achPathName, "%s\\%s", sDevIOInitialisation.pszRepBin, pszSourceFile);
	if (DevIOCheckFileSecurity2(pszFunction, achPathName))
	{
		HANDLE h = LoadLibrary(achPathName);
		DevIOLogFileVersion(pszFunction, pszSourceFile, achPathName);
		return h;
	}
	return NULL;
}

BOOL DevIOLoadProcess(PSZ pszProcess, PSZ pszArguments, BOOL bConsole, HANDLE *pHandle)
{
USHORT      usErreur = DEVIO_OK;
STARTUPINFO si;
PROCESS_INFORMATION pi;
BOOL		bRetour;
PCHAR		pchTache;
DWORD dwError;
BOOL		bSigned;

	pchTache = MemAlloc ((3 * sizeof(CHAR)) + strlen(pszProcess) + strlen(pszArguments) + 1);
	if (pchTache)
	{
		memset(&si,0,sizeof(STARTUPINFO));
		si.cb = sizeof(STARTUPINFO);

		// création de l'exécutable + arguments de lancements..
		sprintf(pchTache,"\"%s\" %s", pszProcess, pszArguments);

		bSigned = DevIOCheckFileSecurity2("DevIOLoadProcess", pszProcess);

		if (!bSigned)
		{
			bRetour = FALSE;
		}
		else
		{
			PCHAR pt = strrchr(pszProcess, '\\');
			DevIOLogFileVersion("DevIOLoadProcess", pt != 0 ? pt + 1 : pszProcess, pszProcess);

			if (!bConsole)
				// on ne demande pas de pchTache d'une console de debug
				bRetour = CreateProcess(NULL, pchTache, NULL, NULL, FALSE, DETACHED_PROCESS,
					NULL, NULL, &si, &pi);
			else
				// on demande le lancement d'une console de debug
				bRetour = CreateProcess(NULL, pchTache, NULL, NULL, FALSE,
					CREATE_NEW_CONSOLE,
					NULL, NULL, &si, &pi);
		}

		// on retourne le handle NT du processus lancé
		if(bRetour)
		{
			*pHandle = 	pi.hProcess ;	
		}
		else
		{
			*pHandle = NULL;
			dwError = GetLastError();
		}

		MemFree (pchTache);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	
return(bRetour);
}


DEVIO_API VOID DevIOStopAllProcess(VOID)
{
DEVIO_OBJECT_NUMBER usCmp;

	// arret de tous les interfaces équipements lancées
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		if(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].hWntHandle )
		{
			// arrêt du processus NT
			TerminateProcess (
				sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].hWntHandle,
				DEVIO_TERMINATE_PROCESS);
			// RAZ du Handle
			sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].hWntHandle = NULL ;
		}
	}

	// arret de tous les interfaces de canaux lancées
	// arret de tous les interfaces équipements lancées
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
	{
		if(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp].hWntHandle )
		{
			// arrêt du processus NT
			TerminateProcess (
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp].hWntHandle,
				DEVIO_TERMINATE_PROCESS);
			// RAZ du Handle
			sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp].hWntHandle = NULL ;
		}
	}
}

// retourne l'Addresse mémoire d'un bloc. A NE PAS UTILISER DANS UNE BOUCLE
_PDEVIO_BLOC DevioGetBlocHeader_NoLoop(DEVIO_OBJECT_NUMBER ulNumBloc)
{
_PDEVIO_BLOC		psBloc=NULL;

	if(ulNumBloc != DEVIO_UNSIGNIFIANT)
		psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[ulNumBloc];

return(psBloc);
}

VOID	DevIOGetDataPassport(_PDEVIO_OBJECT_HEADER_IO psHeaderIO,_PDEVIO_PASSPORT psPassport) 
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_EQUIPMENT	psEquipment;
_PDEVIO_CHANNEL_INTERFACE psChannelInterface;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber = DEVIO_UNSIGNIFIANT ;

	// attention si l'entité est en début de création DevIODBUpDate(), rien n'est créé..
	//
	if(psDevIODico[psPassport->sId.hObjectHandle].usInternalState != DEVIO_INITIALISATION)
	{
		// numéro de bloc
		psPassport->ulNumBloc		= psHeaderIO->ulBlocNumber;
		
		if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT)
		{
			psPassport->psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[psPassport->ulNumBloc];
		}

		psPassport->ulNumEquipment  =  psHeaderIO->ulEquipmentNumber ;
		psPassport->psEquipment = psEquipment = 
			&(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psHeaderIO->ulEquipmentNumber]);
		// équipement interface
		psPassport->ulNumEquipmentInterface	= psEquipment->ulEquipmentInterfaceNumber ;


		// est-ce le NULL INTERFACE_EQ 			
		if(psEquipment->ulEquipmentInterfaceNumber != DEVIO_UNSIGNIFIANT)
		{
			psPassport->psEquipmentInterface = psEquipmentInterface = 
				&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber]);
	 				
			// carte ou est implanté le canal
			psPassport->psBoard =  
				&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psEquipmentInterface->usBoardNumber]);
			psPassport->ulNumBoard = psEquipmentInterface->usBoardNumber;
			
			psPassport->ulNumChannel = psEquipment->usChannelNumberInUse ;
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// l"équipement est connecté à un canal.
				psPassport->psChannel = 
					&(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse]);
				
				usChannelInterfaceNumber = 
				 sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse].usChannelInterfaceNumber ;

				psChannelInterface =
					&(sDevIODb[DEVIO_CHANNEL].sMem.psChannelInterface[usChannelInterfaceNumber]);
			}
			else
			{
				// Nulle canal
				psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
				psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
			}
		}
		else
		{
			// Nulle interface
			psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
			psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
			psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
		}
	}
	else
	{
		// en cours de creation => pas de liens à ce stade.
		psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
		psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
		psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
	}
}

VOID DevIOGetLinkPassportEquipment(_PDEVIO_PASSPORT psPassport, DEVIO_OBJECT_NUMBER ulEquipmentNumber)
{
_PDEVIO_CHANNEL_INTERFACE psChannelInterface;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_EQUIPMENT	psEquipment;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;

	if(ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
	{
		psPassport->ulNumEquipment  = ulEquipmentNumber ;
		psPassport->psEquipment = psEquipment = 
			&(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulEquipmentNumber]);

		// équipement interface
		psPassport->ulNumEquipmentInterface	= psEquipment->ulEquipmentInterfaceNumber ;

		// est-ce le NULL INTERFACE_EQ 			
		if(psEquipment->ulEquipmentInterfaceNumber != DEVIO_UNSIGNIFIANT)
		{
			psPassport->psEquipmentInterface = psEquipmentInterface = 
				&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber]);

			// carte ou est implanté le bloc
			psPassport->psBoard =  
				&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psEquipmentInterface->usBoardNumber]);
			psPassport->ulNumBoard = psEquipmentInterface->usBoardNumber;
			// canal
			psPassport->ulNumChannel = psEquipment->usChannelNumberInUse ;
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// l"équipement est connecté à un canal.
				psPassport->psChannel = 
					&(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse]);
				usChannelInterfaceNumber = 
				 sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse].usChannelInterfaceNumber ;

				psChannelInterface =
					&(sDevIODb[DEVIO_CHANNEL].sMem.psChannelInterface[usChannelInterfaceNumber]);
			}
		}
		else
		{
			// Nulle interface
			psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
			psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
			psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
		}
	}
}


//
//  retourne l'ensemble des informations qui permettent l'utilisation de la mémoire
//  image  pour un "objet" donné

DEVIO_API USHORT 	DevIOGetPassport(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
						 _PDEVIO_PASSPORT psPassport) 
{
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_CHANNEL		psChannel ;
_PDEVIO_CHANNEL_INTERFACE psChannelInterface;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_EQUIPMENT	psEquipment;
_PDEVIO_BLOC		psBloc;
_PDEVIO_OBJECT_HEADER_IO psHeaderIo ;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
_DEVIO_ID sDevIOId;
	
	memset(psPassport,0,sizeof(_DEVIO_PASSPORT));

	// ED 10/11/2007
	// Les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	psPassport->usDBVersion = sDevIOInitialisation.usDBVersion;

	psPassport->sId.usObjectType		= DEVIO_UNSIGNIFIANT_S ;
	psPassport->sId.ulObjectNumber		= DEVIO_UNSIGNIFIANT ;
	psPassport->sId.hObjectHandle		= DEVIO_NO_HANDLE ;
	psPassport->ulNumBoard				= DEVIO_UNSIGNIFIANT ;
	psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
	psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
	psPassport->ulNumBloc				= DEVIO_UNSIGNIFIANT ;
	psPassport->ulNumEquipment			= DEVIO_UNSIGNIFIANT ;
	psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
	usErreur = DEVIO_BAD_PARAMETERS ;

	psPassport->psChannelInterface = NULL ;
	psPassport->psBoard =NULL ;
	psPassport->psChannel = NULL;
	psPassport->psEquipmentInterface = NULL ;
	psPassport->psEquipment  = NULL ;

	if(hDevIOHandle == DEVIO_NO_HANDLE )
	{
		// il faut retrouver le handle avant toute chose.
		usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		if(!usErreur)
		{
			hDevIOHandle = sDevIOId.hObjectHandle ;
		}
	}

	if((hDevIOHandle != DEVIO_NO_HANDLE) && (hDevIOHandle < sDevIODico.ulNumberOfObjects))
	{
		// ED le 16/4/2008 : cas de la  modif à chaud d'un équipement en cours de copmmunication, avec suppression d'infos qui existées.
		// usErreur = DEVIO_OK ;
		// on n'a pas préciser le nom, mais le handle c'est mieux...
		// le handle est l'indice de l'objet dans le dico.
		
		usErreur = DevIOGetDicoIdentity(hDevIOHandle,&(psPassport->sId) );
		// ED le 15/3/2006 psPassport->sId = psDevIODico[hDevIOHandle] ;	// identité de l'object
		
		if(!usErreur)	
		{
		switch(psPassport->sId.usObjectType)
			{
				case DEVIO_SERVER:			// server it self
					break;
				case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
					psPassport->ulNumChannelInterface	= psPassport->sId.ulObjectNumber;
					psPassport->sMem.pVoid = psPassport->psChannelInterface = 
						&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[psPassport->sId.ulObjectNumber]);
					break;
				case DEVIO_CHANNEL_PARAMETERS:
					psPassport->sMem.pVoid = 
						&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->sId.ulObjectNumber]);
					break;
				case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
					psPassport->ulNumBoard = psPassport->sId.ulObjectNumber;
					psPassport->sMem.pVoid = psPassport->psBoard= 
						&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psPassport->sId.ulObjectNumber]);
					break;
				case DEVIO_CHANNEL:			// hardware : canal (COMx...)
					psPassport->ulNumChannel = psPassport->sId.ulObjectNumber;
					psChannel  = psPassport->psChannel = psPassport->sMem.pVoid =
						&(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psPassport->sId.ulObjectNumber]);

					// est-ce le NULL CHANNEL 		
					if(psPassport->ulNumChannel)
					{
						// carte ou est implanté le canal
						psPassport->psBoard =  
							&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psChannel->usBoardNumber]);
						psPassport->ulNumBoard = psChannel->usBoardNumber;
						// interface exécutable
						psPassport->psChannelInterface = 
							&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[psChannel->usChannelInterfaceNumber]);
						psPassport->ulNumChannelInterface = psChannel->usChannelInterfaceNumber;
					}
					else
					{
						psPassport->psChannelInterface = 
							&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[psChannel->usChannelInterfaceNumber]);
						// NULL CHANNEL
						psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
						psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
					}
					break;
				case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
					psPassport->ulNumEquipmentInterface	= psPassport->sId.ulObjectNumber ;
					psPassport->psEquipmentInterface = psPassport->sMem.pVoid = psEquipmentInterface = 
						&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psPassport->sId.ulObjectNumber]);

					// est-ce le NULL INTERFACE_EQ 			
					if(psPassport->ulNumEquipmentInterface)
					{
						// carte ou est implanté le canal
						psPassport->psBoard =  
							&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psEquipmentInterface->usBoardNumber]);
						psPassport->ulNumBoard = psEquipmentInterface->usBoardNumber;
					}
					break;
				case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
					psPassport->ulNumEquipment = psPassport->sId.ulObjectNumber ;
					psPassport->psEquipment = psPassport->sMem.pVoid =	psEquipment = 
						&(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psPassport->sId.ulObjectNumber]);
					
					// attention si l'entité est en début de création DevIODBUpDate(), rien n'est créé..
					if(psDevIODico[hDevIOHandle].usInternalState != DEVIO_INITIALISATION)
					{
						// est-ce le NULL INTERFACE_EQ 			
						if(psEquipment->ulEquipmentInterfaceNumber != DEVIO_UNSIGNIFIANT) 
						{
							// équipement interface
							psPassport->ulNumEquipmentInterface	= psEquipment->ulEquipmentInterfaceNumber ;
							psPassport->psEquipmentInterface = psEquipmentInterface = 
								&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber]);
							// carte ou est implanté le canal
							psPassport->psBoard =  
								&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psEquipmentInterface->usBoardNumber]);
							psPassport->ulNumBoard = psEquipmentInterface->usBoardNumber;
							// canal
							psPassport->ulNumChannel = psEquipment->usChannelNumberInUse ;
							if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
							{
								// l"équipement est connecté à un canal.
								psPassport->psChannel = 
									&(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse]);

								usChannelInterfaceNumber = 
								 sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse].usChannelInterfaceNumber ;

								psPassport->psChannelInterface = psChannelInterface =
									&(sDevIODb[DEVIO_CHANNEL].sMem.psChannelInterface[usChannelInterfaceNumber]);
							}
						}
						else
						{
							// Nulle interface
							psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
							psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
							psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
						}
					}
					else
					{
						// équipement en cours de création => pas de liens à ce stade.
						psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
						psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
						psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
					}
					break;
				case DEVIO_BLOC:				// blocs of I/O 
					psPassport->ulNumBloc		= psPassport->sId.ulObjectNumber;

					// attention si l'entité est en début de création DevIODBUpDate(), rien n'est créé..
					if(psDevIODico[hDevIOHandle].usInternalState != DEVIO_INITIALISATION)
					{
						// premier bloc de la liste chainée des blocs
						psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[psPassport->ulNumBloc];

						psPassport->sMem.pVoid = psPassport->psBloc = psBloc ; 

						psHeaderIo = &psBloc->sHeaderIO;

						psPassport->ulNumEquipment  =  psBloc->sHeaderIO.ulEquipmentNumber ;
						psPassport->psEquipment = psEquipment = 
							&(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psBloc->sHeaderIO.ulEquipmentNumber]);

						// équipement interface
						psPassport->ulNumEquipmentInterface	= psEquipment->ulEquipmentInterfaceNumber ;

						// est-ce le NULL INTERFACE_EQ 			
						if(psEquipment->ulEquipmentInterfaceNumber != DEVIO_UNSIGNIFIANT) 
						{
							psPassport->psEquipmentInterface = psEquipmentInterface = 
								&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEquipment->ulEquipmentInterfaceNumber]);

							// carte ou est implanté le bloc
							psPassport->psBoard =  
								&(sDevIODb[DEVIO_BOARD].sMem.psBoard[psEquipmentInterface->usBoardNumber]);
							psPassport->ulNumBoard = psEquipmentInterface->usBoardNumber;
							// canal
							psPassport->ulNumChannel = psEquipment->usChannelNumberInUse ;
							if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
							{
								// l"équipement est connecté à un canal.
								psPassport->psChannel = 
									&(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse]);
								usChannelInterfaceNumber = 
								 sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse].usChannelInterfaceNumber ;

								psChannelInterface =
									&(sDevIODb[DEVIO_CHANNEL].sMem.psChannelInterface[usChannelInterfaceNumber]);
							}
						}
						else
						{
							// Nulle interface
							psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
							psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
							psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
						}
					}
					else
					{
						// en cours de création => pas de liens à ce stade.
						psPassport->ulNumChannel				= DEVIO_UNSIGNIFIANT ;
						psPassport->ulNumChannelInterface		= DEVIO_UNSIGNIFIANT ;
						psPassport->ulNumEquipmentInterface = DEVIO_UNSIGNIFIANT ;
					}
					break;
				case DEVIO_DATA_BOOL:		
					psPassport->sMem.pVoid =(_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_BOOL].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_BYTE:
					psPassport->sMem.pVoid =  (_PDEVIO_OBJECT_HEADER_IO) 
							&(sDevIODb[DEVIO_DATA_BYTE].sMem.psData[psPassport->sId.ulObjectNumber]);
					
					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_BYTE].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_UCHAR:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_UCHAR].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_UCHAR].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_CHAR:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_CHAR].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_CHAR].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_USHORT:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_USHORT].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_USHORT].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);
					
					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_SHORT:       
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_SHORT].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_SHORT].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);
					
					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_UINT:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_UINT].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_UINT].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_INT:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_INT].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_INT].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_ULONG:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_ULONG].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_ULONG].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_LONG:
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_LONG].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_LONG].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_FLOAT:
					psPassport->sMem.pVoid =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_FLOAT].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_FLOAT].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_DOUBLE:	
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_DOUBLE].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_DOUBLE].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_DAY_TIME:	// equipment time and day
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_ARRAY:		// array of I/O with same type
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					psPassport->sId.usBufferLengthMax = psPassport->sMem.psData->sDefaultValue.sBuffer.usLengthMax;
					psPassport->sId.usBufferObjectType = psPassport->sMem.psData->sDefaultValue.sBuffer.usObjectType;

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_STRUCTURE:	// structures
					psPassport->sMem.pVoid =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_STRUCTURE].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_STRING:	// String
					psPassport->sMem.pVoid =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_STRING].sMem.psData[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_STRING].sMem.psData[psPassport->sId.ulObjectNumber].sHeaderIO);

					psPassport->sId.usBufferLengthMax = psPassport->sMem.psData->sDefaultValue.sBuffer.usLengthMax;
					psPassport->sId.usBufferObjectType = psPassport->sMem.psData->sDefaultValue.sBuffer.usObjectType;

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
					psPassport->sMem.pVoid  =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_FILE:		// files echange with equipments
					psPassport->sMem.pVoid =  (_PDEVIO_OBJECT_HEADER_IO)
							&(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[psPassport->sId.ulObjectNumber]);

					psHeaderIo = 
						&(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[psPassport->sId.ulObjectNumber].sHeaderIO);

					DevIOGetDataPassport(psHeaderIo,psPassport) ;
					break;
				case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[psPassport->sId.ulObjectNumber]);
					//ED05122005 : les variables peuvent être attachées à un équipement
					DevIOGetLinkPassportEquipment(psPassport,
						 sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[psPassport->sId.ulObjectNumber].ulEquipmentNumber );
					break;
				case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[psPassport->sId.ulObjectNumber]);
					//ED05122005 : les variables peuvent être attachées à un équipement
					DevIOGetLinkPassportEquipment(psPassport,
						 sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[psPassport->sId.ulObjectNumber].ulEquipmentNumber );
					break;
				case DEVIO_DATA_ALARM:
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[psPassport->sId.ulObjectNumber]);
					//ED05122005 : les variables peuvent être attachées à un équipement
					DevIOGetLinkPassportEquipment(psPassport,
						 sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[psPassport->sId.ulObjectNumber].sLogical.ulEquipmentNumber );
					break;
				case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[psPassport->sId.ulObjectNumber]);
					//ED05122005 : les variables peuvent être attachées à un équipement
					DevIOGetLinkPassportEquipment(psPassport,
						 sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[psPassport->sId.ulObjectNumber].ulEquipmentNumber );
					break;
				case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[psPassport->sId.ulObjectNumber]);
					//ED05122005 : les variables peuvent être attachées à un équipement
					DevIOGetLinkPassportEquipment(psPassport,
						 sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[psPassport->sId.ulObjectNumber].ulEquipmentNumber );
					break;
				case DEVIO_TASK: // task inhibition, programs... 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_TASK].sMem.psTask[psPassport->sId.ulObjectNumber]);
					break;
				case DEVIO_GROUP: // Groupe... 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_GROUP].sMem.psGroup[psPassport->sId.ulObjectNumber]);
					break;
				case DEVIO_GROUP_CONTEXT: // Groupe... 		
					psPassport->sMem.pVoid =
							&(sDevIODb[DEVIO_GROUP_CONTEXT].sMem.psContext[psPassport->sId.ulObjectNumber]);
					break;
				default:
					usErreur = DEVIO_NOT_FOUND ;
					break;
			}
		}
	}

return(usErreur);
}

// les noms longs portent sur les entités iternes à un équipement
//  il sont du style <EquipmentName>.<BlocName>.<EntiteName>
//	ou <EquipmentName>..<EntiteName>
//  ou <EquipmentName>.<BlocName>

BOOL DevIOItIsHandleOfLongName(_DEVIO_OBJECT_HANDLE hDevIOHandle,
						   PSZ pszEquipmentName, PSZ pszBlocName,
						   PSZ pszName)
{
BOOL bTest = FALSE ;
BOOL bEquipement = FALSE ;
BOOL bBloc = FALSE ; 
DEVIO_OBJECT_NUMBER usNumObject ;
DEVIO_OBJECT_NUMBER usNumEquipement  ;
_PDEVIO_BLOC psBloc;


	if( _stricmp(pszName,psDevIODico[hDevIOHandle].aucName) == 0 )
	{
		// numéro dans le type
		usNumObject = psDevIODico[hDevIOHandle].ulObjectNumber;

		if( strlen( pszEquipmentName ))
		{
			bEquipement = TRUE;
			if( strlen( pszBlocName ))
				bBloc = TRUE;
		}

		switch( psDevIODico[hDevIOHandle].usObjectType )
		{
		case DEVIO_BLOC:
			if( bEquipement )
			{
				// on recherche l'entite dans dans un equipement precis
				psBloc =  DevioGetBlocHeader_NoLoop(psDevIODico[hDevIOHandle].ulObjectNumber);

				if( psBloc && ( psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT ))
				{
					usNumEquipement = psBloc->sHeaderIO.ulEquipmentNumber;

					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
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
			// entite obligatoirement dans un equipement
			if( bEquipement )
			{
				usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[usNumObject].sHeaderIO.ulEquipmentNumber;
				
				// on recherche l'entite dans dans un equipement precis
				if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
				{
					// entite dans un bloc ou non
					if( bBloc )
					{
						// l'entite est precisee dans un bloc. est-ce le bon ?
						psBloc = DevioGetBlocHeader_NoLoop( sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[usNumObject].sHeaderIO.ulBlocNumber );

						if( _stricmp( pszBlocName, psBloc->sHeader.aucName ) == 0 )
							bTest = TRUE; // cette entite est bien dans ce bloc de cet equipement

					}
					else
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
			}
			break;

		case DEVIO_DATA_DAY_TIME:
			// entite obligatoirement dans un equipement
			if( bEquipement )
			{
				usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psDayTime[usNumObject].sHeaderIO.ulEquipmentNumber;
					
				// on recherche l'entite dans dans un equipement precis
				if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName) == 0 )
				{
					// entite dans un bloc ou non
					if( bBloc )
					{
						// l'entite est precisee dans un bloc. est-ce le bon ?
						psBloc = DevioGetBlocHeader_NoLoop( sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psDayTime[usNumObject].sHeaderIO.ulBlocNumber );

						if( _stricmp( pszBlocName, psBloc->sHeader.aucName ) == 0 )
							bTest = TRUE; // cette entite est bien dans ce bloc de cet equipement

					}
					else
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
			}
			break;

		case DEVIO_DATA_FILE:
			// entite obligatoirement dans un equipement
			if( bEquipement )
			{
				usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psFile[usNumObject].sHeaderIO.ulEquipmentNumber;
					
				// on recherche l'entite dans dans un equipement precis
				if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName) == 0 )
				{
					// entite dans un bloc ou non
					if( bBloc )
					{
						// l'entite est precisee dans un bloc. est-ce le bon ?
						psBloc = DevioGetBlocHeader_NoLoop( sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psFile[usNumObject].sHeaderIO.ulBlocNumber );

						if( _stricmp( pszBlocName, psBloc->sHeader.aucName ) == 0 )
							bTest = TRUE; // cette entite est bien dans ce bloc de cet equipement

					}
					else
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
			}
			break;

		case DEVIO_DATA_HISTORICAL:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite obligatoirement dans un equipement
				if( bEquipement )	
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psHistorical[usNumObject].sHeaderIO.ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
			}
			break;

		case DEVIO_DATA_PHYSICAL:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psPhysical[usNumObject].ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE ; // entite globale
			}
			break;

		case DEVIO_DATA_LOGICAL:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psLogical[usNumObject].ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE ; // entite globale
			}
			break;

		case DEVIO_DATA_ALARM:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psAlarm[usNumObject].sLogical.ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE ; // entite globale
			}
			break;

		case DEVIO_DATA_COUNTER:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psCounter[usNumObject].ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE ; // entite globale
			}
			break;

		case DEVIO_DATA_CHRONOMETER:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psChronometer[usNumObject].ulEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName ) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE ; // entite globale
			}
			break;

		case DEVIO_GROUP:
			// entite pas dans un bloc
			if( !bBloc )
			{
				// entite dans un equipement ou non
				if( bEquipement )
				{
					usNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psGroup[usNumObject].usEquipmentNumber;
					
					// on recherche l'entite dans dans un equipement precis
					if( _stricmp( pszEquipmentName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].sHeader.aucName) == 0 )
						bTest = TRUE; // cette entite est bien dans cet equipement
				}
				else
					bTest = TRUE; // entite globale
			}

			break;

		default:
			// pas de hierarchie pour les autres entites
			if( !bEquipement && !bBloc )
				bTest = TRUE; // autre entite globale

			break ;
		}
	}

return( bTest );
}

DEVIO_API USHORT DevIOLongName2ShortName(	PSZ pszLongName,
										PSZ pszEquipmentName,
										PSZ pszLevel1Name, PSZ pszLevel0Name)
{
USHORT usLevelExtendedName = 0 ; // pas de niveau hierarchique : nom simple comme avant version 5.9
PCHAR pcSeparateur1 = NULL ;
PCHAR pcSeparateur2 = NULL ;
	
	// y a t-il un niveau dans le nom <xxxx> ou <xxxx:yyyy> ou <xxx:yyy:zzz>
	//									level 0 	
	//											 level 2,level 0
	//															level 2, level 1, level0

	pcSeparateur1 = strchr(pszLongName,DEVIO_LONG_NAME_SEPARATION_CHAR);

	if(pcSeparateur1)
	{
		// Nom long : au minimum un séparatur => nom long sur deux niveaux au moins
		usLevelExtendedName = 1 ; // niveau 1

		//  un nom long peut-être sur trois niveaux ..
		pcSeparateur2 = strchr(pcSeparateur1+1,DEVIO_LONG_NAME_SEPARATION_CHAR);

		*pcSeparateur1 = 0 ; // fin de chaîne...

		if(pcSeparateur2)
		{
			*pcSeparateur2 = 0 ; // fin de chaîne...
			usLevelExtendedName = 2 ; // niveau 2		
		}
	}

	if(pcSeparateur1 && pcSeparateur2)
	{
		// nom sur trois niveaux de type équipement:bloc:entité
		strcpy(pszEquipmentName,pszLongName); // en premier, nom de l'équipement ...
		strcpy(pszLevel1Name,pcSeparateur1+1); // en second, nom du bloc ...
		strcpy(pszLevel0Name,pcSeparateur2+1); // en dernier, nom de l'entité ...
	}
	else if( pcSeparateur1 )
	{
		// nom sur deux niveaux de type <équipement:bloc> ou <équipement:entité> 
		// (l'entité pouvant être ou non dans un bloc..)...
		// nom sur trois niveaux de type équipement:bloc:entité
		strcpy(pszEquipmentName,pszLongName); // en premier, nom de l'équipement ...
		strcpy(pszLevel1Name,""); // en second pas de bloc précisément ...
		strcpy(pszLevel0Name,pcSeparateur1+1); // en dernier, nom de l'entité ou du bloc...
	}
	else
	{
		// nom sur un niveau de type <entité> 
		// (l'entité pouvant être de tout type)...
		strcpy(pszEquipmentName,""); // en premier, pas de nom d'équipement précisément...
		strcpy(pszLevel1Name,""); // en second pas de bloc précisément ...
		strcpy(pszLevel0Name,pszLongName); // en dernier, nom de l'entité..
	}

return(usLevelExtendedName);
}

DEVIO_API BOOL 	DevIOSetIdentityLongName(BOOL bLongName)
{
	// on indique si l'on veut travailler ou non en nom long..
	// par défaut : nom court
	sDevIOInitialisation.bLongName = bLongName ;

	if(bLongName)
	{
		ulDevIOLenObjectName = DEVIO_LEN_OBJECT_LONG_NAME;
	}
	else
	{
		ulDevIOLenObjectName = DEVIO_LEN_OBJECT_NAME;

	}

return(sDevIOInitialisation.bLongName);
}

DEVIO_API USHORT DevIOHandle2LongName(_DEVIO_OBJECT_HANDLE hDevIOHandle,PSZ pszLongName)
{
USHORT usErreur = DEVIO_NO_DATA ;
DEVIO_OBJECT_NUMBER ulNumObject;
_PDEVIO_BLOC psBloc;
DEVIO_OBJECT_NUMBER ulNumEquipement;

	if((hDevIOHandle > 0 ) && (hDevIOHandle < sDevIODico.ulNumberOfObjects ) )
	{
		// le HANDLE pointe sur un objet
		if(psDevIODico[hDevIOHandle].aucName[0] != 0) 
		{
			// il y a un nom donc l'entité n'a pas été supprimée

			// numéro dans le type
			ulNumObject = psDevIODico[hDevIOHandle].ulObjectNumber ;

			switch(psDevIODico[hDevIOHandle].usObjectType)	// Type
			{
			case DEVIO_BLOC:
				// si le bloc est en cours de creation, le nom long a deja ete renseigne dans la fonction DevioDBRegister 
				// car le bloc n'est pas encore correct en memoire
				if(psDevIODico[hDevIOHandle].usInternalState != DEVIO_INITIALISATION)
				{
					// on recherche le bloc dans un équipement préci..
					psBloc = DevioGetBlocHeader_NoLoop(psDevIODico[hDevIOHandle].ulObjectNumber);
				}
				else
				{
					psBloc = psMemTempCreateBlock;
				}

				if(psBloc)
				{
					ulNumEquipement = psBloc->sHeaderIO.ulEquipmentNumber;

					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psBloc->sHeader.aucName);

					usErreur = DEVIO_OK ;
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
			case DEVIO_DATA_ARRAY:		// array of I/O with same type
			case DEVIO_DATA_STRUCTURE:	// structures
			case DEVIO_DATA_STRING:		// String 
				{
					ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[ulNumObject].sHeaderIO.ulEquipmentNumber;
					
					if(sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[ulNumObject].sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
					{
						//l 'entrée/sortie est dans un bloc
						psBloc =  DevioGetBlocHeader_NoLoop(sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psData[ulNumObject].sHeaderIO.ulBlocNumber);

						sprintf(pszLongName,"%s%c%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psBloc->sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
					}
					else
					{
						// l'E/S n'est pas dans un bloc
						sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
					}
				}
				break;

			case DEVIO_DATA_DAY_TIME:	// equipment time and day
				// les day time ne peuvent pas être dans un bloc...
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psDayTime[ulNumObject].sHeaderIO.ulEquipmentNumber;

				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}

				break;
			case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
				// les historiques ne peuvent pas être dans un bloc...
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psHistorical[ulNumObject].sHeaderIO.ulEquipmentNumber;

				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				break;
			case DEVIO_DATA_FILE:		// files echange with equipments
				// les fichiers ne peuvent pas être dans un bloc...
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psFile[ulNumObject].sHeaderIO.ulEquipmentNumber;

				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;

			case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 	or equipment variable (>= 5.9)	
				// les variables ne peuvent pas être dans un bloc...
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psPhysical[ulNumObject].ulEquipmentNumber;

				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;
			case DEVIO_DATA_LOGICAL:	// server internal logicals datas = Function(I/O) 	or equipment variable (>= 5.9)	
				// les variables ne peuvent pas être dans un bloc...		
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psLogical[ulNumObject].ulEquipmentNumber;
				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;

			case DEVIO_DATA_ALARM:
				// les variables ne peuvent pas être dans un bloc...		
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psAlarm[ulNumObject].sLogical.ulEquipmentNumber;
				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;

			case DEVIO_DATA_COUNTER:	// server internal counters datas = Function(I/O) 	or equipment variable (>= 5.9)	
				// les variables ne peuvent pas être dans un bloc...
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psCounter[ulNumObject].ulEquipmentNumber;
				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}

				break;
			case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) or equipment variable (>= 5.9) 
				// les variables ne peuvent pas être dans un bloc...			
				ulNumEquipement = sDevIODb[psDevIODico[hDevIOHandle].usObjectType].sMem.psChronometer[ulNumObject].ulEquipmentNumber;
				if(ulNumEquipement != DEVIO_UNSIGNIFIANT)
				{
					sprintf(pszLongName,"%s%c%s",
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.aucName,
							DEVIO_LONG_NAME_SEPARATION_CHAR,
							psDevIODico[hDevIOHandle].aucName);
				}
				else
				{
					strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				}
				break;
			default:
				// pas de hierarchie pour les autres entités
				strcpy(pszLongName,psDevIODico[hDevIOHandle].aucName);
				break ;
			}
		}
		else
		{
			usErreur = DEVIO_NOT_FOUND ;
		}
	}
	else
	{
		usErreur = DEVIO_NO_DATA;
	}

return(usErreur);
}				


DEVIO_API USHORT 	DevIOGetIdentity(PSZ pszLongName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
									_PDEVIO_ID psId) 
{
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
_PDEVIO_CHRONOMETERS_DATA	psChrono;
_PDEVIO_COUNTERS_DATA	    psCounter;
USHORT  usLevelExtendedName;					// travail en nom long
// les noms longs portent sur les entités iternes à un équipement
// au sein d'un équipement, on ne peut avoir deux entité, tout type confondu, de même nom
// il sont du style <EquipmentName>:<BlocName>:<EntiteName>
// ou <EquipmentName>:<EntiteName> y compris si "EntiteName" est dans un bloc,
//									 non indiqué dans le nom long ...
//  ou <EquipmentName>:<BlocName>
CHAR pszEquipmentName [DEVIO_LEN_OBJECT_NAME + 1];
CHAR pszLevel1Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR pszLevel0Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR pszLongNameId [DEVIO_LEN_OBJECT_LONG_NAME + 1];

	// si le nom reçu est "court" 
	if (psDevIODico != NULL)
	{
		if (hDevIOHandle == DEVIO_NO_HANDLE && pszLongName != NULL && pszLongName[0] != '\0')	
		{
			strcpy(pszLongNameId,pszLongName);

			// ED le 10/11/2005 : passage en nom long..
			strcpy(pszLevel0Name,pszLongNameId); // par défaut, pour que l'algo fonctionne comme avant

			// est-on en nom long ou nom court ?
			usLevelExtendedName = DevIOLongName2ShortName(pszLongNameId,
													pszEquipmentName,
													pszLevel1Name,
													pszLevel0Name);
			if (usLevelExtendedName)
			{
				memset(pszLongNameId, 0, DEVIO_LEN_OBJECT_LONG_NAME);
				strcpy(pszLongNameId, pszEquipmentName);
				pszLongNameId[strlen(pszLongNameId)] = DEVIO_LONG_NAME_SEPARATION_CHAR;
				strcat(pszLongNameId, pszLevel0Name);
				hDevIOHandle = DevIODicoMapFind(pszLongNameId);
			}
			else
				hDevIOHandle = DevIODicoMapFind(pszLevel0Name);
			if (hDevIOHandle != DEVIO_NO_HANDLE)
				usErreur = DEVIO_OK; //on a trouvé dans le MAP
#if 0
			// Ca ne sert à rien d'utiliser un MAP si c'est pour boucler ensuite
			/**
			else
			{
				///on recherche par nom. Trouver le HANDLE
				// Intégrer ici une recherche par H-Coding
				for (hDevIOHandle = 0; hDevIOHandle < sDevIODico.ulNumberOfObjects; hDevIOHandle++)
				{
				if(_stricmp(pszLevel0Name, psDevIODico[hDevIOHandle].aucName) == 0 )
					{

						// plusieurs entités peuvent avoir le mêem nom => il faut regarder 
						// l'appartenance à l'entité hierarchiquement supérieure 
						// (équipement, bloc..)
						// est-ce l'entité, en regardant le nom long
						if (DevIOItIsHandleOfLongName(hDevIOHandle,
							pszEquipmentName,
							pszLevel1Name,
							pszLevel0Name))

						{

							// on a trouvé
							usErreur = DEVIO_OK;
							break;
						}
					}
				}
			}
			**/
#endif
		}
		else if((hDevIOHandle > 0 ) && (hDevIOHandle < sDevIODico.ulNumberOfObjects ) )
		{
			// le HANDLE pointe sur un objet
			if(psDevIODico[hDevIOHandle].aucName[0] != 0) 
				// il y a un nom donc l'entité n'a pas été supprimée
				usErreur = DEVIO_OK;
		}

		if(psId && !usErreur)
		{
			DevIOGetDicoIdentity(hDevIOHandle,psId);
			// ED le 15/3/2006 		*psId = psDevIODico[hDevIOHandle] ;	// identité de l'objet

			// retourner le sous type des tableaux 
			switch(psDevIODico[hDevIOHandle].usObjectType)
			{
			case DEVIO_DATA_ARRAY :
				psData = &(sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[psDevIODico[hDevIOHandle].ulObjectNumber]);
				psId->usBufferObjectType = psData->sPhysicalValue.sBuffer.usObjectType ;
				psId->usBufferLengthMax = psData->sPhysicalValue.sBuffer.usLengthMax;
				break;
			case DEVIO_DATA_STRING :
				psId->usBufferObjectType = DEVIO_DATA_USHORT ;
				psData = &(sDevIODb[DEVIO_DATA_STRING].sMem.psData[psDevIODico[hDevIOHandle].ulObjectNumber]);
				psId->usBufferObjectType = psData->sPhysicalValue.sBuffer.usObjectType ;
				psId->usBufferLengthMax = psData->sPhysicalValue.sBuffer.usLengthMax;
				break;
			case DEVIO_DATA_CHRONOMETER:
				psId->usBufferObjectType = DEVIO_DATA_DOUBLE ;
				psChrono = &(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[psDevIODico[hDevIOHandle].ulObjectNumber]);
				psId->usBufferObjectType = psChrono->sValue.sBuffer.usObjectType ;
				psId->usBufferLengthMax = psChrono->sValue.sBuffer.usLengthMax;
				break;
			case DEVIO_DATA_COUNTER:
				psId->usBufferObjectType = DEVIO_DATA_DOUBLE ;
				psCounter= &(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[psDevIODico[hDevIOHandle].ulObjectNumber]);
				psId->usBufferObjectType = psCounter->sValue.sBuffer.usObjectType ;
				psId->usBufferLengthMax = psCounter->sValue.sBuffer.usLengthMax;
				break;
			case DEVIO_DATA_PHYSICAL:
				psId->usBufferLengthMax = 0;
				psId->usBufferObjectType = DEVIO_DATA_DOUBLE ;
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				psId->usBufferLengthMax = 0;
				psId->usBufferObjectType = DEVIO_DATA_BOOL;
				break;
			default:
				// le sous type identique au type
				psId->usBufferLengthMax = 0;
				psId->usBufferObjectType = psDevIODico[hDevIOHandle].usObjectType ;
				break;
			}
		}
	}
	else
	{
		strcpy(psId->aucName,"???");
		if(psId)
		{
			psId->hObjectHandle = DEVIO_NO_HANDLE;
			psId->ulObjectNumber = DEVIO_UNSIGNIFIANT;
			psId->usObjectType = DEVIO_UNSIGNIFIANT_S;
		}
	}


return(usErreur);
}

DEVIO_API USHORT DevIoValue2Double( enum e_DEVIO_IOType usObjectType,_DEVIO_VALUE sData,PDOUBLE pdValeur)
{
USHORT usErreur = DEVIO_OK;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
		*pdValeur = (DOUBLE)sData.b ;
		break;
	case DEVIO_DATA_BYTE :
		*pdValeur = (DOUBLE)sData.by  ;
		break;
	case DEVIO_DATA_UCHAR :
		*pdValeur = (DOUBLE)sData.uc  ;
		break;
	case DEVIO_DATA_CHAR :
		*pdValeur = (DOUBLE)sData.c  ;
		break;
	case DEVIO_DATA_USHORT : 
		*pdValeur = (DOUBLE)sData.us  ;
		break;	
	case DEVIO_DATA_SHORT : 
		*pdValeur = (DOUBLE)sData.s  ;		
		break;
	case DEVIO_DATA_UINT :
		*pdValeur = (DOUBLE)sData.ui  ;		
		break;
	case DEVIO_DATA_INT :
		*pdValeur = (DOUBLE)sData.i ;		
		break;
	case DEVIO_DATA_ULONG :
		*pdValeur = (DOUBLE)sData.ul ;		
		break;
	case DEVIO_DATA_LONG :
		*pdValeur = (DOUBLE)sData.l  ;		
		break;
	case DEVIO_DATA_FLOAT :
		*pdValeur = (DOUBLE)sData.f ;		
		break;	
	case DEVIO_DATA_DOUBLE :	
	case DEVIO_DATA_PHYSICAL:
	case DEVIO_DATA_BOOL_2_DOUBLE:
	case DEVIO_DATA_BYTE_2_DOUBLE:
	case DEVIO_DATA_UCHAR_2_DOUBLE:
	case DEVIO_DATA_CHAR_2_DOUBLE:
	case DEVIO_DATA_USHORT_2_DOUBLE:
	case DEVIO_DATA_SHORT_2_DOUBLE:
	case DEVIO_DATA_UINT_2_DOUBLE:
	case DEVIO_DATA_INT_2_DOUBLE:
	case DEVIO_DATA_ULONG_2_DOUBLE:
	case DEVIO_DATA_LONG_2_DOUBLE:
	case DEVIO_DATA_FLOAT_2_DOUBLE:
	case DEVIO_DATA_DOUBLE_2_DOUBLE:
		*pdValeur = sData.d  ;		
		break;
	case DEVIO_BOARD :
	case DEVIO_CHANNEL :
	case DEVIO_EQUIPMENT_INTERFACE :
	case DEVIO_EQUIPMENT :
	case DEVIO_BLOC :
	case DEVIO_TASK :
	case DEVIO_GROUP :
	case DEVIO_GROUP_CONTEXT :
		// statut de communication..
		*pdValeur = (DOUBLE)sData.us ;
		break;
	default:
		usErreur = DEVIO_ILLEGAL ;
		*pdValeur = 0.0 ;
		break;
	}

return(usErreur);
}


// affecter la structure valeur d'un évenement en fonction du type de donnée
DEVIO_API USHORT	DevIoDouble2Value(enum e_DEVIO_IOType usObjectType,DOUBLE dValeur, 
														_PDEVIO_VALUE psData)
{
USHORT usErreur = DEVIO_OK;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
		psData->b = (BOOL)dValeur ;
		break;
	case DEVIO_DATA_BYTE :
		psData->by = (BYTE)dValeur ;
		break;
	case DEVIO_DATA_UCHAR :
		psData->uc = (UCHAR)dValeur ;
		break;
	case DEVIO_DATA_CHAR :
		psData->c = (CHAR)dValeur ;
		break;
	case DEVIO_DATA_USHORT : 
		psData->us = (USHORT)dValeur ;
		break;	
	case DEVIO_DATA_SHORT : 
		psData->s = (SHORT)dValeur ;		
		break;
	case DEVIO_DATA_UINT :
		psData->ui = (UINT)dValeur ;		
		break;
	case DEVIO_DATA_INT :
		psData->i = (INT)dValeur ;		
		break;
	case DEVIO_DATA_ULONG :
		psData->ul = (ULONG)dValeur ;		
		break;
	case DEVIO_DATA_LONG :
		psData->l = (LONG)dValeur ;		
		break;
	case DEVIO_DATA_FLOAT :
		psData->f = (FLOAT)dValeur ;		
		break;	
	case DEVIO_DATA_DOUBLE :	
	case DEVIO_DATA_PHYSICAL:
		psData->d = dValeur ;		
		break;
	case DEVIO_DATA_BOOL_2_DOUBLE:
	case DEVIO_DATA_BYTE_2_DOUBLE:
	case DEVIO_DATA_UCHAR_2_DOUBLE:
	case DEVIO_DATA_CHAR_2_DOUBLE:
	case DEVIO_DATA_USHORT_2_DOUBLE:
	case DEVIO_DATA_SHORT_2_DOUBLE:
	case DEVIO_DATA_UINT_2_DOUBLE:
	case DEVIO_DATA_INT_2_DOUBLE:
	case DEVIO_DATA_ULONG_2_DOUBLE:
	case DEVIO_DATA_LONG_2_DOUBLE:
	case DEVIO_DATA_FLOAT_2_DOUBLE:
	case DEVIO_DATA_DOUBLE_2_DOUBLE:
		psData->d = dValeur ;		
		break;

	case DEVIO_BOARD :
	case DEVIO_CHANNEL :
	case DEVIO_EQUIPMENT_INTERFACE :
	case DEVIO_EQUIPMENT :
	case DEVIO_BLOC :
	case DEVIO_TASK :
	case DEVIO_GROUP :
	case DEVIO_GROUP_CONTEXT :
		// statut de communication..
		psData->us = (USHORT)dValeur;
		break;
	default:
		usErreur = DEVIO_ILLEGAL ;
		break;
	}

return(usErreur);
}

DEVIO_API USHORT DevIONumType2Handle(USHORT usObjectType, DEVIO_OBJECT_NUMBER ulObjectNumber,
												_PDEVIO_OBJECT_HANDLE psHandle)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_BLOC		psBloc;

	if(ulObjectNumber != DEVIO_UNSIGNIFIANT)
	{
		// touver le HANDE de la donnée
		switch(usObjectType)
		{
		case DEVIO_SERVER:			// server it self
			*psHandle = DEVIO_NO_HANDLE;
			break;
		case DEVIO_CHANNEL_PARAMETERS:	// software who drive the channal
			*psHandle = sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
			*psHandle = sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
			*psHandle = sDevIODb[DEVIO_BOARD].sMem.psBoard[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_CHANNEL:			// hardware : canal (COMx...)
			*psHandle = sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
			*psHandle = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
			*psHandle = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_BLOC:				// blocs of I/O 
			// Modif CF 27/02/07
			// Chaînage de blocs !!
			psBloc = DevioGetBlocHeader_NoLoop(ulObjectNumber);
			if (psBloc)
				*psHandle = psBloc->sHeader.hHandle ;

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
		//case DEVIO_DATA_DAY_TIME:	// equipment time and day
		case DEVIO_DATA_ARRAY:		// array of I/O with same type
		case DEVIO_DATA_STRUCTURE:	// structures
		case DEVIO_DATA_STRING:	// String
			*psHandle = sDevIODb[usObjectType].sMem.psData[ulObjectNumber].sHeader.hHandle ;
			break;
		
		case DEVIO_DATA_DAY_TIME:	// equipment time and day
			// Modif CF 12/03/07 DEVIO_DATA_DAY_TIME ne peut être traité comme un DEVIO_DATA
			*psHandle = sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[ulObjectNumber].sHeader.hHandle ;
			break;

		case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
			*psHandle = sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_DATA_FILE:		// files echange with equipments
			*psHandle = sDevIODb[DEVIO_DATA_FILE].sMem.psFile[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
			*psHandle = sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
			*psHandle = sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_DATA_ALARM:		// server internal logicals datas = Function(I/O) 		
			*psHandle = sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[ulObjectNumber].sLogical.sHeader.hHandle ;
			break;
		case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
			*psHandle = sDevIODb[DEVIO_DATA_COUNTER].sMem.psChannelInterface[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 		
			*psHandle = sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_TASK: // server internal task	
			*psHandle = sDevIODb[DEVIO_TASK].sMem.psTask[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_GROUP: // server internal group
			*psHandle = sDevIODb[DEVIO_GROUP].sMem.psGroup[ulObjectNumber].sHeader.hHandle ;
			break;
		case DEVIO_GROUP_CONTEXT: // server internal group
			*psHandle = sDevIODb[DEVIO_GROUP].sMem.psContext[ulObjectNumber].sHeader.hHandle ;
			break;

		default:
			usErreur = DEVIO_NOT_FOUND ;
			*psHandle = DEVIO_NO_HANDLE ;
			break;
		}
	}
	else
	{
		usErreur = DEVIO_NOT_FOUND ;
		*psHandle = DEVIO_NO_HANDLE ;
	}

return(usErreur);

}

// retourne un RID unique pour association des Questions / réponses
// ec RID est TOUJOURS supérieur à DEVIO_RID_MAX pour ne pas confondre avec les
// requêtes de RID fix (READ,INIT,WRITE...
USHORT usDevIODynamiqueRid = DEVIO_RID_MAX ;

USHORT DevIOGetRid(VOID)
{
	// Rid suivant.
	usDevIODynamiqueRid += 1 ;
	// touours supérieur à DEVIO_RID_MAX
	if(usDevIODynamiqueRid == 0 )
		usDevIODynamiqueRid = DEVIO_RID_MAX ;

return(usDevIODynamiqueRid);
}


BOOL DEVIO_API DevIOChannelStatusIsError(enum	e_DEVIO_Status usStatus)
{
BOOL bErreur = TRUE ;

	switch(usStatus)
	{
	case DEVIO_DISCONNECTION:
	case DEVIO_CONNECTION :
	case DEVIO_BUSY :
		bErreur = FALSE ;
		break;
	default :
		break;
	}

return(bErreur);
}



DEVIO_API PSZ DevIOHour2Text(enum e_DEVIO_HOURS usIndex)
{
	// raz chaine ;
	pszHour2Text[0] = 0 ;

	switch(usLangage)
	{
	case DEVIO_FRANCAIS :
		{
			//
			switch(usIndex)
			{
			case DEVIO_COURANT :
				strcpy(pszHour2Text,"CR");
				break;
			case DEVIO_SECOND:
				strcpy(pszHour2Text,"SC");
				break;
			case DEVIO_MINUTE:
				strcpy(pszHour2Text,"MN");
				break;
			case DEVIO_HOUR:
				strcpy(pszHour2Text,"HR");
				break;
			case DEVIO_DAY:
				strcpy(pszHour2Text,"DY");
				break;
			case DEVIO_WEEK:
				strcpy(pszHour2Text,"WK");
				break;
			case DEVIO_MONTH:
				strcpy(pszHour2Text,"MO");
				break;
			case DEVIO_YEAR :
				strcpy(pszHour2Text,"YR");
				break;
			case DEVIO_INFINITE:
				strcpy(pszHour2Text,"IF");
				break;
			default :
				sprintf(pszHour2Text,"?:%u",usIndex);
				break;
			}
		}
		break;
	default :
		// par défault en ANGLAIS

		break;
	}

return(pszHour2Text);
}

#endif // SAF  quelques fonctions utilitaires sont compilée dans une librairie "réduite" pour SAF


DEVIO_API PSZ DevIOObjectType2Text(enum e_DEVIO_Objects usObjectType)
{
PSZ pszText ;

	// raz chaine ;
	pszObjectType2Text[0] = 0 ;

	switch(usObjectType)
	{
	case DEVIO_SERVER:
		pszText = "server";
		break;
	case DEVIO_CHANNEL_INTERFACE:
		pszText = "channel interface";
		break;
	case DEVIO_CHANNEL_PARAMETERS:
		pszText = "channel parameter";
		break;
	case DEVIO_BOARD:
		pszText = "board";
		break;
	case DEVIO_CHANNEL:
		pszText = "channel";
		break;
	case DEVIO_EQUIPMENT_INTERFACE:
		pszText = "equipment interface";
		break;
	case DEVIO_EQUIPMENT:
		pszText = "equipment";
		break;
	case DEVIO_BLOC:
		pszText = "bloc";
		break;
	case DEVIO_DATA_BOOL:
		pszText = "bool";
		break;
	case DEVIO_DATA_BYTE:
		pszText = "byte";
		break;
	case DEVIO_DATA_UCHAR:
		pszText = "uchar";
		break;
	case DEVIO_DATA_CHAR:
		pszText = "char";
		break;
	case DEVIO_DATA_USHORT:
		pszText = "ushort";
		break;
	case DEVIO_DATA_SHORT:
		pszText = "short";
		break;
	case DEVIO_DATA_UINT:
		pszText = "uInt";
		break;
	case DEVIO_DATA_INT:
		pszText = "int";
		break;
	case DEVIO_DATA_ULONG:
		pszText = "ulong";
		break;
	case DEVIO_DATA_LONG:
		pszText = "long";
		break;
	case DEVIO_DATA_FLOAT:
		pszText = "float";
		break;
	case DEVIO_DATA_DOUBLE:
		pszText = "double";
		break;
	case DEVIO_DATA_DAY_TIME:
		pszText = "day time";
		break;
	case DEVIO_DATA_ARRAY:
		pszText = "array";
		break;	
	case DEVIO_DATA_STRING:
		pszText = "string";
		break;	
	case DEVIO_DATA_STRUCTURE:
		pszText = "structure";
		break;
	case DEVIO_DATA_HISTORICAL:
		pszText = "historical";
		break;
	case DEVIO_DATA_HISTORICALS_RECORDS:	
		pszText = "historical record";
		break;
	case DEVIO_DATA_FILE:
		pszText = "file";
		break;
	case DEVIO_DATA_PHYSICAL:
		pszText = "physical";		
		break;
	case DEVIO_DATA_LOGICAL:
		pszText = "logical";
		break;
	case DEVIO_DATA_ALARM:
		pszText = "alarm";
		break;
	case DEVIO_DATA_COUNTER:
		pszText = "counter";
		break;
	case DEVIO_DATA_CHRONOMETER:
		pszText = "chronometer";
		break;
	// classes d'objects
	case DEVIO_OBJECTS_ANALOG:
		pszText = "Class: Analog";
		break;
	case DEVIO_OBJECTS_LOGICAL:
		pszText = "Class: Logical";
		break;
	case DEVIO_OBJECTS_ARRAY:
		pszText = "Class: Array";
		break;
	case DEVIO_OBJECTS_INTEGER:
		pszText = "Class: Integer";
		break;
	case DEVIO_OBJECTS_REAL:
		pszText = "Class: Real";
		break;
	case DEVIO_TASK:
		pszText = "task";
		break;
	case DEVIO_GROUP:
		pszText = "group";
		break;
	case DEVIO_GROUP_CONTEXT:
		pszText = "context group";
		break;

	// E/S converties	
	case DEVIO_DATA_BOOL_2_DOUBLE:
		pszText = "bool->double";
		break;
	case DEVIO_DATA_BYTE_2_DOUBLE:
		pszText = "byte->double";
		break;
	case DEVIO_DATA_UCHAR_2_DOUBLE:
		pszText = "uchar->double";
		break;
	case DEVIO_DATA_CHAR_2_DOUBLE:
		pszText = "char->double";
		break;
	case DEVIO_DATA_USHORT_2_DOUBLE:
		pszText = "ushort->double";
		break;
	case DEVIO_DATA_SHORT_2_DOUBLE:
		pszText = "short->double";
		break;
	case DEVIO_DATA_UINT_2_DOUBLE:
		pszText = "uInt->double";
		break;
	case DEVIO_DATA_INT_2_DOUBLE:
		pszText = "int->double";
		break;
	case DEVIO_DATA_ULONG_2_DOUBLE:
		pszText = "uLong->double";
		break;
	case DEVIO_DATA_LONG_2_DOUBLE:
		pszText = "long->double";
		break;
	case DEVIO_DATA_FLOAT_2_DOUBLE:
		pszText = "float->double";
		break;
	case DEVIO_DATA_DOUBLE_2_DOUBLE:
		pszText = "double->double";
		break;

	default:
		sprintf(pszObjectType2Text,"?type:%u",usObjectType);
		pszText = pszObjectType2Text;
		break;
	}


return(pszText);
}

CHAR pszStatus2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOStatus2Text(enum	e_DEVIO_Status usValue)
{
PSZ pszText ;

	pszStatus2Text[0] = 0 ;

	switch(usValue)
	{
	case DEVIO_OK: 
		pszText = "OK" ;
		break ;
	case DEVIO_NO_OK:		
		pszText = "ERROR" ;
		break ;
	case DEVIO_BUSY:
		pszText = "BUSY" ;
		break ;
	case DEVIO_WAIT_INIT:
		pszText = "WAIT_INIT" ;
		break ;
	case DEVIO_ERROR_LOAD:
		pszText = "ERROR_LOAD" ;
		break ;
	case DEVIO_NOT_SUPPORTED:
		pszText = "NOT_SUPPORTED" ;
		break ;
	case DEVIO_SYSTEM_ERROR:
		pszText = "SYSTEM_ERROR" ;
		break ;
	case DEVIO_ILLEGAL:
		pszText = "ILLEGAL" ;
		break ;
	case DEVIO_TOO_SMALL:
		pszText = "RESSOURCE_TOO_SMALL" ;
		break ;
	case DEVIO_NO_DATA:
		pszText = "NO_DATA" ;
		break ;
	case DEVIO_NOT_FOUND:
		pszText = "NOT_FOUND" ;
		break ;
	case DEVIO_BAD_PARAMETERS:
		pszText = "BAD_PARAMETERS" ;
		break ;
	case DEVIO_BAD_OBJECT:
		pszText = "BAD_OBJECT" ;
		break ;
	case DEVIO_BAD_CONFIG:
		pszText = "BAD_CONFIG" ;
		break ;
	case DEVIO_DISCONNECTION:
		pszText = "DISCONNECTION" ;
		break ;
	case DEVIO_CONNECTION:
		pszText = "CONNECTION" ;
		break ;
	case DEVIO_INCOMING_CALL:
		pszText = "INCOMING_CALL" ;
		break ;
	case DEVIO_EQUIPMENT_DISCONNECTION:
		pszText = "EQUIPMENT_DISCONNECTION" ;
		break ;
	case DEVIO_EQUIPMENT_CONNECTION:
		pszText = "EQUIPMENT_CONNECTION" ;
		break ;
	case DEVIO_MAX_ECHANGES:
		pszText = "MAX_ECHANGES" ;
		break ;
	case DEVIO_WARNING_SESSION_TIME:
		pszText = "WARNING_SESSION_TIME" ;
		break ;
	case DEVIO_WARNING_INACTIVITY_TIME:
		pszText = "WARNING_INACTIVITY_TIME" ;
		break ;
	case DEVIO_TIMEOUT_SESSION:
		pszText = "TIMEOUT_SESSION" ;
		break ;
	case DEVIO_TIMEOUT_ACTIVITY:
		pszText = "TIMEOUT_ACTIVITY" ;
		break ;
	case DEVIO_TIMEOUT_RESPONSE:
		pszText = "TIMEOUT_RESPONSE" ;
		break ;
	case DEVIO_TIMEOUT_BYTE:
		pszText = "TIMEOUT_BYTE" ;
		break ;
	case DEVIO_CHECKSUM_ERROR:
		pszText = "CHECKSUM_ERROR" ;
		break ;
	case DEVIO_NO_BD_REFRESH:
		pszText = "NO_BD_REFRESH" ;
		break ;
	case DEVIO_INHIBITION:
		pszText = "INHIBITION" ;
		break ;
	case DEVIO_INHIBITION_ON:
		pszText = "INHIBITION_ON" ;
		break ;
	case DEVIO_INHIBITION_OFF:
		pszText = "INHIBITION_OFF" ;
		break ;
	case DEVIO_ALREADY:	//
		pszText = "ALREADY" ;
		break ;
	case DEVIO_ERROR_OPEN:
		pszText = "ERROR_OPEN" ;
		break ;
	case DEVIO_HARDWARE_FAILURE:
		pszText = "HARDWARE_FAILURE" ;
		break ;
	case DEVIO_ACCES_DENIED:
		pszText = "ACCES_DENIED" ;
		break ;
	case DEVIO_NOT_AVAILABLE:
		pszText = "NOT_AVAILABLE" ;
		break ;
	case DEVIO_NOT_READY:
		pszText = "NOT_READY" ;
		break ;
	case DEVIO_LINE_BUSY:
		pszText = "LINE_BUSY" ;
		break ;
	case DEVIO_VOICE_ANSWER:
		pszText = "VOICE_ANSWER" ;
		break ;
	case DEVIO_NO_ANSWER:
		pszText = "NO_ANSWER" ;
		break ;
	case DEVIO_TEMPORIZE:
		pszText = "TEMPORIZE" ;
		break ;
	case DEVIO_NO_CARRIER:
		pszText = "NO_CARRIER" ;
		break ;
	case DEVIO_NO_DIAL_TONE:
		pszText = "NO_DIAL_TONE" ;
		break;
	case DEVIO_AUTHENTICATION_FAILURE :
		pszText = "AUTHENTICATION_FAILURE" ;
		break;
	case 	DEVIO_LAST_ERROR_CNX:
		pszText = "LAST_ERROR_CNX" ;
		break;
	case DEVIO_PROCESS_EQUIPMENT_CONNECTION:
		pszText = "PROCESS_EQUIPMENT_CONNECTION" ;
		break;
	case DEVIO_JUNCTION:
		pszText = "JUNCTION" ;
		break;
	case DEVIO_OVERRUN_ERROR:
		pszText = "OVERRUN_ERROR" ;
		break;
	case DEVIO_PARITY_ERROR:
		pszText = "PARITY_ERROR" ;
		break;
	case DEVIO_FRAMING_ERROR:
		pszText = "FRAMING_ERROR" ;
		break;
	// this status are not errors
	case DEVIO_DIAL_TONE:	 
		pszText = "DIAL_TONE" ;
		break;
	case DEVIO_DIALING:
		pszText = "DIALING" ;
		break;
	case DEVIO_RING_INDICATION:
		pszText = "RING" ;
		break;
	case DEVIO_PROCEEDING:
		pszText = "PROCEEDING" ;
		break;
	case DEVIO_TASK_START:
		pszText = "TASK_START" ;
		break;
	case DEVIO_TASK_STOP:
		pszText = "TASK_STOP" ;
		break;
	case DEVIO_TASK_RUN:
		pszText = "TASK_RUN" ;
		break;
	case DEVIO_TASK_INHIBITION_ON:	
		pszText = "TASK_INHIBITION_ON" ;
		break;
	case DEVIO_TASK_INHIBITION_OFF:	
		pszText = "TASK_INHIBITION_OFF" ;
		break;
	case DEVIO_TRIGGER_INHIBITION_ON:		
		pszText = "TRIGGER_INHIBITION_ON" ;
		break;
	case DEVIO_TRIGGER_INHIBITION_OFF:	
		pszText = "TRIGGER_INHIBITION_OFF" ;
		break;
	case DEVIO_GROUP_OBJECT_EXIST:	
		pszText = "GROUP_OBJECT_EXIST" ;
		break;
	case DEVIO_OPERAND_INHIBITION_ON:	
		pszText = "OPERAND_INHIBITION_ON" ;
		break;
	case DEVIO_OPERAND_INHIBITION_OFF:	
		pszText = "OPERAND_INHIBITION_OFF" ;
		break;
	case DEVIO_DATA_ERROR:
		pszText = "DATA_ERROR" ;
		break;
	case DEVIO_DISCOVERY_START:
		pszText = "DISCOVERY_START";			
		break;
	case DEVIO_DISCOVERY_STOP:
		pszText = "DISCOVERY_STOP";			
		break;
	case DEVIO_CONTROL_START:
		pszText = "CONTROL_START";			
		break;
	case DEVIO_CONTROL_STOP:
		pszText = "CONTROL_STOP";			
		break;
	case DEVIO_IMPORT_START:
		pszText = "IMPORT_START";			
		break;
	case DEVIO_IMPORT_STOP:
		pszText = "IMPORT_STOP";				
		break;
	case DEVIO_DB_UPDATE_START:
		pszText = "DB_UPDATE_START";			
		break;
	case DEVIO_DB_UPDATE_STOP :
		pszText = "DB_UPDATE_STOP";			
		break;
	case DEVIO_HISTORICAL_DATA_COMPLETE:
		pszText = "HISTORICAL_DATA_COMPLETE";	
		break;
	case DEVIO_HISTORICAL_DATA_UNCOMPLETE :
		pszText = "HISTORICAL_DATA_UNCOMPLETE";
		break;
	case DEVIO_REALTIME_DATA_COMPLETE:
		pszText = "REALTIME_DATA_COMPLETE";
		break;
	case DEVIO_REALTIME_DATA_UNCOMPLETE:
		pszText = "REALTIME_DATA_UNCOMPLETE";	
		break;
	case DEVIO_UNSIGNIFIANT_S:
		pszText = "UNSIGNIFIANT" ;
		break;
	case DEVIO_UNSOLICITED_DISCONNECTION:
		pszText = "UNSOLICITED_DISCONNECTION";
		break;
	default:
		sprintf(pszStatus2Text,"?Status:%u",usValue);
		pszText = pszStatus2Text;
		break;

	}

return(pszText);
}

DEVIO_API PSZ DevIOState2Text(enum	e_DEVIO_Status usValue)
{
return(DevIOStatus2Text(usValue));
}

DEVIO_API PSZ DevIORecordType2Text(USHORT usTypeRecord)
{
PSZ pszText ;

	switch(usTypeRecord)
	{
	case HISTO_RECORD_TYPE_MEASURE_STATE_ALARM:
		pszText = "HISTO";
		break;
	case HISTO_RECORD_TYPE_MEASURE_STATE:
		pszText = "VALUES";
		break;
	case HISTO_RECORD_TYPE_ALARM:
		pszText = "ALARMS";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_CNX:
		pszText = "CNX";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_DCNX:
		pszText = "DCNX";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN:
		pszText = "UNK_EQ";
		break;
	case HISTO_RECORD_TYPE_UNKNOWN:
		pszText = "UNK_VAR";
		break;
	default:
		pszText = "UNK_TYPE";
		break;
	}

return(pszText);
}

DEVIO_API PSZ DevIORecordFamily2Text(USHORT usTypeRecord)
{
PSZ pszText ;

	switch(usTypeRecord)
	{
	case HISTO_RECORD_TYPE_MEASURE_STATE_ALARM:
		pszText = "HISTO";
		break;
	case HISTO_RECORD_TYPE_MEASURE_STATE:
		pszText = "VALUES";
		break;
	case HISTO_RECORD_TYPE_ALARM:
		pszText = "ALARMS";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_CNX:
		pszText = "CNX";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_DCNX:
		pszText = "CNX";
		break;
	case HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN:
		pszText = "CNX";
		break;
	case HISTO_RECORD_TYPE_UNKNOWN:
		pszText = "CNX";
		break;
	default:
		pszText = "UNK_FAMILY";
		break;
	}

return(pszText);
}

CHAR pszBoardType2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOBoardType2Text(enum e_DEVIO_Board usValue)
{
PSZ pszText ;

	// raz chaine ;
	pszBoardType2Text[0] = 0 ;

	switch(usValue)
	{
	case DEVIO_UC:
		pszText = "DEVIO_UC";
		break ;
	case DEVIO_ARTIC_IBM:
		pszText = "DEVIO_ARTIC_IBM";
		break ;
	case DEVIO_NO_BOARD:
		pszText = "DEVIO_NO_BOARD";
		break ;
	default:
		sprintf(pszBoardType2Text,"?BoardType:%u",usValue);
		pszText = pszBoardType2Text;
		break;
	}


return(pszText);
}

CHAR pszLinkType2Tex[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOLinkType2Text(enum e_DEVIO_Links usValue)
{
	// raz chaine ;
	pszLinkType2Tex[0] = 0 ;

	switch(usValue)
	{
	case DEVIO_LNK_DIRECT:		
		strcpy(pszLinkType2Tex,"DEVIO_LNK_DIRECT");
		break ;
	case DEVIO_LNK_ETHERNET:
		strcpy(pszLinkType2Tex,"DEVIO_LNK_ETHERNET");		
		break ;
	case DEVIO_LNK_ISDN:		
		strcpy(pszLinkType2Tex,"DEVIO_LNK_ISDN");		
		break ;
	case DEVIO_LNK_RTC:
		strcpy(pszLinkType2Tex,"DEVIO_LNK_RTC");
		break ;		
	case DEVIO_LNK_LS:
		strcpy(pszLinkType2Tex,"DEVIO_LNK_LS");
		break ;		
	case DEVIO_LNK_NO_INTERFACE:	
		strcpy(pszLinkType2Tex,"DEVIO_LNK_NO_INTERFACE");
		break ;
	default:
		sprintf(pszLinkType2Tex,"?LinkType:%u",usValue);
		break;
	}

return(pszLinkType2Tex);
}

CHAR pszIoCtrl2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOIoCtrl2Text(enum e_DEVIO_IOCTRL usIoCtrl)
{
	// raz chaine ;
	pszIoCtrl2Text[0] = 0 ;

	switch(usIoCtrl)
	{
	case DEVIO_START:
		strcpy(pszIoCtrl2Text,"DEVIO_START");
		break;
	case DEVIO_STOP:
		strcpy(pszIoCtrl2Text,"DEVIO_STOP");
		break;
	case DEVIO_LOAD:
		strcpy(pszIoCtrl2Text,"DEVIO_LOAD");
		break;
	case DEVIO_UNLOAD:
		strcpy(pszIoCtrl2Text,"DEVIO_UNLOAD");
		break;
	case DEVIO_STATUS:
		strcpy(pszIoCtrl2Text,"DEVIO_STATUS");
		break;
	case DEVIO_DEL:
		strcpy(pszIoCtrl2Text,"DEVIO_DEL");
		break;
	case DEVIO_DIR:
		strcpy(pszIoCtrl2Text,"DEVIO_DIR");
		break;
	case DEVIO_CHGDIR:
		strcpy(pszIoCtrl2Text,"DEVIO_CHGDIR");
		break;
	case DEVIO_CNX:
		strcpy(pszIoCtrl2Text,"DEVIO_CNX");
		break;
	case DEVIO_DISCNX:
		strcpy(pszIoCtrl2Text,"DEVIO_DISCNX");
		break;
	case DEVIO_INITIALISATION:
		strcpy(pszIoCtrl2Text,"DEVIO_INITIALISATION");
		break;
	case DEVIO_RUN:
		strcpy(pszIoCtrl2Text,"DEVIO_RUN");
		break;
	case DEVIO_ABORT:
		strcpy(pszIoCtrl2Text,"DEVIO_ABORT");
		break;
		
	case DEVIO_CNX_UNSOLLICITED:
		strcpy(pszIoCtrl2Text,"DEVIO_UNSOLLICITED_CNX");
		break;

	case DEVIO_DCNX_UNSOLLICITED:
		strcpy(pszIoCtrl2Text,"DEVIO_UNSOLLICITED_DCNX");
		break;

	default:
		sprintf(pszIoCtrl2Text,"?IoCtrl: %u=H%x",usIoCtrl,usIoCtrl);
		break;
	}

return(pszIoCtrl2Text);
}


CHAR pszAcces2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOAcces2Text(enum e_DEVIO_Access usAccesType)
{
	// raz chaine ;
	pszAcces2Text[0] = 0 ;

	switch(usAccesType)
	{
	case DEVIO_READ:
		strcpy(pszAcces2Text,"DEVIO_READ");
		break;
	case DEVIO_WRITE:
		strcpy(pszAcces2Text,"DEVIO_WRITE");
		break;
	case DEVIO_SYNCHRONE:
		strcpy(pszAcces2Text,"DEVIO_SYNCHRONE");
		break;
	case DEVIO_ASYNCHRONE:
		strcpy(pszAcces2Text,"DEVIO_ASYNCHRONE");
		break;
	case DEVIO_MEMORY:
		strcpy(pszAcces2Text,"DEVIO_MEMORY");
		break;
	case DEVIO_PERIODIC:
		strcpy(pszAcces2Text,"DEVIO_PERIODIC");
		break;
	case DEVIO_EVENT:
		strcpy(pszAcces2Text,"DEVIO_EVENT");
		break;
	case DEVIO_INTERNAL:
		strcpy(pszAcces2Text,"DEVIO_INTERNAL");
		break;
	case DEVIO_IE_REQUEST:
		strcpy(pszAcces2Text,"DEVIO_IE_REQUEST");
		break;
	default:
		sprintf(pszAcces2Text,"?AccesType:%u",usAccesType);
		break;
	}

return(pszAcces2Text);
}

CHAR pszIoType2Text[MAX_TEXTE_VALEUR2TEXTE+1];


CHAR pszParameters2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIoParity2Text(USHORT usParity)
{
	switch(usParity)
	{
	case DEVIO_PARITY_NO :
		strcpy(pszParameters2Text,"No   ");
		break;
	case DEVIO_PARITY_ODD :
		strcpy(pszParameters2Text,"Odd  ");
		break;
	case DEVIO_PARITY_EVEN :
		strcpy(pszParameters2Text,"Even ");
		break;
	case DEVIO_PARITY_MARK :
		strcpy(pszParameters2Text,"Mark ");
		break;
	case DEVIO_PARITY_SPACE :
		strcpy(pszParameters2Text,"Space");
		break;

	}
return(pszParameters2Text);
}

DEVIO_API PSZ DevIoStopBits2Text(USHORT usStopBits)
{
	switch(usStopBits)
	{
	case DEVIO_STOPBITS_1 :
		strcpy(pszParameters2Text,"1  ");
		break;
	case DEVIO_STOPBITS_1_5 :
		strcpy(pszParameters2Text,"1.5");
		break;
	case DEVIO_STOPBITS_2:
		strcpy(pszParameters2Text,"2  ");
		break;

	}
return(pszParameters2Text);
}

CHAR pszFirtsNLastAccess[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOFirstNLast2Text(enum e_DEVIO_FirstLastAcces usFirtsNLastAccess)
{
	// raz chaine ;
	pszFirtsNLastAccess[0] = 0 ;

	switch(usFirtsNLastAccess)
	{
	case DEVIO_ACCES_FIRST:
		strcpy(pszFirtsNLastAccess,"DEVIO_ACCES_FIRST");
		break;
	case DEVIO_ACCES_N:
		strcpy(pszFirtsNLastAccess,"DEVIO_ACCES_N");
		break;
	case DEVIO_ACCES_LAST:
		strcpy(pszFirtsNLastAccess,"DEVIO_ACCES_LAST");
		break;
	default:
		sprintf(pszFirtsNLastAccess,"?FirstNLast:%u",usFirtsNLastAccess);
		break;
	}

return(pszFirtsNLastAccess);
}

DEVIO_API PSZ DevIOValue2Text(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue)
{
CHAR pszValeurArray[MAX_TEXTE_VALEURARRAY+1];
USHORT usCmp,usNbValue;
	// raz chaine ;
	pszValeur2Text[0] = 0 ;

	if(usObjectType != DEVIO_UNSIGNIFIANT)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur2Text,"<><%e>",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_SERVER:
				strcpy(pszValeur2Text,"<Server><>");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur2Text,"<><ChannelInterface>");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur2Text,"<><ChannelParameters>");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur2Text,"<%x><%u> ",sValue.us,sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_BLOC:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.b,sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.by,sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur2Text,"<%x><%c>",sValue.c,sValue.c);
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur2Text,"<%x><%c>",sValue.c,sValue.c);
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur2Text,"<%x><%hu>",sValue.us,sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur2Text,"<%x><%hi>",sValue.s,sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.ui,sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur2Text,"<%x><%i>",sValue.i,sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur2Text,"<%lx><%lu>",sValue.ul,sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur2Text,"<%lx><%li>",sValue.l,sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur2Text,"<><%10.10g>",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur2Text,"<><%20.20g>",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur2Text,"<><DayTime>");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur2Text,"<%u><%u>	",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
				{
					if((strlen(pszValeur2Text) + sizeof(pszValeurArray) ) >= MAX_TEXTE_VALEUR2TEXTE)
						break;

					// encore de la place...creer l'affichage de l avaleur de cet octet
					sprintf(pszValeurArray, "<%02x>", ((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
					// ajouter la valeur
					strcat(pszValeur2Text,pszValeurArray);
				}
				break;
			case DEVIO_DATA_ARRAY:
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				// nombre de valeurs dans le buffer : les chrono et compteurs sont vus comme des tableaux
				usNbValue = DevIONumberOfValueInBuffer(&sValue)	 ;
				// en entete les nombre de valeur max et reelle dans le tableau
				sprintf(pszValeur2Text,"<%u><%u>	",
						DevIOMaxNumberOfValueInBuffer(&sValue),	usNbValue	);
				// derrière, les valeurs réelle
				for(usCmp = 0 ; usCmp < usNbValue ; usCmp++)
				{
					if((strlen(pszValeur2Text) + sizeof(pszValeurArray) ) < MAX_TEXTE_VALEUR2TEXTE)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray,"%s",
										DevIOTxtValueInBuffer(&sValue,usCmp));
						// ajouter la valeur
						strcat(pszValeur2Text,pszValeurArray);
					}
				}
				break;	
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur2Text,"<><?Historical>");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				sprintf(pszValeur2Text,"<><?HistoricalRecords>");
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur2Text,"<><?File>");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur2Text,"<><%e>",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur2Text,"<%x><%u>",sValue.b,sValue.b);
				break;

			case DEVIO_OBJECTS_LOGICAL:
				return DevIOValue2Text(DEVIO_DATA_BOOL, sValue);
				break;
			case DEVIO_OBJECTS_ARRAY:
				return DevIOValue2Text(DEVIO_DATA_ARRAY, sValue);
				break;
			case DEVIO_OBJECTS_INTEGER:
				return DevIOValue2Text(DEVIO_DATA_LONG, sValue);
				break;
			case DEVIO_OBJECTS_REAL:
				return DevIOValue2Text(DEVIO_DATA_DOUBLE, sValue);
				break;

			default:
				sprintf(pszValeur2Text,"<><?ObjectType:%u> ",usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur2Text,"<><?ObjectType:%u> ",usObjectType);
	}

return(pszValeur2Text);
}

DEVIO_API PSZ DevIODecimalValue2Text(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue)
{
CHAR pszValeurArray[MAX_TEXTE_VALEURARRAY+1];
USHORT usCmp,usNbValue;
	// raz chaine ;
	pszValeur2Text[0] = 0 ;

	if(usObjectType != DEVIO_UNSIGNIFIANT)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur2Text,"<%e>",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_SERVER:
				strcpy(pszValeur2Text,"?Server");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur2Text,"?ChannelInterface");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur2Text,"?ChannelParameters");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur2Text,"%u",sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur2Text,"%u ",sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur2Text,"%u",sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				sprintf(pszValeur2Text,"%u",sValue.us);
				break;
			case DEVIO_BLOC:
				sprintf(pszValeur2Text,"%u",sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur2Text,"%u",sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur2Text,"%u",sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur2Text,"%u",sValue.c);
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur2Text,"%u",sValue.c);
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur2Text,"%hu",sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur2Text,"%hi",sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur2Text,"%u",sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur2Text,"%i",sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur2Text,"%lu",sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur2Text,"%li",sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur2Text,"%f",(DOUBLE)sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur2Text,"%f",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur2Text,"?DayTime");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur2Text,"Structure :LengthMax=%05u Length=%05u ",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);
				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
				{
					if((strlen(pszValeur2Text) + sizeof(pszValeurArray) ) < MAX_TEXTE_VALEUR2TEXTE)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray," %04u[%02x]",
							usCmp,((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
						// ajouter la valeur
						strcat(pszValeur2Text,pszValeurArray);
					}
				}
				break;
			case DEVIO_DATA_ARRAY:
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				// nombre de valeurs dans le buffer : les chrono et compteurs sont vus comme des tableaux
				usNbValue = DevIONumberOfValueInBuffer(&sValue)	 ;
				// en entete les nombre de valeur max et reelle dans le tableau
				sprintf(pszValeur2Text,"%u %u",
						DevIOMaxNumberOfValueInBuffer(&sValue),	usNbValue	);
				// derrière, les valeurs réelle
				for(usCmp = 0 ; usCmp < usNbValue ; usCmp++)
				{
					if((strlen(pszValeur2Text) + sizeof(pszValeurArray) ) < MAX_TEXTE_VALEUR2TEXTE)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray,"	%s",
										DevIOTxtValueInBuffer(&sValue,usCmp));
						// ajouter la valeur
						strcat(pszValeur2Text,pszValeurArray);
					}
				}
				break;	
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur2Text,"?Historical");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				sprintf(pszValeur2Text,"?HistoricalRecords");
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur2Text,"?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur2Text,"%e",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur2Text,"%u",sValue.b);
				break;
			default:
				sprintf(pszValeur2Text,"?ObjectType:%u ",usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur2Text,"<><?ObjectType:%u> ",usObjectType);
	}

return(pszValeur2Text);
}

CHAR pszStructStatus2Text[MAX_TEXTE_VALEUR2TEXTE+1];

DEVIO_API PSZ DevIOStructStatus2Text(_DEVIO_STATUS sDevIOStatus)
{
	// raz chaine ;
	pszStructStatus2Text[0] = 0 ;

	if(sDevIOStatus.usBoard != DEVIO_UNSIGNIFIANT_S)
	{
		strcat(pszStructStatus2Text,"Board: ");
		strcat(pszStructStatus2Text,DevIOStatus2Text(sDevIOStatus.usBoard));
	}

	if(sDevIOStatus.usChannelInterface != DEVIO_UNSIGNIFIANT_S)
	{
		strcat(pszStructStatus2Text,"Channel Interface: ");
		strcat(pszStructStatus2Text,DevIOStatus2Text(sDevIOStatus.usChannelInterface));
	}

	if(sDevIOStatus.usChannel != DEVIO_UNSIGNIFIANT_S)
	{
		strcat(pszStructStatus2Text,"Channel: ");
		strcat(pszStructStatus2Text,DevIOStatus2Text(sDevIOStatus.usChannel));
	}

	if(sDevIOStatus.usEquipmentInterface != DEVIO_UNSIGNIFIANT_S)
	{
		strcat(pszStructStatus2Text,"Equipment Interface: ");
		strcat(pszStructStatus2Text,DevIOStatus2Text(sDevIOStatus.usEquipmentInterface));
	}


	if(sDevIOStatus.usEquipment != DEVIO_UNSIGNIFIANT_S)
	{
		strcat(pszStructStatus2Text,"Equipment: ");
		strcat(pszStructStatus2Text,DevIOStatus2Text(sDevIOStatus.usEquipment));
	}

return(pszStructStatus2Text);
}

DEVIO_API USHORT DevIOTypeDouble2Type(USHORT usObjectType2Double)
{
USHORT usObjectType;

	usObjectType = usObjectType2Double;

	if(usObjectType2Double != DEVIO_UNSIGNIFIANT_S)
	{
		usObjectType2Double	&= ~DEVIO_DATA_TYPE_2_DOUBLE ;
	}

return(usObjectType);
}

DEVIO_API USHORT DevIoGetSizeType(USHORT usObjectType)
{
USHORT usSize = 0;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL :
		usSize =  sizeof(BOOL);
		break;
	case DEVIO_DATA_BYTE :
		usSize =  sizeof(BYTE);
		break;
	case DEVIO_DATA_UCHAR :
		usSize =  sizeof(UCHAR);
		break;
	case DEVIO_DATA_CHAR :
		usSize =  sizeof(CHAR);
		break;
	case DEVIO_DATA_USHORT : 
		usSize =  sizeof(USHORT);
		break;
	case DEVIO_DATA_SHORT :       
		usSize = sizeof(SHORT);
		break;
	case DEVIO_DATA_UINT :
		usSize =  sizeof(UINT);
		break;
	case DEVIO_DATA_INT :
		usSize =  sizeof(INT);
		break;
	case DEVIO_DATA_ULONG :
		usSize =  sizeof(ULONG);
		break;
	case DEVIO_DATA_LONG :
		usSize =  sizeof(LONG);
		break;
	case DEVIO_DATA_FLOAT :
		usSize =  sizeof(FLOAT);
		break;
	case DEVIO_DATA_DOUBLE :	
		usSize = sizeof(DOUBLE);
		break;
	default:
		usSize = 0 ;
		break;
	}


return(usSize);
}



DEVIO_API USHORT DevIOMaxNumberOfValueInBuffer(_PDEVIO_VALUE psValue)
{
USHORT usNumberOfValue = 0 ; // dans le cas de "bool à double"

	if(psValue->sBuffer.usLengthMax != 0)
	{
		switch(psValue->sBuffer.usObjectType)
		{
			case DEVIO_DATA_BOOL :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(BOOL);
				break;
			case DEVIO_DATA_BYTE :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(BYTE);
				break;
			case DEVIO_DATA_UCHAR :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(UCHAR);
				break;
			case DEVIO_DATA_CHAR :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(CHAR);
				break;
			case DEVIO_DATA_USHORT : 
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(USHORT);
				break;
			case DEVIO_DATA_SHORT :       
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(SHORT);
				break;
			case DEVIO_DATA_UINT :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(UINT);
				break;
			case DEVIO_DATA_INT :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(INT);
				break;
			case DEVIO_DATA_ULONG :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(ULONG);
				break;
			case DEVIO_DATA_LONG :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(LONG);
				break;
			case DEVIO_DATA_FLOAT :
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(FLOAT);
				break;
			case DEVIO_DATA_DOUBLE :	
				usNumberOfValue = psValue->sBuffer.usLengthMax / sizeof(DOUBLE);
				break;
			}
	}

return(usNumberOfValue);
}

DEVIO_API USHORT DevIONumberOfValueInBuffer(_PDEVIO_VALUE psValue)
{
USHORT usNumberOfValue = 0 ; // dans le cas de "bool à double"

	if(psValue->sBuffer.usLength != 0)
	{
		switch(psValue->sBuffer.usObjectType)
		{
			case DEVIO_DATA_BOOL :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(BOOL);
				break;
			case DEVIO_DATA_BYTE :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(BYTE);
				break;
			case DEVIO_DATA_UCHAR :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(UCHAR);
				break;
			case DEVIO_DATA_CHAR :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(CHAR);
				break;
			case DEVIO_DATA_USHORT : 
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(USHORT);
				break;
			case DEVIO_DATA_SHORT :       
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(SHORT);
				break;
			case DEVIO_DATA_UINT :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(UINT);
				break;
			case DEVIO_DATA_INT :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(INT);
				break;
			case DEVIO_DATA_ULONG :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(ULONG);
				break;
			case DEVIO_DATA_LONG :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(LONG);
				break;
			case DEVIO_DATA_FLOAT :
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(FLOAT);
				break;
			case DEVIO_DATA_DOUBLE :	
				usNumberOfValue = psValue->sBuffer.usLength / sizeof(DOUBLE);
				break;
			}
	}

return(usNumberOfValue);
}


DEVIO_API PVOID DevIOAddressOfValueInBuffer(_PDEVIO_VALUE psValue,USHORT usCmpData)
{
PVOID pvAddress = NULL ;

	if(usCmpData < DevIOMaxNumberOfValueInBuffer(psValue))
	{
		switch(psValue->sBuffer.usObjectType)
		{
			case DEVIO_DATA_BOOL :
				pvAddress = &(((PBOOL)(psValue->sBuffer.pvData))[usCmpData]);
				break;
			case DEVIO_DATA_BYTE :
				pvAddress = &(((PBYTE)(psValue->sBuffer.pvData))[usCmpData]);
				break;
			case DEVIO_DATA_UCHAR :
				pvAddress = &((PUCHAR)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_CHAR :
				pvAddress = &((PCHAR)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_USHORT : 
				pvAddress = &((PUSHORT)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_SHORT :       
				pvAddress = &((PSHORT)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_UINT :
				pvAddress = &((PUINT)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_INT :
				pvAddress = &((PINT)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_ULONG :
				pvAddress = &((PULONG)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_LONG :
				pvAddress = &((PLONG)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_FLOAT :
				pvAddress = &((PFLOAT)(psValue->sBuffer.pvData))[usCmpData];
				break;
			case DEVIO_DATA_DOUBLE :	
				pvAddress = &((PDOUBLE)(psValue->sBuffer.pvData))[usCmpData];
				break;
			}
	}
	
return(pvAddress);
}

DEVIO_API PSZ DevIOTxtValueInBuffer(_PDEVIO_VALUE psValue,USHORT usCmpData)
{
PVOID pvAddress = NULL ;

	if(usCmpData < DevIONumberOfValueInBuffer(psValue))
	{
		switch(psValue->sBuffer.usObjectType)
		{
			case DEVIO_DATA_BOOL :
				pvAddress = &(((PBOOL)(psValue->sBuffer.pvData))[usCmpData]);
				sprintf(pszTxtValeur2Text,"<%u>",*((PBOOL)pvAddress));
				break;
			case DEVIO_DATA_BYTE :
				pvAddress = &(((PBYTE)(psValue->sBuffer.pvData))[usCmpData]);
				sprintf(pszTxtValeur2Text,"<%u>",*((PBYTE)pvAddress));
				break;
			case DEVIO_DATA_UCHAR :
				pvAddress = &((PUCHAR)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"%c",*((PUCHAR)pvAddress));
				break;
			case DEVIO_DATA_CHAR :
				pvAddress = &((PCHAR)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"%c",*((PCHAR)pvAddress));
				break;
			case DEVIO_DATA_USHORT : 
				pvAddress = &((PUSHORT)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%hu>",*((PUSHORT)pvAddress));
				break;
			case DEVIO_DATA_SHORT :       
				pvAddress = &((PSHORT)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%hi>",*((PSHORT)pvAddress));
				break;
			case DEVIO_DATA_UINT :
				pvAddress = &((PUINT)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%u>",*((PUINT)pvAddress));
				break;
			case DEVIO_DATA_INT :
				pvAddress = &((PINT)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%i>",*((PINT)pvAddress));
				break;
			case DEVIO_DATA_ULONG :
				pvAddress = &((PULONG)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%lu>",*((PULONG)pvAddress));
				break;
			case DEVIO_DATA_LONG :
				pvAddress = &((PLONG)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%li>",*((PLONG)pvAddress));
				break;
			case DEVIO_DATA_FLOAT :
				pvAddress = &((PFLOAT)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%g>",*((PFLOAT)pvAddress));
				break;
			case DEVIO_DATA_DOUBLE :	
				pvAddress = &((PDOUBLE)(psValue->sBuffer.pvData))[usCmpData];
				sprintf(pszTxtValeur2Text,"<%g>",*((PDOUBLE)pvAddress));
				break;
			default:
				strcpy(pszTxtValeur2Text,"<?>");
				break;
			}
	}
	
return(pszTxtValeur2Text);
}

#ifndef SAF  // quelques fonctions utilitaires sont compilée dans une librairie "réduite" pour SAF

DEVIO_API PSZ DevIOIoType2Text(enum e_DEVIO_IOType usIOType)
{
	// raz chaine ;
	pszIoType2Text[0] = 0 ;

	switch(usIOType)
	{
	case DEVIO_INPUT:
		if(!sDevIOInitialisation.bSimulation)
			strcpy(pszIoType2Text,"DEVIO_INPUT");
		else
			strcpy(pszIoType2Text,"DEVIO_OUTPUT");
		break;
	case DEVIO_OUTPUT:
		if(!sDevIOInitialisation.bSimulation)
			strcpy(pszIoType2Text,"DEVIO_OUTPUT");
		else
			strcpy(pszIoType2Text,"DEVIO_INPUT");
		break;
	case DEVIO_INPUT_OUTPUT:
		strcpy(pszIoType2Text,"DEVIO_INPUT_OUTPUT");
		break;
	default:
		sprintf(pszIoType2Text,"?IOType:%u",usIOType);
		break;
	}

return(pszIoType2Text);
}

DEVIO_API USHORT	DevIOReqSetPointers2(PCHAR pchSource, USHORT usRid, PVOID pRequest, ULONG ulRequestSize)
{
USHORT usCmp;
PCHAR pAdditionalData = pRequest;	
USHORT usErreur = DEVIO_OK;

	switch(usRid)
	{
		case DEVIO_RID_UNSOLLICITED_READ:		// commande de réception de données spontanées 
		case DEVIO_RID_READ :
		case DEVIO_RID_WRITE :
		{
			// requêtes de lectures ou écriture. Ces requêtes peuvent contenir des
			// objets de type ARRAY ou STRUCTURE pour lesquelles il faut initialiser les
			// pointeurs sur les zones de données allouées dans la requêtes elle-même qui est
			// auto-porteuse.
			PDEVIO_SRV_READWRITE psReadWrite = (PDEVIO_SRV_READWRITE)pRequest;
			pAdditionalData = (PCHAR)&psReadWrite->sObject[psReadWrite->usNumberOfData];
			// pour tout les objets de la réequête
			for(usCmp = 0 ; usCmp < psReadWrite->usNumberOfData; usCmp++)
			{
				switch(psReadWrite->sObject[usCmp].usType)
				{
					case DEVIO_DATA_ARRAY :
					case DEVIO_DATA_STRING :
					case DEVIO_DATA_STRUCTURE :
					case DEVIO_OBJECTS_ARRAY :
						{
						if ((ULONG)(pAdditionalData - (PCHAR)pRequest) + psReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax > ulRequestSize)
						{
							DevIOLogMsg("DevIOReqSetPointers2", "Request %s from <%s>: not enough bytes for additional data (%p[%lu]). At least %u more needed",
								DevIORid2Text(usRid), pchSource, pRequest, ulRequestSize, psReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax);
							pAdditionalData = 0;
						}
						// initialiser le pointeur sur les données, dans le message autoporteur
						// les donnees du tableaux ou de la strucure seront derrière..
						psReadWrite->sObject[usCmp].sValue.sBuffer.pvData = pAdditionalData;

						// cumuler la taille utilisée
						if (pAdditionalData != 0) // si pas d'erreur détectée
							pAdditionalData += psReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax;
						}
						break;

				}
			}
			break;
		}
		case DEVIO_RID_UNSOLLICITED_FILE:	// commande de réception de fichiers spontanés 
		case DEVIO_RID_FILE:			// commande de lecture fichier
		{
			// requêtes de lectures ou écriture. Ces requêtes peuvent contenir des
			// objets de type ARRAY ou STRUCTURE pour lesquelles il faut initialiser les
			// pointeurs sur les zones de données allouées dans la requêtes elle-même qui est
			// auto-porteuse.
			PDEVIO_SRV_FILE psReadWriteFile = (PDEVIO_SRV_FILE)pRequest;
			pAdditionalData = (PCHAR)&psReadWriteFile->sObject[psReadWriteFile->usNumberOfData];
			// pour tout les objets de la réequête
			for(usCmp = 0 ; usCmp < psReadWriteFile->usNumberOfData; usCmp++)
			{
				switch(psReadWriteFile->sObject[usCmp].usType)
				{
					case DEVIO_DATA_ARRAY :
					case DEVIO_DATA_STRING :
					case DEVIO_DATA_STRUCTURE :
					case DEVIO_OBJECTS_ARRAY :
						{
						if ((ULONG)(pAdditionalData - (PCHAR)pRequest) + psReadWriteFile->sObject[usCmp].sValue.sBuffer.usLengthMax > ulRequestSize)
						{
							DevIOLogMsg("DevIOReqSetPointers2", "Request %s from <%s>: not enough bytes for additional data (%p[%lu]). At least %u more needed",
								DevIORid2Text(usRid), pchSource, pRequest, ulRequestSize, psReadWriteFile->sObject[usCmp].sValue.sBuffer.usLengthMax);
							pAdditionalData = 0;
						}
						// initialiser le pointeur sur les données, dans le message autoporteur
						// les donnees du tableaux ou de la strucure seront derrière..
						psReadWriteFile->sObject[usCmp].sValue.sBuffer.pvData = pAdditionalData;

						// cumuler la taille utilisée
						if (pAdditionalData != 0) // si pas d'erreur détectée
							pAdditionalData += psReadWriteFile->sObject[usCmp].sValue.sBuffer.usLengthMax;
						}
						break;

				}
			}
			break;
		}
//		case DEVIO_RID_TASK_HISTORICAL:
		case DEVIO_RID_UNSOLLICITED_HISTORICAL:	// commande de réception de fichiers histo spontanés 
		case DEVIO_RID_HISTORICAL:			// commande de lecture histriques équipements
		{
			// requêtes de lectures ou écriture. Ces requêtes peuvent contenir des
			// objets de type ARRAY ou STRUCTURE pour lesquelles il faut initialiser les
			// pointeurs sur les zones de données allouées dans la requêtes elle-même qui est
			// auto-porteuse.
			PDEVIO_SRV_HISTORICAL psHisto = (PDEVIO_SRV_HISTORICAL)pRequest;
			pAdditionalData = (PCHAR)&psHisto->sObject[psHisto->usNumberOfData];
			// pour tout les objets de la réequête
			for(usCmp = 0 ; usCmp < psHisto->usNumberOfData; usCmp++)
			{
				switch(psHisto->sObject[usCmp].usType)
				{
					case DEVIO_DATA_ARRAY :
					case DEVIO_DATA_STRING :
					case DEVIO_DATA_STRUCTURE :
					case DEVIO_OBJECTS_ARRAY :
						{
						if ((ULONG)(pAdditionalData - (PCHAR)pRequest) + psHisto->sObject[usCmp].sValue.sBuffer.usLengthMax > ulRequestSize)
						{
							DevIOLogMsg("DevIOReqSetPointers2", "Request %s from <%s>: not enough bytes for additional data (%p[%lu]). At least %u more needed",
								DevIORid2Text(usRid), pchSource, pRequest, ulRequestSize, psHisto->sObject[usCmp].sValue.sBuffer.usLengthMax);
							pAdditionalData = 0;
						}
						// initialiser le pointeur sur les données, dans le message autoporteur
						// les donnees du tableaux ou de la strucure seront derrière..
						psHisto->sObject[usCmp].sValue.sBuffer.pvData = pAdditionalData;

						// cumuler la taille utilisée
						if (pAdditionalData != 0) // si pas d'erreur détectée
							pAdditionalData += psHisto->sObject[usCmp].sValue.sBuffer.usLengthMax;
						}
						break;

				}
			}
			break;
		}
		case DEVIO_RID_IOCTRL:	
		case DEVIO_RID_UNSOLLICITED_IOCTRL:	
		{
			// commande de réception de valeur horloge équipement
			//recaler les pointers input et output
			PDEVIO_SRV_IOCTRL psIoCtrl = (PDEVIO_SRV_IOCTRL)pRequest;
			// données d'entrée derrièrel'entête
			psIoCtrl->sIoCtrl.pvInput = psIoCtrl + 1 ;
			// données de sortie derrière les données d'entrées
			psIoCtrl->sIoCtrl.pvOutput = ((PCHAR)(psIoCtrl + 1)) +  psIoCtrl->sIoCtrl.usInputLength ;

			break;
		}
		case DEVIO_RID_UNSOLLICITED_DAYTIME:	
			// commande de réception de valeur horloge équipement
			break;

		case DEVIO_RID_HISTORICAL_RECORD:
		{
			PDEVIO_SRV_HISTORICAL_RECORD psHistoricalRecord = (PDEVIO_SRV_HISTORICAL_RECORD)pRequest;
			pAdditionalData = (PCHAR)&psHistoricalRecord[1];
				
			for(usCmp = 0 ; usCmp < psHistoricalRecord->usNumberOfRecords; usCmp++)
			{
				if((psHistoricalRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
					(psHistoricalRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRING) ||
					(psHistoricalRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRUCTURE) ||
					(psHistoricalRecord->sRecord[usCmp].usObjectType == DEVIO_OBJECTS_ARRAY) )
				{
					if ((ULONG)(pAdditionalData - (PCHAR)pRequest) + psHistoricalRecord->sRecord[usCmp].sValue.sBuffer.usLength > ulRequestSize)
					{
						DevIOLogMsg("DevIOReqSetPointers2", "Request %s from <%s>: not enough bytes for additional data (%p[%lu]). At least %u more needed",
							DevIORid2Text(usRid), pchSource, pRequest, ulRequestSize, psHistoricalRecord->sRecord[usCmp].sValue.sBuffer.usLength);
						pAdditionalData = 0;
					}
					// pointer sur les données en fin de message
					psHistoricalRecord->sRecord[usCmp].sValue.sBuffer.pvData = pAdditionalData;
					if (pAdditionalData != 0) // si pas d'erreur détectée
						pAdditionalData += psHistoricalRecord->sRecord[usCmp].sValue.sBuffer.usLength ;
				}
			}
			break;
		}
		case DEVIO_RID_EVENT:
		{
			PDEVIO_SRV_EVENT psReqEvent = (PDEVIO_SRV_EVENT)pRequest;
			pAdditionalData = (PCHAR)&psReqEvent->sData[psReqEvent->usNbData];
			// pour tout les objets de la réequête
			for(usCmp = 0 ; usCmp < psReqEvent->usNbData; usCmp++)
			{
				switch(psReqEvent->sData[usCmp].usType)
				{
					case DEVIO_DATA_ARRAY :
					case DEVIO_DATA_STRING :
					case DEVIO_DATA_STRUCTURE :
					case DEVIO_OBJECTS_ARRAY :
					{
						if ((ULONG)(pAdditionalData - (PCHAR)pRequest) + psReqEvent->sData[usCmp].sValue.sBuffer.usLengthMax > ulRequestSize)
						{
							DevIOLogMsg("DevIOReqSetPointers2", "Request %s from <%s>: not enough bytes for additional data (%p[%lu]). At least %u more needed",
								DevIORid2Text(usRid), pchSource, pRequest, ulRequestSize, psReqEvent->sData[usCmp].sValue.sBuffer.usLengthMax);
							pAdditionalData = 0;
						}
						// initialiser le pointeur sur les données, dans le message autoporteur
						// les donnees du tableaux ou de la strucure seront derrière..
						psReqEvent->sData[usCmp].sValue.sBuffer.pvData = pAdditionalData;

						// cumuler la taille utilisée
						if (pAdditionalData != 0) // si pas d'erreur détectée
							pAdditionalData += psReqEvent->sData[usCmp].sValue.sBuffer.usLengthMax;
					}
					break;

				}
			}
			break;
		}
		default:
			break;
	}

	if (pAdditionalData == 0)
		usErreur = DEVIO_SYSTEM_ERROR;
	return usErreur;
}

DEVIO_API USHORT	DevIOReqSetPointers(USHORT usRid, PVOID pRequest)
{
	return DevIOReqSetPointers2(DEVIO_NO_NAME, usRid, pRequest, DEVIO_UNSIGNIFIANT);
}

DEVIO_API USHORT DevIOGetDescription(PSZ pszName,
							_DEVIO_OBJECT_HANDLE hDevIOHandle, PSZ pszDescription)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_ID sDevIOId	;
FILE *hFile;
CHAR pszRepFile[MAX_PATH];
_DEVIO_RECORD_DICTIONNARY sDevIODicoRecord ; // enregistrement du DICO


	// par défaut pas de description
	strcpy(pszDescription,"");

	if((hDevIOHandle == DEVIO_NO_HANDLE )&& (pszName) )	
	{
		// recherche par Nom du Handle
		usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		hDevIOHandle = sDevIOId.hObjectHandle ;
	}

	if(!usErreur && 
		(hDevIOHandle != DEVIO_NO_HANDLE))
		//&&(hDevIOHandle < sDevIODico.ulNumberOfObjects)) pas pour l'instant pour les interfaces équipements !!
	{
		// rechercher la description dans le fichier
		// ouverture du fichier pseudo code
		sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszDataBase,
										DEVIO_DB_FILE_DESCRIPTION);

		hFile = fopen(pszRepFile,"r+b");

		if(hFile)
		{
			// chaque description est sur DEVIO_LEN_OBJECT_DESCRIPTION caractères
			// dans le fichier, et le handle est l'indice de l'entité,
			// à l'identique du DICO
			// on pointe sur la description pour ce handle
			fseek(hFile,DEVIO_LEN_OBJECT_DESCRIPTION * hDevIOHandle,SEEK_SET);
			// lire		
			fread(pszDescription,1,DEVIO_LEN_OBJECT_DESCRIPTION,hFile);
			fclose(hFile);
		}

		if(strcmp(pszDescription,"")==0)
		{
			// pas de description mais l'info existe : prendre le nom dans le fichier DICO
			sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszDataBase,
											DEVIO_DB_FILE_DICTIONNARY);

			hFile = fopen(pszRepFile,"r+");

			if(hFile)
			{
				fseek(hFile,sizeof(sDevIODicoRecord) * hDevIOHandle,SEEK_SET);
				// lire		
				fread(&sDevIODicoRecord,1,sizeof(sDevIODicoRecord) ,hFile);

				// copier le nom dans la description
				strcpy(pszDescription,sDevIODicoRecord.aucName);

				fclose(hFile);
			}
			else
			{
				strcpy(pszDescription,"Database not found !!");
			}
		}
	}
	else
	{
		strcpy(pszDescription,"Invalid handle !!");
		usErreur = DEVIO_BAD_PARAMETERS;
	}

return(usErreur);
}


DEVIO_API USHORT DevIOSetDescription(PSZ pszName,
							_DEVIO_OBJECT_HANDLE hDevIOHandle, PSZ pszDescription)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_ID sDevIOId	;
FILE *hFile;
CHAR pszRepFile[MAX_PATH];
CHAR	achDescription[DEVIO_LEN_OBJECT_DESCRIPTION + 1];

	if((hDevIOHandle == DEVIO_NO_HANDLE )&& (pszName) )	
	{
		// recherche par Nom du Handle
		usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
	}

	if(!usErreur && 
		(hDevIOHandle != DEVIO_NO_HANDLE))
		//&&(hDevIOHandle < sDevIODico.ulNumberOfObjects)) pas pour l'instant pour les interfaces équipements !!
	{
		// rechercher la description dans le fichier
		// ouverture du fichier pseudo code
		sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszDataBase,
										DEVIO_DB_FILE_DESCRIPTION);

		hFile = fopen(pszRepFile,"r+b");

		if(hFile)
		{
			memset( &achDescription, 0, DEVIO_LEN_OBJECT_DESCRIPTION + 1 );
			strcpy( achDescription, pszDescription );

			// chaque description est sur DEVIO_LEN_OBJECT_DESCRIPTION caractères
			// dans le fichier, et le handle est l'indice de l'entité,
			// à l'identique du DICO
			// on pointe sur la description pour ce handle
			fseek(hFile,DEVIO_LEN_OBJECT_DESCRIPTION * hDevIOHandle,SEEK_SET);
			// lire		
			fwrite(achDescription,1,DEVIO_LEN_OBJECT_DESCRIPTION,hFile);
			fclose(hFile);
		}
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
	}

return(usErreur);
}


DEVIO_API VOID DevIOSetDataBasePath(PSZ pszDataBase)
{

	// mémoriser le chemin de la base pour notamment la fonction getdescription..
	strcpy(sDevIOInitialisation.pszDataBase,pszDataBase);
}


DEVIO_API PSZ DevIOSetGetBinPath(PSZ pszArchivePath)
{
	if(pszArchivePath && (strlen(pszArchivePath) < MAX_PATH ))
	{
		strcpy(sDevIOInitialisation.pszRepBin,pszArchivePath);
	}

return(sDevIOInitialisation.pszRepBin);
}

/********************* DevIOGetMemoryObjectInDataBase() **********************************/ 
USHORT	DevIOGetMemoryObjectInDataBase (PVOID	pStartAddress, USHORT usObjectType,	DEVIO_OBJECT_NUMBER usObjectNum,  PVOID *ppAddressObject)
{
	USHORT  usErreur = DEVIO_OK;

	/* Suivant le type de l'objet */
	switch(usObjectType)
	{
		case DEVIO_CHANNEL_INTERFACE:
			*ppAddressObject = (_PDEVIO_CHANNEL_INTERFACE)pStartAddress + usObjectNum;
			break;
		case DEVIO_CHANNEL_PARAMETERS:
			*ppAddressObject = (_PDEVIO_CHANNEL_PARAMETERS)pStartAddress + usObjectNum;
			break;
		case DEVIO_BOARD:			
			*ppAddressObject = (_PDEVIO_BOARD)pStartAddress + usObjectNum;
			break;
		case DEVIO_CHANNEL:			
			*ppAddressObject = (_PDEVIO_CHANNEL)pStartAddress + usObjectNum;
			break;
		case DEVIO_EQUIPMENT_INTERFACE:	
			*ppAddressObject = (_PDEVIO_EQUIPMENT_INTERFACE)pStartAddress + usObjectNum;
			break;
		case DEVIO_EQUIPMENT:		
			*ppAddressObject = (_PDEVIO_EQUIPMENT)pStartAddress + usObjectNum;
			break;
		case DEVIO_BLOC:			
			*ppAddressObject = (_PDEVIO_BLOC)pStartAddress + usObjectNum;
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
			*ppAddressObject = (_PDEVIO_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_DAY_TIME:
			*ppAddressObject = (_PDEVIO_DAY_TIME_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_HISTORICAL:
			*ppAddressObject = (_PDEVIO_HISTORICAL_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_FILE:	
			*ppAddressObject = (_PDEVIO_FILE_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_PHYSICAL:
			*ppAddressObject = (_PDEVIO_PHYSICAL_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_LOGICAL:
			*ppAddressObject = (_PDEVIO_LOGICAL_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_ALARM:
			*ppAddressObject = (_PDEVIO_ALARM_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_COUNTER:	
			*ppAddressObject = (_PDEVIO_COUNTERS_DATA)pStartAddress + usObjectNum;
			break;
		case DEVIO_DATA_CHRONOMETER:
			*ppAddressObject = (_PDEVIO_CHRONOMETERS_DATA)pStartAddress + usObjectNum;
			break;
		default:
			usErreur = DEVIO_BAD_PARAMETERS;
			break;
	}

	return(usErreur);
}

/********************* DevIOSetExtension() **********************************/ 
BOOL bSectionCritiqueGenericExtension = FALSE;
CRITICAL_SECTION	sSectionErrorGenericExtension;

DEVIO_API USHORT DevIOSetExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID pDataExtension)

{
	USHORT					usErreur = DEVIO_OK;
	USHORT					usObjectType;
	DEVIO_OBJECT_NUMBER		usObjectNumber;
	BOOL					bTrouve;
	PVOID					pvStart, pvObject;
	_PDEVIO_OBJECT_HEADER	psHeader;
	_PDEVIO_EXTENSION		psExtension, psLastExtension;
	_DEVIO_ID				sDevIOId;
	
	/* Recherche de l'identité de l'objet */
	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvStart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		/* Récupération de l'objet dans la base de donnée en mémoire */
		usErreur = DevIOGetMemoryObjectInDataBase(pvStart, usObjectType, usObjectNumber, &pvObject);

		if(!usErreur)
		{
			if (!bSectionCritiqueGenericExtension)
			{
				InitializeCriticalSection(&sSectionErrorGenericExtension);
				bSectionCritiqueGenericExtension = TRUE;
			}
			EnterCriticalSection(&sSectionErrorGenericExtension);

			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			/* On regarde si l'extension n'est pas déjà définie */
			bTrouve = FALSE;
			//while (psExtension && !bTrouve)
			//{
			//	if(  (psExtension->hDevIOClient == hDevIOClient) 
			//	   &&(psExtension->ulReference == ulRefExtension) )
			//	{
			//		/* Référence identique pour le même client */
			//		bTrouve = TRUE;
			//	}
			//	else
			//	{
			//		/* On passe au suivant */
			//		psExtension = (_PDEVIO_EXTENSION)(psExtension->pNext);
			//	}
			//}

			/* Si l'extension n'est pas déjà créée */
			if(!bTrouve)
			{
				/* Il faut la créer */
				psExtension = MemAlloc(sizeof(_DEVIO_EXTENSION));
			}

			if(psExtension)
			{
				/* On renseigne les champs */
				psExtension->hDevIOClient	= hDevIOClient;
				psExtension->ulReference	= ulRefExtension;
				psExtension->pData			= pDataExtension;
				psExtension->pNext			= NULL;

				/* On l'insère en fin de liste */
				if (psHeader->pExtension)
				{
					/* La liste n'est pas vide, il faut chercher le dernier élément */
					psLastExtension = psHeader->pExtension;
					while (psLastExtension->pNext)
					{
						psLastExtension = psLastExtension->pNext;
					}
					psLastExtension->pNext = psExtension;
				}
				else
				{
					/* La liste est vide */
					psHeader->pExtension = psExtension;
				}
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}

			LeaveCriticalSection(&sSectionErrorGenericExtension);
		}
	}

	return (usErreur);
}

/********************* DevIOGetExtension() **********************************/ 
DEVIO_API USHORT DevIOGetExtension( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID *ppDataExtension )
{
USHORT					usErreur = DEVIO_OK;
USHORT					usObjectType;
DEVIO_OBJECT_NUMBER		usObjectNumber;
BOOL					bTrouve;
PVOID					pvStart, pvObject;
_PDEVIO_OBJECT_HEADER	psHeader;
_PDEVIO_EXTENSION		psExtension;
_DEVIO_ID				sDevIOId;

	*ppDataExtension = NULL;

	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvStart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		usErreur = DevIOGetMemoryObjectInDataBase(pvStart, usObjectType, usObjectNumber, &pvObject);

		if(!usErreur)
		{
			if (!bSectionCritiqueGenericExtension)
			{
				InitializeCriticalSection(&sSectionErrorGenericExtension);
				bSectionCritiqueGenericExtension = TRUE;
			}
			EnterCriticalSection(&sSectionErrorGenericExtension);

			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			bTrouve = FALSE;
			while ( psExtension && !bTrouve )
			{
				if ( ( psExtension->hDevIOClient == hDevIOClient || hDevIOClient == DEVIO_UNSIGNIFIANT_S ) &&
						psExtension->ulReference == ulRefExtension )
				{
					bTrouve = TRUE;
					*ppDataExtension = psExtension->pData;
				}
				else
				{
					psExtension = psExtension->pNext ;
				}
			}

			if ( !bTrouve )
			{
				usErreur = DEVIO_NOT_FOUND;
			}

			LeaveCriticalSection(&sSectionErrorGenericExtension);
		}
	}

	return usErreur;
}

DEVIO_API USHORT DevIOResetExtension( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID pDataExtension )
{
USHORT					usErreur = DEVIO_OK;
USHORT					usObjectType;
DEVIO_OBJECT_NUMBER		usObjectNumber;
BOOL					bTrouve;
PVOID					pvStart, pvObject;
_PDEVIO_OBJECT_HEADER	psHeader;
_PDEVIO_EXTENSION		psExtension,psPrevious;
_DEVIO_ID				sDevIOId;
	
	psPrevious = NULL;

	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvStart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		usErreur = DevIOGetMemoryObjectInDataBase( pvStart, usObjectType, usObjectNumber, &pvObject );

		if(!usErreur)
		{
			if (!bSectionCritiqueGenericExtension)
			{
				InitializeCriticalSection(&sSectionErrorGenericExtension);
				bSectionCritiqueGenericExtension = TRUE;
			}
			EnterCriticalSection(&sSectionErrorGenericExtension);

			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			/* On recherche l'extension */
			bTrouve = FALSE;
			while ( psExtension && !bTrouve )
			{
				if( ( psExtension->hDevIOClient == hDevIOClient || hDevIOClient == DEVIO_UNSIGNIFIANT_S ) &&
						psExtension->ulReference == ulRefExtension && psExtension->pData == pDataExtension )
				{
					bTrouve = TRUE;
					if ( psPrevious )
						psPrevious->pNext = psExtension->pNext;
					else
						psHeader->pExtension = psExtension->pNext;

					MemFree(psExtension);
				}
				else
				{
					psPrevious = psExtension;
					psExtension = psExtension->pNext ;
				}
			}

			if(!bTrouve)
			{
				usErreur = DEVIO_NOT_FOUND;
			}

			LeaveCriticalSection(&sSectionErrorGenericExtension);
		}
	}

	return (usErreur);
}


DEVIO_API USHORT DevIOGetFirstExtension( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
							              ULONG ulRefExtension, PVOID *ppDataExtension )
{
USHORT					usErreur = DEVIO_OK;
USHORT					usObjectType;
DEVIO_OBJECT_NUMBER		usObjectNumber;
BOOL					bTrouve;
PVOID					pvStart, pvObject;
_PDEVIO_OBJECT_HEADER	psHeader;
_PDEVIO_EXTENSION		psExtension;
_DEVIO_ID				sDevIOId;


	*ppDataExtension = NULL;

	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvStart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		usErreur = DevIOGetMemoryObjectInDataBase(pvStart, usObjectType, usObjectNumber, &pvObject);

		if(!usErreur)
		{
			if (!bSectionCritiqueGenericExtension)
			{
				InitializeCriticalSection(&sSectionErrorGenericExtension);
				bSectionCritiqueGenericExtension = TRUE;
			}
			EnterCriticalSection(&sSectionErrorGenericExtension);

			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			bTrouve = FALSE;
			while ( psExtension && !bTrouve )
			{
				if ( ( psExtension->hDevIOClient == hDevIOClient || hDevIOClient == DEVIO_UNSIGNIFIANT_S ) &&
						psExtension->ulReference == ulRefExtension )
				{
					psExtension->usFlags |= DEVIO_EXTENSION_FLAG_LAST_GET;
					bTrouve = TRUE;
					*ppDataExtension = psExtension->pData;
				}
				else
				{
					psExtension = psExtension->pNext ;
				}
			}

			if(!bTrouve)
			{
				usErreur = DEVIO_NOT_FOUND;
			}

			LeaveCriticalSection(&sSectionErrorGenericExtension);
		}
	}

	return usErreur;
}

DEVIO_API USHORT DevIOGetNextExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
							              ULONG ulRefExtension, PVOID *ppDataExtension)
{
USHORT					usErreur = DEVIO_OK;
USHORT					usObjectType;
DEVIO_OBJECT_NUMBER		usObjectNumber;
BOOL					bTrouve, bLastGetSeen;
PVOID					pvStart, pvObject;
_PDEVIO_OBJECT_HEADER	psHeader;
_PDEVIO_EXTENSION		psExtension;
_DEVIO_ID				sDevIOId;

	*ppDataExtension = NULL;

	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvStart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		usErreur = DevIOGetMemoryObjectInDataBase(pvStart, usObjectType, usObjectNumber, &pvObject);

		if(!usErreur)
		{
			if (!bSectionCritiqueGenericExtension)
			{
				InitializeCriticalSection(&sSectionErrorGenericExtension);
				bSectionCritiqueGenericExtension = TRUE;
			}
			EnterCriticalSection(&sSectionErrorGenericExtension);

			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			bTrouve = FALSE;
			bLastGetSeen = FALSE;
			while ( psExtension && !bTrouve )
			{
				if ( ( psExtension->hDevIOClient == hDevIOClient || hDevIOClient == DEVIO_UNSIGNIFIANT_S ) &&
						psExtension->ulReference == ulRefExtension )
				{
					if ( psExtension->usFlags & DEVIO_EXTENSION_FLAG_LAST_GET )
					{
						psExtension->usFlags &= ~DEVIO_EXTENSION_FLAG_LAST_GET;
						psExtension = psExtension->pNext;
						bLastGetSeen = TRUE;
					}
					else if ( bLastGetSeen )
					{
						psExtension->usFlags |= DEVIO_EXTENSION_FLAG_LAST_GET;
						bTrouve = TRUE;
						*ppDataExtension = psExtension->pData;
					}
					else
					{
						psExtension = psExtension->pNext;
					}
				}
				else
				{
					psExtension = psExtension->pNext;
				}
			}

			if(!bTrouve)
			{
				usErreur = DEVIO_NOT_FOUND;
			}

			LeaveCriticalSection(&sSectionErrorGenericExtension);
		}
	}

	return usErreur;
}


/********************* DevIOAddress2Identity() **********************************/ 
DEVIO_API USHORT DevIOAddress2Identity(UCHAR aucEquipmentInterfaceName[],
									   _DEVIO_ADDRESS sDevIOAddress,
									   PSZ pszName,_PDEVIO_OBJECT_HANDLE	phDevIOHandle,
									   _PDEVIO_ID psDevIOId)
{
	USHORT				usErreur = DEVIO_NOT_FOUND;
	DEVIO_OBJECT_NUMBER usInd, usNumEI, usNumEq;
	USHORT				usTypeData;
	USHORT				usTypeIOStart, usTypeIOEnd, usTypeIOBloc;
	_PDEVIO_BLOC		psBloc;
	BOOL				bTrouve;

	// Si le nom de l'interface équipement et l'adresse de l'équipement sont renseignés (c'est un minimum)
	if(strlen(aucEquipmentInterfaceName) && strlen(sDevIOAddress.aucEquipmentAddress))
	{
		// Recherche de l'interface équipement à partir de son nom
		bTrouve = FALSE;
		for(usInd=0; usInd<sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber && !bTrouve; usInd++)
		{
			// Le nom de l'interface équipement doit être celui recherché (On ne distingue pas les majuscules et minuscules)
			if(!_stricmp(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usInd].sHeader.aucName,
					    aucEquipmentInterfaceName))
			{
				// On l'a trouvé !!!
				usNumEI = usInd;
				bTrouve = TRUE;
			}
		}

		// Il faut au moins avoir trouvé l'interface équipement
		if(bTrouve)
		{
			// Recherche de l'équipement à partir de son adresse
			bTrouve = FALSE;
			for(usInd=0; usInd<sDevIODb[DEVIO_EQUIPMENT].ulNumber && !bTrouve; usInd++)
			{
				// L'équipement doit avoir l'adresse recherchée et être rattachée à l'interface equipement
				if(  (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usInd].ulEquipmentInterfaceNumber == usNumEI)
				   &&(!strcmp(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usInd].aucAddress,sDevIOAddress.aucEquipmentAddress)) )
				{
					// On l'a trouvé !!!
					usNumEq = usInd;
					bTrouve = TRUE;
				}
			}

			// Si on a trouvé l'équipement
			if(bTrouve)
			{
				// Si une adresse bloc est précisée
				if(strlen(sDevIOAddress.aucBlocAddress))
				{
					// Recherche de l'équipement à partir de son adresse
					bTrouve = FALSE;
					for( usInd=0; usInd < sDevIODb[DEVIO_BLOC].ulNumber && !bTrouve; usInd++ )
					{
						// Le bloc doit avoir l'adresse recherchée et être rattachée à l'équipement
						if(( sDevIODb[DEVIO_BLOC].sMem.psBloc[usInd].sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT )
						&& ( sDevIODb[DEVIO_BLOC].sMem.psBloc[usInd].sHeaderIO.ulEquipmentNumber == usNumEq )
						&& ( !strcmp( sDevIODb[DEVIO_BLOC].sMem.psBloc[usInd].sHeaderIO.aucAddress, sDevIOAddress.aucBlocAddress )))
						{
							// On l'a trouvé !!!
							bTrouve   = TRUE;
							psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usInd];
						}
					}

					// Si le bloc demandé est trouvé
					if(bTrouve)
					{
						// Si une adresse IO est spécifiée
						if(strlen(sDevIOAddress.aucIOAddress))
						{
							// Une adresse bloc et une adresse IO sont spécifiées
							// Le handle demandé est celui du IO dans un bloc

							// Si un type est précisé pour la variable IO (le type doit être "valide")
							if (psDevIOId && psDevIOId->usObjectType>=DEVIO_DATA_BOOL && psDevIOId->usObjectType>=DEVIO_DATA_STRING)
							{
								/* La variable IO dans le bloc doit être du type demandée */
								usTypeIOBloc = psDevIOId->usObjectType;
							}
							else
							{
								/* Le type de la variable IO dans le bloc n'est pas spécifiée */
								usTypeIOBloc = DEVIO_MAX_OBJECTS;
							}

							// On regarde toutes les variables du bloc
							for(usInd=0; usInd<psBloc->usNumberOfObjects && !bTrouve; usInd++)
							{
								// La variable du bloc doit avoir l'adresse IO recherchée
								// et être du type demandé
								if(   !strcmp((psBloc->psIdElt[usInd].sMem.psData)->sHeaderIO.aucAddress,sDevIOAddress.aucIOAddress)
								   && ((usTypeIOBloc == DEVIO_MAX_OBJECTS) ||(usTypeIOBloc == psBloc->psIdElt[usInd].usObjectType)) )
								{
									// On l'a trouvé !!!
									bTrouve = TRUE;

									// On retourne le nom, le handle et le DevIOId
									if(pszName)
										strcpy(pszName, (psBloc->psIdElt[usInd].sMem.psData)->sHeader.aucName);
									if(phDevIOHandle)
										*phDevIOHandle = (psBloc->psIdElt[usInd].sMem.psData)->sHeader.hHandle;
									if(psDevIODico && psDevIOId)
									{
										// ED le 15/3/2006
										DevIOGetDicoIdentity(*phDevIOHandle,psDevIOId);
										//*psDevIOId = psDevIODico[*phDevIOHandle] ;
									}

									usErreur = DEVIO_OK;
								}
							}
						}
						else
						{
							// Une adresse bloc est spécifiée, mais pas d'adresse IO
							// Le handle demandé est donc celui du bloc

							// On retourne le nom, le handle et le DevIOId
							if(pszName)
								strcpy(pszName, psBloc->sHeader.aucName);
							if(phDevIOHandle)
								*phDevIOHandle = psBloc->sHeader.hHandle;
							if(psDevIODico && psDevIOId)
							{
								// ED le 15/3/2006
								DevIOGetDicoIdentity(*phDevIOHandle,psDevIOId);

								//*psDevIOId = psDevIODico[*phDevIOHandle] ;
							}

							usErreur = DEVIO_OK;
						}
					}
				}
				else if(strlen(sDevIOAddress.aucIOAddress))
				{
					// Pas d'adresse bloc, mais une adresse IO
					// Le handle demandé est d'un IO "simple"

					// Si un type est précisé pour la variable IO (le type doit être "valide")
					if (psDevIOId && psDevIOId->usObjectType>=DEVIO_DATA_BOOL && psDevIOId->usObjectType>=DEVIO_DATA_STRING)
					{
						/* On recherche que dans le type demandé */
						usTypeIOStart = usTypeIOEnd = psDevIOId->usObjectType;
					}
					else
					{
						/* On recherche parmi tous les types possibles */
						usTypeIOStart = DEVIO_DATA_BOOL;
						usTypeIOEnd   = DEVIO_DATA_STRING;
					}

					// Recherche de la variable IO
					bTrouve=FALSE;
					for(usTypeData=usTypeIOStart; usTypeData<=usTypeIOEnd && !bTrouve;usTypeData++)
					{
						// Pour toutes les variables du type
						for(usInd=0; usInd<sDevIODb[usTypeData].ulNumber && !bTrouve; usInd++)
						{
							// La variable doit avoir l'adresse recherchée et être rattachée à l'équipement
							if(  (sDevIODb[usTypeData].sMem.psData[usInd].sHeaderIO.ulEquipmentNumber == usNumEq)
							   &&(!strcmp(sDevIODb[usTypeData].sMem.psData[usInd].sHeaderIO.aucAddress,sDevIOAddress.aucIOAddress)) )
							{
								// On l'a trouvé !!!
								bTrouve = TRUE;

								// On retourne le nom, le handle et le DevIOId
								if(pszName)
									strcpy(pszName, sDevIODb[usTypeData].sMem.psData[usInd].sHeader.aucName);
								if(phDevIOHandle)
									*phDevIOHandle = sDevIODb[usTypeData].sMem.psData[usInd].sHeader.hHandle;
								if(psDevIODico && psDevIOId)
								{
									// ED le 15/3/2006
									DevIOGetDicoIdentity(*phDevIOHandle,psDevIOId);

									//*psDevIOId = psDevIODico[*phDevIOHandle] ;
								}

								usErreur = DEVIO_OK;
							}
						}
					}
				}
				else
				{
					// Ni adress bloc, ni adresse IO de spécifiée
					// Le handle demandé est donc celui de l'équipement.

					// On retourne le nom, le handle et le DevIOId
					if(pszName)
						strcpy(pszName, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEq].sHeader.aucName);
					if(phDevIOHandle)
						*phDevIOHandle = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEq].sHeader.hHandle;
					if(psDevIODico && psDevIOId)
					{
						// ED le 15/3/2006
						DevIOGetDicoIdentity(*phDevIOHandle,psDevIOId);

						// *psDevIOId = psDevIODico[*phDevIOHandle] ;
					}

					usErreur = DEVIO_OK;
				}
			}
		}
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
	}

	return (usErreur);
}







DEVIO_API PSZ DevIOSetGetServerName(PSZ pszServerName)
{
	if(pszServerName != NULL)
	{
		// on force le nom
		strcpy(pszDevIONameServeur,pszServerName);
	}

return(pszDevIONameServeur);
}


// port d'écoute des commandes en lignes sur sockets TCP/IP
DEVIO_API USHORT  DevIOSetGetIpPortCmdInLine(PUSHORT pusPort)
{
	if(pusPort != NULL)
	{
		sDevIOInitialisation.iNumeroPortCmdInLineTCPIP = (INT)*pusPort ;
	}

return((USHORT)sDevIOInitialisation.iNumeroPortCmdInLineTCPIP);
}

BOOL DevIOIsConvertedData(_PDEVIO_PASSPORT psPassport)
{
BOOL bConvert = FALSE ;

	switch(psPassport->sId.usObjectType)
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

		if((psPassport->sMem.psData->pcEquationBinElec2Phys) ||
			(psPassport->sMem.psData->pcEquationBinPhys2Elec)	)
		{
			// la donnée est soumise à une conversion...
			bConvert = TRUE ;
		}
		break;
	case DEVIO_DATA_ARRAY:		// array of I/O with same type
	case DEVIO_DATA_STRING:		// String 
		// pas de conversion..dans une première étape
		bConvert = FALSE ;
		break;
	case DEVIO_DATA_STRUCTURE:	// structures
		// pas de conversion..
		bConvert = FALSE ;
		break;
	default:
			bConvert = FALSE ;
		break;
	}

return(bConvert);
}

USHORT DevIODataTypeConvertFromLogical(_PDEVIO_ID psDevIOId, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	switch (psDevIOId->usObjectType)
	{
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT :
		case DEVIO_DATA_SHORT :
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
			return DEVIO_OK;
		case DEVIO_DATA_FLOAT :
		{
			float f = (float)psValue->b;
			psValue->f = f;
			return DEVIO_OK;
		}
		case DEVIO_DATA_DOUBLE :
		{
			double d = psValue->b;
			psValue->d = d;
			return DEVIO_OK;
		}

		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
			;
	}

	return usErreur;
}

USHORT DevIODataTypeConvertStringToInteger(LONG* lResult, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
	PCHAR buf = 0;
	BOOL alloc_ed = FALSE;
	if (psValue->sBuffer.usObjectType == DEVIO_DATA_USHORT)
	{
		buf = MemAlloc(psValue->sBuffer.usLengthMax);
		alloc_ed = TRUE;
		wcstombs(buf, psValue->sBuffer.pvData, psValue->sBuffer.usLength / 2);
	}
	else if (psValue->sBuffer.usObjectType == DEVIO_DATA_BYTE ||
			psValue->sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
			psValue->sBuffer.usObjectType == DEVIO_DATA_CHAR)
	{
		buf = psValue->sBuffer.pvData;
	}

	if (buf != 0)
	{
		char *p = 0;
		long l = strtol(buf, &p, 0);
		if (((l != LONG_MAX && l != LONG_MIN) || errno != ERANGE) && *p == 0)
		{
			*lResult = l;
			usErreur = DEVIO_OK;
		}
	}

	if (alloc_ed)
	{
		MemFree( buf );
	}

	return usErreur;
}

USHORT DevIODataTypeConvertStringToReal(double* dResult, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
	PCHAR buf = 0;
	BOOL alloc_ed = FALSE;
	if (psValue->sBuffer.usObjectType == DEVIO_DATA_USHORT)
	{
		buf = MemAlloc(psValue->sBuffer.usLengthMax);
		alloc_ed = TRUE;
		wcstombs(buf, psValue->sBuffer.pvData, psValue->sBuffer.usLength / 2);
	}
	else if (psValue->sBuffer.usObjectType == DEVIO_DATA_BYTE ||
			psValue->sBuffer.usObjectType == DEVIO_DATA_UCHAR ||
			psValue->sBuffer.usObjectType == DEVIO_DATA_CHAR)
	{
		buf = psValue->sBuffer.pvData;
	}

	if (buf != 0)
	{
		char *p = 0;
		double d = strtod(buf, &p);
		if (((d != HUGE_VAL && d != -HUGE_VAL) || errno != ERANGE) && *p == 0)
		{
			*dResult = d;
			usErreur = DEVIO_OK;
		}
	}

	if (alloc_ed)
	{
		MemFree( buf );
	}

	return usErreur;
}

USHORT DevIODataTypeConvertUnsignedIntegerToString(PCHAR pchData, PUSHORT pusLength, USHORT usObjectType, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
CHAR buffer[50];

	if (	usObjectType != DEVIO_DATA_BYTE &&
			usObjectType != DEVIO_DATA_CHAR &&
			usObjectType != DEVIO_DATA_UCHAR &&
			usObjectType != DEVIO_DATA_USHORT)
	{
		usErreur = DEVIO_NOT_SUPPORTED;
	}
	else
	{
		size_t lg = sprintf(buffer, "%50ud", psValue->ul);
		if (usObjectType == DEVIO_DATA_USHORT)
		{
			size_t nb = mbstowcs((wchar_t*)pchData, buffer, *pusLength);
			if (nb == (size_t)-1)
				return DEVIO_TOO_SMALL;

			*pusLength = (USHORT)(nb * 2);
		}
		else
		{
			memcpy( pchData, buffer, lg );
			*pusLength = (USHORT)(lg);
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvertIntegerToString(PCHAR pchData, PUSHORT pusLength, USHORT usObjectType, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
CHAR buffer[50];

	if (	usObjectType != DEVIO_DATA_BYTE &&
			usObjectType != DEVIO_DATA_CHAR &&
			usObjectType != DEVIO_DATA_UCHAR &&
			usObjectType != DEVIO_DATA_USHORT)
	{
		usErreur = DEVIO_NOT_SUPPORTED;
	}
	else
	{
		size_t lg = sprintf(buffer, "%50ld", psValue->l);
		if (usObjectType == DEVIO_DATA_USHORT)
		{
			size_t nb = mbstowcs((wchar_t*)pchData, buffer, *pusLength);
			if (nb == (size_t)-1)
				return DEVIO_TOO_SMALL;

			*pusLength = (USHORT)(nb * 2);
		}
		else
		{
			memcpy( pchData, buffer, lg );
			*pusLength = (USHORT)(lg);
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvertRealToString(PCHAR pchData, PUSHORT pusLength, USHORT usObjectType, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
CHAR buffer[50];

	if (	usObjectType != DEVIO_DATA_BYTE &&
			usObjectType != DEVIO_DATA_CHAR &&
			usObjectType != DEVIO_DATA_UCHAR &&
			usObjectType != DEVIO_DATA_USHORT)
	{
		usErreur = DEVIO_NOT_SUPPORTED;
	}
	else
	{
		size_t lg = sprintf(buffer, "%50g", psValue->d);
		if (usObjectType == DEVIO_DATA_USHORT)
		{
			size_t nb = mbstowcs((wchar_t*)pchData, buffer, *pusLength);
			if (nb == (size_t)-1)
				return DEVIO_TOO_SMALL;

			*pusLength = (USHORT)(nb * 2);
		}
		else
		{
			memcpy( pchData, buffer, lg );
			*pusLength = (USHORT)(lg);
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvertArrayToString(PCHAR pchData, PUSHORT pusLength, USHORT usObjectType, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	if (psValue->sBuffer.usObjectType == usObjectType)
	{
		memcpy(pchData, psValue->sBuffer.pvData, min(*pusLength, psValue->sBuffer.usLength));
		*pusLength = psValue->sBuffer.usLength;
		return DEVIO_OK;
	}

	if (psValue->sBuffer.usObjectType == DEVIO_DATA_DOUBLE)
	{
		double* p = (double*)psValue->sBuffer.pvData;
		USHORT nb = psValue->sBuffer.usLength / DevIoGetSizeType(DEVIO_DATA_DOUBLE);
		int i;

		switch (usObjectType)
		{
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_ULONG:
			for (i = 0; i < nb; ++i)
			{
				double d = p[i];
				((PUINT)pchData)[i] = (UINT)d;
			}
			*pusLength = nb * DevIoGetSizeType(DEVIO_DATA_UINT);
			break;
		case DEVIO_DATA_FLOAT:
			for (i = 0; i < nb; ++i)
			{
				double d = p[i];
				((float*)pchData)[i] = (float)d;
			}
			*pusLength = nb * DevIoGetSizeType(DEVIO_DATA_FLOAT);
			break;
		default:
			return DEVIO_NOT_SUPPORTED;
		}

		usErreur = DEVIO_OK;
	}
	else if (psValue->sBuffer.usObjectType == DEVIO_DATA_UINT || psValue->sBuffer.usObjectType == DEVIO_DATA_ULONG)
	{
		PUINT p = (PUINT)psValue->sBuffer.pvData;
		USHORT nb = psValue->sBuffer.usLength / DevIoGetSizeType(DEVIO_DATA_UINT);
		int i;

#define CONVERT_ELEMENTS_TO(type)	for (i = 0; i < nb; ++i) { UINT ui = p[i]; ((type*)pchData)[i] = (type)ui; } *pusLength = nb * DevIoGetSizeType(DEVIO_DATA_ ## type);

		switch (usObjectType)
		{
		case DEVIO_DATA_BOOL: CONVERT_ELEMENTS_TO(BOOL); break;
		case DEVIO_DATA_BYTE: CONVERT_ELEMENTS_TO(BYTE); break;
		case DEVIO_DATA_UCHAR: CONVERT_ELEMENTS_TO(UCHAR); break;
		case DEVIO_DATA_CHAR: CONVERT_ELEMENTS_TO(CHAR); break;
		case DEVIO_DATA_USHORT: CONVERT_ELEMENTS_TO(USHORT); break;
		case DEVIO_DATA_SHORT: CONVERT_ELEMENTS_TO(SHORT); break;
		case DEVIO_DATA_UINT: CONVERT_ELEMENTS_TO(UINT); break;
		case DEVIO_DATA_INT: CONVERT_ELEMENTS_TO(INT); break;
		case DEVIO_DATA_ULONG: CONVERT_ELEMENTS_TO(ULONG); break;
		case DEVIO_DATA_LONG: CONVERT_ELEMENTS_TO(LONG); break;
		case DEVIO_DATA_FLOAT: CONVERT_ELEMENTS_TO(FLOAT); break;
		case DEVIO_DATA_DOUBLE: CONVERT_ELEMENTS_TO(DOUBLE); break;
		default:
			return DEVIO_NOT_SUPPORTED;
		}

		usErreur = DEVIO_OK;
	}
	else if (	usObjectType != DEVIO_DATA_BYTE &&
				usObjectType != DEVIO_DATA_CHAR &&
				usObjectType != DEVIO_DATA_UCHAR &&
				usObjectType != DEVIO_DATA_USHORT)
	{
		usErreur = DEVIO_NOT_SUPPORTED;
	}
	else if (psValue->sBuffer.usObjectType == DEVIO_DATA_USHORT)
	{
		int i, j;
		for (i = 0, j = 0; i < psValue->sBuffer.usLength / 2; ++i)
		{
			if (j > *pusLength)
				break;
			size_t n = wctomb(pchData + j, *(wchar_t*)((PCHAR)psValue->sBuffer.pvData + i * 2));
			j += n;
		}
		*pusLength = j;
		usErreur = DEVIO_OK;
	}
	else if (usObjectType == DEVIO_DATA_USHORT)
	{
		int i, j;
		for (i = 0, j = 0; i < psValue->sBuffer.usLength; ++j)
		{
			if (2 * j > *pusLength)
				break;
			size_t n = mbtowc((wchar_t*)(pchData + 2 * j), ((PCHAR)psValue->sBuffer.pvData) + i, psValue->sBuffer.usLength - i);
			i += n;
		}
		*pusLength = 2 * j;
		usErreur = DEVIO_OK;
	}

	return usErreur;
}

USHORT DevIODataTypeConvertFromArray(_PDEVIO_ID psDevIOId, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	switch (psDevIOId->usObjectType)
	{
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT :
		case DEVIO_DATA_SHORT :
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
		{
			long l;
			usErreur = DevIODataTypeConvertStringToInteger(&l, psValue);
			if (usErreur == DEVIO_OK)
			{
				psValue->l = l;
			}
			break;
		}
		case DEVIO_DATA_FLOAT :
		{
			double d;
			usErreur = DevIODataTypeConvertStringToReal(&d, psValue);
			if (usErreur == DEVIO_OK)
			{
				psValue->f = (float)d;
			}
			break;
		}
		case DEVIO_DATA_DOUBLE :	
		{
			double d;
			usErreur = DevIODataTypeConvertStringToReal(&d, psValue);
			if (usErreur == DEVIO_OK)
			{
				psValue->d = d;
			}
			break;
		}
		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
		{
			PCHAR pchData = MemAlloc(psDevIOId->usBufferLengthMax);
			USHORT usLength = psDevIOId->usBufferLengthMax;

			usErreur = DevIODataTypeConvertArrayToString(pchData, &usLength, psDevIOId->usObjectType == DEVIO_DATA_STRING ? DEVIO_DATA_USHORT : psDevIOId->usBufferObjectType, psValue);
			if (usErreur == DEVIO_OK)
			{
				memcpy(psValue->sBuffer.pvData, pchData, usLength);
				psValue->sBuffer.usObjectType = psDevIOId->usBufferObjectType;
				psValue->sBuffer.usLength = usLength;
			}
			MemFree(pchData);
			break;
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvertFromInteger(_PDEVIO_ID psDevIOId, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	switch (psDevIOId->usObjectType)
	{
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT :
		case DEVIO_DATA_SHORT :
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
			return DEVIO_OK;
		case DEVIO_DATA_FLOAT :
		{
			float f = (float)psValue->l;
			psValue->f = f;
			return DEVIO_OK;
		}
		case DEVIO_DATA_DOUBLE :
		{
			double d = psValue->l;
			psValue->d = d;
			return DEVIO_OK;
		}
		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
		{
			PCHAR pchData = MemAlloc(psDevIOId->usBufferLengthMax);
			USHORT usLength = psDevIOId->usBufferLengthMax;

			usErreur = DevIODataTypeConvertIntegerToString(pchData, &usLength, psDevIOId->usObjectType == DEVIO_DATA_STRING ? DEVIO_DATA_USHORT : psDevIOId->usBufferObjectType, psValue);
			if (usErreur == DEVIO_OK)
			{
				memcpy(psValue->sBuffer.pvData, pchData, usLength);
				psValue->sBuffer.usObjectType = psDevIOId->usBufferObjectType;
				psValue->sBuffer.usLength = usLength;
			}
			MemFree(pchData);
			break;
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvertFromReal(_PDEVIO_ID psDevIOId, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	switch (psDevIOId->usObjectType)
	{
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT :
		case DEVIO_DATA_SHORT :
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
		{
			double d = psValue->d;
			psValue->l = (long)d;
			return DEVIO_OK;
		}
		case DEVIO_DATA_FLOAT :
		{
			double d = psValue->d;
			psValue->f = (float)d;
			return DEVIO_OK;
		}
		case DEVIO_DATA_DOUBLE :
		{
			double d = psValue->d;
			psValue->d = d;
			return DEVIO_OK;
		}
		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
		{
			PCHAR pchData = MemAlloc(psDevIOId->usBufferLengthMax);
			USHORT usLength = psDevIOId->usBufferLengthMax;

			usErreur = DevIODataTypeConvertRealToString(pchData, &usLength, psDevIOId->usObjectType == DEVIO_DATA_STRING ? DEVIO_DATA_USHORT : psDevIOId->usBufferObjectType, psValue);
			if (usErreur == DEVIO_OK)
			{
				memcpy(psValue->sBuffer.pvData, pchData, usLength);
				psValue->sBuffer.usObjectType = psDevIOId->usBufferObjectType;
				psValue->sBuffer.usLength = usLength;
			}
			MemFree(pchData);
			break;
		}
	}

	return usErreur;
}

USHORT DevIODataTypeConvert(_PDEVIO_ID psDevIOId, USHORT usTypeClass, _PDEVIO_VALUE psValue)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	switch (usTypeClass)
	{
		case DEVIO_OBJECTS_LOGICAL:
			return DevIODataTypeConvertFromLogical(psDevIOId, psValue);
		case DEVIO_OBJECTS_ARRAY:
			return DevIODataTypeConvertFromArray(psDevIOId, psValue);
		case DEVIO_OBJECTS_INTEGER:
			return DevIODataTypeConvertFromInteger(psDevIOId, psValue);
		case DEVIO_OBJECTS_REAL:
			return DevIODataTypeConvertFromReal(psDevIOId, psValue);
	}

	return usErreur;
}

USHORT DevIOInputDataConvert(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psElectricalValue, 
									_PDEVIO_VALUE psPhysicalValue)
{
	return DevIOInputDataConvert2(psPassport, psElectricalValue, psPhysicalValue, psPassport->sId.usObjectType);
}

USHORT DevIOInputDataConvert2(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psElectricalValue, 
									_PDEVIO_VALUE psPhysicalValue, enum e_DEVIO_Objects usTypeRecord)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
DOUBLE dValue;
VALEUR	ItpValeur;
enum e_DEVIO_Objects usObjectType = psPassport->sId.usObjectType;

	if( usTypeRecord == DEVIO_OBJECTS_INTEGER )
	{
		if( psPassport->sId.usObjectType == DEVIO_DATA_DOUBLE || psPassport->sId.usObjectType == DEVIO_DATA_FLOAT )
		{
			LONG l = psElectricalValue->l;
			psElectricalValue->d = l;
			usObjectType = DEVIO_DATA_DOUBLE ;
		}
		else
		{
			usObjectType = DEVIO_DATA_LONG ;
		}
	}
	else if( usTypeRecord == DEVIO_OBJECTS_REAL )
	{
		if( psPassport->sId.usObjectType == DEVIO_DATA_DOUBLE )
		{
			usObjectType = DEVIO_DATA_DOUBLE;
		}
		else if( psPassport->sId.usObjectType == DEVIO_DATA_FLOAT )
		{
			DOUBLE d = psElectricalValue->d;
			psElectricalValue->f = (FLOAT)d;
			usObjectType = DEVIO_DATA_FLOAT ;
		}
		else
		{
			DOUBLE d = psElectricalValue->d;
			psElectricalValue->l = (LONG)d;
			usObjectType = DEVIO_DATA_LONG ;
		}
	}

	switch(usObjectType)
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
		// il s'agit d'une entrée électrique..
		// a-t-elle une formule de conversion Phys = fct(elect
		if(psPassport->sMem.psData->pcEquationBinElec2Phys)
		{
			// tout est en double pour l'interpréteur
			usErreur = DevIoValue2Double(usObjectType,*psElectricalValue,&dValue);

			if(!usErreur)
			{
				// on indique la valeur qui sera empilée par l'interpréteur et restituée dans le
				// cas ou l'équation ne retourne pas de valeur => non modification de la variable
				// exemple cas d'un IF .. THEN .. ENDIF (pour le ELSE) non mentionné.
				ItpValeur.d = dValue ;
				ItpValeur.ulHoro.Horo = psPassport->sMem.psData->sHeader.sTime.ulTimeT;
				ItpValeur.ulHoro.usMs = psPassport->sMem.psData->sHeader.sTime.usMs;
				ItpValeur.usEtat = psPassport->sMem.psData->sHeader.usStatus ;

				// appel de l'interpréteur
				usErreur = ItpExpression(&ItpValeur,
							psPassport->sMem.psData->pcEquationBinElec2Phys);

				if(!usErreur)
				{
					// dans tous le cas de figure les résultats sont rééls ou booléens
					 psPhysicalValue->d = ItpValeur.d ;
				}
			}
		}
/*		else if (sPassport.sMem.psData->dInputScalingFactor != 0.0 || sPassport.sMem.psData)
		{

		}
*/		else
		{
			// ED 3/4/2007
			switch(psPassport->sMem.psData->sHeaderIO.usIOType)
			{
			case DEVIO_OUTPUT:
				// c'est le retour du positionnement d'une sortie....
				// => on repercute la valeur Phisique positionnée par l'application
				*psPhysicalValue = psPassport->sMem.psData->sPhysicalValue;
				usErreur = DEVIO_OK;
				break;
			default:
				// pas de conversion..
				*psPhysicalValue = *psElectricalValue;
				usErreur = DEVIO_OK;
				break;
			}
		}
		break;

	case DEVIO_DATA_ARRAY:		// array of I/O with same type
	case DEVIO_DATA_STRING:		// String 
	case DEVIO_DATA_STRUCTURE:	// structures
		// pas de conversion..
		if (psPhysicalValue->sBuffer.pvData == 0)
			*psPhysicalValue = *psElectricalValue;
		else if (psPhysicalValue->sBuffer.pvData != psElectricalValue->sBuffer.pvData
				&& psPhysicalValue->sBuffer.usObjectType == psElectricalValue->sBuffer.usObjectType)
		{
			USHORT len = psPhysicalValue->sBuffer.usLengthMax;
			if (len > psElectricalValue->sBuffer.usLength)
				len = psElectricalValue->sBuffer.usLength;
			memcpy(psPhysicalValue->sBuffer.pvData, psElectricalValue->sBuffer.pvData, len);
			psPhysicalValue->sBuffer.usLength = len;
		}
		else
			psPhysicalValue->sBuffer.usLength = psElectricalValue->sBuffer.usLength;

		usErreur = DEVIO_OK;
		break;
	default:
		// pas de conversion
		*psPhysicalValue = *psElectricalValue;
		usErreur = DEVIO_OK;
		break;
	}

return(usErreur);
}

USHORT DevIOOutputDataConvert(_PDEVIO_PASSPORT psPassport,
									 _PDEVIO_VALUE psPhysicalValue,
									 _PDEVIO_VALUE psElectricalValue)

{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
VALEUR	ItpValeur;
time_t ullTime = 0;
	switch(psPassport->sId.usObjectType)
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
		// il s'agit d'une sortie physique..
		// a-t-elle une formule de conversion Elec = fct(Phys)
		if(psPassport->sMem.psData->pcEquationBinPhys2Elec)
		{
			// la valeur a été fournie sous la forme DOUBLE

			// on indique la valeur qui sera empilée par l'interpréteur et restituée dans le
			// cas ou l'équation ne retourne pas de valeur => non modification de la variable
			// exemple cas d'un IF .. THEN .. ENDIF (pour le ELSE) non mentionné.
		
			ItpValeur.d = psPhysicalValue->d ;
			ItpValeur.ulHoro.Horo = time(&ullTime) ;
			ItpValeur.ulHoro.usMs = 0;
			ItpValeur.usEtat = DEVIO_OK ;

			// appel de l'interpréteur
			usErreur = ItpExpression(&ItpValeur,
						psPassport->sMem.psData->pcEquationBinPhys2Elec);

			if(!usErreur)
			{
				// dans tous le cas de figure les résultats sont dans le type de la sortie
				DevIoDouble2Value(psPassport->sId.usObjectType,ItpValeur.d,psElectricalValue);
			}
		}
		else
		{
			// pas de conversion..
			*psElectricalValue = *psPhysicalValue;
			usErreur = DEVIO_OK;
		}
		break;

	case DEVIO_DATA_ARRAY:		// array of I/O with same type
	case DEVIO_DATA_STRING:		// String 
	case DEVIO_DATA_STRUCTURE:	// structures
		// pas de conversion..
//		psElectricalValue->sBuffer.usLength = psPhysicalValue->sBuffer.usLength;

		if (psElectricalValue->sBuffer.pvData == 0)
			*psElectricalValue = *psPhysicalValue;
		else if (psElectricalValue->sBuffer.pvData != psPhysicalValue->sBuffer.pvData
			&& psElectricalValue->sBuffer.usObjectType == psPhysicalValue->sBuffer.usObjectType)
		{
			USHORT len = psElectricalValue->sBuffer.usLengthMax;
			if (len > psPhysicalValue->sBuffer.usLength)
				len = psPhysicalValue->sBuffer.usLength;
			memcpy(psElectricalValue->sBuffer.pvData, psPhysicalValue->sBuffer.pvData, len);
			psElectricalValue->sBuffer.usLength = len;
		}
		else
			psElectricalValue->sBuffer.usLength = psPhysicalValue->sBuffer.usLength;




		usErreur = DEVIO_OK;
		break;
	default:
		// pas de conversion
		*psElectricalValue = *psPhysicalValue;
		usErreur = DEVIO_OK;
		break;
	}

return(usErreur);
}

USHORT DevIOTestSubsampling(_PDEVIO_PASSPORT psPassport, _PDEVIO_TIME psTime, BOOL bHisto, PBOOL pbAccepted)
{
	BYTE lsb, msb;
	ULONG ulRate;
	_PDEVIO_TIME reference;
	USHORT timeOffset = psPassport->sMem.psData->usSubsamplingTimeOffsetMin;

	*pbAccepted = FALSE;
	if (psPassport->sMem.psData->usSubsamplingRate == 0)
	{
		*pbAccepted = TRUE;
		return DEVIO_OK;
	}

	if (timeOffset == 0xFFFF && psTime->ulTimeT != 0)
	{
		time_t ulTime;
		struct tm *pgmtime;

		pgmtime = gmtime(&psTime->ulTimeT);
		ulTime = mktime(pgmtime); // mktime converti une structure locale. En passant une structure utc, on va obtenir le décalage local - utc
		timeOffset = (USHORT)((ulTime - psTime->ulTimeT) / 60);
	}

	lsb = (BYTE)(psPassport->sMem.psData->usSubsamplingRate & 0xFF);
	msb = (BYTE)(psPassport->sMem.psData->usSubsamplingRate >> 8);
	ulRate = lsb;
	switch(msb)
	{
	case 0: // secondes
		if ((60 / lsb) * lsb != 60)
			return DEVIO_BAD_CONFIG;
		break;
	case 1: // minutes
		if ((60 / lsb) * lsb != 60)
			return DEVIO_BAD_CONFIG;
		ulRate *= 60;
		break;
	case 2: // heures
		if ((24 / lsb) * lsb != 24)
			return DEVIO_BAD_CONFIG;
		ulRate *= 60 * 60;
		break;
	case 3: // jours
		ulRate *= 60 * 60 * 24;
		break;
	default:
		return DEVIO_BAD_CONFIG;
	}

	if (bHisto)
		reference = &psPassport->sMem.psData->sHistoSubsamplingTime;
	else
		reference = &psPassport->sMem.psHeader->sTime;

	if (((reference->ulTimeT) - timeOffset * 60) / ulRate != (psTime->ulTimeT - timeOffset * 60) / ulRate)
	{
		*reference = *psTime;
		*pbAccepted = TRUE;
	}

	return DEVIO_OK;
}

USHORT DevIOGetDicoIdentity(_DEVIO_OBJECT_HANDLE hDevIOHandle,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK ;

	// ED le 16/4/2008  : gestion des trous: un handle peut exister pour une info qui a été supprimée et donc n'a plus de nom !!
	if((hDevIOHandle < sDevIODico.ulNumberOfObjects ) && (psDevIODico[hDevIOHandle].aucName[0] != 0) )
	{
		if ( sDevIOInitialisation.bLongName )
			DevIOHandle2LongName(hDevIOHandle, psDevIOId->aucName);
		else
			strcpy(psDevIOId->aucName, psDevIODico[hDevIOHandle].aucName);

		psDevIOId->hObjectHandle = psDevIODico[hDevIOHandle].hObjectHandle ;
		psDevIOId->usBufferLengthMax = psDevIODico[hDevIOHandle].usBufferLengthMax;
		psDevIOId->usBufferObjectType = psDevIODico[hDevIOHandle].usBufferObjectType ;
		psDevIOId->ulObjectNumber = psDevIODico[hDevIOHandle].ulObjectNumber ;
		psDevIOId->usObjectType = psDevIODico[hDevIOHandle].usObjectType;

		// ED le 26032006
		psDevIOId->usObjectType2Double  =	psDevIOId->usObjectType ;	

		switch(psDevIOId->usObjectType)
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
			if((sDevIODb[psDevIOId->usObjectType].sMem.psData[psDevIOId->ulObjectNumber ].pcEquationBinElec2Phys) ||
				(sDevIODb[psDevIOId->usObjectType].sMem.psData[psDevIOId->ulObjectNumber ].pcEquationBinPhys2Elec)	)
			{
				// la donnée est soumise à une conversion...
				psDevIOId->usObjectType2Double |= DEVIO_DATA_TYPE_2_DOUBLE ;
			}
			break;

		default:
			break;
		}
	}
	else
	{
		usErreur = DEVIO_NOT_FOUND ;
	}

return(usErreur);
}

// Ajout CF 02/05/06
//_PDEVIO_EQUIPMENT psEquipment
//BOOL DevioGetFlagSingleWrite (CHAR aucEquipmentParameters[], CHAR aucBlocParameters[])
BOOL DevioGetFlagSingleWrite (_PDEVIO_EQUIPMENT psEquipment, _PDEVIO_BLOC psBloc)
{
PCHAR	pcSingleWrite;
BOOL	bSingleWrite=FALSE;

	// on regarde au niveau bloc
	if (psBloc)
	{
		if( pcSingleWrite = strstr(psBloc->sHeaderIO.aucParameters, DEVIO_SINGLE_WRITE) )
		{
			bSingleWrite = TRUE ;
		}
	
		else
		// on regarde au niveau equipement 
		{
			if( pcSingleWrite = strstr(psEquipment->aucParameters, DEVIO_SINGLE_WRITE))
			{
				bSingleWrite = TRUE ;
			}
			else
			// on regarde au niveau serveur
			{
				if( sDevIOInitialisation.bSingleWrite)
				{
					bSingleWrite = TRUE ;
				}
			}

		}
	}
	
return(bSingleWrite);
}


DEVIO_API USHORT DevioSetGetPathSameLevel (PSZ pszPathLevel, PSZ pszFolder, PSZ pszPathFolder)
{
USHORT	usError = DEVIO_OK;
USHORT	usIndex;

	strcpy (pszPathFolder, pszPathLevel);

	if (pszPathFolder[0] != '\0' && pszPathFolder[1] != '\0')
	{
		for (usIndex = (USHORT)(strlen(pszPathFolder) - 2); usIndex > 0; usIndex--)
		{
			if ((pszPathFolder[usIndex] == '\\') || (pszPathFolder[usIndex] == '/'))
			{
				pszPathFolder[usIndex + 1] = '\0';
				break;
			}
		}

		strcat (pszPathFolder, pszFolder);
		if (_mkdir (pszPathFolder))
		{
			if (errno != EEXIST)
			{
				// retourne le rep source
				strcpy (pszPathFolder, pszPathLevel);
				usError = DEVIO_NO_OK;
			}
		}
	}

return (usError);
}

BOOL hFileLogMutexOk = FALSE;
#ifndef DEVIO_CURRENT_DB_VERSION
CRITICAL_SECTION hFileLogMutex;
BOOL fFileLogWriteRequest = FALSE;
ULONG ulFileLogRead = 0;
#else
SRWLOCK hFileLogMutex;
#endif


DEVIO_API USHORT DevIOLog(BOOL bOn, BOOL bHistory)
{
USHORT usErreur = DEVIO_OK;
CHAR achPath[MAX_PATH+1];

	if (!hFileLogMutexOk)
	{
#ifndef DEVIO_CURRENT_DB_VERSION
		InitializeCriticalSection(&hFileLogMutex);
		fFileLogWriteRequest = FALSE;
		ulFileLogRead = 0;
#else
		InitializeSRWLock(&hFileLogMutex);
#endif
		hFileLogMutexOk = TRUE;
	}

	sDevIOInitialisation.bLogOn = bOn;

	if(sDevIOInitialisation.bLogOn)
	{
		if(sDevIOInitialisation.hFileLog)
		{
			fclose(sDevIOInitialisation.hFileLog);
			sDevIOInitialisation.hFileLog = NULL;
		}
		else
		{
			// lancement de DevIO, pas de fichier encore crees
			DevioSetGetPathSameLevel (sDevIOInitialisation.pszRepBin, DEVIO_PATH_LOG, sDevIOInitialisation.achServerPathLog);
		}

		if(!bHistory)
		{
			sprintf(achPath,"%s\\DevioLog.txt",sDevIOInitialisation.achServerPathLog);
		}
		else
		{
			struct timeb sFTime;
			ftime(&sFTime);
#if _MSC_VER >= 1600
			sprintf(achPath, "%s\\DevioLog%llu%03hu.txt", sDevIOInitialisation.achServerPathLog, sFTime.time, sFTime.millitm);
#else
			sprintf(achPath, "%s\\DevioLog%lu%03hu.txt", sDevIOInitialisation.achServerPathLog, sFTime.time, sFTime.millitm);
#endif
		}
		
		sDevIOInitialisation.hFileLog =  fopen(achPath,"w+t");

		if (!sDevIOInitialisation.hFileLog )
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
			sDevIOInitialisation.bLogOn = FALSE ;
		}
	}
	else if (sDevIOInitialisation.hFileLog)
	{
		sDevIOInitialisation.bLogOn = FALSE ;
		fclose(sDevIOInitialisation.hFileLog);
		sDevIOInitialisation.hFileLog = NULL;
	}

return(usErreur);
}

#define DEVIO_MAX_LOG_LINE	512

DEVIO_API USHORT DevIOLogMsg(PSZ pszFunction, PSZ pszFormat,...)
{
USHORT usErreur = DEVIO_OK;
va_list argp;
CHAR acMsg[DEVIO_MAX_LOG_LINE+1];
struct timeb sFTime;
CHAR aucTime[50];
struct tm *psTime;
static time_t flushTime = 0;

	if(sDevIOInitialisation.bLogOn)
	{
		ftime(&sFTime);
		psTime = localtime(&sFTime.time);

		sprintf(aucTime, "\n%02u/%02u %02u:%02u:%02u %03u|%5lu|",
					psTime->tm_mday,psTime->tm_mon+1,
					psTime->tm_hour,psTime->tm_min,psTime->tm_sec,sFTime.millitm,
					GetCurrentThreadId());

		va_start(argp, pszFormat);

		if(++ulLogNbMsg > 32000)
		{
#ifndef DEVIO_CURRENT_DB_VERSION
			// Implementer un Reader/Writer Lock (SRWLOCK en Windows moderne)
			//  Writer Lock
			for (;;)
			{
				BOOL ok = FALSE;
				EnterCriticalSection(&hFileLogMutex);
				fFileLogWriteRequest = TRUE;
				ok = (ulFileLogRead == 0);
				if (ok)
					ulFileLogRead += 1;
				LeaveCriticalSection(&hFileLogMutex);

				if (ok)
					break;

				Sleep(100);
			}
#else
			AcquireSRWLockExclusive(&hFileLogMutex);
#endif

			if(ulLogNbMsg > 32000)
			{
				ulLogNbMsg = 0L ;
				DevIOLog(TRUE,TRUE);
			}

#ifndef DEVIO_CURRENT_DB_VERSION
			EnterCriticalSection(&hFileLogMutex);
			ulFileLogRead -= 1;
			fFileLogWriteRequest = FALSE;
			LeaveCriticalSection(&hFileLogMutex);
#else
			ReleaseSRWLockExclusive(&hFileLogMutex);
#endif
		}

		if(sDevIOInitialisation.hFileLog)
		{
#ifndef DEVIO_CURRENT_DB_VERSION
			// Implementer un Reader/Writer Lock (SRWLOCK en Windows moderne)
			//  Reader Lock
			for (;;)
			{
				BOOL ok = FALSE;
				EnterCriticalSection(&hFileLogMutex);
				ok = !fFileLogWriteRequest;
				if (ok)
					ulFileLogRead += 1;
				LeaveCriticalSection(&hFileLogMutex);

				if (ok)
					break;

				Sleep(100);
			}
#else
			AcquireSRWLockShared(&hFileLogMutex);
#endif

			_vsnprintf(acMsg, DEVIO_MAX_LOG_LINE, pszFormat, argp);
			fprintf(sDevIOInitialisation.hFileLog, "%s %s -> %s", aucTime, pszFunction, acMsg);

			if (sFTime.time - flushTime > 1)
			{
				fflush(sDevIOInitialisation.hFileLog);
				flushTime = sFTime.time;
			}

#ifndef DEVIO_CURRENT_DB_VERSION
			EnterCriticalSection(&hFileLogMutex);
			ulFileLogRead -= 1;
			LeaveCriticalSection(&hFileLogMutex);
#else
			ReleaseSRWLockShared(&hFileLogMutex);
#endif
		}
	}

return(usErreur);
}


USHORT DevIOCnxLogMsg (USHORT usEntity, PSZ pszName, PSZ pszFormat, ...)
{
USHORT usError = DEVIO_OK;
va_list argp;
struct tm *psTime;
struct timeb sFTime;
CHAR achFile[MAX_PATH + 1];
CHAR achTime[16];
CHAR achMsg[DEVIO_MAX_LOG_LINE + 1];

	if (sDevIOInitialisation.bLogCNX == FALSE)
		return usError;
	if (sDevIOInitialisation.bOldLogCNX == FALSE && usEntity != 0)
		return usError;
	if (sDevIOInitialisation.bOldLogCNX != FALSE && usEntity == 0)
		return usError;

	ftime (&sFTime);
	psTime = localtime (&sFTime.time);

	if(bMutLogCnxInitialized == FALSE)
	{
		// Mutex (spinlock) pour proteger la creation du mutex
		while (InterlockedCompareExchange(&lMutLogCnxInitializing, 1, 0) != 0)
			Sleep(0);
		// Retester après la sortie de la boucle
		if(bMutLogCnxInitialized == FALSE)
		{
			InitializeCriticalSection( &hmutLogCnx );
			bMutLogCnxInitialized = TRUE;
			lMutLogCnxInitializing = 0;
		}
	}
	EnterCriticalSection( &hmutLogCnx );

	if (!sDevIOInitialisation.hFileLogCnx)
	{
		// creation du fichier (ouverture en conservant ce qu'il contient)
		DevioSetGetPathSameLevel (sDevIOInitialisation.pszRepBin, DEVIO_PATH_LOG, sDevIOInitialisation.achServerPathLog);
		sprintf (achFile, "%s\\%s%02u%02u%02u%s", sDevIOInitialisation.achServerPathLog,
											DEVIO_FILE_LOG_ROOT_CNX,
											psTime->tm_mon + 1,
											psTime->tm_mday,
											psTime->tm_hour,
											DEVIO_FILE_LOG_EXT);

		sDevIOInitialisation.hFileLogCnx = fopen(achFile, "at");
	}

	if (sDevIOInitialisation.hFileLogCnx)
	{
		sprintf (achTime, "%02u:%02u:%02u.%03u",
							psTime->tm_hour,
							psTime->tm_min,
							psTime->tm_sec,
							sFTime.millitm);

		va_start (argp, pszFormat);

		_vsnprintf (achMsg, DEVIO_MAX_LOG_LINE, pszFormat, argp);
		if (sDevIOInitialisation.bOldLogCNX != FALSE && usEntity != 0)
			fprintf (sDevIOInitialisation.hFileLogCnx, "%s\t%s: %s %s\n", achTime, DevIOObjectType2Text( usEntity ), pszName, achMsg);
		else if (sDevIOInitialisation.bOldLogCNX == FALSE && usEntity == 0)
			fprintf (sDevIOInitialisation.hFileLogCnx, "%s\t%s\n", achTime, achMsg);
		fflush (sDevIOInitialisation.hFileLogCnx);
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR ;
	}

	LeaveCriticalSection( &hmutLogCnx );

return (usError);
}


BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ pszValue)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam=FALSE;	
	LONG    lRet;
	CHAR	szPath[MAX_PATH+1];
	CHAR	szData[MAX_PATH+1];

	// on recherche une clé derrière la clé DEVIOParameters"
	sprintf(szPath,"SOFTWARE\\TECHNILOG\\DEVIOParameters");

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   szPath,
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szData);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szData,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszValue, szData);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
return bParam;
}


DEVIO_API BOOL DevioSearchInRegistryPathDevIO (PSZ pszPath, PSZ pszCle,PSZ pszValue)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam=FALSE;	
	LONG    lRet;
	CHAR	szPath[MAX_PATH+1];
	CHAR	szData[MAX_PATH+1];

	// on recherche une clé derrière la clé DEVIOParameters"
	sprintf (szPath, pszPath);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   szPath,
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szData);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szData,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszValue, szData);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
return bParam;
}


USHORT DevioGetTaskList (PS_TASK_LIST tlist)
{
HANDLE			hProcessSnapPE;
MODULEENTRY32	me32 = {sizeof(me32)}; // structure pour les modules
PROCESSENTRY32	pe32 = {sizeof(pe32)}; // et pour les process
USHORT			usTaskCount = 0;
	
	hProcessSnapPE = CreateToolhelp32Snapshot (TH32CS_SNAPPROCESS, 0); // pour avoir accès au processus
	
	if (hProcessSnapPE != INVALID_HANDLE_VALUE)
	{
		if (Process32First (hProcessSnapPE, &pe32))
		{
			do
			{
				if (pe32.th32ProcessID) 
				{
					tlist[usTaskCount].dwProcessId = pe32.th32ProcessID; // copie le PID
					strcpy (tlist[usTaskCount].achProcessName, pe32.szExeFile); // le nom
					
					usTaskCount++;
				}
				// Execute ce traitement pour chaque processus tant qu'il est inférieur à MAX_TASKS et tant qu'il peut passer au suivant
			} while (usTaskCount < PROC_MAX && Process32Next(hProcessSnapPE, &pe32));
		}

		CloseHandle (hProcessSnapPE);
	}

return (usTaskCount); // retourne le nombre de processus
}


VOID DevioProcExtKill (PSZ pszProcExt, USHORT usTaskCount, PS_TASK_LIST psTaskList)
{
USHORT	usIndex;
PCHAR	pchToken;
CHAR	achSep[] = "|";
HANDLE	hProcess = NULL;
DWORD	dwError;

	if (strlen(pszProcExt))
	{
	   pchToken = strtok (pszProcExt, achSep);
	   while (pchToken != NULL)
	   {
			for (usIndex = 0; usIndex < usTaskCount; usIndex++)
			{
				if (!_stricmp (psTaskList[usIndex].achProcessName, pchToken))
				{
    				hProcess = OpenProcess (PROCESS_QUERY_INFORMATION | PROCESS_TERMINATE | SYNCHRONIZE,
    										FALSE,
    										psTaskList[usIndex].dwProcessId);

    				if (hProcess != NULL)
					{
						if (TerminateProcess (hProcess, 0))
						{
							// attente de la fin du massacre
							WaitForSingleObject (hProcess, INFINITE);
							// quel que soit le denouement, la suite doit etre executee

							// le process externe vient d'etre tue
							psTaskList[usIndex].achProcessName[0] = '\0';
							psTaskList[usIndex].dwProcessId = 0;
						}
						else
						{
							dwError = GetLastError ();
						}

						hProcess = NULL;
					}
				}
			}

			pchToken = strtok (NULL, achSep);
		}
	}

}


VOID DevIOProcKillDumpServer (PSZ pszServerName, PSZ pszOwnName, BOOL dumpServer)
{
USHORT	usCmp, usIndex;
struct  s_ProcDeclare *pListProcess;
CHAR	achProcess[MAX_PATH + 1];
CHAR	achProcExt[MAX_PATH + 1];
CHAR	achRegPath[MAX_PATH + 1];
USHORT	usTaskCount;
S_TASK_LIST sTaskList[PROC_MAX]; // contient toutes les tâches

	DevIOLogMsg ("DevIOProcKill", "DevIOProcKill \"%s\" \"%s\"", pszServerName, pszOwnName);
	// recuperer les process
	usTaskCount = DevioGetTaskList (sTaskList);

	// recuperer les process DevIO
	ProcGetList (&pListProcess);
	
	//tuer tout les process dont le nom démarre par le nom du serveur
	for (usCmp = 0; usCmp < PROC_MAX; usCmp++)
	{
		// sur un poste de secours, on a besoin de connaitre le handle  
		// du module de redondance eventuellement deja lance.
		if (!strcmp (pListProcess[usCmp].Mnemo, DEVIO_REDUNDANCY_SERVER))
		{
			sDevIOInitialisation.hWntHandleRedundancy = OpenProcess(SYNCHRONIZE,
    																FALSE,
    																pListProcess[usCmp].IdProcess);
		}

		// le nom du serveur est-il dans le nom du process APIRIC
		if (strstr (pListProcess[usCmp].Mnemo, pszServerName))
		{
			// attention a ne pas s'auto terminer
			if (strcmp (pListProcess[usCmp].Mnemo, pszOwnName))
			{
				// recherche du nom du process
				achProcess[0] = '\0';
				for (usIndex = 0; usIndex < usTaskCount; usIndex++)
				{
					if (sTaskList[usIndex].dwProcessId == pListProcess[usCmp].IdProcess)
					{
						strcpy (achProcess, sTaskList[usIndex].achProcessName);
						break;
					}
				}

				// si c'est le server DevIO
				if (!strcmp(pListProcess[usCmp].Mnemo, pszServerName))
				{
					if (dumpServer) // demande par la redondance
					{
						HANDLE h = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, 0, pListProcess[usCmp].IdProcess);
						createMiniDumpForProcess(h, pListProcess[usCmp].IdProcess, 0, "Devio.KilledByRD");
						CloseHandle(h);
					}
				}

				// tue le process DevIO
				DevIOLogMsg ("DevIOProcKill", "ProcKill %s", pListProcess[usCmp].Mnemo);
				ProcKill (pListProcess[usCmp].Mnemo);

				// tuer tous les process externes utilises par une IE, mentionnes dans la registry
				// pour les IC et DevIO en general, traitement effectue apres
				if (strlen(achProcess) > strlen(DEVIO_FILE_INTERFACE_EXT))
				{
					// le process trouve a ete tue
					sTaskList[usIndex].dwProcessId = 0;
					sTaskList[usIndex].achProcessName[0] = '\0';

					achProcess[strlen(achProcess) - strlen(DEVIO_FILE_INTERFACE_EXT)] = '\0';
					sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOOptions\\%s", achProcess);
					if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
					{
						if (strlen (achProcExt))
						{
							DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
						}
					}
				}
				
			}
		}
	}

	// tuer tous les process externes utilises par DevIO, mentionnes dans la registry
	sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOParameters");
	if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
	{
		if (strlen (achProcExt))
		{
			DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
		}
	}

}


DEVIO_API VOID DevIOProcKill (PSZ pszServerName, PSZ pszOwnName)
{
USHORT	usCmp, usIndex;
struct  s_ProcDeclare *pListProcess;
CHAR	achProcess[MAX_PATH + 1];
CHAR	achProcExt[MAX_PATH + 1];
CHAR	achRegPath[MAX_PATH + 1];
USHORT	usTaskCount;
S_TASK_LIST sTaskList[PROC_MAX]; // contient toutes les tâches

	DevIOLogMsg ("DevIOProcKill", "DevIOProcKill \"%s\" \"%s\"", pszServerName, pszOwnName);
	// recuperer les process
	usTaskCount = DevioGetTaskList (sTaskList);

	// recuperer les process DevIO
	pListProcess = 0;
	ProcGetList (&pListProcess);
	
	if (pListProcess == 0)
		return;

	//tuer tout les process dont le nom démarre par le nom du serveur
	for (usCmp = 0; usCmp < PROC_MAX; usCmp++)
	{
		// sur un poste de secours, on a besoin de connaitre le handle  
		// du module de redondance eventuellement deja lance.
		if (!strcmp (pListProcess[usCmp].Mnemo, DEVIO_REDUNDANCY_SERVER))
		{
			sDevIOInitialisation.hWntHandleRedundancy = OpenProcess(SYNCHRONIZE,
    																FALSE,
    																pListProcess[usCmp].IdProcess);
		}

		// le nom du serveur est-il dans le nom du process APIRIC
		if (strstr (pListProcess[usCmp].Mnemo, pszServerName))
		{
			// attention a ne pas s'auto terminer
			if (strcmp (pListProcess[usCmp].Mnemo, pszOwnName))
			{
				// recherche du nom du process
				achProcess[0] = '\0';
				for (usIndex = 0; usIndex < usTaskCount; usIndex++)
				{
					if (sTaskList[usIndex].dwProcessId == pListProcess[usCmp].IdProcess)
					{
						strcpy (achProcess, sTaskList[usIndex].achProcessName);
						break;
					}
				}

				// tue le process DevIO
				DevIOLogMsg ("DevIOProcKill", "ProcKill %s", pListProcess[usCmp].Mnemo);
				ProcKill (pListProcess[usCmp].Mnemo);

				// tuer tous les process externes utilises par une IE, mentionnes dans la registry
				// pour les IC et DevIO en general, traitement effectue apres
				if (strlen(achProcess) > strlen(DEVIO_FILE_INTERFACE_EXT))
				{
					// le process trouve a ete tue
					sTaskList[usIndex].dwProcessId = 0;
					sTaskList[usIndex].achProcessName[0] = '\0';

					achProcess[strlen(achProcess) - strlen(DEVIO_FILE_INTERFACE_EXT)] = '\0';
					sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOOptions\\%s", achProcess);
					if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
					{
						if (strlen (achProcExt))
						{
							DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
						}
					}
				}
				
			}
		}
	}

	// tuer tous les process externes utilises par DevIO, mentionnes dans la registry
	sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOParameters");
	if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
	{
		if (strlen (achProcExt))
		{
			DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
		}
	}

}

USHORT DevIOSetSynchronous(PHANDLE phSynchronous, _DEVIO_CLIENT_HANDLE hClientHandle)
{
USHORT usErreur;
CHAR   pszSemSynchrone[MAX_LEN_NAME_SEM+1];

	sprintf(pszSemSynchrone, "%s%x", DEVIO_HSEM_SYNC, hClientHandle);
	*phSynchronous = CreateSemaphore(NULL, 0, 1, pszSemSynchrone);
	usErreur = *phSynchronous != NULL ? DEVIO_OK : DEVIO_SYSTEM_ERROR;
	
	if(!usErreur)
	{
	DWORD dwEvent;
		dwEvent = WaitForSingleObject(*phSynchronous, 0);
		usErreur = (dwEvent == WAIT_OBJECT_0 || dwEvent == WAIT_TIMEOUT ? DEVIO_OK : DEVIO_NO_OK);

		if (usErreur)
			CloseHandle(*phSynchronous);
	}

	return usErreur;
}

USHORT DevIOWaitSynchronous(HANDLE hSynchronous, LONG ulTimeout)
{
USHORT usErreur;
DWORD dwEvent;

	dwEvent = WaitForSingleObject(hSynchronous, ulTimeout);
	usErreur = (dwEvent == WAIT_OBJECT_0 ? DEVIO_OK : DEVIO_NO_OK);
	
	CloseHandle(hSynchronous);

	return usErreur;
}

USHORT DevIOEndSynchronous(_DEVIO_CLIENT_HANDLE hClientHandle)
{
USHORT usErreur;
HANDLE hSynchronous;
CHAR   pszSemSynchrone[MAX_LEN_NAME_SEM+1];

	sprintf(pszSemSynchrone, "%s%x", DEVIO_HSEM_SYNC, hClientHandle);

	hSynchronous = OpenSemaphore(SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, pszSemSynchrone);
	usErreur = hSynchronous != NULL ? DEVIO_OK : DEVIO_SYSTEM_ERROR;
	
	if(!usErreur)
	{
		ReleaseSemaphore(hSynchronous, 1, NULL);
		CloseHandle(hSynchronous);
	}

	return usErreur;
}

#include <wintrust.h>
#include <Softpub.h>
#pragma comment (lib, "wintrust")

BOOL DevIOFileIsTrusted(LPCSTR pszSourceFile)
{
    LONG lStatus;
    DWORD dwLastError;
    GUID WVTPolicyGUID = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    WINTRUST_DATA WinTrustData;
    WINTRUST_FILE_INFO FileData;
	BOOL result = FALSE;
	LPWSTR pwszSourceFile;
	size_t len;

#ifdef _NO_SIGNATURE_CHECK
#	pragma message(" ")
#	pragma message("TEST DE SIGNATURE DU CODE DESACTIVE")
#	pragma message(" ")

	return TRUE;

#else

#	pragma message(" ")
#	pragma message("TEST DE SIGNATURE DU CODE ACTIVE")
#	pragma message(" ")
#endif

    // Initialize the WINTRUST_FILE_INFO structure.

	pwszSourceFile = (LPWSTR)MemAlloc((len = mbstowcs(0, pszSourceFile, 0)+1) * sizeof(*pwszSourceFile));
	mbstowcs(pwszSourceFile, pszSourceFile, len);

    memset(&FileData, 0, sizeof(FileData));
    FileData.cbStruct = sizeof(WINTRUST_FILE_INFO);
    FileData.pcwszFilePath = pwszSourceFile;
    FileData.hFile = NULL;
    FileData.pgKnownSubject = NULL;

    /*
    WVTPolicyGUID specifies the policy to apply on the file
    WINTRUST_ACTION_GENERIC_VERIFY_V2 policy checks:
    
    1) The certificate used to sign the file chains up to a root 
    certificate located in the trusted root certificate store. This 
    implies that the identity of the publisher has been verified by 
    a certification authority.
    
    2) In cases where user interface is displayed (which this example
    does not do), WinVerifyTrust will check for whether the  
    end entity certificate is stored in the trusted publisher store,  
    implying that the user trusts content from this publisher.
    
    3) The end entity certificate has sufficient permission to sign 
    code, as indicated by the presence of a code signing EKU or no 
    EKU.
    */

    // Initialize the WinVerifyTrust input data structure.

    // Default all fields to 0.
    memset(&WinTrustData, 0, sizeof(WinTrustData));

    WinTrustData.cbStruct = sizeof(WinTrustData);
    
    // Use default code signing EKU.
    WinTrustData.pPolicyCallbackData = NULL;

    // No data to pass to SIP.
    WinTrustData.pSIPClientData = NULL;

    // Disable WVT UI.
    WinTrustData.dwUIChoice = WTD_UI_NONE;

    // No revocation checking.
    WinTrustData.fdwRevocationChecks = WTD_REVOKE_NONE; 

    // Verify an embedded signature on a file.
    WinTrustData.dwUnionChoice = WTD_CHOICE_FILE;

    // Verify action.
    WinTrustData.dwStateAction = WTD_STATEACTION_VERIFY;

    // Verification sets this value.
    WinTrustData.hWVTStateData = NULL;

    // Not used.
    WinTrustData.pwszURLReference = NULL;

    // This is not applicable if there is no UI because it changes 
    // the UI to accommodate running applications instead of 
    // installing applications.
    //WinTrustData.dwUIContext = 0;

    // Set pFile.
    WinTrustData.pFile = &FileData;

    // WinVerifyTrust verifies signatures as specified by the GUID 
    // and Wintrust_Data.
    lStatus = WinVerifyTrust(
        NULL,
        &WVTPolicyGUID,
        &WinTrustData);

    switch (lStatus) 
    {
        case ERROR_SUCCESS:
            /*
            Signed file:
                - Hash that represents the subject is trusted.

                - Trusted publisher without any verification errors.

                - UI was disabled in dwUIChoice. No publisher or 
                    time stamp chain errors.

                - UI was enabled in dwUIChoice and the user clicked 
                    "Yes" when asked to install and run the signed 
                    subject.
            */
			//DevIOLogMsg( "DevIOFileIsTrusted", "The file \"%s\" is signed and the signature was verified.", pszSourceFile );
			result = TRUE;
            break;
        
        case TRUST_E_NOSIGNATURE:
            // The file was not signed or had a signature 
            // that was not valid.

            // Get the reason for no signature.
            dwLastError = GetLastError();
            if (TRUST_E_NOSIGNATURE == dwLastError ||
                    TRUST_E_SUBJECT_FORM_UNKNOWN == dwLastError ||
                    TRUST_E_PROVIDER_UNKNOWN == dwLastError) 
            {
                // The file was not signed.
				DevIOLogMsg( "DevIOFileIsTrusted", "The file \"%s\" is not signed.", pszSourceFile );
            } 
            else 
            {
                // The signature was not valid or there was an error 
                // opening the file.
				DevIOLogMsg( "DevIOFileIsTrusted", "An unknown error occurred trying to verify the signature of the \"%s\" file.", pszSourceFile );
            }

            break;

        case TRUST_E_EXPLICIT_DISTRUST:
            // The hash that represents the subject or the publisher 
            // is not allowed by the admin or user.
			DevIOLogMsg( "DevIOFileIsTrusted", "The signature is present in \"%s\", but specifically disallowed.", pszSourceFile );
            break;

        case TRUST_E_SUBJECT_NOT_TRUSTED:
            // The user clicked "No" when asked to install and run.
			DevIOLogMsg( "DevIOFileIsTrusted", "The signature is present in \"%s\", but not trusted.", pszSourceFile );
            break;

        case CRYPT_E_SECURITY_SETTINGS:
            /*
            The hash that represents the subject or the publisher 
            was not explicitly trusted by the admin and the 
            admin policy has disabled user trust. No signature, 
            publisher or time stamp errors.
            */
			DevIOLogMsg( "DevIOFileIsTrusted", "CRYPT_E_SECURITY_SETTINGS - The hash representing the subject or the publisher in \"%s\" wasn't explicitly trusted by the admin and admin policy has disabled user trust. No signature, publisher or timestamp errors.", pszSourceFile );
            break;

        default:
            // The UI was disabled in dwUIChoice or the admin policy 
            // has disabled user trust. lStatus contains the 
            // publisher or time stamp chain error.
			DevIOLogMsg( "DevIOFileIsTrusted", "\"%s\": Error is: 0x%x.", pszSourceFile, lStatus);
            break;
    }

    // Any hWVTStateData must be released by a call with close.
    WinTrustData.dwStateAction = WTD_STATEACTION_CLOSE;

    lStatus = WinVerifyTrust(
        NULL,
        &WVTPolicyGUID,
        &WinTrustData);

	return result;
}

#pragma comment (lib, "crypt32")
#define ENCODING (X509_ASN_ENCODING | PKCS_7_ASN_ENCODING)
BOOL DevIOCheckCertificate(LPCSTR pszSourceFile)
{
	LPWSTR pwszSourceFile = NULL;
	size_t len;
	DWORD dwMsgAndCertEncodingType, dwContentType, dwFormatType, dwSignerInfo;
	HCERTSTORE hCertStore;
	HCRYPTMSG hMsg;
    PCMSG_SIGNER_INFO pSignerInfo = NULL;
	PCCERT_CONTEXT pCertContext = NULL;
	CERT_INFO sCertInfo;
	PCHAR pszSubject = NULL;
	DWORD thumbPrintSize = 32;
	BYTE thumbPrint[32];   
	BOOL fResult;

#ifdef _NO_SIGNATURE_CHECK
	return TRUE;
#endif

	pwszSourceFile = (LPWSTR)MemAlloc((len = mbstowcs(0, pszSourceFile, 0)+1) * sizeof(*pwszSourceFile));
	mbstowcs(pwszSourceFile, pszSourceFile, len);

	do {
		fResult = CryptQueryObject(	CERT_QUERY_OBJECT_FILE,
									pwszSourceFile,
									CERT_QUERY_CONTENT_FLAG_ALL,
									CERT_QUERY_FORMAT_FLAG_ALL,
									0,
									&dwMsgAndCertEncodingType,
									&dwContentType,
									&dwFormatType,
									&hCertStore,
									&hMsg,
									NULL);

		if (!fResult)
			break;

		fResult = CryptMsgGetParam(hMsg, 
								   CMSG_SIGNER_INFO_PARAM, 
								   0, 
								   NULL, 
								   &dwSignerInfo);
		if (!fResult)
			break;

		// Allocate memory for signer information.
		pSignerInfo = (PCMSG_SIGNER_INFO)MemAlloc(dwSignerInfo);

		// Get Signer Information.
		fResult = CryptMsgGetParam(hMsg, 
								   CMSG_SIGNER_INFO_PARAM, 
								   0, 
								   (PVOID)pSignerInfo, 
								   &dwSignerInfo);
		if (!fResult)
			break;

        // Search for the signer certificate in the temporary 
        // certificate store.
        sCertInfo.Issuer = pSignerInfo->Issuer;
        sCertInfo.SerialNumber = pSignerInfo->SerialNumber;

        pCertContext = CertFindCertificateInStore(hCertStore,
                                                  ENCODING,
                                                  0,
                                                  CERT_FIND_SUBJECT_CERT,
                                                  (PVOID)&sCertInfo,
                                                  NULL);
        if (!pCertContext)
			break;

		len = CertNameToStr(X509_ASN_ENCODING,
                  &pCertContext->pCertInfo->Subject,
                  CERT_X500_NAME_STR,
                  NULL,
                  0);
		if (len <= 1)
			break;

		pszSubject = (PCHAR)MemAlloc(len);

		len = CertNameToStr(X509_ASN_ENCODING,
                  &pCertContext->pCertInfo->Subject,
                  CERT_X500_NAME_STR,
                  pszSubject,
                  len);
		if (len <= 1)
			break;

		fResult = strstr(pszSubject, "CN=Technilog") != 0 || strstr(pszSubject, "CN=TECHNILOG") != 0;
		if (!fResult)
			break;

		fResult = CryptHashCertificate(0, CALG_SHA1, 0, pCertContext->pbCertEncoded,
										pCertContext->cbCertEncoded, thumbPrint, &thumbPrintSize);
		if (!fResult)
			break;

		fResult = memcmp(thumbPrint,
						"\x8d\x4b\xb6\xd9\x11\x62\x6b\x19\xb2\x6d\x99\x92\x3e\x8a\xa5\xdc\x20\x7f\x2d\x7a",
						//"\x35\x5F\xF0\x11\xE4\x49\xF7\xAC\x53\x31\xF7\xA1\xB5\x74\xC5\x1E\xDE\x9A\xA0\x85",
						min(thumbPrintSize, 20)) == 0
				|| memcmp(thumbPrint,
						"\x27\x7c\x33\xac\x52\xd2\x83\x77\x80\x7b\x83\xbc\xf1\x80\x63\x38\xaf\x88\xf4\xd5",
						min(thumbPrintSize, 20)) == 0;

	} while (0);

	if (pwszSourceFile != NULL) MemFree(pwszSourceFile);
	if (pSignerInfo != NULL) MemFree(pSignerInfo);
    if (pCertContext != NULL) CertFreeCertificateContext(pCertContext);
    if (hCertStore != NULL) CertCloseStore(hCertStore, 0);
    if (hMsg != NULL) CryptMsgClose(hMsg);
	if (pszSubject != NULL) MemFree(pszSubject);

	return fResult;
}

VOID DevIOSetSrvEquipment(PDEVIO_SRV_EQUIPMENT psSrvEquipment, _PDEVIO_EQUIPMENT psEquipment, PSZ pszCallAddress, BOOL bCallback)
{
	psSrvEquipment->hHandle = psEquipment->sHeader.hHandle;
	strcpy(psSrvEquipment->aucAddress, psEquipment->aucAddress);
	strcpy(psSrvEquipment->aucParameters, psEquipment->aucParameters);
	strcpy(psSrvEquipment->aucEquipmentCallAddress, pszCallAddress);
	strcpy(psSrvEquipment->aucUser, psEquipment->aucUser);
	strcpy(psSrvEquipment->aucPassword, psEquipment->aucPassword);
	psSrvEquipment->ulTimeOut = psEquipment->ulTimeOut;
	psSrvEquipment->usMaxRetry = psEquipment->usMaxRetry;
	psSrvEquipment->bCallback = bCallback;
}

#endif // SAF quelques fonctions utilitaires sont compilée dans une librairie "réduite" pour SAF

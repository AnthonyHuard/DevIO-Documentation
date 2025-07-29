//
// NOM DU FICHIER: DevIOModem.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal 
//
//	Gestion des CONNEXIONS / DECONNECTIONS de type modem (Tapi ou Hayes)
//	avec possibilité de sélection d'une 
//	configuration Modem TAPI (Paneaux de configuration Windows) = Modem + Port + Commandes HAYES...
//
//	HKEY_LOCAL_MACHINE\software\microsoft\windows\currentversion\UNIMODEM\devicespecific
//	HKEY_LOCAL_MACHINE\system\CurrentControlSet\enum\root\modem
//  HKEY_LOCAL_MACHINE\system\CurrentControlSet\Control\class\ {....}
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	DevIOApi, DevIOKit, ServNT
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette - E.DECKE - 8/06/06

//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#include <windows.h>	      
#include <tapi.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIO.h"
#include "DevIOKit.h"

#define DEVIO_REGISTRY_MAX_ID_MODEM 9999
#define DEVIO_REGISTRY_PATH_MODEM	"SYSTEM\\CurrentControlSet\\Control\\Class\\{4D36E96D-E325-11CE-BFC1-08002BE10318}"
#define DEVIO_KEY_USER_INIT			"UserInit"

// la chaîne n'initialisation spécifique renseignée sous WINDOWS pour le modem est
// mémorisée dans la registry sous HKEY_LOCAL_MACHINE\system\CurrentControlSet\class\{....}
//
// Cette chaîne (au moins pour les modems CXR !! ) est prise en compte dynamiquement lors de la fonction
//	lineOpen(...).
// 
//
DEVIO_KIT USHORT DevIORegistryModemTapiGetParameters(PSZ pszComAddress, PSZ pszKeyIndex, 
										PDEVIO_MODEM_TAPI_SETUP_REGISTRY psSetup)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
HKEY	hKeyModem = NULL;
DWORD   dwTaille;
BOOL	bParam=FALSE;	
LONG    lRet;
CHAR	szPath[MAX_PATH+1];
CHAR	szData[MAX_PATH+1];
USHORT  usIdModem;
LPVOID	lpMsgBuf;

	if(psSetup)
	{
		// mise à zéro de tout..
		memset(psSetup,0,sizeof(DEVIO_MODEM_TAPI_SETUP_REGISTRY));
	}

	if(pszComAddress && strstr(pszComAddress,"COM") )
	{
		// on précise le modem par son port d'attache...

		// pour tout les modem déclarables sous WINDOWS
		for(usIdModem = 0 ; usIdModem < DEVIO_REGISTRY_MAX_ID_MODEM ; usIdModem++)
		{
			// on recherche une clé derrière le chemin de définition des modems ...
			//
			sprintf(szPath,"%s\\%04u",DEVIO_REGISTRY_PATH_MODEM,usIdModem);

			// recupérer les données dans la registry
			//
			lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

			if(lRet == ERROR_SUCCESS)
			{
				// Initialisation de la taille du buffer.
				dwTaille = sizeof(szData);

				// recup le nom du port COMxx qui gère le modem....
				//
				lRet = RegQueryValueEx(hKeyModem, "AttachedTo", NULL, NULL, szData, &dwTaille);

				// si succes de recup 	
				//
				if (lRet == ERROR_SUCCESS)
				{
					if(_stricmp(szData,pszComAddress) == 0 )
					{
						// ID du modem dans la registry
						if(pszKeyIndex)
							sprintf(pszKeyIndex,"%04u",usIdModem);

						if(psSetup)
						{
							psSetup->bAttachedTo = TRUE ;
							strcpy(psSetup->achAttachedTo,szData);
							psSetup->bKeyIndex = TRUE ;
							sprintf(psSetup->achKeyIndex,"%04u",usIdModem);

						}
						// c'est notre modem recherché
						usErreur = DEVIO_OK ;
						break;
					}
					else
					{
						// c'est pas notre modem sur le port demandé..
						// Fermer la clé.
						RegCloseKey(hKeyModem);
					}
				}
				else
				{
					// pas de paramètres..
					usErreur = DEVIO_BAD_PARAMETERS;

					// c'est pas notre modem sur le port demandé..
					// Fermer la clé.
					RegCloseKey(hKeyModem);
				}

			} // ce modem d'ID xxx n'existe pas...
			else
			{
				FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 
								FORMAT_MESSAGE_IGNORE_INSERTS, NULL, lRet,
								0, // Default language
								(LPTSTR) &lpMsgBuf, 0,  NULL );

				// Process any inserts in lpMsgBuf.
				// ...
				// Free the buffer.
				LocalFree( lpMsgBuf );
			}
		}
	}
	else if(pszKeyIndex)
	{
		// on précise un id Numérique de Modem
		// on recherche une clé derrière le chemin de définition des modems ...
		//
		sprintf(szPath,"%s\\%s",DEVIO_REGISTRY_PATH_MODEM,	pszKeyIndex);

		// recupérer les données dans la registry
		//
		lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

		if(lRet == ERROR_SUCCESS)
		{
			// le modem ID xx existe..
			// Initialisation de la taille du buffer.
			dwTaille = sizeof(szData);

			// recup le nom du port COMxx qui gère le modem....
			//
			lRet = RegQueryValueEx(hKeyModem, "AttachedTo", NULL, NULL, szData, &dwTaille);

			// si succes de recup 	
			//
			if (lRet == ERROR_SUCCESS)
			{
				if(pszComAddress)
				{
					strcpy(pszComAddress,szData);
				}

				if(psSetup)
				{
					psSetup->bAttachedTo = TRUE ;
					strcpy(psSetup->achAttachedTo,szData);
					psSetup->bKeyIndex = TRUE ;
					strcpy(psSetup->achKeyIndex,pszKeyIndex);
				}
			}
			usErreur = DEVIO_OK;
		}
	}

	// on récupère les paramètres intéressant, au cas ou..
	if(!usErreur && psSetup)
	{
		// DCB du port..
		dwTaille = (DWORD)sizeof(psSetup->sDCB) ;
		lRet = RegQueryValueEx(hKeyModem, "DCB", NULL, NULL,
								(PCHAR)&psSetup->sDCB, &dwTaille);
		
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bDCBSetup = TRUE ;
		}
		
		// description du driver du modem
		dwTaille = (DWORD)sizeof(psSetup->achDriverDesc) ;

		lRet = RegQueryValueEx(hKeyModem, "DriverDesc", NULL, NULL,
									(PCHAR)&psSetup->achDriverDesc, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bDriverDesc = TRUE ;
		}
		
		// description de la version du driver du modem
		dwTaille = (DWORD)sizeof(psSetup->achDriverVersion) ;

		lRet = RegQueryValueEx(hKeyModem, "DriverVersion", NULL, NULL,
									(PCHAR)&psSetup->achDriverVersion, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bDriverVersion = TRUE ;
		}

		// nom du modem
		dwTaille = (DWORD)sizeof(psSetup->achFriendlyName) ;

		lRet = RegQueryValueEx(hKeyModem, "FriendlyName", NULL, NULL,
									(PCHAR)&psSetup->achFriendlyName, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bFriendlyName = TRUE ;
		}

		// fichier log
		dwTaille = (DWORD)sizeof(psSetup->achLoggingPath) ;

		lRet = RegQueryValueEx(hKeyModem, "LoggingPath", NULL, NULL,
									(PCHAR)&psSetup->achLoggingPath, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bLoggingPath = TRUE ;
		}

		// constructuer du modem
		dwTaille = (DWORD)sizeof(psSetup->achManufacturer) ;

		lRet = RegQueryValueEx(hKeyModem, "Manufacturer", NULL, NULL,
									(PCHAR)&psSetup->achManufacturer, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bManufacturer = TRUE ;
		}

		// ID de la gamme modem
		dwTaille = (DWORD)sizeof(psSetup->achMatchingDeviceId) ;

		lRet = RegQueryValueEx(hKeyModem, "MatchingDeviceId", NULL, NULL,
									(PCHAR)&psSetup->achMatchingDeviceId, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bMatchingDeviceId = TRUE ;
		}

		// model du matériel
		dwTaille = (DWORD)sizeof(psSetup->achModel) ;

		lRet = RegQueryValueEx(hKeyModem, "Model", NULL, NULL,
									(PCHAR)&psSetup->achModel, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bModel = TRUE ;
		}

		// Distributeur
		dwTaille = (DWORD)sizeof(psSetup->achProviderName) ;

		lRet = RegQueryValueEx(hKeyModem, "ProviderName", NULL, NULL,
									(PCHAR)&psSetup->achProviderName, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bProviderName = TRUE ;
		}

		// Chaîne de reset HAYES
		dwTaille = (DWORD)sizeof(psSetup->achReset) ;

		lRet = RegQueryValueEx(hKeyModem, "Reset", NULL, NULL,
									(PCHAR)&psSetup->achReset, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bReset = TRUE ;
		}

		// Chaîne d'initialisation HAYES
		dwTaille = (DWORD)sizeof(psSetup->achUserInit) ;

		lRet = RegQueryValueEx(hKeyModem, DEVIO_KEY_USER_INIT, NULL, NULL,
									(PCHAR)&psSetup->achUserInit, &dwTaille);
		// ok on a le DCB
		if (lRet == ERROR_SUCCESS  )
		{
			psSetup->bUserInit = TRUE ;
		}
	}

	if(hKeyModem)
	{
		// Fermer la clé.
		RegCloseKey(hKeyModem);

		sprintf(szPath,"%s\\%s\\Settings",DEVIO_REGISTRY_PATH_MODEM,pszKeyIndex);

		// recupérer les données dans la registry propres aux settings
		//
		lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

		if(lRet == ERROR_SUCCESS)
		{
			// Chaîne d'initialisation HAYES
			dwTaille = (DWORD)sizeof(psSetup->sSettings.achTerminator) ;

			lRet = RegQueryValueEx(hKeyModem, "Terminator", NULL, NULL,
										(PCHAR)(psSetup->sSettings.achTerminator), &dwTaille);
			// ok on a le DCB
			if (lRet == ERROR_SUCCESS  )
			{
				psSetup->sSettings.bTerminator = TRUE ;
			}

			// Fermer la clé.
			RegCloseKey(hKeyModem);
		}
		else
		{
			// PB ouverture registry
			usErreur = DEVIO_ERROR_OPEN ;

			FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 
							FORMAT_MESSAGE_IGNORE_INSERTS, NULL, lRet,
							0, // Default language
							(LPTSTR) &lpMsgBuf, 0,  NULL );

			// Process any inserts in lpMsgBuf.
			// ...
			// Free the buffer.
			LocalFree( lpMsgBuf );
		}
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIORegistryModemTapiAllocList(PUSHORT pusNumberOfKeyIndex, 
												 PCHAR *pachKeyIndex)
{
USHORT usErreur = DEVIO_NOT_FOUND;
HKEY	hKeyModem = NULL;
BOOL	bParam=FALSE;	
LONG    lRet;
CHAR	szPath[MAX_PATH+1];
USHORT  usIdModem;

	// par défaut : 0 modems..
	*pusNumberOfKeyIndex = 0 ;
	*pachKeyIndex = NULL;

	// pour tout les modem déclarables sous WINDOWS
	for(usIdModem = 0 ; usIdModem < DEVIO_REGISTRY_MAX_ID_MODEM ; usIdModem++)
	{
		// on recherche une clé derrière le chemin de définition des modems ...
		//
		sprintf(szPath,"%s\\%04u",DEVIO_REGISTRY_PATH_MODEM,usIdModem);

		// recupérer les données dans la registry
		//
		lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

		if(lRet == ERROR_SUCCESS)
		{
			// cet ID existe.. on le stocke dans la liste dynamique...
			if(*pachKeyIndex == NULL)
			{
				*pachKeyIndex = DevIOMemAlloc(DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER);
			}
			else
			{
				*pachKeyIndex = DevIOMemReAlloc(*pachKeyIndex,
						DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER * (*pusNumberOfKeyIndex + 1));
			}

			if(*pachKeyIndex)
			{
				// un modem en plus
				*pusNumberOfKeyIndex += 1 ;
				sprintf(&(*pachKeyIndex[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER * 
												*pusNumberOfKeyIndex]),
												"%u",usIdModem);
			}
		}
		// Fermer la clé.
		RegCloseKey(hKeyModem);
	}

return(usErreur);
}

DEVIO_KIT VOID  DevIORegistryModemTapiFreeList(CHAR achNumericalsIDModems[])
{
	if(achNumericalsIDModems)
		DevIOMemFree(achNumericalsIDModems);
}


DEVIO_KIT USHORT DevIORegistryModemTapiSetUserInit(PSZ pszKeyIndex, PSZ pszCmdHayes, 
												   PSZ pszTerminator)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
HKEY	hKeyModem;
BOOL	bParam=FALSE;	
LONG    lRet;
CHAR	szPath[MAX_PATH+1];
LPVOID	lpMsgBuf;
CHAR	achCmdInit[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];
PCHAR   pcStartCmd,pcEndCmd;

	memset(achCmdInit,0,sizeof(achCmdInit));

	pcStartCmd = pszCmdHayes ;

	// on recherche une clé derrière le chemin de définition des modems ...
	while((pcStartCmd < &pszCmdHayes[strlen(pszCmdHayes)]) && (pcEndCmd = strchr(pcStartCmd,' ')) )
	{
		if( *pcStartCmd == DEVIO_START_ESC_HAYES) 
		{
			// il s'agit de paramètres autres que des commandes HAYES.
			pcStartCmd	= strchr(pcStartCmd,DEVIO_STOP_ESC_HAYES);
			
			if(pcStartCmd)
				pcStartCmd += 1 ; // derrière les paramètres internes
		}
		else
		{
			// un espace dans la chaîne
			*pcEndCmd = 0 ; // marquer la fin de chaîne
			sprintf(&achCmdInit[strlen(achCmdInit)],"%s%s ",pcStartCmd,pszTerminator);
			*pcEndCmd = ' ';
			pcStartCmd = pcEndCmd + 1 ;
		}

		while((pcStartCmd < &pszCmdHayes[strlen(pszCmdHayes)]) && (*pcStartCmd == ' ' )  )
			pcStartCmd += 1 ;

	}

	if(pcStartCmd < &pszCmdHayes[strlen(pszCmdHayes)])
	{
		// c'est la dernière commande qui se termine par le caractère 0
		sprintf(&achCmdInit[strlen(achCmdInit)],"%s%s ",pcStartCmd,pszTerminator);		
	}

	sprintf(szPath,"%s\\%s",DEVIO_REGISTRY_PATH_MODEM,pszKeyIndex);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_SET_VALUE ,  &hKeyModem);

	if(lRet == ERROR_SUCCESS)
	{
		lRet = RegSetValueEx ( hKeyModem, DEVIO_KEY_USER_INIT,  0, REG_SZ, achCmdInit,
								(DWORD)(strlen(achCmdInit)+1));

		if (lRet == ERROR_SUCCESS)
		{
			usErreur = DEVIO_OK ;
		}
		else
		{
			// PB ouverture registry
			usErreur = DEVIO_ERROR_OPEN ;

			FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 
							FORMAT_MESSAGE_IGNORE_INSERTS, NULL, lRet,
							0, // Default language
							(LPTSTR) &lpMsgBuf, 0,  NULL );

			// Process any inserts in lpMsgBuf.
			// ...
			// Free the buffer.
			LocalFree( lpMsgBuf );
		}

		// Fermer la clé.
		RegCloseKey(hKeyModem);
	}
	else
	{
		// PB ouverture registry
		usErreur = DEVIO_ERROR_OPEN ;
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIORegistryModemTapiSetFriendlyName(PSZ pszKeyIndex, PSZ pszFriendlyName)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
HKEY	hKeyModem;
BOOL	bParam=FALSE;	
LONG    lRet;
CHAR	szPath[MAX_PATH+1];

	// on recherche une clé derrière le chemin de définition des modems ...
	sprintf(szPath,"%s\\%s",DEVIO_REGISTRY_PATH_MODEM,pszKeyIndex);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

	if(lRet == ERROR_SUCCESS)
	{
		lRet = RegSetValueEx ( hKeyModem,
						  "FriendlyName",
						  0,
						  REG_SZ,
						  pszFriendlyName,
						  (DWORD)(strlen(pszFriendlyName)+1));

		if (lRet == ERROR_SUCCESS)
		{
			usErreur = DEVIO_OK ;
		}

		// Fermer la clé.
		RegCloseKey(hKeyModem);
	}
	else
	{
		// PB ouverture registry
		usErreur = DEVIO_ERROR_OPEN ;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIORegistryModemTapiSetDCB(PSZ pszKeyIndex, DCB sDCB)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
HKEY	hKeyModem;
BOOL	bParam=FALSE;	
LONG    lRet;
CHAR	szPath[MAX_PATH+1];

	// on recherche une clé derrière le chemin de définition des modems ...
	sprintf(szPath,"%s\\%s",DEVIO_REGISTRY_PATH_MODEM,pszKeyIndex);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,  szPath,  0,  KEY_QUERY_VALUE,  &hKeyModem);

	if(lRet == ERROR_SUCCESS)
	{
		lRet = RegSetValueEx ( hKeyModem,
						  "DCB",
						  0,
						  REG_BINARY,
						  (PCHAR)&sDCB,
						  (DWORD)(sizeof(DCB)));

		if (lRet == ERROR_SUCCESS)
		{
			usErreur = DEVIO_OK ;
		}

		// Fermer la clé.
		RegCloseKey(hKeyModem);
	}
	else
	{
		// PB ouverture registry
		usErreur = DEVIO_ERROR_OPEN ;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOComPortChannelParametersToDCB(_PDEVIO_CHANNEL_PARAMETERS pChannelParameters, DCB * pDCB)
{
	switch ( pChannelParameters->usParity )
	{
		case DEVIO_PARITY_NO:		pDCB->Parity = NOPARITY; break;
		case DEVIO_PARITY_ODD:		pDCB->Parity = ODDPARITY; break;
		case DEVIO_PARITY_EVEN:		pDCB->Parity = EVENPARITY; break;
		case DEVIO_PARITY_MARK:		pDCB->Parity = MARKPARITY; break;
		case DEVIO_PARITY_SPACE:	pDCB->Parity = SPACEPARITY; break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	switch ( pChannelParameters->usStopBits )
	{
		case DEVIO_STOPBITS_1:		pDCB->StopBits = ONESTOPBIT; break;
		case DEVIO_STOPBITS_1_5:	pDCB->StopBits = ONE5STOPBITS; break;
		case DEVIO_STOPBITS_2:		pDCB->StopBits = TWOSTOPBITS; break;
		default :
			return DEVIO_BAD_PARAMETERS;
	}

	pDCB->BaudRate = pChannelParameters->ulSpeed;
	pDCB->fBinary = TRUE;
	pDCB->fParity = TRUE;
	pDCB->fOutxCtsFlow = pChannelParameters->bCtsFlowControl;
	pDCB->fOutxDsrFlow = pChannelParameters->bDsrFlowControl;

	switch ( pChannelParameters->byDtrFlowControl )
	{
		case DEVIO_DTR_CONTROL_DISABLE:		pDCB->fDtrControl = DTR_CONTROL_DISABLE; break;
		case DEVIO_DTR_CONTROL_ENABLE:		pDCB->fDtrControl = DTR_CONTROL_ENABLE; break;
		case DEVIO_DTR_CONTROL_HANDSHAKE:	pDCB->fDtrControl = DTR_CONTROL_HANDSHAKE; break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	pDCB->fDsrSensitivity = pChannelParameters->bDsrSensitivity;

	pDCB->fTXContinueOnXoff = FALSE;

	pDCB->fOutX = pChannelParameters->bOutXonXoff;
	pDCB->fInX = pChannelParameters->bInXonXoff;

	pDCB->fErrorChar = FALSE;
	pDCB->fNull = FALSE;

	switch ( pChannelParameters->byRtsFlowControl)
	{
		case DEVIO_RTS_CONTROL_DISABLE:		pDCB->fRtsControl = RTS_CONTROL_DISABLE; break;
		case DEVIO_RTS_CONTROL_ENABLE:		pDCB->fRtsControl = RTS_CONTROL_ENABLE; break;
		case DEVIO_RTS_CONTROL_HANDSHAKE:	pDCB->fRtsControl = RTS_CONTROL_HANDSHAKE; break;
		case DEVIO_RTS_CONTROL_TOGGLE:		pDCB->fRtsControl = RTS_CONTROL_TOGGLE; break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	pDCB->fAbortOnError = FALSE;

	pDCB->XonLim = pChannelParameters->usXonLimit;
	pDCB->XoffLim = pChannelParameters->usXoffLimit;

	pDCB->ByteSize = (BYTE) pChannelParameters->usData;

	pDCB->XonChar = pChannelParameters->byXonChar;
	pDCB->XoffChar = pChannelParameters->byXoffChar;

	return DEVIO_OK;
}

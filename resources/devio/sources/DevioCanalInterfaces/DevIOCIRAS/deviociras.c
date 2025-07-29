/******************************************************************************/
//
// NOM DU FICHIER: DevIORASCI.C			
//								
//   COMMENTAIRES:				
//
//   Fichier de RASation d'une interface Channel. Fonctionne avec le DBRAS.exe (base Small
//   ou Big ou spécifique= et le Sample API.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      
#include "nsecure.h"
//#include <winsock2.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <ras.h>		// Remote Access Services de WINDOWS !!
#include <raserror.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIORAS.h"

#include "servren.h"

#include "os2like.h"


#define CLE_USER_NAME "-USER"
#define CLE_PASSWORD  "-PWD"
#define CLE_DOMAIN	  "-DOMAIN"	

#define CLE_PROVIDER  "-FAI"

extern int i_G_Ret;

USHORT	G_usPort = 8000;// numero du Port sur lequel on fait un listen accept (par defaut 8000)

#define MAX_ENTREE_POSSIBLES 16 // entrées du phone book possibles si le "multiple entrées" est présicé

extern int DevioPing(PSZ pszAdresse,PSZ pszParameter);
extern VOID fairelemenage(VOID);


extern BOOL SocketConnect(PCHAR achHost,USHORT usPort);
extern DWORD WINAPI ThreadSocketListenAcceptReceive(PUSHORT pusPort);
// struture d'informations globales
typedef struct _DevIoContext{
	UCHAR					aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR					aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT					usChannelNumber;						// indexe du canal dans la base
	BOOL					bEntryMultiple;		// TRUE : indique que l'on recherche plusieurs entrées RAS
	UCHAR					aucChannelAddress[DEVIO_LEN_ADDRESS];
	DEVIO_SRV_CNX			sCnx;			// requête de connexion
																	// pour un même destinataire
	USHORT					usNbConnectSimultanees; // indique le nombre de CNX que l'interface peut gérer 
												// simultanément
	BOOL					bScreen;
	HRASCONN				hRasConnect;
//JR
	BOOL					bInputCnx;
	HANDLE					hThreadInputCnx;
	DWORD					dwThreadInputCnx;
//JR
	//Ajout CF 06/04/06
	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelInit;  // mémorisation des paramètres dinitialisation par défaut

}DEVIO_CONTEXT,PDEVIO_CONTEXT;


DEVIO_CONTEXT DevIoContext;						// context de la RASation.

HANDLE hSemRasCnx = 0;


// ** MODIF 
USHORT usIdCnx = DEVIO_UNSIGNIFIANT; // Id de connexion interne au fonction DEVIO
// **

//JR
//protoype
BOOL	bArret = FALSE;
USHORT	DevIORASChannelDisconnection(USHORT, PDEVIO_SRV_DCNX);
//JR
HANDLE hSemPing;



//JR fin accés au contextes
USHORT PingAccesLibere(VOID)
{
USHORT usErreur =0;

	if(hSemPing)
		DosSemClear(hSemPing);

return(usErreur);
}



//JR accés au contextes
USHORT PingAccesReserve(VOID)
{
USHORT usErreur=0;

	
	if(hSemPing)
		usErreur = DosSemRequest(hSemPing,0xffffffff);
	else
	{
		usErreur = DosCreateSem(CSEM_PUBLIC,&hSemPing,"DEVIOPING");
	}

return(usErreur);
}

//Ajout CF 06/05/06
VOID DevIORasNotifyStatus(USHORT usStatusConnection)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	sSrvStatus.bHeritage = FALSE ;

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle		= DevIoContext.sChannelInit.sChannel.sHeader.hHandle ;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
	strcpy(sSrvStatus.sObjectId.aucName,DevIoContext.sChannelInit.sChannel.sHeader.aucName);
	
	sSrvStatus.sStatus.usChannel = usStatusConnection ;
	//DevIOAnalyserInformations(2,"<%s>             ",DevIOStatus2Text(usStatusConnection) );

	// et faire suivre au serveur
	DevIOReqSend(DevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);

	if( usStatusConnection == DEVIO_DISCONNECTION )
	{
		DevIOReqSend(DevIoContext.aucServerName,DEVIO_RID_UNSOLLICITED_DISCONNECTION,
							&DevIoContext.sCnx,sizeof(DevIoContext.sCnx),
							DEVIO_PRIORITY_MIDLE_LOW);
	}
}






USHORT	DevioRASParameters(PSZ pszEquipmentParameters, // in
						   PSZ pszUserName,      // out
						   PSZ pszPassword,		// out 
						   PSZ pszDomain)	// out
{
USHORT usErreur = DEVIO_OK;
PCHAR  pcParameters;
USHORT usCmpParam=0;

	strcpy(pszUserName,"");
	strcpy(pszPassword,"");
	strcpy(pszDomain,"*");

	if(DevIoContext.bScreen)
	{
		printf("\n Parametres equipement <%s>",pszEquipmentParameters);
	}

	// on recherche le mot cle de type -XXXX associé à CLE_USER_NAME
	if(pcParameters = strstr(pszEquipmentParameters,CLE_USER_NAME))
	{
		// on se place derrière
		pcParameters += strlen(CLE_USER_NAME);
		if(pcParameters < (pszEquipmentParameters + strlen(pszEquipmentParameters)) )
		{
			// on extrait le UserName qui est une chaine
			sscanf(pcParameters,"%s",pszUserName);
			usCmpParam+=1 ;
		}
	}

	// on recherche le mot cle de type -XXXX associé à CLE_PASSWORD
	if(pcParameters = strstr(pszEquipmentParameters,CLE_PASSWORD))
	{
		// on se place derrière
		pcParameters += strlen(CLE_PASSWORD);
		
		if(pcParameters < (pszEquipmentParameters + strlen(pszEquipmentParameters)) )
		{
			// on extrait le UserName qui est une chaine
			sscanf(pcParameters,"%s",pszPassword);
			usCmpParam+=1 ;
		}
	}

		// on recherche le mot cle de type -XXXX associé à CLE_DOMAIN
	if(pcParameters = strstr(pszEquipmentParameters,CLE_DOMAIN))
	{
		// on se place derrière
		pcParameters += strlen(CLE_DOMAIN);
		
		if(pcParameters < (pszEquipmentParameters + strlen(pszEquipmentParameters)) )
		{
			// on extrait le UserName qui est une chaine
			sscanf(pcParameters,"%s",pszDomain);
		}
	}

	if(usCmpParam != 2)
		usErreur = DEVIO_AUTHENTICATION_FAILURE;


	if(DevIoContext.bScreen)
	{
		printf("\n Error %s User <%s> password <%s> domain <%s>",
			DevIOStatus2Text(usErreur),
			pszUserName,pszPassword,pszDomain);
	}

return(usErreur);
}

USHORT	DevioRASProviderParameters(PSZ pszEquipmentParameters, // in
									PSZ pszUserName,      // out
									PSZ pszPassword,		// out 
									PSZ pszDomain)	// out
{
USHORT usErreur = DEVIO_OK;
PCHAR  pcParameters;
USHORT usCmpParam=0;

	strcpy(pszUserName,"");
	strcpy(pszPassword,"");
	strcpy(pszDomain,"*");

	if(DevIoContext.bScreen)
	{
		printf("\n Parametres equipement <%s>",pszEquipmentParameters);
	}

	// on recherche le mot cle de type -XXXX associé à CLE_USER_NAME
	if(pcParameters = strstr(pszEquipmentParameters,CLE_PROVIDER))
	{
		// on se place derrière
		pcParameters += strlen(CLE_PROVIDER);
		if(pcParameters < (pszEquipmentParameters + strlen(pszEquipmentParameters)) )
		{
			// on extrait le UserName qui est une chaine
			sscanf(pcParameters,"%s",pszUserName);
			// on se place derrière
			pcParameters += strlen(pszUserName)+1;
			if(pcParameters < (pszEquipmentParameters + strlen(pszEquipmentParameters)) )
			{
				sscanf(pcParameters,"%s",pszPassword);
			}
			else
			{
				usErreur = DEVIO_AUTHENTICATION_FAILURE;
			}
		}
		else
		{
			usErreur = DEVIO_AUTHENTICATION_FAILURE;
		}
	}
	else
	{
		usErreur = DEVIO_AUTHENTICATION_FAILURE;
	}

	if(DevIoContext.bScreen)
	{
		printf("\n FAI Error %s User <%s> password <%s> domain <%s>",
			DevIOStatus2Text(usErreur),
			pszUserName,pszPassword,pszDomain);
	}

return(usErreur);
}

VOID WINAPI RasDialNotifier(HRASCONN hRasconn,
						 UINT unMsg, 
						RASCONNSTATE RasConnState, 
						DWORD dwError,
						DWORD dwExtendedError)


{
    switch( RasConnState )
    {
        case RASCS_OpenPort:
			 printf ("RASCS_OpenPort "); 
 			 break;
        case RASCS_PortOpened:
			printf ("RASCS_PortOpened "); 
 			 break;
		case RASCS_ConnectDevice:
			printf ("RASCS_ConnectDevice "); 
 			 break;
        case RASCS_DeviceConnected:
			printf ("RASCS_DeviceConnected:");
        	 break;
		case RASCS_AllDevicesConnected:
			printf ("RASCS_AllDevicesConnected "); 
        case RASCS_Authenticate:
			printf ("RASCS_Authenticate "); 
 			 break;
        case RASCS_AuthNotify:
			printf (" RASCS_AuthNotify"); 
 			 break;
        case RASCS_AuthRetry:
			printf ("RASCS_AuthRetry "); 
 			 break;
        case RASCS_AuthCallback:
			printf (" RASCS_AuthCallback"); 
 			 break;        
		case RASCS_AuthChangePassword:
			printf ("RASCS_AuthChangePassword "); 
 			 break;
        case RASCS_AuthProject:
			printf ("RASCS_AuthProject "); 
 			 break;
        case RASCS_AuthLinkSpeed:
			printf ("RASCS_AuthLinkSpeed "); 
 			 break;
        case RASCS_AuthAck: 
			printf ("RASCS_AuthAck "); 
 			 break;
        case RASCS_ReAuthenticate:
			printf (" RASCS_ReAuthenticate"); 
 			 break;
        case RASCS_Authenticated:
			printf ("RASCS_Authenticated "); 
 			 break;
        case RASCS_PrepareForCallback:
			 printf ("RASCS_PrepareForCallback ");    
 			 break;
		case RASCS_WaitForModemReset:
			 printf ("RASCS_WaitForCallback "); 
 			 break;
        case RASCS_WaitForCallback:
			printf ("RASCS_WaitForCallback "); 
 			 break;
        case RASCS_Interactive:
			printf (" RASCS_Interactive"); 
 			 break;        
		case RASCS_RetryAuthentication: 
			printf (" RASCS_RetryAuthentication"); 
 			 break;        
		case RASCS_CallbackSetByCaller: 
			printf ("RASCS_CallbackSetByCaller "); 
 			 break;
        case RASCS_PasswordExpired:
			printf ("RASCS_PasswordExpired: "); 
 			 break;        
		case RASCS_Connected:
			printf ("RASCS_Connected: "); 
			if(hSemRasCnx)
				DosSemClear(hSemRasCnx);
 			 break;
        case RASCS_Disconnected:
			printf ("RASCS_Disconnected: "); 
			if(hSemRasCnx)
				DosSemClear(hSemRasCnx);
 			 break;
        default:
			printf ("RASCS_?? %i: ",RasConnState ); 
			break;
    }
}
USHORT	DevIORASChannelInitialisation(PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit)
{
USHORT usErreur = DEVIO_OK;

	//DevIOAnalyseurSetup(pChannelInit->sChannelParameters);

	// combinatoire entre argument "-D src" et flag "trace" DevIoStudio
//	DevIoContext.bScreen = DevIoContext.bScreen & pChannelInit->sChannelInterface.bScreen;
	DevIoContext.bScreen = pChannelInit->sChannelInterface.bScreen;
	DevIoContext.bScreen = TRUE ;
	DevIoContext.bInputCnx = FALSE;
	DevIoContext.dwThreadInputCnx = 0;
	// initialisation des statuts en retour
	// la carte est le PC, donc jusque la OK
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;
	// en RAS pas de canal...(au sens par exemple d'un port ou d'une socket...
	// donc OK
	pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK;
	
	// l'interface est de type RAS : on vérifie que RAS est OK
	pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;


	if(DevIoContext.bScreen)
	{
		printf("\nRAS Interface	: <%s>",DevIoContext.aucInternalName);	
		printf("\n Data Base		: <%s> ",pChannelInit->pszDataBase);
		
		printf("\nBoard	name		:  <%s> ",pChannelInit->sBoard.sHeader.aucName);
		printf("\n	parameters	:  <%s> ",pChannelInit->sBoard.aucParameters);				
		printf("\n	address		:  <%s> ",pChannelInit->sBoard.aucAddress);	
		printf("\n	type		:  <%s> ",DevIOBoardType2Text(pChannelInit->sBoard.usType));	

		printf("\nInterface:");
		printf("\n	Name,handle,number	:  <%s> - H(%lu) - N(%u) ",
														pChannelInit->sChannelInterface.sHeader.aucName,
														pChannelInit->sChannelInterface.sHeader.hHandle,
														pChannelInit->usInterfaceNumber);
		printf("\n  file	   <%s> ",pChannelInit->sChannelInterface.aucDirFile);
		printf("\n  arguments  <%s> ",pChannelInit->sChannelInterface.aucArguments);
		printf("\n  type	   <%s> ",DevIOLinkType2Text(pChannelInit->sChannelInterface.usType));


		printf("\nChannel:");
		printf("\n	Name,handle,number	:  <%s> - H(%lu) - N(%u) ",
										pChannelInit->sChannel.sHeader.aucName,
										pChannelInit->sChannel.sHeader.hHandle,
										pChannelInit->usChannelNumber);
		printf("\n  arguments			:  <%s> ",pChannelInit->sChannel.aucArguments);
		printf("\n  parameters			:  <%s> ",pChannelInit->sChannel.aucParameters);
		printf("\n  address				:  <%s> ",pChannelInit->sChannel.aucAddress);
		printf("\n  local call address	:  <%s> ",pChannelInit->sChannel.aucCallAddress);
		printf("\n  debug				:  <%u> ",pChannelInit->sChannel.bScreen);
		
		printf("\nDefault Parameters:");
		printf("\n Name, handle		:	<%s> - H(%lu) ",
									pChannelInit->sChannelParameters.sHeader.aucName,
									pChannelInit->sChannelParameters.sHeader.hHandle);
		printf("\n values				:  <%s> ",pChannelInit->sChannelParameters.aucParameters);
		printf("\n speed				:  <%lu> ",pChannelInit->sChannelParameters.ulSpeed);
		printf("\n parity				:  <%u> ",pChannelInit->sChannelParameters.usParity);		
		printf("\n stop bits			:  <%u> ",pChannelInit->sChannelParameters.usStopBits);
		printf("\n data				:  <%u> ",pChannelInit->sChannelParameters.usData);
		printf("\n Inactivity delay	:  <%lu> s ",pChannelInit->sChannelParameters.ulInactivityDetectionDelay);
		printf("\n Timeout session		:  <%lu> s ",pChannelInit->sChannelParameters.ulTimeOutSession);

		
		// JR pour intégrer également l'analyseur de lignes
		// mémoriser la demande de trace écran
		//	DevIoContext.bScreen = pChannelInit->sChannel.bScreen ;

		
		//Ajout CF 06/04/06
		// on mémorise tous les paramètres liés au canal, à l'interface... 
		DevIoContext.sChannelInit = *pChannelInit;


		printf("\n Retour Initialisation Interface <%s> Canal <%s>",
				DevIOStatus2Text(pChannelInit->sHeader.sStatus.usChannelInterface),
				DevIOStatus2Text(pChannelInit->sHeader.sStatus.usChannel));
	}
return(usErreur);
}

BOOL DevIoUserConnected(PSZ pszEquipmentParameters)
{
BOOL bConnect = FALSE;
CHAR szErrorMsg[256];
CHAR szUserName[MAX_PATH+1];
CHAR szPassword[MAX_PATH+1];
CHAR szDomain[MAX_PATH+1];
LPRASENTRYNAME psRasEntryName;
DWORD i,dwCmpByte, dwEntries;
DWORD dwResultat;

	DevioRASParameters(pszEquipmentParameters, // in
							szUserName,      // out
							szPassword,		// out 
							szDomain);		// out


	// on recherche toutes les entrées qui peuvent éventuellement correspondre
	// au système recherché
	// Calling RasEnumEntries to enumerate the phone-book entries    
	// on alloue  par défaut pour une entrée.. sachant qu'en final il peut bien sûr y en avoir plus..
	psRasEntryName = (LPRASENTRYNAME)GlobalAlloc(GPTR, sizeof(RASENTRYNAME));
	// on indique les tailles dispo
	psRasEntryName->dwSize = sizeof(RASENTRYNAME);
	dwCmpByte = sizeof( RASENTRYNAME );

	// on lit les enrées de l'annuaire
	if ((dwResultat = RasEnumEntries(NULL, NULL, psRasEntryName, &dwCmpByte, &dwEntries)) 
		== ERROR_BUFFER_TOO_SMALL)
	{
		// on désalloue pour réallouer en fonction de la taille reçue.
		GlobalFree(psRasEntryName );

		// on réalloue pour la liste complète
		psRasEntryName = (LPRASENTRYNAME)GlobalAlloc(GPTR, dwCmpByte);
		psRasEntryName->dwSize = sizeof(RASENTRYNAME);
	}

	dwResultat = RasEnumEntries(NULL, NULL, psRasEntryName, &dwCmpByte, &dwEntries);

	if (dwResultat != ERROR_SUCCESS)
	{
		RasGetErrorString( (UINT)dwResultat, szErrorMsg, sizeof(szErrorMsg)) ;
		
		if(DevIoContext.bScreen)
			printf("\n RasEnumEntries failed: Error %d %s\n",dwResultat, szErrorMsg);
	}				
	else
	{
		if(DevIoContext.bScreen)
			printf("\n Phone-book entries in the default phone book:");

		for(i=0;i < dwEntries; i++)
		{
			if(DevIoContext.bScreen)
				printf("%s ",psRasEntryName->szEntryName);
		
			if(strstr(psRasEntryName->szEntryName,szUserName) )
			{
				if(DevIoContext.bScreen)
					printf("user <%s> connected !! ) ",szUserName);
				
				bConnect = TRUE ;
				break;

			}

			// passer à l'entrée suivante
			psRasEntryName++;
		}
	}

return(bConnect);
}

BOOL DevIoIPAdresseConnected(PSZ pszEquipmentAddress)
{
PCHAR pcSlach = NULL;
BOOL bConnect = FALSE;
//UCHAR pszCmd[50];
//UCHAR pszParameter[50];
ULONG ulGetTickCount;
INT iError;
//STARTUPINFO si;
//PROCESS_INFORMATION pi;
BOOL	bRetour = FALSE;
//DWORD returnCode;
//HANDLE hThread;
//DWORD  dwIdThread;
//DWORD  dwWaitret;
STR_PING str_ping;


	if(DevIoContext.bScreen)
	{
		printf("\n Connect à l'adresse <%s>", pszEquipmentAddress);
	}

	// Le nom est du type HOSTNAME (avec ou sans /xx.xx.xx.xx derrière)
	
		 if(pcSlach = strstr(pszEquipmentAddress,"/")) 
	{
		// ok format de l'adresse de type NAME/xx.xx.xx.xx (adresse IP placée dans RAS par exemple)
		// Lors d'une connexion sortante, après connexion, en RAS, le nom est
		// connu de la machine (même s'il n'est pas dans le HOST)
		// peut être que le transfert est suite à une connexion sortante (dans ce cas il faut cibler
		// l'adresse IP 
		ulGetTickCount = GetTickCount(); 
		// test sur deux paquest avec 3 secondes de timeout
		//sprintf(pszCmd,"devioping  %s",pcSlach+1);
		//iError = system(pszCmd);
		sprintf(str_ping.pszCmd,"%s",pcSlach+1);
		iError = 3;


		bConnect = SocketConnect(pcSlach+1,G_usPort);
			
	}
		
	if(DevIoContext.bScreen)
	{
		printf("\nConnect à l'adresse <%s> %s %lu  ",pcSlach+1,
												 (bConnect)?"SUCCES":"ECHEC",
												 GetTickCount()- ulGetTickCount);
	
	}

return(bConnect);
}
//JR
DWORD WINAPI DevioAlwaysInputCnx(LPVOID unused)
{
BOOL bConnect;
	while(1)
	{
		Sleep(20000);
		//si la dernière connexion était entrante
		if(DevIoContext.bInputCnx == TRUE)	
		{	
			if(DevIoContext.bScreen)
			{
				printf("\nderniere connexion entrante %s PING",DevIoContext.sCnx.aucEquipmentAddress);
			}
			PingAccesReserve();
			bConnect = DevIoIPAdresseConnected(DevIoContext.sCnx.aucEquipmentAddress);			
			PingAccesLibere();
			//si la connexion entrante n'est plus valide
			if(bConnect == FALSE)
			{
				if(DevIoContext.bScreen)
				{
					printf("\nOn n'est plus connecté à %s",DevIoContext.sCnx.aucEquipmentAddress);
				}
				//on fait une déconnexion non-sollicitée 
				DevIORASChannelDisconnection(DEVIO_RID_UNSOLLICITED_DISCONNECTION,
											 &(DevIoContext.sCnx));
				DevIOReqSend(	DevIoContext.aucServerName,
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									&(DevIoContext.sCnx),
									sizeof(DEVIO_SRV_CNX),
									DEVIO_PRIORITY_HIGHT);
				DevIoContext.bInputCnx = FALSE;
				
			}
			else
			{
				//sinon rien l'interface RAS est occupée
				if(DevIoContext.bScreen)
				{
					printf("\nOn est toujours connecte a %s",DevIoContext.sCnx.aucEquipmentAddress);
				}
			}
		}

	}

	return 0;
}

BOOL bDeconnectAuto;

VOID	DevIORASChannelConnection(PDEVIO_SRV_CNX pCnx)
{
USHORT usErreur = DEVIO_OK;
BOOL	bConnect=FALSE;
DWORD i,dwCmpByte, dwConnections,dwEntries;
DWORD dwResultat;
RASCONN *psRasConnection;
//RASDIALEXTENSIONS sRasDialExtensions;
LPRASENTRYNAME psRasEntryName;
HRASCONN hRasConnect;
RASDIALPARAMS sRasParams;
CHAR szErrorMsg[256];
CHAR szEntryName[RAS_MaxEntryName+1];
BOOL bTemporize;
USHORT usNbEntryPossibles = 0 ;
UCHAR  szListeEntryName[MAX_ENTREE_POSSIBLES][RAS_MaxEntryName+1];
BOOL   bPassword;
DWORD  dwErrGetEntryparam;
CHAR  szCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];
// ** MODIF



//JR
	//si la dernière connexion était entrante
	if(DevIoContext.bInputCnx == TRUE)	
	{	
		if(DevIoContext.bScreen)
		{
			printf("\nderniere connexion entrante %s PING",DevIoContext.sCnx.aucEquipmentAddress);
		}
		PingAccesReserve();
		bConnect = DevIoIPAdresseConnected(DevIoContext.sCnx.aucEquipmentAddress);
		PingAccesLibere();
		//si la connexion entrante n'est plus valide
		if(bConnect == FALSE)
		{
			if(DevIoContext.bScreen)
			{
				printf("\nOn n'est plus connecté à %s",DevIoContext.sCnx.aucEquipmentAddress);
			}
			//on fait une déconnexion non-sollicitée 
			DevIORASChannelDisconnection(DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 &(DevIoContext.sCnx));
			DevIOReqSend(	DevIoContext.aucServerName,
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								&(DevIoContext.sCnx),
								sizeof(DEVIO_SRV_CNX),
								DEVIO_PRIORITY_HIGHT);
			DevIoContext.bInputCnx = FALSE;
			
		}
		else
		{
			//sinon rien l'interface RAS est occupée
			if(DevIoContext.bScreen)
			{
				printf("\nOn est toujours connecte a %s",DevIoContext.sCnx.aucEquipmentAddress);
			}
		}
	}
//JR


	
	//JR on mémorise le nom de l'interface équipement pour lui signifier 
	// sa déconnexion
	memcpy(DevIoContext.sCnx.aucEquipmentInterfaceName,
				pCnx->aucEquipmentInterfaceName,
 				DEVIO_LEN_OBJECT_NAME);




// **
	// A t-on assez de contexte de connexion DEVIO ?
	if(DevIOCnxAlloc(pCnx,&usIdCnx))
	{
//JR	Par défault on indique que l'on aune connnexion sortante
		DevIoContext.bInputCnx = FALSE;
		//on la déclarera entrante si réponse au PING de l'adresse IP
//JR
		 // RAS user : utilisateur déclaré sur le serveur ou le poste
		 // distant. Password de cet utilisateur.
		 // domaine du serveur distant.	
		memset(&sRasParams,0,sizeof(sRasParams));
		sRasParams.dwSize = sizeof(sRasParams);

		strcpy(sRasParams.szUserName,"DevIORAS"); // par défaut DevioRas
		strcpy(sRasParams.szPassword,"DevIORAS");
		strcpy(sRasParams.szDomain,"");			// pas de domaine..

		// a priori OK au départ
		pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		if(DevIoContext.bScreen)
		{
			printf("\nConnection (interface):<%s>):",DevIoContext.aucInternalName);
			printf("\nConnection Parameters	: ");  
			printf("\n	Value(s)		:	<%s> ",pCnx->sChannelParameters.aucParameters);
			printf("\n	Speed			:	<%lu> ",pCnx->sChannelParameters.ulSpeed);
			printf("\n	Parity			:	<%u> ",pCnx->sChannelParameters.usParity);		
			printf("\n	Stop Bits		:	<%u> ",pCnx->sChannelParameters.usStopBits);
			printf("\n	Data			:	<%u> ",pCnx->sChannelParameters.usData);
			printf("\n	Inactivity delay:	<%lu> ",pCnx->sChannelParameters.ulInactivityDetectionDelay);
			printf("\n  Timeout session	:	<%lu> ",pCnx->sChannelParameters.ulTimeOutSession);
			printf("\n	Retry			:	<%u> ",pCnx->usRetryNumber);
			printf("\nEquipment");
			printf("\n	Name			:	<%s> ",pCnx->aucEquipmentName);
			printf("\n	Call address	:   <%s> ",pCnx->aucEquipmentCallAddress);
			printf("\n	Equipment protocol address:	<%s>	 ",pCnx->aucEquipmentAddress);
			printf("\n	parameters		:	<%s>	 ",pCnx->aucEquipmentParameters);
		}	

		// l'équipement est connu par son nom (unique dans le système DevIO et RAS)
		// ou son adresse d'appel (possibilité d'avoir une même entrée RAS pour joindre 
		// plusieurs equipements DEVIO différents, ayant une même entrée ras....
		strcpy (szCallAddress, pCnx->aucEquipmentCallAddress);
		usErreur = DevIOGetICCallAddress (DEVIO_IC_RAS, szCallAddress);
		if(!usErreur)
		{
			// une adresse est précisée : on l'utilise en tant qu'entrée RAS
			if(RAS_MaxEntryName >= strlen(szCallAddress))
				strcpy(szEntryName,szCallAddress);
			else
			{
				// interface RAS OK
				pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				// canal reste déconnecté
				// Modif CF 06/05/06
				DevIORasNotifyStatus(DEVIO_TOO_SMALL);
				pCnx->sHeader.sStatus.usChannel			 = DEVIO_DISCONNECTION; //DEVIO_TOO_SMALL		
				usErreur = DEVIO_TOO_SMALL ;
			}
		}
		else
		{
			// pas d'adresse donc par défaut le nom de l'équipement
			if(RAS_MaxEntryName >= strlen(pCnx->aucEquipmentName))
				strcpy(szEntryName,pCnx->aucEquipmentName);		
			else
			{
				// interface RAS OK
				pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				// canal reste déconnecté
				// Modif CF 06/05/06
				DevIORasNotifyStatus(DEVIO_TOO_SMALL);
				pCnx->sHeader.sStatus.usChannel			 = DEVIO_DISCONNECTION; //DEVIO_TOO_SMALL;		
				usErreur = DEVIO_TOO_SMALL ;
			}
		}

		if(!usErreur)
		{
			if(DevIoContext.bScreen)
			{
				printf("\n => Entry Name <%s>",szEntryName);
			}

			// on regarde les CONNECTIONs actives..
			psRasConnection = (LPRASCONN) GlobalAlloc(GPTR, sizeof(RASCONN));

			psRasConnection->dwSize = sizeof(RASCONN);
			dwCmpByte = sizeof(RASCONN);

			dwResultat = RasEnumConnections(psRasConnection, &dwCmpByte, &dwConnections);
			
			if (dwResultat != 0)
			{
				if(DevIoContext.bScreen)
				{
					RasGetErrorString((UINT)dwResultat, szErrorMsg, sizeof(szErrorMsg)) ;
					
					if(DevIoContext.bScreen)
						printf("\nRasEnumConnections failed: Error = %d %s",dwResultat,szErrorMsg);

					// Pb grave car la fonction est en echec.. pb environnement RAS
					// interface RAS en erreur système
					pCnx->sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
					// canal reste déconnecté
					pCnx->sHeader.sStatus.usChannel			 = DEVIO_DISCONNECTION;		
					// équipement restera déconnecté par le serveur
					// la connexion n'a pas lieu. Libérer le contexte de cette connexion
					DevIOCnxFree(pCnx,usIdCnx);
				}
			}
			else
			{
				// indicateur de CONNECTION pour l'équipement à connecter
				bConnect = FALSE;

				if(DevIoContext.bScreen)
					printf("\nThe following RAS connections are currently active\n");
				
				for (i = 0; i < dwConnections; i++)
				{
					if(DevIoContext.bScreen)
						printf("<%s> ", psRasConnection->szEntryName);

					// on regarde si l'équipement n'est pas déja connecté..		
					if(!DevIoContext.bEntryMultiple)
					{
						// on recherche une égalité stricte
						if(_stricmp(psRasConnection->szEntryName,szEntryName)==0)
						{
							// le système est déjà connecté..
							if(DevIoContext.bScreen)
							{
								printf("\n    Entry Name <%s> deja connectee !",szEntryName);
							}

							// le système est déjà connecté..
							bConnect = TRUE ;
							break;
						}
					}
					else
					{
						// on recherche un connecté qui contient ce nom
						if(strstr(psRasConnection->szEntryName,szEntryName))
						{
							// le système est déjà connecté..
							if(DevIoContext.bScreen)
							{
								printf("\n    Entry Name <%s> deja connectee !",szEntryName);
							}

							bConnect = TRUE ;
							break;
						}
					}

					// informations suivantes
					psRasConnection++;
				}

				
				if(!bConnect)
				{
					// on vérifie si l'adresse IP ne répond pas au cas ou le système serait
					// connnecté en entrant
					PingAccesReserve();
					bConnect = DevIoIPAdresseConnected(pCnx->aucEquipmentAddress);
					PingAccesLibere();
				//	bConnect = DevIoUserConnected(pCnx->aucEquipmentParameters);
//JR				//On indique la connexion entrante au contexte
					if(bConnect == TRUE)
					{
						DevIoContext.bInputCnx = TRUE;
						//on enregistre dans le contexte le pCnx dont l'équipement connecté 
						memcpy(&DevIoContext.sCnx,pCnx,sizeof(DEVIO_SRV_CNX));
						if(!DevIoContext.hThreadInputCnx)
						{
							DevIoContext.hThreadInputCnx = DevIOCreateThread(NULL,
								0, 
								DevioAlwaysInputCnx,
								NULL,						// paramètres du thread
								0,	
								&DevIoContext.dwThreadInputCnx);
						}
						

					}
//JR
				}

				
				if(!bConnect)
				{
					// on vérifie si le numéro n'est pas temporisé suite à des CONNECTIONs
					// infructueuses sucessives et pouvant conduire à un numéro brulé...
					if(!DevIOCnxIsTemporize(szEntryName))
					{
						if(DevIoContext.bEntryMultiple)
						{
							// on recherche toutes les entrées qui peuvent éventuellement correspondre
							// au système recherché
							// Calling RasEnumEntries to enumerate the phone-book entries    
							// on alloue  par défaut pour une entrée.. sachant qu'en final il peut bien sûr y en avoir plus..
							psRasEntryName = (LPRASENTRYNAME)GlobalAlloc(GPTR, sizeof(RASENTRYNAME));
							// on indique les tailles dispo
							psRasEntryName->dwSize = sizeof(RASENTRYNAME);
							dwCmpByte = sizeof( RASENTRYNAME );

							// on lit les enrées de l'annuaire
							if ((dwResultat = RasEnumEntries(NULL, NULL, psRasEntryName, &dwCmpByte, &dwEntries)) 
								== ERROR_BUFFER_TOO_SMALL)
							{
								// on désalloue pour réallouer en fonction de la taille reçue.
								GlobalFree(psRasEntryName );

								// on réalloue pour la liste complète
								psRasEntryName = (LPRASENTRYNAME)GlobalAlloc(GPTR, dwCmpByte);
								psRasEntryName->dwSize = sizeof(RASENTRYNAME);
							}

							dwResultat = RasEnumEntries(NULL, NULL, psRasEntryName, &dwCmpByte, &dwEntries);

							if (dwResultat != ERROR_SUCCESS)
							{
								RasGetErrorString( (UINT)dwResultat, szErrorMsg, sizeof(szErrorMsg)) ;
								
								if(DevIoContext.bScreen)
									printf("\n RasEnumEntries failed: Error %d %s\n",dwResultat, szErrorMsg);
							}				
							else
							{
								if(DevIoContext.bScreen)
									printf("\n Phone-book entries in the default phone book:");

								for(i=0;i < dwEntries; i++)
								{
									if(DevIoContext.bScreen)
										printf("%s ",psRasEntryName->szEntryName);
								
									if(strstr(psRasEntryName->szEntryName,szEntryName) )
									{
										if(DevIoContext.bScreen)
											printf("(ok) ");
										// le nom contient le nom recherche : cette entrée pourra convenir
										// on mémorise
										if(usNbEntryPossibles < MAX_ENTREE_POSSIBLES)
										{
											strcpy(szListeEntryName[usNbEntryPossibles++],
															psRasEntryName->szEntryName);
										}
										else
										{
											break;
										}
									}

									// passer à l'entrée suivante
									psRasEntryName++;
								}
							}
							
						}
						else
						{
							// une seule entrée possible : le destinataire précisé..
							usNbEntryPossibles = 1 ;
						}


						// on se connecte.
						// pas d'extension
						// pas de phone book
						do{
							if(DevIoContext.bScreen)
							{
								printf("\n Nombre de possibilités : %u",usNbEntryPossibles);
							}

							// plusieurs tentative pourront avoir lieu sur les noms contenant ce nom
							// si souhaité
							if(!DevIoContext.bEntryMultiple)
							{
								// une entrée unique est recherchée
								strcpy(sRasParams.szEntryName,szEntryName);						
							}
							else if(usNbEntryPossibles) 
							{
								// on passe à l'entrée suivante qui contient le destinataire.
								strcpy(sRasParams.szEntryName,szListeEntryName[usNbEntryPossibles-1]);

							}
							else
							{
								strcpy(sRasParams.szEntryName,"No Entry");
								usNbEntryPossibles = 0 ; // un tour pour rien..
							}

							if(DevIoContext.bScreen)
							{
								printf("\n    Entry Name <%s> pour connexion !",
												sRasParams.szEntryName);
							}

							if(usNbEntryPossibles)
							{
								// récuper les caractéristiques pour l'équipement en terme de user...
								// si as trouvé, paramètres par défaut user=password="DevIORAS"

								//ED le 17/12/2003 : on relit dans l'annuaire le nom utilisateur et le mot de passe
								// par défaut, on prend le compte spécifié en paramétrage
								dwErrGetEntryparam = RasGetEntryDialParams(NULL,&sRasParams,&bPassword);

								if(dwErrGetEntryparam)
								{
									if(DevIoContext.bScreen)
										{
										printf("\n Erreur %d d'accès au répertoire RAS",
											dwErrGetEntryparam);
										}

									// priorité aux paramètres FAI
									dwErrGetEntryparam = (DWORD)DevioRASProviderParameters(
												pCnx->aucEquipmentParameters, // in
												sRasParams.szUserName,      // out
												sRasParams.szPassword,		// out 
												sRasParams.szDomain);		// out
									
									if(dwErrGetEntryparam)
									{
										if(DevIoContext.bScreen)
											{
											printf("\n pas de FAI");
											}

										// paramètres des serveurs FTP, HTTP...
										DevioRASParameters(pCnx->aucEquipmentParameters, // in
												sRasParams.szUserName,      // out
												sRasParams.szPassword,		// out 
												sRasParams.szDomain);		// out
								
									}	
								}
								else if(strcmp(sRasParams.szPassword,"") == 0)
								{
									if(DevIoContext.bScreen)
										{
										printf("\n Lancé en service car pas de password!!");
										}

									// on est lancé en service
									// priorité aux paramètres FAI
									dwErrGetEntryparam = (DWORD)DevioRASProviderParameters(
												pCnx->aucEquipmentParameters, // in
												sRasParams.szUserName,      // out
												sRasParams.szPassword,		// out 
												sRasParams.szDomain);		// out
									
									if(dwErrGetEntryparam)
									{
										if(DevIoContext.bScreen)
											{
											printf("\n pas de FAI");
											}
										
										// paramètres des serveurs FTP, HTTP...
										DevioRASParameters(pCnx->aucEquipmentParameters, // in
												sRasParams.szUserName,      // out
												sRasParams.szPassword,		// out 
												sRasParams.szDomain);		// out
									}
								}

								if(!bPassword)
								{
									if(DevIoContext.bScreen)
									{
									printf("\n Pas de password sauvegardé dans l'anuaire !!");
									}
								}

								if(DevIoContext.bScreen)
									printf("\n User <%s> password <%s> domain <%s>",
										sRasParams.szUserName,sRasParams.szPassword,
										sRasParams.szDomain);


								hRasConnect = NULL; 
								
								// par défaut
								strcpy(szErrorMsg,"process connection !");
								// synchro avec le notifier
								//if(hSemRasCnx)
								//	usErreur = DosSemSet(hSemRasCnx);

								// pas de fonction de notification
								//dwResultat = RasDial( NULL, NULL, &sRasParams,1,RasDialNotifier, &hRasConnect );
								dwResultat = RasDial( NULL, NULL, &sRasParams,0,NULL, &hRasConnect );

								if(DevIoContext.bScreen)
								{
									RasGetErrorString( (UINT)dwResultat, szErrorMsg, sizeof(szErrorMsg)) ;
									if(DevIoContext.bScreen)
										printf("\n Dial (%u) <%s> H<%lu>",dwResultat,szErrorMsg, (unsigned long)hRasConnect);
									}

								if(dwResultat == DEVIO_OK)
								{		
									// la connexion est en cours..elle sera signifié par la fonction
									// notifier..
								//	if(hSemRasCnx)
								//		usErreur = DosSemRequest(hSemRasCnx,120000);

								//	if(!usErreur)
								//	{
//JR pour arreter la connexion 
									DevIoContext.bInputCnx = FALSE;
									//on enregistre dans le contexte le pCnx dont l'équipement connecté 
									memcpy(&DevIoContext.sCnx,pCnx,sizeof(DEVIO_SRV_CNX));
//JR FIN
										// interface RAS OK
										pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
										// canal est connecté
										pCnx->sHeader.sStatus.usChannel			 = DEVIO_CONNECTION;		
										// équipement sera connecté par le serveur

										// on indique à l'API DEVIO le succés afin de déclencher les éventuelles
										// surveillance de session et inactivité.
										DevIOCnxSuccess(pCnx,usIdCnx,hRasConnect);

										// @@ED le 30/10/2003 : pour raccrocher sur arrêt du programme, en global 
										DevIoContext.hRasConnect = hRasConnect;

										if(DevIoContext.bScreen)
											printf("\n Connexion de %s",sRasParams.szEntryName);

								/*	}
									else
									{
										// raccrocher pour être sur de l'arret connexion
										if(hRasConnect)
											dwResultat=RasHangUp(hRasConnect);

										pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		
										// retourner l'erreur et connaitre si le numéros doit être temporisée
										// au sens que l'on donne aux erreurs RAS
										pCnx->sHeader.sStatus.usChannel = DevIORasError2Status(dwResultat,
																							&bTemporize) ;
										// équipement sera déconnecté par le serveur
										if(bTemporize)
										{
											// Il faut temporiser le prochain appel si on veut éviter les numéros
											// brulès dans le modem...
											DevIOCnxSetTemporize(szEntryName);
										}

										// la connexion n'a pas lieu. Libérer le contexte de cette connexion
										DevIOCnxFree(pCnx,);
									}*/
								}
								else
								{
									if(hRasConnect)
									{
										// 
										RasHangUp(hRasConnect);
									}
										
									// interface RAS NOK
									pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

									// retourner l'erreur et connaitre si le numéros doit être temporisée
									// au sens que l'on donne aux erreurs RAS
									// Modif CF 06/05/06
									DevIORasNotifyStatus(DevIORasError2Status(dwResultat,&bTemporize));

									if(DevIoContext.bScreen)
										printf("\n erreur de connexion %s",	DevIOStatus2Text(DevIORasError2Status(dwResultat,&bTemporize)) );

									pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

									// équipement sera déconnecté par le serveur

									if(bTemporize)
									{
										if(DevIoContext.bScreen)
											printf("\n Mise en temporisation de %s",
																sRasParams.szEntryName);

										// Il faut temporiser le prochain appel si on veut éviter les numéros
										// brulès dans le modem...
										DevIOCnxSetTemporize(szEntryName);
									}

									// la connexion n'a pas lieu. Libérer le contexte de cette connexion
									DevIOCnxFree(pCnx,usIdCnx);

/*									if(DevIoContext.bScreen)
										printf("\n erreur de connexion %s",
															DevIOStatus2Text(pCnx->sHeader.sStatus.usChannel) );
*/
								}
							
								usNbEntryPossibles -= 1 ; // une possibilité en moins							
							}
							else
							{
								// la connexion n'a pas lieu. Libérer le contexte de cette connexion
								DevIOCnxFree(pCnx,usIdCnx);
							}

						}while((pCnx->sHeader.sStatus.usChannel != DEVIO_CONNECTION ) &&
							   !bTemporize &&  usNbEntryPossibles);
					}
					else
					{
						if(DevIoContext.bScreen)
						{
							printf("\n    Entry Name <%s> temporisee !",szEntryName);
						}

						// numéro temporisé
						// interface RAS OK
						pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
						// canal reste déconnecté
						pCnx->sHeader.sStatus.usChannel			 = DEVIO_TEMPORIZE;		
						// équipement sera connecté par le serveur
						// la connexion n'a pas lieu. Libérer le contexte de cette connexion
						DevIOCnxFree(pCnx,usIdCnx);

					}
				}
				else
				{
					if(DevIoContext.bScreen)
					{
						printf("\n Système en ligne !");
					}

					// équipement déjà connecté
					pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
					// canal reste déconnecté
					pCnx->sHeader.sStatus.usChannel			 = DEVIO_CONNECTION;	
					
					// on indique à l'API DEVIO le succés afin de déclencher les éventuelles
					// surveillance de session et inactivité.
					DevIOCnxSuccess(pCnx,usIdCnx,NULL);

				}
			}
		}
		else
		{
			// la connexion n'a pas lieu. Libérer le contexte de cette connexion
			DevIOCnxFree(pCnx,usIdCnx);

		}
	}
	else
	{
		if(DevIoContext.bScreen)
		{
			printf("\n Pas assez de contextes de connexion !");
		}

		// indisponible pour cette demande.. le serveur passera à l'interface suivante
		pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
	}
}

VOID DevIORASChannelAllDisconnection(VOID)
{
//DWORD i,dwCmpByte, dwConnections;
DWORD dwResultat;
//RASCONN *psRasConnection;
RASCONNSTATUS RasConnectStatus;


	memset(&RasConnectStatus,0,sizeof(RASCONNSTATUS));
	RasConnectStatus.dwSize = sizeof(RASCONNSTATUS);

	if(DevIoContext.bScreen)
		printf("\nDisconnect all...\n");
/*
	// on regarde les CONNECTIONs actives..
	psRasConnection = (LPRASCONN) GlobalAlloc(GPTR, sizeof(RASCONN));

	psRasConnection->dwSize = sizeof(RASCONN);
	dwCmpByte = sizeof(RASCONN);

	dwResultat = RasEnumConnections(psRasConnection, &dwCmpByte, &dwConnections);

	for (i = 0; i < dwConnections; i++)
	{
		if(DevIoContext.bScreen)
			printf("\nEntry name: %s\n", psRasConnection->szEntryName);
		// le système est connecté..
		// on le déconnecte
		dwResultat=RasHangUp(psRasConnection->hrasconn);
	}
*/
	if(DevIoContext.hRasConnect)
	{
	// 
		RasHangUp(DevIoContext.hRasConnect);
		do{
			dwResultat = RasGetConnectStatus(DevIoContext.hRasConnect,&RasConnectStatus);
			Sleep(1000);
			
			
		}while(dwResultat != ERROR_INVALID_HANDLE);

	}
}


USHORT	DevIORASChannelDisconnection(USHORT usRid, PDEVIO_SRV_DCNX pDcnx)
{
_DEVIO_STATUS	sDevIOStatus;
USHORT usErreur = DEVIO_OK;
DWORD i,dwCmpByte, dwConnections;
DWORD dwResultat;
RASCONN *psRasConnection;
CHAR szErrorMsg[256];
CHAR szEntryName[RAS_MaxEntryName];
CHAR  szCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];


	switch(usRid)
	{
		case DEVIO_RID_DISCONNECTION :
			if(DevIoContext.bScreen)			
				printf("\n\n Deconnection de <%s> sur demande ",pDcnx->aucEquipmentName);

			pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
			break;
		
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
			if(DevIoContext.bScreen)			
				printf("\n\n Deconnection de <%s> <%u> sur erreur <%s> ",
						pDcnx->aucEquipmentName,pDcnx->sHeader.usIdCnx,
						DevIOStatus2Text(pDcnx->sHeader.sStatus.usChannel));


			// dans ce cas , le status du canal a été positionné par l'API DEVIO 
			// (temps session , inactivité)..
			break;
	}

	// libérer le contexte de cette connexion
	DevIOCnxFree(pDcnx,DEVIO_UNSIGNIFIANT);

	// l'équipement est connu par son nom (unique dans le système DevIO et RAS)
	// ou son adresse d'appel (possibilité d'avoir une même entrée RAS pour joindre 
	// plusieurs equipements DEVIO différents, ayant une même entrée ras....
	strcpy (szCallAddress, pDcnx->aucEquipmentCallAddress);
	usErreur = DevIOGetICCallAddress (DEVIO_IC_RAS, szCallAddress);
	if(!usErreur)
	{
		// une adresse est précisée : on l'utilise en tant qu'entrée RAS
		if(RAS_MaxEntryName >= strlen(szCallAddress))
			strcpy(szEntryName,szCallAddress);
		else
		{
			// interface RAS OK
			pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
			// canal reste déconnecté
			pDcnx->sHeader.sStatus.usChannel			 = DEVIO_TOO_SMALL;		
			usErreur = DEVIO_TOO_SMALL ;
		}
	}
	else
	{
		// pas d'adresse donc par défaut le nom de l'équipement
		if(RAS_MaxEntryName >= strlen(pDcnx->aucEquipmentName))
			strcpy(szEntryName,pDcnx->aucEquipmentName);		
		else
		{
			// interface RAS OK
			pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
			// canal reste déconnecté
			pDcnx->sHeader.sStatus.usChannel			 = DEVIO_TOO_SMALL;		
			usErreur = DEVIO_TOO_SMALL ;
		}
	}

	if(!usErreur)
	{
		dwCmpByte = sizeof(RASCONN);
		do{
			// on regarde les CONNECTIONs actives..
			psRasConnection = (LPRASCONN) GlobalAlloc(GPTR, dwCmpByte);

			psRasConnection->dwSize = sizeof(RASCONN);
			
			if(DevIoContext.bScreen)
			{
				printf("\n nombre d'octets d'alloues pour psRasConnection: %d ",dwCmpByte);
			}
			dwResultat = RasEnumConnections(psRasConnection, &dwCmpByte, &dwConnections);
			
			if (dwResultat != 0)
			{
				if(DevIoContext.bScreen)
				{
					printf("\n RasEnumConnnection a besoin de : %d octets",dwCmpByte);
					RasGetErrorString((UINT)dwResultat, szErrorMsg, sizeof(szErrorMsg)) ;
					printf("\nRasEnumConnections failed: Error = %d %s",dwResultat,szErrorMsg);
				}
				GlobalFree((HGLOBAL) psRasConnection);
				
				// Pb grave car la fonction est en echec.. pb environnement RAS
				// interface RAS en erreur système
				//pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
				// canal est considéré comme déconnecté sur erreur ou non
				// équipement sera déconnecté par le serveur
			}
		}while(dwResultat != 0);

		if(dwResultat == 0)
		{
			if(DevIoContext.bScreen)
					printf("\nThe %d following RAS connections are currently active\n\n", dwConnections);
			
			for (i = 0; i < dwConnections; i++)
			{
				if(DevIoContext.bScreen)
					printf("\nEntry name: %s\n", psRasConnection->szEntryName);
				// on regarde si l'équipement n'est pas déja connecté..	
				// on regarde si l'équipement n'est pas déja connecté..		
				if(!DevIoContext.bEntryMultiple)
				{
					// on recherche une égalité stricte
					if(_stricmp(psRasConnection->szEntryName,szEntryName)==0)
					{
						// le système est connecté..
						// on le déconnecte
						dwResultat=RasHangUp(psRasConnection->hrasconn);
						DevIoContext.hRasConnect = NULL ;
						break;
					}
				}
				else
				{
					// on recherche un connecté qui contient ce nom
					if(strstr(psRasConnection->szEntryName,szEntryName))
					{
						// le système est connecté..
						// on le déconnecte
						dwResultat=RasHangUp(psRasConnection->hrasconn);
						break;
					}
				}
				// passer à la connexion active RAS suivante
				psRasConnection++;
			}
			GlobalFree((HGLOBAL) psRasConnection);

			// le système était connecté ou non : dans tous les cas à ce stade il est
			// déconnecté ..
			pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
			// équipement sera déconnecté par le serveur
			// JR 300603 si la demande de déconnexion provient du serveur

			// si elle est interne à RAS (ex timeout activity) il faut signifier 
			// à l'interface équipement que le canal est déconnecté.

			// Dans tous les cas on fait ce dernier traitement pour etre sur que 
			// équipement soit déconnecté.
			if(DevIoContext.bScreen)
				printf("\n!Channel Interface send status of Channel: %d\n",
						pDcnx->sHeader.sStatus.usChannel);

				// Indiquer les changement de statut au protocoles.
			sDevIOStatus.usChannel = pDcnx->sHeader.sStatus.usChannel;
			sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!

			// c'est le status du channel, les données sont l'(les) adresse(s) 
			// équipement(s)  
			
			usErreur = DevIOLnkEvent(DevIoContext.sCnx.aucEquipmentInterfaceName,
									 pDcnx->sChannel.aucAddress,
									 pDcnx->aucEquipmentCallAddress,
									(ULONG)0,	
									NULL,		
									0L, // ulFlagControl : non utilisé
									sDevIOStatus);



		}
	}

return(usErreur);
}

VOID DevIOSend(USHORT usRid, PDEVIO_SRV_SEND pSend)
{
ULONG ulCmp;
	
	if(DevIoContext.bScreen)			
	{
		// on demande d'émettre des données sur un canal géré par l'interface
		// en réalité sur RAS on n'emet pas car l'interfce équipeemnt fait du TCP/IP
		// cette émission n'est faite que pour signaler de l'activité
		// en émission réception sur le canal (timeout activity)

		printf("\n\n Emission <%s>:",DevIoContext.aucInternalName);	
		printf("\n Canal	  <%s>:",pSend->aucChannelAddress);
		printf("\n Nombre d'octets à emettre <%lu>:",pSend->ulNumberOfByte);	
		printf("\n Octets à emettre :");	

		for(ulCmp = 0 ; ulCmp < pSend->ulNumberOfByte ; ulCmp++)
		{
			printf("[%c=%02x] ",pSend->abyFrame[ulCmp],pSend->abyFrame[ulCmp]);
		}
		
		printf("\n");
	}

	// indiquer de l'activité
	DevIOChannelActivitySuccess(NULL,usIdCnx);

	// on simule que le nombre demandé a été émis.
	pSend->ulNumberOfByteSend = pSend->ulNumberOfByte ;

	// on simule une emission en succès
	pSend->sStatus.usChannel = DEVIO_OK ;
}



VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : RAS pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		_DEVIO_VERSION sDevIOVersion;			// information sur le serveur
		DWORD	dwThreadID;	// ID du thread du listen accept.
		HANDLE  hThread;	// Handle du thread du listan accept
		

		// Lire la version de DEVIO
		DevIOGetVersion(&sDevIOVersion);

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		// par défaut interface pour une connexion simultanée
		DevIoContext.usNbConnectSimultanees = 1 ;

		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucServerName,Argv[usCmp+1]);

				usCmp += 1 ;

			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(DevIoContext.aucInternalName,DevIoContext.aucServerName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				DevIoContext.hHandle,atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				DevIoContext.usChannelNumber,atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NB_CNX")==0)
			{
				// les interfaces canaux peuvent gérer plusieurs connexions simultanément
				DevIoContext.usNbConnectSimultanees = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-ENTRY_MULTIPLE")==0)
			{
				// les distants peuvent avoir pluieurs entrées dans l'annuaire
				// l'interafce recherchera si le nom d'appel est contenu dans les noms de la listes
				// ex "MonDistant" sera associé aux entrées "MonDistant", "xxMonDistant", "MonDistant2"..
				DevIoContext.bEntryMultiple = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-TEMPORIZE")==0)
			{
				// les canaux reçoivent en argument la valeur souhaitée pour la temporisation des
				// numérotations sur erreur, pour éviter les numéros brulés. 
				DevIOCnxSetTimeTemporize( atol(Argv[usCmp+1]));
				usCmp += 1 ;
			}
			
			// JR pour intégrer également l'analyseur de lignes
		/*	if(stricmp(Argv[usCmp],"-D")==0)
			{
				if(stricmp(Argv[usCmp+1],"Scr")==0)
				{
					// mémoriser la demande de trace écran
					DevIoContext.bScreen = TRUE ;
				}
				else
				{
					// l'analyseur ne peut être que du type TX Rx puisse que l'on gère pas les signaux
					DevIOAnalyserSet(Argv[usCmp+1],pszVersion);
				}
				usCmp += 1 ;
			}*/

		usCmp += 1 ;	
		}

 		printf("\n Interface Channel <%s> - H(%lu) - N(%u) DevIOOpen %s",
					DevIoContext.aucInternalName,DevIoContext.hHandle,DevIoContext.usChannelNumber,
					DevIOStatus2Text(usError));

		if(!usError)
		{
			// on alloue les contextes de connexion DEVIO pour N connexions simultanées
			usError = DevIOCnxAllocContext(DevIoContext.usNbConnectSimultanees);

			if(!usError)
			{
				usError = DosCreateSem(CSEM_PUBLIC,&hSemRasCnx,"RASCNX"); 

				if(!usError)
				{
					//JR ajout d'un thread qui fait un listen en permanance sur un PORT
					hThread = DevIOCreateThread(NULL,
									0, 
									ThreadSocketListenAcceptReceive,
									&G_usPort, // paramètres du thread
									0,&dwThreadID);
					do{
						// on est déclarer dans le systeme DEVIO
						// on se place à l'écoute de demandes issues du serveur
						usError = DevIOReqWait(DevIoContext.aucInternalName,
												pszSource,&usRid,&usLength,&usPriority,&ulId,
												DEVIO_REQUEST_WAIT);
						if(usError == DEVIO_OK)
						{
							// on alloue la taille
							pRequest = DevIOMemAlloc((ULONG)usLength);

							if(pRequest)
							{
								// une requête reçue: on la lit
								usError = DevIOReqReceiveId(DevIoContext.aucInternalName,
																	pszSource,&usRid,pRequest,
																	&usLength,&usPriority,ulId);
							
								if(!usError)
								{
									// on traite la demande.
									switch(usRid)
									{
									case DEVIO_RID_INIT_INTERFACE_CHANNEL :
										// initialisation du canal
										DevIORASChannelInitialisation(pRequest);
										break;
									case DEVIO_RID_CONNECTION :
										// conexion du canal
										DevIORASChannelConnection(pRequest);
										break;
									
									case DEVIO_RID_DISCONNECTION :
										// déCONNECTION du canal
										DevIORASChannelDisconnection(usRid, pRequest);
										DevIoContext.bInputCnx = FALSE;
										break ;

									case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
										// déCONNECTION du canal, non sollicitée, sur temps session ou inactivité
										// par exemple
										DevIORASChannelDisconnection(usRid, pRequest);
										DevIoContext.bInputCnx = FALSE;
										break ;

									case DEVIO_RID_SEND_WITH_NO_ACK :
										// demande d'émission de données
										DevIOSend(usRid,pRequest);
										break;

									case DEVIO_RID_SEND_WITH_ACK :
										// demande d'émission de données
										DevIOSend(usRid,pRequest);
										// avec acquittement
										DevIOReqSend(pszSource,	usRid,pRequest,usLength,usPriority);
										break;

									case DEVIO_RID_IOCTRL :
										// pour le futur
										break ;

									case DEVIO_RID_STOP :
										// arret de DevIO
										usError = DEVIO_WAIT_INIT;
										bArret = TRUE;
										// on raccroche tout..
										DevIORASChannelAllDisconnection();
										//on fait une déconnexion non-sollicitée 
										/*DevIORASChannelDisconnection(
														 DEVIO_RID_DISCONNECTION,
														 &(DevIoContext.sCnx));*/
										
										break;

									default :
										// la demande est inconnue : on signale l'erreur dans le statut

										break;
									}

									// On émet le compte rendu en retournant la requête complète
									DevIOReqSend(DevIoContext.aucServerName,
														usRid,pRequest,usLength,usPriority);
								}
								
								DevIOMemFree(pRequest);
							}
						}

					}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));
				}
			}

			// on se désenregistre de DEVIO.
			DevIOCnxFreeContext(); // libération des N contexte de connexions simultanées.

			DevIOClose();

		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : IE Simul TCP							*
 *   Nom du fichier                : DevIOIESimulTCP.c                      *
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 09/02/04                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/04     |   0.00  |  SM    | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 * | Date         | Ver.Rev | Verificateur				                  | *
 * |--------------|---------|---------------------------------------------| *
 * | 00/00/00     |   0.00  |  ED                                     	  | *
 * |              |         |                                             | *
 ****E5**********************************************************************
 *                                                                          *
 * Liste des fonctions du fichier :                                         *
 *                                                                          *
 ****E6**********************************************************************/


/****************************************************************************
 *                    Liste des Includes                                    *
 ****************************************************************************/
#define _DEVIO_API_

#include <windows.h>
#include <io.h>
// include C
#include <string.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>
#include <process.h>
#include <time.h>
#include <stdlib.h>
#include <winbase.h> 
#include <string.h>
#include <malloc.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys\timeb.h>
// include 
#include <servren.h>
#include <serv.h>
#include <lnk.h>
#include <apitr.h>

#include <sql.h>
#include <sqlext.h>

// include Devio
#include "DevIOCreateThread.h"
#include <Devio.h>
#include <DevioKit.h>
#include "DevioNetIP.h"

#include "DevIOIESimulTCP.h"

 /****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/

DEVIO_CONTEXT	G_sDevIoContext;
UCHAR			G_szEmptyString[70];

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/
//----------------------------------------------------------------------------
//    FONCTION :
//       SicamCallbackRecv()
//
//    DESCRIPTION :
//       Réception de données
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
VOID SicamCallbackRecv( S_RECEIVE sRecv ) 
{
USHORT					usErreur;
//DEVIO_SRV_STATUS		sSrvStatus;
PDEVIO_SRV_READWRITE	psReqRead;

USHORT					usCmp;
//JR
CHAR			aucMsgSend[2*MAX_PATH];
CHAR			aucMsgObject[2*MAX_PATH];
PDEVIO_SRV_WRITE pReqWrite;

	if( sRecv.pbyData != NULL )
	{
		if( G_sDevIoContext.bScreen )
		{
			USHORT usCmp;

			pReqWrite = (PDEVIO_SRV_READWRITE)sRecv.pbyData;

			//DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE, sRecv.pbyData, sRecv.usByteNumber, NULL_SIGNALS);
			DevIOAnalyserInformations( 2, "%s", G_szEmptyString );
			DevIOAnalyserInformations( 2, "RX   : Réception d'une lecture non sollicitée" );


	
			memset(aucMsgSend,0,MAX_PATH);
			sprintf(aucMsgSend,"<- RECEIVE AT EQUIPMENT [%s]: ",pReqWrite->aucEquipmentAddress);
			for(usCmp =0; usCmp < pReqWrite->usNumberOfData ;usCmp++)
			{
			
			
				sprintf(aucMsgObject,"ADDRESS [%s] VALUE [%s] ",
						pReqWrite->sObject[usCmp].aucAddress , 
						DevIOValue2Text(pReqWrite->sObject[usCmp].usType,pReqWrite->sObject[usCmp].sValue));  
				strcat(aucMsgSend,aucMsgObject);
			}
		
			DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE, (PCHAR)aucMsgSend, (USHORT)strlen(aucMsgSend), NULL_SIGNALS);





		}

		psReqRead = (PDEVIO_SRV_READWRITE)sRecv.pbyData;
		for( usCmp=0; usCmp<psReqRead->usNumberOfData; usCmp++ )
			psReqRead->sObject[usCmp].usState = DEVIO_OK;
		usErreur = DevIOReqSend(G_sDevIoContext.aucServerName,DEVIO_RID_UNSOLLICITED_READ,psReqRead,sRecv.usByteNumber,
							DEVIO_PRIORITY_MIDLE_HIGHT);
	}
	else
	{
		switch( sRecv.usStatus )
		{
		case DEVIO_EQUIPMENT_CONNECTION:
			if(G_sDevIoContext.bScreen)
			{
				DevIOAnalyserInformations( 0, "%s", G_szEmptyString );
				DevIOAnalyserInformations( 0, "INFO : Equipement connecté" );
				DevIOAnalyserMsg( G_szEmptyString );
				DevIOAnalyserMsg( DevIOStatus2Text(sRecv.usStatus) );
			}
			break;
		
		case DEVIO_EQUIPMENT_DISCONNECTION:
			if(G_sDevIoContext.bScreen)
			{
				DevIOAnalyserInformations( 0, "%s", G_szEmptyString );
				DevIOAnalyserInformations( 0, "INFO : Equipement déconnecté" );
				DevIOAnalyserMsg( G_szEmptyString );
				DevIOAnalyserMsg( DevIOStatus2Text( sRecv.usStatus) );
			}
			break;

		default:
			break;
		}

		// identité de l'objet pour le serveur
		/*memset(&sSrvStatus,0,sizeof(sSrvStatus));
		sSrvStatus.sObjectId.hObjectHandle = G_sDevIoContext.hHandle;
		sSrvStatus.sObjectId.usObjectType = DEVIO_EQUIPMENT_INTERFACE;
		strcpy(sSrvStatus.aucEquipmentInterfaceName, G_sDevIoContext.aucInternalName );
		sSrvStatus.sStatus.usEquipment = sRecv.usStatus;

		// et faire suivre au serveur
		DevIOReqSend(G_sDevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
								DEVIO_PRIORITY_MIDLE_LOW);*/
	}
}

/****************************************************************************
 *									INIT									*
 ****************************************************************************/
USHORT	DevIOInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT	usErreur = DEVIO_OK;

	printf("\n\n Initialisation <%s>",G_sDevIoContext.aucInternalName);	
	printf("\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	printf("\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	printf("\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	printf("\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucArguments);

	G_sDevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;

	// Déclaration de la fonction de reception de traitement des données
	DevIOMobusDeclare( (PMODBUS_RECV_CALLBACK)SicamCallbackRecv );

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	if(G_sDevIoContext.bScreen)
	{
		DevIOAnalyserSet(DEVIO_ANALYSER_TXRX, IE_VERSION);
		strcpy( G_szEmptyString, "                                                                      " );
		DevIOAnalyserInformations( 0, "INFO : Inititialisation OK");
		DevIOAnalyserInformations( 1, "TX   : ");
		DevIOAnalyserInformations( 2, "RX   : ");
		DevIOAnalyserMsg( DevIOStatus2Text(pInit->sHeader.sStatus.usEquipmentInterface) );
	}

return(usErreur);
}


/****************************************************************************
 *							Le SRV se met en listen							*
 ****************************************************************************/
VOID AutomaticConnection(VOID)
{
S_SERVER		sServer;
USHORT			usErreur = DEVIO_OK ;

	sServer.usPort = G_sDevIoContext.usPort;
	sServer.usMaxCnxNb = DEVIO_UNSIGNIFIANT_S;
	if(G_sDevIoContext.bScreen)
	{
		DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
		DevIOAnalyserInformations( 0, "INFO : Démarrage du serveur TCP/IP port %d", sServer.usPort);
	}

	// Lancement du serveur TCP/IP
	usErreur = DevIOModbusTCPStartServer( sServer );

}


/****************************************************************************
 *									CNX / DCNX								*
 ****************************************************************************/
USHORT DevIOEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT pReqEquipment)
{
USHORT			usErreur = DEVIO_OK ;
S_SERVER		sServer;
S_CONNECT		sCnx;
S_DISCONNECT	sDcnx;

	switch(pReqEquipment->sIoCtrl.usClass)
	{
	// Demande de connexion
	case DEVIO_CNX :
		// Interface Serveur
		if( G_sDevIoContext.bServer )
		{
			sServer.usPort = G_sDevIoContext.usPort;
			sServer.usMaxCnxNb = DEVIO_UNSIGNIFIANT_S;

			if(G_sDevIoContext.bScreen)
			{
				DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
				DevIOAnalyserInformations( 0, "INFO : Démarrage du serveur TCP/IP port %d", sServer.usPort);
			}

			// Lancement du serveur TCP/IP
			usErreur = DevIOModbusTCPStartServer( sServer );
		}

		// Interface Client
		else
		{
			sCnx.usPort = G_sDevIoContext.usPort;
			sCnx.usModbusAddr = DEVIO_UNSIGNIFIANT_S;
			sCnx.pulCnxHdle = MemAlloc( sizeof(ULONG) );
			sCnx.pszServerAddr = pReqEquipment->sEquipment[0].aucAddress;
			sCnx.usMaxRetry = 0;
			sCnx.ulTimeoutResponse = 0;
			sCnx.usMaxNoResponseNb = 0;
			
			if(G_sDevIoContext.bScreen)
			{
				DevIOAnalyserMsg( G_szEmptyString);
				DevIOAnalyserMsg( DevIOStatus2Text(DEVIO_CONNECTION) );
				DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
				DevIOAnalyserInformations( 0, "INFO : Connexion à %s - Port %d",
												sCnx.pszServerAddr,
												sCnx.usPort);
			}

			// Lancement de la connexion au serveur
			usErreur = DevIOModbusTCPConnect( sCnx );

			if( usErreur == DEVIO_EQUIPMENT_CONNECTION )
			{
				G_sDevIoContext.ulCnxID = *sCnx.pulCnxHdle;
				if(G_sDevIoContext.bScreen)
				{
					DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
					DevIOAnalyserInformations( 0, "INFO : Connecté");
				}
			}
			else if( G_sDevIoContext.bScreen)
			{
				DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
				DevIOAnalyserInformations( 0, "INFO : Erreur de connexion");
			}
			MemFree( sCnx.pulCnxHdle );		
		}
		break;

	// Demande de déconnexion
	case DEVIO_DISCNX :
		if(G_sDevIoContext.bScreen)
		{
			DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
			if( G_sDevIoContext.bServer )
				DevIOAnalyserInformations( 0, "INFO : Arrêt du serveur TCP/IP");
			else
				DevIOAnalyserInformations( 0, "INFO : Déconnexion TCP/IP");
		}

		sDcnx.pszServerAddr = NULL;
		sDcnx.usModbusAddr = DEVIO_UNSIGNIFIANT_S;
		sDcnx.ulCnxHdle = G_sDevIoContext.ulCnxID;
		usErreur = DevIOModbusTCPDisconnect( sDcnx );

		if( G_sDevIoContext.bScreen && usErreur == DEVIO_EQUIPMENT_DISCONNECTION )
		{
			DevIOAnalyserInformations( 0, "%s", G_szEmptyString);
			DevIOAnalyserInformations( 0, "INFO : Déconnecté");
		}
		break;

	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

	pReqEquipment->sEquipment[0].sStatus.usEquipment = usErreur;
	if( G_sDevIoContext.bScreen )
	{
		DevIOAnalyserMsg( G_szEmptyString);
		DevIOAnalyserMsg( DevIOStatus2Text(usErreur) );
	}

return(usErreur);
}

/****************************************************************************
 *									WRITE									*
 ****************************************************************************/
USHORT DevIOWriteEquipment(PDEVIO_SRV_WRITE pReqWrite)
{
USHORT			usErreur = DEVIO_OK ;
S_SEND			sSend;
USHORT			usCmp;
//JR
CHAR			aucMsgSend[2*MAX_PATH];
CHAR			aucMsgObject[2*MAX_PATH];
PSZ            pszMsgData;


	pReqWrite->sObject[0].usState = DEVIO_OK;
	sSend.ulCnxHdle = G_sDevIoContext.ulCnxID;
	// Taille des données = taille d'une requete + nombre d'objets
	sSend.usByteNumber = sizeof( DEVIO_SRV_WRITE ) + (pReqWrite->usNumberOfData-1)*sizeof( DEVIO_SRV_OBJECT );
	for( usCmp=0; usCmp < pReqWrite->usNumberOfData; usCmp++ )
	{
		// Dans la cas d'un tableau
		if( pReqWrite->sObject[usCmp].usType == DEVIO_DATA_ARRAY )
			// On rajoute le nombre d'éléments dans le tableau
			sSend.usByteNumber += pReqWrite->sObject[usCmp].sValue.sBuffer.usLength;
	}
	sSend.pbyData = (PCHAR)pReqWrite;
	sSend.usModbusAddr = DEVIO_UNSIGNIFIANT_S;
	sSend.ulReqNum = 0;
	sSend.bRequestResponse = FALSE;
	sSend.usMaxRetry = 0;
	sSend.ulTimeoutResponse = 0;

	if( G_sDevIoContext.bScreen )
	{
		
		USHORT usCmp;
		
		DevIOAnalyserInformations( 1, "%s", G_szEmptyString);
		DevIOAnalyserInformations( 1, "TX   : Emission d'une demande d'écriture");
		memset(aucMsgSend,0,MAX_PATH);
		sprintf(aucMsgSend,"-> SEND TO EQUIPMENT [%s]: ",pReqWrite->aucEquipmentAddress);
		for(usCmp =0; usCmp< pReqWrite->usNumberOfData;usCmp++)
		{
			
			pszMsgData = DevIOValue2Text(pReqWrite->sObject[usCmp].usType,pReqWrite->sObject[usCmp].sValue);
			sprintf(aucMsgObject,"ADDRESS [%s] VALUE [%s] ",
						pReqWrite->sObject[usCmp].aucAddress , 
						pszMsgData);  
			strcat(aucMsgSend,aucMsgObject);
		}
		
		DevIOAnalyserLines(DEVIO_ANALYSER_SEND, (PCHAR)aucMsgSend, (USHORT) strlen(aucMsgSend), NULL_SIGNALS);
		//DevIOAnalyserLines(DEVIO_ANALYSER_SEND, (PCHAR)pReqWrite, (USHORT)sizeof( DEVIO_SRV_WRITE ), NULL_SIGNALS);
	}

	// Emission de la demande d'écriture
	usErreur = DevIOModbusTCPSend( sSend );
	
	// initialisation des statuts en retour
	pReqWrite->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReqWrite->sHeader.sStatus.usBoard = DEVIO_OK;

return(usErreur);
}

/****************************************************************************
 *									MAIN									*
 ****************************************************************************/
VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

 		// Paramètre par défaut
		G_sDevIoContext.usTimeoutResponse = 60;
		G_sDevIoContext.usTimeoutSession = 0;
		G_sDevIoContext.usTimeoutInact = 0;
		G_sDevIoContext.usPort = DEFAULT_PORT;
		G_sDevIoContext.bAutomCnx = FALSE;
		G_sDevIoContext.bServer = FALSE;

		//Beep(1200,200);

		//Sleep(30000);

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur 
				strcpy(G_sDevIoContext.aucServerName,Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(G_sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(G_sDevIoContext.aucInternalName,G_sDevIoContext.aucServerName);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				G_sDevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				G_sDevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-RESPONSE")==0)
			{
				G_sDevIoContext.usTimeoutResponse = (USHORT)atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-SESSION")==0)
			{
				G_sDevIoContext.usTimeoutSession = (USHORT)atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-INACT")==0)
			{
				G_sDevIoContext.usTimeoutInact = (USHORT)atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-PORT")==0)
			{
				G_sDevIoContext.usPort = (USHORT)atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			// CF 05/10/04 Modif ordre paramètres de lancement
			if(_stricmp(Argv[usCmp],"-SRV")==0)
			{
				G_sDevIoContext.bServer = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-CNXAUTOM")==0)
			{
				G_sDevIoContext.bAutomCnx = TRUE;
			}


			usCmp += 1 ;	
		}

 		printf("\n Interface DevIO Simulateur TCPIP V1.00 <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
					G_sDevIoContext.aucInternalName,G_sDevIoContext.hHandle,G_sDevIoContext.usInterfaceNumber,
					DevIOStatus2Text(usError));

		if(!usError)
		{
			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(G_sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);

				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(G_sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOInterfaceEquipmentInitialisation(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(G_sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);

								if((G_sDevIoContext.bServer)&&(G_sDevIoContext.bAutomCnx))
									AutomaticConnection();




								break;
							case DEVIO_RID_EQUIPMENT:	 
								// commande d'init ou connexion logique de l'équipemeent.				
								DevIOEquipment(pRequest);

								DevIOReqSend(G_sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);							
								break;

							case DEVIO_RID_READ :
								break ;
							case DEVIO_RID_WRITE :
								DevIOWriteEquipment(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(pszSource,usRid,pRequest,usLength,usPriority);
								break ;

							case DEVIO_RID_IOCTRL :
								break ;
							
							case DEVIO_RID_STOP :
								
								if(G_sDevIoContext.bScreen)
									DevIOAnalyserInformations(0,"INFO : Arret............");
								usError = DEVIO_NO_OK; 

								((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest)->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(G_sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								DevIOMemFree(pRequest);
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(G_sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								DevIOMemFree(pRequest);
								break;
							}

						}
					}
				}
			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

/******************************************************************************/
//
// NOM DU FICHIER: DevIOICVirtual.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal qui ne gère pas physiquement la connexion,deconnexion envoi des trame etc
//
//	à utiliser si l'interface equipement utilise un kit spécifique( dlls, kit de devellopemnt constructeur, etc)
//  pour communiquer (exemple devioIETREND avec TCCsuite)
//
//  cette IC transmet les demande de CNX/DCNX physique à l'IE
//  qui les gére  
//
/******************************************************************************/
#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#define TEXTE_CLIENT "DEVIO ICVIRTUAL" 
#define TEXTE_VERSION	"6.0"

// struture d'informations globales du l'Interface Canal (IC)
typedef struct _sDevIoICIC{
	UCHAR aucName[DEVIO_NAME_LAYER+1];		// nom symbolique de l'exécutable
	UCHAR aucDataBase[MAX_PATH+1];
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	UCHAR aucDeportedInterface[DEVIO_NAME_LAYER+1]; //destinataire des messages.
	UCHAR aucEquipmentInterface[DEVIO_NAME_LAYER+1];// nom de l'IE avec laquelle communiquer
	UCHAR aucChannelInterface[DEVIO_LEN_ADDRESS];		//Adresse du canal
	UCHAR aucChannelAddress[DEVIO_LEN_ADDRESS];		//Adresse du canal
	_DEVIO_OBJECT_HANDLE	hHandle;				// handle du canal dans la base.
	
	USHORT usNbMaxConnect;	// nombre de CONNECTION simultanées suportées.

	BOOL bAscii;		// pour analyseur de ligne
	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelSetup; 
	
}DEVIO_CONTEXT_IC,PDEVIO_CONTEXT_IC;

DEVIO_CONTEXT_IC sDevIoIC;	// struture d'informations globales du l'Interface Canal (IC)


USHORT	DevIoICInitialisation( PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit )
{
USHORT	usErreur = DEVIO_OK;

	// initialisation des statuts en retour
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	// mémorisation des données d'initialisation par défaut
	sDevIoIC.sChannelSetup = *pChannelInit;
	
	strcpy(sDevIoIC.aucChannelInterface,pChannelInit->sChannelInterface.sHeader.aucName);
	strcpy(sDevIoIC.aucDataBase,pChannelInit->pszDataBase);
	// initialiser le chemin des log sous le répertoire de la base...
	DevIOAnalyserSetLogPath(DevIOSetGetLogPathFromDataBase(sDevIoIC.sChannelSetup.pszDataBase));
	// init de l'analyseur
	DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);


return(usErreur);
}

VOID main(INT iArgc,CHAR *Argv[] )
{
	__try
	{
		INT		iCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		USHORT	 usAnalyseurLigne = FALSE ; 
		USHORT usTestErreur = 0;
		UCHAR  auchAnalyseur[80];
		UCHAR  auchModeAnalyseur[80];
		PDEVIO_SRV_CNX pCnxDcnx;
		// PDEVIO_SRV_INCOMING_CALL_DESTINATION psIncommingCallDestination;
		// USHORT usCmpDestination;
		
		// pour la simulation

		strcpy(auchModeAnalyseur,DEVIO_ANALYSER_TXRX); // précise le mode ligne Tx Rx par défaut	

		// l'interface est lancée par le serveur DevIO 
		// elle reçoit un ensemble d'arguments prédéfinis et un ensemble d'arguments libres
		// renseignés ans DevIO Studio
		while(iCmp < iArgc)
		{
			if(_stricmp(Argv[iCmp],"-SERVER")==0)
			{
				// les interfaces canaux reçoivent en argument le nom du serveur DEVIO
				// Ce nom doit être mémorisé. car il peut être dynamique (plusieurs serveurs
				// dur une même machine.
				strcpy(sDevIoIC.aucServerName,Argv[iCmp+1]);
				sprintf(sDevIoIC.aucDeportedInterface,"%sIE_TREND",sDevIoIC.aucServerName);

			}
			if(_stricmp(Argv[iCmp],"-DEPORTED")==0)
			{
				// les interfaces canaux reçoivent en argument le nom du serveur DEVIO
				// Ce nom doit être mémorisé. car il peut être dynamique (plusieurs serveurs
				// dur une même machine.
				sprintf(sDevIoIC.aucDeportedInterface,"%s%s",sDevIoIC.aucServerName,Argv[iCmp+1]);

			}

			if(_stricmp(Argv[iCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoIC.aucName,Argv[iCmp+1]);

				// il faut s'enregistrer dans DEVIO. fonction du KIT
				usError = DevIOOpen(sDevIoIC.aucName,sDevIoIC.aucServerName);
				iCmp += 1 ;
			}

			if(_stricmp(Argv[iCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Le HANDLE est lisible dans le fichier "Dictionnary.txt", généré sous le 
				// répertoire des binaires de la base.
				// Mémorisation facultative
				sDevIoIC.hHandle=atoi(Argv[iCmp+1]);
				iCmp += 1 ;
			}
			if(_stricmp(Argv[iCmp],"-NBCNX")==0)
			{
				// L'interface canal peut supportée N connexions simultanées
				sDevIoIC.usNbMaxConnect = atoi(Argv[iCmp+1]);
				iCmp += 1 ;
			}



			if(_stricmp(Argv[iCmp],"-NUMBER")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				iCmp += 1 ;
			}

			if(_stricmp(Argv[iCmp],"-ASCII")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoIC.bAscii = TRUE;
			}

			if(_stricmp(Argv[iCmp],"-HEXA")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoIC.bAscii = FALSE;
			}

		iCmp += 1 ;	
		}

		sprintf(auchAnalyseur,"%s %s %s ",sDevIoIC.aucName,
												TEXTE_CLIENT,TEXTE_VERSION	);
		
		// afficher la fenêtre analyseur de lignes
		DevIOAnalyserSet(auchModeAnalyseur,auchAnalyseur );

		// affichage ASCII ou HEXA
		if(sDevIoIC.bAscii)
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
		}
		else
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_HEXA);

		}


		if(!usError)
		{
			// OK on est déclaré auprès du serveur DEVIO
			// ON ouvre les conacTexte de connexion. L'interface peut supporter simultanément un ensemble
			// de connexions.
			// Fonction du KIT
			usError = DevIOCnxAllocContext(sDevIoIC.usNbMaxConnect);	

			do{
				// on est déclarer dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				// l'attente est blocante.
				usError = DevIOReqWait(sDevIoIC.aucName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);

				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoIC.aucName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_CHANNEL :
								//
								// initialisation de l'interface canal
								DevIoICInitialisation(pRequest);
								//
								// On émet le compte rendu en retournant la requête complètée
								// Fonction du KIT
								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								
								// trace sur l'analyseur
								DevIOAnalyserMsg("Initialisation done...");

								do
								{
									usError = DevIOReqSend(sDevIoIC.aucDeportedInterface,
														usRid,pRequest,usLength,usPriority);
									if(usError)
											Sleep(100);
								}while(usError);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_CONNECTION :

								//virtual
								if(strcmp(pszSource,sDevIoIC.aucServerName)==0)
								{
									//la requete vient du serveur
									// On émet la requete à l'IE
									do
									{
										usError = DevIOReqSend(sDevIoIC.aucDeportedInterface,
													usRid,pRequest,usLength,usPriority);
										if(usError)
											Sleep(100);
									}while(usError);

								}
								else
								{
									
									
									// c'est IE  qui nous retourne la requete traiter
									pCnxDcnx = (PDEVIO_SRV_CNX) pRequest;

									if(pCnxDcnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION)
									{
										USHORT	usIdCnx;
										if(DevIOCnxAlloc(pCnxDcnx,&usIdCnx))
										{
											DevIOCnxSuccess(pCnxDcnx,DEVIO_UNSIGNIFIANT_S,NULL);
										}
			
									}
										//on la retourne au serveur
									usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
									
								
									
								}
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;
							
							case DEVIO_RID_DISCONNECTION :
							case DEVIO_RID_UNSOLLICITED_DISCONNECTION :			
								if(	(strcmp(pszSource,sDevIoIC.aucServerName)==0)||
									(strcmp(pszSource,sDevIoIC.aucName)==0)	) //cas des timeouts session ou activity

								{
									// On émet la requete à l'IE
									do
									{
										usError = DevIOReqSend(sDevIoIC.aucDeportedInterface,
													usRid,pRequest,usLength,usPriority);
									if(usError)
											Sleep(100);
									}while(usError);

								}
								else
								{
									// c'est IE  qui nous retourne la requete traiter
									pCnxDcnx = (PDEVIO_SRV_DCNX) pRequest;

									DevIOCnxFree(pCnxDcnx,DEVIO_UNSIGNIFIANT_S);
										//on la retourne au serveur
									usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								
									
								}

								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_EXTENDED_CONNECTION:
								{
									PDEVIO_SRV_EXTEND_CNX pExtendSession = (PDEVIO_SRV_EXTEND_CNX) pRequest;
									usError = DevIOCnxExtendSession(pExtendSession,DEVIO_UNSIGNIFIANT_S);
									if(!usError)
									{
										DEVIO_SRV_STATUS	sSrvStatus;
										memset(&sSrvStatus,0,sizeof(sSrvStatus));

										// identité de l'objet pour le serveur
										sSrvStatus.sObjectId.hObjectHandle		= sDevIoIC.hHandle ;
										sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
										strcpy(sSrvStatus.sObjectId.aucName,sDevIoIC.aucName);
										strcpy(sSrvStatus.aucEquipmentCallAddress,pExtendSession->aucEquipmentCallAddress); 
										sSrvStatus.bHeritage = FALSE ;
										sSrvStatus.sStatus.usChannel = DEVIO_CONNECTION;
										DevIOAnalyserMsg("<%s>             ",DevIOStatus2Text(sSrvStatus.sStatus.usChannel) );
										// et faire suivre au serveur
										DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
																DEVIO_PRIORITY_MIDLE_LOW);
										
									}
									
								}
								break;
							case DEVIO_RID_STATUS:
								if(strcmp(pszSource,sDevIoIC.aucServerName)!=0)
								{
										//on fait suivre au serveur
									usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);

								}
								DevIOMemFree(pRequest);

								break;

							case DEVIO_RID_SEND_WITH_NO_ACK :
								//
								
								usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
								
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_SEND_WITH_ACK :

								usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
								
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_IOCTRL :

								usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
								
								DevIOMemFree(pRequest);

								break;

							case DEVIO_RID_INCOMING_CALL_DESTINATION :
								
								if(strcmp(pszSource,sDevIoIC.aucServerName)==0)
								{
									//la requete vient du serveur
									pCnxDcnx = (PDEVIO_SRV_CNX) pRequest;
									// On émet la requete à l'IE
									do
									{
										usError = DevIOReqSend(sDevIoIC.aucDeportedInterface,
													usRid,pRequest,usLength,usPriority);
										if(usError)
											Sleep(100);
									}while(usError);

								}
								else
								{
									// c'est IE  qui nous retourne la requete traiter

										//on la retourne au serveur
									usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								
									
								}
								DevIOMemFree(pRequest);
							break;

								break;

							case DEVIO_RID_STOP :
								
								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								
								usError = DEVIO_WAIT_INIT ; // pour sortir de l'attente de requêtes
								break;

							default :
								// la demande est inconnue. Anormal !!
								// on ne fait rien....
								break;
							}
						}
					}
				}

			}while(usError != DEVIO_WAIT_INIT);

			// libération des conacTexte des CONNECTION;
			DevIOCnxFreeContext();

			// on se désenregistre de DEVIO.
			DevIOClose();

		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

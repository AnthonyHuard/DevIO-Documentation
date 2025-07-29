/******************************************************************************/
//
// NOM DU FICHIER: init.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation de DEVIO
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

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"

#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevioRD.h"



HSYSSEM hDevIOSendDBRedundancy = NULL; // handles du semaphore pour le transfert de bases

extern BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ pszValue);

extern VOID DevIOEnqueueHistoricalRD(UCHAR aucName[], PDEVIO_SRV_HISTORICAL pReqHisto);

extern _DEVIO_ALARM_INSTANCE sDevioAlarmInstance;


VOID DevioRedundancyStart (PSZ pszDataBase, _DEVIO_CLIENT_HANDLE hDevIOClient)
{
USHORT	  usErreur = DEVIO_OK;
BOOL	bSucces ;
ULONG ulStartTime;
UCHAR aucArguments[4 * MAX_PATH + 1]; // 3 path possibles + le reste evalue a 1 path
UCHAR pszRepFile[MAX_PATH+1];
UCHAR  achApiricName[LENMNEMO+1];
BOOL bDebugVisual;
USHORT	usOptions = 0;
HANDLE	hWntHandleRedundancy;

	// ED le 15/12/2007 : si l'argument -WD x y  est précisé, sur relance de DevIO, tout les exe présents dans le segment partagé
	// débuttant par le nom du serveur sont tués au préalable..
	if(sDevIOInitialisation.bWatchDogProcess)
	{
		//par defaut, pas de surveillance
		sDevIOInitialisation.bWDProcessRD = FALSE;

		// puis on lance la redondance à chaud
		if(sDevIOInitialisation.sRedundancy > DEVIO_RD_NO)
		{
			// nom different entre principal (module "attache" a DevIO) et secours (module "independant")
			if (sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_SERVER_BACKUP)
			{
				sprintf (achApiricName, "%s", DEVIO_REDUNDANCY_SERVER);
			}
			else
			{
				sprintf (achApiricName, "%s%s", pszDevIONameServeur, DEVIO_REDUNDANCY_CLIENT);
			}

			// si le handle est deja connu, il s'agit d'un poste de secours
			// dont le handle a ete recupere par la fonction qui tue tous les process
			// DevIO (apiric). Il ne s'agit donc pas du tout 1er lancement
			if (!sDevIOInitialisation.hWntHandleRedundancy)
			{
				if (sDevIOInitialisation.bLogOn)
				{
					usOptions |= DEVIORDFLAG_LOG;
				}

				if (sDevIOInitialisation.bRDSNMP)
				{
					usOptions |= DEVIORDFLAG_SNMP;
				}

				if (sDevIOInitialisation.bRDArchiveMainDB)
				{
					usOptions |= DEVIORDFLAG_DBARCHIVE;
				}

				// création des araguments de lancement
				sprintf (aucArguments, "-SERVER %s -NAME %s -HSERVER %lu -PID %lu -BASE \"%s\" -BIN \"%s\" %s %i %s%c %hd %s %s %s %hu %s %hu",
										pszDevIONameServeur,
										achApiricName,
										hDevIOClient,
										sDevIOInitialisation.dwServerPID,
										pszDataBase,
										sDevIOInitialisation.pszRepBin,
										KEYCMD_RD_PORT,
										sDevIOInitialisation.iIpPortListen,
										KEYCMD_RD,
										sDevIOInitialisation.cRedundancy,
										sDevIOInitialisation.sRedundancy,
										KEYCMD_RD_HOST,
										sDevIOInitialisation.achRDHostName,
										KEYCMD_RD_WD,
										sDevIOInitialisation.usRDWatchdogDevio,
										KEYCMD_RD_OPTIONS,
										usOptions);

				DevIOLogMsg ("DevioRedundancyStart", "Start redundancy arguments: %s", aucArguments);

				if(strlen(sDevIOInitialisation.pszRepBin))
				{
					// le chemin n'est pas vide
					sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,DEVIO_REDUNDANCY_EXE);
				}
				else
				{
					// faire confiance au PATH
					sprintf(pszRepFile,"%s",DEVIO_REDUNDANCY_EXE);
				}

				// redondance à chaud active
				if(sDevIOInitialisation.bVisual)
				{
					bSucces = bDebugVisual = TRUE ;
					// le module redondance sera lancé sous le projet VISUAL STUDIO de Microsoft
				}
				else
				{
					bDebugVisual = FALSE ;
					// on charge le module en mémoire
					//bSucces = DevIOLoadProcess(pszRepFile,aucArguments,	sDevIOInitialisation.bVisual,&hWntHandle);
					// CT: lancement en visible pour l'instant
					bSucces = DevIOLoadProcess (pszRepFile,aucArguments, sDevIOInitialisation.achOpcService[0] == '\0', &hWntHandleRedundancy);

					// surveillance du module par DevIO (si il tombe, on arrete tout)
					// pas de surveillance si le module ne surveille pas lui-meme DevIO
					// (pour permettre le Debug sans etre embete)

					if ((bSucces) && (sDevIOInitialisation.usRDWatchdogDevio))
					{
						sDevIOInitialisation.bWDProcessRD = TRUE;

						// si le handle est deja connu (poste de secours) 
						// il a ete recupere par la destrution des modules DevIO par le watchdog
						if (sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_SERVER_BACKUP)
						{
							if (!sDevIOInitialisation.hWntHandleRedundancy)
							{
								sDevIOInitialisation.hWntHandleRedundancy = hWntHandleRedundancy;
							}
							// sinon, ignore le handle cree car ce module va tomber
							// surveillance du module precedent avec le handle recupere !!!
						}
						else
						{
							sDevIOInitialisation.hWntHandleRedundancy = hWntHandleRedundancy;
						}
					}
				}

				if(bSucces)
				{
					ulStartTime = GetTickCount();

					do{
						// on ouvre la bôite à lettres d'échanges
						usErreur = MbxOpen(achApiricName);
					}while(usErreur && (((GetTickCount()-ulStartTime)< DEVIO_MAX_TIME_START_PROCESSUS ) || bDebugVisual) );
				}
				else
				{
					DevIOLogMsg ("DevioRedundancyStart", "Error load process");
				}

				if (usErreur)
				{
					DevIOLogMsg ("DevioRedundancyStart", "MbxOpen 1st error %u mbx %s", usErreur, achApiricName);
				}
			}
			else
			{
				// le module de RD est deja lance (secours): ouvrir la BaL
				usErreur  = MbxOpen(achApiricName);

				if (usErreur)
				{
					DevIOLogMsg ("DevioRedundancyStart", "MbxOpen error %u mbx %s", usErreur, achApiricName);
				}

				if (sDevIOInitialisation.usRDWatchdogDevio)
				{
					// surveillance
					sDevIOInitialisation.bWDProcessRD = TRUE;
				}
			}
		}
	}
}


DEVIO_API BOOL DevioRedundancyGetComputerName (PSZ pszHostName)
{
BOOL	bReturn = TRUE;
ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
PCHAR	pchBuffer;

	pchBuffer = MemAlloc (ulLength);

	if (pchBuffer)
	{
		GetComputerName (pchBuffer, &ulLength);
		
		if (strlen(pchBuffer))
		{
			strcpy (pszHostName, pchBuffer);
		}
		else
		{
			bReturn = FALSE;
		}

		MemFree (pchBuffer);
	}

return (bReturn);
}


VOID DevioRedundancyCheckParameters (VOID)
{
CHAR	achBuffer[MAX_PATH + 1];

	if (DevioSearchInRegistryDevIO ("REDUNDANCY", achBuffer))
	{
		if (strlen(achBuffer) == 1)
		{
			sDevIOInitialisation.cRedundancy = achBuffer[0];

			if ((achBuffer[0] == DEVIO_RD_CHAR_SERVER_BACKUP) || (achBuffer[0] == DEVIO_RD_CHAR_CLIENT_MAIN))
			{
				sDevIOInitialisation.cRedundancy = achBuffer[0];
			}
			else
			{
				// valeur de clef incorrecte: pas de redondance
				sDevIOInitialisation.cRedundancy = DEVIO_RD_CHAR_CLIENT_MAIN;
				sDevIOInitialisation.sRedundancy = DEVIO_RD_NO;
			}
		}
		else
		{
			// valeur de clef incorrecte: pas de redondance
			sDevIOInitialisation.cRedundancy = DEVIO_RD_CHAR_CLIENT_MAIN;
			sDevIOInitialisation.sRedundancy = DEVIO_RD_NO;
		}
	}
	else
	{
		// cle absente: pas de redondance
		sDevIOInitialisation.cRedundancy = DEVIO_RD_CHAR_CLIENT_MAIN;
		sDevIOInitialisation.sRedundancy = DEVIO_RD_NO;
	}

	if ((sDevIOInitialisation.sRedundancy < DEVIO_RD_CANCEL) ||
		(sDevIOInitialisation.sRedundancy >= DEVIO_RD_MAX))
	{
		// pas de redondance
		sDevIOInitialisation.sRedundancy = DEVIO_RD_NO;
	}

	// recup du nom du serveur principal
	DevioRedundancyGetComputerName (sDevIOInitialisation.achComputerName);

	if ((sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN) &&
		(strlen(sDevIOInitialisation.achRDHostName) == 0))
	{
		// pas de redondance
		sDevIOInitialisation.sRedundancy = DEVIO_RD_NO;
	}

}


USHORT DevioRedundancyCheckFileVersion (PSZ pszDataBase)
{
USHORT usError = DEVIO_OK;
BOOL	bReturn = FALSE;
LONG	lTimeLocal = 0;
LONG	lTimeRemote = 0;
CHAR	achFile[MAX_PATH + 1];
CHAR	achBuffer[11];
FILE	*pFile = NULL;
time_t	ullTime = 0;
	// poste client
	if ((sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN) && 
		(sDevIOInitialisation.sRedundancy > DEVIO_RD_NO))
	{
		// distant
		sprintf (achFile, "\\\\%s\\%s_%s\\%s",
				sDevIOInitialisation.achRDHostName,
				DEVIO_REDUNDANCY_SHARE_NAME,
				sDevIOInitialisation.achComputerName,
				DEVIO_DB_FILE_VERSION);

		pFile = fopen (achFile, "rt");

		if (pFile)
		{
			fgets( achBuffer, sizeof(achBuffer), pFile);
			fclose (pFile);
			lTimeRemote = atol( achBuffer);
			ullTime = lTimeRemote;
			pFile = NULL;
			DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB remote time %ld: %s", lTimeRemote, ctime( &ullTime));

			// idem avec la base principale
			sprintf (achFile, "%s\\%s", pszDataBase, DEVIO_DB_FILE_VERSION);

			pFile = fopen (achFile, "rt");
			if (pFile)
			{
				fgets( achBuffer, sizeof(achBuffer), pFile);
				fclose (pFile);
				lTimeLocal = atol( achBuffer);
				ullTime = lTimeLocal;
				sDevIOInitialisation.lVersionTime = lTimeLocal;
				pFile = NULL;
				DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB local  time %ld: %s", lTimeLocal, ctime( &ullTime));
			}
			else
			{
				// la base principale ne possede pas de fichier de verification
				// pas de contole possible
				DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB local: impossible to check file version" );
				// considere que la base secours est la plus recente
				// (erreur dezippage sur principal lors du rapatriement ?)
				lTimeLocal = 0;
			}

		}
		else
		{
			DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB remote: impossible to check file version" );
			// il faut que le fichier local existe pour garantir l'integralite
			// d'une base eventuellement dezipee
			sprintf (achFile, "%s\\%s", pszDataBase, DEVIO_DB_FILE_VERSION);
			pFile = fopen (achFile, "rt");
			if (pFile)
			{
				ullTime = lTimeLocal;
				DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB local  time %ld: %s", lTimeLocal, ctime( &ullTime));
				fclose (pFile);
			}
			else
			{
				// pas de contole possible: on demarrera pas
				usError = DEVIO_NO_DATA;
				DevIOLogMsg( "DevioRedundancyCheckFileVersion","DB local: impossible to check file version" );
			}
		}

		if( !usError )
		{
			if (lTimeRemote > lTimeLocal)
			{
				// version de base plus recent sur le secours
				// on reste en attente de trouver le fichier version identique a celui de secours
				// le module de redondance se charge de faire le rapatriement de la base
				// lecture infini du fichier version jusqu'a ce que la version = 0
				// signifiant que le rapatriement est termine

				DevIOLogMsg ("DevioRedundancyCheckFileVersion","Waiting DB transfer from redundant server...", sDevIOInitialisation.ulDBLoadDelay);

				while (!bReturn)
				{
					// Sleep au debut car ce n'est pas durant ce laps de temps que la base aura ete transferee
					// et permet la sortie immediate de la fonction des que OK
					Sleep (1000);
					// si erreur d'ouverture, c'est que le fichier a ete supprimer par le module de redondance
					// donc on attend encore
					pFile = fopen (achFile, "rt");
					if (pFile)
					{
						fgets (achBuffer, sizeof(achBuffer), pFile);
						// attention, il y a un double controle: le module de redondance verifie de son cote
						// peut tres legerement en avance, la base du secours evoluant encore. donc
						//if (atol(achBuffer) == lTimeRemote)
						if (atol(achBuffer) > lTimeLocal)
						{
							// base transferee et operationnelle
							bReturn = TRUE;

							//du coup, mise a jour au cas ou
							if (atol(achBuffer) != lTimeRemote)
							{
								sprintf (achBuffer, "%ld", lTimeRemote);
								fputs (achBuffer, pFile);
							}
						}

						fclose (pFile);
					}

				}
			}
		}
	}
	else if( sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_SERVER_BACKUP )
	{
		// poste secours: fichier d'horodatage obligatoire
		sprintf( achFile, "%s\\%s", pszDataBase, DEVIO_DB_FILE_VERSION );

		pFile = fopen( achFile, "rt" );
		if (pFile)
		{
			fclose (pFile);
		}
		else
		{
			DevIOLogMsg( "DevioRedundancyCheckFileVersion","DevIO remote cannot start: DB integrity not OK");
			usError = DEVIO_NO_DATA;
		}
	}

return( usError );
}


USHORT DevioRedundancyRoute (PSZ pszSource, USHORT usRid, PVOID pRequest, SIZE_T usLength, USHORT usPriority)
{
USHORT	usError = DEVIO_OK;
CHAR	achApiricName[LENMNEMO + 1];

	//sprintf (achApiricName, "%s", pszDevIONameServeur, DEVIO_REDUNDANCY);
	// le routage s'effectue toujours du client au serveur (principal -> secours)
	// donc DevIO envoit toujours au client
	sprintf (achApiricName, "%s%s", pszDevIONameServeur, DEVIO_REDUNDANCY_CLIENT);
	usError = MbxRouteL (pszSource, achApiricName, usRid, pRequest, usLength, usPriority);

	switch(usError)
	{
	case PROC_OK: usError = DEVIO_OK; break;
	case PROC_NO_OK: usError = DEVIO_NO_OK; break;
	case PROC_ALREADY: usError = DEVIO_ALREADY; break;
	case PROC_ILLEGAL: usError = DEVIO_ILLEGAL; break;
	case PROC_BAD_PARAM: usError = DEVIO_BAD_PARAMETERS; break;
	case PROC_BAD_FCT: usError = DEVIO_BAD_OBJECT; break;
	case PROC_TOO_MANY: usError = DEVIO_TOO_SMALL; break;
	case PROC_NO_DATA: usError = DEVIO_NO_DATA; break;
	case PROC_INIT_NOK: usError = DEVIO_WAIT_INIT; break;
	}

return (usError);
}


USHORT DevioRedundancyRouteConfiguration (_DEVIO_PASSPORT sPassport, PVOID pvMemStruct)
{
USHORT	usError = DEVIO_OK;
SIZE_T	usLength;
PS_DEVIO_REDUNDANCY_REQUEST psRequest;
CHAR	achSource[LENMNEMO + 1];
USHORT	usPriority = DEVIO_PRIORITY_HIGHT;

	// epuration par la necessite de mettre a jour la configuration
	if ((sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN)
	&& ((sDevIOInitialisation.sRedundancy == DEVIO_RD_CONFANDTR) ||
		(sDevIOInitialisation.sRedundancy == DEVIO_RD_CONF)))
	{
		// si pas autoconf en cours, transmission entite par entite
		if (!sDevIOInitialisation.bAutoConfiguration)
		{
			sprintf (achSource, "%s", pszDevIONameServeur);

			switch (sPassport.sId.usObjectType)
			{
			case DEVIO_LINK_HISTORICAL:
				// calcul des tailles
				usLength = sizeof(S_DEVIO_REDUNDANCY_REQUEST) + sizeof(_DEVIO_OBJECTHISTO_LINK);

				psRequest = MemAlloc (usLength);

				if (psRequest)
				{
					memset (psRequest, 0, usLength);

					// positionnement du pointeur
					//psRequest->pEntityStruct = &((PBYTE)psRequest)[sizeof(S_DEVIO_REDUNDANCY_REQUEST)];
					psRequest->pEntityStruct = (PBYTE)psRequest + sizeof(S_DEVIO_REDUNDANCY_REQUEST);

					// taille des donnees
					psRequest->usSizeOfStruct = usLength - sizeof(S_DEVIO_REDUNDANCY_REQUEST);

					// description
					// ne tient pas compte de la description pour le temps reel (pas de modification, tout comme le dico)

					// dico
					// pas de dico, transmet juste le type
					memset (&psRequest->sDico, 0, sizeof(_DEVIO_RECORD_DICTIONNARY));
					psRequest->sDico.usObjectType = sPassport.sId.usObjectType;
					psRequest->sDico.hObjectHandle = sPassport.sId.hObjectHandle; // contient le n° d'enregistrement

					// structure
					memcpy (psRequest->pEntityStruct,
							pvMemStruct,
							sizeof(_DEVIO_OBJECTHISTO_LINK));

					// envoi
					DevIOLogMsg("DevioRedundancyRouteConfiguration","Link Historical");
					usError = DevioRedundancyRoute (achSource, DEVIO_RID_RD_ENTITY, psRequest, usLength, usPriority);

					MemFree (psRequest);
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
				break;

			default:
				// calcul des tailles
				usLength = sizeof(S_DEVIO_REDUNDANCY_REQUEST) + sDevIODb[sPassport.sId.usObjectType].usSizeofStruct;

				psRequest = MemAlloc (usLength);

				if (psRequest)
				{
					memset (psRequest, 0, usLength);

					// positionnement du pointeur
					//psRequest->pEntityStruct = &((PBYTE)psRequest)[sizeof(S_DEVIO_REDUNDANCY_REQUEST)];
					psRequest->pEntityStruct = (PBYTE)psRequest + sizeof(S_DEVIO_REDUNDANCY_REQUEST);

					// taille des donnees
					psRequest->usSizeOfStruct = usLength - sizeof(S_DEVIO_REDUNDANCY_REQUEST);

					// description
					// ne tient pas compte de la description pour le temps reel (pas de modification, tout comme le dico)

					// dico
					memcpy (&psRequest->sDico, &psDevIODico[sPassport.sId.hObjectHandle], sizeof(_DEVIO_RECORD_DICTIONNARY));

					// structure
					memcpy (psRequest->pEntityStruct,
							pvMemStruct,
							psRequest->usSizeOfStruct);

					// envoi
					DevIOLogMsg("DevioRedundancyRouteConfiguration","Entity: %u", sPassport.sId.usObjectType);
					usError = DevioRedundancyRoute (achSource, DEVIO_RID_RD_ENTITY, psRequest, usLength, usPriority);

					MemFree (psRequest);
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
				break;
			}
		}
	}

return (usError);
}

USHORT DevioRedundancyRouteRealTime (PSZ pszSource, PVOID pvMemory, _DEVIO_OBJECT_HANDLE hHandle, USHORT usObjectType, USHORT usPriority)
{
USHORT usError = DEVIO_NO_BD_REFRESH;

	// si transmission RD du TR
	if ((sDevIOInitialisation.sRedundancy == DEVIO_RD_CONFANDTR) || (sDevIOInitialisation.sRedundancy == DEVIO_RD_TR))
	{
		// si serveur principal: envoi au secours
		if (sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN)
		{
			PS_DEVIO_REDUNDANCY_REQUEST pRdRequest;
			size_t usLength = sizeof(S_DEVIO_REDUNDANCY_REQUEST) + sDevIODb[usObjectType].usSizeofStruct;

			pRdRequest = MemAlloc(usLength);

			if (pRdRequest)
			{
				memset(pRdRequest, 0, usLength);

				// positionnement du pointeur
				pRdRequest->pEntityStruct = (PBYTE)pRdRequest + sizeof(S_DEVIO_REDUNDANCY_REQUEST);

				// dico
				memcpy(&pRdRequest->sDico, &psDevIODico[hHandle], sizeof(_DEVIO_RECORD_DICTIONNARY));

				// taille des donnees
				pRdRequest->usSizeOfStruct = sDevIODb[usObjectType].usSizeofStruct;

				// structure
				memcpy(pRdRequest->pEntityStruct, pvMemory, sDevIODb[usObjectType].usSizeofStruct);

 				usError = DevioRedundancyRoute(pszSource, DEVIO_RID_RD_REALTIME, pRdRequest, usLength, usPriority);

				MemFree(pRdRequest);
			}
			else
				usError = DEVIO_SYSTEM_ERROR;

		}
	}

return usError;
}

USHORT DevioRedundancyRouteData (PSZ pszSource, PDEVIO_SRV_OBJECT pObject, DEVIO_OBJECT_NUMBER usEquipment, DEVIO_OBJECT_NUMBER usBloc, USHORT usPriority, BOOL bHistorical)
{
USHORT usError = DEVIO_OK;
ULONG ulSize;
CHAR achFileName[MAX_PATH + 1];

	// descente uniquement lorsque le statut n'est pas NO_BD_REFRESH positionne sur le status de la requete
	// par la fonction DevIODBSetIO lorsqu'il n'y a pas de changement
	if (pObject->usState != DEVIO_NO_BD_REFRESH)
	{
		// protection en non sollicite, il se peut que tous les elements du bloc ne soit pas configures
		if (pObject->hHandle != DEVIO_NO_HANDLE)
		{
			DEVIO_OBJECT_NUMBER usObjectNumber = psDevIODico[pObject->hHandle].ulObjectNumber;
			USHORT usObjectType = psDevIODico[pObject->hHandle].usObjectType;

			// avant de descendre les valeurs: verification des caracteristiques
			// donnees unitaires ou en bloc: on retrouve l'equipement et le bloc d'appartenance
			if ((pObject->usType == usObjectType) && (usEquipment == sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber))
			{
				if (bHistorical || (!bHistorical
				&& ((!strcmp (pObject->aucAddress, sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.aucAddress)) &&
//					(!strcmp (pObject->aucParameters, sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.aucParameters)) &&
					(usBloc == sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber))))
				{
					// a priori, l'identification de la donnee est correcte

					usError = DevioRedundancyRouteRealTime(pszSource, &sDevIODb[usObjectType].sMem.psData[usObjectNumber], pObject->hHandle, usObjectType, usPriority);
					if (usError != DEVIO_NO_BD_REFRESH && usError != DEVIO_OK)
						DevIOLogMsg("DevioRedundancyRouteData","Error %u, Name %s, State %u", usError,
							sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeader.aucName, pObject->usState);

					// sauvegarde du fichier binaire
					sprintf(achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, sDevIODb[usObjectType].aucName);
					ulSize = (ULONG)(sDevIODb[usObjectType].usSizeofStruct);
					usError = DevIOUnLoadFile(achFileName, usObjectType, (PCHAR)(&sDevIODb[usObjectType].sMem.psData[usObjectNumber]), ulSize, usObjectNumber * ulSize, FALSE);
				}
				else
				{
/*					DevIOLogMsg("DevioRedundancyRouteData","Address: Req=%s Mem=%s", pObject->aucAddress,
						sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.aucAddress);
					DevIOLogMsg("DevioRedundancyRouteData","Param: Req=%s Mem=%s", pObject->aucParameters,
						sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.aucParameters);
					DevIOLogMsg("DevioRedundancyRouteData","Bloc: Req=%u Mem=%lu", usBloc,
						sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber); */
					usError = DEVIO_NO_OK;
				}
			}
			else
			{
				DevIOLogMsg("DevioRedundancyRouteData","Type: Req=%u Mem=%u", pObject->usType, usObjectType);
				if (pObject->usType == usObjectType)
				{
					DevIOLogMsg("DevioRedundancyRouteData","Equipment: Req=%u Mem=%lu", usEquipment,
						sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber);
				}
				usError = DEVIO_NO_OK;
			}
		}
	}

return usError;
}

USHORT DevioRedundancyRouteAlarmInstance( USHORT usRid, ULONG Id )
{
USHORT usError = DEVIO_OK;
BOOL bTransmit = FALSE;
USHORT usLength;
PS_DEVIO_REDUNDANCY_REQUEST psRequest;
CHAR achSource[LENMNEMO + 1];
CHAR achFileName[MAX_PATH + 1];

	if( sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN )
	{
		switch( usRid )
		{
		case DEVIO_RID_RD_ENTITY:
			if(( sDevIOInitialisation.sRedundancy == DEVIO_RD_CONFANDTR )
			|| ( sDevIOInitialisation.sRedundancy == DEVIO_RD_CONF ))
			{
				// si pas autoconf en cours, transmission entite par entite
				if( !sDevIOInitialisation.bAutoConfiguration )
				{
					bTransmit = TRUE;
					sprintf( achSource, "%s", pszDevIONameServeur );
				}
			}
			break;

		case DEVIO_RID_RD_REALTIME:
			if(( sDevIOInitialisation.sRedundancy == DEVIO_RD_CONFANDTR )
			|| ( sDevIOInitialisation.sRedundancy == DEVIO_RD_TR ))
			{
				bTransmit = TRUE;
				sprintf( achSource, "%s", "DevAlarm" );

				// ecriture fichier binaire
				sprintf( achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );
 				DevIOUnLoadFile( achFileName, 0,
								 (PCHAR)(&sDevioAlarmInstance.psInstance[Id]),
								 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
								 Id * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
								 FALSE );
			}
			break;
		}
	}

	if( bTransmit )
	{
		// calcul des tailles
		usLength = sizeof( S_DEVIO_REDUNDANCY_REQUEST ) + sizeof( _DEVIO_ALARM_DATA_INSTANCE );

		psRequest = MemAlloc( usLength );

		if( psRequest )
		{
			memset( psRequest, 0, usLength );

			// positionnement du pointeur
			psRequest->pEntityStruct = (PBYTE)psRequest + sizeof( S_DEVIO_REDUNDANCY_REQUEST );

			// taille des donnees
			psRequest->usSizeOfStruct = usLength - sizeof( S_DEVIO_REDUNDANCY_REQUEST );

			// description
			// ne tient pas compte de la description pour le temps reel (pas de modification, tout comme le dico)

			// dico
			// pas de dico, transmet juste le type
			memset( &psRequest->sDico, 0, sizeof( _DEVIO_RECORD_DICTIONNARY ));
			psRequest->sDico.usObjectType = DEVIO_INSTANCE_ALARM;
			psRequest->sDico.ulObjectNumber = (USHORT)Id;
			psRequest->sDico.hObjectHandle = Id; // contient le n° d'enregistrement

			// structure
			memcpy( psRequest->pEntityStruct,
					&sDevioAlarmInstance.psInstance[Id],
					sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

			// envoi
			DevIOLogMsg("DevioRedundancyRouteAlarmInstance","Alarm instance");
			usError = DevioRedundancyRoute( achSource, usRid, psRequest, usLength, DEVIO_PRIORITY_HIGHT );

			MemFree (psRequest);
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}


return( usError );
}


USHORT DevioRedundancyRouteRealTimeData (PSZ pszSource, PDEVIO_SRV_READWRITE pRequest, USHORT usPriority)
{
USHORT usError = DEVIO_OK;
DEVIO_OBJECT_NUMBER usIndex;

	for (usIndex = 0; usIndex < pRequest->usNumberOfData; usIndex++)
	{
		DevioRedundancyRouteData(pszSource, &pRequest->sObject[usIndex], pRequest->sHeader.sPassport.ulNumEquipment, pRequest->sHeader.sPassport.ulNumBloc, usPriority, FALSE);
	}

return usError;
}


USHORT DevioRedundancyRouteRealTimeFile (PSZ pszSource, PDEVIO_SRV_FILE pRequest, USHORT usPriority)
{
USHORT usError = DEVIO_OK;
DEVIO_OBJECT_NUMBER usIndex;
ULONG ulSize;
CHAR achFileName[MAX_PATH + 1];

	for (usIndex = 0; usIndex < pRequest->usNumberOfData; usIndex++)
	{
		// protection
		if (pRequest->sObject[usIndex].hHandle != DEVIO_NO_HANDLE)
		{
			DEVIO_OBJECT_NUMBER usObjectNumber = psDevIODico[pRequest->sObject[usIndex].hHandle].ulObjectNumber;

			usError = DevioRedundancyRouteRealTime(pszSource, &sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usObjectNumber], pRequest->sObject[usIndex].hHandle, DEVIO_DATA_FILE, usPriority);
			if (usError != DEVIO_NO_BD_REFRESH)
				DevIOLogMsg("DevioRedundancyRouteRealTimeFile","Error %u, Name %s, State %u, Value %u", usError,
					sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usObjectNumber].sHeader.aucName, pRequest->sObject[usIndex].usState, pRequest->sObject[usIndex].usState);

			// sauvegarde du fichier binaire
			sprintf(achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, sDevIODb[DEVIO_DATA_FILE].aucName);
   			ulSize = (ULONG)(sDevIODb[DEVIO_DATA_FILE].usSizeofStruct);
			usError = DevIOUnLoadFile(achFileName, DEVIO_DATA_FILE, (PCHAR)(&sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usObjectNumber]), ulSize, usObjectNumber * ulSize, FALSE);
		}
	}

return usError;
}


USHORT DevioRedundancyRouteRealTimeDayTime (PSZ pszSource, PDEVIO_SRV_TIME pRequest, USHORT usPriority)
{
USHORT usError = DEVIO_OK;
ULONG ulSize;
CHAR achFileName[MAX_PATH + 1];

	// descente uniquement lorsque le statut n'est pas NO_BD_REFRESH positionne sur le status de la requete
	// par la fonction DevIODBSetIOTime lorsqu'il n'y a pas de changement
	if (pRequest->usState != DEVIO_NO_BD_REFRESH)
	{
		// protection
		if (pRequest->hHandle != DEVIO_NO_HANDLE)
		{
			DEVIO_OBJECT_NUMBER usObjectNumber = psDevIODico[pRequest->hHandle].ulObjectNumber;

			// avant de descendre les valeurs: verification des caracteristiques
			// donnees unitaires ou en bloc: on retrouve l'equipement et le bloc d'appartenance
			if ((strcmp (pRequest->aucAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.aucAddress)) &&
//				(strcmp (pRequest->aucParameters, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.aucParameters)) &&
				(strcmp (pRequest->aucYearAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucYearAddress)) &&
				(strcmp (pRequest->aucMonthAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucMonthAddress)) &&
				(strcmp (pRequest->aucDayAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucDayAddress)) &&
				(strcmp (pRequest->aucHourAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucHourAddress)) &&
				(strcmp (pRequest->aucMinuteAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucMinuteAddress)) &&
				(strcmp (pRequest->aucSecondAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucSecondAddress)) &&
				(strcmp (pRequest->aucNumDayInWeek, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucNumDayInWeek)) &&
				(strcmp (pRequest->aucNumWeekAddress, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucNumWeekAddress)) &&
				(pRequest->sHeader.sPassport.ulNumEquipment == sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.ulEquipmentNumber) &&
				(pRequest->sHeader.sPassport.ulNumBloc == sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.ulBlocNumber))
			{
				// a priori, l'identification de la donnee est correcte

				usError = DevioRedundancyRouteRealTime(pszSource, &sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber], pRequest->hHandle, DEVIO_DATA_DAY_TIME, usPriority);
				if (usError != DEVIO_NO_BD_REFRESH)
					DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Error %u, Name %s, State %u, Value %u", usError,
						sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeader.aucName, pRequest->usState, pRequest->sDayTime.sTime.ulTimeT);

				// sauvegarde du fichier binaire
				sprintf(achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, sDevIODb[DEVIO_DATA_DAY_TIME].aucName);
   				ulSize = (ULONG)(sDevIODb[DEVIO_DATA_DAY_TIME].usSizeofStruct);
				usError = DevIOUnLoadFile(achFileName, DEVIO_DATA_DAY_TIME, (PCHAR)(&sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber]), ulSize, usObjectNumber * ulSize, FALSE);

			}
			else
			{
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Address: Req=%s Mem=%s", pRequest->aucAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.aucAddress);
/*				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Param: Req=%s Mem=%s", pRequest->aucParameters,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.aucParameters); */
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Year: Req=%s Mem=%s", pRequest->aucYearAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucYearAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Month: Req=%s Mem=%s", pRequest->aucMonthAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucMonthAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Day: Req=%s Mem=%s", pRequest->aucDayAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucDayAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Hour: Req=%s Mem=%s", pRequest->aucHourAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucHourAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Minute: Req=%s Mem=%s", pRequest->aucMinuteAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucMinuteAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Second: Req=%s Mem=%s", pRequest->aucSecondAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucSecondAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","NumDay: Req=%s Mem=%s", pRequest->aucNumDayInWeek,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucNumDayInWeek);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","NumWeek: Req=%s Mem=%s", pRequest->aucNumWeekAddress,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].aucNumWeekAddress);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Equipment: Req=%lu Mem=%lu", pRequest->sHeader.sPassport.ulNumEquipment,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.ulEquipmentNumber);
				DevIOLogMsg("DevioRedundancyRouteRealTimeDayTime","Bloc: Req=%lu Mem=%lu", pRequest->sHeader.sPassport.ulNumBloc,
					sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usObjectNumber].sHeaderIO.ulBlocNumber);
				usError = DEVIO_NO_OK;
			}
		}
	}

return usError;
}


USHORT DevioRedundancyRouteRealTimeHistorical (PSZ pszSource, PDEVIO_SRV_HISTORICAL pRequest, USHORT usPriority, BOOL bUnsollicited)
{
USHORT usError = DEVIO_OK;
ULONG ulSize;
CHAR achFileName[MAX_PATH + 1];
DEVIO_OBJECT_NUMBER usIndex;

	// protection
	if (pRequest->hHandle != DEVIO_NO_HANDLE)
	{
		DEVIO_OBJECT_NUMBER usObjectNumber = psDevIODico[pRequest->hHandle].ulObjectNumber;

		// si requetes de lecture d'historique : nouveau contexte (données non sollicitées pas concernées).
		if (!bUnsollicited)
		{
			usError = DevioRedundancyRouteRealTime(pszSource, &sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber], pRequest->hHandle, DEVIO_DATA_HISTORICAL, usPriority);
			if (usError != DEVIO_NO_BD_REFRESH)
				DevIOLogMsg("DevioRedundancyRouteRealTimeHistorical","Error %u, Name %s, State %u, Context %s", usError,
					sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber].sHeader.aucName, pRequest->usState, pRequest->sHistorical.achIEContext);

			// sauvegarde du fichier binaire
			sprintf(achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, sDevIODb[DEVIO_DATA_HISTORICAL].aucName);
   			ulSize = (ULONG)(sDevIODb[DEVIO_DATA_HISTORICAL].usSizeofStruct);
			usError = DevIOUnLoadFile(achFileName, DEVIO_DATA_HISTORICAL, (PCHAR)(&sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]), ulSize, usObjectNumber * ulSize,FALSE);
		}

		DevIOLogMsg("DevioRedundancyRouteRealTimeHistorical","Binary saving and replicating of %u data", pRequest->usNumberOfData);
		for (usIndex = 0; usIndex < pRequest->usNumberOfData; usIndex++)
		{
			DevioRedundancyRouteData(pszSource, &pRequest->sObject[usIndex], pRequest->sHeader.sPassport.ulNumEquipment, pRequest->sHeader.sPassport.ulNumBloc, usPriority, TRUE);
		}
	}

return (usError);
}


USHORT DevioRedundancyCheckDBSendOpenSem ()
{
USHORT	usError = DEVIO_OK;
CHAR	achSem[MAX_PATH];

	// si le semaphore global de transfert de base n'a pas encore ete ouvert
	if (!hDevIOSendDBRedundancy)
	{
		sprintf (achSem, "Global\\%s%c", DEVIO_HSEM_RD, sDevIOInitialisation.cRedundancy);
		hDevIOSendDBRedundancy = OpenSemaphore( SEMAPHORE_ALL_ACCESS | SEMAPHORE_MODIFY_STATE, FALSE, achSem );
		if( hDevIOSendDBRedundancy )
		{
			DevIOLogMsg( "DevioRedundancyCheckDBSendOpenSem", "Open global semaphore redundancy DB send OK: %s", achSem );
		}
		else
		{
			DWORD dw = GetLastError();
			DevIOLogMsg( "DevioRedundancyCheckDBSendOpenSem", "Error %lu Open global semaphore redundancy DB send: %s", dw, achSem );
			usError = (USHORT)dw;
		}
	}
	
return (usError);
}


USHORT DevioRedundancyAutoConfiguration (VOID)
{
USHORT	usError = DEVIO_OK;
CHAR	achSource[LENMNEMO + 1];

	if ((sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_CLIENT_MAIN)
	&& ((sDevIOInitialisation.sRedundancy == DEVIO_RD_CONFANDTR) ||
		(sDevIOInitialisation.sRedundancy == DEVIO_RD_CONF)))
	{
		if (!DevioRedundancyCheckDBSendOpenSem ())
		{
			sprintf (achSource, "%s", pszDevIONameServeur);

			usError = DevioRedundancyRoute (achSource, DEVIO_RID_RD_DATABASE, &sDevIOInitialisation.lVersionTime, sizeof( LONG ), DEVIO_PRIORITY_HIGHT);

			// attente de la liberation du semaphore global de transfert de base par la redondance
			DevIOLogMsg ("DevioRedundancyAutoConfiguration", "Request global semaphore redundancy DB send (localTime %d)", sDevIOInitialisation.lVersionTime );
			{
				DWORD dwEvent = WaitForSingleObject( hDevIOSendDBRedundancy, SEM_INDEFINITE_WAIT );
				switch(dwEvent)
				{
				case WAIT_FAILED:
					{
						DWORD dw = GetLastError();
						DevIOLogMsg( "DevioRedundancyAutoConfiguration", "ERROR WaitForSingleObject %lu", dw );
						usError = (USHORT)dw;
					}
					break;
				case WAIT_OBJECT_0:
					usError = DEVIO_OK;
					break;
				default:
					{
						DevIOLogMsg( "DevioRedundancyAutoConfiguration", "ERROR WaitForSingleObject %lu", dwEvent );
						usError = (USHORT)dwEvent;
					}
					break;
				}
			}
		}
	}


return (usError);
}


USHORT DevioRedundancyRouteEvent (PSZ pszSource, USHORT usRid, PVOID pRequest, USHORT usPriority)
{
USHORT	usError = DEVIO_OK;
BOOL	bDevioActiveLife = TRUE;

	switch (usRid)
	{
	case DEVIO_RID_READ:
	case DEVIO_RID_WRITE:
	case DEVIO_RID_UNSOLLICITED_READ:
	case DEVIO_RID_UNSOLLICITED_WRITE:
		usError = DevioRedundancyRouteRealTimeData (pszSource, (PDEVIO_SRV_READWRITE)pRequest, usPriority);
		break;

	case DEVIO_RID_READ_DAYTIME:
	case DEVIO_RID_WRITE_DAYTIME:
	case DEVIO_RID_UNSOLLICITED_DAYTIME:
		usError = DevioRedundancyRouteRealTimeDayTime (pszSource, (PDEVIO_SRV_TIME)pRequest, usPriority);
		break;

	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		// Les valeurs des données ne sont pas forcément à jour à ce moment là en mémoire.
		// Attendre qu'elles soient entièrement dépilées de la file d'attente de traitement des valeurs d'historiques
		// par la mise en file d'attente, qui, lorsqu'elle sera dépilée, déclenchera l'envoi à la redondance
		DevIOEnqueueHistoricalRD(pszSource, (PDEVIO_SRV_HISTORICAL)pRequest);
		break;

	case DEVIO_RID_FILE:
	case DEVIO_RID_UNSOLLICITED_FILE:
		break;

	case DEVIO_RID_TASK_HISTORICAL:
	case DEVIO_RID_HISTORICAL_RECORD:
	case DEVIO_RID_CONNECTION:
	case DEVIO_RID_DISCONNECTION:
	case DEVIO_RID_UNSOLLICITED_CONNECTION:
	case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
	case DEVIO_RID_INCOMING_CALL_DESTINATION:
	case DEVIO_RID_EQUIPMENT:
	//case DEVIO_RID_STATUS:
	case DEVIO_RID_EVENT_CHANNEL:
	case DEVIO_RID_EVENT_DATA:
	case DEVIO_RID_EVENT_FILE:
	case DEVIO_RID_EVENT_HISTORICAL:
	case DEVIO_RID_EVENT_IOCTRL:
	case DEVIO_RID_EVENT_CHANNEL_TIME:
	case DEVIO_RID_SEND_WITH_ACK:
	case DEVIO_RID_SEND_WITH_NO_ACK:
	case DEVIO_RID_IOCTRL:
	case DEVIO_RID_UNSOLLICITED_IOCTRL:
	case DEVIO_RID_SEND_WITH_ACK_TIME:
	case DEVIO_RID_SEND_WITH_NO_ACK_TIME:
	case DEVIO_RID_DISCOVERY:
	case DEVIO_RID_DISCOVERY_RECORD:
		break;

	default:
		// les autres cas n'indiquent pas que DevIO est vivant en termes d'activite
		bDevioActiveLife = FALSE;
		break;
	}

	if (bDevioActiveLife)
	{
		// DevIOLogMsg("DevioRedundancyRouteEvent","DevIO active RID %u", usRid);
		sDevIOInitialisation.usDBVersionActiveLife++;
	}

return (usError);
}


USHORT DevioRedundancyStop ()
{
USHORT	usError = DEVIO_OK;
CHAR	achApiricName[LENMNEMO + 1];
USHORT	usRequest = DEVIO_RID_STOP;

	// nom different entre principal (module "attache" a DevIO) et secours (module "independant")
	if (sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_SERVER_BACKUP)
	{
		// sur le secours, une base attend peut etre d'etre transferer sur le principal
		if (!DevioRedundancyCheckDBSendOpenSem ())
		{
			// liberation du semaphore global de transfert de base par la redondance
			DevIOLogMsg ("DevioRedundancyStop", "Clear global semaphore redundancy DB send");
			if( ReleaseSemaphore( hDevIOSendDBRedundancy, 1, NULL ))
			{
				DevIOLogMsg( "DevioRedundancyStop", "Clear global semaphore redundancy DB send" );
			}
			else
			{
				DWORD dw = GetLastError();
				DevIOLogMsg( "DevioRedundancyStop", "ERROR release semaphore %lu", dw );
			}
		}

		sprintf (achApiricName, "%s", DEVIO_REDUNDANCY_SERVER);
	}
	else
	{
		sprintf (achApiricName, "%s%s", pszDevIONameServeur, DEVIO_REDUNDANCY_CLIENT);
	}

	usError = MbxSendL (achApiricName, DEVIO_RID_STOP, &usRequest, sizeof(USHORT), DEVIO_PRIORITY_HIGHT);

return (usError);
}


USHORT DevioRedundancyVersion (LONG lTime)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
CHAR	achLine[MAX_PATH + 1];
FILE	*hFile;

	// ignore uniquement si pas du tout de redondance 
	if (sDevIOInitialisation.sRedundancy != DEVIO_RD_NO)
	{
		// si DevIO est vivant en termes d'activite
		if (sDevIOInitialisation.usDBVersionActiveLife)
		{
			sprintf (achFile, "%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_VERSION);

			hFile = fopen (achFile, "w+t");

			if (hFile)
			{
				sDevIOInitialisation.usDBVersionActiveLife = 0;
				sDevIOInitialisation.lVersionTime = lTime;

				sprintf (achLine, "%ld", lTime);
				fwrite (&achLine, strlen(achLine), 1, hFile);
				fclose (hFile);
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}
	}

return (usError);
}


USHORT DevioRedundancyMessageLife (LONG lTime)
{
USHORT	usError = DEVIO_OK;
CHAR	achApiricName[LENMNEMO + 1];

	// si la redondance surveille DevIO
	if (sDevIOInitialisation.usRDWatchdogDevio)
	{
		// ignore uniquement si pas du tout de redondance 
		if (sDevIOInitialisation.sRedundancy != DEVIO_RD_NO)
		{
			// envoie d'unmessage de vie de DevIO au module de redondance
			if (sDevIOInitialisation.cRedundancy == DEVIO_RD_CHAR_SERVER_BACKUP)
			{
				sprintf (achApiricName, "%s", DEVIO_REDUNDANCY_SERVER);
			}
			else
			{
				sprintf (achApiricName, "%s%s", pszDevIONameServeur, DEVIO_REDUNDANCY_CLIENT);
			}

			//DevIOLogMsg("DevioRedundancyMessageLife","Send redundancy life message %lu", ulTime);												

			usError = MbxSend (achApiricName, DEVIO_RID_RD_LIFE, &lTime, sizeof(ULONG), DEVIO_PRIORITY_HIGHT);
			if (usError)
			{
				DevIOLogMsg ("DevioRedundancyMessageLife", "Error %u send redundancy life message for %s", usError, achApiricName);
			}
		}
	}

return (usError);
}


DWORD WINAPI DevioRedundancyThreadStopRequest (LPVOID unused)
{
_DEVIO_CLIENT_HANDLE	hMyHandle = 0;

	DevIOStop (hMyHandle);

	// arret du serveur DevIO
	exit (0);
}


VOID DevioRedundancyStopRequest ()
{
HANDLE	hThread;
DWORD	dwThreadID;

	// creation d'1 thread pour appeler le STOP pour rcuperer les evts
	hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
								0, 
								DevioRedundancyThreadStopRequest,
								NULL, // paramètres du thread
								0,
								&dwThreadID);
	DevIOLogMsg( "DevioRedundancyStopRequest", "DevIOCreateThread %u : %s", dwThreadID, "DevioRedundancyThreadStopRequest" );

}


BOOL DevioRedundancyCheckStopRequest (UCHAR aucName[], PS_DEVIO_RD_ID psDevioRedundancyID)
{
BOOL	bReturn = FALSE;
//HANDLE	hThread;
//DWORD	dwThradID;

	if (!strcmp(psDevioRedundancyID->achRDDatabase, sDevIOInitialisation.pszDataBase))
	{
		// la base chargee du serveur secours est bien la meme que celle du serveur principal
		// ne pas sauvegarder la base car le module de redondance copie la base du serveur principal
		sDevIOInitialisation.bRDServerBackupStop = TRUE;
		
		bReturn = TRUE;

		DevioRedundancyStopRequest ();
	}

return (bReturn);
}

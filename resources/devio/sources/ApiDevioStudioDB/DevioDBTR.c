/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIODB		                        *
 *   Nom du Sous Module            :										*
 *   Nom du fichier                :										*
 *   Numero de version             : 0.00                                   *
 *   Date de derniere modification : 14/02/02                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *   Ce fichier contient les fonctions permettant de créer la configuration *		
 *																			*
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 14/02/02     |   0.00  |	BG	 | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 * | Date         | Ver.Rev | Verificateur du pseudo-code                 | *
 * |--------------|---------|---------------------------------------------| *
 * | AA/MM/JJ     |   V.00  |  NNN                                        | *
 * |              |         |                                             | *
 ****E5**********************************************************************
 *                                                                          *
 * Liste des fonctions du fichier :                                         *
 *                                                                          *
 ****E6**********************************************************************/


// pour setting i:\deploy\bin\geneconf.dll ou c:\WINNT\system32\geneconf.dll

#define _DEVIODB_

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <winbase.h> 
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include <servren.h>
#include <serv.h>


// includes de l'application
#include "deviodb.h"


#include <DevioDBManagement.h>


// comptage des objects par type
USHORT  usDataNumberInType[DEVIO_MAX_OBJECTS] ;


PCONFDEVIOSTUDIO G_pstConf;

HANDLE hFileStart;

extern DevIODBFlagPeriodicClient (PULONG pulClients, _PDEVIO_OBJECT_HEADER_IO psHeaderIO);


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBInitConfiguration						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Initialisation de la configuration						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszRepConf : répertoire ou est genere la bd       *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRInitConfiguration(LPSTR pszRepConf)
{
	__try
	{
		return(DevIODBInitConfiguration(pszRepConf));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB long DevIODBCTRInitConfiguration(LPSTR pszRepConf)
{
	return(DevIODBInitConfiguration(pszRepConf));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBDebutProg								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Examine si le prog deviostudio n'est pas deja execute	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - BOOL 	: TRUE pas en execution ou FALSE en execution				*
 *																			*
 *   Parametres d'appel :												    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
BOOL __stdcall DevIODBVBTRDebutProg(DEVIODBDEMARRET  *stDem)
{
	__try
	{
		return(DevIODBDebutProg(stDem));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB BOOL DevIODBCTRDebutProg(DEVIODBDEMARRET  *stDem)
{
	return(DevIODBDebutProg(stDem));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBFinProg								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Liberer la mem pour verif du demarrage					*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *																			*
 *   Parametres d'appel :												    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
BOOL __stdcall DevIODBVBTRFinProg()
{
	__try
	{
		return(DevIODBFinProg());
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB BOOL DevIODBCTRFinProg()
{
	return(DevIODBFinProg());
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateInterfCanal						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin Interf canal					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stInterfCanal								        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateInterfCanal(long lIndice,long lNbEnreg,DEVIODBINTERFCANAL  *stInterfCanal, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateInterfCanal(lIndice,lNbEnreg, stInterfCanal, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateInterfCanal(long lIndice,long lNbEnreg,DEVIODBINTERFCANAL *stInterfCanal)
{
	return (DevIODBTRCreateInterfCanal(lIndice,lNbEnreg, stInterfCanal, FALSE));
}
// Fct
long DevIODBTRCreateInterfCanal(long lIndice,long lNbEnreg,DEVIODBINTERFCANAL *stInterfCanal, BOOL bRun)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_CHANNEL_INTERFACE sCanalInterface;
	CHAR	achExecutable[MAX_PATH];
	CHAR	achTmp[MAX_PATH];
	USHORT  usDataNumberInType ;
	CHAR	pszNom[MAX_PATH];
	CHAR	pszArguments[MAX_PATH];
	BOOL	bRetour;
	INT		i;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier interf canal
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_CHANNEL_INTERFACE);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sCanalInterface )) ,SEEK_SET );
			memset( &sCanalInterface, 0, sizeof( sCanalInterface ));
			fwrite( &sCanalInterface, sizeof( sCanalInterface ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				memset(achTmp,0,MAX_PATH);

				bRetour = ConvertStringVB_2_C(stInterfCanal[i].pszNom ,pszNom);
				bRetour = ConvertStringVB_2_C(stInterfCanal[i].pszFichier,achTmp );
				bRetour = ConvertStringVB_2_C(stInterfCanal[i].pszArguments ,pszArguments );
				
				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
						usDataNumberInType = (USHORT)i;
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sCanalInterface)),SEEK_SET);
						usDataNumberInType = (USHORT)lIndice;
					}
					// RAZ data
					memset(&sCanalInterface,0,sizeof(sCanalInterface));

					// nom 
					strcpy(sCanalInterface.sHeader.aucName , pszNom );
					// handle
					sCanalInterface.sHeader.hHandle = stInterfCanal[i].lHandle ;

					// Si ce n'est pas la "NULLE" entité de ce type ...qui est toujours la première de ce type
					if(usDataNumberInType != 0 )
					{
						// on extrait le nom de l'exe sans le chemin
						DevIoRecupExe ( achTmp, achExecutable);

						// fichier a executer
						strcpy(sCanalInterface.aucDirFile, achExecutable );

						// arguments
						strcpy(sCanalInterface.aucArguments, pszArguments );

						// type canal
						sCanalInterface.usType = (USHORT)stInterfCanal[i].lType ;

						// Ecran
						sCanalInterface.bScreen = stInterfCanal[i].bEcran ;

						// statut de communication
						sCanalInterface.sHeader.usStatus = DEVIO_OK;
						// lien vers les routages. Non considérés pour un canal;
						sCanalInterface.sHeader.psOutputLink			= NULL;

						// even familly
						sCanalInterface.sHeader.usEvenFamilly = (USHORT)stInterfCanal[i].usEvt ;

						// affecte client pour les abonnees
						sCanalInterface.sHeader.ulClients  = DevIODBAbonnees(
															stInterfCanal[i].bOpc,
															stInterfCanal[i].bDDE ,
															stInterfCanal[i].bArchive,
															stInterfCanal[i].bSNMP );

						sCanalInterface.sHeader.pExtension = NULL;

						sCanalInterface.sHeader.psFctCallBack = NULL;

						sCanalInterface.sHeader.sTime.ulTimeT = 0;
						sCanalInterface.sHeader.sTime.usMs = 0;
					}
					else
					{
						// type canal (pas 0 !!!!!)
						sCanalInterface.usType = (USHORT)stInterfCanal[i].lType ;
					}

					fwrite(&sCanalInterface,sizeof(sCanalInterface),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sCanalInterface.sHeader.aucName, DEVIO_CHANNEL_INTERFACE, &sCanalInterface, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateParamCanal						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin param canal						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stParamCanal								        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateParamCanal(long lIndice,long lNbEnreg,DEVIODBPARAMCANAL  *stParamCanal, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateParamCanal(lIndice,lNbEnreg, stParamCanal, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateParamCanal(long lIndice,long lNbEnreg,DEVIODBPARAMCANAL  *stParamCanal)
{
	return (DevIODBTRCreateParamCanal(lIndice,lNbEnreg, stParamCanal, FALSE));
}
// Fct
long DevIODBTRCreateParamCanal(long lIndice,long lNbEnreg,DEVIODBPARAMCANAL  *stParamCanal, BOOL bRun)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_CHANNEL_PARAMETERS sCanalParam;
	USHORT  usDataNumberInType ;
	CHAR	pszNom[MAX_PATH];
	CHAR	pszParameter[MAX_PATH];
	BOOL	bRetour;
	INT		i;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier param canal
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_CHANNEL_PARAMETERS);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sCanalParam )) ,SEEK_SET );
			memset( &sCanalParam, 0, sizeof( sCanalParam ));
			fwrite( &sCanalParam, sizeof( sCanalParam ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stParamCanal[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stParamCanal[i].pszParameter ,pszParameter );

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
						usDataNumberInType = (USHORT)i;
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sCanalParam)),SEEK_SET);
						usDataNumberInType = (USHORT)lIndice;
					}
					// RAZ data
					memset(&sCanalParam,0,sizeof(sCanalParam));

					// nom 
					strcpy(sCanalParam.sHeader.aucName , pszNom );
					// handle
					sCanalParam.sHeader.hHandle = stParamCanal[i].lHandle ;

					// Si ce n'est pas la "NULLE" entité de ce type ...qui est toujours la première de ce type
					if(usDataNumberInType != 0 )
					{
						// parameter
						strcpy(sCanalParam.aucParameters, pszParameter  );

						// vitesse
						sCanalParam.ulSpeed = (ULONG)stParamCanal[i].lSpeed ;

						// paritee
						sCanalParam.usParity = (USHORT)stParamCanal[i].usParity ;

						// stop bits
						sCanalParam.usStopBits = (USHORT)stParamCanal[i].usStopBit ;

						// donnees
						sCanalParam.usData = (USHORT)stParamCanal[i].usData ;

						// delais d'inactivite
						sCanalParam.ulInactivityDetectionDelay = (USHORT)stParamCanal[i].lInactivite ;

						// time out
						sCanalParam.ulTimeOutSession = stParamCanal[i].lTimeOut ;

						// byRtsControl
						sCanalParam.byRtsFlowControl = stParamCanal[i].byRtsControl;

						//bCtsFlowControl
						sCanalParam.bCtsFlowControl = stParamCanal[i].bCtsFlowControl;

						//bDsrFlowControl
						sCanalParam.bDsrFlowControl = stParamCanal[i].bDsrFlowControl;

						//byDtrFlowControl
						sCanalParam.byDtrFlowControl = stParamCanal[i].byDtrFlowControl;

						//bDsrSensitivity
						sCanalParam.bDsrSensitivity = stParamCanal[i].bDsrSensitivity;

						//TXContinueOnXoff
						sCanalParam.TXContinueOnXoff = stParamCanal[i].TXContinueOnXoff;

						//bOutXonXoff
						sCanalParam.bOutXonXoff = stParamCanal[i].bOutXonXoff;

						//bInXonXoff
						sCanalParam.bInXonXoff = stParamCanal[i].bInXonXoff;

						//bErrorChar
						sCanalParam.bErrorChar = stParamCanal[i].bErrorChar;

						//bNull
						sCanalParam.bNull = stParamCanal[i].bNull;

						//usXonLimit
						sCanalParam.usXonLimit= (USHORT)stParamCanal[i].usXonLimit;

						//usXoffLimit
						sCanalParam.usXoffLimit= (USHORT)stParamCanal[i].usXoffLimit;

						//byXonChar
						sCanalParam.byXonChar= stParamCanal[i].byXonChar;

						//byXoffChar
						sCanalParam.byXoffChar= stParamCanal[i].byXoffChar;

						//byErrorChar
						sCanalParam.byErrorChar= stParamCanal[i].byErrorChar;

						//byEofChar
						sCanalParam.byEofChar= stParamCanal[i].byEofChar;

						//byEvtChar
						sCanalParam.byEvtChar= stParamCanal[i].byEvtChar;

						// even familly
						sCanalParam.sHeader.usEvenFamilly = (USHORT)stParamCanal[i].usEvt ;

						// affecte client pour les abonnees
						sCanalParam.sHeader.ulClients  = DevIODBAbonnees(
															stParamCanal[i].bOpc,
															stParamCanal[i].bDDE ,
															stParamCanal[i].bArchive,
															stParamCanal[i].bSNMP  );

						sCanalParam.sHeader.usStatus = DEVIO_OK;

						// initialiser par le serveur.
						sCanalParam.sHeader.pExtension = NULL;
						sCanalParam.sHeader.psFctCallBack = NULL;
						sCanalParam.sHeader.psOutputLink			= NULL;

						sCanalParam.sHeader.sTime.ulTimeT = 0;
						sCanalParam.sHeader.sTime.usMs = 0;
					}

					fwrite(&sCanalParam,sizeof(sCanalParam),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sCanalParam.sHeader.aucName, DEVIO_CHANNEL_PARAMETERS, &sCanalParam, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateCarte							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin carte							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stCarte									        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateCarte(long lIndice,long lNbEnreg,DEVIODBCARTE  *stCarte, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateCarte(lIndice,lNbEnreg, stCarte, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateCarte(long lIndice,long lNbEnreg,DEVIODBCARTE  *stCarte)
{
	return (DevIODBTRCreateCarte(lIndice,lNbEnreg, stCarte, FALSE));
}
// Fct
long DevIODBTRCreateCarte(long lIndice,long lNbEnreg,DEVIODBCARTE  *stCarte, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
_DEVIO_BOARD sCarte;
USHORT  usDataNumberInType ;
CHAR	pszNom[MAX_PATH];
CHAR	pszAdresse[MAX_PATH];
CHAR	pszParameter[MAX_PATH];
BOOL	bRetour;
INT		i;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_BOARD);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// pour tous les enreg
		for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
		{
			memset(sCarte.aucAddress,0,DEVIO_LEN_ADDRESS);
			memset(sCarte.sHeader.aucName ,0,DEVIO_LEN_OBJECT_NAME);
			memset(sCarte.aucParameters,0,DEVIO_LEN_PARAMETERS);

			bRetour = ConvertStringVB_2_C(stCarte[i].pszNom,pszNom);
			bRetour = ConvertStringVB_2_C(stCarte[i].pszAdresse ,pszAdresse);
			bRetour = ConvertStringVB_2_C(stCarte[i].pszParameter ,pszParameter );

			if(bRetour)
			{
				// si compile complete
				if(lIndice == DEVIO_UNSIGNIFIANT_L)
				{
					// on se positionne à la fin
					fseek(pFic,0,SEEK_END);
					usDataNumberInType = (USHORT)i;
				}
				else
				{
					// on se positionne à l'indice demande
					fseek(pFic,(lIndice  * sizeof(sCarte)),SEEK_SET);
					usDataNumberInType = (USHORT)lIndice;
				}
				// RAZ data
				memset(&sCarte,0,sizeof(sCarte));

				// Nom
				strcpy(sCarte.sHeader.aucName , pszNom );

				// handle
				sCarte.sHeader.hHandle = stCarte[i].lHandle ;

				// Si ce n'est pas la "NULLE" entité de ce type ...qui est toujours la première de ce type
				if(usDataNumberInType != 0 )
				{
					// Adresse
					strcpy(sCarte.aucAddress, pszAdresse );

					// Parameter
					strcpy(sCarte.aucParameters, pszParameter );

					// Type
					sCarte.usType = (USHORT)stCarte[i].usType ;

					sCarte.sHeader.usStatus			= DEVIO_OK;

					// even familly
					sCarte.sHeader.usEvenFamilly = (USHORT)stCarte[i].usEvt ;

					// affecte client pour les abonnees
					sCarte.sHeader.ulClients  = DevIODBAbonnees(
														stCarte[i].bOpc,
														stCarte[i].bDDE ,
														stCarte[i].bArchive,
														stCarte[i].bSNMP );
					
					sCarte.sHeader.pExtension    = NULL;
					sCarte.sHeader.psFctCallBack = NULL;
					sCarte.sHeader.psOutputLink	 = NULL;

					sCarte.sHeader.sTime.ulTimeT = 0;
					sCarte.sHeader.sTime.usMs = 0;
				}
				
				fwrite(&sCarte,sizeof(sCarte),1,pFic);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sCarte.sHeader.aucName, DEVIO_BOARD, &sCarte, &sDevIOId);
		}

	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateCanal							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin canal							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stCanal											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateCanal(long lIndice,long lNbEnreg,DEVIODBCANAL  *stCanal, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateCanal(lIndice,lNbEnreg, stCanal, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateCanal(long lIndice,long lNbEnreg,DEVIODBCANAL  *stCanal)
{
	return (DevIODBTRCreateCanal(lIndice,lNbEnreg, stCanal, FALSE));
}
// Fct
long DevIODBTRCreateCanal(long lIndice,long lNbEnreg,DEVIODBCANAL  *stCanal, BOOL bRun)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_CHANNEL sCanal;
	INT	i,y;
	USHORT	usDataNumberInType;
	CHAR	pszParam1[MAX_PATH];
	CHAR	pszParam2[MAX_PATH];
	CHAR	pszParam3[MAX_PATH];
	CHAR	pszParam4[MAX_PATH];
	CHAR	pszParam5[MAX_PATH];
	CHAR	pszParam6[MAX_PATH];
	CHAR	pszParam7[MAX_PATH];
	CHAR	pszParam8[MAX_PATH];
	CHAR	pszNom[MAX_PATH];
	CHAR	pszAdresse[MAX_PATH];
	CHAR	pszParameter[MAX_PATH];
	CHAR	pszArguments[MAX_PATH];
	BOOL	bRetour ;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_CHANNEL);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sCanal )) ,SEEK_SET );
			memset( &sCanal, 0, sizeof( sCanal ));
			fwrite( &sCanal, sizeof( sCanal ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stCanal[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszAdresse ,pszAdresse);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParameter ,pszParameter );
				bRetour = ConvertStringVB_2_C(stCanal[i].pszArg ,pszArguments);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam1 ,pszParam1);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam2 ,pszParam2);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam3 ,pszParam3);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam4 ,pszParam4);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam5 ,pszParam5);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam6 ,pszParam6);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam7 ,pszParam7);
				bRetour = ConvertStringVB_2_C(stCanal[i].pszParam8 ,pszParam8);

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
						usDataNumberInType = (USHORT)i;
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sCanal)),SEEK_SET);
						usDataNumberInType = (USHORT)lIndice;
					}
					// RAZ data
					memset(&sCanal,0,sizeof(sCanal));

					// Nom
					strcpy(sCanal.sHeader.aucName , pszNom );

					// handle
					sCanal.sHeader.hHandle = stCanal[i].lHandle ;

					// Si ce n'est pas la "NULLE" entité de ce type ...qui est toujours la première de ce type
					if(usDataNumberInType != 0 )
					{
						// parameter
						strcpy(sCanal.aucParameters, pszParameter );

						// arguments
						strcpy(sCanal.aucArguments, pszArguments );

						// Adresse
						strcpy(sCanal.aucAddress, pszAdresse );

						// Ecran
						sCanal.bScreen = stCanal[i].bEcran ;

						// num interf canal
						sCanal.usChannelInterfaceNumber = (USHORT)stCanal[i].lNumInterfCanal ;

						// num carte
						sCanal.usBoardNumber = (USHORT)stCanal[i].lNumCarte ;

						// num param canal
						sCanal.usChannelParametersNumber = (USHORT)stCanal[i].lNumParamCanal ;

						// handle window
						sCanal.hWntHandle = NULL ;

						// ?? c'est le numéro d'appel du canal considéré...
						// adresse d'appel 
						sCanal.aucCallAddress[0] = 0;
					
						sCanal.sHeader.usStatus		= DEVIO_OK;

						// even familly
						sCanal.sHeader.usEvenFamilly = (USHORT)stCanal[i].usEvt ;

						// affecte client pour les abonnees
						sCanal.sHeader.ulClients  = DevIODBAbonnees(
															stCanal[i].bOpc,
															stCanal[i].bDDE ,
															stCanal[i].bArchive,
															stCanal[i].bSNMP );

						// Interf eq liees
						for(y=0;y<DEVIO_MAX_INCOMING_CALL_DESTINATION;y++)
						{
							sCanal.ausEquipmentInterfaceNumber[y]=
								(USHORT)stCanal[i].TabIDEI[y];
						}

						// affectation param IE 1
						strcpy(sCanal.aucEquipmentInterfaceParameters[0], pszParam1);

						// affectation param IE 2
						strcpy(sCanal.aucEquipmentInterfaceParameters[1], pszParam2);

						// affectation param IE 3
						strcpy(sCanal.aucEquipmentInterfaceParameters[2], pszParam3);

						// affectation param IE 4
						strcpy(sCanal.aucEquipmentInterfaceParameters[3], pszParam4);

						// affectation param IE 5
						strcpy(sCanal.aucEquipmentInterfaceParameters[4], pszParam5);

						// affectation param IE 6
						strcpy(sCanal.aucEquipmentInterfaceParameters[5], pszParam6);

						// affectation param IE 7
						strcpy(sCanal.aucEquipmentInterfaceParameters[6], pszParam7);

						// affectation param IE 8
						strcpy(sCanal.aucEquipmentInterfaceParameters[7], pszParam8);


						sCanal.sHeader.pExtension = NULL;
						sCanal.sHeader.psFctCallBack = NULL;
						sCanal.sHeader.psOutputLink			= NULL;


						sCanal.sHeader.sTime.ulTimeT = 0;
						sCanal.sHeader.sTime.usMs = 0;
					}

					fwrite(&sCanal,sizeof(sCanal),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sCanal.sHeader.aucName, DEVIO_CHANNEL, &sCanal, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateInterfEq							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin Interf Equip					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stInterfEq								        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateInterfEq(long lIndice,long lNbEnreg,DEVIODBINTERFEQ  *stInterfEq, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateInterfEq(lIndice,lNbEnreg, stInterfEq, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateInterfEq(long lIndice,long lNbEnreg,DEVIODBINTERFEQ *stInterfEq)
{
	return (DevIODBTRCreateInterfEq(lIndice,lNbEnreg, stInterfEq, FALSE));
}
// Fct
long DevIODBTRCreateInterfEq(long lIndice,long lNbEnreg,DEVIODBINTERFEQ *stInterfEq, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
_DEVIO_EQUIPMENT_INTERFACE sInterfaceEq;
CHAR	achExecutable[MAX_PATH];
CHAR	achTmp[MAX_PATH];
USHORT	usDataNumberInType;
long i;
BOOL bRetour;
CHAR	pszNom[MAX_PATH];
CHAR	pszAdresse[MAX_PATH];
CHAR	pszArguments[MAX_PATH];
_DEVIO_ID sDevIOId;


	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_EQUIPMENT_INTERFACE);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sInterfaceEq )) ,SEEK_SET );
			memset( &sInterfaceEq, 0, sizeof( sInterfaceEq ));
			fwrite( &sInterfaceEq, sizeof( sInterfaceEq ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				memset(achTmp, 0, MAX_PATH);

				bRetour = ConvertStringVB_2_C(stInterfEq[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stInterfEq[i].pszAdresse ,pszAdresse);
				bRetour = ConvertStringVB_2_C(stInterfEq[i].pszFichier, achTmp);
				bRetour = ConvertStringVB_2_C(stInterfEq[i].pszArguments,pszArguments);
				

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
						usDataNumberInType = (USHORT)i;
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sInterfaceEq)),SEEK_SET);
						usDataNumberInType = (USHORT)lIndice;
					}
					// RAZ data
					memset(&sInterfaceEq,0,sizeof(sInterfaceEq));

					// Nom
					strcpy(sInterfaceEq.sHeader.aucName , pszNom );

					// handle
					sInterfaceEq.sHeader.hHandle = stInterfEq[i].lHandle ;

					// Si ce n'est pas la "NULLE" entité de ce type ...qui est toujours la première de ce type
					if(usDataNumberInType != 0 )
					{
						// on extrait le nom de l'exe sans le chemin
						DevIoRecupExe (achTmp , achExecutable);

						// fichier a executer
						strcpy(sInterfaceEq.aucDirFile, achExecutable );

						// arguments
						strcpy(sInterfaceEq.aucArguments, pszArguments );

						// adresse esclaves
						strcpy(sInterfaceEq.aucSlaves, pszAdresse );

						// nb max service
						sInterfaceEq.usNbMaxServices = (USHORT)stInterfEq[i].usNbMaxService ;

						// max tentatives
						sInterfaceEq.usMaxRetry = (USHORT)stInterfEq[i].usNbMaxTentative  ;

						// time out
						sInterfaceEq.ulTimeOut = stInterfEq[i].lTimeOut ;

						// Ecran
						sInterfaceEq.bScreen = stInterfEq[i].bEcran  ;

						// num carte
						sInterfaceEq.usBoardNumber = (USHORT)stInterfEq[i].lNumCarte ;

						// init par def 
						// periode access
						sInterfaceEq.pPeriodicAcces = NULL;

						// nb service courant
						sInterfaceEq.usNbCurrentServices = 0;

						// handle window
						sInterfaceEq.hWntHandle = NULL;


						sInterfaceEq.sHeader.usStatus		= DEVIO_OK;


						// even familly
						sInterfaceEq.sHeader.usEvenFamilly = (USHORT)stInterfEq[i].usEvt ;


						// affecte client pour les abonnees
						sInterfaceEq.sHeader.ulClients  = DevIODBAbonnees(
															stInterfEq[i].bOpc,
															stInterfEq[i].bDDE ,
															stInterfEq[i].bArchive,
															stInterfEq[i].bSNMP );


						sInterfaceEq.sHeader.pExtension = NULL;
						sInterfaceEq.sHeader.psFctCallBack = NULL;
						// queues for periodic Read & write
						sInterfaceEq.pPeriodicAcces = NULL ;
						sInterfaceEq.sHeader.psOutputLink			= NULL;

						sInterfaceEq.sHeader.sTime.ulTimeT = 0;
						sInterfaceEq.sHeader.sTime.usMs = 0;
					}

					fwrite(&sInterfaceEq,sizeof(sInterfaceEq),1,pFic);

				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sInterfaceEq.sHeader.aucName, DEVIO_EQUIPMENT_INTERFACE, &sInterfaceEq, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateEq								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  Equip							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stEq												*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateEq(long lIndice,long lNbEnreg,DEVIODBEQ  *stEq, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateEq( lIndice,lNbEnreg,stEq, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateEq(long lIndice,long lNbEnreg,DEVIODBEQ *stEq)
{
	return (DevIODBTRCreateEq(lIndice,lNbEnreg, stEq, FALSE));
}
// Fct
long DevIODBTRCreateEq(long lIndice,long lNbEnreg,DEVIODBEQ *stEq, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
CHAR	pszAdresseTel[MAX_PATH];
CHAR	pszAdresse[MAX_PATH];
CHAR	pszParameter[MAX_PATH];
CHAR	pszNom[MAX_PATH];
FILE    *pFic ;
_DEVIO_EQUIPMENT sEq;
int i,y ;
BOOL	bRetour ;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_EQUIPMENT);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sEq )) ,SEEK_SET );
			memset( &sEq, 0, sizeof( sEq ));
			fwrite( &sEq, sizeof( sEq ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stEq[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stEq[i].pszAdresse ,pszAdresse);
				bRetour = ConvertStringVB_2_C(stEq[i].pszParameter  ,pszParameter );

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sEq)),SEEK_SET);
					}
					// RAZ data
					memset(&sEq,0,sizeof(sEq));

					// adresse
					strcpy(sEq.aucAddress, pszAdresse );

					// parameter
					strcpy(sEq.aucParameters, pszParameter );

					// Type
					sEq.usLinkType = (USHORT) stEq[i].usType ;

					// Time out 
					sEq.ulTimeOut = stEq[i].lTimeOut;

					// max tentatives
					sEq.usMaxRetry = (USHORT) stEq[i].usNbMaxTentative ;

					// num interf eq
					sEq.usEquipmentInterfaceNumber = (USHORT)stEq[i].lNumInterfEq ;

					// association entre paramètre de com et canaux pouvant être utilisés pour le dialogue 
					// équipement.
					// et adresses de connexion
					for (y = 0 ; (y<DEVIO_MAX_CHANNEL_EQ)&& (usErreur == DEVIO_RETOUR_OK); y++)
					{
						// les num param canaux
						sEq.ausChannelParametersNumber[y]= (USHORT) stEq[i].lNumParamCanal[y];
						sEq.ausChannelNumber[y]= (USHORT) stEq[i].lNumCanal[y];
						bRetour = ConvertStringVB_2_C(stEq[i].pszAdresseTel[y],pszAdresseTel);
						memset(sEq.aucCallAddress[y], 0, DEVIO_LEN_CALL_ADDRESS);
						// si pas d'erreur 
						if(bRetour)
						{
							strcpy (sEq.aucCallAddress[y], pszAdresseTel);
						}
						else
						{
							usErreur = DEVIO_RETOUR_OK;
						}
					}

					// init par def 
					// Canal COM1=0, COM2=1...in use : 0xffff : Non connecté.
					sEq.usChannelNumberInUse = DEVIO_UNSIGNIFIANT ;
					// Connection state DEVIO_BUSY, DEVIO_CONNECT, DEVIO_DISCONNECT
					//@@ le 7/10/2002 pour autoconnexion ED sEq.usStateConnection  = DEVIO_UNSIGNIFIANT  ;

					// handle
					sEq.sHeader.hHandle = stEq[i].lHandle ;

					// nom
					strcpy(sEq.sHeader.aucName , pszNom );

					if(stEq[i].bConnectPhysique)
					{
						// l'équipement est considréer déconneté, dès lancement, 
						// puisque nécessite une connexion physique
						sEq.sHeader.usStatus   = DEVIO_DISCONNECTION;
						//@@ le 7/10/2002 pour autoconnexion ED
						sEq.usStateConnection  = DEVIO_DISCONNECTION;
					}
					else
					{
						sEq.sHeader.usStatus   = DEVIO_CONNECTION;
						//@@ le 7/10/2002 pour autoconnexion ED
						sEq.usStateConnection  = DEVIO_CONNECTION;

					}


					// even familly
					sEq.sHeader.usEvenFamilly = (USHORT)stEq[i].usEvt ;

					// affecte client pour les abonnees
					sEq.sHeader.ulClients  = DevIODBAbonnees(
														stEq[i].bOpc,
														stEq[i].bDDE ,
														stEq[i].bArchive,
														stEq[i].bSNMP );


					sEq.sHeader.pExtension = NULL;
					sEq.sHeader.psFctCallBack = NULL;

					sEq.sHeader.sTime.ulTimeT = 0;
					sEq.sHeader.sTime.usMs = 0;

					// si ps d'erreur
					if(usErreur ==DEVIO_RETOUR_OK)
					{
						fwrite(&sEq,sizeof(sEq),1,pFic);
					}
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}
		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sEq.sHeader.aucName, DEVIO_EQUIPMENT, &sEq, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateDonnees							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  Donnees (un fichier par type)	*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stDonnees											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateDonnees(long lIndice,long lNbEnreg,DEVIODBDONNEES  *stDonnees, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateDonnees( lIndice,lNbEnreg,stDonnees, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateDonnees(long lIndice,long lNbEnreg,DEVIODBDONNEES *stDonnees)
{
	return (DevIODBTRCreateDonnees( lIndice,lNbEnreg,stDonnees, FALSE));
}
// Fct
long DevIODBTRCreateDonnees(long lIndice,long lNbEnreg,DEVIODBDONNEES *stDonnees, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
struct s_DEVIO_DATA sDonnees;
USHORT  usType ; 
USHORT  usTypeOld = 0 ; 
long i;
FILE    *pFic = NULL;
CHAR	pszTmp[MAX_PATH+1];
_DEVIO_ID sDevIOId;
BOOL bDelete = FALSE;

	// RAZ data
	memset(&sDonnees,0,sizeof(sDonnees));

	// securite
	if( lNbEnreg > 0 )
		usTypeOld = (USHORT)stDonnees[0].usType; 

	// -1 correspond a 1 effacement
	if( lNbEnreg == -1 )
	{
		usTypeOld = (USHORT)stDonnees[0].usType;
		bDelete = TRUE;
		lNbEnreg = 1;
	}

	// pour tous les enreg Et pas d'erreur
	for(i=0; (i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK);i++)
	{
		usType = (USHORT)stDonnees[i].usType;

		// si plusieurs elts alors c'est un tableau
		if (stDonnees[i].usNbElt > 1)
		{
			if (usType != DEVIO_DATA_STRING) 
			{
				usType = DEVIO_DATA_ARRAY;
			}
		}

		// si changement de type 
		if(usType != usTypeOld)
		{
			// securite
			if(pFic)
			{
				// fermeture du fichier du type precedent
				fclose(pFic);
				pFic = NULL;
				usTypeOld = usType; 
			}
		}

		// suivant le type de donnees
		switch(usType )
		{
		case DEVIO_DATA_BOOL:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_BOOL);

			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			// sDonnees.sDefaultValue.b  = (BOOL)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.b = 0;
			sDonnees.sElectricalValue.b = 0;
			sDonnees.sDelta.b = 0;
			break;
		case DEVIO_DATA_BYTE:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_BYTE);
			sDonnees.sDelta.by =(BYTE)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.by  = (BYTE)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.by = 0;
			sDonnees.sElectricalValue.by = 0;
			break;
		case DEVIO_DATA_CHAR:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_CHAR);
			sDonnees.sDelta.c  =(CHAR)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.c   = (CHAR)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.c = 0;
			sDonnees.sElectricalValue.c = 0;
			break;
		case DEVIO_DATA_UCHAR:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_UCHAR);
			sDonnees.sDelta.uc   =(UCHAR)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.uc    = (UCHAR)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.uc = 0;
			sDonnees.sElectricalValue.uc = 0;
			break;
		case DEVIO_DATA_USHORT:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_USHORT);
			sDonnees.sDelta.us =(USHORT)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.us = (USHORT)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.us = 0;
			sDonnees.sElectricalValue.us = 0;
			break;
		case DEVIO_DATA_SHORT:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_SHORT);
			sDonnees.sDelta.s =(SHORT)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.s = (SHORT)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.s = 0;
			sDonnees.sElectricalValue.s = 0;
			break;
		case DEVIO_DATA_UINT:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_UINT);
			sDonnees.sDelta.ui  =(UINT)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.ui = (UINT)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.ui = 0;
			sDonnees.sElectricalValue.ui = 0;
			break;
		case DEVIO_DATA_INT:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_INT);
			sDonnees.sDelta.i  =(INT)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.i = (INT)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.i = 0;
			sDonnees.sElectricalValue.i = 0;
			break;
		case DEVIO_DATA_ULONG:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_ULONG);
			sDonnees.sDelta.ul   =(ULONG)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.ul  = (ULONG)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.ul = 0;
			sDonnees.sElectricalValue.ul = 0;
			break;
		case DEVIO_DATA_LONG:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_LONG);
			sDonnees.sDelta.l   =(LONG)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.l  = (LONG)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.l = 0;
			sDonnees.sElectricalValue.l = 0;
			break;
		case DEVIO_DATA_FLOAT:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_FLOAT);
			sDonnees.sDelta.f    =(FLOAT)stDonnees[i].dDelta ;
			//ED le 11/4/2006 : pour les E/S avec formule => toujours DOUBLE
			//sDonnees.sDefaultValue.f   = (FLOAT)stDonnees[i].dValDem ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.f = 0;
			sDonnees.sElectricalValue.f = 0;
			break;
		case DEVIO_DATA_DOUBLE:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_DOUBLE);
			sDonnees.sDelta.d  =(DOUBLE)stDonnees[i].dDelta ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			sDonnees.sPhysicalValue.d = 0;
			sDonnees.sElectricalValue.d = 0;
			break;

		case DEVIO_DATA_ARRAY:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_ARRAY);
			sDonnees.sDelta.d  =(DOUBLE)stDonnees[i].dDelta ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			// on presise le type dans sValue;
			sDonnees.sElectricalValue.sBuffer.pvData = NULL;
			sDonnees.sElectricalValue.sBuffer.usObjectType = (USHORT)stDonnees[i].usType;
			// on presise le type dans sDefaultValue;
			sDonnees.sDefaultValue.sBuffer.pvData = NULL;
			sDonnees.sDefaultValue.sBuffer.usObjectType = (USHORT)stDonnees[i].usType;

			// suivant le type on affecte la Taille
			switch(stDonnees[i].usType)
			{
			case DEVIO_DATA_BOOL:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(BOOL)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(BOOL)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_BYTE:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(BYTE)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(BYTE)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_CHAR:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(CHAR)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(CHAR)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_UCHAR:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(UCHAR)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(UCHAR)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_USHORT:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(USHORT)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(USHORT)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_SHORT:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(SHORT)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(SHORT)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_UINT:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(UINT)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(UINT)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_INT:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(INT)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(INT)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_ULONG:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(ULONG)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(ULONG)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_LONG:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(LONG)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(LONG)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_FLOAT:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(FLOAT)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(FLOAT)*stDonnees[i].usNbElt ;
				break;
			case DEVIO_DATA_DOUBLE:
				sDonnees.sElectricalValue.sBuffer.usLength = sizeof(DOUBLE)*stDonnees[i].usNbElt ;
				sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(DOUBLE)*stDonnees[i].usNbElt ;
				break;
			}

			// ED05122005 : au départ, le physique est identique à l'électrique..
			sDonnees.sPhysicalValue = sDonnees.sElectricalValue;

			// affectation de la taille buffer par defaut
			sDonnees.sDefaultValue.sBuffer.usLength = sDonnees.sPhysicalValue.sBuffer.usLength;
			sDonnees.sDefaultValue.sBuffer.usLengthMax = sDonnees.sPhysicalValue.sBuffer.usLengthMax;
			break;

		case DEVIO_DATA_STRING:
			sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DATA_STRING);
			sDonnees.sDelta.d  =(DOUBLE)stDonnees[i].dDelta ;
			sDonnees.sDefaultValue.d    = (DOUBLE)stDonnees[i].dValDem ;
			// on presise le type dans sValue;
			sDonnees.sElectricalValue.sBuffer.pvData = NULL;
			sDonnees.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			// on affecte la Taille
			sDonnees.sElectricalValue.sBuffer.usLength = sizeof(USHORT)*stDonnees[i].usNbElt ;
			sDonnees.sElectricalValue.sBuffer.usLengthMax  = sizeof(USHORT)*stDonnees[i].usNbElt ;
			// affectation de la taille buffer par defaut
			sDonnees.sDefaultValue.sBuffer = sDonnees.sElectricalValue.sBuffer;

			// ED05122005 : au départ, le physique est identique à l'électrique..
			sDonnees.sPhysicalValue = sDonnees.sElectricalValue; ;

			break;
		}
		// ouverture du fichier 
		// si fichier pas ouvert 
		if(pFic == NULL)
		{
			// si l'indice est unsignifiant cela signifie que c'est une compilation complete
			if(lIndice == DEVIO_UNSIGNIFIANT_L)
			{
				pFic  = fopen(achFichier,"a+b");
			}
			else
			{
				// ouverture du fichier pour modification
				pFic  = fopen(achFichier,"a");

				if(pFic)
				{
					fclose(pFic);
				}
				pFic = fopen(achFichier,"r+b");
			}
		}

		// si ouverture OK 
		if (pFic != NULL)
		{
			// si compile complete
			if(lIndice == DEVIO_UNSIGNIFIANT_L)
			{
				// on se positionne à la fin
				fseek(pFic,0,SEEK_END);
			}
			else
			{
				// on se positionne à l'indice demande
				fseek(pFic,(lIndice  * sizeof(sDonnees)),SEEK_SET);
			}

			if( !bDelete )
			{
				memset(sDonnees.sHeaderIO.aucAddress ,0,DEVIO_LEN_ADDRESS);
				memset(sDonnees.sHeaderIO.aucParameters  ,0,DEVIO_LEN_OBJECT_PARAMETERS);
				memset(sDonnees.sHeader.aucName ,0,DEVIO_LEN_OBJECT_NAME);

				if(ConvertStringVB_2_C(stDonnees[i].pszAdresse , pszTmp))
				{
					// adresse
					strcpy(sDonnees.sHeaderIO.aucAddress , pszTmp);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}

				if(ConvertStringVB_2_C(stDonnees[i].pszParam  , pszTmp))
				{
					// parametre
					strcpy(sDonnees.sHeaderIO.aucParameters , pszTmp);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
				// Num Eq 
				sDonnees.sHeaderIO.usEquipmentNumber = (USHORT)stDonnees[i].lNumEq ;

				// num bloc
				//?? si pas de bloc ??
				sDonnees.sHeaderIO.usBlocNumber = (USHORT)stDonnees[i].lNumBloc ;
				//sDonnees.sHeaderIO.usBlocNumber = (USHORT)DEVIO_UNSIGNIFIANT ;

				// type IO E,S,ES
				sDonnees.sHeaderIO.usIOType = (USHORT)stDonnees[i].usIOType ;

				// init de la periode
				sDonnees.sHeaderIO.ulPeriodicity = stDonnees[i].lPeriode ;

				// handle
				sDonnees.sHeader.hHandle = stDonnees[i].lHandle ;

				if(ConvertStringVB_2_C(stDonnees[i].pszNom , pszTmp))
				{
					// Nom 
					strcpy(sDonnees.sHeader.aucName , pszTmp);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}


				// Evt
				sDonnees.sHeader.usEvenFamilly = (USHORT)stDonnees[i].usEvt ;

				// affecte client pour les abonnees
				sDonnees.sHeader.ulClients  = DevIODBAbonnees(
													stDonnees[i].bOpc,
													stDonnees[i].bDDE ,
													stDonnees[i].bArchive,
													stDonnees[i].bSNMP );

				// affecte le client pour le demarrage
				switch( stDonnees[i].shDemFroid )
				{
				case 1:
					sDonnees.sHeader.ulClients |= DEVIO_COLD_START;
					break;
				case 2:
					sDonnees.sHeader.ulClients |= DEVIO_DEFAULT_START;
					break;
				default:
					// rien (a chaud = 0)
					break;
				}
				
				// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
				DevIODBFlagPeriodicClient (&sDonnees.sHeader.ulClients, &sDonnees.sHeaderIO);
				
				// affecte le client pour le routage
				if (stDonnees[i].bRoutage )
				{
					// rien pour l'instant
				}

				// init pExtention
				sDonnees.sHeader.pExtension = NULL;
				// init psFctCallBack
				sDonnees.sHeader.psFctCallBack = NULL;
				sDonnees.sHeader.psOutputLink  = NULL;
				
				// init Status
				sDonnees.sHeader.usStatus = DEVIO_OK;

				sDonnees.sHeader.psOutputLink = NULL;


				// init ulTime
				sDonnees.sHeader.sTime.ulTimeT = 0;

				// init usMs
				sDonnees.sHeader.sTime.usMs = 0;
			}

			// si pas d'erreur 
			if(usErreur == DEVIO_RETOUR_OK)
			{
				fwrite(&sDonnees,sizeof(sDonnees),1,pFic);
			}

		}
		else
		{
			// erreur d'ouverture du fichier 
			usErreur = DEVIO_RETOUR_ERROPENFLE;
		}
	}
	if(pFic != NULL)
	{
		// fermeture du fichier 
		fclose(pFic);
	}

	if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
	{
		memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
		DevIoDBCreate (sDonnees.sHeader.aucName, usType, &sDonnees, &sDevIOId);
	}

	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateDescription						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Maj des description										*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stDescription											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateDescription(long lIndice,long lNbEnreg, DEVIODBDESCRIPTION  *stDescription)
{
	__try
	{
		return (DevIODBTRCreateDescription( lIndice, lNbEnreg, stDescription));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateDescription(long lIndice,long lNbEnreg, DEVIODBDESCRIPTION  *stDescription)
{
	return (DevIODBTRCreateDescription( lIndice, lNbEnreg, stDescription));
}
// Fct
long DevIODBTRCreateDescription(long lIndice,long lNbEnreg, DEVIODBDESCRIPTION  *stDescription)
{
	long	usErreur = DEVIO_RETOUR_OK;
	FILE *hFileDB;	
	CHAR  pszRepFile[MAX_PATH+1];
	CHAR	pszDesc[MAX_LNG_DESCRIPTION+1];
	CHAR	pszTmp[MAX_PATH+1];
	long i;

	// ouverture de la base.
	sprintf(pszRepFile,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DESCRIPTION);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		hFileDB = fopen(pszRepFile,"ab");
	}
	else
	{
		// ouverture du fichier pour modification
		hFileDB  = fopen(pszRepFile,"a");

		if(hFileDB)
		{
			fclose(hFileDB);
		}
		hFileDB = fopen(pszRepFile,"r+b");
	}

	if(hFileDB)
	{
		// pour tous les enreg 
		for(i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK);i++)
		{
			memset(pszDesc,0,MAX_LNG_DESCRIPTION);

			// si compile complete
			if(lIndice == DEVIO_UNSIGNIFIANT_L)
			{
				// on se positionne à la fin
				fseek(hFileDB,0,SEEK_END);
			}
			else
			{
				// on se positionne à l'indice demande
				fseek(hFileDB,(lIndice  * MAX_LNG_DESCRIPTION),SEEK_SET);
			}
			if(ConvertStringVB_2_C(stDescription[i].pszDescription,pszTmp))
			{
				strcpy(pszDesc, pszTmp);
				// écriture de la description
				fwrite(pszDesc,MAX_LNG_DESCRIPTION,1,hFileDB);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		fclose(hFileDB);
	}	
	return usErreur ;
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarLog							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des var logiques				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stVarLog											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
long DevIODBTRCreateVarLog( long lIndice, long lNbEnreg, DEVIODBVARLOG *sVB )
{
long usErreur = DEVIO_RETOUR_OK;
CHAR achFichier[MAX_PATH];
FILE *pFic;
CHAR pszNom[MAX_PATH+1];
long i;
_DEVIO_LOGICAL_DATA sFile;

	// contruction du chemin complet du fichier var log
	sprintf( achFichier, "%s\\%s", G_achPathDB, DEVIO_DB_FILE_DATA_LOGICAL );

	// si compile complete
	if( lIndice == DEVIO_UNSIGNIFIANT_L )
		// ouverture du fichier 
		pFic = fopen( achFichier, "a+b" );
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen( achFichier, "a" );

		if( pFic )
			fclose( pFic );

		pFic = fopen( achFichier, "r+b" );
	}

	// si ouverture OK 
	if( pFic != NULL )
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sFile )) ,SEEK_SET );
			memset( &sFile, 0, sizeof( sFile ));
			fwrite( &sFile, sizeof( sFile ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for( i = 0; ( i < lNbEnreg ) && ( usErreur == DEVIO_RETOUR_OK ); i++ )
			{
				if( ConvertStringVB_2_C( sVB[i].pszNom, pszNom ))
				{
					// si compile complete
					if( lIndice == DEVIO_UNSIGNIFIANT_L )
						// on se positionne à la fin
						fseek( pFic, 0, SEEK_END );
					else
						// on se positionne à l'indice demande
						fseek( pFic, ( lIndice  * sizeof( sFile )), SEEK_SET );

					// RAZ data
					memset( &sFile, 0, sizeof( sFile ));
					// equation bin
					sFile.pcEquationBin = NULL;
					// Valeur par def
					sFile.bDefaultValue = (BOOL)sVB[i].dValDem;
					// init de la valeur
					sFile.bValue = 0;
					// handle
					sFile.sHeader.hHandle = sVB[i].lHandle;
					// Nom 
					strcpy( sFile.sHeader.aucName, pszNom );
					// Evt
					sFile.sHeader.usEvenFamilly = (USHORT)sVB[i].usEvt;

					// affecte client pour les abonnees
					sFile.sHeader.ulClients
						= DevIODBAbonnees( sVB[i].bOpc, sVB[i].bDDE, sVB[i].bArchive, sVB[i].bSNMP );

					// affecte le client pour le demarrage
					switch( sVB[i].shDemFroid )
					{
					case 1:
						sFile.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sFile.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sFile.sHeader.pExtension = NULL;
					// init psFctCallBack
					sFile.sHeader.psFctCallBack = NULL;
					sFile.sHeader.psOutputLink = NULL;
					// init Status
					sFile.sHeader.usStatus = DEVIO_OK;
					// init ulTime
					sFile.sHeader.sTime.ulTimeT = 0;
					// init usMs
					sFile.sHeader.sTime.usMs = 0;
					// init routage
					sFile.sHeader.psOutputLink = NULL;
					// numero d'equipement
					sFile.usEquipmentNumber = (USHORT)sVB[i].lNumEq;

					fwrite( &sFile, sizeof( sFile ), 1, pFic );
				}
				else
					usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		// fermeture du fichier 
		fclose( pFic );
	}
	else
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;

return usErreur;
}
// Appel VB
long __stdcall DevIODBVBTRCreateVarLog( long lIndice, long lNbEnreg, DEVIODBVARLOG *sVB)
{
	__try
	{
		return( DevIODBTRCreateVarLog( lIndice, lNbEnreg, sVB ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateVarLog( long lIndice, long lNbEnreg, DEVIODBVARLOG *sVB )
{
	return( DevIODBTRCreateVarLog( lIndice, lNbEnreg, sVB ));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarAlarm							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des var alarmes				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : sVB												*
 *																			*
 *																			* 
 ****F1**********************************************************************/
long DevIODBTRCreateVarAlarmInstance( long lIndice )
{
long usErreur = DEVIO_RETOUR_OK;
CHAR achFile[MAX_PATH];
FILE *pFic;
_DEVIO_ALARM_DATA_INSTANCE sFile;

	// contruction du chemin complet du fichier
	sprintf( achFile, "%s\\%s", G_achPathDB, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );

	// ouverture du fichier pour modification
	pFic = fopen( achFile, "a" );

	if( pFic )
		fclose( pFic );

	pFic = fopen( achFile, "r+b" );

	// si ouverture OK 
	if( pFic != NULL )
	{
		// quelque soit la modification, l'instance est effacee
		// on se positionne à l'indice demande
		fseek( pFic, ( lIndice  * sizeof( sFile )), SEEK_SET );
		memset( &sFile, 0, sizeof( sFile ));
		sFile.usNumAlarm = (USHORT)lIndice;

		fwrite( &sFile, sizeof( sFile ), 1, pFic );

		// fermeture du fichier 
		fclose( pFic );
	}
	else
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;

return usErreur;
}

long DevIODBTRCreateVarAlarm( long lIndice, long lNbEnreg, DEVIODBVARALARM *sVB )
{
long usErreur = DEVIO_RETOUR_OK;
CHAR achFile[MAX_PATH];
FILE *pFic;
CHAR achConvert[MAX_PATH + 1];
long i;
_DEVIO_ALARM_DATA sFile;

	// contruction du chemin complet du fichier
	sprintf( achFile, "%s\\%s", G_achPathDB, DEVIO_DB_FILE_DATA_ALARM );

	// si compile complete
	if( lIndice == DEVIO_UNSIGNIFIANT_L )
		// ouverture du fichier 
		pFic = fopen( achFile, "a+b" );
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen( achFile, "a" );

		if( pFic )
			fclose( pFic );

		pFic = fopen( achFile, "r+b" );
	}

	// si ouverture OK 
	if( pFic != NULL )
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sFile )) ,SEEK_SET );
			memset( &sFile, 0, sizeof( sFile ));

			// suppression des instances multiples par l'API
			sFile.bResetInstances = TRUE;

			fwrite( &sFile, sizeof( sFile ), 1, pFic );

			DevIODBTRCreateVarAlarmInstance( lIndice );
		}
		else
		{
			// pour tous les enreg
			for( i = 0; ( i < lNbEnreg ) && ( usErreur == DEVIO_RETOUR_OK ); i++ )
			{
				if( ConvertStringVB_2_C( sVB[i].pszNom, achConvert ))
				{
					// si compile complete
					if( lIndice == DEVIO_UNSIGNIFIANT_L )
						// on se positionne à la fin
						fseek( pFic, 0, SEEK_END );
					else
						// on se positionne à l'indice demande
						fseek( pFic, ( lIndice  * sizeof( sFile )), SEEK_SET );

					// RAZ data
					memset( &sFile, 0, sizeof( sFile ));
					// equation bin
					sFile.sLogical.pcEquationBin = NULL;
					// Valeur par def
					sFile.sLogical.bDefaultValue = (BOOL)sVB[i].dValDem;
					// init de la valeur
					sFile.sLogical.bValue = 0;
					// handle
					sFile.sLogical.sHeader.hHandle = sVB[i].lHandle;
					// Nom 
					strcpy( sFile.sLogical.sHeader.aucName, achConvert );
					// Evt
					sFile.sLogical.sHeader.usEvenFamilly = (USHORT)sVB[i].usEvt;

					// affecte client pour les abonnees
					sFile.sLogical.sHeader.ulClients
						= DevIODBAbonnees( sVB[i].bOpc, sVB[i].bDDE, sVB[i].bArchive, sVB[i].bSNMP );

					// affecte le client pour le demarrage
					switch( sVB[i].shDemFroid )
					{
					case 1:
						sFile.sLogical.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sFile.sLogical.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sFile.sLogical.sHeader.pExtension = NULL;
					// init psFctCallBack
					sFile.sLogical.sHeader.psFctCallBack = NULL;
					sFile.sLogical.sHeader.psOutputLink = NULL;
					// init Status
					sFile.sLogical.sHeader.usStatus = DEVIO_OK;
					// init ulTime
					sFile.sLogical.sHeader.sTime.ulTimeT = 0;
					// init usMs
					sFile.sLogical.sHeader.sTime.usMs = 0;
					// init routage
					sFile.sLogical.sHeader.psOutputLink = NULL;
					// numero d'equipement
					sFile.sLogical.usEquipmentNumber = (USHORT)sVB[i].lNumEq;


					sFile.usSourceType = sVB[i].usSourceType;
					sFile.usSourceID = (USHORT)sVB[i].usSourceID;
					sFile.ulSourceHandle = sVB[i].ulSourceHandle;
					sFile.shOnStateAlarm = sVB[i].shOnStateAlarm;
					sFile.bPulseBack = abs(sVB[i].bPulseBack);
					sFile.bPulseFront = abs(sVB[i].bPulseFront);
					sFile.shAcknowledgement = sVB[i].shAcknowledgement;
					sFile.shEndIntervention = sVB[i].shEndIntervention;
					sFile.sBoundInferior.shSignCompare = sVB[i].shSignInferior;
					sFile.sBoundInferior.dValue = sVB[i].dValueInferior;
					sFile.sBoundInferior.hHandle = sVB[i].ulHandleInferior;
					sFile.sBoundSuperior.shSignCompare = sVB[i].shSignSuperior;
					sFile.sBoundSuperior.dValue = sVB[i].dValueSuperior;
					sFile.sBoundSuperior.hHandle = sVB[i].ulHandleSuperior;
					sFile.usLogicalOperator = sVB[i].usLogicalOperator;
					sFile.usMaskType = sVB[i].usMaskType;
					sFile.usMaskID = (USHORT)sVB[i].usMaskID;
					sFile.ulMaskHandle = sVB[i].ulMaskHandle;
					sFile.ulDelayAlarmActivation = sVB[i].ulDelayAlarmActivation;
					sFile.ulDelayAlarmDeactivation = sVB[i].ulDelayAlarmDeactivation;

					memset( achConvert, 0, MAX_PATH + 1 );
					ConvertStringVB_2_C( sVB[i].achAlarmMessageActive, achConvert );
					strcpy( sFile.achAlarmMessageActive, achConvert );
					memset( achConvert, 0, MAX_PATH + 1 );
					ConvertStringVB_2_C( sVB[i].achAlarmMessageUnactive, achConvert );
					strcpy( sFile.achAlarmMessageUnactive, achConvert );

					// suppression des instances multiples par l'API
					sFile.bResetInstances = TRUE;

					fwrite( &sFile, sizeof( sFile ), 1, pFic );

					if( lIndice == DEVIO_UNSIGNIFIANT_L )
						// si compilation complete: indice de la structure en cours dans le tableau
						DevIODBTRCreateVarAlarmInstance( i );
					else
						// indice de la structure passee en argument
						DevIODBTRCreateVarAlarmInstance( lIndice );
				}
				else
					usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		// fermeture du fichier 
		fclose( pFic );
	}
	else
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;

return usErreur;
}
// Appel VB
long __stdcall DevIODBVBTRCreateVarAlarm( long lIndice, long lNbEnreg, DEVIODBVARALARM *sVB )
{
	__try
	{
		return( DevIODBTRCreateVarAlarm( lIndice, lNbEnreg, sVB ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB long DevIODBCTRCreateVarAlarm( long lIndice, long lNbEnreg, DEVIODBVARALARM *sVB )
{
	return( DevIODBTRCreateVarAlarm( lIndice, lNbEnreg, sVB ));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarPhy							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des var physiques				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stVarPhy											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateVarPhy(long lIndice,long lNbEnreg,DEVIODBVARPHY  *stVarPhy)
{
	__try
	{
		return (DevIODBTRCreateVarPhy(lIndice,lNbEnreg, stVarPhy));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateVarPhy(long lIndice,long lNbEnreg,DEVIODBVARPHY *stVarPhy)
{
	return (DevIODBTRCreateVarPhy( lIndice,lNbEnreg,stVarPhy));
}
// Fct
long DevIODBTRCreateVarPhy(long lIndice,long lNbEnreg,DEVIODBVARPHY *stVarPhy)
{
	long usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_PHYSICAL_DATA sVarPhy;
	CHAR	pszNom[MAX_PATH+1];
	long i;

	// contruction du chemin complet du fichier var phy
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_PHYSICAL);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");

	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sVarPhy )) ,SEEK_SET );
			memset( &sVarPhy, 0, sizeof( sVarPhy ));
			fwrite( &sVarPhy, sizeof( sVarPhy ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				if(ConvertStringVB_2_C(stVarPhy[i].pszNom,pszNom))
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sVarPhy)),SEEK_SET);
					}
					// RAZ data
					memset(&sVarPhy,0,sizeof(sVarPhy));

					// equation bin
					sVarPhy.pcEquationBin =NULL ;
					//DevIOCreatePseudoCode((PCHAR)stVarPhy->pszNom,(PCHAR)stVarPhy->pcEquationBin);

					// Valeur par def
					sVarPhy.dDefaultValue  =  stVarPhy[i].dValDem ;

					// delta
					sVarPhy.dDelta = stVarPhy[i].dDelta ;

					// init de la valeur
					sVarPhy.dValue = 0;

					// handle
					sVarPhy.sHeader.hHandle = stVarPhy[i].lHandle ;

					// Nom 
					strcpy(sVarPhy.sHeader.aucName , pszNom );

					sVarPhy.sHeader.usStatus		= DEVIO_OK;

					// Evt
					sVarPhy.sHeader.usEvenFamilly = (USHORT)stVarPhy[i].usEvt ;

					// affecte client pour les abonnees
					sVarPhy.sHeader.ulClients  = DevIODBAbonnees(
														stVarPhy[i].bOpc,
														stVarPhy[i].bDDE ,
														stVarPhy[i].bArchive,
														stVarPhy[i].bSNMP );

					// affecte le client pour le demarrage
					switch( stVarPhy[i].shDemFroid )
					{
					case 1:
						sVarPhy.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sVarPhy.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sVarPhy.sHeader.pExtension = NULL;
					sVarPhy.sHeader.psOutputLink			= NULL;
					// init psFctCallBack
					sVarPhy.sHeader.psFctCallBack = NULL;

					// init ulTime
					sVarPhy.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sVarPhy.sHeader.sTime.usMs = 0;

					// numero d'equipement
					sVarPhy.usEquipmentNumber = (USHORT)stVarPhy[i].lNumEq;

					fwrite(&sVarPhy,sizeof(sVarPhy),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarCpt							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des var compteurs				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stVarCpt											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateVarCpt(long lIndice,long lNbEnreg,DEVIODBVARCPT  *stVarCpt)
{
	__try
	{
		return (DevIODBTRCreateVarCpt(lIndice,lNbEnreg, stVarCpt));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateVarCpt(long lIndice,long lNbEnreg,DEVIODBVARCPT *stVarCpt)
{
	return (DevIODBTRCreateVarCpt(lIndice,lNbEnreg, stVarCpt));
}
// Fct
long DevIODBTRCreateVarCpt(long lIndice,long lNbEnreg,DEVIODBVARCPT *stVarCpt)
{
	long	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_COUNTERS_DATA sVarCpt;
	CHAR	pszNom[MAX_PATH+1];
	long i,y;


	// contruction du chemin complet du fichier var cpt
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_COUNTER);
	
	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sVarCpt )) ,SEEK_SET );
			memset( &sVarCpt, 0, sizeof( sVarCpt ));
			fwrite( &sVarCpt, sizeof( sVarCpt ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				memset(sVarCpt.sHeader.aucName ,0,DEVIO_LEN_OBJECT_NAME);

				if(ConvertStringVB_2_C(stVarCpt[i].pszNom,pszNom))
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sVarCpt)),SEEK_SET);
					}

					// RAZ data
					memset(&sVarCpt,0,sizeof(sVarCpt));

					sVarCpt.pcEquationBin =NULL ;
					//DevIOCreatePseudoCode((PCHAR)stVarCpt->pszNom,(PCHAR)stVarCpt->pcEquationBin);

					// init de resultat d equation
					sVarCpt.bEquationResult = 0;

					// Valeur par def
					for (y=0 ; y <DEVIO_MAX_HOURS; y++)
					{
						sVarCpt.adDefaultValue[y]  =  stVarCpt[i].adValDem[y] ;
					}

					// delta
					for (y=0 ; y <DEVIO_MAX_HOURS; y++)
					{
						sVarCpt.adDelta[y]  =  stVarCpt[i].adDelta[y] ;
					}

					// Nom 
					strcpy(sVarCpt.sHeader.aucName ,pszNom );

					// Evt
					sVarCpt.sHeader.usEvenFamilly = (USHORT)stVarCpt[i].usEvt ;

					// affecte client pour les abonnees
					sVarCpt.sHeader.ulClients  = DevIODBAbonnees(
														stVarCpt[i].bOpc,
														stVarCpt[i].bDDE ,
														stVarCpt[i].bArchive,
														stVarCpt[i].bSNMP );

					// affecte le client pour le demarrage
					switch( stVarCpt[i].shDemFroid )
					{
					case 1:
						sVarCpt.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sVarCpt.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sVarCpt.sHeader.pExtension = NULL;

					// init psFctCallBack
					sVarCpt.sHeader.psFctCallBack = NULL;

					// init Status
					sVarCpt.sHeader.usStatus		= DEVIO_OK;
				
					// init ulTime
					sVarCpt.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sVarCpt.sHeader.sTime.usMs = 0;

					// init routage
					sVarCpt.sHeader.psOutputLink			= NULL;

					// handle
					sVarCpt.sHeader.hHandle = stVarCpt[i].lHandle ;

					// numero d'equipement
					sVarCpt.usEquipmentNumber = (USHORT)stVarCpt[i].lNumEq;

					fwrite(&sVarCpt,sizeof(sVarCpt),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarChrono						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des var Chrono					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stVarChrono										*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateVarChrono(long lIndice,long lNbEnreg,DEVIODBVARCHRONO  *stVarChrono)
{
	__try
	{
		return (DevIODBTRCreateVarChrono(lIndice,lNbEnreg, stVarChrono));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateVarChrono(long lIndice,long lNbEnreg,DEVIODBVARCHRONO *stVarChrono)
{
	return (DevIODBTRCreateVarChrono( lIndice,lNbEnreg,stVarChrono));
}
// Fct
long DevIODBTRCreateVarChrono(long lIndice,long lNbEnreg,DEVIODBVARCHRONO *stVarChrono)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_CHRONOMETERS_DATA sVarChrono;
	CHAR	pszNom[MAX_PATH+1];
	long i,y;
	

	// contruction du chemin complet du fichier var chrono
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_CHRONOMETER);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sVarChrono )) ,SEEK_SET );
			memset( &sVarChrono, 0, sizeof( sVarChrono ));
			fwrite( &sVarChrono, sizeof( sVarChrono ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				if(ConvertStringVB_2_C(stVarChrono[i].pszNom,pszNom))
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sVarChrono)),SEEK_SET);
					}

					// RAZ data
					memset(&sVarChrono,0,sizeof(sVarChrono));

					// equation bin de lancement
					sVarChrono.pcEquationStartBin =NULL ;
					sprintf(achFichier,"%s_start",pszNom);
					//DevIOCreatePseudoCode((PCHAR)achFichier,(PCHAR)stVarChrono->pcEquationStartBin);

					// equation bin de fin
					sVarChrono.pcEquationStopBin =NULL ;
					sprintf(achFichier,"%s_stop",pszNom);
					//DevIOCreatePseudoCode((PCHAR)achFichier,(PCHAR)stVarChrono->pcEquationStopBin);

					// init resultat d equation
					sVarChrono.bEquationStartResult = 0;
					sVarChrono.bEquationStopResult = 0;
					sVarChrono.bRun = FALSE;

					// Valeur par def
					for (y=0 ; y <DEVIO_MAX_HOURS; y++)
					{
						sVarChrono.adDefaultValue[y]  =  stVarChrono[i].adValDem[y] ;
					}

					// Delta
					for (y=0 ; y <DEVIO_MAX_HOURS; y++)
					{
						sVarChrono.adDelta[y]  =  stVarChrono[i].adDelta[y] ;
					}


					// Nom 
					strcpy(sVarChrono.sHeader.aucName , pszNom );

					// Evt
					sVarChrono.sHeader.usEvenFamilly = (USHORT)stVarChrono[i].usEvt ;

					// affecte client pour les abonnees
					sVarChrono.sHeader.ulClients  = DevIODBAbonnees(
														stVarChrono[i].bOpc,
														stVarChrono[i].bDDE ,
														stVarChrono[i].bArchive,
														stVarChrono[i].bSNMP );

					// affecte le client pour le demarrage
					switch( stVarChrono[i].shDemFroid )
					{
					case 1:
						sVarChrono.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sVarChrono.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sVarChrono.sHeader.pExtension = NULL;

					// init psFctCallBack
					sVarChrono.sHeader.psFctCallBack = NULL;

					// init Status
					sVarChrono.sHeader.usStatus		= DEVIO_OK;

					// init ulTime
					sVarChrono.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sVarChrono.sHeader.sTime.usMs = 0;

					// init routage
					sVarChrono.sHeader.psOutputLink = NULL;

					// handle
					sVarChrono.sHeader.hHandle = stVarChrono[i].lHandle ;

					// numero d'equipement
					sVarChrono.usEquipmentNumber = (USHORT)stVarChrono[i].lNumEq;

					fwrite(&sVarChrono,sizeof(sVarChrono),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}
		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateUF								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des UF							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stUF											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateUF(long lIndice,long lNbEnreg,DEVIODBUF  *stUF)
{
	__try
	{
		return (DevIODBTRCreateUF(lIndice,lNbEnreg, stUF));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateUF(long lIndice,long lNbEnreg,DEVIODBUF *stUF)
{
	return (DevIODBTRCreateUF(lIndice,lNbEnreg, stUF));
}
// Fct
long DevIODBTRCreateUF(long lIndice,long lNbEnreg,DEVIODBUF *stUF)
{
	USHORT usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_GROUP sUF;
	CHAR	pszNom[MAX_PATH];
	long i;
	BOOL	bRetour;


	// contruction du chemin complet du fichier var chrono
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_GROUP);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sUF )) ,SEEK_SET );
			memset( &sUF, 0, sizeof( sUF ));
			fwrite( &sUF, sizeof( sUF ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stUF[i].pszNom,pszNom);

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sUF)),SEEK_SET);
					}

					// RAZ data
					memset(&sUF,0,sizeof(sUF));

					// Nom 
					strcpy(sUF.sHeader.aucName , pszNom );

					// Evt
					sUF.sHeader.usEvenFamilly = (USHORT)stUF[i].usEvt ;

					// affecte client pour les abonnees
					sUF.sHeader.ulClients  = DevIODBAbonnees(
														stUF[i].bOpc,
														stUF[i].bDDE ,
														stUF[i].bArchive,
														stUF[i].bSNMP );

					// affecte le client pour le demarrage
					switch( stUF[i].shDemFroid )
					{
					case 1:
						sUF.sHeader.ulClients |= DEVIO_COLD_START;
						break;
					case 2:
						sUF.sHeader.ulClients |= DEVIO_DEFAULT_START;
						break;
					default:
						// rien (a chaud = 0)
						break;
					}

					// init pExtention
					sUF.sHeader.pExtension = NULL;

					// init psFctCallBack
					sUF.sHeader.psFctCallBack = NULL;

					// init Status
					sUF.sHeader.usStatus		= DEVIO_OK;

					// init ulTime
					sUF.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sUF.sHeader.sTime.usMs = 0;

					// init routage
					sUF.sHeader.psOutputLink = NULL;

					// handle
					sUF.sHeader.hHandle = stUF[i].lHandle ;

					sUF.usEquipmentNumber = (USHORT)stUF[i].lNumEq;;

					fwrite(&sUF,sizeof(sUF),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateLnkUF							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des liens pour UF				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stLnkUF											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateLnkUF(long lIndice,DEVIODBLINK *stLnkUF)
{
	__try
	{
		return (DevIODBTRCreateLnkUF(lIndice, stLnkUF));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateLnkUF(long lIndice,DEVIODBLINK *stLnkUF)
{
	return (DevIODBTRCreateLnkUF(lIndice, stLnkUF));
}
// Fct
long DevIODBTRCreateLnkUF(long lIndice,DEVIODBLINK *stLnkUF)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_OBJECTGROUP_LINK sLnkUF;

	// RAZ data
	memset(&sLnkUF,0,sizeof(sLnkUF));

	// contruction du chemin complet du fichier Rout Donnees
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_GROUPLINK);
	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w+b");
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);
		
		// Number Source
		sLnkUF.usGroupNumber = (USHORT)stLnkUF->lSource;

		// Number Desti
		sLnkUF.usObjectNumber = (USHORT)stLnkUF->lDesti;

		// Type Desti
		sLnkUF.usObjectType  = stLnkUF->usTypeDesti;



		fwrite(&sLnkUF,sizeof(sLnkUF),1,pFic);

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateContext							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Contextes					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stContext											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB

long __stdcall DevIODBVBTRCreateContext(long lIndice,long lNbEnreg,DEVIODBCONTEXT *stContext)
{
	__try
	{
		return (DevIODBTRCreateContext(lIndice,lNbEnreg, stContext));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateContext(long lIndice,long lNbEnreg,DEVIODBCONTEXT *stContext)
{
	return (DevIODBTRCreateContext( lIndice,lNbEnreg, stContext));
}
// Fct
long DevIODBTRCreateContext(long lIndice,long lNbEnreg,DEVIODBCONTEXT *stContext)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_GROUP_CONTEXT sContext;
	CHAR	pszNom[MAX_PATH];
	long i;
	BOOL	bRetour;
	
	// RAZ data
	memset(&sContext,0,sizeof(sContext));

	// contruction du chemin complet du fichier var chrono
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_CONTEXT);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// pour tous les enreg
		for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
		{
			memset(sContext.sHeader.aucName ,0,DEVIO_LEN_OBJECT_NAME);

			bRetour = ConvertStringVB_2_C(stContext[i].pszNom,pszNom);

			if(bRetour)
			{
				// si compile complete
				if(lIndice == DEVIO_UNSIGNIFIANT_L)
				{
					// on se positionne à la fin
					fseek(pFic,0,SEEK_END);
				}
				else
				{
					// on se positionne à l'indice demande
					fseek(pFic,(lIndice  * sizeof(sContext)),SEEK_SET);
				}
				// Nom 
				strcpy(sContext.sHeader.aucName , pszNom );

				// Evt
				sContext.sHeader.usEvenFamilly = (USHORT) stContext[i].usEvt ;

				// affecte client pour les abonnees
				sContext.sHeader.ulClients  = DevIODBAbonnees(
													stContext[i].bOpc,
													stContext[i].bDDE ,
													stContext[i].bArchive,
													stContext[i].bSNMP );

				// affecte le client pour le demarrage
				switch( stContext[i].shDemFroid )
				{
				case 1:
					sContext.sHeader.ulClients |= DEVIO_COLD_START;
					break;
				case 2:
					sContext.sHeader.ulClients |= DEVIO_DEFAULT_START;
					break;
				default:
					// rien (a chaud = 0)
					break;
				}

				// tps amont
				sContext.ulTimeBefore = stContext[i].lTpsAmont;

				// tps aval
				sContext.ulTimeAfter = stContext[i].lTpsAval;

				// id trigger
				sContext.usTriggerNumber =(USHORT)stContext[i].lIdTrigger;

				// type trigger
				sContext.usTriggerType = (USHORT)stContext[i].usTypeTrigger;

				// init pExtention
				sContext.sHeader.pExtension = NULL;

				// init psFctCallBack
				sContext.sHeader.psFctCallBack = NULL;

				// init Status
				sContext.sHeader.usStatus		= DEVIO_OK;

				// init ulTime
				sContext.sHeader.sTime.ulTimeT = 0;

				// init usMs
				sContext.sHeader.sTime.usMs = 0;

				// init routage
				sContext.sHeader.psOutputLink = NULL;

				// handle
				sContext.sHeader.hHandle = stContext[i].lHandle ;


				fwrite(&sContext,sizeof(sContext),1,pFic);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateLnkContext						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des liens pour Context			*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stLnkContext										*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateLnkContext(long lIndice,DEVIODBLINK *stLnkContext)
{
	__try
	{
		return (DevIODBTRCreateLnkContext(lIndice, stLnkContext));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateLnkContext(long lIndice,DEVIODBLINK *stLnkContext)
{
	return (DevIODBTRCreateLnkContext( lIndice,stLnkContext));
}
// Fct
long DevIODBTRCreateLnkContext(long lIndice,DEVIODBLINK *stLnkContext)
{
	// @@ BG Modif 10 08 04 a mettre a jour a technilog
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_OBJECTGROUP_LINK sLnkContext;

	// RAZ data
	memset(&sLnkContext,0,sizeof(sLnkContext));

	// contruction du chemin complet du fichier Rout Donnees
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_CONTEXTLINK);
	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w+b");
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);
		
		// Number Source
		sLnkContext.usGroupNumber = (USHORT)stLnkContext->lSource ;

		// Number Desti
		sLnkContext.usObjectNumber  = (USHORT)stLnkContext->lDesti ;

		// Type Desti
		sLnkContext.usObjectType   = stLnkContext->usTypeDesti ;


		fwrite(&sLnkContext,sizeof(sLnkContext),1,pFic);

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateLnkTask							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des liens pour Task			*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stLnkTask											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateLnkTask(long lIndice,DEVIODBLINK *stLnkTask)
{
	__try
	{
		return (DevIODBTRCreateLnkTask(lIndice, stLnkTask));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateLnkTask(long lIndice,DEVIODBLINK *stLnkTask)
{
	return (DevIODBTRCreateLnkTask(lIndice, stLnkTask));
}
// Fct
long DevIODBTRCreateLnkTask(long lIndice,DEVIODBLINK *stLnkTask)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	// BG 17/05/05 group link remplace object link
	_DEVIO_OBJECT_LINK sLnkTask;
	//_DEVIO_OBJECTGROUP_LINK sLnkTask;

	// RAZ data
	memset(&sLnkTask,0,sizeof(sLnkTask));

	// contruction du chemin complet du fichier
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_TASKLINK);
	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w+b");
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);
		
		// Number Source
		// BG 17/05/05 group link remplace object link
		sLnkTask.usOriginObjectNumber = (USHORT)stLnkTask->lDesti ;
		//sLnkTask.usGroupNumber = (USHORT)stLnkTask->lDesti ;

		// Type Source
		// BG 17/05/05 group link remplace object link
		sLnkTask.usOriginObjectType = stLnkTask->usTypeDesti;

		// Number Desti
		// BG 17/05/05 group link remplace object link
		sLnkTask.usDestinationObjectNumber = (USHORT)stLnkTask->lSource  ;
		//sLnkTask.usObjectNumber = (USHORT)stLnkTask->lSource  ;
		
		// Type Desti
		// BG 17/05/05 group link remplace object link
		sLnkTask.usDestinationObjectType  = stLnkTask->usTypeSource ;
		//sLnkTask.usObjectType  = stLnkTask->usTypeSource ;



		fwrite(&sLnkTask,sizeof(sLnkTask),1,pFic);

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateFichier							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des fichiers					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stFichier											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateFichier(long lIndice,long lNbEnreg,DEVIODBFICHIER *stFichier, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateFichier(lIndice,lNbEnreg, stFichier, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateFichier(long lIndice,long lNbEnreg,DEVIODBFICHIER *stFichier)
{
	return (DevIODBTRCreateFichier( lIndice,lNbEnreg,stFichier, FALSE));
}
// Fct
long DevIODBTRCreateFichier(long lIndice,long lNbEnreg,DEVIODBFICHIER *stFichier, BOOL bRun)
{
long	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
_DEVIO_FILE_DATA sFichier;
CHAR	pszNom[MAX_PATH+1];
CHAR	pszFichierSource[MAX_PATH+1];
CHAR	pszFichierEq[MAX_PATH+1];
CHAR	pszAdresse[MAX_PATH+1];
CHAR	pszParam[MAX_PATH+1];
BOOL	bRetour;
long	i;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_FILE);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sFichier )) ,SEEK_SET );
			memset( &sFichier, 0, sizeof( sFichier ));
			fwrite( &sFichier, sizeof( sFichier ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				memset(sFichier.sFileAttributs.aucDirFileSource,0,MAX_PATH);
				memset(sFichier.sFileAttributs.aucDirFileEquipment,0,MAX_PATH);
				memset(sFichier.sHeaderIO.aucAddress,0,DEVIO_LEN_ADDRESS);
				memset(sFichier.sHeaderIO.aucParameters,0,DEVIO_LEN_OBJECT_PARAMETERS);
				memset(sFichier.sHeader.aucName,0,DEVIO_LEN_OBJECT_NAME);

				bRetour = ConvertStringVB_2_C(stFichier[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stFichier[i].pszFichierSource ,pszFichierSource );
				bRetour = ConvertStringVB_2_C(stFichier[i].pszFichierEq ,pszFichierEq);
				bRetour = ConvertStringVB_2_C(stFichier[i].pszAdresse ,pszAdresse);
				bRetour = ConvertStringVB_2_C(stFichier[i].pszParam,pszParam);

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sFichier)),SEEK_SET);
					}

					// RAZ data
					memset(&sFichier,0,sizeof(sFichier));

					// dir source
					strcpy(sFichier.sFileAttributs.aucDirFileSource , pszFichierSource );

					// dir eq
					strcpy(sFichier.sFileAttributs.aucDirFileEquipment , pszFichierEq );

					// init du Ctrl
					sFichier.sFileAttributs.usIoCtrl = 0;

					// adresse
					strcpy(sFichier.sHeaderIO.aucAddress , pszAdresse );

					// param
					strcpy(sFichier.sHeaderIO.aucParameters  , pszParam );

					// Num Eq 
					sFichier.sHeaderIO.usEquipmentNumber = (USHORT)stFichier[i].lNumEq ;

					// num bloc
					sFichier.sHeaderIO.usBlocNumber = (USHORT)stFichier[i].lNumBloc ;

					// type IO E,S,ES
					sFichier.sHeaderIO.usIOType = (USHORT)stFichier[i].usIOType ;

					// init de la periode
					sFichier.sHeaderIO.ulPeriodicity = stFichier[i].lPeriode ;

					// handle
					sFichier.sHeader.hHandle = stFichier[i].lHandle ;

					// Nom 
					strcpy(sFichier.sHeader.aucName , pszNom );

					// Evt
					sFichier.sHeader.usEvenFamilly = (USHORT)stFichier[i].usEvt ;

					// affecte client pour les abonnees
					sFichier.sHeader.ulClients  = DevIODBAbonnees(
														stFichier[i].bOpc,
														stFichier[i].bDDE ,
														stFichier[i].bArchive,
														stFichier[i].bSNMP );

					// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
					DevIODBFlagPeriodicClient (&sFichier.sHeader.ulClients, &sFichier.sHeaderIO);

					// affecte le client pour le routage
					if (stFichier->bRoutage )
					{
						// rien pour l'instant
					}


					// init pExtention
					sFichier.sHeader.pExtension = NULL;

					// init psFctCallBack
					sFichier.sHeader.psFctCallBack = NULL;

					// init Status
					sFichier.sHeader.usStatus = 0;

					// init ulTime
					sFichier.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sFichier.sHeader.sTime.usMs = 0;

					fwrite(&sFichier,sizeof(sFichier),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sFichier.sHeader.aucName, DEVIO_DATA_FILE, &sFichier, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateDatation							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Datations					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stDatation										*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateDatation(long lIndice,long lNbEnreg,DEVIODBDATATION *stDatation, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateDatation(lIndice,lNbEnreg, stDatation, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateDatation(long lIndice,long lNbEnreg,DEVIODBDATATION *stDatation)
{
	return (DevIODBTRCreateDatation(lIndice,lNbEnreg, stDatation, FALSE));
}
// Fct
long DevIODBTRCreateDatation(long lIndice,long lNbEnreg,DEVIODBDATATION *stDatation, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
_DEVIO_DAY_TIME_DATA sDatation;
CHAR	pszNom[MAX_PATH+1];
CHAR	pszAdrJour[MAX_PATH+1];
CHAR	pszAdrMois[MAX_PATH+1];
CHAR	pszAdrAnnee[MAX_PATH+1];
CHAR	pszAdrHeure[MAX_PATH+1];
CHAR	pszAdrMinute[MAX_PATH+1];
CHAR	pszAdrSeconde[MAX_PATH+1];
CHAR	pszAdrNumJour[MAX_PATH+1];
CHAR	pszAdrNumSemaine[MAX_PATH+1];
CHAR	pszParam[MAX_PATH+1];
long	i;
BOOL	bRetour;
_DEVIO_ID sDevIOId;


	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_DAY_TIME);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sDatation )) ,SEEK_SET );
			memset( &sDatation, 0, sizeof( sDatation ));
			fwrite( &sDatation, sizeof( sDatation ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stDatation[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrJour,pszAdrJour);
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrMois ,pszAdrMois );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrAnnee ,pszAdrAnnee );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrHeure ,pszAdrHeure );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrMinute ,pszAdrMinute );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrSeconde ,pszAdrSeconde );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrNumJour ,pszAdrNumJour );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszAdrNumSemaine ,pszAdrNumSemaine );
				bRetour = ConvertStringVB_2_C(stDatation[i].pszParam ,pszParam );

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sDatation)),SEEK_SET);
					}

					// RAZ data
					memset(&sDatation,0,sizeof(sDatation));

					// adresse jour
					strcpy(sDatation.aucDayAddress , pszAdrJour );

					// adresse mois
					strcpy(sDatation.aucMonthAddress , pszAdrMois );

					// adresse annee
					strcpy(sDatation.aucYearAddress , pszAdrAnnee );

					// adresse Heure
					strcpy(sDatation.aucHourAddress , pszAdrHeure );

					// adresse Minute
					strcpy(sDatation.aucMinuteAddress , pszAdrMinute );

					// adresse Seconde
					strcpy(sDatation.aucSecondAddress , pszAdrSeconde );

					// adresse Num Jour
					strcpy(sDatation.aucNumDayInWeek , pszAdrNumJour );

					// adresse Num Semaine
					strcpy(sDatation.aucNumWeekAddress , pszAdrNumSemaine );

					// param
					strcpy(sDatation.sHeaderIO.aucParameters  , pszParam );

					// Num Eq 
					sDatation.sHeaderIO.usEquipmentNumber = (USHORT)stDatation[i].lNumEq ;

					// num bloc
					sDatation.sHeaderIO.usBlocNumber = (USHORT)stDatation[i].lNumBloc ;

					// type IO E,S,ES
					sDatation.sHeaderIO.usIOType = (USHORT)stDatation[i].usIOType ;

					// init de la periode
					sDatation.sHeaderIO.ulPeriodicity = stDatation[i].lPeriode ;

					// handle
					sDatation.sHeader.hHandle = stDatation[i].lHandle ;

					// Nom 
					strcpy(sDatation.sHeader.aucName , pszNom );

					// Evt
					sDatation.sHeader.usEvenFamilly = (USHORT)stDatation[i].usEvt ;

					// affecte client pour les abonnees
					sDatation.sHeader.ulClients  = DevIODBAbonnees(
														stDatation[i].bOpc,
														stDatation[i].bDDE ,
														stDatation[i].bArchive,
														stDatation[i].bSNMP );

					// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
					DevIODBFlagPeriodicClient (&sDatation.sHeader.ulClients, &sDatation.sHeaderIO);

					// init pExtention
					sDatation.sHeader.pExtension = NULL;

					// init psFctCallBack
					sDatation.sHeader.psFctCallBack = NULL;

					// init Status
					sDatation.sHeader.usStatus = 0;

					// init ulTime
					sDatation.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sDatation.sHeader.sTime.usMs = 0;

					fwrite(&sDatation,sizeof(sDatation),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sDatation.sHeader.aucName, DEVIO_DATA_DAY_TIME, &sDatation, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateHisto							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Histo						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stHisto											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateHisto(long lIndice,long lNbEnreg,DEVIODBHISTO *stHisto, BOOL bRun)
{
	__try
	{
		return (DevIODBTRCreateHisto(lIndice,lNbEnreg, stHisto, bRun));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateHisto(long lIndice,long lNbEnreg,DEVIODBHISTO *stHisto)
{
	return (DevIODBTRCreateHisto(lIndice,lNbEnreg, stHisto, FALSE));
}
// Fct
long DevIODBTRCreateHisto(long lIndice,long lNbEnreg,DEVIODBHISTO *stHisto, BOOL bRun)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
_DEVIO_HISTORICAL_DATA sHisto;
CHAR	pszNom[MAX_PATH+1];
CHAR	pszDossier[MAX_PATH+1];
CHAR	pszAdresse[MAX_PATH+1];
CHAR	pszParam[MAX_PATH+1];
BOOL	bRetour;
long	i;
_DEVIO_ID sDevIOId;

	// contruction du chemin complet du fichier Histo
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_DATA_HISTORICAL);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		if( lNbEnreg == -1 )
		{
			//suppression
			fseek( pFic, ( lIndice  * sizeof( sHisto )) ,SEEK_SET );
			memset( &sHisto, 0, sizeof( sHisto ));
			fwrite( &sHisto, sizeof( sHisto ), 1, pFic );
		}
		else
		{
			// pour tous les enreg
			for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
			{
				bRetour = ConvertStringVB_2_C(stHisto[i].pszNom,pszNom);
				bRetour = ConvertStringVB_2_C(stHisto[i].pszDossier ,pszDossier);
				bRetour = ConvertStringVB_2_C(stHisto[i].pszAdresse ,pszAdresse);
				bRetour = ConvertStringVB_2_C(stHisto[i].pszParam,pszParam);

				if(bRetour)
				{
					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						// on se positionne à la fin
						fseek(pFic,0,SEEK_END);
					}
					else
					{
						// on se positionne à l'indice demande
						fseek(pFic,(lIndice  * sizeof(sHisto)),SEEK_SET);
					}

					// RAZ data
					memset(&sHisto,0,sizeof(sHisto));

					// dir source
					strcpy(sHisto.sHistoAttributs.aucDirFileSource , pszDossier  );

					// dir eq
					// @@ BG modif 24/06/2005 
					// l'adresse est considerer comme DirFileEquipment 
					strcpy(sHisto.sHistoAttributs.aucDirFileEquipment , pszAdresse );

					// init du Ctrl
					sHisto.sHistoAttributs.usIoCtrl = 0;

					// adresse
					strcpy(sHisto.sHeaderIO.aucAddress , pszAdresse );

					// param
					strcpy(sHisto.sHeaderIO.aucParameters , pszParam );

					// Num Eq 
					sHisto.sHeaderIO.usEquipmentNumber = (USHORT)stHisto[i].lNumEq ;

					// num bloc
					sHisto.sHeaderIO.usBlocNumber = (USHORT)stHisto[i].lNumBloc ;

					// type IO E,S,ES
					sHisto.sHeaderIO.usIOType = (USHORT)stHisto[i].usIOType ;

					// init de la periode
					sHisto.sHeaderIO.ulPeriodicity = stHisto[i].lPeriode ;


					// handle
					sHisto.sHeader.hHandle = stHisto[i].lHandle ;

					// Nom 
					strcpy(sHisto.sHeader.aucName , pszNom );

					// Evt
					sHisto.sHeader.usEvenFamilly = (USHORT)stHisto[i].usEvt ;

					// affecte client pour les abonnees
					sHisto.sHeader.ulClients  = DevIODBAbonnees(
														stHisto[i].bOpc,
														stHisto[i].bDDE ,
														stHisto[i].bArchive,
														stHisto[i].bSNMP );

					// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
					sHisto.sHeaderIO.usIOType = DEVIO_INPUT; // par securite
					DevIODBFlagPeriodicClient (&sHisto.sHeader.ulClients, &sHisto.sHeaderIO);

					// init pExtention
					sHisto.sHeader.pExtension = NULL;

					// init psFctCallBack
					sHisto.sHeader.psFctCallBack = NULL;

					// init Status
					sHisto.sHeader.usStatus = DEVIO_OK;

					// init ulTime
					sHisto.sHeader.sTime.ulTimeT = 0;

					// init usMs
					sHisto.sHeader.sTime.usMs = 0;

					// init routage
					sHisto.sHeader.psOutputLink = NULL;

					// pas de bloc pour un histo
					sHisto.sHeaderIO.usBlocNumber = DEVIO_UNSIGNIFIANT;

					fwrite(&sHisto,sizeof(sHisto),1,pFic);
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
		}

		// fermeture du fichier 
		fclose(pFic);

		if ((usErreur == DEVIO_RETOUR_OK) && (lNbEnreg == 1) && (bRun))
		{
			memset (&sDevIOId, 0, sizeof(_DEVIO_ID));
			DevIoDBCreate (sHisto.sHeader.aucName, DEVIO_DATA_HISTORICAL, &sHisto, &sDevIOId);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateLnkHisto							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des liens pour histo			*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : sLinkVB											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
long DevIODBTRCreateLnkHisto( long lNumber, DEVIODBLINKHISTO *sLinkVB )
{
USHORT usErreur = DEVIO_RETOUR_OK;
CHAR achFichier[MAX_PATH];
FILE *pFic ;
_DEVIO_OBJECTHISTO_LINK sLink;
CHAR pszTmp[MAX_PATH+1];
int i;

	// pas d'indice pour ce fichier car 1 enregistrement n'est pas une entite au sens DevIO

	// contruction du chemin complet du fichier
	sprintf( achFichier, "%s\\%s", G_achPathDB, DEVIO_DB_FILE_HISTOLINK );

	// ouverture du fichier (creation)
	pFic = fopen( achFichier, "a" );
	if( pFic != NULL )
		fclose( pFic );

	// ouverture du fichier (effacement)
	pFic = fopen( achFichier, "wb" );
	if( pFic != NULL )
	{
		// pour tous les enreg
		for( i = 0; ( i < lNumber ) && ( usErreur == DEVIO_RETOUR_OK ); i++ )
		{
			// RAZ data
			memset( &sLink, 0, sizeof( sLink ));

			// Number histo
			sLink.usHistoNumber = (USHORT)sLinkVB[i].lHisto;

			if( sLink.usHistoNumber != DEVIO_UNSIGNIFIANT )
			{
				// Number Donnee
				sLink.usDataNumber = (USHORT)sLinkVB[i].lDonnee;
				
				// Type Donnee
				sLink.usDataType = sLinkVB[i].usTypeDonnee;

				// adresse bloc
				if( ConvertStringVB_2_C( sLinkVB[i].pszAdrBloc, pszTmp ))
					strcpy( sLink.aucBlocAddress , pszTmp );
				else
					usErreur = DEVIO_SYSTEM_ERROR;

				// adresse donnee
				if( ConvertStringVB_2_C( sLinkVB[i].pszAdrDonnee, pszTmp ))
					strcpy( sLink.aucDataAddress, pszTmp );
				else
					usErreur = DEVIO_SYSTEM_ERROR;

				// si pas d'erreur
				if( usErreur == DEVIO_RETOUR_OK )
					fwrite( &sLink, sizeof( sLink ), 1, pFic );

			}
			else
			{
				sLink.usDataNumber = DEVIO_UNSIGNIFIANT;
				sLink.usDataType = DEVIO_UNSIGNIFIANT;
			}
		}

		// fermeture fichier 
		fclose( pFic );
	}
	else
		usErreur = DEVIO_RETOUR_ERROPENFLE;


return( usErreur );
}

// Appel VB
long __stdcall DevIODBVBTRCreateLnkHisto( long lNbEnreg, DEVIODBLINKHISTO *sLinkVB )
{
	__try
	{
		return ( DevIODBTRCreateLnkHisto( lNbEnreg, sLinkVB ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateLnkHisto( long lNbEnreg, DEVIODBLINKHISTO *sLinkVB )
{
	return ( DevIODBTRCreateLnkHisto( lNbEnreg, sLinkVB ));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateTaches							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Taches						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stTaches											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateTaches(long lIndice,long lNbEnreg,DEVIODBTACHE *stTaches)
{
	__try
	{
		return (DevIODBTRCreateTaches(lIndice,lNbEnreg, stTaches));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateTaches(long lIndice,long lNbEnreg,DEVIODBTACHE *stTaches)
{
	return (DevIODBTRCreateTaches( lIndice, lNbEnreg,stTaches));
}
// Fct
long DevIODBTRCreateTaches(long lIndice,long lNbEnreg,DEVIODBTACHE *stTaches)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_TASK sTaches;
	CHAR	pszNom[MAX_PATH];
	CHAR	pszFichier[MAX_PATH];
	CHAR	pszArg[MAX_PATH];
	CHAR	pszChExe[MAX_PATH];
	long i;
	BOOL	bRetour;


	// RAZ data
	memset(&sTaches,0,sizeof(sTaches));

	// contruction du chemin complet du fichier Taches
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_TASK);

	// si compile complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier 
		pFic = fopen(achFichier, "a+b");
	}
	else
	{
		// ouverture du fichier pour modification
		pFic = fopen(achFichier,"a");

		if(pFic)
		{
			fclose(pFic);
		}
		pFic = fopen(achFichier,"r+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// pour tous les enreg
		for (i=0;(i<lNbEnreg) && (usErreur == DEVIO_RETOUR_OK); i++)
		{
			memset(sTaches.sHeader.aucName,0,DEVIO_LEN_OBJECT_NAME);
			memset(sTaches.aucDirFile,0,MAX_PATH);
			memset(sTaches.aucArguments,0,MAX_PATH);
			memset(sTaches.aucWorkingPath,0,MAX_PATH);

			bRetour = ConvertStringVB_2_C(stTaches[i].pszNom,pszNom);
			bRetour = ConvertStringVB_2_C(stTaches[i].pszFichier,pszFichier);
			bRetour = ConvertStringVB_2_C(stTaches[i].pszArg,pszArg);
			bRetour = ConvertStringVB_2_C(stTaches[i].pszChExe ,pszChExe );

			if(bRetour)
			{
				// si compile complete
				if(lIndice == DEVIO_UNSIGNIFIANT_L)
				{
					// on se positionne à la fin
					fseek(pFic,0,SEEK_END);
				}
				else
				{
					// on se positionne à l'indice demande
					fseek(pFic,(lIndice  * sizeof(sTaches)),SEEK_SET);
				}
				// handle
				sTaches.sHeader.hHandle = stTaches[i].lHandle ;

				// Type
				sTaches.usType = stTaches[i].usType;


				// synchrone
				sTaches.bSynchrone = stTaches[i].bSynchrone;

				// Nom 
				strcpy(sTaches.sHeader.aucName , pszNom );

				// fichier
				strcpy(sTaches.aucDirFile , pszFichier );

				// arg
				strcpy(sTaches.aucArguments  , pszArg );

				// chemin d'execution
				strcpy(sTaches.aucWorkingPath  ,pszChExe );

				// 
				sTaches.sDayTimeStart.sTime.ulTimeT = 0;
				sTaches.sDayTimeStart.sTime.usMs = 0;
				sTaches.sDayTimeStop.sTime.ulTimeT = 0;
				sTaches.sDayTimeStop.sTime.usMs = 0;

				// Jour 
				sTaches.sDayTimeStart.usDay = (USHORT) stTaches[i].lJourDeb;
				sTaches.sDayTimeStop.usDay = (USHORT) stTaches[i].lJourFin;

				// Mois
				sTaches.sDayTimeStart.usMonth = (USHORT) stTaches[i].lMoisDeb;
				sTaches.sDayTimeStop.usMonth = (USHORT) stTaches[i].lMoisFin;

				// Annee
				sTaches.sDayTimeStart.usYear = (USHORT) stTaches[i].lAnneeDeb;
				sTaches.sDayTimeStop.usYear = (USHORT) stTaches[i].lAnneeFin;

				// Heure
				sTaches.sDayTimeStart.usHour = (USHORT) stTaches[i].lHeureDeb;
				sTaches.sDayTimeStop.usHour = (USHORT) stTaches[i].lHeureFin;

				// Minute
				sTaches.sDayTimeStart.usMinute = (USHORT) stTaches[i].lMinuteDeb;
				sTaches.sDayTimeStop.usMinute = (USHORT) stTaches[i].lMinuteFin;

				// Seconde
				sTaches.sDayTimeStart.usSecond = (USHORT) stTaches[i].lSecondeDeb;
				sTaches.sDayTimeStop.usSecond = (USHORT) stTaches[i].lSecondeFin;

				// Jour de la semaine
				sTaches.sDayTimeStart.usNumDayInWeek = (USHORT) stTaches[i].lJourSemDeb;
				sTaches.sDayTimeStop.usNumDayInWeek = (USHORT) stTaches[i].lJourSemFin;

				// 
				sTaches.sDayTimeStart.usNumWeekInYear = DEVIO_UNSIGNIFIANT;
				sTaches.sDayTimeStop.usNumWeekInYear = DEVIO_UNSIGNIFIANT;

				// periodicite & fuseau horaire
				sTaches.bPeriodic = stTaches[i].bPeriode;
				sTaches.ucTimeZone = (UCHAR)stTaches[i].ucTimeZone;

				// Evt
				sTaches.sHeader.usEvenFamilly = (USHORT)stTaches[i].usEvt ;

				// affecte client pour les abonnees
				sTaches.sHeader.ulClients  = DevIODBAbonnees(
													stTaches[i].bOpc,
													stTaches[i].bDDE ,
													stTaches[i].bArchive,
													stTaches[i].bSNMP );

				// init pExtention
				sTaches.sHeader.pExtension = NULL;

				// init psFctCallBack
				sTaches.sHeader.psFctCallBack = NULL;

				// init Status
				sTaches.sHeader.usStatus = DEVIO_OK;

				// init ulTime
				sTaches.sHeader.sTime.ulTimeT = 0;

				// init usMs
				sTaches.sHeader.sTime.usMs = 0;

				// init routage
				sTaches.sHeader.psOutputLink = NULL;

				fwrite(&sTaches,sizeof(sTaches),1,pFic);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateDico								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  du dico						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stDico											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateDico(long lIndice,long lNbEnreg, DEVIODBDICO *stDico)
{
	__try
	{
		return (DevIODBTRCreateDico( lIndice,lNbEnreg,stDico));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateDico(long lIndice,long lNbEnreg, DEVIODBDICO *stDico)
{
	return (DevIODBTRCreateDico(lIndice,lNbEnreg, stDico));
}
// Fct
long DevIODBTRCreateDico(long lIndice,long lNbEnreg, DEVIODBDICO *stDico)
{
	long	usErreur = DEVIO_RETOUR_OK;
	// ED le 15/03/2006 : on distingue le dico de l'identité..
	_DEVIO_RECORD_DICTIONNARY sDico;
	_DEVIO_ID sDicoEq;
	FILE *hFileTxt,*hFileDBXml,*hFileDvo,*hFileDvoEq;	
	CHAR  pszRepFile[MAX_PATH];
	CHAR  pszRepFileEq[MAX_PATH];
	long i;
	CHAR	pszNom[MAX_PATH+1];
	CHAR	pszEquipment[MAX_PATH+1];
	BOOL	bOuvertureFichier;

	// RAZ data
	memset(&sDico,0,sizeof(sDico));

	// contruction du chemin complet du fichier Dico
	sprintf(pszRepFile,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_DICTIONNARY);

	// contruction du chemin complet du fichier Dico equation
	sprintf(pszRepFileEq,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_DICTIONNARY_EQUATION);

	// si l'indice est unsignifiant cela signifie que c'est une compilation complete
	if(lIndice == DEVIO_UNSIGNIFIANT_L)
	{
		// ouverture du fichier pour creation complete
		hFileDvo = fopen(pszRepFile, "a+b");

		// ouverture du fichier pour creation complete
		hFileDvoEq = fopen(pszRepFileEq, "a+b");

		// ouverture du dico TXT
		// les fichiers dico txt et XML sont obligatoirement crees complet
		// @@ BG a voir pour creer une fct qui recree uniquement ces fichiers
		sprintf(pszRepFile,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DICTIONNARY_TXT);

		hFileTxt = fopen(pszRepFile,"at");

		// ouverture de la trace du contenu de la base en XML.
		sprintf(pszRepFile,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DICTIONNARY_XML);

		hFileDBXml = fopen(pszRepFile,"at");

		if ((hFileDvo != NULL)&&(hFileTxt!=NULL)&&(hFileDBXml!=NULL))
		{
			bOuvertureFichier = TRUE;
		}
		else
		{
			bOuvertureFichier = FALSE;
		}
	}
	else
	{
		// ouverture du fichier pour modification
		hFileDvo  = fopen(pszRepFile,"a");

		if(hFileDvo)
		{
			fclose(hFileDvo);
		}
		hFileDvo = fopen(pszRepFile,"r+b");

		if ((hFileDvo != NULL))
		{
			bOuvertureFichier = TRUE;
			// ouverture du fichier dico equation pour modification
			hFileDvoEq  = fopen(pszRepFileEq,"a");

			if(hFileDvoEq)
			{
				fclose(hFileDvoEq);
			}
			hFileDvoEq = fopen(pszRepFileEq,"r+b");

			if ((hFileDvoEq != NULL))
			{
				bOuvertureFichier = TRUE;
			}
			else
			{
				bOuvertureFichier = FALSE;
			}

		}
		else
		{
			bOuvertureFichier = FALSE;
		}

	}

	// si ouverture OK 
	if (bOuvertureFichier )
	{
		for(i=0;i<lNbEnreg;i++)
		{
			memset(sDico.aucName,0,DEVIO_LEN_OBJECT_NAME);
			memset(sDicoEq.aucName ,0,DEVIO_LEN_OBJECT_LONG_NAME);

			// si compile complete
			if(lIndice == DEVIO_UNSIGNIFIANT_L)
			{
				// on se positionne à la fin
				fseek(hFileDvo,0,SEEK_END);
				fseek(hFileDvoEq,0,SEEK_END);

			}
			else
			{
				// on se positionne à l'indice demande
				fseek(hFileDvo,(lIndice  * sizeof(sDico)),SEEK_SET);
				fseek(hFileDvoEq,(lIndice  * sizeof(sDicoEq)),SEEK_SET);
			}
			if(ConvertStringVB_2_C(stDico[i].pszNom,pszNom))
			{
				if(ConvertStringVB_2_C(stDico[i].pszEquipment,pszEquipment))
				{
					// handle
					sDico.hObjectHandle  = stDico[i].lHandle;
					sDicoEq.hObjectHandle = stDico[i].lHandle;

					// nom 
					strcpy(sDico.aucName , pszNom);
					// si nom vide c'est que l'entite a ete supprimee
					if(pszNom[0] == 0)
					{
						sDicoEq.aucName[0] = 0;
					}
					else
					{
						// si nom eq renseigne
						if(pszEquipment[0] != 0)
						{
							sprintf(sDicoEq.aucName,"%s%c%s", 
								pszEquipment, DEVIO_LONG_NAME_SEPARATION_CHAR, pszNom);
						}
						else
						{
							strcpy(sDicoEq.aucName , pszNom);
						}
					}

					// Type
					sDico.usObjectType  = (USHORT)stDico[i].usType ;
					sDicoEq.usObjectType = (USHORT)stDico[i].usType ;

					// Num dans le type
					sDico.usObjectNumber = (USHORT) stDico[i].lNumType ;
					sDicoEq.usObjectNumber = (USHORT) stDico[i].lNumType;

					fwrite(&sDico,sizeof(sDico),1,hFileDvo);
					fwrite(&sDicoEq,sizeof(sDicoEq),1,hFileDvoEq);

					// si compile complete
					if(lIndice == DEVIO_UNSIGNIFIANT_L)
					{
						fprintf (hFileTxt, "%010lu", stDico[i].lHandle);
						// nom long si equipement, nom court sinon
						if (pszEquipment[0] != '\0')
						{
							fprintf (hFileTxt, "\t%s%c%s", pszEquipment, DEVIO_LONG_NAME_SEPARATION_CHAR, pszNom);
						}
						else
						{
							fprintf (hFileTxt, "\t%s", pszNom);
						}

						fprintf (hFileTxt, "\t%s", pszNom);
						fprintf (hFileTxt, "\t%s\t%2hu", DevIOObjectType2Text(stDico[i].usType ), stDico[i].usType);
						fprintf (hFileTxt, "\t%06hu\n", (USHORT) stDico[i].lNumType);

						fprintf(hFileDBXml,"\n  <DEVIO_OBJECT>");
						fprintf(hFileDBXml,"\n     <NAME>%s</NAME> ",pszNom);
						fprintf(hFileDBXml,"\n     <TYPE>%s</TYPE>",DevIOObjectType2Text(stDico[i].usType));
						fprintf(hFileDBXml,"\n     <HANDLE>%010lu</HANDLE> ",stDico[i].lHandle);
						fprintf(hFileDBXml,"\n     <NUMBER>%06hu</NUMBER>  ",(USHORT) stDico[i].lNumType);
						fprintf(hFileDBXml,"\n   </DEVIO_OBJECT>");

					}
				}
			}
		}
		fclose(hFileDvo);
		fclose(hFileDvoEq);

		if(lIndice == DEVIO_UNSIGNIFIANT_L)
		{
			fclose(hFileTxt);
			fclose(hFileDBXml);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateRoutage							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  du routage						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stRoutage											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateRoutage(long lIndice,DEVIODBLINK *stRoutage)
{
	__try
	{
		return (DevIODBTRCreateRoutage(lIndice, stRoutage));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateRoutage(long lIndice,DEVIODBLINK *stRoutage)
{
	return (DevIODBTRCreateRoutage( lIndice,stRoutage));
}
// Fct
long DevIODBTRCreateRoutage(long lIndice,DEVIODBLINK *stRoutage)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_OBJECT_LINK sRoutage;

	// RAZ data
	memset(&sRoutage,0,sizeof(sRoutage));

	// contruction du chemin complet du fichier Rout Donnees
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_OUTPUTLINK);
	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w+b");
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);
		
		// Number Source
		sRoutage.usOriginObjectNumber = (USHORT)stRoutage->lDesti ;

		// Type Source
		sRoutage.usOriginObjectType = stRoutage->usTypeDesti;

		// Number Desti
		sRoutage.usDestinationObjectNumber = (USHORT)stRoutage->lSource  ;

		// Type Desti
		sRoutage.usDestinationObjectType  = stRoutage->usTypeSource ;



		fwrite(&sRoutage,sizeof(sRoutage),1,pFic);

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateInhibe							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des inhibitions				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stInhibe											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateInhibe(long lIndice, DEVIODBLINK *stInhibe)
{
	__try
	{
		return (DevIODBTRCreateInhibe(lIndice, stInhibe));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateInhibe(long lIndice,DEVIODBLINK *stInhibe)
{
	return (DevIODBTRCreateInhibe(lIndice, stInhibe));
}
// Fct
long DevIODBTRCreateInhibe(long lIndice,DEVIODBLINK *stInhibe)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_OBJECT_LINK sInhibe;

	// RAZ data
	memset(&sInhibe,0,sizeof(sInhibe));

	// contruction du chemin complet du fichier Rout Donnees
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_INHIBITION);
	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w+b");
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);

		// Number Source
		sInhibe.usOriginObjectNumber = (USHORT)stInhibe->lSource  ;

		// Type Source
		sInhibe.usOriginObjectType = stInhibe->usTypeSource;

		// Number Desti
		sInhibe.usDestinationObjectNumber = (USHORT)stInhibe->lDesti ;

		// Type Desti
		sInhibe.usDestinationObjectType  = stInhibe->usTypeDesti ;

		fwrite(&sInhibe,sizeof(sInhibe),1,pFic);

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateAcquisition						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Acquisitions				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : sLinkVB											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
long DevIODBTRCreateAcquisition( long lNumber, DEVIODBLINK *sLinkVB )
{
USHORT usErreur = DEVIO_RETOUR_OK;
CHAR achFichier[MAX_PATH];
FILE *pFic ;
_DEVIO_OBJECT_LINK sLink;
int i;

	// pas d'indice pour ce fichier car 1 enregistrement n'est pas une entite au sens DevIO

	// contruction du chemin complet du fichier
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_TRIGGER_READ);

	// ouverture du fichier (creation)
	pFic = fopen( achFichier, "a" );
	if( pFic != NULL )
		fclose( pFic );

	// ouverture du fichier (effacement)
	pFic = fopen( achFichier, "wb" );
	if( pFic != NULL )
	{
		// pour tous les enreg
		for( i = 0; ( i < lNumber ) && ( usErreur == DEVIO_RETOUR_OK ); i++ )
		{
			// RAZ data
			memset( &sLink, 0, sizeof( sLink ));

			// Number Source
			sLink.usOriginObjectNumber = (USHORT)sLinkVB[i].lSource;

			if( sLink.usOriginObjectNumber != DEVIO_UNSIGNIFIANT )
			{
				// Type Source
				sLink.usOriginObjectType = sLinkVB[i].usTypeSource;

				// Number Desti
				sLink.usDestinationObjectNumber = (USHORT)sLinkVB[i].lDesti;

				// Type Desti
				sLink.usDestinationObjectType = sLinkVB[i].usTypeDesti;

				fwrite(&sLink,sizeof(sLink),1,pFic);
			}
			else
			{
				sLink.usOriginObjectType = DEVIO_UNSIGNIFIANT;
				sLink.usDestinationObjectNumber = DEVIO_UNSIGNIFIANT;
				sLink.usDestinationObjectType = DEVIO_UNSIGNIFIANT;
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
		usErreur = DEVIO_RETOUR_ERROPENFLE;

return( usErreur );
}
// Appel VB
long __stdcall DevIODBVBTRCreateAcquisition( long lNumber, DEVIODBLINK *sLinkVB )
{
	__try
	{
		return( DevIODBTRCreateAcquisition( lNumber, sLinkVB ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateAcquisition( long lNumber, DEVIODBLINK *sLinkVB )
{
	return( DevIODBTRCreateAcquisition( lNumber, sLinkVB ));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateConnection						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Acquisitions				*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : sLinkVB											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
long DevIODBTRCreateConnection( long lNumber, DEVIODBCONNECTION *sLinkVB )
{
USHORT usErreur = DEVIO_RETOUR_OK;
CHAR achFichier[MAX_PATH];
FILE *pFic;
_DEVIO_LINK_CONNECTION sLink;
int i;

	// pas d'indice pour ce fichier car 1 enregistrement n'est pas une entite au sens DevIO

	// contruction du chemin complet du fichier
	sprintf( achFichier, "%s\\%s", G_achPathDB, DEVIO_DB_FILE_TRIGGER_CONNECTION );

	// ouverture du fichier (creation)
	pFic = fopen( achFichier, "a" );
	if( pFic != NULL )
		fclose( pFic );

	// ouverture du fichier (effacement)
	pFic = fopen( achFichier, "wb" );
	if( pFic != NULL )
	{
		// pour tous les enreg
		for( i = 0; ( i < lNumber ) && ( usErreur == DEVIO_RETOUR_OK ); i++ )
		{
			// RAZ data
			memset( &sLink, 0, sizeof( sLink ));

			// Number Source
			sLink.sObjectLink.usOriginObjectNumber = (USHORT)sLinkVB[i].lSource;

			if( sLink.sObjectLink.usOriginObjectNumber != DEVIO_UNSIGNIFIANT )
			{
				// Type Source
				sLink.sObjectLink.usOriginObjectType = sLinkVB[i].usTypeSource;

				// Number Desti
				sLink.sObjectLink.usDestinationObjectNumber = (USHORT)sLinkVB[i].lDesti;

				// Type Desti
				sLink.sObjectLink.usDestinationObjectType = sLinkVB[i].usTypeDesti;

				// nb tentatives max
				sLink.usMaxRetry = sLinkVB[i].usMaxRetry;

				// intervalle en ms
				sLink.ulInterval = sLinkVB[i].lInterval * 1000;

				fwrite( &sLink, sizeof( sLink ), 1, pFic );
			}
			else
			{
				sLink.sObjectLink.usOriginObjectType = DEVIO_UNSIGNIFIANT;
				sLink.sObjectLink.usDestinationObjectNumber = DEVIO_UNSIGNIFIANT;
				sLink.sObjectLink.usDestinationObjectType = DEVIO_UNSIGNIFIANT;
			}
		}

		// fermeture du fichier 
		fclose( pFic );
	}
	else
		usErreur = DEVIO_RETOUR_ERROPENFLE;

return( usErreur );
}
// Appel VB
long __stdcall DevIODBVBTRCreateConnection( long lNumber, DEVIODBCONNECTION *sLinkVB )
{
	__try
	{
		return ( DevIODBTRCreateConnection( lNumber, sLinkVB ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateConnection( long lNumber, DEVIODBCONNECTION *sLinkVB )
{
	return( DevIODBTRCreateConnection( lNumber, sLinkVB ));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateTabMemDonnees					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du tableau de toutes les données du projet		*
 *					pour permettre de verifier pour la compile du pseudo	*
 *					que la donnees existe bien								*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Nom de la donnees									*
 *							ID de la donnees								*
 *							Flag si premiere donnees						*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateTabMemDonnees()
{
	__try
	{
		return (DevIODBTRCreateTabMemDonnees());
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateTabMemDonnees()
{
	return (DevIODBTRCreateTabMemDonnees());
}
// Fct
long DevIODBTRCreateTabMemDonnees()
{
long usErreur = DEVIO_RETOUR_OK;
FILE *pFic;
USHORT usTaille;
CHAR	achFichier[MAX_PATH];

	// contruction du chemin complet du fichier Dico equation
	sprintf(achFichier,"%s\\%s", G_achPathDB,DEVIO_DB_FILE_DICTIONNARY_EQUATION);

	// ouverture du fichier
	pFic = fopen(achFichier, "r+b");

	if (pFic)
	{
		G_ulNbDonnees = 0;
		G_psTabDonnees = (_PDEVIO_ID)malloc (100* sizeof (_DEVIO_ID));

		if (G_psTabDonnees != NULL)
		{
			// lecture du fichier
			while (((usTaille = fread(&G_psTabDonnees[G_ulNbDonnees], 
									sizeof(_DEVIO_ID), 
									1, pFic )) > 0) && (G_psTabDonnees != NULL))
			{
				G_ulNbDonnees++;
				if ((G_ulNbDonnees  % 100) == 0)
				{
					// Réallouer de la memoire
					G_psTabDonnees= (_PDEVIO_ID)realloc(G_psTabDonnees, 
						((G_ulNbDonnees  +100)*sizeof(_DEVIO_ID)));
				}
			}
			// fermeture du fichier
			fclose (pFic);
		}
		else
		{
			usErreur = DEVIO_RETOUR_ERRMEM;
		}
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateTabFicDonnees					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du tableau de toutes les données du projet		*
 *					pour permettre de verifier pour la compile du pseudo	*
 *					que la donnees existe bien								*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Nom de la donnees									*
 *							ID de la donnees								*
 *							Flag si premiere donnees						*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateTabFicDonnees(DEVIODBDICO *stDico, BOOL bPremier, LPSTR pszFic)
{
	__try
	{
		return (DevIODBCreateTabFicDonnees( stDico, bPremier, pszFic));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateTabFicDonnees(DEVIODBDICO *stDico, BOOL bPremier, LPSTR pszFic)
{
	return (DevIODBCreateTabFicDonnees( stDico, bPremier, pszFic));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBModifTabFicDonnees						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Modification du tableau de toutes les données du projet	*
 *					pour permettre de verifier pour la compile du pseudo	*
 *					que la donnees existe bien								*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Ancien mnemo										*
 *						  Nouveau Mnemo (CHAINE_VIDE si supp)				*
 *						  Chemin fichier									*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRModifTabFicDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, int iTypeDonnees, LPSTR pszFic)
{
	__try
	{
		return (DevIODBModifTabFicDonnees(pszOldMnemo,pszNewMnemo,iTypeDonnees,pszFic));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRModifTabFicDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo,int iTypeDonnees, LPSTR pszFic)
{
	return (DevIODBModifTabFicDonnees(pszOldMnemo,pszNewMnemo,iTypeDonnees,pszFic));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBModifTabFicEqDonnees					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Modification du tableau de toutes les données du projet	*
 *					pour permettre de verifier pour la compile du pseudo	*
 *					que la donnees existe bien								*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Ancien mnemo										*
 *						  Nouveau Mnemo (CHAINE_VIDE si supp)				*
 *						  Chemin fichier									*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRModifTabFicEqDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, LPSTR pszFic)
{
	__try
	{
		return (DevIODBModifTabFicEqDonnees(pszOldMnemo,pszNewMnemo,pszFic));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRModifTabFicEqDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo,LPSTR pszFic)
{
	return (DevIODBModifTabFicEqDonnees(pszOldMnemo,pszNewMnemo,pszFic));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBDeleteTabMemDonnees					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : supression du tableau de toutes les données du projet	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :  Aucun                                             *
 *																			*
 *   Parametres d'appel : Aucun												*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
void __stdcall DevIODBVBTRDeleteTabMemDonnees()
{
	__try
	{
		DevIODBDeleteTabMemDonnees();
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

// Appel C
DEVIODB void DevIODBCTRDeleteTabMemDonnees()
{
	DevIODBDeleteTabMemDonnees( );
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBVerifFormule							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Verifie si la chaine formule est correct et stock dans	*
 *					la structure G_psTabDonnes la chaine pseudo				*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : La chaine de la formule							*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRVerifFormule(LPSTR pszFormule)
{
	__try
	{
		return (DevIODBVerifFormule( pszFormule));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRVerifFormule(LPSTR pszFormule)
{
	return (DevIODBVerifFormule( pszFormule));
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateVarFicPseudo						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Création du fichier psudo de la var passé en param		*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Le nom de la variable								*
 *						  Equation1											*
 *						  Equation2											*
 *						  Chemin ou doit etre crée le fichier pseudo		*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateVarFicPseudo(LPSTR pszNomVar, 
											 LPSTR pszEquation1,
											 LPSTR pszEquation2,
											 LPSTR pszCheminFic,
											 BOOL bDeuxEquations)
{
	__try
	{
		return (DevIODBCreateVarFicPseudo( pszNomVar,pszEquation1, pszEquation2,pszCheminFic,bDeuxEquations));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateVarFicPseudo(LPSTR pszNomVar, 
											 LPSTR pszEquation1,
											 LPSTR pszEquation2,
											 LPSTR pszCheminFic,
											 BOOL bDeuxEquations)
{
	return (DevIODBCreateVarFicPseudo( pszNomVar,pszEquation1, pszEquation2,pszCheminFic,bDeuxEquations));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevioGetVersion								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Donne la version de l'API								*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Version API										*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRGetVersion(int *piVersion) 
{
	__try
	{
		return (DevIODBGetVersion(piVersion));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRGetVersion(int *piVersion) 
{
	return (DevIODBGetVersion( piVersion));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevioGetRevision								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Donne la Revision de l'API								*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Revision API										*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRGetRevision(int *piRevision) 
{
	__try
	{
		return (DevIODBGetRevision(piRevision));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRGetRevision(int *piRevision) 
{
	return (DevIODBGetRevision( piRevision));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevioGetIDAPI									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Donne l'id de l'API								*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : ID API										*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRGetIDAPI(LPSTR pszID, LPSTR pszPack) 
{
	__try
	{
		return (DevIODBGetIDAPI( pszID, pszPack));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRGetIDAPI(LPSTR pszID, LPSTR pszPack) 
{
	return (DevIODBGetIDAPI( pszID, pszPack));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateFicSnmp							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin SNMP							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stSnmp									        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
long __stdcall DevIODBVBTRCreateFicSnmp(long lIndice,DEVIODBSNMP  *stSnmp)
{
	__try
	{
		return (DevIODBTRCreateFicSnmp(lIndice, stSnmp));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB long DevIODBCTRCreateFicSnmp(long lIndice,DEVIODBSNMP *stSnmp)
{
	return (DevIODBTRCreateFicSnmp(lIndice, stSnmp));
}
// Fct
long DevIODBTRCreateFicSnmp(long lIndice,DEVIODBSNMP *stSnmp)
{
USHORT	usErreur = DEVIO_RETOUR_OK;
CHAR	achFichier[MAX_PATH];
FILE    *pFic ;
CHAR	achTmp[MAX_PATH*5];
CHAR	achAdresse[MAX_PATH*4];
CHAR	achDesc[MAX_PATH];
CHAR    achMnemo[DEVIO_LEN_OBJECT_NAME+1];
CHAR	pszAddress[MAX_PATH];
CHAR	pszDesc[MAX_PATH];
CHAR	pszMnemo[MAX_PATH];
BOOL	bRetour;


	bRetour = ConvertStringVB_2_C(stSnmp->pszAddress, pszAddress);
	bRetour = ConvertStringVB_2_C(stSnmp->pszDesc, pszDesc);
	bRetour = ConvertStringVB_2_C(stSnmp->pszMnemo, pszMnemo);

	// sauvegarde de l'adresse 
	strcpy (achAdresse, pszAddress);

	// sauvegarde de la description
	strcpy (achDesc, pszDesc);

	// sauvegarde du mnemo
	strcpy (achMnemo, pszMnemo);

	// contruction du chemin complet du fichier snmp
	// @@ BG a voir avec Eric
	sprintf(achFichier,"%s\\ficsnmp.txt",G_achPathDB);

	// ouverture du fichier 
	// si premier indice -> creation du fichier
	if(lIndice == 0)
	{
		pFic = fopen(achFichier, "w");
	}
	else
	{
		pFic = fopen(achFichier, "a");
	}

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);

		// on renseigne l'adresse de base 
		if(stSnmp->bAdrBase ) 
		{
			//adresse de base
			sprintf(achTmp , "%s%s%s", CH_MIB_OID,CH_EGAL,achAdresse);
			fprintf(pFic, "%s\n",achTmp);
		}
		else
		{
			// separateur (ligne vide)
			fprintf(pFic, "\n");

			// @@ BG a voir avec Julian
			// suivant le type d'entite
			switch(stSnmp->usType )
			{
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
			case DEVIO_DATA_PHYSICAL:
			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
			case DEVIO_DATA_ARRAY:
				////////////////////////////////
				// type string (ASN_OCTETSTRING)
				////////////////////////////////
				//[STRINGx]
				sprintf(achTmp , "%s%s%s", CH_CROCHET_OUV,achMnemo,CH_CROCHET_FERM);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_OID=stSnmp->pszAddress
				sprintf(achTmp , "%s%s%s", CH_OBJECT_OID,CH_EGAL,achAdresse);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_TYPE=CH_ASN_OCTETSTRING
				sprintf(achTmp , "%s%s%s", CH_OBJECT_TYPE,CH_EGAL,CH_ASN_OCTETSTRING);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_VAL= ??? @@ BG a voir avec Julian
				sprintf(achTmp , "%s%s", CH_OBJECT_VAL,CH_EGAL);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_DESC=stSnmp->pszDesc 
				sprintf(achTmp , "%s%s%s", CH_OBJECT_DESC,CH_EGAL,achDesc);
				fprintf(pFic, "%s\n",achTmp);

				break;
			default:
				/////////////////////
				// type (ASN_INTEGER)
				/////////////////////
				//[VARx]
				sprintf(achTmp , "%s%s%s", CH_CROCHET_OUV,achMnemo,CH_CROCHET_FERM);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_OID=stSnmp->pszAddress
				sprintf(achTmp , "%s%s%s", CH_OBJECT_OID,CH_EGAL,achAdresse);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_TYPE=ASN_INTEGER
				sprintf(achTmp , "%s%s%s", CH_OBJECT_TYPE,CH_EGAL,CH_ASN_INTEGER);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_VAL= ??? @@ BG a voir avec Julian
				sprintf(achTmp , "%s%s", CH_OBJECT_VAL,CH_EGAL);
				fprintf(pFic, "%s\n",achTmp);
				//OBJECT_DESC=stSnmp->pszDesc 
				sprintf(achTmp , "%s%s%s", CH_OBJECT_DESC,CH_EGAL,achDesc);
				fprintf(pFic, "%s\n",achTmp);

				break;
			}
		}

		// fermeture du fichier 
		fclose(pFic);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}

BOOL ConvertStringVB_2_C(BSTR BstrChaineVB, PCHAR pszChaineC)
{
	// securite
	if((BstrChaineVB != NULL) && (pszChaineC != NULL))
	{
		// Convertion du nom
		if(WideCharToMultiByte(	CP_ACP, 
								0, 
								BstrChaineVB , 
								wcslen(BstrChaineVB)+1, 
								pszChaineC,
								//sizeof(pszNom), 
								MAX_PATH,
								NULL, 
								NULL))
		{
			return (TRUE);
		}
		else
		{
			return (FALSE);
		}
	}
	else
	{
		return FALSE;
	}
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBTRCreateBlocSingle						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation d'1 fichier bin d'1 Bloc						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel :													*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
long DevIODBTRCreateBlocSingle( long lNumTypeBloc, DEVIODBBLOC *stBloc, long lNbElt, DEVIODBBLOCELEMENT *stElement )
{
USHORT			usError = DEVIO_RETOUR_OK;
CHAR			achFile[MAX_PATH];
FILE			*pFile;
_PDEVIO_BLOC	psBloc;
ULONG			ulIndex;
ULONG			ulSize;
CHAR			pszString[MAX_PATH];

	// contruction du chemin complet du fichier pour un bloc donné.
	sprintf( achFile, "%s\\%s\\%s%lu%s", G_achPathDB, DEVIO_PATH_BLOCSINGLE, DEVIO_DB_FILE_BLOCK_SINGLE, lNumTypeBloc, DEVIO_EXT_DVO );
	
	switch( lNbElt )
	{
	case -1: // "effacement" du fichier (trou)
	case 0: // bloc existe mais pas d'element (1 element insignifiant)
		
		ulSize = sizeof(_DEVIO_BLOC);
		break;
	default:
		// bloc avec n elements
		ulSize = sizeof(_DEVIO_BLOC) + ((lNbElt - 1) * sizeof(_DEVIO_ELT_BLOC));
		break;
	}

	psBloc = malloc( ulSize );
	if( psBloc )
	{
		// ouverture du fichier 
		pFile = fopen( achFile, "w+b" );

		// si ouverture OK 
		if( pFile )
		{
			// RAZ data
			memset( psBloc, 0, ulSize );

			if( lNbElt >= 0 )
			{
				// init next bloc
				psBloc->pNextBloc = NULL;

				// adresse
				ConvertStringVB_2_C( stBloc->pszAdresse, pszString );
				strcpy( psBloc->sHeaderIO.aucAddress, pszString );

				// param
				ConvertStringVB_2_C( stBloc->pszParam, pszString );
				strcpy( psBloc->sHeaderIO.aucParameters, pszString );

				// Num Eq 
				psBloc->sHeaderIO.usEquipmentNumber = (USHORT)stBloc->lNumEq;

				// num bloc
				psBloc->sHeaderIO.usBlocNumber = (USHORT)stBloc->lNumBloc;

				// type IO E,S,ES
				psBloc->sHeaderIO.usIOType = (USHORT)stBloc->usIOType;

				// la periode
				psBloc->sHeaderIO.ulPeriodicity = stBloc->lPeriode;

				// handle
				psBloc->sHeader.hHandle = stBloc->lHandle;

				// Nom 
				ConvertStringVB_2_C( stBloc->pszNom, pszString );
				strcpy( psBloc->sHeader.aucName, pszString );

				// Evt
				psBloc->sHeader.usEvenFamilly = (USHORT)stBloc->usEvt;

				// affecte client pour les abonnees
				psBloc->sHeader.ulClients = DevIODBAbonnees( stBloc->bOpc, stBloc->bDDE, stBloc->bArchive, stBloc->bSNMP );

				// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
				DevIODBFlagPeriodicClient( &psBloc->sHeader.ulClients, &psBloc->sHeaderIO );

			// positionnement du client pour la lecture/ecriture de l'entite unitaire periodique
			DevIODBFlagPeriodicClient (&psBloc->sHeader.ulClients, &psBloc->sHeaderIO);

				// init Status
				psBloc->sHeader.usStatus = 0;

				// init ulTime
				psBloc->sHeader.sTime.ulTimeT = 0;

				// init usMs
				psBloc->sHeader.sTime.usMs = 0;

				// Elements du bloc
				if( lNbElt )
				{
					psBloc->usNumberOfObjects = (USHORT)lNbElt;

					for( ulIndex = 0; ulIndex < (ULONG)lNbElt; ulIndex++ )
					{
						// type Elt
						psBloc->asIdElt[ulIndex].usObjectType = (USHORT)stElement[ulIndex].lObjectType;
						// Num Elt
						psBloc->asIdElt[ulIndex].usObjectNumber = (USHORT)stElement[ulIndex].lObjectNumber;
						// init du ps
						psBloc->asIdElt[ulIndex].sMem.pVoid = NULL;
					}
				}
				else
				{
					psBloc->usNumberOfObjects = 1;
					psBloc->asIdElt[0].usObjectType = DEVIO_UNSIGNIFIANT;
					psBloc->asIdElt[0].usObjectNumber = DEVIO_UNSIGNIFIANT;
					psBloc->asIdElt[0].sMem.pVoid = NULL;
				}
			}
			else
			{
				psBloc->usNumberOfObjects = 1;
				psBloc->asIdElt[0].usObjectType = DEVIO_UNSIGNIFIANT;
				psBloc->asIdElt[0].usObjectNumber = DEVIO_UNSIGNIFIANT;
				psBloc->asIdElt[0].sMem.pVoid = NULL;
				psBloc->sHeader.hHandle = DEVIO_NO_HANDLE;
				psBloc->sHeaderIO.usBlocNumber = DEVIO_UNSIGNIFIANT;
				psBloc->sHeaderIO.usEquipmentNumber = DEVIO_UNSIGNIFIANT;
			}

			fwrite( psBloc, ulSize, 1, pFile );

			// fermeture du fichier 
			fclose( pFile );

		}
		else
			usError = DEVIO_RETOUR_ERROPENFLE; // erreur d'ouverture du fichier

		free( psBloc );
	}
	else
		usError = DEVIO_RETOUR_ERRMEM; // erreur allocation memoire

return( usError );
}
// Appel VB
long __stdcall DevIODBVBTRCreateBlocSingle( long lNumTypeBloc, DEVIODBBLOC *stBloc, long lNbElt, DEVIODBBLOCELEMENT *stElement )
{
	__try
	{
		return( DevIODBTRCreateBlocSingle( lNumTypeBloc, stBloc, lNbElt, stElement ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

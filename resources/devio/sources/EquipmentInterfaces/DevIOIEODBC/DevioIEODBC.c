/****************************************************************************
/*
/*	NOM FICHIER	:	DevIOIEODBC.C
/*
/*	COMMENTAIRES:	Protocole interface Base de données avec ODBC 
/*
/*
/*	COMPILATION	:
/*					
/*	LIBRAIRIE	:
/*
/*	REFERENCES	:	(c)Technilog - Gif Sur Yvette - Produit déposé APP				
/*					E Thebault - juillet 2004 
/*
/****************************************************************************/

#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>
#include <stdlib.H>			// fonction utilitaire
#include <stdio.H>			// les entrées sorties
#include <string.H>			// traitement des chaînes
#include <io.h>
#include <time.h>			// traitement de la date et de l'heure

#include <Odbcinst.h>
#include <Odbcss.h>
#if (_MSC_VER < 1600)
#include <Odbcver.h>
#endif
#include <sql.h>
#include <sqlext.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIOCreateThread.h"
#include "Devio.h"
#include "DevioKit.h"

#include "DevioIEODBC.h"		// entete du protocole


S_DEVIO_CONTEXT	DevIoContext;	// contexte

BASE_EQUIPEMENT  sInfoBaseEq;	// information propre à la base qui est représenté par 
								// par un "équipement" sous DevioStudio

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCInit								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	initialisation de l'interface											*
*																			*
*																			*
*****************************************************************************/
VOID DevIOIEODBCInit(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
	// demande de visu ou non des traces
	DevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;


	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Data Base			:  <%s> ", pInit->pszDataBase);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Board				:  <%s> ", pInit->sBoard.sHeader.aucName);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Parameter(s)			:  <%s> ", pInit->sBoard.aucParameters);				
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Board address			:  <%s> ", pInit->sBoard.aucAddress);	
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Board type			:  <%s> ", DevIOBoardType2Text(pInit->sBoard.usType));	
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Name - Handle - Number INTF	:  <%s> - H(%lu) - N(%u) ", 
									pInit->sEquipmentInterface.sHeader.aucName,
									pInit->sEquipmentInterface.sHeader.hHandle,
									pInit->usInterfaceNumber );
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n PathFile			:  <%s> ", pInit->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n MaxServices			:  <%u> ", pInit->sEquipmentInterface.usNbMaxServices);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Slave(s)			:  <%s> ", pInit->sEquipmentInterface.aucSlaves);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n DefaultTimeOut			:  <%lu> ", pInit->sEquipmentInterface.ulTimeOut);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n DefaultMaxRetry		:  <%u> ", pInit->sEquipmentInterface.usMaxRetry);
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Debug on Screen 		:  <%s> ", ((pInit->sEquipmentInterface.bScreen== TRUE)?"ON":"OFF"));

	// memo du chemin de la base DevI/O
	strcpy (DevIoContext.pszDataBase, pInit->pszDataBase);

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.iFreeCodification = ERR_DevIOIEODBC_0;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n  ** Initialisation OK **");
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCExtraireParametre					*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	recherche l'information suivant le format et la chaine passé			*
*   et retourne le champ spécifique									 		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCExtraireParametre(PCSTR pcArg, PCSTR pcChaineParam, PSTR pcResultFirst, UINT uiResultSize)
{
PSTR	pcArgFirst;
PCSTR	pcChaineParamLast;
PCSTR	pcResultLast;
BOOL	bQuoted;
	
	// Chercher le marqueur de l'argument
	pcArgFirst = strstr(pcChaineParam, pcArg);
	if ( pcArgFirst == NULL )
	{
		// Marqueur non trouvé
		*pcResultFirst = '\0';
		return;
	}

	// Se placer à la fin du marqueur
	pcArgFirst += strlen(pcArg);

	// Ignorer les espaces entre le marqueur et la valeur de l'argument
	pcChaineParamLast = pcChaineParam + strlen(pcChaineParam);
	while ( pcArgFirst < pcChaineParamLast && isspace(*pcArgFirst) )
	{
		++pcArgFirst;
	}

	// Vérifier si la valeur est entre guillemets
	bQuoted = (*pcArgFirst == '"');
	if ( bQuoted )
	{
		++pcArgFirst;
	}

	// Copier les caractères de la valeur de l'argument
	pcResultLast = pcResultFirst + uiResultSize;
	while ( pcResultFirst < pcResultLast &&
			pcArgFirst < pcChaineParamLast &&
			( bQuoted && *pcArgFirst != '"' || !bQuoted && !isspace(*pcArgFirst) ) )
	{
		*pcResultFirst = *pcArgFirst;
		++pcResultFirst;
		++pcArgFirst;
	}

	if ( pcResultFirst == pcResultLast )
	{
		--pcResultFirst;
	}

	*pcResultFirst = '\0';
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCNotifyEquipmentStatus				*
*																			*
*****************************************************************************/

VOID DevIOIEODBCNotifyEquipmentStatus(_DEVIO_OBJECT_HANDLE hEquipmentHandle, USHORT usStatus, INT iFreeCodification, BOOL bHeritage)
{
	DEVIO_SRV_STATUS sSrvStatus;
	memset(&sSrvStatus, 0, sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.usObjectType = DEVIO_EQUIPMENT;
	sSrvStatus.sObjectId.hObjectHandle = hEquipmentHandle;
	strcpy(sSrvStatus.sObjectId.aucName,"");

	sSrvStatus.sStatus.usEquipment = usStatus;
	sSrvStatus.sStatus.iFreeCodification = iFreeCodification;
	sSrvStatus.bHeritage = bHeritage;

	// dump écran de la requête
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_STATUS, &sSrvStatus);

	// envoi du status au serveur
	DevIOReqSend(DevIoContext.aucServerName, DEVIO_RID_STATUS, &sSrvStatus, sizeof(sSrvStatus), DEVIO_PRIORITY_MIDLE_LOW);
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCErrorScreenMsg						*
*																			*
*****************************************************************************/

VOID DevIOIEODBCErrorScreenMsg(SQLSMALLINT handleType, SQLHANDLE handle)
{
SQLSMALLINT recNumber;
SQLCHAR errorMessage[SQL_MAX_MESSAGE_LENGTH];
SQLSMALLINT errorMessageSize;
SQLRETURN rc;

	recNumber = 1;

	do
	{
		rc = SQLGetDiagField(handleType, handle, recNumber, SQL_DIAG_MESSAGE_TEXT,
			errorMessage, sizeof(errorMessage), &errorMessageSize);

		if ( rc == SQL_SUCCESS || rc == SQL_SUCCESS_WITH_INFO )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n %s", errorMessage);
			++recNumber;
		}
	}
	while ( rc == SQL_SUCCESS || rc == SQL_SUCCESS_WITH_INFO );
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCConnexionEquipment					*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	connection des équipements, chaque équipement représente une base		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT		usCmp;
USHORT		usCmpEquipment;
BOOL		bOk;
SQLRETURN	retcode;

	// controle la presence d'équipements
	if(psReqEquipment->usNumberOfEquipment==0)
	{
		//pas equipement connecter
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Aucun equipement present");
	}
	else
	{
		for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
		{
			DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Tentative de connexion a l'equipement %s",psReqEquipment->sEquipment[usCmp].aucAddress);
			
			// Contrôle si l'équipement à déjà éte connnecté, dans ce cas on ne le reconnecte pas  
			bOk = TRUE;
			for (usCmpEquipment = 0 ; usCmpEquipment < MAX_NB_ODBC_EQUIPMENT ; usCmpEquipment++)
			{
				if (sInfoBaseEq.sDevioBase[usCmpEquipment].connected &&
					sInfoBaseEq.sDevioBase[usCmpEquipment].hHandle == psReqEquipment->sEquipment[usCmp].hHandle)
				{
					// Cet équipement est déjà connecté
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_ALREADY, ERR_DevIOIEODBC_0, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_0;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n L'equipement %s est deja connecte",psReqEquipment->sEquipment[usCmp].aucAddress);
					break;
				}
			}
			
			if ( bOk )
			{
				// Chercher un emplacement libre dans sInfoBaseEq
				for (usCmpEquipment = 0 ; usCmpEquipment < MAX_NB_ODBC_EQUIPMENT ; usCmpEquipment++)
				{
					if ( !sInfoBaseEq.sDevioBase[usCmpEquipment].connected ) break;
				}
				
				if ( usCmpEquipment == MAX_NB_ODBC_EQUIPMENT )
				{
					// Pas d'emplacement libre
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_TOO_SMALL, ERR_DevIOIEODBC_1, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_1;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Connexion de l'equipement %s impossible:"
						"\n Le nombre maximum d'équipements connectés simultanéments (%d) est atteint",
						psReqEquipment->sEquipment[usCmp].aucAddress, MAX_NB_ODBC_EQUIPMENT);
				}
			}
			
			if ( bOk )
			{
				//affiche l'information de connexion possible
				DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Connexion a l'equipement %s possible",psReqEquipment->sEquipment[usCmp].aucAddress);

				//recupère l'adresse de la base (nom de la base)
				strcpy(sInfoBaseEq.sDevioBase[usCmpEquipment].aucAddressBase,psReqEquipment->sEquipment[usCmp].aucAddress);
				
				// récupère le Handle de la base de donnée
				sInfoBaseEq.sDevioBase[usCmpEquipment].hHandle=psReqEquipment->sEquipment[usCmp].hHandle;

				//Recupération des paramètres pour la connection ODBC
				sInfoBaseEq.sDevioBase[usCmpEquipment].ulTimeOut = psReqEquipment->sEquipment[usCmp].ulTimeOut / 1000;
				DevIOIEODBCExtraireParametre(USER " ", psReqEquipment->sEquipment[usCmp].aucParameters, sInfoBaseEq.sDevioBase[usCmpEquipment].aucUserName, USER_NAME_LEN + 1);
				DevIOIEODBCExtraireParametre(PWD " ", psReqEquipment->sEquipment[usCmp].aucParameters, sInfoBaseEq.sDevioBase[usCmpEquipment].aucPassword, PASSWORD_LEN + 1);

				DevIOScreenMsg(DEVIO_SCR_BLUE,"\n %s : %s %s : %s",
						USER,
						sInfoBaseEq.sDevioBase[usCmpEquipment].aucUserName,
						PWD,
						sInfoBaseEq.sDevioBase[usCmpEquipment].aucPassword);
				
				// Allocate the ODBC environment handle
				retcode = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE,
										&sInfoBaseEq.sDevioBase[usCmpEquipment].henv);

				if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
				{
					// erreur allocation handle environment
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_3;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLAllocHandle environment");
				}
			}

			if ( bOk )
			{
				retcode = SQLSetEnvAttr(sInfoBaseEq.sDevioBase[usCmpEquipment].henv,
										 SQL_ATTR_ODBC_VERSION, (VOID*)SQL_OV_ODBC3, 0);

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLSetEnvAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur attribution environment
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_4, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_4;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLSetEnvAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);

					// Free the stuff we have already allocated.
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				// Allocate the Connection handle;
				retcode = SQLAllocHandle (SQL_HANDLE_DBC,
										  sInfoBaseEq.sDevioBase[usCmpEquipment].henv,
										  &sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLAllocHandle connection");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur allocation handle connection
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_3;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLAllocHandle connection");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);

					// Free the stuff we have already allocated.
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				// TimeOut de connexion
				retcode = SQLSetConnectAttr(sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc,
											SQL_ATTR_LOGIN_TIMEOUT,
											(SQLPOINTER)sInfoBaseEq.sDevioBase[usCmpEquipment].ulTimeOut,
											0);

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLSetConnectAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur de connexion à la base de données
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_2, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_2;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLSetConnectAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);

					// Free the stuff we have already allocated.
					SQLFreeHandle(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				// Try and connect using the data source (dbName)
				retcode = SQLConnect (	sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc,
										(SQLCHAR*) sInfoBaseEq.sDevioBase[usCmpEquipment].aucAddressBase,
										SQL_NTS,
										(SQLCHAR*) sInfoBaseEq.sDevioBase[usCmpEquipment].aucUserName,
										SQL_NTS,
										(SQLCHAR*) sInfoBaseEq.sDevioBase[usCmpEquipment].aucPassword,
										SQL_NTS );

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLConnect");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur de connexion à la base de données
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_2, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_2;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLConnect");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);

					// Free the stuff we have already allocated.
					SQLFreeHandle(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				// Allocate an hstmt handle
				retcode = SQLAllocHandle (SQL_HANDLE_STMT,
										  sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc,
										  &sInfoBaseEq.sDevioBase[usCmpEquipment].hstmt);

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLAllocHandle statement");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur allocation statement handle
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_3;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLAllocHandle statement");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					
					// Free the stuff we have already allocated.
					SQLDisconnect(sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				// Allocate an hstmt handle
				retcode = SQLSetStmtAttr(	sInfoBaseEq.sDevioBase[usCmpEquipment].hstmt,
											SQL_ATTR_QUERY_TIMEOUT,
											(SQLPOINTER)sInfoBaseEq.sDevioBase[usCmpEquipment].ulTimeOut,
											0 );

				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLSetStmtAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInfoBaseEq.sDevioBase[usCmpEquipment].hstmt);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					// erreur allocation statement handle
					DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
						DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
					
					bOk = FALSE;
					psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_3;
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLSetStmtAttr");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInfoBaseEq.sDevioBase[usCmpEquipment].hstmt);
					
					// Free the stuff we have already allocated.
					SQLFreeHandle(SQL_HANDLE_STMT, sInfoBaseEq.sDevioBase[usCmpEquipment].hstmt);
					SQLDisconnect(sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_DBC, sInfoBaseEq.sDevioBase[usCmpEquipment].hdbc);
					SQLFreeHandle(SQL_HANDLE_ENV, sInfoBaseEq.sDevioBase[usCmpEquipment].henv);
				}
			}

			if ( bOk )
			{
				psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_0;
				psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

				sInfoBaseEq.sDevioBase[usCmpEquipment].connected = TRUE;
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\n\n Connexion de l'equipement %s operationnel",
							psReqEquipment->sEquipment[usCmp].aucAddress);
			}
		}
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCDisConnexionEquipment				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	deconnection des équipements, chaque équipement représente une base		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCDisconnectOneEquipment(P_DEVIO_BASE	pEquipment, _PDEVIO_STATUS pStatus)
{
SQLRETURN	retcode;

	DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Tentative de déconnexion a l'equipement %s", pEquipment->aucAddressBase);
	
	// Libérer la requête SQL
	retcode = SQLFreeStmt(pEquipment->hstmt, SQL_CLOSE);
	if ( retcode == SQL_SUCCESS_WITH_INFO )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeStmt");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, pEquipment->hstmt);
	}
	else if ( retcode != SQL_SUCCESS )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeStmt");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, pEquipment->hstmt);
	}
	
	// Deallocate the hstmt handle
	retcode = SQLFreeHandle(SQL_HANDLE_STMT, pEquipment->hstmt); 
	if ( retcode == SQL_SUCCESS_WITH_INFO )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeHandle statement");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, pEquipment->hstmt);
	}
	else if ( retcode != SQL_SUCCESS )
	{
		DevIOIEODBCNotifyEquipmentStatus(pEquipment->hHandle,
			DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeHandle statement");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, pEquipment->hstmt);
	}
	
	// Disconnect from the data source
	retcode = SQLDisconnect(pEquipment->hdbc);
	if ( retcode == SQL_SUCCESS_WITH_INFO )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLDisconnect");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, pEquipment->hdbc);
	}
	else if ( retcode != SQL_SUCCESS )
	{
		DevIOIEODBCNotifyEquipmentStatus(pEquipment->hHandle,
			DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_2, TRUE);
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLDisconnect");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, pEquipment->hdbc);
	}
	
	// Deallocate the Connection handle
	retcode = SQLFreeHandle(SQL_HANDLE_DBC, pEquipment->hdbc); 
	if ( retcode == SQL_SUCCESS_WITH_INFO )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeHandle connection");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, pEquipment->hdbc);
	}
	else if ( retcode != SQL_SUCCESS )
	{
		DevIOIEODBCNotifyEquipmentStatus(pEquipment->hHandle,
			DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeHandle connection");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_DBC, pEquipment->hdbc);
	}
	
	// Deallocate the ODBC environment handle
	retcode = SQLFreeHandle(SQL_HANDLE_ENV, pEquipment->henv); 
	if ( retcode == SQL_SUCCESS_WITH_INFO )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeHandle environment");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, pEquipment->henv);
	}
	else if ( retcode != SQL_SUCCESS )
	{
		DevIOIEODBCNotifyEquipmentStatus(pEquipment->hHandle,
			DEVIO_SYSTEM_ERROR, ERR_DevIOIEODBC_3, TRUE);
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeHandle environment");
		DevIOIEODBCErrorScreenMsg(SQL_HANDLE_ENV, pEquipment->henv);
	}
	
	pStatus->usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	pEquipment->connected = FALSE;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN, "\n\n La deconnexion de l'equipement %s est effective",
		pEquipment->aucAddressBase);
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCDisConnexionEquipment				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	deconnection des équipements, chaque équipement représente une base		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCDisConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT		usCmp;
USHORT		usCmpEquipment;
BOOL		bOk;

	// controle la presence d'équipements
	if(psReqEquipment->usNumberOfEquipment==0)
	{
		//pas equipement connecter
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Aucun equipement present");
	}
	else
	{
		for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
		{
			DevIOScreenMsg(DEVIO_SCR_BLUE, "\n Tentative de déconnexion a l'equipement %s", psReqEquipment->sEquipment[usCmp].aucAddress);
			
			// Chercher l'equipement dans sInfoBaseEq
			bOk = TRUE;
			for (usCmpEquipment = 0 ; usCmpEquipment < MAX_NB_ODBC_EQUIPMENT ; usCmpEquipment++)
			{
				if (sInfoBaseEq.sDevioBase[usCmpEquipment].connected &&
					sInfoBaseEq.sDevioBase[usCmpEquipment].hHandle == psReqEquipment->sEquipment[usCmp].hHandle)
				{
					break;
				}
			}
			
			if ( usCmpEquipment == MAX_NB_ODBC_EQUIPMENT )
			{
				// Equipement non connecté
				DevIOIEODBCNotifyEquipmentStatus(psReqEquipment->sEquipment[usCmp].hHandle,
					DEVIO_NOT_FOUND, ERR_DevIOIEODBC_0, TRUE);
				
				bOk = FALSE;
				psReqEquipment->sEquipment[usCmp].sStatus.iFreeCodification = ERR_DevIOIEODBC_0;
				psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				DevIOScreenMsg(DEVIO_SCR_RED," \n L'equipement %s n'est pas connecte\n",
												psReqEquipment->sEquipment[usCmp].aucAddress);
			}
			
			if ( bOk )
			{
				// on a trouvé l'équipement à déconnecter
				DevIOIEODBCDisconnectOneEquipment(&sInfoBaseEq.sDevioBase[usCmpEquipment],
					&psReqEquipment->sEquipment[usCmp].sStatus);
			}
		}//FIN du For de Nbr équipement
	}//Fin du conrôle de Nbr équipement 
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCEquipment							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	initialisation des équipements, chaque équipement représente une base	*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX :
		// connexion équipement : création des liens entre Devio et la base de donné via ODBC
		DevIOIEODBCConnexionEquipment(psReqEquipment);
		break;
	case DEVIO_DISCNX :
		// deconnexion équipement 
		DevIOIEODBCDisConnexionEquipment(psReqEquipment);
		break;
	default:
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCStop								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	fermeture de tous les équipement connectés								*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCStop(PDEVIO_SRV_INIT_INTERFACE_EQ pStop)
{
USHORT					usCmpEquipment;
_DEVIO_OBJECT_HANDLE	hHandle;
_DEVIO_STATUS			sStatus;

	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Demande d'arret de l'interface equipement -N <%u>  ",pStop->usInterfaceNumber);					

	// Déconnecter tous les equipements
	for(usCmpEquipment = 0; usCmpEquipment < MAX_NB_ODBC_EQUIPMENT; usCmpEquipment++)
	{
		if ( sInfoBaseEq.sDevioBase[usCmpEquipment].connected )
		{
			hHandle = sInfoBaseEq.sDevioBase[usCmpEquipment].hHandle;
			
			DevIOIEODBCDisconnectOneEquipment(&sInfoBaseEq.sDevioBase[usCmpEquipment], &sStatus);
			
			DevIOIEODBCNotifyEquipmentStatus(hHandle, DEVIO_EQUIPMENT_DISCONNECTION, ERR_DevIOIEODBC_0, TRUE);
		}
	}

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n Arret de l'Interface equipement");					
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCSetBlocObjectsState				*
*																			*
*****************************************************************************/

VOID DevIOIEODBCSetBlocObjectsState(DEVIO_SRV_OBJECT sObject[], USHORT usNumberOfData, _DEVIO_TIME sTime, _DEVIO_STATE usState)
{
USHORT usObjectIndex;

	for ( usObjectIndex = 0; usObjectIndex < usNumberOfData; usObjectIndex++ )
	{
		sObject[usObjectIndex].sTime = sTime;
		sObject[usObjectIndex].usState = usState;
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCConvertValueSqlToDevIO				*
*																			*
*****************************************************************************/

VOID DevIOIEODBCConvertValueSqlToDevIO(DEVIO_SRV_OBJECT *pObject, SQLCHAR *pcSqlData, SQLINTEGER lSqlDataLen)
{
USHORT usIndex;

	pObject->usState = DEVIO_OK;
	
	switch (pObject->usType)
	{
		case	DEVIO_DATA_BOOL :
			pObject->sValue.b=(BOOL)atoi(pcSqlData);
		break;

		case 	DEVIO_DATA_BYTE :
			pObject->sValue.by=(BYTE)atoi(pcSqlData);
		break;

		case 	DEVIO_DATA_UCHAR :
			pObject->sValue.uc=(UCHAR)atoi(pcSqlData);
		break;

		case 	DEVIO_DATA_CHAR :
			pObject->sValue.c=(CHAR)atoi(pcSqlData);
		break;

		case	DEVIO_DATA_USHORT :
			pObject->sValue.us=(USHORT)atoi(pcSqlData);
		break;

		case	DEVIO_DATA_SHORT :       
			pObject->sValue.s=(SHORT)atoi(pcSqlData);
		break;

		case	DEVIO_DATA_UINT :
			pObject->sValue.ui=(UINT)strtoul(pcSqlData, 0, 10);
		break;

		case	DEVIO_DATA_INT :
			pObject->sValue.i=atoi(pcSqlData);
		break;

		case	DEVIO_DATA_ULONG :
			pObject->sValue.ul=strtoul(pcSqlData, 0, 10);
		break;

		case	DEVIO_DATA_LONG :
			pObject->sValue.l=atol(pcSqlData);
		break;

		case	DEVIO_DATA_FLOAT :
			pObject->sValue.f=(FLOAT)atof(pcSqlData);
		break;

		case	DEVIO_DATA_DOUBLE :
			pObject->sValue.d=atof(pcSqlData);
		break;

		case DEVIO_DATA_ARRAY:
			if (pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_BYTE &&
				pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_UCHAR &&
				pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_CHAR)
			{
				pObject->usState = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Type incompatible");
			}
			else
			{
				if (lSqlDataLen > pObject->sValue.sBuffer.usLengthMax)
				{
					lSqlDataLen = pObject->sValue.sBuffer.usLengthMax;
				}
				
				pObject->sValue.sBuffer.usLength = (USHORT)lSqlDataLen;
				memcpy(pObject->sValue.sBuffer.pvData, pcSqlData, lSqlDataLen);
			}
		break;

		case DEVIO_DATA_STRING:
			if (lSqlDataLen > pObject->sValue.sBuffer.usLengthMax / 2)
			{
				lSqlDataLen = pObject->sValue.sBuffer.usLengthMax / 2;
			}
			
			pObject->sValue.sBuffer.usLength = (USHORT)lSqlDataLen * 2;
			for ( usIndex = 0; usIndex < lSqlDataLen; usIndex++ )
			{
				((USHORT*)pObject->sValue.sBuffer.pvData)[usIndex] = (USHORT)pcSqlData[usIndex];
			}
		break;

		default :
			pObject->usState = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Type incompatible");
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCConvertValueDevIOToSql				*
*																			*
*****************************************************************************/

BOOL DevIOIEODBCConvertValueDevIOToSql(DEVIO_SRV_OBJECT *pObject, SQLCHAR *pcSqlData, SQLINTEGER lSqlDataLen)
{
SQLCHAR *pcSqlDataLast;
UCHAR	*pcData;
UCHAR	*pcDataLast;
USHORT	*pusData;
USHORT	*pusDataLast;

	pObject->usState = DEVIO_OK;
	
	switch (pObject->usType)
	{
		case	DEVIO_DATA_BOOL :
			sprintf(pcSqlData, "%d", (INT)(pObject->sValue.b ? 1 : 0));
		break;

		case 	DEVIO_DATA_BYTE :
			sprintf(pcSqlData, "%u", (UINT)pObject->sValue.by);
		break;

		case 	DEVIO_DATA_UCHAR :
			sprintf(pcSqlData, "%u", (UINT)pObject->sValue.uc);
		break;

		case 	DEVIO_DATA_CHAR :
			sprintf(pcSqlData, "%d", (INT)pObject->sValue.c);
		break;

		case	DEVIO_DATA_USHORT :
			sprintf(pcSqlData, "%hu", pObject->sValue.us);
		break;

		case	DEVIO_DATA_SHORT :       
			sprintf(pcSqlData, "%hd", pObject->sValue.s);
		break;

		case	DEVIO_DATA_UINT :
			sprintf(pcSqlData, "%u", pObject->sValue.ui);
		break;

		case	DEVIO_DATA_INT :
			sprintf(pcSqlData, "%d", pObject->sValue.i);
		break;

		case	DEVIO_DATA_ULONG :
			sprintf(pcSqlData, "%lu", pObject->sValue.ul);
		break;

		case	DEVIO_DATA_LONG :
			sprintf(pcSqlData, "%ld", pObject->sValue.l);
		break;

		case	DEVIO_DATA_FLOAT :
			sprintf(pcSqlData, "%g", (DOUBLE)pObject->sValue.f);
		break;

		case	DEVIO_DATA_DOUBLE :
			sprintf(pcSqlData, "%g", pObject->sValue.d);
		break;

		case DEVIO_DATA_ARRAY:
			if (pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_BYTE &&
				pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_UCHAR &&
				pObject->sValue.sBuffer.usObjectType != DEVIO_DATA_CHAR)
			{
				pObject->usState = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Type incompatible");
			}
			else
			{
				pcSqlDataLast = pcSqlData + lSqlDataLen - 1;
				pcData = pObject->sValue.sBuffer.pvData;
				pcDataLast = pcData + pObject->sValue.sBuffer.usLength;

				while ( pcSqlData != pcSqlDataLast && pcData != pcDataLast )
				{
					if ( *pcData == '\'' )
					{
						// Doubler les guillemets simples
						*pcSqlData = '\'';
						pcSqlData++;
					}
					*pcSqlData = *pcData;
					pcSqlData++;
					pcData++;
				}
				*pcSqlData = '\0';
			}
		break;

		case DEVIO_DATA_STRING:
			pcSqlDataLast = pcSqlData + lSqlDataLen - 1;
			pusData = pObject->sValue.sBuffer.pvData;
			pusDataLast = pusData + pObject->sValue.sBuffer.usLength / 2;

			while ( pcSqlData != pcSqlDataLast && pusData != pusDataLast )
			{
				if ( *pusData == L'\'' )
				{
					// Doubler les guillemets simples
					*pcSqlData = '\'';
					pcSqlData++;
				}
				*pcSqlData = (SQLCHAR) *pusData;
				pcSqlData++;
				pusData++;
			}
			*pcSqlData = '\0';
		break;

		default :
			pObject->usState = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Type incompatible");
	}

	return pObject->usState == DEVIO_OK;
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCIgnoreTimeData						*
*																			*
*****************************************************************************/

VOID DevIOIEODBCIgnoreTimeData(SQLCHAR **ppcSqlData)
{
	while ( isalnum(**ppcSqlData) )
	{
		(*ppcSqlData)++;
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCGetTimeData						*
*																			*
*****************************************************************************/

VOID DevIOIEODBCGetTimeData(INT *pIntegerData, INT minValue, INT maxValue, _DEVIO_STATE *pState, SQLCHAR **ppcSqlData, INT traceLine)
{
PSTR pcIntegerDataEnd;

	*pIntegerData = (int)strtoul(*ppcSqlData, &pcIntegerDataEnd, 10);
	if (*ppcSqlData == pcIntegerDataEnd ||
		*pIntegerData < minValue ||
		*pIntegerData > maxValue)
	{
		*pState = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Les donnees ne correspondent pas au format d'horodatage (%d)", traceLine);
	}
	else
	{
		*ppcSqlData = pcIntegerDataEnd;
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCConvertTimeSqlToDevIO				*
*																			*
*****************************************************************************/

VOID DevIOIEODBCConvertTimeSqlToDevIO(_PDEVIO_STATE pState, _PDEVIO_TIME pTime, PCSTR pcColumnTimeFormat, SQLCHAR *pcSqlData, SQLINTEGER lSqlDataLen)
{
PCSTR		pcColumnTimeFormatEnd;
SQLCHAR		*pcSqlDataEnd;
struct tm	sTm;
time_t		lTimeT = 0;

	pcColumnTimeFormatEnd = pcColumnTimeFormat + strlen(pcColumnTimeFormat);
	pcSqlDataEnd = pcSqlData + lSqlDataLen;

	lTimeT = pTime->ulTimeT;
	sTm = *localtime(&lTimeT);
	sTm.tm_year += 1900;
	sTm.tm_mon += 1;

	*pState = DEVIO_OK;
	
	do
	{
		if ( isspace(*pcColumnTimeFormat) )
		{
			// Un espace dans le format correspond à 0 ou n espaces dans la chaine
			if ( isspace(*pcSqlData) )
			{
				pcSqlData++;
			}
			else
			{
				pcColumnTimeFormat++;
			}
		}
		else if ( *pcColumnTimeFormat == '%' )
		{
			// Le caractère % dans le format introduit une donnée dans la chaine
			pcColumnTimeFormat++;
			
			if ( pcColumnTimeFormat == pcColumnTimeFormatEnd )
			{
				*pState = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Format d'horodatage invalide");
			}
			else
			{
				switch ( *pcColumnTimeFormat )
				{
					case 'a':
					case 'A':
					case 'b':
					case 'B':
					case 'j':
					case 'U':
					case 'w':
					case 'W':
					case 'z':
					case 'Z':
						DevIOIEODBCIgnoreTimeData(&pcSqlData);
					break;
					
					case 'd':
						DevIOIEODBCGetTimeData(&sTm.tm_mday, 01, 31, &*pState, &pcSqlData, __LINE__);
					break;
					
					case 'H':
						DevIOIEODBCGetTimeData(&sTm.tm_hour, 00, 23, &*pState, &pcSqlData, __LINE__);
					break;
					
					case 'm':
						DevIOIEODBCGetTimeData(&sTm.tm_mon, 01, 12, &*pState, &pcSqlData, __LINE__);
					break;
					
					case 'M':
						DevIOIEODBCGetTimeData(&sTm.tm_min, 00, 59, &*pState, &pcSqlData, __LINE__);
					break;
					
					case 'S':
						DevIOIEODBCGetTimeData(&sTm.tm_sec, 00, 59, &*pState, &pcSqlData, __LINE__);
					break;
					
					case 'y':
						DevIOIEODBCGetTimeData(&sTm.tm_year, 00, 38, &*pState, &pcSqlData, __LINE__);
						sTm.tm_year += 2000;
					break;
					
					case 'Y':
						DevIOIEODBCGetTimeData(&sTm.tm_year, 1970, 2038, &*pState, &pcSqlData, __LINE__);
					break;
					
					default:
					{
						// % est un caractère d'echapement:
						// Le caractère dans le format doit être présent dans la chaine
						if ( *pcColumnTimeFormat != *pcSqlData )
						{
							*pState = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED, "\n Les donnees ne correspondent pas au format d'horodatage (%d)", __LINE__);
						}
						else
						{
							pcSqlData++;
						}
					}
				}

				pcColumnTimeFormat++;
			}
		}
		else
		{
			// Le caractère dans le format doit être présent dans la chaine
			if ( *pcColumnTimeFormat != *pcSqlData )
			{
				*pState = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Les donnees ne correspondent pas au format d'horodatage (%d)", __LINE__);
			}
			else
			{
				pcColumnTimeFormat++;
				pcSqlData++;
			}
		}
	}
	while ( pcSqlData < pcSqlDataEnd &&
			pcColumnTimeFormat < pcColumnTimeFormatEnd &&
			*pState == DEVIO_OK );
	
	if ( *pState == DEVIO_OK )
	{
		if ( sTm.tm_year != 0 ) sTm.tm_year -= 1900;
		if ( sTm.tm_mon != 0 ) sTm.tm_mon -= 1;
		sTm.tm_isdst = -1;
		lTimeT = mktime(&sTm);

		if ( lTimeT == (time_t)-1 )
		{
			*pState = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Les donnees ne correspondent pas au format d'horodatage (%d)", __LINE__);
		}
		else
		{
			pTime->ulTimeT = (ULONG)lTimeT;
			pTime->usMs = 0;
		}
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCConvertTimeDevIOToSql				*
*																			*
*****************************************************************************/

BOOL DevIOIEODBCConvertTimeDevIOToSql(_PDEVIO_STATE pState, _PDEVIO_TIME pTime, PCSTR pcColumnTimeFormat, SQLCHAR *pcSqlData, SQLINTEGER lSqlDataLen)
{
time_t	lTimeT;
UINT	uTimeSize;
SQLCHAR	pcTimeFirst[SQL_DATA_LEN];
SQLCHAR	*pcTime;
SQLCHAR	*pcTimeLast;
SQLCHAR	*pcSqlDataLast;

	*pState = DEVIO_OK;
	
	lTimeT = pTime->ulTimeT;
	uTimeSize = strftime( pcTimeFirst, sizeof(pcTimeFirst), pcColumnTimeFormat, localtime(&lTimeT) );
	if ( uTimeSize == 0 )
	{
		*pState = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Le format d'horodatage est trop long");
	}
	
	pcSqlDataLast = pcSqlData + lSqlDataLen - 1;
	pcTime = pcTimeFirst;
	pcTimeLast = pcTimeFirst + uTimeSize;
	
	while ( pcSqlData != pcSqlDataLast && pcTime != pcTimeLast )
	{
		if ( *pcTime == '\'' )
		{
			// Doubler les guillemets simples
			*pcSqlData = '\'';
			pcSqlData++;
		}
		*pcSqlData = *pcTime;
		pcSqlData++;
		pcTime++;
	}
	*pcSqlData = '\0';

	if ( pcTime != pcTimeLast )
	{
		*pState = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Le format d'horodatage est trop long");
	}
	
	return *pState == DEVIO_OK;
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCReadWriteInit						*
*																			*
*****************************************************************************/

VOID DevIOIEODBCReadWriteInit(PDEVIO_SRV_READWRITE pReadWriteData, PDEVIOODBC_READ_WRITE_INIT pInit)
{
USHORT usCmpEquipment;

	pInit->bOk = TRUE;

	if ( DevIOGetTime(&pInit->sTime) != DEVIO_OK )
	{
		pInit->bOk = FALSE;
		pReadWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur dans DevIOGetTime");
	}
	
	if ( pInit->bOk )
	{
		if ( pReadWriteData->usNumberOfData == 0 )
		{
			pInit->bOk = FALSE;
			pReadWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Aucune variable a traiter");
		}
	}
	
	if ( pInit->bOk )
	{
		// Chercher l'equipement dans sInfoBaseEq
		for (usCmpEquipment = 0 ; usCmpEquipment < MAX_NB_ODBC_EQUIPMENT ; usCmpEquipment++)
		{
			if (sInfoBaseEq.sDevioBase[usCmpEquipment].connected &&
				sInfoBaseEq.sDevioBase[usCmpEquipment].hHandle == pReadWriteData->hEquipmentHandle)
			{
				break;
			}
		}
		
		if ( usCmpEquipment == MAX_NB_ODBC_EQUIPMENT )
		{
			// Equipement non connecté
			pInit->bOk = FALSE;
			pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n L'equipement %s n'est pas connecte\n",
											pReadWriteData->aucEquipmentAddress);
		}
		else
		{
			pInit->pEquipment = &sInfoBaseEq.sDevioBase[usCmpEquipment];
		}
	}
	
	if ( pInit->bOk )
	{
		pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
		
		//Recupération des paramètres pour la requête ODBC
		DevIOIEODBCExtraireParametre(TABLE_NAME " ", pReadWriteData->aucBlocAddress, pInit->pcTableName, sizeof(pInit->pcTableName));
		DevIOIEODBCExtraireParametre(COL_ADDR " ", pReadWriteData->aucBlocAddress, pInit->pcColumnAddress, sizeof(pInit->pcColumnAddress));
		DevIOIEODBCExtraireParametre(COL_VAL " ", pReadWriteData->aucBlocAddress, pInit->pcColumnValue, sizeof(pInit->pcColumnValue));
		DevIOIEODBCExtraireParametre(ROW_SEL " ", pReadWriteData->aucBlocAddress, pInit->pcRowSelection, sizeof(pInit->pcRowSelection));
		DevIOIEODBCExtraireParametre(ROW_LAST " ", pReadWriteData->aucBlocAddress, pInit->pcRowLastOrder, sizeof(pInit->pcRowLastOrder));
		DevIOIEODBCExtraireParametre(ROW_LAST_COL " ", pReadWriteData->aucBlocAddress, pInit->pcRowLastColumns, sizeof(pInit->pcRowLastColumns));
		DevIOIEODBCExtraireParametre(ROW_LAST_VAL " ", pReadWriteData->aucBlocAddress, pInit->pcRowLastValues, sizeof(pInit->pcRowLastValues));
		DevIOIEODBCExtraireParametre(COL_TIME " ", pReadWriteData->aucBlocAddress, pInit->pcColumnTime, sizeof(pInit->pcColumnTime));
		DevIOIEODBCExtraireParametre(COL_TIME_FORMAT " ", pReadWriteData->aucBlocParameters, pInit->pcColumnTimeFormat, sizeof(pInit->pcColumnTimeFormat));
		
		if ( pInit->pcTableName[0] == '\0' )
		{
			pInit->bOk = FALSE;
			DevIOIEODBCSetBlocObjectsState(pReadWriteData->sObject, pReadWriteData->usNumberOfData, pInit->sTime, DEVIO_BAD_PARAMETERS);
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Le parametre suivant doit etre defini:  %s", TABLE_NAME);
		}
		
		if ( pInit->pcColumnAddress[0] != 0 && pInit->pcRowSelection[0] == 0 && pInit->pcRowLastOrder[0] == 0 )
		{
			pInit->eMode = DEVIOIEODBC_MODE_ROW;
			
			if ( pInit->pcColumnValue[0] == '\0' )
			{
				pInit->bOk = FALSE;
				DevIOIEODBCSetBlocObjectsState(pReadWriteData->sObject, pReadWriteData->usNumberOfData, pInit->sTime, DEVIO_BAD_PARAMETERS);
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Le parametre suivant doit etre defini:  %s", COL_VAL);
			}
		}
		else if ( pInit->pcColumnAddress[0] == 0 && pInit->pcRowSelection[0] != 0 && pInit->pcRowLastOrder[0] == 0 )
		{
			pInit->eMode = DEVIOIEODBC_MODE_COLUMN;
		}
		else if ( pInit->pcColumnAddress[0] == 0 && pInit->pcRowSelection[0] == 0 && pInit->pcRowLastOrder[0] != 0 )
		{
			pInit->eMode = DEVIOIEODBC_MODE_LAST;
			
			if ( pInit->pcRowLastColumns[0] != '\0' )
			{
				strcat(pInit->pcRowLastColumns, ", ");
			}
			
			if ( pInit->pcRowLastValues[0] != '\0' )
			{
				strcat(pInit->pcRowLastValues, ", ");
			}
		}
		else
		{
			pInit->bOk = FALSE;
			DevIOIEODBCSetBlocObjectsState(pReadWriteData->sObject, pReadWriteData->usNumberOfData, pInit->sTime, DEVIO_BAD_PARAMETERS);
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Un seul des parametres suivants doit etre defini:  %s, %s ou %s", COL_ADDR, ROW_SEL, ROW_LAST);
		}

		pInit->bUseColumnTimeForWrite	= pInit->pcColumnTime[0] != '\0' && !strstr(pReadWriteData->aucBlocParameters, COL_TIME_READONLY);
		pInit->bUseColumnTimeForRead	= pInit->pcColumnTime[0] != '\0' && !strstr(pReadWriteData->aucBlocParameters, COL_TIME_WRITEONLY);

		if ( (pInit->bUseColumnTimeForWrite || pInit->bUseColumnTimeForRead) && pInit->pcColumnTimeFormat[0] == '\0' )
		{
			strcpy(pInit->pcColumnTimeFormat, DEFAULT_TIME_FORMAT);
		}
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCWritteData							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	écriture de données dans les tables (info dans le bloc) de la base 		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCWritteData(PDEVIO_SRV_WRITE pWriteData)
{
DEVIOODBC_READ_WRITE_INIT	sInit;
USHORT						usObjectIndex;
BOOL						bObjectOk;
_DEVIO_STATE				usTimeState;
SQLRETURN					retcode;
SQLCHAR						pcSqlRequest[SQL_REQUEST_LEN];
SQLCHAR						pcSqlSubRequest[SQL_REQUEST_LEN];
SQLCHAR						pcSqlSubRequest2[SQL_REQUEST_LEN];
SQLCHAR						pcSqlTime[SQL_DATA_LEN];
SQLCHAR						pcSqlData[SQL_DATA_LEN];
SQLINTEGER					lSqlRowCount;

	DevIOIEODBCReadWriteInit(pWriteData, &sInit);
	
	if ( sInit.bOk )
	{
		if ( pWriteData->sHeader.usAcces == DEVIO_PERIODIC )
		{
			for ( usObjectIndex = 0; usObjectIndex < pWriteData->usNumberOfData; usObjectIndex++ )
			{
				pWriteData->sObject[usObjectIndex].usState = DEVIO_NO_BD_REFRESH;
			}

			return;
		}
	}
	
	if ( sInit.eMode == DEVIOIEODBC_MODE_ROW )
	{
		if ( sInit.bOk )
		{
			for ( usObjectIndex = 0; usObjectIndex < pWriteData->usNumberOfData; usObjectIndex++ )
			{
				bObjectOk = TRUE;
				
				pWriteData->sObject[usObjectIndex].sTime = sInit.sTime;
				
				if (pWriteData->sObject[usObjectIndex].usTypeIO != DEVIO_OUTPUT &&
					pWriteData->sObject[usObjectIndex].usTypeIO != DEVIO_INPUT_OUTPUT)
				{
					bObjectOk = FALSE;
					pWriteData->sObject[usObjectIndex].usState = DEVIO_ILLEGAL;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Ce type ne peut pas etre ecrit");
				}
				
				if ( bObjectOk )
				{
					if ( !sInit.pEquipment->connected )
					{
						bObjectOk = FALSE;
						pWriteData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
					}
				}
				
				// Construire la requête SQL
				if ( bObjectOk )
				{
					if ( sInit.bUseColumnTimeForWrite )
					{
						bObjectOk = DevIOIEODBCConvertTimeDevIOToSql(&usTimeState,
							&sInit.sTime, sInit.pcColumnTimeFormat, pcSqlTime, sizeof(pcSqlTime));
					}
				}
				
				if ( bObjectOk )
				{
					bObjectOk = DevIOIEODBCConvertValueDevIOToSql(&pWriteData->sObject[usObjectIndex],
						pcSqlData, sizeof(pcSqlData));
				}
				
				if ( bObjectOk )
				{
					if ( sInit.bUseColumnTimeForWrite )
					{
						sprintf(pcSqlRequest,
							"UPDATE %s SET %s='%s', %s='%s' WHERE %s='%s'",
							sInit.pcTableName, sInit.pcColumnTime, pcSqlTime,
							sInit.pcColumnValue, pcSqlData, sInit.pcColumnAddress,
							pWriteData->sObject[usObjectIndex].aucAddress);
					}
					else
					{
						sprintf(pcSqlRequest,
							"UPDATE %s SET %s='%s' WHERE %s='%s'",
							sInit.pcTableName, sInit.pcColumnValue, pcSqlData,
							sInit.pcColumnAddress,
							pWriteData->sObject[usObjectIndex].aucAddress);
					}
					
					DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n Requete: %s", pcSqlRequest);
					
					// Executer la requête SQL
					retcode = SQLExecDirect(sInit.pEquipment->hstmt, pcSqlRequest, SQL_NTS);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLExecDirect");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						bObjectOk = FALSE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLExecDirect");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						if ( retcode == SQL_NO_DATA )
						{
							pWriteData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						}
						else
						{
							pWriteData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
							DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pWriteData->sHeader.sStatus);
						}
					}
				}
				
				if ( bObjectOk )
				{
					// Lire le résultat de la modif.
					retcode = SQLRowCount(sInit.pEquipment->hstmt, &lSqlRowCount);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLRowCount");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						bObjectOk = FALSE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLRowCount");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						if ( retcode == SQL_NO_DATA )
						{
							pWriteData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						}
						else
						{
							pWriteData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
							DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pWriteData->sHeader.sStatus);
						}
					}
				}
				
				if ( bObjectOk )
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\n %ld ligne(s) modifiee(s)", lSqlRowCount);
				}
				
				if ( sInit.pEquipment->connected )
				{
					// Libérer la requête SQL
					retcode = SQLFreeStmt(sInit.pEquipment->hstmt, SQL_CLOSE);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeStmt");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeStmt");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
				}
			}
		}
	}
	else
	{
		if ( sInit.bOk )
		{
			if (pWriteData->usBlocTypeIO != DEVIO_OUTPUT &&
				pWriteData->usBlocTypeIO != DEVIO_INPUT_OUTPUT)
			{
				sInit.bOk = FALSE;
				DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_ILLEGAL);
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Ce type ne peut pas etre ecrit");
			}
		}
		
		// Construire la requête SQL
		if ( sInit.bOk )
		{
			if ( sInit.bUseColumnTimeForWrite )
			{
				sInit.bOk = DevIOIEODBCConvertTimeDevIOToSql(&usTimeState,
					&sInit.sTime, sInit.pcColumnTimeFormat, pcSqlTime, sizeof(pcSqlTime));
			}
		}
		
		if ( sInit.bOk )
		{
			pcSqlSubRequest[0] = '\0';
			pcSqlSubRequest2[0] = '\0';
			
			for ( usObjectIndex = 0; usObjectIndex < pWriteData->usNumberOfData; usObjectIndex++ )
			{
				bObjectOk = DevIOIEODBCConvertValueDevIOToSql(&pWriteData->sObject[usObjectIndex],
					pcSqlData, sizeof(pcSqlData));
				
				if ( !bObjectOk )
				{
					sInit.bOk = FALSE;
				}
				else if ( sInit.bOk )
				{
					if ( sInit.eMode == DEVIOIEODBC_MODE_COLUMN )
					{
						if ( usObjectIndex != 0 )
						{
							strcat(pcSqlSubRequest, ", ");
						}
						
						strcat(pcSqlSubRequest, pWriteData->sObject[usObjectIndex].aucAddress);
						strcat(pcSqlSubRequest, "='");
						strcat(pcSqlSubRequest, pcSqlData);
						strcat(pcSqlSubRequest, "'");
					}
					else // sInit.eMode == DEVIOIEODBC_MODE_LAST
					{
						if ( usObjectIndex != 0 )
						{
							strcat(pcSqlSubRequest, ", ");
							strcat(pcSqlSubRequest2, ", ");
						}
						
						strcat(pcSqlSubRequest, pWriteData->sObject[usObjectIndex].aucAddress);
						strcat(pcSqlSubRequest2, "'");
						strcat(pcSqlSubRequest2, pcSqlData);
						strcat(pcSqlSubRequest2, "'");
					}
				}
			}
		}
		
		if ( !sInit.bOk )
		{
			for ( usObjectIndex = 0; usObjectIndex < pWriteData->usNumberOfData; usObjectIndex++ )
			{
				pWriteData->sObject[usObjectIndex].sTime = sInit.sTime;
				if ( pWriteData->sObject[usObjectIndex].usState == DEVIO_OK )
				{
					pWriteData->sObject[usObjectIndex].usState = DEVIO_NO_OK;
				}
			}
		}
		
		if ( sInit.bOk )
		{
			if ( sInit.eMode == DEVIOIEODBC_MODE_COLUMN )
			{
				if ( sInit.bUseColumnTimeForWrite )
				{
					sprintf(pcSqlRequest,
						"UPDATE %s SET %s='%s', %s WHERE %s",
						sInit.pcTableName, sInit.pcColumnTime, pcSqlTime,
						pcSqlSubRequest, sInit.pcRowSelection);
				}
				else
				{
					sprintf(pcSqlRequest,
						"UPDATE %s SET %s WHERE %s",
						sInit.pcTableName, pcSqlSubRequest, sInit.pcRowSelection);
				}
			}
			else // sInit.eMode == DEVIOIEODBC_MODE_LAST
			{
				if ( sInit.bUseColumnTimeForWrite )
				{
					sprintf(pcSqlRequest,
						"INSERT INTO %s (%s%s, %s) VALUES (%s'%s', %s)",
						sInit.pcTableName, sInit.pcRowLastColumns, sInit.pcColumnTime,
						pcSqlSubRequest, sInit.pcRowLastValues, pcSqlTime, pcSqlSubRequest2);
				}
				else
				{
					sprintf(pcSqlRequest,
						"INSERT INTO %s (%s%s) VALUES (%s%s)",
						sInit.pcTableName, sInit.pcRowLastColumns, pcSqlSubRequest,
						sInit.pcRowLastValues, pcSqlSubRequest2);
				}
			}
			
			DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n Requete: %s", pcSqlRequest);
			
			// Executer la requête SQL
			retcode = SQLExecDirect(sInit.pEquipment->hstmt, pcSqlRequest, SQL_NTS);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLExecDirect");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				sInit.bOk = FALSE;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLExecDirect");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				if ( retcode == SQL_NO_DATA )
				{
					DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_NO_DATA);
				}
				else
				{
					DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_EQUIPMENT_DISCONNECTION);
					DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pWriteData->sHeader.sStatus);
				}
			}
		}
		
		if ( sInit.bOk )
		{
			// Lire le résultat de la modif.
			retcode = SQLRowCount(sInit.pEquipment->hstmt, &lSqlRowCount);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLRowCount");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				sInit.bOk = FALSE;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLRowCount");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				if ( retcode == SQL_NO_DATA )
				{
					DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_NO_DATA);
				}
				else
				{
					DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_EQUIPMENT_DISCONNECTION);
					DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pWriteData->sHeader.sStatus);
				}
			}
		}
		
		if ( sInit.bOk )
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n %ld ligne(s) modifiee(s)", lSqlRowCount);
			DevIOIEODBCSetBlocObjectsState(pWriteData->sObject, pWriteData->usNumberOfData, sInit.sTime, DEVIO_OK);
		}
		
		if ( sInit.pEquipment->connected )
		{
			// Libérer la requête SQL
			retcode = SQLFreeStmt(sInit.pEquipment->hstmt, SQL_CLOSE);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeStmt");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeStmt");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
		}
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: DevIOIEODBCReadData							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	lecture de données dans les tables (info dans le bloc) de la base 		*
*																			*
*																			*
*****************************************************************************/

VOID DevIOIEODBCReadData(PDEVIO_SRV_READ pReadData)
{
DEVIOODBC_READ_WRITE_INIT	sInit;
USHORT						usObjectIndex;
BOOL						bObjectOk;
_DEVIO_STATE				usTimeState;
_DEVIO_TIME					sTime;
SQLRETURN					retcode;
SQLCHAR						pcSqlRequest[SQL_REQUEST_LEN];
SQLCHAR						pcSqlSubRequest[SQL_REQUEST_LEN];
SQLCHAR						pcSqlData[SQL_DATA_LEN];
SQLINTEGER					lSqlDataLen;
SQLUSMALLINT				usColumnNumber;

	DevIOIEODBCReadWriteInit(pReadData, &sInit);
	
	if ( sInit.eMode == DEVIOIEODBC_MODE_ROW )
	{
		if ( sInit.bOk )
		{
			for ( usObjectIndex = 0; usObjectIndex < pReadData->usNumberOfData; usObjectIndex++ )
			{
				bObjectOk = TRUE;
				
				pReadData->sObject[usObjectIndex].sTime = sInit.sTime;
				
				if (pReadData->sObject[usObjectIndex].usTypeIO != DEVIO_INPUT &&
					pReadData->sObject[usObjectIndex].usTypeIO != DEVIO_INPUT_OUTPUT)
				{
					bObjectOk = FALSE;
					pReadData->sObject[usObjectIndex].usState = DEVIO_ILLEGAL;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Ce type ne peut pas etre lu");
				}
				
				if ( bObjectOk )
				{
					if ( !sInit.pEquipment->connected )
					{
						bObjectOk = FALSE;
						pReadData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
					}
				}
				
				if ( bObjectOk )
				{
					// Construire la requête SQL
					if ( sInit.bUseColumnTimeForRead )
					{
						sprintf(pcSqlRequest,
							"SELECT %s, %s FROM %s WHERE %s='%s' ORDER BY %s DESC",
							sInit.pcColumnTime, sInit.pcColumnValue, sInit.pcTableName, sInit.pcColumnAddress,
							pReadData->sObject[usObjectIndex].aucAddress, sInit.pcColumnTime);
					}
					else
					{
						sprintf(pcSqlRequest,
							"SELECT %s FROM %s WHERE %s='%s'",
							sInit.pcColumnValue, sInit.pcTableName, sInit.pcColumnAddress,
							pReadData->sObject[usObjectIndex].aucAddress);
					}
					
					DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n Requete: %s", pcSqlRequest);
					
					// Executer la requête SQL
					retcode = SQLExecDirect(sInit.pEquipment->hstmt, pcSqlRequest, SQL_NTS);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLExecDirect");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						bObjectOk = FALSE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLExecDirect");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						if ( retcode == SQL_NO_DATA )
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						}
						else
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
							DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
						}
					}
				}
				
				if ( bObjectOk )
				{
					// Lire la 1ère ligne de données
					retcode = SQLFetch(sInit.pEquipment->hstmt);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFetch");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						bObjectOk = FALSE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFetch");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						if ( retcode == SQL_NO_DATA )
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						}
						else
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
							DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
						}
					}
				}
				
				if ( bObjectOk )
				{
					if ( sInit.bUseColumnTimeForRead )
					{
						// Lire la 1ère colonne: horodate
						usTimeState = DEVIO_OK;
						
						retcode = SQLGetData(sInit.pEquipment->hstmt,
							1, SQL_C_CHAR, pcSqlData, sizeof(pcSqlData), &lSqlDataLen);
						if ( retcode == SQL_SUCCESS_WITH_INFO )
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLGetData(1)");
							DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						}
						else if ( retcode != SQL_SUCCESS )
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLGetData(1)");
							DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
							if ( retcode == SQL_NO_DATA )
							{
								usTimeState = DEVIO_NO_DATA;
							}
							else
							{
								usTimeState = DEVIO_NO_OK;
							}
						}
						
						if ( usTimeState == DEVIO_OK )
						{
							if ( lSqlDataLen == SQL_NULL_DATA )
							{
								usTimeState = DEVIO_NO_DATA;
								DevIOScreenMsg(DEVIO_SCR_RED,"\n L'horodate contient NULL");
							}
						}

						if ( usTimeState == DEVIO_OK )
						{
							sTime = sInit.sTime;
							DevIOIEODBCConvertTimeSqlToDevIO(&usTimeState, &sTime,
								sInit.pcColumnTimeFormat, pcSqlData, lSqlDataLen);
						}
					}
				}
				
				if ( bObjectOk )
				{
					// Lire la colonne de valeur
					usColumnNumber = (sInit.bUseColumnTimeForRead ? 2 : 1);

					retcode = SQLGetData(sInit.pEquipment->hstmt,
						usColumnNumber, SQL_C_CHAR, pcSqlData, sizeof(pcSqlData), &lSqlDataLen);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLGetData(%hu)", usColumnNumber);
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						bObjectOk = FALSE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLGetData(%hu)", usColumnNumber);
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
						if ( retcode == SQL_NO_DATA )
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						}
						else
						{
							pReadData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
							DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
						}
					}
				}
				
				if ( bObjectOk )
				{
					if ( lSqlDataLen == SQL_NULL_DATA )
					{
						bObjectOk = FALSE;
						pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n La valeur contient NULL");
					}
				}
				
				if ( bObjectOk )
				{
					DevIOIEODBCConvertValueSqlToDevIO(&pReadData->sObject[usObjectIndex], pcSqlData, lSqlDataLen);
				}
				
				if ( sInit.bUseColumnTimeForRead )
				{
					if ( pReadData->sObject[usObjectIndex].usState == DEVIO_OK )
					{
						if ( usTimeState != DEVIO_OK )
						{
							pReadData->sObject[usObjectIndex].usState = usTimeState;
						}
						else
						{
							pReadData->sObject[usObjectIndex].sTime = sTime;
						}
					}
				}
				
				if ( sInit.pEquipment->connected )
				{
					// Libérer la requête SQL
					retcode = SQLFreeStmt(sInit.pEquipment->hstmt, SQL_CLOSE);
					if ( retcode == SQL_SUCCESS_WITH_INFO )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeStmt");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
					else if ( retcode != SQL_SUCCESS )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeStmt");
						DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					}
				}
			}
		}
	}
	else
	{
		if ( sInit.bOk )
		{
			if (pReadData->usBlocTypeIO != DEVIO_INPUT &&
				pReadData->usBlocTypeIO != DEVIO_INPUT_OUTPUT)
			{
				sInit.bOk = FALSE;
				DevIOIEODBCSetBlocObjectsState(pReadData->sObject, pReadData->usNumberOfData, sInit.sTime, DEVIO_ILLEGAL);
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Ce type ne peut pas etre lu");
			}
		}
		
		if ( sInit.bOk )
		{
			// Construire la requête SQL
			pcSqlSubRequest[0] = '\0';
			
			for ( usObjectIndex = 0; usObjectIndex < pReadData->usNumberOfData; usObjectIndex++ )
			{
				if ( usObjectIndex != 0 )
				{
					strcat(pcSqlSubRequest, ", ");
				}
				
				strcat(pcSqlSubRequest, pReadData->sObject[usObjectIndex].aucAddress);
			}
			
			if ( sInit.eMode == DEVIOIEODBC_MODE_COLUMN )
			{
				if ( sInit.bUseColumnTimeForRead )
				{
					sprintf(pcSqlRequest,
						"SELECT %s, %s FROM %s WHERE %s ORDER BY %s DESC",
						sInit.pcColumnTime, pcSqlSubRequest, sInit.pcTableName,
						sInit.pcRowSelection, sInit.pcColumnTime);
				}
				else
				{
					sprintf(pcSqlRequest,
						"SELECT %s FROM %s WHERE %s",
						pcSqlSubRequest, sInit.pcTableName, sInit.pcRowSelection);
				}
			}
			else // sInit.eMode == DEVIOIEODBC_MODE_LAST
			{
				if ( sInit.bUseColumnTimeForRead )
				{
					sprintf(pcSqlRequest,
						"SELECT %s, %s FROM %s ORDER BY %s DESC",
						sInit.pcColumnTime, pcSqlSubRequest, sInit.pcTableName,
						sInit.pcRowLastOrder);
				}
				else
				{
					sprintf(pcSqlRequest,
						"SELECT %s FROM %s ORDER BY %s DESC",
						pcSqlSubRequest, sInit.pcTableName, sInit.pcRowLastOrder);
				}
			}
			
			DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n Requete: %s", pcSqlRequest);
			
			// Executer la requête SQL
			retcode = SQLExecDirect(sInit.pEquipment->hstmt, pcSqlRequest, SQL_NTS);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLExecDirect");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				sInit.bOk = FALSE;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLExecDirect");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				if ( retcode == SQL_NO_DATA )
				{
					DevIOIEODBCSetBlocObjectsState(pReadData->sObject, pReadData->usNumberOfData, sInit.sTime, DEVIO_NO_DATA);
				}
				else
				{
					DevIOIEODBCSetBlocObjectsState(pReadData->sObject, pReadData->usNumberOfData, sInit.sTime, DEVIO_EQUIPMENT_DISCONNECTION);
					DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
				}
			}
		}
		
		if ( sInit.bOk )
		{
			// Lire la 1ère ligne de données
			retcode = SQLFetch(sInit.pEquipment->hstmt);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFetch");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				sInit.bOk = FALSE;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFetch");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				if ( retcode == SQL_NO_DATA )
				{
					DevIOIEODBCSetBlocObjectsState(pReadData->sObject, pReadData->usNumberOfData, sInit.sTime, DEVIO_NO_DATA);
				}
				else
				{
					DevIOIEODBCSetBlocObjectsState(pReadData->sObject, pReadData->usNumberOfData, sInit.sTime, DEVIO_EQUIPMENT_DISCONNECTION);
					DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
				}
			}
		}
		
		if ( sInit.bOk )
		{
			if ( sInit.bUseColumnTimeForRead )
			{
				// Lire la 1ère colonne: horodate
				usTimeState = DEVIO_OK;
				
				retcode = SQLGetData(sInit.pEquipment->hstmt,
					1, SQL_C_CHAR, pcSqlData, sizeof(pcSqlData), &lSqlDataLen);
				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLGetData(1)");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLGetData(1)");
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					if ( retcode == SQL_NO_DATA )
					{
						usTimeState = DEVIO_NO_DATA;
					}
					else
					{
						usTimeState = DEVIO_NO_OK;
					}
				}
			
				if ( usTimeState == DEVIO_OK )
				{
					if ( lSqlDataLen == SQL_NULL_DATA )
					{
						usTimeState = DEVIO_NO_DATA;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n L'horodate contient NULL");
					}
				}

				if ( usTimeState == DEVIO_OK )
				{
					sTime = sInit.sTime;
					DevIOIEODBCConvertTimeSqlToDevIO(&usTimeState, &sTime,
						sInit.pcColumnTimeFormat, pcSqlData, lSqlDataLen);
				}
			}
			
			for ( usObjectIndex = 0; usObjectIndex < pReadData->usNumberOfData; usObjectIndex++ )
			{
				bObjectOk = TRUE;
				
				// Lire chaque colonne de valeur
				usColumnNumber = usObjectIndex + (sInit.bUseColumnTimeForRead ? 2 : 1);

				retcode = SQLGetData(sInit.pEquipment->hstmt,
					usColumnNumber, SQL_C_CHAR, pcSqlData, sizeof(pcSqlData), &lSqlDataLen);
				if ( retcode == SQL_SUCCESS_WITH_INFO )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLGetData(%hu)", usColumnNumber);
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
				}
				else if ( retcode != SQL_SUCCESS )
				{
					bObjectOk = FALSE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLGetData(%hu)", usColumnNumber);
					DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
					if ( retcode == SQL_NO_DATA )
					{
						pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
					}
					else
					{
						pReadData->sObject[usObjectIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
						DevIOIEODBCDisconnectOneEquipment(sInit.pEquipment, &pReadData->sHeader.sStatus);
					}
				}
				
				if ( bObjectOk )
				{
					if ( lSqlDataLen == SQL_NULL_DATA )
					{
						bObjectOk = FALSE;
						pReadData->sObject[usObjectIndex].usState = DEVIO_NO_DATA;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n La valeur contient NULL");
					}
				}
				
				if ( bObjectOk )
				{
					DevIOIEODBCConvertValueSqlToDevIO(&pReadData->sObject[usObjectIndex], pcSqlData, lSqlDataLen);
				}

				if ( !sInit.bUseColumnTimeForRead )
				{
					pReadData->sObject[usObjectIndex].sTime = sInit.sTime;
				}
				else
				{
					if ( pReadData->sObject[usObjectIndex].usState != DEVIO_OK )
					{
						pReadData->sObject[usObjectIndex].sTime = sInit.sTime;
					}
					else
					{
						if ( usTimeState != DEVIO_OK )
						{
							pReadData->sObject[usObjectIndex].usState = usTimeState;
							pReadData->sObject[usObjectIndex].sTime = sInit.sTime;
						}
						else
						{
							pReadData->sObject[usObjectIndex].sTime = sTime;
						}
					}
				}
			}
		}
		
		if ( sInit.pEquipment->connected )
		{
			// Libérer la requête SQL
			retcode = SQLFreeStmt(sInit.pEquipment->hstmt, SQL_CLOSE);
			if ( retcode == SQL_SUCCESS_WITH_INFO )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Warning SQLFreeStmt");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
			else if ( retcode != SQL_SUCCESS )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur SQLFreeStmt");
				DevIOIEODBCErrorScreenMsg(SQL_HANDLE_STMT, sInit.pEquipment->hstmt);
			}
		}
	}
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOIEODBC									*
*	Nom Fonction			: main											*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	fonction MAIN de l'interface avec Datastream							*
*																			*
*																			*
*****************************************************************************/
VOID main (INT Argc,CHAR *Argv[])
{
	__try
	{
		USHORT usCmp = 0;
		USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER + 1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PDEVIO_SRV_HEADER pRequest;				// pointeur sur les requêtes reçues.
		BOOL   bQuit;							// indicateur de sortie d'appli

		bQuit = FALSE;

		// à l'init on force l'affichage sur la fenêtre DOS
		DevIOScreenSet(TRUE); 

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier client
		// (qui est généralement le serveur OPC/DDE)
		while (usCmp < Argc)
		{
			if (_stricmp (Argv[usCmp], "-SERVER") == 0)
			{
				// les interfaces reçoivent en argument le nom du serveur auquel elles
				// doivent se connecter après obtension de leur nom d'interface -NAME xxx
				// plsuieurs serveurs peuvent être présents sur une même machine et possèdent
				// tous un nom différent
				strcpy (DevIoContext.aucServerName, Argv[usCmp + 1]);
				DevIoContext.aucServerName[DEVIO_NAME_LAYER+1]=0;
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-NAME") == 0)
			{
				// les interfaces reçoivent en argument leur nom 
				// (spécifié dans la DB en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy (DevIoContext.aucInternalName, Argv[usCmp + 1]);
				DevIoContext.aucInternalName[DEVIO_NAME_LAYER+1]=0;

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen (DevIoContext.aucInternalName, DevIoContext.aucServerName);

				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-HANDLE") == 0)
			{
				// les interfaces reçoivent en argument leur handle, pour info (Mémo facultative)
				DevIoContext.hHandle = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-NUMBER") == 0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				DevIoContext.usCanalNumber = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}


		usCmp += 1;	
		}
		DevIOScreenMsg(DEVIO_SCR_BLUE,"%s %s",COPYRIGHT, VERSION);

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Interface Equipement <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
						DevIoContext.aucInternalName,
						DevIoContext.hHandle,
						DevIoContext.usCanalNumber,
						DevIOStatus2Text(usError) );
		if (!usError)
		{
			do {
				// on est déclaré dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait (DevIoContext.aucInternalName,
										pszSource,
										&usRid,
										&usLength,
										&usPriority,
										&ulId,
										DEVIO_REQUEST_WAIT );

				if (usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = (PDEVIO_SRV_HEADER) DevIOMemAlloc ((ULONG)usLength);

					if (pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId (DevIoContext.aucInternalName,
													 pszSource,
													 &usRid,
													 pRequest,
													 &usLength,
													 &usPriority,
													 ulId );
					
						if (usError == DEVIO_OK)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);

							// on traite la demande.
							switch (usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:

								// initialisation de l'interface
								DevIOIEODBCInit ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);

								// à partir de la, on tient compte de la demande de trace ou non
								DevIOScreenSet(DevIoContext.bScreen);

								break;
							case DEVIO_RID_EQUIPMENT:
								
								// commande de connexion logique de l'équipemeent.
								DevIOIEODBCEquipment((PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest);

								break;

							case DEVIO_RID_READ:

								// demande de lecture dans une table
								DevIOIEODBCReadData ((PDEVIO_SRV_READ)pRequest);

								break ;

							case DEVIO_RID_WRITE:

								// demande d'écriture dans une table
								DevIOIEODBCWritteData ((PDEVIO_SRV_WRITE)pRequest);

								break ;

							case DEVIO_RID_STOP :

								// arret de DevIO
								DevIOIEODBCStop ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
								bQuit = TRUE;
								
							break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								break;
							}

							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOScreenMsg(DEVIO_SCR_RED,"\n Statut : Interface <%s> Equipement <%s> etat <%s>",
											DevIOStatus2Text(pRequest->sStatus.usEquipmentInterface),
											DevIOStatus2Text(pRequest->sStatus.usEquipment),
											DevIOStatus2Text(pRequest->sStatus.iFreeCodification));

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend (DevIoContext.aucServerName, usRid, pRequest, usLength, usPriority);

							if ( pRequest->sStatus.usEquipmentInterface != DEVIO_OK )
							{
								bQuit = TRUE;
							}
						}

						DevIOMemFree ((PVOID)pRequest);
					}
					else
					{
						bQuit = TRUE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur allocation mémoire");
					}
				}

			} while ( !bQuit && (usError == DEVIO_OK || usError == DEVIO_NO_DATA) );


			// on se désenregistre de DEVIO.
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

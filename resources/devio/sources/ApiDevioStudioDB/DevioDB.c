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

#include "DevIOCreateThread.h"
#include <servren.h>
#include <serv.h>

#include <sys\types.h>
#include <sys\stat.h>


// includes de l'application
#include "deviodb.h"


// comptage des objects par type
USHORT  usDataNumberInType[DEVIO_MAX_OBJECTS] ;

// essai
BOOL G_bToogle =TRUE;

PCONFDEVIOSTUDIO G_pstConf;

HANDLE hFileStart;


typedef struct {
	FILE* pFile;
	CHAR achFile[MAX_PATH + 1];
	ULONG ulFileSize;
	ULONG ulRecords;
	PVOID pStruct;
} S_FILE_RECOVERY, *PS_FILE_RECOVERY;

typedef struct {
	CHAR achFileName[MAX_PATH + 1];
	USHORT usSizeofStruct;
	USHORT usType;
	_PDEVIO_EQUIPMENT pEquipmentDvo;
	_PDEVIO_EQUIPMENT pEquipmentSave;
	ULONG ulEquipmentSave;
} S_RECOVERY, *PS_RECOVERY;




/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIoRecupExe									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Retire le chemin devant l'executable					*
 *																			*
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   Parametres d'appel : PCHAR : Chemin complet							*
 *						  PCHAR : Executable								*	
 *																			*
 *																			* 
 ****F1**********************************************************************/
void DevIoRecupExe (PCHAR pchCheminComplet, PCHAR pchExecutable)
{
	USHORT usLng,usInd,i;
	BOOL   bFin = FALSE;
	CHAR	achTmp[MAX_PATH];

	usLng = strlen(pchCheminComplet);
	if (usLng> 0)
	{
		usLng = usLng -1;
	}
	usInd =0;
	// 
	while ((usLng > 0) && (bFin == FALSE))
	{
		// si ce n'est pas le caract back_slash
		if (pchCheminComplet[usLng] != BACK_SLASH)
		{
			achTmp[usInd] = pchCheminComplet[usLng];
			usInd++;
		}
		else
		{
			bFin = TRUE;
			achTmp[usInd] = 0;
		}
		usLng = usLng -1;
	}
	if (bFin == TRUE)
	{
		usLng = strlen(achTmp);
		usInd = usInd -1;
		// 
		for (i = 0 ; i < usLng ; i++)
		{
			pchExecutable[i] = achTmp[usInd];
			usInd--;
		}
		pchExecutable[usLng] = 0;
	}
	else
	{
		strcpy(pchExecutable, pchCheminComplet) ;
	}
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIoDescription								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Création du fichier des descriptions					*
 *																			*
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   Parametres d'appel : Description										*
 *																			*
 *																			* 
 ****F1**********************************************************************/
VOID DevIoDescription(PSZ pszDescription)
{
FILE *hFileDB;	
CHAR  pszRepFile[MAX_PATH];
CHAR	pszTmpDesc[MAX_LNG_DESCRIPTION+1];

	memset(pszTmpDesc,0,MAX_LNG_DESCRIPTION);

	strcpy(pszTmpDesc, pszDescription);

	// ouverture de la base.
	sprintf(pszRepFile,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_DESCRIPTION);

	hFileDB = fopen(pszRepFile,"ab");

	if(hFileDB)
	{
		// écriture de la description
		fwrite(pszTmpDesc,1,MAX_LNG_DESCRIPTION,hFileDB);
		fclose(hFileDB);

		fclose(hFileDB);		
	}
}

USHORT DevIOCreatePseudoCode(PSZ pszName, PSZ pszPseudoCode)
{
USHORT usErreur= DEVIO_OK;
FILE *hFile;
CHAR pszRepFile[MAX_PATH];

	// ouverture du fichier pseudo code
	sprintf(pszRepFile,"%s\\%s\\%s.%s",G_achPathDB,DEVIO_PATH_PSEUDO,pszName,DEVIO_FILE_PSEUDO_EXT);

	hFile = fopen(pszRepFile,"at");

	if(hFile)
	{
		// écriture du pseudo
		fprintf(hFile,"%s\n",pszPseudoCode);

//		fwrite(&pszPseudoCode,1,strlen(pszPseudoCode),hFile);
		fclose(hFile);
	}

return(usErreur);
}

/***F0***********************************************************************
 *                                                                          *
  *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBAbonnees								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Renseigne client OPC , DDE , Archive					*
 *																			*
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - USHORT		: represente les abonnees								*
 *																			*
 *   Parametres d'appel : bOPC, bDDE , bArchive						        *
 *																			*
 *																			* 
 ****F1**********************************************************************/
ULONG DevIODBAbonnees(BOOL bOPC, BOOL bDDE, BOOL bArchive, BOOL bSNMP)
{
	ULONG ulAbonnees = 0;

	// si OPC
	if (bOPC) 
	{
		ulAbonnees = DEVIO_OPC;
	}
	// si DDE
	if (bDDE)
	{
		ulAbonnees = ulAbonnees | DEVIO_ARCHIVES_REALTIME;
	}
	// si Archive
	if (bArchive)
	{
		ulAbonnees = ulAbonnees | DEVIO_EXCEL;
	}
	// si SNMP
	if (bSNMP)
	{
		ulAbonnees = ulAbonnees | DEVIO_SNMP;
	}

	return (ulAbonnees);
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODBSetPeriodicRWClient						*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*		Positionnement du client en lecture/ecriture periodique				*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID DevIODBFlagPeriodicClient (PULONG pulClients, _PDEVIO_OBJECT_HEADER_IO psHeaderIO)
{
	// pour les entites unitaires: recoit DEVIO_UNSIGNIFIANT
	// pour les blocs: recoit 0
//	if (((psHeaderIO->usBlocNumber == DEVIO_UNSIGNIFIANT) || (psHeaderIO->usBlocNumber == 0))
//		&& (psHeaderIO->ulPeriodicity > 0))
	// Pour les infos unitaires ou contenu dans un bloc, si la période est non nulle, on flag
	if(psHeaderIO->ulPeriodicity > 0)
	{
		switch (psHeaderIO->usIOType)
		{
		case DEVIO_INPUT:
		case DEVIO_INPUT_OUTPUT:
			*pulClients |= DEVIO_PERIODIC_READ;
			break;

		default:
			break;
		}
	}
}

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
// Fct
USHORT DevIODBInitConfiguration(LPSTR pszRepConf)
{
USHORT usCmp;

	strcpy(G_achPathDB, pszRepConf);


	for(usCmp = 0 ; usCmp < DEVIO_MAX_OBJECTS; usCmp++)
	{
		// RAZ des comptages d'objets par type
		usDataNumberInType[usCmp] = 0 ;
	}

return(DEVIO_RETOUR_OK);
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
BOOL DevIODBDebutProg(DEVIODBDEMARRET  *stDem)
{
	BOOL bExecute = TRUE;
	LPCTSTR lpFileName = "FileStart.dvo";
	DWORD dwDesiredAccess = GENERIC_WRITE;
	DWORD dwShareMode = 0;
	LPSECURITY_ATTRIBUTES lpSecurityAttributes = NULL;
	DWORD dwCreationDisposition = CREATE_ALWAYS;
	DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;
	HANDLE hTemplateFile = NULL;
	CHAR	pszPathFile[MAX_PATH+1];

	strcpy(pszPathFile,(PCHAR)stDem->pszPathExe );
	strcat(pszPathFile, "\\FileStart.dvo");

	hFileStart= CreateFile(
	  pszPathFile,                         // file name
	  dwDesiredAccess,                      // access mode
	  dwShareMode,                          // share mode
	  lpSecurityAttributes, // SD
	  dwCreationDisposition,                // how to create
	  dwFlagsAndAttributes,                 // file attributes
	  hTemplateFile                        // handle to template file
	);

	if (hFileStart == INVALID_HANDLE_VALUE)
	{
		bExecute = FALSE;
	}

return bExecute ;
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
BOOL DevIODBFinProg()
{
	BOOL bExecute = TRUE;

	bExecute = CloseHandle(hFileStart);

return bExecute ;
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateScript							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  des Script						*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stScript											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
USHORT DevIODBCreateScript(DEVIODBSCRIPT *stScript)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_SCRIPT sScript;
	_DEVIO_ID sId;
	
	// RAZ data
	memset(&sScript,0,sizeof(sScript));


	// contruction du chemin complet du fichier var chrono
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_SCRIPT);
	// ouverture du fichier 
	pFic = fopen(achFichier, "a+b");

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);

		// Nom 
		strcpy(sScript.sHeader.aucName , (PCHAR)stScript->pszNom );

		// Evt
		sScript.sHeader.usEvenFamilly = stScript->usEvt ;

		// affecte client pour les abonnees
		sScript.sHeader.ulClients  = DevIODBAbonnees(
											stScript->bOpc,
											stScript->bDDE ,
											stScript->bArchive,
											stScript->bSNMP );

		// affecte le client pour le demarrage
		switch( stScript->shDemFroid )
		{
		case 1:
			sScript.sHeader.ulClients |= DEVIO_COLD_START;
			break;
		case 2:
			sScript.sHeader.ulClients |= DEVIO_DEFAULT_START;
			break;
		default:
			// rien (a chaud = 0)
			break;
		}

		// init pExtention
		sScript.sHeader.pExtension = NULL;

		// init psFctCallBack
		sScript.sHeader.psFctCallBack = NULL;

		// init Status
		sScript.sHeader.usStatus		= DEVIO_OK;

		// init ulTime
		sScript.sHeader.sTime.ulTimeT = 0;

		// init usMs
		sScript.sHeader.sTime.usMs = 0;

		// init routage
		sScript.sHeader.psOutputLink = NULL;

		// handle
		sScript.sHeader.hHandle = stScript->lHandle ;


		fwrite(&sScript,sizeof(sScript),1,pFic);

		// fermeture du fichier 
		fclose(pFic);

		strcpy(sId.aucName,(PCHAR)stScript->pszNom);			// name
		sId.hObjectHandle	= stScript->lHandle;				// devio Handle
		sId.usObjectType	= DEVIO_SCRIPT;	// Type
		sId.usObjectNumber	= usDataNumberInType[DEVIO_SCRIPT]++;	// Number in Type

		DevIoDescription((PCHAR)stScript->pszDescription);
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
// Appel VB
USHORT __stdcall DevIODBVBCreateScript(DEVIODBSCRIPT  *stScript)
{
	__try
	{
		return (DevIODBCreateScript( stScript));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB USHORT DevIODBCCreateScript(DEVIODBSCRIPT *stScript)
{
	return (DevIODBCreateScript( stScript));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateInterpolation					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  interpolation					*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stInterpolation									*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
USHORT DevIODBCreateInterpolation(DEVIODBINTERPOLATION *stInterpolation)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_CURVE_XY sInterpolation;
	_DEVIO_ID sId;
	_DEVIO_CURVE_DOT sElt;

	// contruction du chemin complet du fichier . 
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_INTERPOLATION);
	
		// ouverture du fichier 
	pFic = fopen(achFichier, "a+b");

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);

		// RAZ data
		memset(&sInterpolation,0,sizeof(sInterpolation));
		memset(&sElt,0,sizeof(sElt));

		// si premier elt du bloc 
		if (stInterpolation->bElt1 )
		{

			// nb Elts 
			sInterpolation.usNumberOfDots   = (USHORT)stInterpolation->lNbElts ;

			// handle
			sInterpolation.sHeader.hHandle = stInterpolation->lHandle ;

			// Nom 
			strcpy(sInterpolation.sHeader.aucName , (PCHAR)stInterpolation->pszNom );

			// Evt
			sInterpolation.sHeader.usEvenFamilly = stInterpolation->usEvt ;

			// affecte client pour les abonnees
			sInterpolation.sHeader.ulClients  = DevIODBAbonnees(
												stInterpolation->bOpc,
												stInterpolation->bDDE ,
												stInterpolation->bArchive,
												stInterpolation->bSNMP );

			// init pExtention
			sInterpolation.sHeader.pExtension = NULL;

			// init psFctCallBack
			sInterpolation.sHeader.psFctCallBack = NULL;

			// init Status
			sInterpolation.sHeader.usStatus = 0;

			// init ulTime
			sInterpolation.sHeader.sTime.ulTimeT = 0;

			// init usMs
			sInterpolation.sHeader.sTime.usMs = 0;

			// premier Elt 
			// Val X
			sInterpolation.sDots[0].dX = stInterpolation->dValX ;

			// Val Y
			sInterpolation.sDots[0].dY = stInterpolation->dValY ;


			fwrite(&sInterpolation,sizeof(sInterpolation),1,pFic);

			// fermeture du fichier 
			fclose(pFic);

			strcpy(sId.aucName,(PCHAR)stInterpolation->pszNom);					// name
			sId.hObjectHandle	= stInterpolation->lHandle;				// devio Handle
			sId.usObjectNumber	= (USHORT)stInterpolation->usNumType;
			sId.usObjectType	= DEVIO_CURVE_XY;	// Type
			sId.usObjectNumber	= usDataNumberInType[DEVIO_CURVE_XY]++;	// Number in Type

			// @@ Modif B.Greco le 22/04/03
			// pour resoudre prob description 
			//@@@@@@@@ DevIoDescription((PCHAR)stBloc->pszDescription);
		}
		else
		{
			// Val X
			sElt.dX = stInterpolation->dValX;

			// Val Y
			sElt.dY = stInterpolation->dValY;

			// ecriture dans fichier
			fwrite(&sElt,sizeof(sElt),1,pFic);

			// fermeture du fichier
			fclose(pFic);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
// Appel VB
USHORT __stdcall DevIODBVBCreateInterpolation(DEVIODBINTERPOLATION  *stInterpolation)
{
	__try
	{
		return (DevIODBCreateInterpolation( stInterpolation));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB USHORT DevIODBCCreateInterpolation(DEVIODBINTERPOLATION *stInterpolation)
{
	return (DevIODBCreateInterpolation( stInterpolation));
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateAbaque							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Creation du fichier bin  Abaque							*
 *																			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : stAbaque											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Fct
USHORT DevIODBCreateAbaque(DEVIODBABAQUE *stAbaque)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic;
	_DEVIO_CURVE_XYZ sAbaque;
	_DEVIO_ID sId;
	_DEVIO_CURVE_Z sElt;

	// contruction du chemin complet du fichier 
	sprintf(achFichier,"%s\\%s",G_achPathDB,DEVIO_DB_FILE_ABAQUE);
	
		// ouverture du fichier 
	pFic = fopen(achFichier, "a+b");

	// si ouverture OK 
	if (pFic != NULL)
	{
		// on se positionne à la fin
		fseek(pFic,0,SEEK_END);

		// RAZ data
		memset(&sAbaque,0,sizeof(sAbaque));
		memset(&sElt,0,sizeof(sElt));

		// si premier elt 
		if (stAbaque->bElt1 )
		{
			// nb Elts 
			sAbaque.usNumberOfCurves  = (USHORT)stAbaque->lNbElts ;

			// handle
			sAbaque.sHeader.hHandle = stAbaque->lHandle ;

			// Nom 
			strcpy(sAbaque.sHeader.aucName , (PCHAR)stAbaque->pszNom );

			// Evt
			sAbaque.sHeader.usEvenFamilly = stAbaque->usEvt ;

			// affecte client pour les abonnees
			sAbaque.sHeader.ulClients  = DevIODBAbonnees(
												stAbaque->bOpc,
												stAbaque->bDDE ,
												stAbaque->bArchive,
												stAbaque->bSNMP );

			// init pExtention
			sAbaque.sHeader.pExtension = NULL;

			// init psFctCallBack
			sAbaque.sHeader.psFctCallBack = NULL;

			// init Status
			sAbaque.sHeader.usStatus = 0;

			// init ulTime
			sAbaque.sHeader.sTime.ulTimeT = 0;

			// init usMs
			sAbaque.sHeader.sTime.usMs = 0;

			// premier Elt du bloc 
			// nom de l'elt
			strcpy(sAbaque.sCurve[0].aucCurveName, (PCHAR)stAbaque->pszNomObjet) ;

			// Handle de l Elt
			sAbaque.sCurve[0].hCurveHandle = (USHORT)stAbaque->lNumObjet ;

			// coeff de l Elt
			sAbaque.sCurve[0].dZ = stAbaque->dCoeff ;

			fwrite(&sAbaque,sizeof(sAbaque),1,pFic);

			// fermeture du fichier 
			fclose(pFic);

			strcpy(sId.aucName,(PCHAR)stAbaque->pszNom);					// name
			sId.hObjectHandle	= stAbaque->lHandle;				// devio Handle
			sId.usObjectNumber	= (USHORT)stAbaque->usNumType;
			sId.usObjectType	= DEVIO_CURVE_XYZ;	// Type
			sId.usObjectNumber	= usDataNumberInType[DEVIO_CURVE_XYZ]++;	// Number in Type

			// @@ Modif B.Greco le 22/04/03
			// pour resoudre prob description 
			//@@@@@@@@ DevIoDescription((PCHAR)stBloc->pszDescription);
		}
		else
		{
			// nom de l'elt
			strcpy(sElt.aucCurveName, (PCHAR)stAbaque->pszNomObjet) ;

			// Handle de l Elt
			sElt.hCurveHandle = (USHORT)stAbaque->lNumObjet ;

			// coeff de l Elt
			sElt.dZ = stAbaque->dCoeff ;

			// ecriture dans fichier
			fwrite(&sElt,sizeof(sElt),1,pFic);

			// fermeture du fichier
			fclose(pFic);
		}
	}
	else
	{
		// erreur d'ouverture du fichier 
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}
	return usErreur ;
}
// Appel VB
USHORT __stdcall DevIODBVBCreateAbaque(DEVIODBABAQUE  *stAbaque)
{
	__try
	{
		return (DevIODBCreateAbaque( stAbaque));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB USHORT DevIODBCCreateAbaque(DEVIODBABAQUE *stAbaque)
{
	return (DevIODBCreateAbaque( stAbaque));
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
USHORT __stdcall DevIODBVBCreateTabMemDonnees(DEVIODBDICO *stDico, BOOL bPremier)
{
	__try
	{
		return (DevIODBCreateTabMemDonnees( stDico, bPremier));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB USHORT DevIODBCCreateTabMemDonnees(DEVIODBDICO *stDico, BOOL bPremier)
{
	return (DevIODBCreateTabMemDonnees( stDico, bPremier));
}
// Fct
USHORT DevIODBCreateTabMemDonnees(DEVIODBDICO *stDico, BOOL bPremier)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;

	if (bPremier)
	{
		G_ulNbDonnees = 0;
	}
	// alloc de psTabDonnees
	if (G_ulNbDonnees > 0)
	{
		if ((G_ulNbDonnees  % 10) == 0)
		{
			// Réallouer de la memoire
			G_psTabDonnees= (_PDEVIO_ID)realloc(G_psTabDonnees, 
				((G_ulNbDonnees  +10)*sizeof(_DEVIO_ID)));
		}
	}
	else
	{
		G_psTabDonnees = (_PDEVIO_ID)malloc (10* sizeof (_DEVIO_ID));
	}

	if (G_psTabDonnees  != NULL)
	{
		strcpy(G_psTabDonnees[G_ulNbDonnees].aucName, (PCHAR)stDico->pszNom);
		G_psTabDonnees[G_ulNbDonnees].hObjectHandle  = stDico->lHandle  ;
		G_psTabDonnees[G_ulNbDonnees].usObjectType = (USHORT) stDico->usType ;
		G_psTabDonnees[G_ulNbDonnees].usObjectNumber  = (USHORT) stDico->lNumType ;
		G_ulNbDonnees++;
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERRMEM;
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
USHORT DevIODBCreateTabFicDonnees(DEVIODBDICO *stDico, BOOL bPremier, LPSTR pszFic)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_DEVIO_ID sTabDonnees;
	FILE *pFic;
	CHAR	achFichier[MAX_PATH];

	// RAZ data
	memset(&sTabDonnees,0,sizeof(sTabDonnees));
	strcpy(achFichier, (PCHAR) pszFic);

	if (bPremier)
	{
		pFic = fopen(achFichier, "w+b");
		G_ulNbDonnees = 0;
	}
	else
	{
		pFic = fopen(achFichier, "a+b");
	}

	if (pFic  != NULL)
	{
		strcpy(sTabDonnees.aucName, (PCHAR)stDico->pszNom);
		sTabDonnees.hObjectHandle  = stDico->lHandle  ;
		sTabDonnees.usObjectType = (USHORT) stDico->usType ;
		sTabDonnees.usObjectNumber  = (USHORT) stDico->lNumType ;
		fwrite(&sTabDonnees,sizeof(sTabDonnees),1,pFic);
		fclose(pFic);

		G_ulNbDonnees++;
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
USHORT DevIODBModifTabFicDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, int iTypeDonnees, LPSTR pszFic)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_PDEVIO_ID psTabDonnees = NULL;
	ULONG ulNbDonnees;
	ULONG ulIndMem = DEVIO_UNSIGNIFIANT_L;
	FILE *pFic;
	USHORT usTaille;
	CHAR	achFichier[MAX_PATH];
	CHAR    achOldMnemo[DEVIO_LEN_OBJECT_NAME+1];
	CHAR    achNewMnemo[DEVIO_LEN_OBJECT_NAME+1];

	strcpy(achFichier, (PCHAR) pszFic);
	strcpy(achOldMnemo, (PCHAR) pszOldMnemo);
	strcpy(achNewMnemo, (PCHAR) pszNewMnemo);

	// ouverture du fichier
	pFic = fopen(pszFic, "r+b");

	if (pFic)
	{
		ulNbDonnees = 0;
		psTabDonnees = (_PDEVIO_ID)malloc (10* sizeof (_DEVIO_ID));

		if (psTabDonnees  != NULL)
		{
			// lecture du fichier
			while (((usTaille = fread(&psTabDonnees[ulNbDonnees], 
									sizeof(_DEVIO_ID), 
									1, pFic )) > 0) && (psTabDonnees != NULL))
			{
				if(!strcmp(achOldMnemo, (PCHAR)psTabDonnees[ulNbDonnees].aucName  ))
				{
					ulIndMem = ulNbDonnees;
				}
				ulNbDonnees++;
				if ((ulNbDonnees  % 10) == 0)
				{
					// Réallouer de la memoire
					psTabDonnees= (_PDEVIO_ID)realloc(psTabDonnees, 
						((ulNbDonnees  +10)*sizeof(_DEVIO_ID)));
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
	
	// protection
	if (ulIndMem != DEVIO_UNSIGNIFIANT_L)
	{
		// pour attendre la fermeture reelle du fichier 
		Sleep(100);

		// ouverture du fichier
		pFic = fopen(pszFic, "r+b");
		if (pFic)
		{
			fseek(pFic,(ulIndMem *sizeof(_DEVIO_ID)),SEEK_SET);
			strcpy(psTabDonnees[ulIndMem].aucName, achNewMnemo);
			psTabDonnees[ulIndMem].usObjectType = iTypeDonnees;
    		fwrite(&psTabDonnees[ulIndMem],sizeof(_DEVIO_ID),1,pFic);
			fclose(pFic);
		}
		else
		{
			usErreur = DEVIO_RETOUR_ERROPENFLE;
		}
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERRMEM;
	}

	if( psTabDonnees )
		free( psTabDonnees );
	
	return usErreur ;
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
USHORT DevIODBModifTabFicEqDonnees(LPSTR pszOldMnemo, LPSTR pszNewMnemo, LPSTR pszFic)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_PDEVIO_ID psTabDonnees = NULL;
	ULONG	ulNbDonnees,ulNbIndMem,i,y ;
	PULONG	pulIndMem = NULL;
	FILE *pFic;
	USHORT usTaille;
	CHAR	achFichier[MAX_PATH];
	CHAR    achOldMnemo[DEVIO_LEN_OBJECT_NAME+1];
	CHAR    achNewMnemo[DEVIO_LEN_OBJECT_NAME+1];
	CHAR    achMnemoEqTmp[DEVIO_LEN_OBJECT_NAME+1];
	PCHAR	pNomTmp;

	strcpy(achFichier, (PCHAR) pszFic);
	strcpy(achOldMnemo, (PCHAR) pszOldMnemo);
	strcpy(achNewMnemo, (PCHAR) pszNewMnemo);

	// ouverture du fichier
	pFic = fopen(pszFic, "r+b");

	if (pFic)
	{
		ulNbDonnees = 0;
		psTabDonnees = (_PDEVIO_ID)malloc (10* sizeof (_DEVIO_ID));
		ulNbIndMem = 0;
		pulIndMem = (PULONG) malloc(10*sizeof(ULONG));


		if ((psTabDonnees  != NULL) && (pulIndMem  != NULL))
		{
			// lecture du fichier
			while (((usTaille = fread(&psTabDonnees[ulNbDonnees], 
									sizeof(_DEVIO_ID), 
									1, pFic )) > 0) && (psTabDonnees != NULL))
			{
				strcpy(achMnemoEqTmp,psTabDonnees[ulNbDonnees].aucName);
				// pour prendre uniquement le nom de l'eq
				achMnemoEqTmp[strlen(achOldMnemo)] = 0;

				if(!strcmp(achOldMnemo, achMnemoEqTmp))
				{
					pulIndMem[ulNbIndMem] = ulNbDonnees;
					ulNbIndMem++;
					if((ulNbIndMem%10) == 0)
					{
						// Réallouer de la memoire
						pulIndMem= (PULONG)realloc(pulIndMem, 
							((ulNbIndMem+10)*sizeof(ULONG)));
					}
				}
				ulNbDonnees++;
				if ((ulNbDonnees  % 10) == 0)
				{
					// Réallouer de la memoire
					psTabDonnees= (_PDEVIO_ID)realloc(psTabDonnees, 
						((ulNbDonnees  +10)*sizeof(_DEVIO_ID)));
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

	// pour attendre la fermeture reelle du fichier 
	Sleep(100);

	// ouverture du fichier
	pFic = fopen(pszFic, "r+b");
	if (pFic)
	{
		// pour tous les noms modifies
		for(i=0;i<ulNbIndMem;i++)
		{
			fseek(pFic,(pulIndMem[i] *sizeof(_DEVIO_ID)),SEEK_SET);
			strcpy(achMnemoEqTmp,psTabDonnees[pulIndMem[i]].aucName);
			memset(psTabDonnees[pulIndMem[i]].aucName,0,DEVIO_LEN_OBJECT_NAME+1);
			pNomTmp = achMnemoEqTmp;
			for(y=0;y<strlen(achMnemoEqTmp);y++)
			{
				// si separtateur de nom long
				if(pNomTmp[0] == ':')
				{
					break;
				}
				else
				{
					pNomTmp++;
				}
			}
			// nouveau nom Eq
			strcpy(psTabDonnees[pulIndMem[i]].aucName, achNewMnemo);
			// ancien nom donnee
			strcat(psTabDonnees[pulIndMem[i]].aucName,pNomTmp);
    		fwrite(&psTabDonnees[pulIndMem[i]],sizeof(_DEVIO_ID),1,pFic);
		}
		fclose(pFic);
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERROPENFLE;
	}

	if( psTabDonnees )
		free( psTabDonnees );
	if( pulIndMem )
		free( pulIndMem );

	return usErreur ;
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
void DevIODBDeleteTabMemDonnees()
{
	if (G_psTabDonnees)
	{
		free(G_psTabDonnees);
		G_psTabDonnees = NULL;
		G_ulNbDonnees = 0;
	}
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
USHORT DevIODBVerifFormule(LPSTR pszFormule)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CMPINIT		sCmpInit;
	PCHAR		pszPseudoCode;
	PCHAR		pszErreur;
	HINSTANCE		hHandle = NULL;
	BOOL	bRetour;

	sCmpInit.pCmpFctGetIdSymb		= FindID ;
	sCmpInit.pCmpFctDeclareVar		= NULL;


	hHandle = GetModuleHandle("deviocompilateur");
	if(hHandle)
	{
		// libere la librairie
		bRetour = FreeLibrary(hHandle);
		hHandle = LoadLibrary("deviocompilateur");
	}

	usErreur  = CmpInstruction(sCmpInit, pszFormule, &pszPseudoCode, &pszErreur, NULL);

	return usErreur ;
}


USHORT FindID (PSZ pszSymbole, _PDEVIO_ID psId)
{
	ULONG	ulInd;
	BOOL	bTrouve = FALSE;
	USHORT	usRet = DEVIO_NO_OK;
	BOOL	bNomLong = FALSE;
	BOOL	bNomLongTableau = FALSE;
	PCHAR	pchTmp;
	USHORT	i;

	// securite 
	if (G_psTabDonnees)
	{
		// si CAR_SEPARATEUR_NOMLONG alors nom long sinon nom court
		for(ulInd = 0 ; ulInd <strlen(pszSymbole); ulInd++)
		{
			if(pszSymbole[ulInd] == DEVIO_LONG_NAME_SEPARATION_CHAR)
			{
				bNomLong = TRUE;
				break;
			}
		}


		// On parcour la liste des variables
		for (ulInd=0; (ulInd< G_ulNbDonnees) && !bTrouve; ulInd++)
		{
			// si nom long
			if(bNomLong)
			{
				if(!stricmp(pszSymbole, (PCHAR)G_psTabDonnees[ulInd].aucName  ))
				{
					bTrouve = TRUE;
				}
			}
			else
			{
				// rechercher le nom court (sans le nom eq) dans le tableau 
				pchTmp = G_psTabDonnees[ulInd].aucName;
				bNomLongTableau = FALSE;
				for(i = 0 ; i <strlen(G_psTabDonnees[ulInd].aucName) && !bNomLongTableau; i++)
				{
					if(G_psTabDonnees[ulInd].aucName[i] == DEVIO_LONG_NAME_SEPARATION_CHAR)
					{
						// c'est bien un nom long stocker dans le tableau
						bNomLongTableau = TRUE;
						
						// a ce niveau pchTmp pointe sur le nom court
						pchTmp++;
					}
					else
					{
						pchTmp++;
					}
				}
				// si c'est un nom long dans le tableau
				if(bNomLongTableau)
				{
					if(!stricmp(pszSymbole, (PCHAR)pchTmp ))
					{
						bTrouve = TRUE;
					}
				}
				else
				{
					if(!stricmp(pszSymbole, (PCHAR)G_psTabDonnees[ulInd].aucName ))
					{
						bTrouve = TRUE;
					}
				}
			}
			// si nom trouve
			if(bTrouve)
			{
				strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
				psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
				psId->usObjectNumber = G_psTabDonnees[ulInd].usObjectNumber;
				psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;

				if ((G_ulNbLienDonneesAlloue  % 10) == 0)
				{
					G_ulNbLienDonneesAlloue = G_ulNbLienDonneesAlloue +10;
					// Réallouer de la memoire
					G_psTabLienDonnees= (_PDEVIO_ID)realloc(G_psTabLienDonnees, 
						((G_ulNbLienDonneesAlloue )*sizeof(_DEVIO_ID)));
				}
				
				if(G_psTabLienDonnees)
				{
					G_psTabLienDonnees[G_ulNbLienDonnees].hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
					G_psTabLienDonnees[G_ulNbLienDonnees].usObjectNumber = G_psTabDonnees[ulInd].usObjectNumber;
					G_psTabLienDonnees[G_ulNbLienDonnees].usObjectType = G_psTabDonnees[ulInd].usObjectType;

					G_ulNbLienDonnees++;

					usRet = DEVIO_OK;
					bTrouve = TRUE;
				}
			}
		}
	}
	return usRet;
}

USHORT CreateEqLink(PCHAR pchNomVar)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CHAR	achFichier[MAX_PATH];
	FILE    *pFic ;
	_DEVIO_OBJECT_LINK2 sLnk;
	BOOL	bTrouve = FALSE;
	ULONG	ulIndDesti, ulInd;

	// on recherche l'indice du desti
	for (ulInd=0; (ulInd< G_ulNbDonnees) && !bTrouve; ulInd++)
	{
		if(!strcmp(pchNomVar, (PCHAR)G_psTabDonnees[ulInd].aucName  ))
		{
			ulIndDesti = ulInd;
			bTrouve = TRUE;
		}
	}

	// RAZ data
	memset(&sLnk,0,sizeof(sLnk));

	// contruction du chemin complet du fichier var chrono
	sprintf(achFichier,"%s\\%s",G_achPathDB, DEVIO_DB_FILE_EQLINK);

	// ouverture du fichier 
	pFic = fopen(achFichier, "a+b");

	// si ouverture OK 
	if (pFic != NULL)
	{
		// pour tous les entites source
		for (ulInd=0; ulInd< G_ulNbLienDonnees; ulInd++)
		{
			// handle source
			sLnk.hOriginObjectHandle = G_psTabLienDonnees[ulInd].hObjectHandle;

			// Number Source
			sLnk.usOriginObjectNumber = G_psTabLienDonnees[ulInd].usObjectNumber;

			// Type Source
			sLnk.usOriginObjectType = G_psTabLienDonnees[ulInd].usObjectType;

			//handle desti
			sLnk.hDestinationObjectHandle = G_psTabDonnees[ulIndDesti].hObjectHandle;

			// Number Desti
			sLnk.usDestinationObjectNumber = G_psTabDonnees[ulIndDesti].usObjectNumber ;

			// Type Desti
			sLnk.usDestinationObjectType  = G_psTabDonnees[ulIndDesti].usObjectType ;

			fwrite(&sLnk,sizeof(sLnk),1,pFic);
		}

		// liberation mem
		if(G_psTabLienDonnees)
		{
			free(G_psTabLienDonnees);
			G_ulNbLienDonnees =0;
			G_psTabLienDonnees = NULL;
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
USHORT DevIODBCreateVarFicPseudo(LPSTR pszNomVar, 
											 LPSTR pszEquation1,
											 LPSTR pszEquation2,
											 LPSTR pszCheminFic,
											 BOOL	bDeuxEquations)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CMPINIT		sCmpInit;
	PCHAR		pszBuffer1;
	PCHAR		pszErreur;
	CHAR		achFicPseudo[MAX_PATH];
	CHAR		achFic[MAX_PATH];
	FILE    *pFic ;
	INT	i;

	sCmpInit.pCmpFctGetIdSymb		= FindID ;
	sCmpInit.pCmpFctDeclareVar		= NULL;


	strcpy(achFic,(PCHAR)pszNomVar);
	for(i=0;i<(INT)strlen(achFic); i++)
	{
		if(achFic[i] == DEVIO_LONG_NAME_SEPARATION_CHAR)
		{
			achFic[i] = CAR_SEPARATEUR_NOMLONG_FICHIER;
		}
	}

	// securite 
	if (!(strcmp(pszEquation1, CHAINE_VIDE) == 0))
	{
		// alloc de 10 elts pour tableau de lien equation
		G_ulNbLienDonneesAlloue = 10; 
		G_ulNbLienDonnees =0;
		G_psTabLienDonnees = (_PDEVIO_ID)malloc (G_ulNbLienDonneesAlloue* sizeof (_DEVIO_ID));

		usErreur  = CmpInstruction(sCmpInit, pszEquation1, &pszBuffer1, &pszErreur, NULL);

		if(!usErreur)
		{
			// creation du fichier lien equation
			usErreur = CreateEqLink(pszNomVar);

			// si pas d'erreur
			if(!usErreur)
			{
				if (bDeuxEquations)
				{
					// ouvrir le fichier
					sprintf(achFicPseudo, "%s\\%s_1.%s", pszCheminFic, achFic, DEVIO_FILE_PSEUDO_EXT);

					pFic = fopen(achFicPseudo, "w");

					// si ouverture OK
					if (pFic != NULL)
					{
						// copie le pseudo de l'equation de demarrage et d'arret
						fprintf(pFic,"%s\n", pszBuffer1);
						fprintf(pFic,"%s\n", pszEquation1);
						fclose(pFic);
					}
					else
					{
						usErreur = DEVIO_RETOUR_ERROPENFLE;
					}
				}
				else
				{
					// ouvrir le fichier
					sprintf(achFicPseudo, "%s\\%s.%s", pszCheminFic, achFic, DEVIO_FILE_PSEUDO_EXT);

					pFic = fopen(achFicPseudo, "w");

					// si ouverture OK
					if (pFic != NULL)
					{
						// copie le pseudo de l'equation de demarrage et d'arret
						fprintf(pFic,"%s\n",pszBuffer1);
						fprintf(pFic,"%s\n",pszEquation1);
						fclose(pFic);
					}
					else
					{
						usErreur = DEVIO_RETOUR_ERROPENFLE;
					}
				}
			}
		}
		else
		{
			// ouvrir le fichier
			sprintf(achFicPseudo, "%s\\%s%s", pszCheminFic, achFic, DEVIO_FILE_LOG_EXT);

			pFic = fopen(achFicPseudo, "w");

			// si ouverture OK
			if (pFic != NULL)
			{
				// copie le pseudo de l'equation de demarrage et d'arret
				fprintf(pFic,"%s\n",pszErreur);
				fclose(pFic);
			}
		}

		if( G_psTabLienDonnees )
		{
			free( G_psTabLienDonnees );
			G_ulNbLienDonnees = 0;
		}

	}

	// securite 
	if (!(strcmp(pszEquation2, CHAINE_VIDE) == 0))
	{
		// alloc de 10 elts pour tableau de lien equation
		G_ulNbLienDonneesAlloue = 10; 
		G_ulNbLienDonnees =0;
		G_psTabLienDonnees = (_PDEVIO_ID)malloc (G_ulNbLienDonneesAlloue* sizeof (_DEVIO_ID));

		usErreur  = CmpInstruction(sCmpInit, pszEquation2, &pszBuffer1, &pszErreur, NULL);

		if(!usErreur)
		{
			// creation du fichier lien equation
			usErreur = CreateEqLink(pszNomVar);

			// si pas d'erreur
			if(!usErreur)
			{
				if (bDeuxEquations)
				{
					// ouvrir le fichier
					sprintf(achFicPseudo, "%s\\%s_2.%s", pszCheminFic, achFic, DEVIO_FILE_PSEUDO_EXT);

					pFic = fopen(achFicPseudo, "w");

					// si ouverture OK
					if (pFic != NULL)
					{
						// copie le pseudo de l'equation de demarrage et d'arret
						fprintf(pFic,"%s\n", pszBuffer1);
						fprintf(pFic,"%s\n", pszEquation2);
						fclose(pFic);
					}
					else
					{
						usErreur = DEVIO_RETOUR_ERROPENFLE;
					}
				}
				else
				{
					// ouvrir le fichier
					sprintf(achFicPseudo, "%s\\%s.%s", pszCheminFic, achFic, DEVIO_FILE_PSEUDO_EXT);

					pFic = fopen(achFicPseudo, "w");

					// si ouverture OK
					if (pFic != NULL)
					{
						// copie le pseudo de l'equation de demarrage et d'arret
						fprintf(pFic,"%s\n",pszBuffer1);
						fprintf(pFic,"%s\n", pszEquation2);
						fclose(pFic);
					}
					else
					{
						usErreur = DEVIO_RETOUR_ERROPENFLE;
					}
				}
			}
		}
		else
		{
			// ouvrir le fichier
			sprintf(achFicPseudo, "%s\\%s%s", pszCheminFic, achFic, DEVIO_FILE_LOG_EXT);

			pFic = fopen(achFicPseudo, "w");

			// si ouverture OK
			if (pFic != NULL)
			{
				// copie le pseudo de l'equation de demarrage et d'arret
				fprintf(pFic,"%s\n",pszErreur);
				fclose(pFic);
			}
		}

		if( G_psTabLienDonnees )
		{
			free( G_psTabLienDonnees );
			G_ulNbLienDonnees = 0;
		}

	}
return usErreur ;
}


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : DevIODBCreateScriptPseudo						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Création du fichier psudo du script passé en param		*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : Le chemin du fichier script						*
 *																			* 
 ****F1**********************************************************************/
// Fct
USHORT DevIODBCreateScriptPseudo(LPSTR pszNomFicScript)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	CMPINIT		sCmpInit;

	sCmpInit.pCmpFctGetIdSymb		= FindID ;
	sCmpInit.pCmpFctDeclareVar		= NULL;

	// securite 
	if (!(strcmp(pszNomFicScript, CHAINE_VIDE) == 0))
	{
		usErreur  = CmpProgram(sCmpInit,pszNomFicScript);
	}
return usErreur ;
}
// Appel VB
USHORT __stdcall DevIODBVBCreateScriptPseudo(LPSTR pszNomFicScript)
{
	__try
	{
		return (DevIODBCreateScriptPseudo( pszNomFicScript));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
DEVIODB USHORT DevIODBCCreateScriptPseudo(LPSTR pszNomFicScript)
{
	return (DevIODBCreateScriptPseudo(pszNomFicScript));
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
USHORT DevIODBGetVersion(int *piVersion) 
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_DEVIO_VERSION stDevIOVersion;
	
	DevIOGetVersion(&stDevIOVersion);
	*piVersion = stDevIOVersion.usVersion ;

	return usErreur ;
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
USHORT DevIODBGetRevision(int *piRevision) 
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_DEVIO_VERSION stDevIORevision;
	
	DevIOGetVersion(&stDevIORevision);
	*piRevision = stDevIORevision.usRevision ;

	return usErreur ;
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
USHORT DevIODBGetIDAPI(LPSTR pszID, LPSTR pszPack) 
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	_DEVIO_VERSION stDevIORevision;
	
	DevIOGetVersion(&stDevIORevision);
	strcpy(pszID,stDevIORevision.achId);
	strcpy (pszPack, stDevIORevision.achPackNumber);

	return usErreur ;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT DevioDBRecoveryHistorical( PS_RECOVERY psRecovery, PS_FILE_RECOVERY psFileDvo, PS_FILE_RECOVERY psFileSave )
{
USHORT usError = DEVIO_OK;
ULONG ulIndexDvo, ulIndexSave;
USHORT usEquipmentDvo, usEquipmentSave;
_PDEVIO_HISTORICAL_DATA pStructDvo, pStructSave;

	pStructDvo = (_PDEVIO_HISTORICAL_DATA)psFileDvo->pStruct;
	pStructSave = (_PDEVIO_HISTORICAL_DATA)psFileSave->pStruct;

	for( ulIndexDvo = 0; ulIndexDvo < psFileDvo->ulRecords; ulIndexDvo++ )
	{
		usEquipmentDvo = pStructDvo[ulIndexDvo].sHeaderIO.usEquipmentNumber;

		// pas de controle sur cet indice car coherent

		for( ulIndexSave = 0; ulIndexSave < psFileSave->ulRecords; ulIndexSave++ )
		{
			usEquipmentSave = pStructSave[ulIndexSave].sHeaderIO.usEquipmentNumber;
			
			// controle indice
			if( usEquipmentSave < psRecovery->ulEquipmentSave )
			{
				// si identite entre nom, adresse et equipement
				if(( strcmp( psRecovery->pEquipmentDvo[usEquipmentDvo].sHeader.aucName, psRecovery->pEquipmentSave[usEquipmentSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeader.aucName, pStructSave[ulIndexSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeaderIO.aucAddress, pStructSave[ulIndexSave].sHeaderIO.aucAddress ) == 0 ))
				{
					strncpy( pStructDvo[ulIndexDvo].sHistoAttributs.achIEContext,
							 pStructSave[ulIndexSave].sHistoAttributs.achIEContext,
							 DEVIO_LEN_PARAMETERS );
					pStructDvo[ulIndexDvo].sHeader.sTime = pStructSave[ulIndexSave].sHeader.sTime;
					break;
				}
			}
		}
	}

	
return( usError );
}


USHORT DevioDBRecoveryData( PS_RECOVERY psRecovery, PS_FILE_RECOVERY psFileDvo, PS_FILE_RECOVERY psFileSave )
{
USHORT usError = DEVIO_OK;
ULONG ulIndexDvo, ulIndexSave;
USHORT usEquipmentDvo, usEquipmentSave;
_PDEVIO_DATA pStructDvo, pStructSave;

	pStructDvo = (_PDEVIO_DATA)psFileDvo->pStruct;
	pStructSave = (_PDEVIO_DATA)psFileSave->pStruct;

	for( ulIndexDvo = 0; ulIndexDvo < psFileDvo->ulRecords; ulIndexDvo++ )
	{
		usEquipmentDvo = pStructDvo[ulIndexDvo].sHeaderIO.usEquipmentNumber;

		// pas de controle sur cet indice car coherent

		for( ulIndexSave = 0; ulIndexSave < psFileSave->ulRecords; ulIndexSave++ )
		{
			usEquipmentSave = pStructSave[ulIndexSave].sHeaderIO.usEquipmentNumber;
			
			// controle indice
			if( usEquipmentSave < psRecovery->ulEquipmentSave )
			{
				// si identite entre nom, adresse et equipement
				if(( strcmp( psRecovery->pEquipmentDvo[usEquipmentDvo].sHeader.aucName, psRecovery->pEquipmentSave[usEquipmentSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeader.aucName, pStructSave[ulIndexSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeaderIO.aucAddress, pStructSave[ulIndexSave].sHeaderIO.aucAddress ) == 0 ))
				{
					pStructDvo[ulIndexDvo].sElectricalValue = pStructSave[ulIndexSave].sElectricalValue;
					pStructDvo[ulIndexDvo].sPhysicalValue = pStructSave[ulIndexSave].sPhysicalValue;
					pStructDvo[ulIndexDvo].sHeader.sTime = pStructSave[ulIndexSave].sHeader.sTime;
					break;
				}
			}
		}
	}

	
return( usError );
}


USHORT DevioDBRecoveryDatetime( PS_RECOVERY psRecovery, PS_FILE_RECOVERY psFileDvo, PS_FILE_RECOVERY psFileSave )
{
USHORT usError = DEVIO_OK;
ULONG ulIndexDvo, ulIndexSave;
USHORT usEquipmentDvo, usEquipmentSave;
_PDEVIO_DAY_TIME_DATA pStructDvo, pStructSave;

	pStructDvo = (_PDEVIO_DAY_TIME_DATA)psFileDvo->pStruct;
	pStructSave = (_PDEVIO_DAY_TIME_DATA)psFileSave->pStruct;

	for( ulIndexDvo = 0; ulIndexDvo < psFileDvo->ulRecords; ulIndexDvo++ )
	{
		usEquipmentDvo = pStructDvo[ulIndexDvo].sHeaderIO.usEquipmentNumber;

		// pas de controle sur cet indice car coherent

		for( ulIndexSave = 0; ulIndexSave < psFileSave->ulRecords; ulIndexSave++ )
		{
			usEquipmentSave = pStructSave[ulIndexSave].sHeaderIO.usEquipmentNumber;
			
			// controle indice
			if( usEquipmentSave < psRecovery->ulEquipmentSave )
			{
				// si identite entre nom, adresse et equipement
				if(( strcmp( psRecovery->pEquipmentDvo[usEquipmentDvo].sHeader.aucName, psRecovery->pEquipmentSave[usEquipmentSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeader.aucName, pStructSave[ulIndexSave].sHeader.aucName ) == 0 )
				&& ( strcmp( pStructDvo[ulIndexDvo].sHeaderIO.aucAddress, pStructSave[ulIndexSave].sHeaderIO.aucAddress ) == 0 ))
				{
					pStructDvo[ulIndexDvo].sDayTime = pStructSave[ulIndexSave].sDayTime;
					pStructDvo[ulIndexDvo].sHeader.sTime = pStructSave[ulIndexSave].sHeader.sTime;
					break;
				}
			}
		}
	}

	
return( usError );
}


BOOL DevioDBRecoveryRead( PS_RECOVERY psRecovery, PS_FILE_RECOVERY psFileRecovery, PCHAR pchFolder )
{
BOOL bReturn = FALSE;
USHORT usFileno;
struct stat	StatFile;

	sprintf( psFileRecovery->achFile, "%s%s%s", G_achPathDB, pchFolder, psRecovery->achFileName );

	psFileRecovery->pFile = fopen( psFileRecovery->achFile, "rb" );
	if( psFileRecovery->pFile )
	{
		usFileno = fileno( psFileRecovery->pFile );
		fstat( usFileno, &StatFile );
		psFileRecovery->ulFileSize = StatFile.st_size;

		if( psFileRecovery->ulFileSize )
		{
			psFileRecovery->ulRecords = psFileRecovery->ulFileSize / psRecovery->usSizeofStruct;
			if( psFileRecovery->ulRecords )
			{
				psFileRecovery->pStruct = MemAlloc( psFileRecovery->ulFileSize );
				if( psFileRecovery->pStruct )
				{
					fread( psFileRecovery->pStruct, psRecovery->usSizeofStruct, psFileRecovery->ulRecords, psFileRecovery->pFile );
					bReturn = TRUE;
				}
			}
		}

		fclose( psFileRecovery->pFile );
	}

return( bReturn );
}

USHORT DevioDBRecovery( PS_RECOVERY psRecovery, USHORT usType )
{
USHORT usError = DEVIO_RETOUR_OK;
S_FILE_RECOVERY sFileDvo, sFileSave;
FILE* pFile = NULL;

	psRecovery->usType = usType;

	switch( psRecovery->usType )
	{
	case DEVIO_DATA_HISTORICAL:
		strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_HISTORICAL );
		psRecovery->usSizeofStruct = sizeof( _DEVIO_HISTORICAL_DATA );
		break;

	case DEVIO_DATA_DAY_TIME:
		strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_DAY_TIME );
		psRecovery->usSizeofStruct = sizeof( _DEVIO_DAY_TIME_DATA );
		break;

	default:
		// donnees a priori
		psRecovery->usSizeofStruct = sizeof( _DEVIO_DATA );

		switch( psRecovery->usType )
		{
		case DEVIO_DATA_BOOL:		
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_BOOL );
			break;
		case DEVIO_DATA_BYTE:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_BYTE );
			break;
		case DEVIO_DATA_UCHAR:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_UCHAR );
			break;
		case DEVIO_DATA_CHAR:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_CHAR );
			break;
		case DEVIO_DATA_USHORT:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_USHORT );
			break;
		case DEVIO_DATA_SHORT:      
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_SHORT );
			break;
		case DEVIO_DATA_UINT:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_UINT );
			break;
		case DEVIO_DATA_INT:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_INT );
			break;
		case DEVIO_DATA_ULONG:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_ULONG );
			break;
		case DEVIO_DATA_LONG:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_LONG );
			break;
		case DEVIO_DATA_FLOAT:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_FLOAT );
			break;
		case DEVIO_DATA_DOUBLE:
			strcpy( psRecovery->achFileName, DEVIO_DB_FILE_DATA_DOUBLE );
			break;
		default:
			psRecovery->achFileName[0] = '\0';
			break;
		}
		break;
	}
	
	if( psRecovery->achFileName[0] )
	{
		memset( &sFileSave, 0, sizeof( S_FILE_RECOVERY ));

		if( DevioDBRecoveryRead( psRecovery, &sFileSave, "\\Index\\" ))
		{
			memset( &sFileDvo, 0, sizeof( S_FILE_RECOVERY ));

			if( DevioDBRecoveryRead( psRecovery, &sFileDvo, "\\" ))
			{
				switch( usType )
				{
				case DEVIO_DATA_HISTORICAL:
					DevioDBRecoveryHistorical( psRecovery, &sFileDvo, &sFileSave );
					break;
				case DEVIO_DATA_DAY_TIME:
					DevioDBRecoveryDatetime( psRecovery, &sFileDvo, &sFileSave );
					break;
				default:
					//donnees
					DevioDBRecoveryData( psRecovery, &sFileDvo, &sFileSave );
					break;
				}

				pFile = fopen( sFileDvo.achFile, "wb" );
				if( pFile )
				{
					fwrite( sFileDvo.pStruct, psRecovery->usSizeofStruct, sFileDvo.ulRecords, pFile );
					fclose( pFile );
				}

				MemFree( sFileDvo.pStruct );
			}
			
			MemFree( sFileSave.pStruct );
		}
	}

return( usError );
}

// Fct
USHORT DevioDBRecoveryIndexes() 
{
USHORT usError = DEVIO_RETOUR_OK;
S_RECOVERY sRecovery;
S_FILE_RECOVERY sFileDvo, sFileSave;
USHORT usType;

	memset( &sRecovery, 0, sizeof( S_RECOVERY ));
	strcpy( sRecovery.achFileName, DEVIO_DB_FILE_EQUIPMENT );
	sRecovery.usSizeofStruct = sizeof( _DEVIO_EQUIPMENT );
	sRecovery.usType = DEVIO_EQUIPMENT;

	memset( &sFileSave, 0, sizeof( S_FILE_RECOVERY ));

	if( DevioDBRecoveryRead( &sRecovery, &sFileSave, "\\Index\\" ))
	{
		sRecovery.pEquipmentSave = sFileSave.pStruct;

		// sauve nombre equipements pour controle
		sRecovery.ulEquipmentSave = sFileSave.ulRecords;

		memset( &sFileDvo, 0, sizeof( S_FILE_RECOVERY ));

		if( DevioDBRecoveryRead( &sRecovery, &sFileDvo, "\\" ))
		{
			sRecovery.pEquipmentDvo = sFileDvo.pStruct;

			// index des historiques
			DevioDBRecovery( &sRecovery, DEVIO_DATA_HISTORICAL );

			// valeurs des donnees
			for( usType = DEVIO_DATA_UNIT_MIN; usType <= DEVIO_DATA_UNIT_MAX; usType++ )
				DevioDBRecovery( &sRecovery, usType );
			
			// datation
			DevioDBRecovery( &sRecovery, DEVIO_DATA_DAY_TIME );

			MemFree( sFileDvo.pStruct );
		}
		
		MemFree( sFileSave.pStruct );
	}

return( usError );
}
// Appel VB
long __stdcall DevioDBVBRecoveryIndexes() 
{
	__try
	{
		return( DevioDBRecoveryIndexes() );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB long DevioDBCRecoveryIndexes()
{
	return( DevioDBRecoveryIndexes() );
}

// suppression des fichiers avant compilation partielle
USHORT DevioDBDeleteFilesPartial()
{
USHORT usError = DEVIO_RETOUR_OK;
CHAR achFile[MAX_PATH + 1];

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_HISTOLINK );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_OUTPUTLINK );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_INHIBITION );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_TRIGGER_CONNECTION );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_TRIGGER_READ );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_CONTEXTLINK );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_GROUPLINK );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_TASKLINK );
	DeleteFile( achFile );

	sprintf( achFile,"%s\\%s", G_achPathDB, DEVIO_DB_FILE_EQLINK );
	DeleteFile( achFile );

return( usError );
}
// Appel VB
long __stdcall DevioDBVBDeleteFilesPartial() 
{
	__try
	{
		return( DevioDBDeleteFilesPartial() );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ))
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIODB long DevioDBCDeleteFilesPartial()
{
	return( DevioDBDeleteFilesPartial() );
}
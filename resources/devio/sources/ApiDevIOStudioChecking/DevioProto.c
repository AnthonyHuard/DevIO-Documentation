/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIOPROTO		                        *
 *   Nom du Sous Module            :										*
 *   Nom du fichier                :										*
 *   Numero de version             : 0.00                                   *
 *   Date de derniere modification : 01/07/02                               *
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
 * | 01/07/02     |   0.00  |	BG	 | Creation                           | *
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


#define _DEVIOPROTO_

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <winbase.h> 

#include "DevIOCreateThread.h"
#include <devioproto.h>

// includes de l'application
#include "devioProtoInterf.h"

//----------------------------------------------------------------------------
//    FONCTION :
//       RechercheIndProto()
//
//    DESCRIPTION :
//		Recherche l'indice dans le tableau des protoX
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       BOOL : TRUE si trouve sinon FALSE
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
BOOL RechercheIndProto (PCHAR pszMnemo, PUSHORT pusInd)
{
	USHORT	usIndInterne = 0;
	BOOL	bTrouve = FALSE;

	while ((usIndInterne < MAX_PROTO) && (bTrouve == FALSE))
	{
		// securite
		if (stProtoX[usIndInterne].bUtilise == TRUE)
		{
			if ((strcmp(pszMnemo,stProtoX[usIndInterne].achNomProto) == 0))
			{
				bTrouve = TRUE;
				*pusInd = usIndInterne; 
			}
		}
		usIndInterne++;
	}
	return bTrouve;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOProtoChargementDLL						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Chargement dynamique de la dll proto concernee			*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszNomProtoDLL : Nom de la DLL Proto a charger    *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBChargementDLL(LPSTR pszNomProtoDLL)
{
	__try
	{
		return(DevIOProtoChargementDLL(pszNomProtoDLL));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCChargementDLL(LPSTR pszNomProtoDLL)
{
	return(DevIOProtoChargementDLL(pszNomProtoDLL));
}
// Fct
USHORT DevIOProtoChargementDLL(LPSTR pszNomProtoDLL)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	BOOL	bTrouve = FALSE;
	int i ;

	// recherche un emplacement libre
	for (i=0; (i<MAX_PROTO) && (bTrouve == FALSE); i++)
	{
		if (stProtoX[i].bUtilise == FALSE)
		{
			stProtoX[i].bUtilise = TRUE;
			strcpy(stProtoX[i].achNomProto , pszNomProtoDLL);
			bTrouve = TRUE;
		}
	}

	// si un emplacement a ete trouve
	if (bTrouve)
	{
		i = i-1;
		// charge la DLL du proto concerne
		stProtoX[i].hInstance = LoadLibrary (pszNomProtoDLL);

		if (!stProtoX[i].hInstance)
		{
			usErreur = DEVIO_RETOUR_ERRCHARGTDLL;
		}
		else
		{
			// affecte le pointeur sur la fct de verif des adresses
			if ((stProtoX[i].ProtoVerifAdr_Ptr =
				(USHORT (FAR *)(USHORT, PSZ))GetProcAddress(stProtoX[i].hInstance,VALIDE_ADDRESS))==0)
			{
				usErreur = DEVIO_RETOUR_ERRFCTVERIFADR;
			}
			// affecte le pointeur sur la fct de Version
			if ((stProtoX[i].ProtoVersion_Ptr =
				(LPSTR (FAR *)(void))GetProcAddress(stProtoX[i].hInstance,VERSION))==0)
			{
				usErreur = DEVIO_RETOUR_ERRFCTVERSION;
			}
			// affecte le pointeur sur la fct Help
			if ((stProtoX[i].ProtoHelp_Ptr =
				(LPSTR (FAR *)(USHORT))GetProcAddress(stProtoX[i].hInstance,HELP))==0)
			{
				usErreur = DEVIO_RETOUR_ERRFCTHELP;
			}
			// affecte le pointeur sur la fct Langue
			if ((stProtoX[i].ProtoLangue_Ptr =
				(void (FAR *)(USHORT))GetProcAddress(stProtoX[i].hInstance,LANGUE))==0)
			{
				usErreur = DEVIO_RETOUR_ERRFCTLANGUE;
			}
			// si une erreur est survenue lors du chgt des fcts
			// on decharge la DLL
			if (usErreur != DEVIO_RETOUR_OK)
			{
				FreeLibrary(stProtoX[i].hInstance );
			}
		}
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERRMAXPROTO;
	}

	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOProtoDechargementDLL						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Dechargement  de la dll proto concernee					*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszNomProtoDLL : Nom de la DLL Proto a decharger  *
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBDechargementDLL(LPSTR pszNomProtoDLL)
{
	__try
	{
		return(DevIOProtoDechargementDLL(pszNomProtoDLL));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCDechargementDLL(LPSTR pszNomProtoDLL)
{
	return(DevIOProtoDechargementDLL(pszNomProtoDLL));
}
// Fct
USHORT DevIOProtoDechargementDLL(LPSTR pszNomProtoDLL)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	USHORT	usInd;

	// retrouver l'indice du proto concerne
	if (RechercheIndProto(pszNomProtoDLL, &usInd))
	{
		// securite
		if (stProtoX[usInd].hInstance )
		{
			FreeLibrary(stProtoX[usInd].hInstance );
			stProtoX[usInd].bUtilise = FALSE;
		}
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERRINDNONTROUVE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOValideAddress							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Verifie si l'adresse est OK								*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszNomProtoDLL : Nom de la DLL Proto				*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBValideAddress(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAdr)
{
	__try
	{
		return(DevIOProtoValideAddress(pszNomProtoDLL, usType, pszAdr));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCValideAddress(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAdr)
{
	return(DevIOProtoValideAddress(pszNomProtoDLL, usType, pszAdr));
}
// Fct
USHORT DevIOProtoValideAddress(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAdr)
{
	USHORT	usErreur = DEVIO_RETOUR_OK;
	USHORT	usInd;

	// retrouver l'indice du proto concerne
	if (RechercheIndProto(pszNomProtoDLL, &usInd))
	{
		// securite
		if ((stProtoX[usInd].ProtoVerifAdr_Ptr != NULL ) && (stProtoX[usInd].bUtilise))
		{
			usErreur = (* stProtoX[usInd].ProtoVerifAdr_Ptr)(usType, pszAdr);
		}
	}
	else
	{
		usErreur = DEVIO_RETOUR_ERRINDNONTROUVE;
	}
	return usErreur ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOProtoHelp								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Donne un texte d'aide									*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszNomProtoDLL : Nom de la DLL Proto				*
 *						usType : Type d'entite								*
 *						pszAide : Chaine ou sera renseingé l'aide			*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBHelp(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAide)
{
	__try
	{
		return(DevIOProtoHelp(pszNomProtoDLL, usType, pszAide));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCHelp(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAide)
{
	return(DevIOProtoHelp(pszNomProtoDLL, usType, pszAide));
}
// Fct
USHORT DevIOProtoHelp(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAide)
{
	USHORT usErreur = DEVIO_RETOUR_OK;
	USHORT	usInd;
	LPSTR pchRetour = NULL;

	// retrouver l'indice du proto concerne
	if (RechercheIndProto(pszNomProtoDLL, &usInd))
	{
		// securite
		if ((stProtoX[usInd].ProtoHelp_Ptr != NULL ) && (stProtoX[usInd].bUtilise))
		{
			 pchRetour = (* stProtoX[usInd].ProtoHelp_Ptr)(usType);

			 if (pchRetour != NULL)
			 {
				 if ((strlen(pchRetour)) < MAX_LNG_MESS)
				 {
					 strcpy (pszAide, pchRetour );
				 }
				 else
				 {
					 pszAide[0] =0;
				 }
			 }
			 else
			 {
				 pszAide[0] = 0;
			 }
		}
		else
		{
			pszAide[0] = 0;
		}
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOProtoVersion								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Retourne la version du proto							*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel : pszNomProtoDLL : Nom de la DLL Proto				*
 *							pszVersion	: Version de la DLL					*
 *																			*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBVersion(LPSTR pszNomProtoDLL, LPSTR pszVersion)
{
	__try
	{
		return(DevIOProtoVersion(pszNomProtoDLL, pszVersion));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCVersion(LPSTR pszNomProtoDLL, LPSTR pszVersion)
{
	return(DevIOProtoVersion(pszNomProtoDLL, pszVersion));
}
// Fct
USHORT DevIOProtoVersion(LPSTR pszNomProtoDLL, LPSTR pszVersion)
{
	USHORT usErreur = DEVIO_RETOUR_OK;
	USHORT	usInd;
	LPSTR pchRetour = NULL;

	// retrouver l'indice du proto concerne
	if (RechercheIndProto(pszNomProtoDLL, &usInd))
	{
		// securite
		if ((stProtoX[usInd].ProtoVersion_Ptr != NULL ) && (stProtoX[usInd].bUtilise))
		{
			 pchRetour = (* stProtoX[usInd].ProtoVersion_Ptr)();

			 if (pchRetour != NULL)
			 {
				 if ((strlen(pchRetour)) < MAX_LNG_MESS)
				 {
					 strcpy (pszVersion, pchRetour );
				 }
				 else
				 {
					 pszVersion[0] =0;
				 }
			 }
			 else
			 {
				 pszVersion[0] = 0;
			 }
		}
		else
		{
			pszVersion[0] = 0;
		}
	}
	return usErreur ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIOPROTO									*
 *   Nom Fonction           : DevIOProtoLangue								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Permet de preciser a la DLL Proto la langue utilisée	*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *																			*
 *   Parametres d'appel : IDLangue											*
 *																			* 
 ****F1**********************************************************************/
// Appel VB
USHORT __stdcall DevIOProtoVBLangue(LPSTR pszNomProtoDLL, USHORT usIDLangue)
{
	__try
	{
		return(DevIOProtoLangue(pszNomProtoDLL,usIDLangue));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
// Appel C
DEVIOPROTO USHORT DevIOProtoCLangue(LPSTR pszNomProtoDLL,USHORT usIDLangue)
{
	return(DevIOProtoLangue(pszNomProtoDLL,usIDLangue));
}
// Fct
USHORT DevIOProtoLangue(LPSTR pszNomProtoDLL,USHORT usIDLangue)
{
	USHORT usErreur = DEVIO_RETOUR_OK;
	USHORT	usInd;

	// retrouver l'indice du proto concerne
	if (RechercheIndProto(pszNomProtoDLL, &usInd))
	{
		// securite
		if ((stProtoX[usInd].ProtoLangue_Ptr != NULL ) && (stProtoX[usInd].bUtilise))
		{
			 (* stProtoX[usInd].ProtoLangue_Ptr)(usIDLangue);

		}
	}
	return usErreur ;
}

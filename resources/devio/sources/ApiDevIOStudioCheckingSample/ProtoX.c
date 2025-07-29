/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : PROTOX			                        *
 *   Nom du Sous Module            :										*
 *   Nom du fichier                :										*
 *   Numero de version             : 0.00                                   *
 *   Date de derniere modification : 01/07/02                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *   Ce fichier contient un exemple de DLL Proto Pour DevioStudio			*		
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
///////////////////////////////////////////////////////////////////////////////
// Remarque tres importante les fcts suivants doivent obligatoirements etres //
// implementees pour que la DLL proto soit prise en compte par DevioStudio	 //
//	Fcts obligatoires : 
//	
//	USHORT ValideAddress(USHORT usType, LPSTR pszAdr);
//	LPSTR Help(USHORT	usType);
//	LPSTR  Version(void);
//	void Langue(USHORT usIDLangue);
///////////////////////////////////////////////////////////////////////////////

#define _PROTOX_

#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <winbase.h> 


// includes de l'application
#include "ProtoX.h"


/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : PROTOX										*
 *   Nom Fonction           : ProtoVerifAdr									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Verifie si l'adresse du proto est OK					*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - DEVIO_RETOUR_OK		: tout s'est bien passe							*
 *   - sinon   : une erreur est détectée									*
 *																			*
 *																			*
 *   Parametres d'appel :													*
 *				usType : Type de l'entite									*
 *				pszAdr : Chaine d'adresse									*
 *																			*
 *																			* 
 ****F1**********************************************************************/
PROTOX USHORT ValideAddress(USHORT usType, LPSTR pszAdr)
{
	USHORT usRetour = DEVIO_RETOUR_OK;
	USHORT usAdr =0;

	// suivant le type d'entite
	switch(usType)
	{
		case DEVIO_EQUIPMENT:
			usAdr = atoi(pszAdr);
			// Adresse autorise entre 0 et 255
			if ((usAdr >= 0) && (usAdr < 256))
			{
				usRetour = DEVIO_RETOUR_OK;
			}
			else
			{
				usRetour = DEVIO_RETOUR_ERRADR;
			}
			break;
		case DEVIO_BLOC:
			usAdr = atoi(pszAdr);
			// Adresse autorise entre 1 et 10
			if ((usAdr >= 1) && (usAdr < 11))
			{
				usRetour = DEVIO_RETOUR_OK;
			}
			else
			{
				usRetour = DEVIO_RETOUR_ERRADR;
			}
			break;
		case DEVIO_DATA_HISTORICAL:
			
			// Adresse contient HISTO
			if (strstr(pszAdr, "HISTO") != NULL)
			{
				usRetour = DEVIO_RETOUR_OK;
			}
			else
			{
				usRetour = DEVIO_RETOUR_ERRADR;
			}
			break;
		case DEVIO_DATA_FILE:
			
			// Adresse contient FICHIER
			if (strstr(pszAdr, "FICHIER") != NULL)
			{
				usRetour = DEVIO_RETOUR_OK;
			}
			else
			{
				usRetour = DEVIO_RETOUR_ERRADR;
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
			usAdr = atoi(pszAdr);
			// Adresse autorise entre 1 et 1000
			if ((usAdr >= 1) && (usAdr < 101))
			{
				usRetour = DEVIO_RETOUR_OK;
			}
			else
			{
				usRetour = DEVIO_RETOUR_ERRADR;
			}
			break;

			break;
		default:
			break;
	}
	return usRetour ;
}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : PROTOX										*
 *   Nom Fonction           : ProtoVersion									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Retourne la version du proto							*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - Chaine de la version													*
 *																			*
 *   Parametres d'appel :													*
 *																			*
 *																			* 
 ****F1**********************************************************************/
PROTOX LPSTR  Version(void)
{
	static CHAR achVersion[MAX_LNG_VERSION];
	// Tres Important le message ne doit pas depasser le MAX_LNG_VERSION
	LPSTR pszRetour = NULL;

	strcpy(achVersion, "Proto X Version 1.01");
	pszRetour = achVersion;
	return pszRetour;

}

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : PROTOX										*
 *   Nom Fonction           : Help											*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Aide													*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - LPSTR		: Message d'aide										*
 *																			*
 *																			*
 *   Parametres d'appel :													*
 *			USHORT usType
 *																			*
 *																			* 
 ****F1*********************************************************************/
PROTOX LPSTR Help(USHORT	usType)
{
	static CHAR achAide[MAX_LNG_MESS];
	// Tres Important le message ne doit pas depasser le MAX_LNG_MESS
	LPSTR pszRetour = NULL;

	// suivant le type d'entite
	switch(usType)
	{
		case DEVIO_EQUIPMENT:
			sprintf(achAide,"Adresse Equipement autorisées :\n\n de 0 à 255");
			break;
		case DEVIO_BLOC:
			sprintf(achAide,"Adresse Bloc autorisés :\n\n de 1 à 10");
			break;
		case DEVIO_DATA_HISTORICAL:
			sprintf(achAide,"Adresse Histo autorisés :\n\n Il faut que le m'adresse contienne le mot HISTO");			
			break;
		case DEVIO_DATA_FILE:
			sprintf(achAide,"Adresse Fichier autorisés :\n\n Il faut que le m'adresse contienne le mot FICHIER");						
			break;

		case DEVIO_DATA_BOOL:
			sprintf(achAide,"Adresse BOOL autorisés :\n\n de 1 à 100");			
			break;
		case DEVIO_DATA_BYTE:
			sprintf(achAide,"Adresse BYTE autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_UCHAR:
			sprintf(achAide,"Adresse UCHAR autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_CHAR:
			sprintf(achAide,"Adresse CHAR autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_USHORT:
			sprintf(achAide,"Adresse USHORT autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_SHORT:
			sprintf(achAide,"Adresse SHORT autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_UINT:
			sprintf(achAide,"Adresse UINT autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_INT:
			sprintf(achAide,"Adresse INT autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_ULONG:
			sprintf(achAide,"Adresse ULONG autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_LONG:
			sprintf(achAide,"Adresse LONG autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_FLOAT:
			sprintf(achAide,"Adresse FLOAT autorisés :\n\n de 1 à 100");			
			break;

		case DEVIO_DATA_DOUBLE:
			sprintf(achAide,"Adresse DOUBLE autorisés :\n\n de 1 à 100");			
			break;

		default:
			break;
	}
	pszRetour = achAide;
	return pszRetour ;
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : PROTOX										*
 *   Nom Fonction           : ProtoLangue									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Retourne la version du proto							*
 *																			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *																			*
 *   Parametres d'appel : IDLangue											*
 *																			*
 *																			* 
 ****F1**********************************************************************/
PROTOX void Langue(USHORT usIDLangue)
{
	// usIDLangue ID de la langue utilisé par DevioStudio
	// voir devioproto.h pour les valeur
	switch(usIDLangue)
	{
	case ID_FR:
		// Francais
		break;
	case ID_GB:
		// Anglais
		break;
	case ID_D:
		// Allemand
		break;
	case ID_I:
		// Italien
		break;
	case ID_SP:
		// Espagnol
		break;
	default:
		// inconnu
		break;
	}
}

BOOL WINAPI DllMain (HANDLE hInst, ULONG ul_reason_for_call, LPVOID lpReserved)
{

	return TRUE;
}


/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: DevIOIECarl							*
*	Nom du fichier					: DevIOCarl.c							*
*	Numero de version				: 1.00									*
*	Date de derniere modification	: XX/02/2005							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*	Protocole interface Base de données pour Carl							*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/02/2005   |   1.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <time.h>

#include <math.H>			// fonction utilitaire

//#include "nsecure.h"		// pour la licence


#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOCarl.h"		// entete du protocole



S_DEVIO_CARL_CONTEXT	sDevioContext;	// contexte



/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlGetDateTime							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	recuperation de la date/heure systeme									*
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
VOID DevIOCarlGetDateTime (PSZ pszDate, PSZ pszTime)
{
time_t		TimeT;
struct tm	*psDateTime;
CHAR		aucTemp[5];

	//init
	memset (pszDate, 0, LEN_DATE + 1);
	memset (pszTime, 0, LEN_TIME + 1);

	// get time as long integer
	time (&TimeT);
	// convert to local time
	psDateTime = localtime (&TimeT);


	// year
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_year + 1900); // débute à 1900
	strcat (pszDate, aucTemp);


	// month
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_mon + 1); // (compte de 0 à 11)

	//rajoute un 0 s'il n'y a qu'un seul chiffre
	if (strlen (aucTemp) == 1)
	{
		aucTemp[0] = '\0';
		sprintf (aucTemp, "0%0d", psDateTime->tm_mon + 1);
	}

	strcat (pszDate, aucTemp);


	// day
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_mday);

	//rajoute un 0 s'il n'y a qu'un seul chiffre
	if (strlen (aucTemp) == 1)
	{
		aucTemp[0] = '\0';
		sprintf (aucTemp, "0%0d", psDateTime->tm_mday);
	}
	strcat (pszDate, aucTemp);
				

	// hour
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_hour);

	//rajoute un 0 s'il n'y a qu'un seul chiffre
	if (strlen (aucTemp) == 1)
	{
		aucTemp[0] = '\0';
		sprintf (aucTemp, "0%0d", psDateTime->tm_hour);
	}

	strcat (pszTime, aucTemp);


	// minute
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_min);

	//rajoute un 0 s'il n'y a qu'un seul chiffre
	if (strlen (aucTemp) == 1)
	{
		aucTemp[0] = '\0';
		sprintf (aucTemp, "0%0d", psDateTime->tm_min);
	}
	
	strcat (pszTime, aucTemp);


	// second
	aucTemp[0] = '\0';
	sprintf (aucTemp, "%0d", psDateTime->tm_sec);

	//rajoute un 0 s'il n'y a qu'un seul chiffre
	if (strlen (aucTemp) == 1)
	{
		aucTemp[0] = '\0';
		sprintf (aucTemp, "0%0d", psDateTime->tm_sec);
	}
	
	strcat (pszTime, aucTemp);

}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlCheckData								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	verification de la configuration des donnees							*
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
USHORT DevioCarlCheckData (PDEVIO_SRV_WRITE psData, PSZ pszMnemo)
{
USHORT		usReturn = DEVIO_OK;
PCHAR		pcSearch;
UCHAR		ucPosition;
UCHAR		ucIndex;
UCHAR		aucMnemo[DEVIO_LEN_OBJECT_NAME + 1];


	// le chemin des fichiers ne peut pas etre vide !!
	if (sDevioContext.aucPathCarlFiles[0] != '\0')
	{
		// verification d'une alarme
		if (psData->sObject[0].usType == DEVIO_DATA_BOOL)
		{
			// mnemo attendu: DEF_ALARM_MNEMO + adresse
			memset (aucMnemo, 0, DEVIO_LEN_OBJECT_NAME + 1);
			strcpy (aucMnemo, DEF_ALARM_MNEMO);
			strcat (aucMnemo, psData->sObject[0].aucAddress);

			// comparaison
			for (ucIndex = 0; ucIndex < DEVIO_LEN_OBJECT_NAME; ucIndex++)
			{
				if (pszMnemo[ucIndex] != aucMnemo[ucIndex])
				{
					// sortie du for
					break;
				}
			}

			// impossible de controler le mnemo (a cause de DevioGetIdentity)
			ucIndex = DEVIO_LEN_OBJECT_NAME;

			if (ucIndex == DEVIO_LEN_OBJECT_NAME)
			{
				// si champ parametres non vide et champ adresse (par securite)
				if ((strlen (psData->sObject[0].aucParameters) > 0) && (strlen (psData->sObject[0].aucAddress) > 0))
				{
					// le champ parametre doit contenir un unique caractere separateur
					// (pas au debut ni au dela de la taille du matricule)
					pcSearch = strchr (psData->sObject[0].aucParameters, CH_SEP);

					if (pcSearch != NULL)
					{
						ucPosition = pcSearch - psData->sObject[0].aucParameters;

						if ((ucPosition > 0) && (ucPosition <= LEN_ALARM_MATRICULE))
						{
							// verifie s'il n'y en a pas un autre
							pcSearch = strchr (psData->sObject[0].aucParameters + ucPosition + 1, CH_SEP);

							// si pas d'autre separateur et existence du code de l'alarme 
							if (pcSearch == NULL)
							{
								// la taille du code alarme ne doit pas exceder LEN_ALARM_CODE char
								if (((strlen (psData->sObject[0].aucParameters) - ucPosition - 1) <= LEN_ALARM_CODE)
								&& (psData->sObject[0].aucParameters[ucPosition + 1] != '\0'))
								{
									// champ adresse : taille maxi: LEN_ALARM_POINT char
									// champ parametres: matricule (LEN_ALARM_MATRICULE char maxi) + separateur + code (LEN_ALARM_CODE char maxi)
									if ((psData->sObject[0].aucAddress[LEN_ALARM_POINT] != '\0')
									|| (psData->sObject[0].aucParameters[LEN_ALARM_MATRICULE + LEN_ALARM_CODE + 1] != '\0')
									)
									{
										usReturn = DEVIO_BAD_CONFIG;
										DevIOScreenMsg (DEVIO_SCR_RED, "\n\n ADDRESS OR PARAMETERS ERROR");
										DevIOScreenMsg (DEVIO_SCR_RED, "\n address    : %s", psData->sObject[0].aucAddress);
										DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
									}
								}
								else
								{
									usReturn = DEVIO_BAD_CONFIG;
									DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
									DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
								}
							}
							else
							{
								usReturn = DEVIO_BAD_CONFIG;
								DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
								DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
							}
						}
						else
						{
							usReturn = DEVIO_BAD_CONFIG;
							DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
							DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
						}
					}
					else
					{
						usReturn = DEVIO_BAD_CONFIG;
						DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
						DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
					}
				}
				else
				{
					usReturn = DEVIO_BAD_CONFIG;
					DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
					DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
				}
			}
			else
			{
				usReturn = DEVIO_BAD_CONFIG;
				DevIOScreenMsg (DEVIO_SCR_RED, "\n\n MNEMONIQUE ERROR");
				DevIOScreenMsg (DEVIO_SCR_RED, "\n mnemo : %s", pszMnemo);
			}
		}
		// verification d'une mesure
		else
		{
			if (psData->sObject[0].sValue.d <= MAX_MEASURE)
			{
				// mnemo attendu: DEF_MEASURE_MNEMO + adresse
				memset (aucMnemo, 0, DEVIO_LEN_OBJECT_NAME + 1);
				strcpy (aucMnemo, DEF_MEASURE_MNEMO);
				strcat (aucMnemo, psData->sObject[0].aucAddress);

				// comparaison
				for (ucIndex = 0; ucIndex < DEVIO_LEN_OBJECT_NAME; ucIndex++)
				{
					if (pszMnemo[ucIndex] != aucMnemo[ucIndex])
					{
						// sortie du for
						break;
					}
				}

				// impossible de controler le mnemo (a cause de DevioGetIdentity)
				ucIndex = DEVIO_LEN_OBJECT_NAME;

				if (ucIndex == DEVIO_LEN_OBJECT_NAME)
				{
					// si champ parametres non vide  et champ adresse (par securite)
					if ((strlen (psData->sObject[0].aucParameters) > 0) && (strlen (psData->sObject[0].aucAddress) > 0))
					{
						// champ adresse : taille maxi = LEN_MEASURE_POINT char
						// champ parametres: taille maxi = 4 char
						// 1er char: R ou D
						// 2emme char: separateur
						// 3eme et 4eme char: 0 ou 1
						if ((psData->sObject[0].aucAddress[LEN_MEASURE_POINT] != '\0')
						|| (psData->sObject[0].aucParameters[4] != '\0')
						|| ((psData->sObject[0].aucParameters[0] != CH_VALUE_MEASURE) && (psData->sObject[0].aucParameters[0] != CH_VARIATION_MEASURE))
						|| (psData->sObject[0].aucParameters[1] != CH_SEP)
						|| ((psData->sObject[0].aucParameters[2] != '0') && (psData->sObject[0].aucParameters[2] != '1'))
						|| ((psData->sObject[0].aucParameters[3] != '0') && (psData->sObject[0].aucParameters[3] != '1'))
						)
						{
							usReturn = DEVIO_BAD_CONFIG;
							DevIOScreenMsg (DEVIO_SCR_RED, "\n\n ADDRESS OR PARAMETERS ERROR");
							DevIOScreenMsg (DEVIO_SCR_RED, "\n address    : %s", psData->sObject[0].aucAddress);
							DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
						}
					}
					else
					{
						usReturn = DEVIO_BAD_CONFIG;
						DevIOScreenMsg (DEVIO_SCR_RED, "\n\n PARAMETERS ERROR");
						DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
					}
				}
				else
				{
					usReturn = DEVIO_BAD_CONFIG;
					DevIOScreenMsg (DEVIO_SCR_RED, "\n\n MNEMONIQUE ERROR");
					DevIOScreenMsg (DEVIO_SCR_RED, "\n mnemo : %s", pszMnemo);
				}
			}
			else
			{
				usReturn = DEVIO_BAD_CONFIG;
				DevIOScreenMsg (DEVIO_SCR_RED, "\n\n MEASURE OVERFLOW");
				DevIOScreenMsg (DEVIO_SCR_RED, "\n value : %.9f", psData->sObject[0].sValue.d);
			}
		}
	}
	else
	{
		usReturn = DEVIO_BAD_CONFIG;
		DevIOScreenMsg (DEVIO_SCR_RED, "\n\n EQUIPMENT ERROR");
		DevIOScreenMsg (DEVIO_SCR_RED, "\n path : %s", sDevioContext.aucPathCarlFiles);
	}

	return (usReturn);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlCheckFile								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	tentative d'ouverture d'un fichier CARL									*
*	creation de ce fichier si inexistant + ecriture	d'informations			*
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
USHORT DevioCarlCheckFile (PSZ pszFileName, PSZ pszExtensionFile, PSZ pszText)
{
BOOL	usReturn = DEVIO_OK;
UCHAR	aucFile[MAX_PATH + 1];
FILE	*pFile;

	memset (aucFile, 0, MAX_PATH + 1);
	sprintf (aucFile, "%s\\%s%s", sDevioContext.aucPathCarlFiles, pszFileName, pszExtensionFile);
				
	// tentative d'ouverture du fichier sans effacement
	pFile = fopen (aucFile, "r");

	if (pFile == 0)
	{
		// le fichier n'existe pas: ouverture pour creation et ecriture "fiche description"
		pFile = fopen (aucFile, "at");
		if (pFile)
		{
			fprintf (pFile, "%s", pszText);
			fclose (pFile);
			DevIOScreenMsg (DEVIO_SCR_BLUE, "\n File creation OK: %s%s", pszFileName, pszExtensionFile);
		}
		else
		{
			usReturn = DEVIO_BAD_PARAMETERS;
			DevIOScreenMsg (DEVIO_SCR_RED, "\n File creation failure: \n\t %s", aucFile);
		}
	}
	else
	{
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n File exists: %s%s", pszFileName, pszExtensionFile);
	}

	return (usReturn);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlBufferComplete						*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	complete une partie de buffer non utilisee par un caractere				*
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
VOID DevioCarlBufferComplete (PUCHAR pucBuffer, UCHAR ucStart, UCHAR ucEnd)
{
UCHAR ucIndex;

	for (ucIndex = ucStart; ucIndex < ucEnd; ucIndex++)
	{
		pucBuffer[ucIndex] = CH_EMPTY_BUFFER;
	}
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlGetValue								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	Ajustement d'une valeur reelle: les mesures sont sur 21 caracteres		*
*	18 chiffres possibles dont 9 decimales									*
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
VOID DevioCarlGetValue (DOUBLE dValue, PSZ pszValue)
{
UCHAR	ucLength;
UCHAR	ucIndex;


	// recup de 9 decimales (LEN_DECIMAL_PART)
	sprintf (pszValue, "%.9f",dValue);
	ucLength = strlen (pszValue);

	// enleve les 0 inutiles en partant de la fin
	for (ucIndex = 1; ucIndex <= LEN_DECIMAL_PART + 1; ucIndex++)
	{
		if (ucIndex == LEN_DECIMAL_PART + 1)
		{
			// si arrive ici, il n'y avait que des 0 apres la virgule, donc enleve la virgule
			pszValue[ucLength - ucIndex] = '\0';
		}
		else
		{
			if (pszValue[ucLength - ucIndex] == '0')
			{
				pszValue[ucLength - ucIndex] = '\0';
			}
			else
			{
				//sortie du for, il n'y a plus de 0
				break;
			}
		}
	}

}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlWrite									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	ecriture de donnees (compteurs/alarmes) dans les fichiers Carl			*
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
USHORT DevioCarlWrite (PDEVIO_SRV_WRITE psData)
{
USHORT		usErreur = DEVIO_OK;
FILE		*pFile;
FILE		*pFileRes;
UCHAR		aucDate[LEN_DATE + 1];
UCHAR		aucTime[LEN_TIME + 1];
UCHAR		aucFile[MAX_PATH + 1];
UCHAR		aucFileRes[MAX_PATH + 1];
UCHAR		aucBufferRes[LEN_BUFFER_RES + LEN_BUFFER_RES_APPLICATION + 1];
UCHAR		aucBufferAlarm[LEN_BUFFER_ALARM + 1];
UCHAR		aucBufferMeasure[LEN_BUFFER_MEASURE + 1];
BOOL		bStopResCheck = FALSE;
PCHAR		pcSearch;
UCHAR		ucPosition;
UCHAR		aucMeasure[max (LEN_MEASURE_VALUE, LEN_MEASURE_VARIATION) + 1];
//PSZ			pszMeasure;
USHORT		usIndex;
_DEVIO_ID	sDevioID;


	// initialisation des statuts en retour
	psData->sHeader.sStatus.usEquipment = DEVIO_OK;
	psData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	psData->sObject[0].usState = DEVIO_OK;

	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n");
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Write data <%s>", sDevioContext.aucInternalName);	
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Layer       : <%s> ", psData->sHeader.aucChannelInterface);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Acces       : <%s> ", DevIOAcces2Text(psData->sHeader.usAcces));
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n ClientRid   : <%u> ", psData->sHeader.usClientRid);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Passport    : <%s> ", psData->sHeader.sPassport.sId.aucName);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Equipement  : <%s> ", psData->aucEquipmentAddress );
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Bloc        : <%s> ", psData->aucBlocAddress );
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n             : <%s> ", DevIOIoType2Text(psData->usBlocTypeIO) );
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Data Number : <%u> ", psData->usNumberOfData);

	for (usIndex = 0; usIndex < psData->usNumberOfData; usIndex++)
	{
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Object %05u  :  <%s> ", usIndex,psData->sObject[usIndex].aucAddress );
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n  I/O Type    :  <%s> ", DevIOIoType2Text(psData->sObject[usIndex].usTypeIO) );
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n  Object Type :  <%s> ", DevIOObjectType2Text(psData->sObject[usIndex].usType) );
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n  Last State  :  <%s> ", DevIOState2Text(psData->sObject[usIndex].usState) );
		DevIOScreenMsg (DEVIO_SCR_BLUE, "\n  Last Value  :  <%s> ",
						DevIOValue2Text (psData->sObject[usIndex].usType, psData->sObject[usIndex].sValue));


		// si c'est un compteur ou une alarme
		if ((psData->sObject[0].usType == DEVIO_DATA_BOOL) || (psData->sObject[0].usType == DEVIO_DATA_DOUBLE))
		{
			// si nécessité d'écrire:
			// valeur compteur non nulle ou alarme générée (booleen = 1)
			if (((psData->sObject[0].usType == DEVIO_DATA_BOOL) && (psData->sObject[0].sValue.b == 1))
			|| ((psData->sObject[0].usType == DEVIO_DATA_DOUBLE) && (psData->sObject[0].sValue.d != 0)))
			{
				// recup du mnemo
				memset (&sDevioID, 0, sizeof(_DEVIO_ID));
				//DevIOGetIdentity (NULL, psData->sObject[0].hHandle, &sDevioID);

				if (DevioCarlCheckData (psData, sDevioID.aucName) == DEVIO_OK)
				{
					// recup de la date
					memset (aucDate, 0, LEN_DATE + 1);
					memset (aucTime, 0, LEN_TIME + 1);
					DevIOCarlGetDateTime (aucDate, aucTime);

					// fichiers utilises
					memset (aucFile, 0, MAX_PATH + 1);
					memset (aucFileRes, 0, MAX_PATH + 1);

					// cas d'une alarme
					if (psData->sObject[0].usType == DEVIO_DATA_BOOL)
					{
						sprintf (aucFile, "%s\\%s%s", sDevioContext.aucPathCarlFiles, ALARM_FILE, ASCII_EXTENSION);
						sprintf (aucFileRes, "%s\\%s%s", sDevioContext.aucPathCarlFiles, ALARM_FILE, RES_EXTENSION);
					}
					// cas d'un compteur
					else 
					{
						sprintf (aucFile, "%s\\%s%s", sDevioContext.aucPathCarlFiles, MEASURE_FILE, ASCII_EXTENSION);
						sprintf (aucFileRes, "%s\\%s%s", sDevioContext.aucPathCarlFiles, MEASURE_FILE, RES_EXTENSION);
					}

					// attente que le fichier de reservation indique FREE
					DevIOScreenMsg (DEVIO_SCR_BLUE, "\n\n Data have to be written (type %u): waiting for file reservation",
									psData->sObject[0].usType);

					while (bStopResCheck == FALSE)
					{
						// ouverture du fichier EXT en ecriture (le fichier doit exister)
						pFile = fopen (aucFile, "r+t");

						if (pFile)
						{
							// ouverture du fichier RES en lecture (le fichier doit exister)
							pFileRes = fopen (aucFileRes, "rt");

							if (pFileRes)
							{
								fread (aucBufferRes, 1, LEN_BUFFER_RES + LEN_BUFFER_RES_APPLICATION, pFileRes);

								if (strncmp (&aucBufferRes[0], RES_FREE, strlen(RES_FREE)) == 0)
								{
									// sortie de la boucle: fichier libre
									bStopResCheck = TRUE;
								}
								else
								{
									if (strncmp (&aucBufferRes[0], RES_LOCK, strlen(RES_LOCK)) == 0)
									{
										// attente pour rendre la main
										Sleep (500);
									}
									else
									{
										// sortie de la boucle: erreur
										bStopResCheck = TRUE;
										DevIOScreenMsg (DEVIO_SCR_RED, "\n File reservation contents: error");
										usErreur = DEVIO_ILLEGAL;
										psData->sObject[0].usState = DEVIO_ILLEGAL;
									}

									// fermeture des fichiers
									fclose (pFile);
									fclose (pFileRes);
									pFile = NULL;
									pFileRes = NULL;
								}
							}
							else
							{
								// sortie de la boucle: erreur
								bStopResCheck = TRUE;
								DevIOScreenMsg (DEVIO_SCR_RED, "\n File reservation: error");
								usErreur  = DEVIO_NOT_FOUND;
								psData->sObject[0].usState = DEVIO_NOT_FOUND;
							}
						}
						else
						{
							// sortie de la boucle: erreur
							bStopResCheck = TRUE;
							DevIOScreenMsg (DEVIO_SCR_RED, "\n File for CARL data: error");
							usErreur  = DEVIO_NOT_FOUND;
							psData->sObject[0].usState = DEVIO_NOT_FOUND;
						}
					}

					if ((pFile != 0) && (pFileRes != 0))
					{
						// cas d'une alarme
						if (psData->sObject[0].usType == DEVIO_DATA_BOOL)
						{
							// preparation du Buffer de l'alarme
							memset (aucBufferAlarm, 0, LEN_BUFFER_ALARM + 1);

							// copie du point de l'alarme + complement de l'espace
							strncpy (aucBufferAlarm, psData->sObject[0].aucAddress, LEN_ALARM_POINT);
							DevioCarlBufferComplete (aucBufferAlarm, (UCHAR)strlen(aucBufferAlarm), LEN_ALARM_POINT);

							// recherche du caractere separateur de l'espace
							pcSearch = strchr (psData->sObject[0].aucParameters, CH_SEP);
							ucPosition = pcSearch - psData->sObject[0].aucParameters;

							// copie du matricule + complement de l'espace
							strncpy (aucBufferAlarm + strlen(aucBufferAlarm), psData->sObject[0].aucParameters, ucPosition);
							DevioCarlBufferComplete (aucBufferAlarm, (UCHAR)strlen(aucBufferAlarm), (UCHAR)(LEN_ALARM_POINT + LEN_ALARM_MATRICULE));

							// copie du code de l'alarme + complement de l'espace
							strncpy (aucBufferAlarm + strlen(aucBufferAlarm), &psData->sObject[0].aucParameters[ucPosition + 1], LEN_ALARM_CODE);
							DevioCarlBufferComplete (aucBufferAlarm, (UCHAR)strlen(aucBufferAlarm), (UCHAR)(LEN_ALARM_POINT + LEN_ALARM_MATRICULE + LEN_ALARM_CODE));

							// copie la date et l'heure
							strcpy (aucBufferAlarm + strlen(aucBufferAlarm), aucDate);
							strcpy (aucBufferAlarm + strlen(aucBufferAlarm), aucTime);
							
							// ecriture du buffer
							fprintf (pFile, "\n%s", aucBufferAlarm);

							DevIOScreenMsg (DEVIO_SCR_WHITE, "\n Alarm buffer written: \n %s", aucBufferAlarm);
						}
						// cas d'un compteur
						else
						{
							// preparation du Buffer de la mesure
							memset (aucBufferMeasure, 0, LEN_BUFFER_MEASURE + 1);

							// copie du point de mesure + complement de l'espace
							strncpy (aucBufferMeasure, psData->sObject[0].aucAddress, LEN_MEASURE_POINT);
							DevioCarlBufferComplete (aucBufferMeasure, (UCHAR)strlen(aucBufferMeasure), LEN_MEASURE_POINT);

							// copie la date et l'heure
							strcpy (aucBufferMeasure + strlen(aucBufferMeasure), aucDate);
							strcpy (aucBufferMeasure + strlen(aucBufferMeasure), aucTime);

							// recuperation de la mesure
							memset (aucMeasure, 0, max (LEN_MEASURE_VALUE, LEN_MEASURE_VARIATION) + 1);
							DevioCarlGetValue (psData->sObject[0].sValue.d, aucMeasure);

							// si mesure en valeur
							if (psData->sObject[0].aucParameters[0] == CH_VALUE_MEASURE)
							{
								// copie de la mesure en valeur + complement de l'espace
								strncpy (aucBufferMeasure + strlen(aucBufferMeasure), aucMeasure, LEN_MEASURE_VALUE);
								DevioCarlBufferComplete (aucBufferMeasure, (UCHAR)strlen(aucBufferMeasure), LEN_MEASURE_POINT + LEN_DATE + LEN_TIME + LEN_MEASURE_VALUE);

								// complement de l'espace de la mesure en variation car inutilise
								DevioCarlBufferComplete (aucBufferMeasure, (UCHAR)strlen(aucBufferMeasure), LEN_MEASURE_POINT + LEN_DATE + LEN_TIME + LEN_MEASURE_VALUE + LEN_MEASURE_VARIATION);
							}
							else
							{
								// complement de l'espace de la mesure en valeur car inutilise
								DevioCarlBufferComplete (aucBufferMeasure, (UCHAR)strlen(aucBufferMeasure), LEN_MEASURE_POINT + LEN_DATE + LEN_TIME + LEN_MEASURE_VALUE);

								// copie de la mesure en variation + complement de l'espace
								strncpy (aucBufferMeasure + strlen(aucBufferMeasure), aucMeasure, LEN_MEASURE_VARIATION);
								DevioCarlBufferComplete (aucBufferMeasure, (UCHAR)strlen(aucBufferMeasure), LEN_MEASURE_POINT + LEN_DATE + LEN_TIME + LEN_MEASURE_VALUE + LEN_MEASURE_VARIATION);
							}

							// mouvement de correction
							strncpy (aucBufferMeasure + strlen(aucBufferMeasure), &psData->sObject[0].aucParameters[2], 1);
							// mise a jour liens
							strncpy (aucBufferMeasure + strlen(aucBufferMeasure), &psData->sObject[0].aucParameters[3], 1);

							// ecriture du buffer
							fprintf (pFile, "\n%s", aucBufferMeasure);

							DevIOScreenMsg (DEVIO_SCR_WHITE, "\n Measure buffer written: \n %s", aucBufferMeasure);
						}

						// fermeture fichiers
						fclose (pFile);
						fclose (pFileRes);
						pFile = NULL;
						pFileRes = NULL;
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					psData->sObject[0].usState = DEVIO_BAD_CONFIG;
					DevIOScreenMsg (DEVIO_SCR_RED, "\n\n NO data can be written: bad configuration", psData->sObject[0].usType);
					DevIOScreenMsg (DEVIO_SCR_RED, "\n type : %u", psData->sObject[0].usType);
					//DevIOScreenMsg (DEVIO_SCR_RED, "\n address    : %s", psData->sObject[0].aucAddress);
					//DevIOScreenMsg (DEVIO_SCR_RED, "\n parameters : %s", psData->sObject[0].aucParameters);
					//DevIOScreenMsg (DEVIO_SCR_RED, "\n path       : %s", sDevioContext.aucPathCarlFiles);
					//DevIOScreenMsg (DEVIO_SCR_RED, "\n mnemo      : %s", sDevioID.aucName);
				}
			}
			else
			{
				DevIOScreenMsg (DEVIO_SCR_BLUE, "\n\n NO data have to be written (type %u)", psData->sObject[0].usType);
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			psData->sObject[0].usState = DEVIO_BAD_CONFIG;
			DevIOScreenMsg (DEVIO_SCR_RED, "\n NO data can be written: bad configuration type", psData->sObject[0].usType);
			DevIOScreenMsg (DEVIO_SCR_RED, "\n type : %u", psData->sObject[0].usType);
		}
	}

	return (usErreur);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlInit									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	initialisation de l'interface avec Carl									*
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
USHORT DevioCarlInit (PDEVIO_SRV_INIT_INTERFACE_EQ psInit)
{
USHORT		usErreur = DEVIO_OK;


	// demande de visu ou non des traces
	sDevioContext.bScreen = psInit->sEquipmentInterface.bScreen;

	// à partir de la, on tient compte de la demande de trace ou non
	DevIOScreenSet(sDevioContext.bScreen);

	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n");
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Initialisation <%s>", sDevioContext.aucInternalName);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n handle         <%lu>", sDevioContext.hHandle);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Data Base      <%s> ", psInit->pszDataBase);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n");
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Board          <%s> ", psInit->sBoard.sHeader.aucName);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n parameters     <%s> ", psInit->sBoard.aucParameters);				
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n address        <%s> ", psInit->sBoard.aucAddress);	
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n type           <%s> ", DevIOBoardType2Text(psInit->sBoard.usType));	
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n");
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n File           <%s> ", psInit->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg (DEVIO_SCR_BLUE, "\n");


	// initialisation des statuts en retour
	psInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	psInit->sHeader.sStatus.usEquipment = DEVIO_OK;

	// memo du chemin de la base DevI/O
	strcpy (sDevioContext.acDevioDataBase, psInit->pszDataBase);

	// initialise le chemin de la base DevI/O
	DevIOSetDataBasePath (sDevioContext.acDevioDataBase);
	
	return (usErreur);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlConnect								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	connexion de l'equipement												*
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
USHORT DevioCarlConnect (PDEVIO_SRV_IOCTRL_EQUIPMENT psStruct)
{
USHORT	usErreur = DEVIO_OK;
USHORT	usReturn;
BOOL	bContinu = TRUE;
USHORT	usIndex;
CHAR	acLine[MAX_PATH + 1];
UCHAR	aucDate[LEN_DATE + 1];
UCHAR	aucTime[LEN_TIME + 1];


	if (psStruct->sIoCtrl.usClass == DEVIO_CNX)
	{
		// recup de la date
		DevIOCarlGetDateTime (aucDate, aucTime);

		for (usIndex = 0; usIndex < psStruct->usNumberOfEquipment; usIndex++)
		{

			if (sDevioContext.aucPathCarlFiles[0] == '\0')
			{
				DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Connection equipment handle <%u> \n", psStruct->sEquipment[usIndex].hHandle);

				// init pour l'equipement
				bContinu = TRUE;

				psStruct->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
				psStruct->sHeader.sStatus.usEquipment = DEVIO_OK;

				psStruct->sEquipment[usIndex].sStatus.usEquipmentInterface = DEVIO_OK;
				psStruct->sEquipment[usIndex].sStatus.usEquipment = DEVIO_CONNECTION;

				// memo du chemin des fichiers CARL	
				if (psStruct->sEquipment[usIndex].aucAddress[0] != '\0')
				{
					memset (sDevioContext.aucPathCarlFiles, 0, MAX_PATH + 1);
					strcpy (sDevioContext.aucPathCarlFiles, psStruct->sEquipment[usIndex].aucAddress);
				}
				else
				{
					bContinu = FALSE;
					psStruct->sEquipment[usIndex].sStatus.usEquipment = DEVIO_BAD_CONFIG;
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg (DEVIO_SCR_RED, "\n Bad configuration \n", psStruct->sEquipment[usIndex].hHandle);
				}
				
				if (bContinu == TRUE)
				{
					//il faut concatener avec les parametres
					if (psStruct->sEquipment[usIndex].aucParameters[0] != '\0')
					{
						strcat (sDevioContext.aucPathCarlFiles, psStruct->sEquipment[usIndex].aucParameters);
					}
				}


				// verification que les fichiers existent; sinon, creation

				// fichier TRF_ALM.EXT
				if (bContinu == TRUE)
				{
					memset (acLine, 0 , MAX_PATH + 1);
					sprintf (acLine, "%s%s%s", DESC_ALARM_FILE, aucDate, DESC_FILE_END);

					usReturn = DevioCarlCheckFile (ALARM_FILE, ASCII_EXTENSION, acLine);

					if (usReturn != DEVIO_OK)
					{
						psStruct->sEquipment[usIndex].sStatus.usEquipment = usReturn;
						bContinu = FALSE;
						usErreur = usReturn;
					}
				}

				// fichier TRF_ALM.RES
				if (bContinu == TRUE)
				{
					memset (acLine, 0 , MAX_PATH + 1);
					sprintf (acLine, "%s", RES_FREE);

					usReturn = DevioCarlCheckFile (ALARM_FILE, RES_EXTENSION ,acLine);

					if (usReturn != DEVIO_OK)
					{
						psStruct->sEquipment[usIndex].sStatus.usEquipment = usReturn;
						bContinu = FALSE;
						usErreur = usReturn;
					}
				}

				// fichier TRF_MEAS.EXT
				if (bContinu == TRUE)
				{
					memset (acLine, 0 , MAX_PATH + 1);
					sprintf (acLine, "%s%s%s", DESC_MEASURE_FILE, aucDate, DESC_FILE_END);

					usReturn = DevioCarlCheckFile (MEASURE_FILE, ASCII_EXTENSION, acLine);

					if (usReturn != DEVIO_OK)
					{
						psStruct->sEquipment[usIndex].sStatus.usEquipment = usReturn;
						bContinu = FALSE;
						usErreur = usReturn;
					}
				}


				// fichier TRF_MEAS.RES
				if (bContinu == TRUE)
				{
					memset (acLine, 0 , MAX_PATH + 1);
					sprintf (acLine, "%s", RES_FREE);

					usReturn = DevioCarlCheckFile (MEASURE_FILE, RES_EXTENSION, acLine);

					if (usReturn != DEVIO_OK)
					{
						psStruct->sEquipment[usIndex].sStatus.usEquipment = usReturn;
						bContinu = FALSE;
						usErreur = usReturn;
					}
				}
			}
			else
			{
				psStruct->sEquipment[usIndex].sStatus.usEquipment = DEVIO_CONNECTION;
				DevIOScreenMsg (DEVIO_SCR_RED, "\n Call connection equipment handle <%u>", psStruct->sEquipment[usIndex].hHandle);
				DevIOScreenMsg (DEVIO_SCR_RED, "\n Equipment was already connected \n", psStruct->sEquipment[usIndex].hHandle);
			}

		}
	}
	else
	{
		for (usIndex = 0; usIndex < psStruct->usNumberOfEquipment; usIndex++)
		{
			if (sDevioContext.aucPathCarlFiles[0] != '\0')
			{
				memset (sDevioContext.aucPathCarlFiles, 0, MAX_PATH + 1);

				psStruct->sEquipment[usIndex].sStatus.usEquipment = DEVIO_DISCONNECTION;
				DevIOScreenMsg (DEVIO_SCR_BLUE, "\n Disconnection equipment handle <%u> \n", psStruct->sEquipment[usIndex].hHandle);
			}
			else
			{
				psStruct->sEquipment[usIndex].sStatus.usEquipment = DEVIO_DISCONNECTION;
				DevIOScreenMsg (DEVIO_SCR_RED, "\n Call disconnection equipment handle <%u>", psStruct->sEquipment[usIndex].hHandle);
				DevIOScreenMsg (DEVIO_SCR_RED, "\n Equipment was not connected \n", psStruct->sEquipment[usIndex].hHandle);
			}
		}

	}


	return (usErreur);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : DevioCarlStop									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	fin de l'interface avec Carl											*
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
USHORT DevioCarlStop (PDEVIO_SRV_INIT_INTERFACE_EQ psStop)
{
USHORT	usErreur = DEVIO_OK;

	DevIOScreenMsg (DEVIO_SCR_RED, "\n");
	DevIOScreenMsg (DEVIO_SCR_RED, "\n Arret de l'interface <%s>", sDevioContext.aucInternalName);
	DevIOScreenMsg (DEVIO_SCR_RED, "\n   handle               <%lu>", sDevioContext.hHandle);
	DevIOScreenMsg (DEVIO_SCR_RED, "\n Data Base           :  <%s> ", psStop->pszDataBase);
	DevIOScreenMsg (DEVIO_SCR_RED, "\n File                :  <%s> ", psStop->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg (DEVIO_SCR_RED, "\n");

	return (usErreur);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : DevIOIECarl									*
*	Nom Fonction           : main											*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*	fonction MAIN de l'interface avec Carl									*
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

		// à l'init on force l'affichage
		DevIOScreenSet (TRUE);

		// init du contexte
		memset (&sDevioContext, 0, sizeof(S_DEVIO_CARL_CONTEXT));

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier client
		// (qui est généralement le serveur OPC/DDE)
		while (usCmp < Argc)
		{
			if (stricmp (Argv[usCmp], "-SERVER") == 0)
			{
				// les interfaces reçoivent en argument le nom du serveur auquel elles
				// doivent se connecter après obtension de leur nom d'interface -NAME xxx
				// plsuieurs serveurs peuvent être présents sur une même machine et possèdent
				// tous un nom différent
				strcpy (sDevioContext.aucSeverName, Argv[usCmp + 1]);

				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], "-NAME") == 0)
			{
				// les interfaces reçoivent en argument leur nom 
				// (spécifié dans la DB en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy (sDevioContext.aucInternalName, Argv[usCmp + 1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen (sDevioContext.aucInternalName, sDevioContext.aucSeverName);

				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], "-HANDLE") == 0)
			{
				// les interfaces reçoivent en argument leur handle, pour info (Mémo facultative)
				sDevioContext.hHandle = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}

			if (stricmp (Argv[usCmp], "-NUMBER") == 0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevioContext.usCanalNumber = atoi (Argv[usCmp + 1]);
				usCmp += 1;
			}

		usCmp += 1;	
		}

		// version
		DevIOScreenMsg (DEVIO_SCR_RED, "\n (c) TECHNILOG 1999-2005 %s", VERSION);
 		DevIOScreenMsg (DEVIO_SCR_RED, "\n <%s> - H(%lu) Server DevIO Connection %s \n",
						sDevioContext.aucInternalName, sDevioContext.hHandle, DevIOStatus2Text(usError));


		if (!usError)
		{
			do {
				// on est déclaré dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait (sDevioContext.aucInternalName,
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
						usError = DevIOReqReceiveId (sDevioContext.aucInternalName,
													 pszSource,
													 &usRid,
													 pRequest,
													 &usLength,
													 &usPriority,
													 ulId );
					
						if (!usError)
						{
							// on traite la demande.
							switch (usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
								DevioCarlInit ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
								break;

							case DEVIO_RID_EQUIPMENT:
								DevioCarlConnect ((PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest);
								break;

							case DEVIO_RID_WRITE:
								DevioCarlWrite ((PDEVIO_SRV_WRITE)pRequest);
								break ;

							case DEVIO_RID_STOP :
								DevioCarlStop ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);

								// le temps de lire à l'écran
								//Sleep(2000);

								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								pRequest->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
								pRequest->sStatus.usEquipment = DEVIO_OK;

								DevIOScreenMsg (DEVIO_SCR_RED, "\n Demande inconnue: RID = %u \n", usRid);

								break;
							}

							DevIOScreenMsg (DEVIO_SCR_GREEN, "\n\n Statuts: Interface %u, Equipement %u, Rid %u \n",
											pRequest->sStatus.usEquipmentInterface,
											pRequest->sStatus.usEquipment,
											usRid);

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend (pszSource, usRid, pRequest, usLength, usPriority);
						}

						DevIOMemFree ((PVOID)pRequest);
					}
					else
					{
						usError = DEVIO_SYSTEM_ERROR; // erreur allocation mémoire
						pRequest->sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
						pRequest->sStatus.usEquipment = DEVIO_OK;
					}
				}

			} while ((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			// le temps de lire à l'écran
			Sleep(2000);

			// on se désenregistre de DEVIO.
			DevIOClose ();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}

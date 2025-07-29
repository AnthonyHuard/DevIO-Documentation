/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG - Gif Sur Yvette - Produit déposé APP						    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *	Nom du Module                 : DevIOWorldFip	                        *
 *	Nom du fichier                : DevIOFipWrite.c							*
 *	Numero de version             : 0.00							        *
 *	Date de derniere modification : 04/02/2003                              *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *	Description :														    *
 *                                                                          *
 *	contient les fonction d'ecriture de l'interface FIP						*
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 01/06/2002   |   0.00  |  CT    | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 *                                                                          *
 *	Liste des fonctions du fichier :										*
 *                                                                          *
 *                                                                          *
 *                                                                          *
 ****E5**********************************************************************/

#include <windows.h>
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include "DevIOWorldFip.h"


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOFipConsommateurPeriodique				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Vérif déclaration préalable des ID du message périodique à écrire		*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipProducteurPeriodique (PDEVIO_SRV_WRITE pWriteData)
{
USHORT	usErreur = DEVIO_OK;
USHORT	usAdrCarte;
BOOL	bIdCree = FALSE;
USHORT	usCptVarPerio;
USHORT	usTaille = 0;
USHORT	usIdx;
CHAR	pParametres[DEVIO_LEN_PARAMETERS + 1];
PCHAR	pSearch;
CHAR	achRangAELE[TAILLE_RANG_AELE + 1];
PCHAR	pEndId;
ULONG	ulTempId;
UINT	uiTempLength;
USHORT	usLength;
BOOL	bBytesTrame[NBMAX_BYTES_TRAME];
BOOL	bBitConfigure;

FDM_XAE sIdentifiantVar = // identifiant à initialiser pour AE/LE
{	
	{0, IMAGE_NR_POSITION, VAR_PROD, VAR_LOCAL, 0, 0, 0, 0, MPS_RQA, 0},
	0, 0, 0, 0, 0, {NULL, NULL, NULL, NULL, NULL}
};


	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	// init tableau de bool indiquant declaration ou non d'1 octet
	// pour le calcul de la taille dans le cas de la lecture de bits
	for (usIdx = 0; usIdx < NBMAX_BYTES_TRAME; usIdx++)
	{
		bBytesTrame[usIdx] = FALSE;
	}

	// stocke adresse de la carte
	usAdrCarte = atoi (pWriteData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}


	if (!usErreur)
	{
		// stocke compteur des variables produites
		usCptVarPerio = DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio;

		memset (pParametres, 0, DEVIO_LEN_PARAMETERS + 1);
		memset (achRangAELE, 0, TAILLE_RANG_AELE + 1);

		// stocke ID du message (adresse sans les 2 1er caractères) et n° AE/LE
		if (pWriteData->aucBlocAddress[0] != '\0')
		{
			// cherche si la longueur est presente dans l'adresse
			if ((pSearch = strchr (pWriteData->aucBlocAddress, CH_SEPARATEUR)) != NULL)
			{
				// stocke longueur de chaine pris par la taille
				usLength = strlen (pSearch);

				++pSearch;
				// stocke taille en octets
				uiTempLength = atoi (pSearch);

				if (uiTempLength > TAILLE_MAX_TRAME_FIP)
				{
					usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
					pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
					pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

					sIdentifiantVar.Var_Length = 0;
				}
				else
				{
					sIdentifiantVar.Var_Length = (USHORT) uiTempLength;
				}
			}
			else
			{
				sIdentifiantVar.Var_Length = 0;
				usLength = 0;
			}

			// c'est l'Id d'un bloc
			strncpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
					pWriteData->aucBlocAddress + 2,
					strlen (pWriteData->aucBlocAddress) - usLength - 2);

			// n° AE/LE = 2ème caractère
			strncpy (achRangAELE, &pWriteData->aucBlocAddress[1],1);
			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
				= atoi (achRangAELE);

			// stocke les paramètres
			strcpy (pParametres, pWriteData->aucBlocParameters);

			if (DevIoContext.bScreen)
			{
				printf ("\n Creation periodic BLOC Id:%s AE/LE:%u ...",
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
						);
			}

			// stocke champ (adresse) complet pour recherche + rapide du rang en lecture
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].aucDevioAdressId,
					pWriteData->aucBlocAddress);

		}
		else // c'est l'Id d'une donnée seule (indice 0)
		{
			// cherche si la longueur est presente dans l'adresse
			if ((pSearch = strchr (pWriteData->sObject[0].aucAddress, CH_SEPARATEUR)) != NULL)
			{
				// stocke longueur de chaine pris par la taille
				usLength = strlen (pSearch);

				++pSearch;
				// stocke taille en octets
				uiTempLength = atoi (pSearch);

				if (uiTempLength > TAILLE_MAX_TRAME_FIP)
				{
					usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
					pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
					pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

					sIdentifiantVar.Var_Length = 0;
				}
				else
				{
					sIdentifiantVar.Var_Length = (USHORT) uiTempLength;
				}
			}
			else
			{
				sIdentifiantVar.Var_Length = 0;
				usLength = 0;
			}

			// c'est l'Id d'une donnée seule (indice 0)
			strncpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
					pWriteData->sObject[0].aucAddress + 2,
					strlen (pWriteData->sObject[0].aucAddress) - usLength - 2);

			// n° AE/LE = 2ème caractère
			strncpy (achRangAELE, &pWriteData->sObject[0].aucAddress[1], 1);

			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
				= atoi (achRangAELE);
			
			// stocke les paramètres
			strcpy (pParametres, pWriteData->sObject[0].aucParameters);

			if (DevIoContext.bScreen)
			{
				printf ("\n Creation periodic DATA Id:%s AE/LE:%u ...",
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
						);
			}

			// stocke champ (adresse) complet pour recherche + rapide du rang en lecture
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].aucDevioAdressId,
					pWriteData->sObject[0].aucAddress);

		}		


		// stocke tempo de l'id chaine en nombre hexa
		ulTempId = strtoul (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
							&pEndId,
							16 );

		if ((pEndId[0] != '\0') || (ulTempId > ADDRESS_ID_MAX))
		{
			usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
			pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
		}

	}


	if (!usErreur)
	{
		// si le service AE_LE n'est pas arreté, il faut l'arreter
		if (DevIoContext.pCarteFip[usAdrCarte].bServiceAELE[DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE] == TRUE)
		{
			if (kfdm_ae_le_stop (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip, 
					DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE) == FALSE)
			{
				usErreur = DEVIO_ERROR_LOAD; // erreur appel primitive FIP
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_3;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_ae_le_stop Carte:%u Rang:%u",
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE );
				}

			}
			else
			{
				// service AE/LE arreté
				DevIoContext.pCarteFip[usAdrCarte].bServiceAELE[DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE] = FALSE;
			}
		}
	}


	if (!usErreur)
	{
		// chaque variable est numéroté par l'application, par carte (la présente interface)
		// l'application doit se souvenir de ce numéro alloué !!
		sIdentifiantVar.Rank = DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio;

		// stocke l'Id
		sIdentifiantVar.ID = (SHORT) ulTempId;

		// calcul de la taille de la trame
		if (sIdentifiantVar.Var_Length == 0)
		{
			for (usIdx = 0; usIdx < pWriteData->usNumberOfData; usIdx++)
			{
				// CT 04/02/03 cas d'un bit dans un octet. conditions:
				// donnee BOOL + plusieurs donnees (bloc) + champ parametres de la donnee non nul

				bBitConfigure = FALSE; // on ne sait pas encore si c'est un bit
				
				// si il n y a qu une donnee
				if (pWriteData->usNumberOfData == 1)
				{
					// calcul direct de sa taille en fct du type de donnee
					usTaille = DevIOTypeLength (pWriteData->sObject[usIdx].usType);
				}
				else // il y a plusieurs donnees (bloc)
				{
					// si le champ parametres est vide
					if (pWriteData->sObject[usIdx].aucParameters[0] == '\0')
					{
						// calcul direct de sa taille en fct du type de donnee
						usTaille = DevIOTypeLength (pWriteData->sObject[usIdx].usType);
					}
					else // le champ parametre contient la position du bit
					{
						// conditions:
						// n° octet compris entre 0 et 125, bit compris entre 0 et 7
						// 1 seul caractère
						// donnee BOOL
						if ((atoi (pWriteData->sObject[usIdx].aucAddress) >= 0) &&
							(atoi (pWriteData->sObject[usIdx].aucAddress) < NBMAX_BYTES_TRAME) &&
							(atoi (pWriteData->sObject[usIdx].aucParameters) >= 0) &&
							(atoi (pWriteData->sObject[usIdx].aucParameters) <= 7) &&
							(strlen (pWriteData->sObject[usIdx].aucParameters) == 1) &&
							(pWriteData->sObject[usIdx].usType == DEVIO_DATA_BOOL) )
						{
							// la config du bit est correcte
							bBitConfigure = TRUE; // pour eviter autres cas ou la taille = 0

							// si la taille n'a pas encore ete declaree on la declare
							if ((bBytesTrame[atoi (pWriteData->sObject[usIdx].aucAddress)]) == FALSE)
							{
								bBytesTrame[atoi (pWriteData->sObject[usIdx].aucAddress)] = TRUE;
								usTaille = 1; // octet
							}
							else
							{
								// taille deja declaree
								usTaille = 0;
							}
						}
						else
						{
							// il y a une erreur d'adressage pour le bit
							usErreur = DEVIO_BAD_CONFIG;
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

							// c'est un bit mais il y a une erreur
							bBitConfigure = TRUE; // pour eviter autres cas ou la taille = 0
						}

					}
				}


				// rajout du type string (taille 1 et longueur pas nulle)
				if ((usTaille == 1) && (pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax != 0))
				{
					usTaille = pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax;

					// une trame Fip a une taille constante
					pWriteData->sObject[usIdx].sValue.sBuffer.usLength
						= pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax;
				}

				// si taille nulle: type = ARRAY ou problème (default)
				// CT 04/02/03:  et ce n'est pas un bit
				if ((usTaille == 0) && (bBitConfigure == FALSE))
				{
					if (pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax != 0)
					{
						// une trame Fip a une taille constante
						pWriteData->sObject[usIdx].sValue.sBuffer.usLength
							= pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax;

						// c'est un type array, calcul de la taille en fonction du codage
						if (DevIoContext.bAscii == TRUE)
						{
							// codage en ASCII: taille = longueur du tableau
							usTaille = pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax;
						}
						else
						{
							// codage en binaire: taille = taille du type de données * longueur du tableau
							usTaille = DevIOTypeLength(pWriteData->sObject[usIdx].sValue.sBuffer.usObjectType)
								* pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax;
						}

						if (usTaille == 0)
						{
							usErreur = DEVIO_BAD_CONFIG; // pb (default)
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
						}
						else
						{
							// taille ajoutée 
							sIdentifiantVar.Var_Length = sIdentifiantVar.Var_Length + usTaille;
						}

					}
					else 
					{
						usErreur = DEVIO_BAD_CONFIG; // c'est un pb (default)
						pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
						pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					// taille du type transmis trouvée et ajoutée
					sIdentifiantVar.Var_Length = sIdentifiantVar.Var_Length + usTaille;
				}

			}

			// verif taille de la trame
			if (sIdentifiantVar.Var_Length > TAILLE_MAX_TRAME_FIP)
			{
				usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}
		}

		// type de communication: production (1)
		sIdentifiantVar.Type.Communication = VAR_PROD;

		// init périodes
		sIdentifiantVar.Refreshment_Period = 0L;
		sIdentifiantVar.Promptness_Period = 0L;

		// refresh period suivi par prompt period dans paramètres (en µs) ou rien du tout
		sIdentifiantVar.Refreshment_Period = atol (pParametres ) MILLISECONDES;

		if ((pSearch = strchr (pParametres, CH_SEPARATEUR)) != NULL)
		{
			++pSearch;
			sIdentifiantVar.Promptness_Period = atol (pSearch) MILLISECONDES;
		}
		else
		{
			if (sIdentifiantVar.Refreshment_Period != 0)
			{
				// on a que refresh: c'est une erreur
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}
		}

		if(!usErreur)
		{
			sIdentifiantVar.Type.RQa = MPS_RQA; // MPS aperiodic request autorisé
			sIdentifiantVar.Type.MSGa = TRUE;

			sIdentifiantVar.Type.Refreshment = 0; // 0 en production


			// mémo dans la struct
			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable = sIdentifiantVar;

			// memset de la chaine qui recevra la trame
			memset (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achTrameEcriture,
					0,
					TAILLE_MAX_TRAME_FIP + 1);


			// la carte est "ouverte"
			bIdCree = kfdm_mps_var_create (
				DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
				DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE,
				&DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable );

			if (bIdCree == TRUE) // Id créé OK
			{
				if (DevIoContext.bScreen)
					printf ("\n Creation VarProdPerio OK Carte:%u AE/LE:%u Id:%x Rank:%d Length:%u Refresh:%lu Prompt:%lu TypeRefresh:%u",
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Rank,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Var_Length,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Refreshment_Period,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Promptness_Period,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Type.Refreshment
							);

				// 1 ID (produit) en plus:
				DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio += 1;

			}
			else // Id non créé: erreur appel primitives FIP
			{
				usErreur = DEVIO_NO_DATA;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_5;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_NO_DATA;

				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_mps_var_create VarProdPerio Carte:%u AE/LE:%u Id:%x Rank:%d Length:%u Refresh:%lu Prompt:%lu TypeRefresh:%u",
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.ID,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Rank,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Var_Length,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Refreshment_Period,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Promptness_Period,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable.Type.Refreshment
							); 
				}

			}
		}		
	}


	if (!usErreur)
	{
		// on (re)lance le service AE/LE
		if (DevIoContext.pCarteFip[usAdrCarte].bServiceAELE[DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE]
			== FALSE)
		{
			if (kfdm_ae_le_start(DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
				DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE) == FALSE)
			{
				usErreur = DEVIO_ERROR_LOAD; // erreur appel primitive FIP
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_7;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_ae_le_start Carte:%u AE/LE:%u",
							usAdrCarte,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE); 
				}

			}
			else
			{
				// service AE/LE lancé
				DevIoContext.pCarteFip[usAdrCarte].bServiceAELE[DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE]
					= TRUE;
			}
		}
	}


	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOFipWritePeriodique						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Ecriture des données du message périodique								*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipWritePeriodique (PDEVIO_SRV_WRITE pWriteData)
{
USHORT	usErreur = DEVIO_OK;
USHORT	usAdrCarte;
USHORT	usIdx, usIdxTrouve, usIdxBit;
BOOL	bTrouve = FALSE;
UCHAR	aucSearchId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
UCHAR	aucSearchAdressId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
CHAR	achTrame[TAILLE_MAX_TRAME_FIP + 1];
CHAR	achRangAELE[TAILLE_RANG_AELE + 1];
USHORT  usCmp;
CHAR	cMask;
USHORT	usNumBit;
UCHAR	ucPosition;


	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;


	// stocke adresse de la carte
	usAdrCarte = atoi (pWriteData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}


	if (!usErreur)
	{
		if (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip != NULL)
		{
			memset (aucSearchAdressId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);
			memset (aucSearchId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);
			memset (achRangAELE, 0, TAILLE_RANG_AELE + 1);

			// c'est l'Id d'un bloc
			if (pWriteData->aucBlocAddress[0] != '\0')
			{
				// stocke l'adresse a rechercher
				strcpy (aucSearchAdressId, pWriteData->aucBlocAddress);

				if (DevIoContext.bScreen)
				{
					printf ("\n Writing periodic BLOC %s ...", aucSearchAdressId);
				}

			}
			else // c'est l'Id d'une donnée seule (indice 0)
			{
				// stocke l'adresse a rechercher
				strcpy (aucSearchAdressId, pWriteData->sObject[0].aucAddress);

				if (DevIoContext.bScreen)
				{
					printf ("\n Writing periodic DATA %s ...", aucSearchAdressId);
				}
			}

			// recherche du rang de la variable à ecrire
			for (usIdx = 0; usIdx < DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio; usIdx++)
			{
				if (strcmp (DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].aucDevioAdressId,
							aucSearchAdressId) == 0)
				{
					bTrouve = TRUE;
					usIdxTrouve = usIdx;
					break;
				}
			}

			if (bTrouve == TRUE) // identifiant trouvé
			{
				// init de la trame
				memset (achTrame, 0, TAILLE_MAX_TRAME_FIP + 1);

				// copie des données dans la trame
				for (usIdx = 0; usIdx < pWriteData->usNumberOfData; usIdx++)
				{
					// calcul et verif de la position dans la trame
					ucPosition = atoi (pWriteData->sObject[usIdx].aucAddress);
					if (ucPosition >= DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length)
					{
						usErreur = DEVIO_BAD_CONFIG;
						pWriteData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
					}
					else
					{
						// renseigne l'état bon (changement si problème)
						pWriteData->sObject[usIdx].usState = DEVIO_OK;

						// Pour un bloc, atoi renvoie la position (renseignée dans DevIO)
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")

						switch (pWriteData->sObject[usIdx].usType)
						{
						case DEVIO_DATA_STRING:
							// non pris en charge
							usErreur = DEVIO_ILLEGAL;
							pWriteData->sObject[usIdx].usState = DEVIO_ILLEGAL;
							break;

						case DEVIO_DATA_ARRAY:
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.sBuffer.pvData,
										pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.sBuffer.pvData,
										sizeof (&pWriteData->sObject[usIdx].sValue.sBuffer.pvData) );
							}
							break;

						case DEVIO_DATA_BOOL:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")

							// CT 04/02/03 pour un BOOL, on peut demander d'ecrire un bit
							// le champ parametre d'une donnee d'un bloc est alors le numero du bit
							// la verif de la bonne config d'un bit est faite a la declaration

							// si donnee d'un bloc et champ parametre non vide
							if ((pWriteData->aucBlocAddress[0] != '\0') &&
								(pWriteData->sObject[usIdx].aucParameters[0] != '\0'))
							{
								// on cherche a ecrire un bit
								usNumBit = atoi (pWriteData->sObject[usIdx].aucParameters);

								cMask = 1;
								for (usIdxBit = 0; usIdxBit < usNumBit; usIdxBit++)
								{
									// incrementation de 1 bit 
									cMask = cMask * 2;
								}

								// ecriture bit a 1
								if (pWriteData->sObject[usIdx].sValue.b == TRUE)
								{
									// enregistrement
									achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)] =
										cMask | achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)];
								}
								else // ecriture bit a 0
								{
									// enregistrement
									achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)] =
										cMask & achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)];
								}

							}
							else // on ecrit un BOOL
							{
								if (DevIoContext.bAscii == TRUE) // données codées ASCII
								{
									sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
											"%0hu", pWriteData->sObject[usIdx].sValue.b);
								}
								else // données codées binaire
								{
									memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
											&pWriteData->sObject[usIdx].sValue.b,
											sizeof (BOOL) );
								}
							}
							break;

						case DEVIO_DATA_BYTE:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0hu", pWriteData->sObject[usIdx].sValue.by);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.by,
										sizeof (BYTE) );
							}
							break;

						case DEVIO_DATA_UCHAR:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0c", pWriteData->sObject[usIdx].sValue.uc);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.uc,
										sizeof (UCHAR) );
							}
							break;

						case DEVIO_DATA_CHAR:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0c", pWriteData->sObject[usIdx].sValue.c);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.c,
										sizeof (CHAR) );
							}
							break;

						case DEVIO_DATA_USHORT:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0hu", pWriteData->sObject[usIdx].sValue.us);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.us,
										sizeof (USHORT) );
							}
							break;

						case DEVIO_DATA_SHORT:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0hd", pWriteData->sObject[usIdx].sValue.s);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.s,
										sizeof (SHORT) );
							}
							break;

						case DEVIO_DATA_UINT:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0u", pWriteData->sObject[usIdx].sValue.ui);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.ui,
										sizeof (UINT) );
							}
							break;

						case DEVIO_DATA_INT:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0d", pWriteData->sObject[usIdx].sValue.i);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.i,
										sizeof (INT) );
							}
							break;

						case DEVIO_DATA_ULONG:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0lu", pWriteData->sObject[usIdx].sValue.ul);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.ul,
										sizeof (ULONG) );
							}
							break;

						case DEVIO_DATA_LONG:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0ld", pWriteData->sObject[usIdx].sValue.l);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.l,
										sizeof (LONG) );
							}
							break;

						case DEVIO_DATA_FLOAT:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										"%0f", pWriteData->sObject[usIdx].sValue.f);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.f,
										sizeof (FLOAT) );
							}
							break;

						case DEVIO_DATA_DOUBLE:
							// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								sprintf (achTrame + atoi (pWriteData->sObject[usIdx].aucAddress),
										"%0f", pWriteData->sObject[usIdx].sValue.d);
							}
							else // données codées binaire
							{
								memcpy (&achTrame[atoi (pWriteData->sObject[usIdx].aucAddress)],
										&pWriteData->sObject[usIdx].sValue.d,
										sizeof (DOUBLE) );
							}
							break;

						default :
							usErreur = DEVIO_ILLEGAL;
							pWriteData->sObject[usIdx].usState = DEVIO_ILLEGAL;
							break;
						}
					}
				}

				// mémorisation de la trame dans la struct pour le refresh
				memcpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].achTrameEcriture,
						achTrame,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length);


				if (!usErreur)
				{
					if (kfdm_mps_var_write_loc (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Rank,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length,
							&achTrame ) == FALSE)
					{
						if(DevIoContext.bScreen)
						{
							printf ("\n Erreur kfdm_mps_var_write_loc CARTE:%u AELE:%u ID:%x RANK:%u",
									usAdrCarte,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.ID,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Rank
									);
						
							printf ("\n Donnees: ");
							for(usCmp = 0; usCmp < DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length; usCmp++)
							{
								printf("%u[%x] ",usCmp, achTrame[usCmp]);
							}
						
						}
						usErreur = DEVIO_ILLEGAL;
						pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_12;
						pWriteData->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL;
					}
					else
					{
						if(DevIoContext.bScreen)
						{
							printf ("\n kfdm_mps_var_write_loc CARTE:%u AELE:%u ID:%x RANK:%u \n",
									usAdrCarte,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.ID,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Rank
									);
							
							printf ("\n Donnees: ");
							for (usCmp = 0 ; usCmp < DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length; usCmp++)
							{
								printf ("%u[%x] ", usCmp, achTrame[usCmp]);
							}
						}
					}

				}

			}
			else
			{
				usErreur = DEVIO_NOT_FOUND; // identifiant inconnu
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_10;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;

					if (DevIoContext.bScreen)
				{
					printf ("\n Variable inconnue %s", aucSearchAdressId);
				}

			}

		}
		else
		{
			// handle NULL (équivaut à Id non trouvé c à d contexte non créé) 
			usErreur = DEVIO_NOT_FOUND;
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
			pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
		}

	}

	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOFipProducteurAperiodique					*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Vérif déclaration préalable du message apériodique à écrire				*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipProducteurAperiodique (PDEVIO_SRV_WRITE pWriteData)
{
USHORT	usErreur = DEVIO_OK;
BOOL	bIdCree = FALSE;
USHORT	usAdrCarte;
USHORT	usCptVarProd;
PCHAR	pSearch;
CHAR	pParametres[DEVIO_LEN_PARAMETERS + 1];


	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;


	// stocke adresse de la carte
	usAdrCarte = atoi (pWriteData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}

	if (!usErreur)
	{
		// stocke compteur des variables produites
		usCptVarProd = DevIoContext.pCarteFip[usAdrCarte].usCptVarProd;

		memset (pParametres, 0, DEVIO_LEN_PARAMETERS + 1);

		// stocke ID du message (adresse sans les 2 1ers caractères)
		if (pWriteData->aucBlocAddress[0] == '\0')
		{	// pas d'adresse bloc: c'est l'Id d'une donnée seule (indice 0)
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].achId, pWriteData->sObject[0].aucAddress + 2);

			// stocke les paramètres
			strcpy (pParametres, pWriteData->sObject[0].aucParameters);

		}
		else
		{	// c'est l'Id d'un bloc
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].achId, pWriteData->aucBlocAddress + 2);

			// stocke les paramètres
			strcpy (pParametres, pWriteData->aucBlocParameters);
		}

		// création du contexte en emission
		if (DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].hDevice == NULL)
		{
			DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].hDevice = kfdm_create_contexte(usAdrCarte);

			if (DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].hDevice == INVALID_HANDLE_VALUE)
			{
				DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].hDevice = NULL;
				usErreur = DEVIO_BAD_OBJECT;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_OBJECT;
			}
		}


		// Local_DLL_Address suivi par Remote_DLL_Address dans les parametres
		// si présence parametres et char séparateur
		if ((strlen(pParametres) > 0) && (strchr (pParametres, CH_SEPARATEUR)) != NULL)
		{
			pSearch = strchr (pParametres, CH_SEPARATEUR);

			DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].fdm_messaging_to_send.Local_DLL_Address
				= (atol (pParametres))<<8; // décalé de 8 bits

			++pSearch; // pointe sur Remote_DLL_Address
			DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].fdm_messaging_to_send.Remote_DLL_Address
				= (atol (pSearch))<<8 ; // décalé de 8 bits
		}
		else
		{
			// c'est une erreur
			usErreur = DEVIO_BAD_CONFIG;
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
			pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
		}

		// contexte utilisé par les AE/LE opérants dans l'image 1 ou 2
		DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].fdm_messaging_to_send.Position
			= _FDM_MSG_IMAGE_1_AND_2;
	}

	if (!usErreur)
	{
		bIdCree = kfdm_messaging_to_send_create (
					DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].hDevice,
					usCptVarProd,
					&DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].fdm_messaging_to_send );

		if (bIdCree == TRUE) // Id créé Ok
		{
			// un ID (produit) en plus
			DevIoContext.pCarteFip[usAdrCarte].sProd[usCptVarProd].iNoContextMsgFipProd
				= DevIoContext.pCarteFip[usAdrCarte].usCptVarProd;
			DevIoContext.pCarteFip[usAdrCarte].usCptVarProd += 1;
		}
		else
		{
			usErreur = DEVIO_NO_DATA; // Id non créé: erreur appel primitives FIP
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_9;
			pWriteData->sHeader.sStatus.usEquipment = DEVIO_NO_DATA;
		}
	}

	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOFipWriteAperiodique						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Ecriture des données d'un message apériodiques							*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipWriteAperiodique (PDEVIO_SRV_WRITE pWriteData)
{
USHORT		usErreur = DEVIO_OK;
USHORT		usAdrCarte;
USHORT		usIdx, usIdxTrouve, usIdxBit;
BOOL		bTrouve = FALSE;
UCHAR		aucSearchId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
INT			iContextRang;
OVERLAPPED	gOverLapped;
CHAR		cMask;
USHORT		usNumBit;
UCHAR		ucPosition;


	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;


	// stocke adresse de la carte
	usAdrCarte = atoi (pWriteData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}

	if (!usErreur)
	{
		if (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip != NULL)
		{
			memset (aucSearchId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);

			// recherche de l'ID (adresse) à écrire
			if (pWriteData->aucBlocAddress[0] != '\0')
				// c'est l'Id d'un bloc
				strcpy (aucSearchId, pWriteData->aucBlocAddress + 2);
			else
				// c'est l'Id d'une donnée seule (indice 0)
				strcpy (aucSearchId, pWriteData->sObject[0].aucAddress + 2);

			// recherche du rang de la variable à écrire
			if (aucSearchId != NULL)
			{
				for (usIdx = 0; usIdx < DevIoContext.pCarteFip[usAdrCarte].usCptVarProd; usIdx++)
				{
					if (strcmp (DevIoContext.pCarteFip[usAdrCarte].sProd[usIdx].achId, aucSearchId) == 0)
					{
						iContextRang = DevIoContext.pCarteFip[usAdrCarte].sProd[usIdx].iNoContextMsgFipProd;
						bTrouve = TRUE;
						usIdxTrouve = usIdx;
						break;
					}
				}

				if (bTrouve == TRUE) // identifiant trouvé
				{
					// si transmission message précédent terminée
					if (DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Block.Nr_Of_Bytes == 0)
					{
						gOverLapped.hEvent = (void*)&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send;
						
						usErreur = DEVIO_OK; // pas d'erreur. changement si problème

						// init de la trame
						memset (DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message,
								0,
								TAILLE_MAX_TRAME_AP + 1);

						// construction du msg: recopie les données dans la trame avant de l'envoyer
						for (usIdx = 0; usIdx < pWriteData->usNumberOfData; usIdx++)
						{
							// calcul et verif de la position dans la trame
							ucPosition = atoi (pWriteData->sObject[usIdx].aucAddress);
							if (ucPosition > TAILLE_MAX_TRAME_AP)
							{
								usErreur = DEVIO_BAD_CONFIG;
								pWriteData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
							}
							else
							{
								// renseigne l'état bon (changement si problème)
								pWriteData->sObject[usIdx].usState = DEVIO_OK;

								// pour un bloc, atoi renvoie la position (renseignée dans DevIO)
								// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")

								switch (pWriteData->sObject[usIdx].usType)
								{
								case DEVIO_DATA_STRING:
									// non pris en charge
									usErreur = DEVIO_ILLEGAL;
									pWriteData->sObject[usIdx].usState = DEVIO_ILLEGAL;
									break;

								case DEVIO_DATA_ARRAY:
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.sBuffer.pvData,
												pWriteData->sObject[usIdx].sValue.sBuffer.usLengthMax );
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.sBuffer.pvData,
												sizeof (&pWriteData->sObject[usIdx].sValue.sBuffer.pvData) );
									}
									break;

								case DEVIO_DATA_BOOL:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")

									// CT 04/02/03 pour un BOOL, on peut demander d'ecrire un bit
									// le champ parametre d'une donnee d'un bloc est alors le numero du bit
									// la verif de la bonne config d'un bit est
									// a faire ici !!

									// si donnee d'un bloc et champ parametre non vide
									if ((pWriteData->aucBlocAddress[0] != '\0') &&
										(pWriteData->sObject[usIdx].aucParameters[0] != '\0'))
									{
										// conditions:
										// n° octet compris entre 0 et 125, bit compris entre 0 et 7
										// 1 seul caractère
										// donnee BOOL
										if ((atoi (pWriteData->sObject[usIdx].aucAddress) >= 0) &&
											(atoi (pWriteData->sObject[usIdx].aucAddress) < NBMAX_BYTES_TRAME) &&
											(atoi (pWriteData->sObject[usIdx].aucParameters) >= 0) &&
											(atoi (pWriteData->sObject[usIdx].aucParameters) <= 7) &&
											(strlen (pWriteData->sObject[usIdx].aucParameters) == 1) )
										{
											// config d'1 bit correcte
											
											// on le lit
											usNumBit = atoi (pWriteData->sObject[usIdx].aucParameters);

											cMask = 1;
											for (usIdxBit = 0; usIdxBit < usNumBit; usIdxBit++)
											{
												// incrementation de 1 bit 
												cMask = cMask * 2;
											}

											// ecriture bit a 1
											if (pWriteData->sObject[usIdx].sValue.b == TRUE)
											{
												// enregistrement
												DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)]
													= cMask | DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)];
											}
											else // ecriture bit a 0
											{
												// enregistrement
												DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)]
													= cMask & DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)];
											}

										}
										else
										{
											pWriteData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
										}

									}
									else // on lit un BOOL
									{
										if(DevIoContext.bAscii == TRUE) // données codées ASCII
										{
											sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
													"%0hu", pWriteData->sObject[usIdx].sValue.b);
										}
										else // données codées binaire
										{
											memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
													&pWriteData->sObject[usIdx].sValue.b,
													sizeof (BOOL) );
										}
									}
									break;

								case DEVIO_DATA_BYTE:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0hu", pWriteData->sObject[usIdx].sValue.by);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.by,
												sizeof (BYTE) );
									}
									break;

								case DEVIO_DATA_UCHAR:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0c", pWriteData->sObject[usIdx].sValue.uc);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.uc,
												sizeof (UCHAR) );
									}
									break;

								case DEVIO_DATA_CHAR:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0c", pWriteData->sObject[usIdx].sValue.c);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.c,
												sizeof (CHAR) );
									}
									break;

								case DEVIO_DATA_USHORT:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0hu", pWriteData->sObject[usIdx].sValue.us);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.us,
												sizeof (USHORT) );
									}
									break;

								case DEVIO_DATA_SHORT:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0hd", pWriteData->sObject[usIdx].sValue.s);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.s,
												sizeof (SHORT) );
									}
									break;

								case DEVIO_DATA_UINT:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0u", pWriteData->sObject[usIdx].sValue.ui);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.ui,
												sizeof (UINT) );
									}
									break;

								case DEVIO_DATA_INT:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0d", pWriteData->sObject[usIdx].sValue.i);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.i,
												sizeof (INT) );
									}
									break;

								case DEVIO_DATA_ULONG:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0lu", pWriteData->sObject[usIdx].sValue.ul);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.ul,
												sizeof (ULONG) );
									}
									break;

								case DEVIO_DATA_LONG:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0ld", pWriteData->sObject[usIdx].sValue.l);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.l,
												sizeof (LONG) );
									}
									break;

								case DEVIO_DATA_FLOAT:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0f", pWriteData->sObject[usIdx].sValue.f);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.f,
												sizeof (FLOAT) );
									}
									break;

								case DEVIO_DATA_DOUBLE:
									// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
									if(DevIoContext.bAscii == TRUE) // données codées ASCII
									{
										sprintf (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												"%0f", pWriteData->sObject[usIdx].sValue.d);
									}
									else // données codées binaire
									{
										memcpy (&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Message[atoi (pWriteData->sObject[usIdx].aucAddress)],
												&pWriteData->sObject[usIdx].sValue.d,
												sizeof (DOUBLE) );
									}
									break;

								default:
									usErreur = DEVIO_ILLEGAL;
									pWriteData->sObject[usIdx].usState = DEVIO_ILLEGAL;
									break;
								}
							}
						}

						// emission du message apériodique
						if (kfdm_send_message (
								DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].hDevice,
								DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].iNoContextMsgFipProd,
								&DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send,
								&gOverLapped,
								DevIOFipCompletionRoutineWriteAperiodique ) == FALSE)
						{
							// erreur appel primitive FIP
							usErreur = DEVIO_ERROR_LOAD;
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_30;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;
						}
						else
						{
							// emission OK
							if (SleepEx (TIME_OUT_MAX, TRUE) == WAIT_IO_COMPLETION)
							{
								// bytes transmis => nb de bytes = 0  
								DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Block.Nr_Of_Bytes = 0;
							}
							else
							{
								// erreur
								usErreur = DEVIO_TIMEOUT_RESPONSE;
								pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_32;
								pWriteData->sHeader.sStatus.usEquipment = DEVIO_TIMEOUT_RESPONSE;
								// nb de bytes = 0
								DevIoContext.pCarteFip[usAdrCarte].sProd[usIdxTrouve].k_fdm_msg_to_send.Block.Nr_Of_Bytes = 0;
							}
								
						}

					}
					else
					{
						// Emission message precedent pas terminé
						usErreur = DEVIO_BUSY;
						pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_32;
						pWriteData->sHeader.sStatus.usEquipment = DEVIO_BUSY;
					}

				}
				else
				{
					// identifiant inconnu
					usErreur = DEVIO_NOT_FOUND;
					pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_10;
					pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
				}

			}
			else
			{
				// pas d'adresse
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else
		{
			// handle NULL (équivaut à Id non trouvé c à d contexte non créé)
			usErreur = DEVIO_NOT_FOUND;
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
			pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
		}

	}

	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOFipCompletionRoutineReadAperiodique		*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	procédure appelée à la reception acquittement msg à écrire ou timeout	*
*																			*
*																			*
*****************************************************************************/
VOID WINAPI DevIOFipCompletionRoutineWriteAperiodique (
	DWORD			dwErrorCode,			// completion code 
	DWORD			dwFdmReport,			// number of bytes transferred 
	LPOVERLAPPED	lpOverlapped 			// pointer to struct with I/O information  
   )

{
USHORT usErreur = DEVIO_OK;
K_FDM_MSG_TO_SEND *Msg;

	Msg	= ( K_FDM_MSG_TO_SEND *) lpOverlapped->hEvent  ;

	if (dwErrorCode != 0) // erreur
	{
		usErreur = DEVIO_ERROR_LOAD;
		if (DevIoContext.bScreen)
			printf ("\n Erreur kfdm_send_message");
	}

}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipWrite									*
*	Nom Fonction			: DevIOWriteData								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction d'écriture des données pour le protocole FIP					*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOWriteData (PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK;
USHORT usIdx;


	if (DevIoContext.bScreen)
	{
		printf("\n\n Write data <%s>", DevIoContext.aucInternalName);	

		printf("\n Layer        :  <%s> ", pWriteData->sHeader.aucChannelInterface);
		printf("\n Acces        :  <%s> ", DevIOAcces2Text(pWriteData->sHeader.usAcces));
		printf("\n ClientRid    :  <%u> ", pWriteData->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ", pWriteData->sHeader.sPassport.sId.aucName);
		
		// adresse éqpt est en réalité le numéro de contexte de la carte FIP dans le PC
		// (cf configuration FIP et Kfdm_context. Il peut y avoir plusieurs cartes dans un même PC
		printf("\n Carte FIP    :  <%s> ", pWriteData->aucEquipmentAddress );

		// adresse bloc correspond à l'identifiant FIP du message apériodique ou périodique
		// l'adresse débute par A (pour un message Apériodique) ou P (Périodique)
		printf("\n Bloc		    :  <%s> ", pWriteData->aucBlocAddress );

		printf("\n 			    :  <%s> ", DevIOIoType2Text(pWriteData->usBlocTypeIO) );
		
		// nombre de "variables" au sens de la config DEVIO déclarée dans message FIP.
		// un message FIP contient N octets; l'interprétation de ceux-ci réside dans l'encodage
		// spécifié par la CONFIG DEVIO. cette info n'est pas le nombre d'octets du message FIP.
		printf("\n Data Number  :  <%u> ", pWriteData->usNumberOfData);
		
		for (usIdx = 0; usIdx < pWriteData->usNumberOfData; usIdx++)
		{
			// adresse de la variable dans message FIP: c'est le 1er octet ou est encodé la valeur
			printf("\n Object %05u  :  <%s> ", usIdx,pWriteData->sObject[usIdx].aucAddress );

			// type d'I/O : DEVIO_INPUT, DEVIO_OUTPUT, ou DEVIO_INPUT_OUTPUT
			printf("\n      I/O Type     :  <%s> ",
					DevIOIoType2Text(pWriteData->sObject[usIdx].usTypeIO) );
			
			// le type est le type au sens du "C". on en déduit la taille de codage de cette variable
			// dans le message. (ex: DEVIO_DATA_INT => 4 octets, DEVIO_DATA_CHAR => 1 octets ...
			printf("\n      Object Type  :  <%s> ",
					DevIOObjectType2Text(pWriteData->sObject[usIdx].usType) );
			
			printf("\n      Last State   :  <%s> ",
					DevIOState2Text(pWriteData->sObject[usIdx].usState) );

			printf("\n      Last	Value   :  <%s> ",
					DevIOValue2Text(pWriteData->sObject[usIdx].usType,
					pWriteData->sObject[usIdx].sValue) );
		}
	}

	// on demande l'écriture. si c'est le 1er accès aux données, il faut déclarer l'ID
	if (pWriteData->sHeader.usFirstLastAcces == DEVIO_ACCES_FIRST) 
	{
		// si bloc adresse n'est pas vide on est dans un bloc
		if (pWriteData->aucBlocAddress[0] != '\0')
		{
			// si adresse commence par A/a: on est en apériodique
			if ((pWriteData->aucBlocAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pWriteData->aucBlocAddress[0] == CH_APERIODIQUE_MIN))
				usErreur = DevIOFipProducteurAperiodique (pWriteData);

			// si adresse commence par P/p: on est en périodique
			if ((pWriteData->aucBlocAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pWriteData->aucBlocAddress[0] == CH_PERIODIQUE_MIN))
				usErreur = DevIOFipProducteurPeriodique (pWriteData);

			// si ni A/a ou P/p au début: erreur dans la config DEVIO
			if ((pWriteData->aucBlocAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pWriteData->aucBlocAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pWriteData->aucBlocAddress[0] != CH_APERIODIQUE_MIN) &&
				(pWriteData->aucBlocAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else // c'est l'adresse d'une donnée simple
		{
			// si adresse commence par A/a: on est en apériodique
			if ((pWriteData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pWriteData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MIN))
				usErreur = DevIOFipProducteurAperiodique (pWriteData);

			// si adresse commence par P/p: on est en périodique
			if ((pWriteData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pWriteData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MIN))
				usErreur = DevIOFipProducteurPeriodique (pWriteData);

			// si ni A/a ou P/p au début: erreur dans la config DEVIO
			if ((pWriteData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MIN) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
	}

	// écriture du message si pas d'erreur (ID déjà déclarés ou ID déclarés OK)
	if (!usErreur)
	{
		// si bloc adresse n'est pas vide on est dans un bloc
		if (pWriteData->aucBlocAddress[0] != '\0')
		{
			// adresse commence par A/a
			if ((pWriteData->aucBlocAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pWriteData->aucBlocAddress[0] == CH_APERIODIQUE_MIN))
				usErreur = DevIOFipWriteAperiodique (pWriteData);

			// adresse commence par P/p
			if ((pWriteData->aucBlocAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pWriteData->aucBlocAddress[0] == CH_PERIODIQUE_MIN))
				usErreur = DevIOFipWritePeriodique (pWriteData);

			// ni A/a et ni P/p
			if ((pWriteData->aucBlocAddress[0] != CH_APERIODIQUE_MAJ) && 
				(pWriteData->aucBlocAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pWriteData->aucBlocAddress[0] != CH_APERIODIQUE_MIN) && 
				(pWriteData->aucBlocAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else // c'est l'adresse d'une donnée simple
		{
			// adresse commence par A/a
			if ((pWriteData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pWriteData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MIN))
				usErreur = DevIOFipWriteAperiodique (pWriteData);

			// adresse commence par P/p
			if ((pWriteData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pWriteData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MIN))
				usErreur = DevIOFipWritePeriodique (pWriteData);

			// ni A/a et ni P/p
			if ((pWriteData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MIN) &&
				(pWriteData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pWriteData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pWriteData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
	}


	return (usErreur);
}
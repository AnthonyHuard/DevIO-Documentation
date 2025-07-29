/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG - Gif Sur Yvette - Produit déposé APP						    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *	Nom du Module                 : DevIOWorldFip	                        *
 *	Nom du fichier                : DevIOFipRead.c							*
 *	Numero de version             : 0.00							        *
 *	Date de derniere modification : 04/02/2003                              *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *	Description :														    *
 *                                                                          *
 *	contient les fonction de lecture l'interface FIP						*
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
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOFipConsommateurPeriodique				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Vérif déclaration préalable des ID du message périodique à lire			*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipConsommateurPeriodique (PDEVIO_SRV_READ pReadData)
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
	{0, IMAGE_NR_POSITION, VAR_CONSO, VAR_LOCAL, 0, 0, 0, 0, MPS_RQA, 0},
	0, 0, 0, 0, 0, {NULL, NULL, NULL, NULL, NULL}
};


	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pReadData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	// init tableau de bool indiquant declaration ou non d'1 octet
	// pour le calcul de la taille dans le cas de la lecture de bits
	for (usIdx = 0; usIdx < NBMAX_BYTES_TRAME; usIdx++)
	{
		bBytesTrame[usIdx] = FALSE;
	}

	// stocke adresse de la carte
	usAdrCarte = atoi (pReadData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}

	
	if (!usErreur)
	{
		// stocke compteur des variables consommées
		usCptVarPerio = DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio;

		memset (pParametres, 0, DEVIO_LEN_PARAMETERS + 1);
		memset (achRangAELE, 0, TAILLE_RANG_AELE + 1);

		// stocke ID du message (adresse sans les 2 1er caractères) et n° AE/LE
		if (pReadData->aucBlocAddress[0] != '\0')
		{
			// cherche si la longueur est presente dans l'adresse
			if ((pSearch = strchr (pReadData->aucBlocAddress, CH_SEPARATEUR)) != NULL)
			{
				// stocke longueur de chaine pris par la taille
				usLength = strlen (pSearch);

				++pSearch;
				// stocke taille en octets
				uiTempLength = atoi (pSearch);

				if (uiTempLength > TAILLE_MAX_TRAME_FIP)
				{
					usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
					pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
					pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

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
					pReadData->aucBlocAddress + 2,
					strlen (pReadData->aucBlocAddress) - usLength - 2);

			// n° AE/LE = 2ème caractère
			strncpy (achRangAELE, &pReadData->aucBlocAddress[1], 1);

			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
				= atoi (achRangAELE);

			// stocke les paramètres
			strcpy (pParametres, pReadData->aucBlocParameters);

			if (DevIoContext.bScreen)
			{
				printf ("\n Creation periodic BLOC Id:%s AE/LE:%u ...",
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
						);
			}

			// stocke champ (adresse) complet pour recherche + rapide du rang en lecture
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].aucDevioAdressId,
					pReadData->aucBlocAddress);

		}
		else // c'est l'Id d'une donnée seule (indice 0)
		{
			// cherche si la longueur est presente dans l'adresse
			if ((pSearch = strchr (pReadData->sObject[0].aucAddress, CH_SEPARATEUR)) != NULL)
			{
				// stocke longueur de chaine pris par la taille
				usLength = strlen (pSearch);

				++pSearch;
				// stocke taille en octets
				uiTempLength = (atoi (pSearch)) / 8;

				if (uiTempLength > TAILLE_MAX_TRAME_FIP)
				{
					usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
					pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
					pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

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
					pReadData->sObject[0].aucAddress + 2,
					strlen (pReadData->sObject[0].aucAddress) - usLength - 2);
			
			// n° AE/LE = 2ème caractère
			strncpy (achRangAELE, &pReadData->sObject[0].aucAddress[1],1); 
			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
				= atoi (achRangAELE);
			
			// stocke les paramètres
			strcpy (pParametres, pReadData->sObject[0].aucParameters);

			if (DevIoContext.bScreen)
			{
				printf ("\n Creation periodic DATA Id:%s AE/LE:%u ...",
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE
						);
			}

			// stocke champ (adresse) complet pour recherche + rapide du rang en lecture
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].aucDevioAdressId,
					pReadData->sObject[0].aucAddress);

		}


		// stocke tempo de l'id chaine en nombre hexa
		ulTempId = strtoul (DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].achId,
							&pEndId,
							16 );

		if ((pEndId[0] != '\0') || (ulTempId > ADDRESS_ID_MAX))
		{
			usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse
			pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
			pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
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
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_3;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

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


		// calcul de la taille de la trame si elle n'est pas dans la configuration
		if (sIdentifiantVar.Var_Length == 0)
		{
			for (usIdx = 0; usIdx < pReadData->usNumberOfData; usIdx++)
			{
				// CT 04/02/03 cas d'un bit dans un octet. conditions:
				// donnee BOOL + plusieurs donnees (bloc) + champ parametres de la donnee non nul

				bBitConfigure = FALSE; // on ne sait pas encore si c'est un bit
				
				// si il n y a qu une donnee
				if (pReadData->usNumberOfData == 1)
				{
					// calcul direct de sa taille en fct du type de donnee
					usTaille = DevIOTypeLength (pReadData->sObject[usIdx].usType);
				}
				else // il y a plusieurs donnees (bloc)
				{
					// si le champ parametres est vide
					if (pReadData->sObject[usIdx].aucParameters[0] == '\0')
					{
						// calcul direct de sa taille en fct du type de donnee
						usTaille = DevIOTypeLength (pReadData->sObject[usIdx].usType);
					}
					else // le champ parametre contient la position du bit
					{
						// conditions:
						// n° octet compris entre 0 et 125, bit compris entre 0 et 7
						// 1 seul caractère
						// donnee BOOL
						if ((atoi (pReadData->sObject[usIdx].aucAddress) >= 0) &&
							(atoi (pReadData->sObject[usIdx].aucAddress) < NBMAX_BYTES_TRAME) &&
							(atoi (pReadData->sObject[usIdx].aucParameters) >= 0) &&
							(atoi (pReadData->sObject[usIdx].aucParameters) <= 7) &&
							(strlen (pReadData->sObject[usIdx].aucParameters) == 1) &&
							(pReadData->sObject[usIdx].usType == DEVIO_DATA_BOOL) )
						{
							// la config du bit est correcte
							bBitConfigure = TRUE; // pour eviter autres cas ou la taille = 0

							// si la taille n'a pas encore ete declaree on la declare
							if ((bBytesTrame[atoi (pReadData->sObject[usIdx].aucAddress)]) == FALSE)
							{
								bBytesTrame[atoi (pReadData->sObject[usIdx].aucAddress)] = TRUE;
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
							pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
							pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;

							// c'est un bit mais il y a une erreur
							bBitConfigure = TRUE; // pour eviter autres cas ou la taille = 0
						}

					}
				}



				// rajout du type string (taille 1 et longueur pas nulle)
				if ((usTaille == 1) && (pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax != 0))
				{
					usTaille = pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;

					// une trame Fip a une taille constante
					pReadData->sObject[usIdx].sValue.sBuffer.usLength
						= pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;
				}

				// si taille nulle: type = ARRAY ou problème (default)
				// CT 04/02/03:  et ce n'est pas un bit
				if ((usTaille == 0) && (bBitConfigure == FALSE))
				{
					if (pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax != 0)
					{
						// une trame Fip a une taille constante
						pReadData->sObject[usIdx].sValue.sBuffer.usLength
							= pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;

						// c'est un type array. calcul de la taille en fonction du codage
						if (DevIoContext.bAscii == TRUE)
						{
							// codage en ASCII: taille = longueur du tableau
							usTaille = pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;
						}
						else
						{
							// codage en binaire: taille = taille du type de données * longueur du tableau
							usTaille = DevIOTypeLength(pReadData->sObject[usIdx].sValue.sBuffer.usObjectType)
								* pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;
						}

						if (usTaille == 0)
						{
							usErreur = DEVIO_BAD_CONFIG; // pb (default)
							pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
							pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
						}
						else
						{
							// taille ajoutée en bytes
							sIdentifiantVar.Var_Length = sIdentifiantVar.Var_Length + usTaille;
						}
					
					}
					else 
					{
						usErreur = DEVIO_BAD_CONFIG; // c'est un pb (default)
						pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
						pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
					}
				}
				else
				{
					// taille du type transmis trouvée et ajoutée en bytes
					sIdentifiantVar.Var_Length = sIdentifiantVar.Var_Length + usTaille;
				}

			}

			// verif taille de la trame
			if (sIdentifiantVar.Var_Length > TAILLE_MAX_TRAME_FIP)
			{
				usErreur = DEVIO_BAD_CONFIG; // erreur dans l'adresse (longueur)
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_34;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}
		}



		// type de communication: consommation (2)
		sIdentifiantVar.Type.Communication = VAR_CONSO;

		// init périodes
		sIdentifiantVar.Refreshment_Period = 0L;
		sIdentifiantVar.Promptness_Period = 0L;

		// refresh period suivi par prompt period dans paramètres (en µs) ou rien du tout
		sIdentifiantVar.Refreshment_Period = atol (pParametres) MILLISECONDES;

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
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_13;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}
		}


		if(!usErreur)
		{
			// configuration accepté et FIP opérationnel
			sIdentifiantVar.Type.RQa = NO_MPS_RQA; // MPS aperiodic request non autorisé
			sIdentifiantVar.Type.MSGa = FALSE;

			if (sIdentifiantVar.Refreshment_Period == 0)
			{
				// pas de rafraichissemnt à surveiller
				sIdentifiantVar.Type.Refreshment = 0;
			}
			else
			{
				// periode de refresh !=0 -> lecture de refresh status
				sIdentifiantVar.Type.Refreshment = 1;
			}


			// mémo dans la struct
			DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable
				= sIdentifiantVar;
			
			// la carte est "ouverte"
			bIdCree = kfdm_mps_var_create (
						DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
						DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].usRangAELE,
						&DevIoContext.pCarteFip[usAdrCarte].sPerio[usCptVarPerio].ParametresVariable );

			if (bIdCree == TRUE) // Id créé OK
			{
				if (DevIoContext.bScreen)
				{
					printf ("\n Creation VarConsoPerio OK Carte:%u AE/LE:%u Id:%x Rank:%d Length:%u Refresh:%lu Prompt:%lu TypeRefresh:%u",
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
				
				// 1 ID (conso) en plus
				DevIoContext.pCarteFip[usAdrCarte].usCptVarPerio += 1;
			
			}
			else // Id non créé: erreur appel primitives FIP
			{
				usErreur = DEVIO_NO_DATA;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_5;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_NO_DATA;

				if (DevIoContext.bScreen)
				{
					printf ("\n Erreur kfdm_mps_var_create VarConsoPerio Carte:%u AE/LE:%u Id:%x Rank:%d Length:%u Refresh:%lu Prompt:%lu TypeRefresh:%u",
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
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_7;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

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
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOFipReadPeriodique						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Lecture des données d'un message périodique								*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipReadPeriodique (PDEVIO_SRV_READ pReadData)
{
K_FDM_MPS_VAR_DATA_LOC	k_fdm_mps_var_data_loc;	// Trame Recue
USHORT	usErreur = DEVIO_OK;
USHORT	usAdrCarte;
USHORT	usIdx, usIdxTrouve, usIdxBit;
BOOL	bTrouve = FALSE;
UCHAR	aucSearchId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
UCHAR	aucSearchAdressId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
CHAR	acTemp[TAILLE_MAX_TRAME_FIP + 1];
CHAR	achRangAELE[TAILLE_RANG_AELE + 1];
USHORT	usCoef = 1;
USHORT  usCmp;
CHAR	cMask;
USHORT	usNumBit;
UCHAR	ucPosition;


	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pReadData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	// stocke adresse de la carte
	usAdrCarte = atoi (pReadData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}


	if (!usErreur)
	{
		if (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip != NULL)
		{
			memset (aucSearchAdressId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);
			memset (aucSearchId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);
			memset (achRangAELE, 0, TAILLE_RANG_AELE +1);

			// c'est l'Id d'un bloc
			if (pReadData->aucBlocAddress[0] != '\0')
			{
				// stocke l'adresse a rechercher
				strcpy (aucSearchAdressId, pReadData->aucBlocAddress);

				if (DevIoContext.bScreen)
				{
					printf ("\n Reading periodic BLOC %s ...", aucSearchAdressId);
				}

			}
			else // c'est l'Id d'une donnée seule (indice 0)
			{
				// stocke l'adresse a rechercher
				strcpy (aucSearchAdressId, pReadData->sObject[0].aucAddress);

				if (DevIoContext.bScreen)
				{
					printf ("\n Reading periodic DATA %s ...", aucSearchAdressId);
				}

			}

			
			// recherche du rang de la variable à lire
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

				if (DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Type.RQa != MPS_RQA)
				{
					memset (&k_fdm_mps_var_data_loc, 0, sizeof (K_FDM_MPS_VAR_DATA_LOC));

					// réception d'un message Périodique
					if (kfdm_mps_var_read_loc (
							DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
							DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Rank,
							&k_fdm_mps_var_data_loc ) == FALSE )
					{
						if(DevIoContext.bScreen)
						{
							printf ("\n Erreur kfdm_mps_var_read_loc CARTE:%u AELE:%u ID:%x RANK:%u",
									usAdrCarte,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank
									);
						}
						usErreur = DEVIO_ILLEGAL;
						pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_24;
						pReadData->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL;
					}
					else
					{
						if(DevIoContext.bScreen)
						{
							printf ("\n kfdm_mps_var_read_loc OK CARTE:%u AELE:%u ID:%x Rank:%u",
									usAdrCarte,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].usRangAELE,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.ID,
									DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdx].ParametresVariable.Rank
									);
							
							if(k_fdm_mps_var_data_loc.Status.Report == 0 )
							{
								printf ("\n Donnees: ");
								for(usCmp = 0 ; usCmp < k_fdm_mps_var_data_loc.Datas.Pdu_Length;usCmp++)
								{
									printf ("%u[%x] ",
											usCmp,
											k_fdm_mps_var_data_loc.Datas.FBuffer[usCmp]);
								}
							}
							else
							{
								printf ("\n Report:%u Non_Significant:%u Promptness_false:%u Refresment_false:%u Signifiance_status_false:%u",
										(INT)k_fdm_mps_var_data_loc.Status.Report,
										(INT)k_fdm_mps_var_data_loc.Status.Non_Significant,
										(INT)k_fdm_mps_var_data_loc.Status.Promptness_false,
										(INT)k_fdm_mps_var_data_loc.Status.Signifiance_status_false, 
										(INT)k_fdm_mps_var_data_loc.Status.Refresment_false
										);
							}
						}
					}
				}

			}
			else // identifiant inconnu
			{
				usErreur = DEVIO_NOT_FOUND;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_10;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;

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
			pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
			pReadData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
		}

	}


	//	Donnees recues correctes et pas d'erreur
	if ((k_fdm_mps_var_data_loc.Status.Report == 0) && (!usErreur))
	{
		// recopie le message
		for (usIdx = 0; usIdx < pReadData->usNumberOfData; usIdx++)
		{
			memset (acTemp, 0, TAILLE_MAX_TRAME_FIP + 1);

			// calcul et verif de la position dans la trame
			ucPosition = atoi (pReadData->sObject[usIdx].aucAddress);
			if (ucPosition >= DevIoContext.pCarteFip[usAdrCarte].sPerio[usIdxTrouve].ParametresVariable.Var_Length)
			{
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
			}
			else
			{
				// renseigne deja l'état correct (change si problème)
				pReadData->sObject[usIdx].usState = DEVIO_OK;

				// Pour un bloc, atoi retourne la position (renseignée dans DevIO)
				// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")

				switch (pReadData->sObject[usIdx].usType) // selon le type
				{
				// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...") !!!

					case DEVIO_DATA_STRING:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );
						}
						else // données codées binaire
						{
							memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );
						}
						break;

					case DEVIO_DATA_ARRAY:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							usCoef = 1;
						}
						else // données codées binaire
						{
							usCoef = DevIOTypeLength (pReadData->sObject[usIdx].sValue.sBuffer.usObjectType);
						}

						memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
								&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
								usCoef * pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );
						
						break;

					case DEVIO_DATA_BOOL:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")

						// CT 04/02/03 pour un BOOL, on peut demander de lire un bit
						// le champ parametre d'une donnee d'un bloc est alors le numero du bit
						// la verif de la bonne config d'un bit est faite a la declaration

						// si donnee d'un bloc et champ parametre non vide
						if ((pReadData->aucBlocAddress[0] != '\0') &&
							(pReadData->sObject[usIdx].aucParameters[0] != '\0'))
						{
							// on cherche a lire un bit
							usNumBit = atoi (pReadData->sObject[usIdx].aucParameters);

							cMask = 1;
							for (usIdxBit = 0; usIdxBit < usNumBit; usIdxBit++)
							{
								// incrementation de 1 bit 
								cMask = cMask * 2;
							}

							// enregistrement
							if(cMask & k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)])
							{
								// @@ED et CF le 24/04/2003 : la valeur vaut un si l'octet masqué
								// est différent de 0 
								pReadData->sObject[usIdx].sValue.b = TRUE;
							}
							else
							{
								pReadData->sObject[usIdx].sValue.b = FALSE ;
							}
								

						}
						else // on lit un BOOL
						{
							if (DevIoContext.bAscii == TRUE) // données codées ASCII
							{
								memcpy (acTemp,
										&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
										sizeof (BOOL) );
								pReadData->sObject[usIdx].sValue.b = (BOOL) acTemp;
							}
							else // données codées binaire
							{
								pReadData->sObject[usIdx].sValue.b =
									*(PBOOL) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
							}
						}
						break;

					case DEVIO_DATA_BYTE:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (BYTE) );

							pReadData->sObject[usIdx].sValue.by = (BYTE) acTemp;
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.by =
								*(PBYTE) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_UCHAR:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (UCHAR) );
							pReadData->sObject[usIdx].sValue.uc = (UCHAR) acTemp;
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.uc =
								*(PUCHAR) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_CHAR:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (CHAR) );
							pReadData->sObject[usIdx].sValue.c = (CHAR) acTemp;
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.c =
								*(PCHAR) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_USHORT:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (USHORT) );
							pReadData->sObject[usIdx].sValue.us = (USHORT) acTemp;
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.us =
								*(PUSHORT) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_SHORT:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (SHORT) );
							pReadData->sObject[usIdx].sValue.s = (SHORT) acTemp;
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.s =
								*(PSHORT) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_UINT:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (UINT) );
							pReadData->sObject[usIdx].sValue.ui = (UINT) atoi (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.ui =
								*(PUINT) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_INT:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (INT) );
							pReadData->sObject[usIdx].sValue.i = atoi (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.i =
								*(PINT) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_ULONG:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (ULONG) );
							pReadData->sObject[usIdx].sValue.ul = (ULONG) atol (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.ul =
								*(PULONG) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_LONG:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (LONG) );
							pReadData->sObject[usIdx].sValue.l = atol (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.l =
								*(PLONG) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_FLOAT:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (FLOAT) );
							pReadData->sObject[usIdx].sValue.f = (FLOAT) atof (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.f =
								*(PFLOAT) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					case DEVIO_DATA_DOUBLE:
						// Pour une donnée simple, atoi renvoie toujours 0 (atoi "PnXXX...")
						if (DevIoContext.bAscii == TRUE) // données codées ASCII
						{
							memcpy (acTemp,
									&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)],
									sizeof (DOUBLE) );
							pReadData->sObject[usIdx].sValue.d = atof (acTemp);
						}
						else // données codées binaire
						{
							pReadData->sObject[usIdx].sValue.d =
								*(PDOUBLE) (&k_fdm_mps_var_data_loc.Datas.FBuffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
						}
						break;

					default :
						usErreur = DEVIO_ILLEGAL;
						pReadData->sObject[usIdx].usState = DEVIO_ILLEGAL;
						break;
				}
			}

		}
	}


	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOFipConsommateurAperiodique				*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Vérif déclaration préalable du message apériodique à lire				*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipConsommateurAperiodique (PDEVIO_SRV_READ pReadData)
{
USHORT	usErreur = DEVIO_OK;
BOOL	bIdCree = FALSE;
USHORT	usAdrCarte;
USHORT	usCptVarConso;
PCHAR	pSearch;
CHAR	pParametres[DEVIO_LEN_PARAMETERS + 1];


	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pReadData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;


	// stocke adresse de la carte
	usAdrCarte = atoi (pReadData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}

	if (!usErreur)
	{
		// stocke compteur des variables consommées
		usCptVarConso = DevIoContext.pCarteFip[usAdrCarte].usCptVarConso;

		memset (pParametres, 0, DEVIO_LEN_PARAMETERS + 1);

		// stocke ID du message (adresse sans les 2 1ers caractères)
		if (pReadData->aucBlocAddress[0] == '\0')
		{	// pas d'adresse bloc: c'est l'Id d'une donnée seule (indice 0)
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].achId, pReadData->sObject[0].aucAddress + 2);

			// stocke les paramètres
			strcpy (pParametres, pReadData->sObject[0].aucParameters);
		}
		else
		{	// c'est l'Id d'un bloc
			strcpy (DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].achId, pReadData->aucBlocAddress + 2);

			// stocke les paramètres
			strcpy (pParametres, pReadData->aucBlocParameters);
		}


		// création du contexte en réception
		if (DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].hDevice == NULL)
		{
			DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].hDevice = kfdm_create_contexte(usAdrCarte);

			if (DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].hDevice == INVALID_HANDLE_VALUE)
			{
				DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].hDevice = NULL;
				usErreur = DEVIO_BAD_OBJECT;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_OBJECT;
			}
		}


		// Local_DLL_Address suivi par Remote_DLL_Address dans les parametres
		// si présence parametres et char séparateur
		if ((strlen(pParametres) > 0) && (strchr (pParametres, CH_SEPARATEUR)) != NULL)
		{
			pSearch = strchr (pParametres, CH_SEPARATEUR);

			DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec.Local_DLL_Address
				= (atol (pParametres))<<8; // décalé de 8 bits

			++pSearch; // pointe sur Remote_DLL_Address
			DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec.Remote_DLL_Address
				= (atol (pSearch))<<8 ; // décalé de 8 bits
		}
		else
		{
			// c'est une erreur
			usErreur = DEVIO_BAD_CONFIG;
			pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
			pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
		}

		// renseignements des autres parametres de la struct FIP
		DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec.Position
			= _FDM_MSG_IMAGE_1_AND_2; // contexte utilisé par les AE/LE opérants dans l'image 1 ou 2

		DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec.receiving.Number_Of_Msg_Desc
			= 5; // nombre de descripteurs reçus

		DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec.receiving.Number_Of_Msg_Block
			= 5; // nombre de messages blocs reçus
	}


	if (!usErreur)
	{
		bIdCree = kfdm_messaging_to_rec_create (
					DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].hDevice,
					usCptVarConso,
					&DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].fdm_messaging_to_rec );

		if (bIdCree == TRUE) // Id créé Ok
		{
			// 1 ID (consommé) en plus:
			DevIoContext.pCarteFip[usAdrCarte].sConso[usCptVarConso].iNoContextMsgFipConso
				= DevIoContext.pCarteFip[usAdrCarte].usCptVarConso;
			DevIoContext.pCarteFip[usAdrCarte].usCptVarConso += 1;
		}
		else
		{
			usErreur = DEVIO_NO_DATA; // Id non créé: erreur appel primitives FIP
			pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_18;
			pReadData->sHeader.sStatus.usEquipment = DEVIO_NO_DATA;
		}
	}

	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOFipReadAperiodique						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Lecture des données d'un message apériodique							*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOFipReadAperiodique (PDEVIO_SRV_READ pReadData)
{
USHORT		usErreur = DEVIO_OK;
USHORT		usAdrCarte;
USHORT		usIdx, usIdxTrouve, usIdxBit;
BOOL		bTrouve = FALSE;
UCHAR		aucSearchId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
INT			iContextRang;
OVERLAPPED	gOverLapped;
CHAR		acTemp[TAILLE_MAX_TRAME_FIP + 1];
USHORT		usTailleObjet;
USHORT		usCoef = 1;
CHAR		cMask;
USHORT		usNumBit;
UCHAR		ucPosition;


	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_0;
	pReadData->sHeader.sStatus.usEquipment = DEVIO_OK;


	// stocke adresse de la carte
	usAdrCarte = atoi (pReadData->aucEquipmentAddress);

	// erreur config adresse si en dehors de la plage
	if ((usAdrCarte < NBMIN_CONTEXTE) || (usAdrCarte > DevIoContext.usNbMaxContexte))
	{
		usErreur = DEVIO_BAD_CONFIG;
		pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_6;
		pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
	}

	if (!usErreur)
	{
		if (DevIoContext.pCarteFip[usAdrCarte].hHandleCarteFip != NULL)
		{
			memset (aucSearchId, 0, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);

			// recherche de l'ID (adresse) à lire
			if (pReadData->aucBlocAddress[0] != '\0')
				// c'est l'Id d'un bloc
				strcpy (aucSearchId, pReadData->aucBlocAddress + 2);
			else
				// c'est l'Id d'une donnée seule (indice 0)
				strcpy (aucSearchId, pReadData->sObject[0].aucAddress + 2);

			// recherche du rang de la variable à lire
			if (aucSearchId != NULL)
			{
				for (usIdx = 0; usIdx < DevIoContext.pCarteFip[usAdrCarte].usCptVarConso; usIdx++)
				{
					if (strcmp (DevIoContext.pCarteFip[usAdrCarte].sConso[usIdx].achId, aucSearchId) == 0)
					{
						iContextRang = DevIoContext.pCarteFip[usAdrCarte].sConso[usIdx].iNoContextMsgFipConso;
						bTrouve = TRUE;
						usIdxTrouve = usIdx;
						break;
					}
				}

				if (bTrouve == TRUE) // identifiant trouvé
				{
					// réception d'un message Apériodique
					if (kfdm_received_message (
							DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].hDevice,
							iContextRang,
							&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received,
							&gOverLapped,
							DevIOFipCompletionRoutineReadAperiodique ) == FALSE )
					{
						// erreur appel primitive FIP
						usErreur = DEVIO_ERROR_LOAD;
						pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_31;
						pReadData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;
					}
					else
					{
						// attente maximale de 6 secondes
						if ((SleepEx(TIME_OUT_MAX, TRUE)) == WAIT_IO_COMPLETION)
						{
							if (DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Nr_Of_Bytes != 0)
							{
								// recopie le message
								for (usIdx = 0; usIdx < pReadData->usNumberOfData; usIdx++)
								{
									memset (acTemp, 0, TAILLE_MAX_TRAME_FIP + 1);

									// calcul et verif de la position dans la trame
									ucPosition = atoi (pReadData->sObject[usIdx].aucAddress);
									if (ucPosition > TAILLE_MAX_TRAME_AP)
									{
										usErreur = DEVIO_BAD_CONFIG;
										pReadData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
									}
									else
									{
										// renseigne deja l'état correct (change si problème)
										pReadData->sObject[usIdx].usState = DEVIO_OK;

										// renseigne la taille en bytes de l'objet
										usTailleObjet = DevIOTypeLength (pReadData->sObject[usIdx].usType);

										// Pour un bloc, atoi renvoie la position (renseignée dans DevIO)
										// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")

										switch (pReadData->sObject[usIdx].usType) // selon le type
										{
										// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...") !!!

										case DEVIO_DATA_STRING:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );
											}
											else // données codées binaire
											{
												memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );
											}
											break;


										case DEVIO_DATA_ARRAY:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
												usCoef = 1;
											else // données codées binaire
												usCoef = DevIOTypeLength (pReadData->sObject[usIdx].sValue.sBuffer.usObjectType);
				
											memcpy (&pReadData->sObject[usIdx].sValue.sBuffer.pvData,
													&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
													usCoef * pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax );

											// mémorise la taille
											usTailleObjet = usCoef * pReadData->sObject[usIdx].sValue.sBuffer.usLengthMax;

											break;

										case DEVIO_DATA_BOOL:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")

											// CT 04/02/03 pour un BOOL, on peut demander d'ecrire un bit
											// le champ parametre d'une donnee d'un bloc est alors le numero du bit
											// la verif de la bonne config d'un bit est
											// a faire ici !!

											// si donnee d'un bloc et champ parametre non vide
											if ((pReadData->aucBlocAddress[0] != '\0') &&
												(pReadData->sObject[usIdx].aucParameters[0] != '\0'))
											{
												// conditions:
												// n° octet compris entre 0 et 125, bit compris entre 0 et 7
												// 1 seul caractère
												// donnee BOOL
												if ((atoi (pReadData->sObject[usIdx].aucAddress) >= 0) &&
													(atoi (pReadData->sObject[usIdx].aucAddress) < NBMAX_BYTES_TRAME) &&
													(atoi (pReadData->sObject[usIdx].aucParameters) >= 0) &&
													(atoi (pReadData->sObject[usIdx].aucParameters) <= 7) &&
													(strlen (pReadData->sObject[usIdx].aucParameters) == 1) )
												{
													// config d'1 bit correcte
													
													// on le lit
													usNumBit = atoi (pReadData->sObject[usIdx].aucParameters);

													cMask = 1;
													for (usIdxBit = 0; usIdxBit < usNumBit; usIdxBit++)
													{
														// incrementation de 1 bit 
														cMask = cMask * 2;
													}

													// enregistrement
													pReadData->sObject[usIdx].sValue.b =
														cMask & DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)];
												}
												else
												{
													pReadData->sObject[usIdx].usState = DEVIO_BAD_CONFIG;
												}

											}
											else // on lit un BOOL
											{
												if (DevIoContext.bAscii == TRUE) // données codées ASCII
												{
													memcpy (acTemp,
															&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
															sizeof (BOOL) );
													pReadData->sObject[usIdx].sValue.b = (BOOL) acTemp ;
												}
												else // données codées binaire
												{
													pReadData->sObject[usIdx].sValue.b =
														*(PBOOL) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
												}
											}
											break;

										case DEVIO_DATA_BYTE:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (BYTE) );
												pReadData->sObject[usIdx].sValue.by = (BYTE) acTemp;
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.by =
													*(PBYTE) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_UCHAR:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (UCHAR) );
												pReadData->sObject[usIdx].sValue.uc = (UCHAR) acTemp;
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.uc =
													*(PUCHAR) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_CHAR:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (CHAR) );
												pReadData->sObject[usIdx].sValue.c = (CHAR) acTemp;
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.c =
													*(PCHAR) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_USHORT:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (USHORT) );
												pReadData->sObject[usIdx].sValue.us = (USHORT) acTemp;
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.us =
													*(PUSHORT) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_SHORT:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (SHORT) );
												pReadData->sObject[usIdx].sValue.s = (SHORT) acTemp;
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.s =
													*(PSHORT) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_UINT:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (UINT) );
												pReadData->sObject[usIdx].sValue.ui = (UINT) atoi (acTemp);
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.ui =
													*(PUINT) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_INT:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (INT) );
												pReadData->sObject[usIdx].sValue.i = atoi (acTemp);
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.i =
													*(PINT) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_ULONG:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (ULONG) );
												pReadData->sObject[usIdx].sValue.ul = (ULONG) atol (acTemp);
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.ul =
													*(PULONG) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_LONG:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (LONG) );
												pReadData->sObject[usIdx].sValue.l = atol (acTemp);
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.l =
													*(PLONG) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_FLOAT:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (FLOAT) );
												pReadData->sObject[usIdx].sValue.f = (FLOAT) atof (acTemp);
											}
											else // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.f =
													*(PFLOAT) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										case DEVIO_DATA_DOUBLE:
											// Pour une donnée simple, atoi renvoie toujours 0 (atoi "APXXX...")
											if (DevIoContext.bAscii == TRUE) // données codées ASCII
											{
												memcpy (acTemp,
														&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)],
														sizeof (DOUBLE) );
												pReadData->sObject[usIdx].sValue.d = atof (acTemp);
											}
											else  // données codées binaire
											{
												pReadData->sObject[usIdx].sValue.d =
													*(PDOUBLE) (&DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Data_Buffer[atoi (pReadData->sObject[usIdx].aucAddress)]);
											}
											break;

										default :
											usErreur = DEVIO_ILLEGAL;
											pReadData->sObject[usIdx].usState = DEVIO_ILLEGAL;
											break;
										}

									// diminue le compteur des données
									DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Nr_Of_Bytes
										= DevIoContext.pCarteFip[usAdrCarte].sConso[usIdxTrouve].k_fdm_msg_received.data_buffer.Nr_Of_Bytes
											- usTailleObjet;

									}

								}
							}
						}
						else
						{
							// sortie du SleepEx en time out : toutes les données en erreur de lecture
							for (usIdx = 0; usIdx < pReadData->usNumberOfData; usIdx++)
							{
								usErreur = DEVIO_TIMEOUT_RESPONSE;
								pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_32;
								pReadData->sHeader.sStatus.usEquipment = DEVIO_TIMEOUT_RESPONSE;
								pReadData->sObject[usIdx].usState = DEVIO_TIMEOUT_RESPONSE;
							}
						}
					}

				}
				else
				{
					// identifiant inconnu
					usErreur = DEVIO_NOT_FOUND;
					pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_10;
					pReadData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
				}

			}
			else
			{
				// pas d'adresse
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else
		{
			// handle NULL (équivaut à Id non trouvé c à d contexte non créé) 
			usErreur = DEVIO_NOT_FOUND;
			pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_14;
			pReadData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
		}

	}

	
	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOFipCompletionRoutineReadAperiodique		*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	procédure appelée à la reception acquittement msg à lire ou timeout		*
*																			*
*																			*
*****************************************************************************/
VOID WINAPI DevIOFipCompletionRoutineReadAperiodique (
	DWORD			dwErrorCode,			// completion code 
	DWORD			dwFdmReport,			// number of bytes transferred 
	LPOVERLAPPED	lpOverlapped 			// pointer to struct with I/O information  
	)
{
USHORT	usErreur = DEVIO_OK;
K_FDM_MSG_RECEIVED *Msg;

	Msg = (	K_FDM_MSG_RECEIVED *) lpOverlapped->hEvent;

	if (dwErrorCode == 0)
	{
		usErreur = DEVIO_ERROR_LOAD;
		if (DevIoContext.bScreen)
			printf ("Erreur kfdm_received_message");
	}

}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOFipRead									*
*	Nom Fonction			: DevIOReadData									*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Fonction de lecture des données pour le protocole FIP					*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOReadData (PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;
USHORT usIdx;


	if (DevIoContext.bScreen)
	{
		printf("\n\n Read data <%s>", DevIoContext.aucInternalName);	

		printf("\n Layer        :  <%s> ", pReadData->sHeader.aucChannelInterface);
		printf("\n Acces        :  <%s> ", DevIOAcces2Text(pReadData->sHeader.usAcces));
		printf("\n ClientRid    :  <%u> ", pReadData->sHeader.usClientRid);
		printf("\n Passport     :  <%s> ", pReadData->sHeader.sPassport.sId.aucName);
		
		// adresse éqpt est en réalité le numéro de contexte de la carte FIP dans le PC
		// (cf configuration FIP et Kfdm_context. Il peut y avoir plusieurs cartes dans un même PC
		printf("\n Carte FIP    :  <%s> ", pReadData->aucEquipmentAddress );

		// adresse bloc correspond à l'identifiant FIP du message apériodique ou périodique
		// l'adresse débute par A (pour un message Apériodique) ou P (Périodique)
		printf("\n Bloc		    :  <%s> ", pReadData->aucBlocAddress );

		printf("\n 			    :  <%s> ", DevIOIoType2Text(pReadData->usBlocTypeIO) );
		
		// nombre de "variables" au sens de la config DEVIO déclarée dans message FIP.
		// un message FIP contient N octets; l'interprétation de ceux-ci réside dans l'encodage
		// spécifié par la CONFIG DEVIO. cette info n'est pas le nombre d'octets du message FIP.
		printf("\n Data Number  :  <%u> ", pReadData->usNumberOfData);
		
		for (usIdx = 0; usIdx < pReadData->usNumberOfData; usIdx++)
		{
			// adresse de la variable dans message FIP: c'est le 1er octet ou est encodé la valeur
			printf("\n Object %05u  :  <%s> ",usIdx, pReadData->sObject[usIdx].aucAddress );

			// type d'I/O : DEVIO_INPUT, DEVIO_OUTPUT, ou DEVIO_INPUT_OUTPUT
			printf("\n      I/O Type     :  <%s> ",
					DevIOIoType2Text(pReadData->sObject[usIdx].usTypeIO) );
			
			// le type est le type au sens du "C". on en déduit la taille de codage de cette variable
			// dans le message. (ex: DEVIO_DATA_INT => 4 octets, DEVIO_DATA_CHAR => 1 octets ...
			printf("\n      Object Type  :  <%s> ",
					DevIOObjectType2Text(pReadData->sObject[usIdx].usType) );
			
			printf("\n      Last State   :  <%s> ",
					DevIOState2Text(pReadData->sObject[usIdx].usState) );

			printf("\n      Last	Value   :  <%s> ",
					DevIOValue2Text(pReadData->sObject[usIdx].usType,
					pReadData->sObject[usIdx].sValue) );
		}
	}

	// on demande la lecture. si c'est le 1er accès aux données, il faut déclarer l'ID
	if (pReadData->sHeader.usFirstLastAcces == DEVIO_ACCES_FIRST) 
	{
		// si bloc adresse n'est pas vide on est dans un bloc
		if (pReadData->aucBlocAddress[0] != '\0')
		{
			// si adresse commence par A/a: on est en apériodique
			if ((pReadData->aucBlocAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pReadData->aucBlocAddress[0] == CH_APERIODIQUE_MIN))
			{
				usErreur = DevIOFipConsommateurAperiodique (pReadData);
			}

			// si adresse commence par P/p: on est en périodique
			if ((pReadData->aucBlocAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pReadData->aucBlocAddress[0] == CH_PERIODIQUE_MIN))
			{
				usErreur = DevIOFipConsommateurPeriodique (pReadData);
			}

			// si ni A/a ou P/p au début: erreur dans la config DEVIO
			if ((pReadData->aucBlocAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pReadData->aucBlocAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pReadData->aucBlocAddress[0] != CH_APERIODIQUE_MIN) &&
				(pReadData->aucBlocAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else // c'est l'adresse d'une donnée simple
		{
			// si adresse commence par A/a: on est en apériodique
			if ((pReadData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pReadData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MIN))
			{
				usErreur = DevIOFipConsommateurAperiodique (pReadData);
			}

			// si adresse commence par P/p: on est en périodique
			if ((pReadData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pReadData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MIN))
			{
				usErreur = DevIOFipConsommateurPeriodique (pReadData);
			}

			// si ni A/a ou P/p au début: erreur dans la config DEVIO
			if ((pReadData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pReadData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pReadData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MIN) &&
				(pReadData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
	}

	// lecture du message si pas d'erreur (ID déjà déclarés ou ID déclarés OK)
	if (!usErreur) 
	{
		// si bloc adresse n'est pas vide on est dans un bloc
		if (pReadData->aucBlocAddress[0] != '\0')
		{
			// adresse commence par A/a
			if ((pReadData->aucBlocAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pReadData->aucBlocAddress[0] == CH_APERIODIQUE_MIN))
			{
				usErreur = DevIOFipReadAperiodique (pReadData);
			}

			// adresse commence par P/p
			if ((pReadData->aucBlocAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pReadData->aucBlocAddress[0] == CH_PERIODIQUE_MIN))
			{
				usErreur = DevIOFipReadPeriodique (pReadData);
			}

			// ni A/a et ni P/p
			if ((pReadData->aucBlocAddress[0] != CH_APERIODIQUE_MAJ) && 
				(pReadData->aucBlocAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pReadData->aucBlocAddress[0] != CH_APERIODIQUE_MIN) && 
				(pReadData->aucBlocAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
		else // c'est l'adresse d'une donnée simple
		{
			// adresse commence par A/a
			if ((pReadData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MAJ) ||
				(pReadData->sObject[0].aucAddress[0] == CH_APERIODIQUE_MIN))
			{
				usErreur = DevIOFipReadAperiodique (pReadData);
			}

			// adresse commence par P/p
			if ((pReadData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MAJ) ||
				(pReadData->sObject[0].aucAddress[0] == CH_PERIODIQUE_MIN))
			{
				usErreur = DevIOFipReadPeriodique (pReadData);
			}

			// ni A/a et ni P/p
			if ((pReadData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MAJ) &&
				(pReadData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MAJ) &&
				(pReadData->sObject[0].aucAddress[0] != CH_APERIODIQUE_MIN) &&
				(pReadData->sObject[0].aucAddress[0] != CH_PERIODIQUE_MIN))
			{
				usErreur = DEVIO_BAD_CONFIG;
				pReadData->sHeader.sStatus.iFreeCodification = ERR_FIP_11;
				pReadData->sHeader.sStatus.usEquipment = DEVIO_BAD_CONFIG;
			}

		}
	}


	return (usErreur);
}
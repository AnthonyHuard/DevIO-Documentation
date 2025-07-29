//****************************************************************************
//
// NOM DU FICHIER: verifeq.c
//
//   COMMENTAIRES:
//
//	Fichier permet de verifier les equation logique.
//
//   COMPILATION :	
//
//   LIBRAIRIE   :	
//
//   REFERENCES  :
//
// Technilog - Gif Sur Yvette - B.GRECO   			01/08/2003
//	
//*****************************************************************************
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <conio.h>

#include <devioLangage.h>
#include <devio.h>

#define NB_ARG		2
#define FICETAT    "\\ficetat.tmp"

_PDEVIO_ID G_psTabDonnees;
ULONG	G_ulNbDonnees;

CHAR	G_achNomEq[MAX_PATH];

BOOL	G_bEquationDonnee;

/***F0***********************************************************************
 *                                                                          *
 *   Nom Module/Sous Module : DEVIODB										*
 *   Nom Fonction           : CreateTabMemDonnees							*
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
// Fct
BOOL CreateTabMemDonnees(PCHAR pszFic)
{
	BOOL bRetour = TRUE;
	FILE *pFic =NULL;
	size_t usTaille=0;

	// ouverture du fichier
	pFic = fopen(pszFic, "r+b");


	if (pFic)
	{
		G_ulNbDonnees = 0;
		G_psTabDonnees = (_PDEVIO_ID)malloc (10* sizeof (_DEVIO_ID));


		if (G_psTabDonnees  != NULL)
		{
			// lecture du fichier
			while (((usTaille = fread(&G_psTabDonnees[G_ulNbDonnees], 
									sizeof(_DEVIO_ID), 
									1, pFic )) > 0) && (G_psTabDonnees != NULL))
			{
				G_ulNbDonnees++;
				if ((G_ulNbDonnees  % 10) == 0)
				{
					// Réallouer de la memoire
					G_psTabDonnees= (_PDEVIO_ID)realloc(G_psTabDonnees, 
						((G_ulNbDonnees  +10)*sizeof(_DEVIO_ID)));
				}

			}
			// fermeture du fichier
			fclose (pFic);

		}
		else
		{
			bRetour = FALSE;
		}
	}
	else
	{
		printf("\nImpossible d'ouvrir le fichier %s", pszFic);
		bRetour = FALSE;
	}
	return bRetour ;
}

VOID  RenseigneFicEtat(PCHAR pszPath, USHORT usErreur)
{
	FILE *pFic =NULL;
	CHAR	pszPathFile[MAX_PATH];

	sprintf(pszPathFile, "%s%s", pszPath , FICETAT);
	// ouverture du fichier
	pFic = fopen(pszPathFile, "w");

	if (pFic)
	{
		fprintf(pFic,"%d",usErreur);
		fclose(pFic);
	}
	else
	{
		printf("\nImpossible d'ouvrir le fichier etat %s", pszPathFile);
	}
}

USHORT FindID (PSZ pszSymbole, _PDEVIO_ID psId)
{
	ULONG	ulInd;
	BOOL	bTrouve = FALSE;
	USHORT	usRet = DEVIO_NO_OK;
	CHAR	achTmp[MAX_PATH];
	BOOL	bNomLong = FALSE;
	PCHAR	pchTmp;
	BOOL	bNomLongTableau;
	USHORT	i;

	// si equation pas de type donnee
	// car dans equation de donnee il n'y a pas d'entite
	if ((G_psTabDonnees) && (G_bEquationDonnee == FALSE))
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
				if(!_stricmp(pszSymbole, (PCHAR)G_psTabDonnees[ulInd].aucName  ))
				{
					// si nom eq renseigne
					if(G_achNomEq[0] != 0)
					{
						strcpy(achTmp,pszSymbole);
						// securite
						if(strlen(achTmp) > strlen(G_achNomEq))
						{
							achTmp[strlen(G_achNomEq)]=0;
							// est ce le meme eq
							if(!_stricmp(achTmp, G_achNomEq))
							{
								strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
								psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
								psId->ulObjectNumber = G_psTabDonnees[ulInd].ulObjectNumber;
								psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;
								usRet = DEVIO_OK;
								bTrouve = TRUE;
							}
						}
					}
					else
					{
						strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
						psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
						psId->ulObjectNumber = G_psTabDonnees[ulInd].ulObjectNumber;
						psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;
						usRet = DEVIO_OK;
						bTrouve = TRUE;
					}
				}
			}
			else
			{
				// cas nom court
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
					if(!_stricmp(pszSymbole, (PCHAR)pchTmp ))
					{
						strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
						psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
						psId->ulObjectNumber = G_psTabDonnees[ulInd].ulObjectNumber;
						psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;
						usRet = DEVIO_OK;
						bTrouve = TRUE;
					}
				}
				else
				{
					if(!_stricmp(pszSymbole, (PCHAR)G_psTabDonnees[ulInd].aucName ))
					{
						strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
						psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
						psId->ulObjectNumber = G_psTabDonnees[ulInd].ulObjectNumber;
						psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;
						usRet = DEVIO_OK;
						bTrouve = TRUE;
					}
				}

			}
		}

	}

	return usRet;
}


VOID main(	INT iArgc,                                                          
      		PSZ *pszArgv,
      		PSZ *pszEnvProg)                                                     
{

	CHAR	pszFile[MAX_PATH];
	CHAR	pszPath[MAX_PATH];
	CHAR	pszPathFile[MAX_PATH];
	CHAR	pszFormule[MAX_PATH*8];
	USHORT	usCmp=1;
	USHORT	usErreur = DEVIO_OK;
	CMPINIT		sCmpInit;
	PCHAR		pszPseudoCode;
	PCHAR		pszErreur;

	sCmpInit.pCmpFctGetIdSymb		= FindID ;
	sCmpInit.pCmpFctDeclareVar		= NULL;

	if(iArgc >= NB_ARG)
	{
		// on récupère le chemin du fichier ou se trouve les donnees
		strcpy(pszPath,pszArgv[usCmp]);
		printf("\nChemin : %s", pszPath);
		usCmp += 1 ;

		// on récupère le nom du fichier ou se trouve les donnees
		strcpy(pszFile,pszArgv[usCmp]);
		printf("\nFichier donnees : %s", pszFile);
		usCmp += 1 ;

		// on récupère la formule a verifier
		strcpy(pszFormule,pszArgv[usCmp]);
		printf("\nFormule : %s", pszFormule);
		usCmp += 1 ;

		if(iArgc > 4)
		{
			// on récupère le nom de l'eq
			strcpy(G_achNomEq,pszArgv[usCmp]);
			printf("\nNom Equipement : %s", G_achNomEq);
			usCmp += 1 ;
		}
		else
		{
			printf("\nPas de Nom Equipement ");
			G_achNomEq[0] = 0;
		}

		if(iArgc > 5)
		{
			// on note que c'est une equation de type donnee
			G_bEquationDonnee = TRUE;
			printf("\nEquation type donnee");
			usCmp += 1 ;
		}
		else
		{
			G_bEquationDonnee = FALSE;
			printf("\nPas Equation type donnee");
		}

		sprintf(pszPathFile, "%s%s", pszPath,pszFile);
		// chargement du tableau de var en memoire
		if (CreateTabMemDonnees(pszPathFile))
		{
			printf("\nVerification equation\n");
			// verif de l'equation
			usErreur  = CmpInstruction(sCmpInit, pszFormule, &pszPseudoCode, &pszErreur, NULL);

			// on note l'etat
			RenseigneFicEtat(pszPath, usErreur);
		}	
		else
		{
			// on note l'erreur
			usErreur =1;
			RenseigneFicEtat(pszPath, usErreur);
		}
	}
	else
	{
		// Erreur sur le nb arg
		printf("\nErreur Arg");
	}
}
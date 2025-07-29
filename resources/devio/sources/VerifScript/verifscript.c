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
#define CAR_ESPACE ' '
#define EXT_CMP ".cmp"

_PDEVIO_ID G_psTabDonnees;
ULONG	G_ulNbDonnees;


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
	USHORT usTaille=0;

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

	// securite 
	if (G_psTabDonnees)
	// On parcour la liste des variables
	for (ulInd=0; (ulInd< G_ulNbDonnees) && !bTrouve; ulInd++)
	{
		if(!strcmp(pszSymbole, (PCHAR)G_psTabDonnees[ulInd].aucName  ))
		{
			strcpy(psId->aucName ,G_psTabDonnees[ulInd].aucName ); 
			psId->hObjectHandle = G_psTabDonnees[ulInd].hObjectHandle ;
			psId->usObjectNumber = G_psTabDonnees[ulInd].usObjectNumber;
			psId->usObjectType = G_psTabDonnees[ulInd].usObjectType ;
			usRet = DEVIO_OK;
			bTrouve = TRUE;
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
	CHAR	pszPathFileScript[MAX_PATH];
	USHORT	usCmp=1;
	USHORT	usErreur = DEVIO_OK;
	CMPINIT		sCmpInit;
	CHAR	achLigne[MAX_PATH];
	PCHAR	pszFormule;
	BOOL	bErreur = FALSE;
	FILE * pFic;
	FILE * pFic2;
	USHORT	IndLigne = 0;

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

		// on récupère le fichier script
		strcpy(pszPathFileScript,pszArgv[usCmp]);
		printf("\nFichier Script : %s", pszPathFileScript);
		usCmp += 1 ;

		// ouverture du fichier script
		pFic = fopen(pszPathFileScript, "r");
		if(pFic)
		{
			// allocation du buffer formule
			pszFormule = malloc(10*MAX_PATH);

			if(pszFormule)
			{
				// lecture de toutes les lignes du fichier
				// pour les concatener en une seule
				IndLigne =0;
				while ((fgets( achLigne, MAX_PATH, pFic ) != NULL) && (bErreur==FALSE))
				{
					if((IndLigne % 10 == 0) && (IndLigne > 0))
					{
						// reallouer de la mem pour la formule
						pszFormule = realloc(pszFormule,10*MAX_PATH);
					}
					if(pszFormule)
					{
						// remplacer le caract fin de ligne par un espace
						//achLigne[strlen(achLigne)-1] = CAR_ESPACE;
						if(IndLigne> 0) 
						{
							strcat(pszFormule, achLigne);
						}
						else
						{
							strcpy(pszFormule, achLigne);
						}
					}
					else
					{
						bErreur = TRUE;
					}
					IndLigne++;
				}
				// remplace le guillemet du debut par un espace
				pszFormule[0] = CAR_ESPACE;
				// remplace le guillemet de fin par un espace
				pszFormule[strlen(pszFormule)-2] = CAR_ESPACE;

				// creation du fichier script precompiler
				pszPathFileScript[strlen(pszPathFileScript) - 4] = 0;
				strcat(pszPathFileScript, EXT_CMP);

				pFic2 = fopen(pszPathFileScript, "w");
				if(pFic2)
				{
					fwrite(pszFormule,sizeof(char), strlen(pszFormule),pFic2);
					fclose(pFic2);
				}

			}
			else
			{
				bErreur = TRUE;
			}

			sprintf(pszPathFile, "%s%s", pszPath,pszFile);
			// chargement du tableau de var en memoire
			if (CreateTabMemDonnees(pszPathFile) && bErreur == FALSE)
			{
				printf("\nVerification fichier\n");
				// verif du fichier
				usErreur  = CmpProgram(sCmpInit,pszPathFileScript);

				// on note l'etat
				RenseigneFicEtat(pszPath, usErreur);
			}	
			else
			{
				// on note l'erreur
				usErreur =1;
				RenseigneFicEtat(pszPath, usErreur);
			}
			// fermeture du fichier
			fclose(pFic);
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
	}
}
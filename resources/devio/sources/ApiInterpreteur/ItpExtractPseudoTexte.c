/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpExtractPseudoTexte
 *                                                                          *
 ****************************************************************************/
#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

//#include "hd_decl.h"		// Include fct temporelles
#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme

/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	Cette fonction retourne la chaine ASCII situé au pointeur de programme
 * courant. Le pointeur de programme est incrémenté.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 * 
 *	 - adresse de la chaine ASCII située dans le pseudo code.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	Retourner l'adresse sur la chaine ASCII situé au pointeur courant
	de programme
	
	Incrémenter le pointeur courant.		
 *                                                                          *
 ****F2**********************************************************************/
CHAR pszPseudoTexte[ITP_LEN_PSEUDO_FORMULE+1];	// le plus long texte 

PSZ ItpExtractPseudoTexte(VOID)
{
	PSZ pszChaine;

	// la chaine est pointée par le pointeur de programme.
	pszChaine = pItpProgAscii ;
									 
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	
	if(pItpProgAscii != NULL)
		{
		// fin de chaine.. momentanée..
		*pItpProgAscii = 0 ;
		
		ItpTracer(" Texte <%s>",pszChaine);
		strcpy(pszPseudoTexte,pszChaine);

		*pItpProgAscii = ITP_CODE_CAR_SEP ;
		}

	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.
	
	return(pszPseudoTexte);
}

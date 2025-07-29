/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpValeur (76)
 *                                                                          *
 ****************************************************************************/
#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme

/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	Empile la valeur actuelle de la variable courante
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *   
 *		Erreurs ERR_ITP***
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpValeur(VOID)
	{
	USHORT usErreur = OK;
	CHAR  cValide;
	ITPELTSTACK	Op1;	// opérande 1

	ItpTracer("ItpValeur ");					

	switch(IDX_Num_type)
		{
		default:
			// on lit la valeur physique
			usErreur = IDX_lire_zirst(IDX_Pt_zic_cour,
			//%modif% site 29/04/97 -- DEBUT ---
			//	  					IDX_C_VAL_PREC,&Op1.Valeur.d,&cValide);
	  								IDX_C_VAL     ,&Op1.Valeur.d,&cValide);
			//%modif% site 29/04/97 -- FIN ---
			break;
		}


	
	if(!usErreur)
		{
		// on empile le résulat
		ItpTracer("=%e\n",Op1.Valeur.d);
		
		Op1.usType = ITP_DATA_VAL;
		ItpPush(&Op1);
		}

	return(usErreur);
	}
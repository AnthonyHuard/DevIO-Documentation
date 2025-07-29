/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpVarPush (77)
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
 * 	On empile les références de la variable courante.
 *	La structure IptEltStack est initialisé avec l'ID BDTR de la
 *	variable courante. Le pointeur de programme est incrémenté.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	
	 La structure IptEltStack est initialisé avec l'ID BDTR de la
	 variable courante.
	 
	 On empile la structure. Le pointeur de données est incrémenté
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpVarPush(VOID)
	{
	USHORT usErreur;
	ITPELTSTACK	ItpElt;
	CHAR	achLibelle[MAX_LIBELLE];
	
	// On empile les références de la variable courante.
	// La structure IptEltStack est initialisé avec l'ID BDTR de la
	// variable courante.
	// Le pointeur de programme est incrémenté.
	strcpy(achLibelle,"");


	//@@YO a completer: en fonction du nom, push de l'ID

	ItpTracer("VarPush <%s> ",achLibelle);

	ItpElt.usType = ITP_DATA_HANDLE;

	// on empile la donnée. Le pointeur de donnée est incrémenté
	usErreur = ItpPush(&ItpElt);	

	return(usErreur);
	}
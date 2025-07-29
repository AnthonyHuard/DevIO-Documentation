/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpExtractPseudoConst                  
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
 *	Cette fonction extrait une constante à partir du pointeur de programme
 * courant. Le pointeur est incrémenté.
 *
	<code-constante>	::=	<type-constante> <sép> <constante> 
	<type-constante>		::=	<1HexAscii>
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_PROG: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	Dépiler le premier opérande OP1

	SI<opérande dépilé>
	ALORS{
	
	}FINSI

 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpExtractPseudoConst(ITPELTSTACK *pItpElt)
{
	USHORT usErreur = OK;
//	ULONG ulVal1;
//	ULONG ulVal2;
//	ULONG ulVal3;
//	PITPPROG pItpProg;
	CHAR achTemp[200];

	// le type de la constante est pointée par le pointeur de programme.
	pItpElt->usType = atoi(pItpProgAscii);
								 
	// le pointeur de programme est initialisé sur la constante.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP_CONST);
	pItpProgAscii += strlen(ITP_CODE_SEP_CONST) ;	// on passe le caractère de séparation.


	switch(pItpElt->usType )
		{
	case  ITP_DATA_MSG:
			//c'est un message
			strcpy(achTemp,pItpProgAscii);
			
			if(achTemp[0]!='|')
			{
				strcpy(pItpElt->Valeur.auchData,strtok(achTemp,ITP_CODE_SEP));
			}
			else//c'est un message vide
			{
				strcpy(pItpElt->Valeur.auchData,"");
			}
			
			ItpTracer("Mess <%s>\n",pItpElt->Valeur.auchData);
			break;
	case ITP_DATA_VAL:
			// c'est une valeur directe
			// la valeur de la constante est pointée par le pointeur de0 programme.
			pItpElt->Valeur.d = atof(pItpProgAscii);
			ItpTracer("Const %e\n",	pItpElt->Valeur.d);
			break;
		default :
			usErreur = ERR_ITP_FCT_ILLEGALE;
			break;
		}

	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	// on passe le caractère de séparation.

	pItpElt->Valeur.usEtat = OK;
	pItpElt->Valeur.ulHoro.Horo = 0L; // pour être le min de l'origine des temps
	pItpElt->Valeur.ulHoro.usMs = 0; // pour être le min de l'origine des temps

	return(usErreur);
}
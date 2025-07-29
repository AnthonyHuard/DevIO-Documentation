/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpExtractPseudoSymb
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
 *	On extrait du pseudo-code le HANDLE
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
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpExtractPseudoHandle(ITPELTSTACK *pItpElt)
{
	USHORT usErreur = OK;

	// la valeur du HANDLE est pointée par le pointeur de programme.
	pItpElt->Handle = atol(pItpProgAscii);
	pItpElt->usType = ITP_DATA_HANDLE;							 
	
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	// on passe le caractère de séparation.
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	

	ItpTracer("Handle %lu=0x%lx  ",pItpElt->Handle,pItpElt->Handle );		

	//@@ F.D 28/05/02 : Il ne faut pas empiler, c'est fait après !!!
	// mettre ne pile
	//@@ usErreur = ItpPush(pItpElt);

return(usErreur);
}

USHORT ItpExtractPseudoSymb(ITPELTSTACK *pItpElt)
{
USHORT   usErreur = OK;
CHAR     achSymbole[MAX_CAR_SYMBOLE+1];
USHORT   usCmp=0;

	while(pItpProgAscii[usCmp] != (CHAR)ITP_CODE_CAR_SEP)
		achSymbole[usCmp] = pItpProgAscii[usCmp++];

	achSymbole[usCmp] = 0 ;

	// le pointeur de programme est initialisé sur le code suivant.
	// le pointeur de programme est initialisé sur le code suivant.
	// la valeur du HANDLE est pointée par le pointeur de programme.
	strcpy(pItpElt->pszSymbole,achSymbole);


	pItpElt->usType = ITP_DATA_SYMBOLE;							 
	
	// le pointeur de programme est initialisé sur le code suivant.
	pItpProgAscii = strstr(pItpProgAscii,ITP_CODE_SEP);
	// on passe le caractère de séparation.
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	

	ItpTracer("Symbole '%s'  ",pItpElt->pszSymbole);		

	//@@ F.D 28/05/02 : Il ne faut pas empiler, c'est fait après !!!
	// mettre ne pile
	//@@ usErreur = ItpPush(pItpElt);

return(usErreur);
}
/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpTrace										*
 *                                                                          *
 ****************************************************************************/

#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"

BOOL bTrace;
PCHAR pcFicTrace = "\\Interprete.trc";

 /****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	 Cette fonction permet de créer un message de trace d'interprétation.
 * L'ensemble des instruction proposées appelle cette fonction pour tracer
 * les instructions en clair reçues et les données.
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: instruction dépilée
 *   - ERR_ITP_STACK_PROG: débordement de pile programme
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- pusCodeInstruction: (out)	Code instruction dépilé. En décimal.
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *	Vérifier que le buffer ne déborde pas..
 *  Tracer dans le buffer
 *                                                                          *
 ****F2**********************************************************************/
VOID ItpTracer(PSZ pszFormat,...)	
{
	va_list vaArgp;
	USHORT usLg;	// longueur actuelle du buffer de trace
	
	usLg = (USHORT)(strlen(achItpBufTrace));
	
	if(usLg < (MAX_ITP_TRACE - ITP_TRACE_SEUIL))
	{
		// on se garde 50 caractères pour chaque trace.
		va_start(vaArgp,pszFormat);
   		vsprintf(&achItpBufTrace[strlen(achItpBufTrace)],pszFormat,vaArgp);

		if(bTrace)
			printf("\n %s",achItpBufTrace);
	}
}


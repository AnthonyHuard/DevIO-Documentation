/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplVariable_Num												 */
/*				CplVariable_Phy										         */
/*				CplVariable_Log										         */
/*				CplVariable_Chrono									         */
/*				CplVariable_Cumul									         */
/*				CplVariable_Compteur								         */
/*				CplCst_log										             */
/*				CplVariable_Mes										         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/


#include <windows.h>
#include "declar.h"



//
// Déclaration d'une variable : appel de la fonction passée en paramètre au lancement
//
VOID CplDeclareVar(_DEVIO_ID sIdVar)
{
	USHORT usErreur;

	// On appel la fonction externe qui permet la déclaration d'une variable
	if(StructInit.pCmpFctDeclareVar != NULL)
	{
		usErreur = StructInit.pCmpFctDeclareVar(&sIdVar);

		if(usErreur)
		{
			CplErreur("-%s- ne peut être déclaré (code %d)", sIdVar.aucName, usErreur);
		}
	}
	else
	{
		CplErreur("-%s- ne peut être déclaré (pas de pointeur sur la fonction)", sIdVar.aucName);
	}
}


//
// Assignation d'une variable : NUOPUSH + Handle de la variable + ASSIGN
//
VOID CplAssignVar (_DEVIO_ID	sIdVar)
{
	CplTrace("1|%ld|5|", sIdVar.hObjectHandle);
}


//
// Prise en compte de la valeur d'une variable : NUOPUSH + Handle de la variable + EVALNUO
//
VOID CplEvalVar (_DEVIO_ID sIdVar)
{
	CplTrace("1|%ld|3|", sIdVar.hObjectHandle);
}






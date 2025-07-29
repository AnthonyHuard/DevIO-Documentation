/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplEcrire											         */
/*				CplLire												         */
/*				CplVar_ES											         */
/*				CplState											         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include "declar.h"


VOID CplVar_ES(_DEVIO_ID sIdVar)
{

	if(ERREUR == OK)
	{
		CplTrace("1|%ld|",sIdVar.hObjectHandle);
	}
}


VOID CplLire(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("73|");
		CplTrace("100|");
	}
}

VOID CplEcrire(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("74|");
		CplTrace("101|");
	}
}


VOID CplState(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("22|");
		CplTrace("102|");
	}
}


VOID CplDating(VOID)
{
	if(ERREUR == OK)
	{
		CplTrace("105|");
	}
}

//
VOID CplAlgoState(VOID)
{
	if(ERREUR == OK)
	{
		CplTrace("106|");
	}
}


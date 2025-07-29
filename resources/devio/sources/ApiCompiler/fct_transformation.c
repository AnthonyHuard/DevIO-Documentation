/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplGRAY16													 */
/*				CplBCD16											         */
/*				CplPT10016											         */
/*				CplGRAY32										             */
/*				CplBCD32											         */
/*				CplPT10032											         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/


#include <windows.h>
#include "declar.h"

VOID CplGRAY16(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("38|");
		CplTrace("64|");
	}
}


VOID CplBCD16(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("34|");
		CplTrace("60|");
	}
}

VOID CplPT10016(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("36|");
		CplTrace("62|");
	}
}




VOID CplGRAY32(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("39|");
		CplTrace("65|");
	}
}

VOID CplBCD32(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("35|");
		CplTrace("61|");
	}
}

VOID CplPT10032(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("37|");
		CplTrace("63|");
	}
}

VOID CplSIGNED16(VOID)
{
	if(ERREUR == OK)
	{
		CplTrace("12|");
	}
}

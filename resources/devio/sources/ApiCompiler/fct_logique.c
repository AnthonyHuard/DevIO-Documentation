/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplAnd														 */
/*				CplOr												         */
/*				CplXor												         */
/*				CplNot												         */
/*				CplLSB												         */
/*				CplMSB												         */
/*				CplExtract_Bit										         */
/*				CplExtract_Mot										         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include "declar.h"


//
//	Constante de type logique : CONSTPUSH + 2,val 
//
VOID CplConstLog(USHORT usVal)
{
	if(ERREUR == OK)
	{
		CplTrace("0|2,%d|",usVal);
	}
}


VOID CplAnd(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("8|");
		CplTrace("50|");
	}
}

VOID CplOr(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("56|");
		CplTrace("51|");
	}
}
	
VOID CplXor(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("78|");
		CplTrace("52|");
	}
}


VOID CplNot(VOID)
{
	if(ERREUR == OK)
		{
			//@@ CplTrace("55|");
			CplTrace("10|");
		}
}

VOID CplLSB()
{
	if(ERREUR == OK)
		{
			//@@ CplTrace("12|2,1|");
			CplTrace("0|2,1|");
		}
}

VOID CplMSB()
{
	if(ERREUR == OK)
		{
			//@@ CplTrace("12|2,2|");
			CplTrace("0|2,2|");
		}
}

VOID CplExtract_Bit(VOID)
{
	if(ERREUR == OK)
		{
			CplTrace("53|");
		}
}


VOID CplExtract_Mot(VOID)
{
	if(ERREUR == OK)
		{
			CplTrace("19|");
		}
}
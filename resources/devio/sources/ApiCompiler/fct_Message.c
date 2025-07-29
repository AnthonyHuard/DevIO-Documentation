/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplMessage													 */
/*				CplEcrire_Message									         */
/*				CplAdd_Mes											         */
/*				CplClr_Trace										         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/



#include <windows.h>
#include "declar.h"



VOID CplMessage(PCHAR pcMessage)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("12|7,%s|",pcMessage);
		//CplTrace("0|7,%s|",pcMessage);
		//@@ F.D 11/01/2005
		CplTrace("0|3,%s|",pcMessage);
	}
}

VOID CplEcrire_Message(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("70|");
		CplTrace("6|");
	}
}

VOID CplAddMes(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("4|");
		CplTrace("103|");
	}
}

VOID CplClrTrace(VOID)
{
	if(ERREUR == OK)
	{
		//@@ CplTrace("15|");
		CplTrace("104|");
	}
}
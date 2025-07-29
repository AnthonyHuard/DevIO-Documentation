/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplNombre_Num												 */
/*				CplNombre_Phy										         */
/*				CplNombre_Log										         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include "declar.h"


//
//	Constante de type nombre numérique ou physique : CONSTPUSH + 2,val 
//
VOID CplConstNombre (DOUBLE dVal)
{
	if(ERREUR == OK)
	{
		CplTrace("0|2,%.10e|",dVal);
	}
}


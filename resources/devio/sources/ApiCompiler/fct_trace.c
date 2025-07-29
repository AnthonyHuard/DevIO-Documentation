/*****************************************************************************/
/*                                                                           */
/* Fonction :	CplTrace													 */
/*				CplErreur											         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/



#include <windows.h>
#include <stdio.h>
#include "declar.h"



VOID CplTrace(PSZ pszFormat,...)	
{
	FILE	*Fichier;
	va_list vaArgp;
	CHAR achMessage[50];


	va_start(vaArgp,pszFormat);
	vsprintf(achMessage,pszFormat,vaArgp);
	
	//ouverture du fichier en mode 'ajout'
	Fichier = fopen(achPSEUDOCODE,"a");
	if(Fichier!=NULL)
	{
		fprintf(Fichier,"%s",achMessage);
		fclose(Fichier);
	}
	else
	{
		CplErreur("Impossible d'ouvrir '%s'",achPSEUDOCODE);
	}
}

VOID CplErreur(PSZ pszFormat,...)
{
	va_list vaArgp;
	CHAR achMessage[100];

	va_start(vaArgp,pszFormat);
	vsprintf(achMessage,pszFormat,vaArgp);

	if ((strlen(szBufferErreur)+ strlen(achMessage) + 1) < sizeof(szBufferErreur))
	{
		strcat(szBufferErreur,achMessage);
		strcat(szBufferErreur,"|");
	}
	yyerror(achMessage);
}


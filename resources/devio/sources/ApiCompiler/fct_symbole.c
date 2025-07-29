/*****************************************************************************/
/*                                                                           */
/* Fonction :	extrait_variable											 */
/*				enregis_variable									         */
/*				enregistre_NUO									             */
/*				CplExtrait_message									         */
/*				CplExtrait_Nombre_Hexa								         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "declar.h"


//extraction du message entre "..."
PCHAR CplExtrait_message(PCHAR pcMessage)
{
	INT iLongueur;

	pcMessage = &(pcMessage[1]);	//on saute le -"-
	iLongueur = strlen(pcMessage);//longueur de la chaine moins le -"-
	
	pcMessage[iLongueur-1] = '\0'; //on supprime le dernier -"-

	return (pcMessage);
}

DOUBLE CplExtrait_Nombre_Hexa(PCHAR pcNombre)
{
	ULONG ulValRetour;

	if(strlen(pcNombre) <= 10)// 10 => 0xFFFFFFFF => 32 bits
	{
		ulValRetour=strtoul(pcNombre,&pcNombre,16);//on convertit le nombre héxa en décimal
		return((DOUBLE)ulValRetour);
	}
	else
	{
		CplErreur("-%s- est trop grand",pcNombre);
		// @@ YG 
		exit(0);
	}
}



/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpAnnee (24)
 *                                                                          *
 ****************************************************************************/

#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme
//#include "hd_decl.h"		// Include fct temporelles

/*****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	Cette fonction empile l'annee en cours
 *  
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - 
 *	 - 	
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
	on lit l'annee
	on empile la valeur
	
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpAnnee(VOID)				
{
	USHORT usErreur=OK;
	ITPELTSTACK	Op1;	// opérande	1
	ITPELTSTACK	Op2;	// opérande	2
	time_t tHoro;
	CHAR achDate[128];
	PCHAR pcAnnee;
	INT iCpt=0;
	CHAR achSep[]   = " :\n";
	time_t ullTime = 0;

	ItpTracer("Annee : ");
	
	usErreur=ItpPop(&Op1);

	if(!usErreur)
	{
		if(Op1.usType == ITP_DATA_VAL)
		{
			tHoro=(time_t)Op1.Valeur.d;
			strcpy(achDate,ctime(&tHoro));
		    //on obtient la date de la façon : Jour Mois JJ HH:MM:SS AAAA
			//on extrait la première partie avant " " ou " :"
			pcAnnee=strtok(achDate,achSep);
		
			while(iCpt!=6)
			{
				pcAnnee=strtok(NULL,achSep);
				iCpt++;
			}
		
			ItpTracer(" %s\n",pcAnnee);
			
			//on empile le résultat: ce dernier est banalisé.
			Op2.Valeur.d=atof(pcAnnee);
			Op2.usType = ITP_DATA_VAL;
			Op2.Valeur.usEtat = OK;
			Op2.Valeur.ulHoro.Horo = 0;
			Op2.Valeur.ulHoro.usMs = 0;

			usErreur = ItpPush(&Op2);
		}
		else
		{
			usErreur=ERR_ITP_NOK;
		}
	
		ItpRelease(&Op1);
	}
	return usErreur;
}


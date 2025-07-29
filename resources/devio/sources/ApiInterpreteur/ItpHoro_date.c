/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpHoro_date (17)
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
USHORT ItpHoroDate(VOID)				
{
	USHORT usErreur=OK;
	ITPELTSTACK	Op1;	// opérande	1
	ITPELTSTACK	Op2;	// opérande	2

	time_t tHoro;
	CHAR  achDate[128];
	PCHAR pcAnnee;
	CHAR achMois[3];
	CHAR achJour[2];
	CHAR achHeure[2];
	CHAR achMinute[2];
	CHAR achSeconde[2];
	PCHAR pcMoisAnneeGB[12] ={"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
	INT iCpt=0;
	CHAR achSep[]   = " :\n";
	time_t ullTime = 0;
	ItpTracer("HoroDate : ");
	
	usErreur=ItpPop(&Op1);

	if(!usErreur)
	{
		if(Op1.usType == ITP_DATA_VAL)
		{
			tHoro=(time_t)Op1.Valeur.d;
			strcpy(achDate,ctime(&tHoro));
		    //on obtient la date de la façon : Jour Mois JJ HH:MM:SS AAAA
			//on extrait la première partie avant " " ou " :"
			strtok(achDate,achSep);
			strcpy(achMois,strtok(NULL,achSep));
			strcpy(achJour,strtok(NULL,achSep));
			strcpy(achHeure,strtok(NULL,achSep));
			strcpy(achMinute,strtok(NULL,achSep));
			strcpy(achSeconde,strtok(NULL,achSep));
			pcAnnee=strtok(NULL,achSep);
			for(iCpt=0;iCpt<12;iCpt++)
			{
				if(_stricmp(achMois,pcMoisAnneeGB[iCpt])==0)
				{
					usErreur=OK;
					break;			
				}
				else
				{
					usErreur=ERR_ITP_NOK;
				}
			}
			if(iCpt>=9)
			{
				strcpy(achMois,itoa(iCpt+1,achMois,10));
			}
			else
			{
				strcpy(achMois,"0");
				itoa(iCpt+1,achDate,10);
				strcat(achMois,achDate);
			}
			
			strcpy(achDate,"");
			strcat(achDate,achHeure);
			strcat(achDate,":");
			strcat(achDate,achMinute);
			strcat(achDate,":");
			strcat(achDate,achSeconde);
			strcat(achDate," ");
			strcat(achDate,achJour);
			strcat(achDate,"/");
			strcat(achDate,achMois);
			strcat(achDate,"/");
			strcat(achDate,pcAnnee);
					
			if(!usErreur)
			{
				strcpy(Op2.Valeur.auchData,achDate);
				ItpTracer(" %s\n",achDate);
			
				//on empile le résultat: ce dernier est banalisé.
				Op2.usType = ITP_DATA_VAL;
				Op2.Valeur.usEtat = OK;

				ullTime = Op2.Valeur.ulHoro.Horo;
				Op2.Valeur.ulHoro.Horo = time(&ullTime) ;

				usErreur = ItpPush(&Op2);
			}
		}
		else
		{
			usErreur=ERR_ITP_NOK;
		}
	
		ItpRelease(&Op1);
	}
	return usErreur;
}

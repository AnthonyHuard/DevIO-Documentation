/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpTracePush (70)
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

/****************************************************************************
 *                                                                          *
 *   Description  : 				                                        *
 *
 *	Ecriture dans le fichier les données lues dans le pseudo-code
 *
 *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: donnée empilée
 *   - ERR_ITP_STACK_DATA: débordement de la pile des données.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
 *
 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpTracePush(VOID)
{
/*
	USHORT usErreur;
	FILE *fFichier;
	ITPTRACE Trace;

	
	// extraction du nom du fichier et du message (et de la valeur)
	usErreur=ItpExtractTrace(&Trace);
	
	if(!usErreur)
	{
		//verification que le nom du fichier existe
		if(!strcmp(Trace.Fichier.Message,""))
		{
			ItpTracer("Nom de fichier abscent...");
			return 1;
		}
		
		ItpTracer("TracePush\n"); 

		//ouverture du fichier en mode "ajout"
		fFichier=fopen(Trace.Fichier.Message,"a");
		
		if(strcmp(Trace.Valeur.Message,"~VALEUR~"))
		{
			//pas de valeur	
			ItpTracer("Nom du fichier   :%s\n",Trace.Fichier.Message);
			ItpTracer("Message          :%s\n",Trace.Message.Message);
			Recherche_RC(Trace.Message.Message);
			fprintf(fFichier,"%s",Trace.Message.Message);
		}
		else
		{
			//présence d'une valeur
			ItpTracer("Nom du fichier :%s\n",Trace.Fichier.Message);
			ItpTracer("Message        :%s\n",Trace.Message.Message);
			ItpTracer("Valeur         :%e\n",Trace.Valeur.d);
			Recherche_RC(Trace.Message.Message);
			fprintf(fFichier,"%s%f",Trace.Message.Message,Trace.Valeur.d);
		}
		fclose(fFichier);
	}

	return usErreur;
*/
	return ERR_ITP_FCT_ILLEGALE;
}






/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : _matherr										*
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
 *  Cette fonction intercepte les exception WINDOWS engendrées lors de
 * l'exécution de fonction mathématiques sur des données invalides.
 *  Exemple: Division par zéro.
 *                                                                           *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK: pas d'erreur mathématique.
 *	 - ERR_ITP_MATH: erreur mathématique.	
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *                                                                          *
 *	- Aucun	                                                                * 
 *																			*
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              
 *
   	SI<le type d'exception est _DOMAIN >
    ALORS
        SI<la fonction est le LOG>
        ALORS{
        	except->retval = log( -(except->arg1) );
			Tracer l'erreur
           	Erreur =  ERR_ITP_MATH;;
        	}
	    }SINON{
	     	SI<la fonction est le LOG10>
    	   	ALORS{
            	except->retval = log10( -(except->arg1) );
				Tracer l'erreur
           		Erreur =  ERR_ITP_MATH;
        }FINSI
    }SINON{
        Erreur = OK;
    }FINSI
 *                                                                          *
 ****F2**********************************************************************/

INT _matherr( struct _exception *except )
{
	USHORT usErreur;

	ItpTracer("_matherr:%s",except->name);		

   	if( except->type == _DOMAIN )
    {
        if( strcmp( except->name, "log" ) == 0 )
        {
           	except->retval = log( -(except->arg1) );
           	usErreur =  ERR_ITP_MATH;
        }
	    else if( strcmp( except->name, "log10" ) == 0 )
    	{
            except->retval = log10( -(except->arg1) );
           	usErreur =  ERR_ITP_MATH;
		}
    }
    else
    {
        usErreur = OK;
    }

	return(usErreur);
}
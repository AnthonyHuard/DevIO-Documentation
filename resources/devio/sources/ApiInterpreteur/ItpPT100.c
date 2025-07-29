/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpPT100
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
 * Cette fonction décode la valeur brute acquise en valeur PT100,
 *	 en valeur binaire.
 *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK     : tout s'est bien passe                                       *
 *	 - ERR_CONF_CODAGE_INFO: erreur de configuration, type non attendu.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *
 * 	usTypeInfo (in): format de l'entrée dans l'équipement: 8, 16, 32 BITS
 *  usPT100    (in): type de PT100
 *	dValElec   (in): valeur brute acquise, codée PT100
 *	dValDecode (in): valeur décodée binaire brute.
 *                                                                          *
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              	*
 *                                                                          *
 * a compléter suivant précision EDF
 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpPT100(USHORT usTypeInfo, USHORT usPT100,
						 DOUBLE dValElec,PDOUBLE pdValDecode)
{
USHORT usErreur=OK;


	if((dValElec >= 6219) && (dValElec <= 32765))
		{
		*pdValDecode = (dValElec - 6219) * 0.118525 - 135.0 ;
		*pdValDecode = *pdValDecode -
				 (-0.000188 * *pdValDecode * *pdValDecode)+711.56;
		}
	else if((dValElec >= 4095) && (dValElec <= 6218))

		{
		*pdValDecode = (dValElec - 4095) * 0.1082863 - 115.0 ;
		*pdValDecode = *pdValDecode -
				 (-0.00017 * *pdValDecode * *pdValDecode)+462.6;

		}
	else if((dValElec >= 2111) && (dValElec <= 4094))

		{
		*pdValDecode = (dValElec - 2111) * 0.1008065 - 100.0 ;
		*pdValDecode = *pdValDecode -
				 (-0.000156 * *pdValDecode * *pdValDecode)+248.45;

		}
	else
		{
		//						 	
		*pdValDecode = dValElec *  9.474187-2   -50;
		*pdValDecode = *pdValDecode -
				 (-0.000156 * *pdValDecode * *pdValDecode)
				 -(0.0156 * *pdValDecode + 1.11);
		}

		
return(usErreur);
}
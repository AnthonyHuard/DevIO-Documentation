/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpBCD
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
 * Cette fonction décode la valeur brute acquise en valeur BCD,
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
 *	dValElec   (in): valeur brute acquise
 *	dValDecode (in): valeur décodée binaire brute.
 *                                                                          *
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              	*
 *                                                                          *
	// Valeur Acquise 16 bits	Valeur convertie

	//	0000	0000	0000	0000	0
	//	0000	0000	0000	0001	1
	//	0000	0000	0000	0010	2
	//	0000	0000	0000	0011	3
	//	.....				
	//	0000	0000	0001	0000	10
	//	.....				
	//	0000	0000	1001	1001	99
	//	0000	0001	0000	0000	100
	//	.....				
	//	1001	1001	1001	1001	9999
	// 
	//	Coefficient = 1
	//	Valeur décodée = 0 
	//
	//	POUR<un paquet de 4 bits>DANS <les paquets de la valeur> 
		FAIRE
	//		Valeur décodée  = (valeur hexadécimale des quatre bits de poids 
	//							faibles de la valeur acquise *
				 				Coefficient) + valeur décodée
	//		Décaler de quatre bits la valeur acquise.
	//		Coefficient = Coefficient * 10
	//	FINPOUR	

 *                                                                          *
 ****F2**********************************************************************/
USHORT ItpBCD(USHORT usTypeInfo,DOUBLE dValElec,
						PDOUBLE pdValDecode)
	{
	USHORT  usErreur;
	ULONG   ulValElec;  // valeur 64 bits
	USHORT  usCmp;
	DOUBLE  dCoeff10;	// multiple de 10
	USHORT	usNbrePaquets4Bits; // nombre de paquets de 4 bits dans ValElec

	*pdValDecode = 0.00 ;
	dCoeff10 = 1.00 	;	// on commence par les unités
	
	usErreur = OK;
		 
	switch(usTypeInfo)
		{
		case INFO_8:
			// l'information est codée sur 8 bits dans l'équipement
			usNbrePaquets4Bits = 2 ;	// 8 = 2 * 4 bits
			break;
		case INFO_16:
			// l'information est codée sur 16 bits dans l'équipement
			usNbrePaquets4Bits = 4 ;	// 8 = 4 * 4 bits
			break;
		case INFO_32:
			// l'information est codée sur 32 bits dans l'équipement
			usNbrePaquets4Bits = 8 ;	// 8 = 8 * 4 bits
			break;
		default:
			usErreur = ERR_ITP_DATA;
			break;
		}

	if(!usErreur)
		{
		// on par sur du binaire 64 bits
		ulValElec = (ULONG)dValElec;

		for(usCmp = 0 ; usCmp < usNbrePaquets4Bits ; usCmp++)
			{
			// on masque les quatres bits de poids faibles
			// on multiplie la valeur de ces quatre bits par le coeff 10
			// on cumule.
			if((ulValElec & 0x0f ) > 9 )
				{
				// impossible problème de codage..
				usErreur = ERR_ITP_DATA;
				*pdValDecode = 0;
				break;
				}
			else
				{
				*pdValDecode =	*pdValDecode +
								(DOUBLE)(dCoeff10 * (ulValElec & 0x0f )) ;
				// on passe au paquet de quatre bits suivants. Le coeffe 10 
				// passe à la dizaine suivante
				ulValElec = ulValElec >> 4 ;			
				dCoeff10 = dCoeff10 * 10 ;	
				}
			}
		}		
	
	return(usErreur);
	}
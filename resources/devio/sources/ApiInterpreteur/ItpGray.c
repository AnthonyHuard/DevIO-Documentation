/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpGray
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
 * cette fonction décode la valeur brute acquise GRAY, en valeur binaire.
 *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *   - OK     : tout s'est bien passe                                       *
 *	 - ERR_CONF_CODAGE_INFO: erreur de configuration, type non attendu.
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *
 * 	usTypeInfo (in): format de l'entrée dans l'équipement: 8, 16, 32 BITS
 *	dValElec   (in): valeur brute acquise, codée GRAY
 *	dvalDecode (in): valeur décodée binaire brute.
 *                                                                          *
 ****F1**********************************************************************
 * Pseudo code de la fonction                                              	*
 *                                                                          *
	
	//	Valeur gray 16 bits	Valeur convertie
	//
	//	0000	0000	0000	0000	0
	//	0000	0000	0000	0001	1
	//	0000	0000	0000	0011	2
	//	0000	0000	0000	0010	3
	//	0000	0000	0000	0110	4
	//							0111	5
	//							0101	6
	//							0100	7
	//							1100	8
	//							1101	9
	//							1111	10
	//							1110	11
	//							1010	12		
	//							1011	13
	//				
	//	1111	1111	1111	1111	65535

	// On convertit la valeur binaire en code GRAY. 
	// pour une valeur X exprimée en GRAY: (b3*pow(2,3))+(b2*pow(2,2)+
	//										(b1*pow(2,1))+b0												
	// En binaire X vaut:				    b3 	      	    * pow(2,3) +
	//								    ((b3+b2)      %2)   * pow(2,2) +
	//								    ((b3+b2+b1)   %2) 	* pow(2,1) +
	//									((b3+b2+b1+b0)%2) 	* pow(2,0)

	SELON<le nombre de bits de l'entrée>
		CAS INFO_8:
			l'information est sur huit bits
			uiMasqueInfo = 0x80;
			
		CAS INFO_16:
			l'information est sur 16 Bits
			uiMasqueInfo = 0x8000;				
			
		CAS INFO_32:
			l'information est sur 32 Bits
			uiMasqueInfo= 0x80000000;				
			
		AUTRECAS
			l'information est sur 0 bits... et une erreur.
			usErreur = ERR_CONF_CODAGE_INFO;			
			break;
	}FINSELON

	POUR<un bit> DANS <les bits de l'information GRAY>
	FAIRE{
		on fait la somme des bits, du plus fort  au bit courant
		on commence par le bit de poids fort
		uiSommeBit = 0;

		POUR<un bit> DANS <les bits allant du bit courant au reste>
		FAIRE{
			On somme le bit de poids le plus fort
			Somme des Bits = Somme des Bits + (uiValElec  & uiMasqueInfo ) ;
			on passe au bit suivant.
			uiMasque = uiMasque >> 1;	
		}FINPOUR
			
		o calcule un résultat intermédiaire
		Valeur intermédiaire = pow(2, rang du Bit) * (Somme des Bits %2);

		On totalise pour le résultat final.
		Valeur decode += valeur intermédiaire

	}FINPOUR	

 *                                                                          *
 ****F2**********************************************************************/

USHORT ItpGray(USHORT usTypeInfo,DOUBLE dValElec,
						PDOUBLE pdValDecode)
	{
	USHORT  usErreur;
	UINT 	uiMasque;		// Masque pour calcul
	UINT 	uiMasqueInfo;	// Masquage du bit le plus fort de l'info		
	UINT	uiValElabore;	// Valeur élaborée intermédiaire
	UINT 	uiValElec;		// Valeur électrique acquise.
	UINT	uiSommeBit;		// Somme des bits à 1
	USHORT	usNbreBits;		// Nombre de bits entrant dans le 
							// code GRAY (8,16..)
	USHORT  usCmpBit ;
	USHORT  usCmp ;
	USHORT  usValBit;

							
	usErreur = OK ;
	*pdValDecode = 0.00 ;

	switch(usTypeInfo)
		{
		case INFO_8:
			// l'information est sur huit bits
			usNbreBits = 8;
			uiMasqueInfo = 0x80;
			break;
		case INFO_16:
			// l'information est sur 16 Bits
			usNbreBits = 16;
			uiMasqueInfo = 0x8000;				
			break;
		case INFO_32:
			// l'information est sur 32 Bits
			usNbreBits = 32;				
			uiMasqueInfo= 0x80000000;				
			break;
		default:
			usNbreBits = 0;				
			usErreur = ERR_ITP_FCT_ILLEGALE;			
			break;
		}

	// On convertit la valeur binaire en code GRAY. 
	// pour une valeur X exprimée en GRAY: (b3*pow(2,3))+(b2*pow(2,2)+
	//										(b1*pow(2,1))+b0												
	// En binaire X vaut:				    b3 	      	    * pow(2,3) +
	//								    ((b3+b2)      %2)   * pow(2,2) +
	//								    ((b3+b2+b1)   %2) 	* pow(2,1) +
	//									((b3+b2+b1+b0)%2) 	* pow(2,0)

	uiValElec = (UINT)dValElec;	// valeur électrique en entier
	
	for(usCmpBit = 0 ; usCmpBit < usNbreBits ; usCmpBit++)
		{
		// on fait la somme des bits, du plus fort  au bit courant
		uiMasque = uiMasqueInfo; // on commence par le bit de poids fort
		uiSommeBit = 0;

		for(usCmp=usNbreBits;usCmp > usCmpBit; usCmp--)
			{
			// On somme le bit de poids le plus fort
			usValBit = ((uiValElec  & uiMasque ) != 0) ? 1 : 0 ;
			uiSommeBit = uiSommeBit +  usValBit ;
			// on passe au bit suivant.
			uiMasque = uiMasque >> 1;	
			}
			
		uiValElabore = (ULONG)pow(2,usCmpBit) * (uiSommeBit %2);

		// On totalise pour le résultat final.
		*pdValDecode += (DOUBLE)(uiValElabore);
		}	

	return(usErreur);
	}
/******************************************************************************/
//
// NOM DU FICHIER: DevIOSimulEIMenu.C			
//								
//   COMMENTAIRES:				
//
//   Fichier de simulation d'une interface Equipement. 
//   Fonctions interactives
//	
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"

USHORT usStateSimule;


USHORT DevIoSimulEIState(PSZ pszNameObject,_DEVIO_OBJECT_HANDLE	hHandle)
{
	return(usStateSimule);
}

VOID DevIoEISimulMenu(VOID)
{
INT iChoix;

	iChoix = getch();

	switch(iChoix)
	{
	case 'S':
	case 's':
			// modification du statut de communication
			break;	
	case 'E':
	case 'e':
			// modification de l'état des informations
			printf("\n Etat =");
			scanf("%hu",&usStateSimule);
			printf("\n");
			break;	
	}
}


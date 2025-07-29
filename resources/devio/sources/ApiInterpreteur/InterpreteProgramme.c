

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>

#define _LANGAGE_
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme




#ifndef NOK
#define NOK 1
#define NBRE_INS_MAX 4096
#endif


PCHAR *pcPseudo;
USHORT usNbreLigne;
USHORT ItpOrdreInterprete;
HANDLE hMutexItp = NULL;
CHAR   achNomFic[MAX_PATH];

// Senseurs élaborés
LANGAGE SENSEURS		ItpTableLog[ITP_MAX_VARIABLES];
LANGAGE SENSEURS		ItpTablePhy[ITP_MAX_VARIABLES];
LANGAGE TOTALISATEURS	ItpTableChr[ITP_MAX_VARIABLES];
LANGAGE TOTALISATEURS	ItpTableCum[ITP_MAX_VARIABLES];
LANGAGE TOTALISATEURS	ItpTableComp[ITP_MAX_VARIABLES];

LANGAGE USHORT ItpProgram(VOID)
{
	INT iCpt;
	
	for(iCpt=0;iCpt<usNbreLigne;iCpt++)
	{
		//on execute les instructions du peudo-code
		ItpInstruction(pcPseudo[iCpt]);
	}

return OK;
}


LANGAGE USHORT ItpLoadPseudo(PCHAR pcRepFicPeuso)
{
	FILE * Fichier;
	USHORT usCpt;
	INT iLong;
	CHAR achPseudoCodeAscii[NBRE_INS_MAX];	

	Fichier = fopen(pcRepFicPeuso,"r");
	if(Fichier != NULL)
	{
		fgets(achPseudoCodeAscii,ITP_LEN_PSEUDO_FORMULE,Fichier);
		usNbreLigne = atoi(achPseudoCodeAscii);
		if(usNbreLigne == 0) // le fichier n'éxiste pas
		{
			return ERROR_FILE_NOT_FOUND;
		}
	}
	else
	{
		return ERROR_FILE_NOT_FOUND;
	}
	//allocation d'un tableau de "usNbreLigne"
	pcPseudo = (PCHAR*)  malloc (sizeof(PCHAR) * usNbreLigne);
	
	//lecture du nom du programme
	fgets(achPseudoCodeAscii,ITP_LEN_PSEUDO_FORMULE,Fichier);
	
	for(usCpt=0;usCpt<usNbreLigne;usCpt++)
	{
		//lecture de la premiere de pseudo-code
		fgets(achPseudoCodeAscii,ITP_LEN_PSEUDO_FORMULE,Fichier);
		strtok(achPseudoCodeAscii,"\n");// on supprime le code retour-chariot de fin de chaine
		iLong = strlen(achPseudoCodeAscii);
		pcPseudo[usCpt] = (PCHAR) malloc (iLong * sizeof(CHAR) + 1);
		sprintf(pcPseudo[usCpt],achPseudoCodeAscii);
	}

	return OK;
}




LANGAGE VOID ItpStop(VOID)
{
	USHORT usCpt;
	
	if(ItpOrdreInterprete != FALSE)
	{
		// on demande d'arrêter l'interprétation, donc le thread..
		ItpOrdreInterprete = FALSE;
		
		// voir pour le mutex (hMutexItp=NULL) et free(pcPseudo) (effacement de la mémoire du code)
		// pour pouvoir recharger un autre programme
		
		for(usCpt=0;usCpt<usNbreLigne;usCpt++)
		{
			free(pcPseudo[usCpt]);
		}
		free(pcPseudo);

		hMutexItp = NULL;
	}
}

LANGAGE USHORT ItpStart(PCHAR pcRepFicPseudoCode)
{
	USHORT usErreur;
	
	// on récupère le nom programme
	strcpy(achNomFic,pcRepFicPseudoCode);
			
	if(hMutexItp == NULL)
	{
		// c'est la première activation..
		// ou un autre programme à executer
		hMutexItp = CreateMutex(NULL,FALSE,"ITP_MUTEX");
		if(hMutexItp)
		{
			// cette fonction charge le fichier pseudo code en mémoire
			usErreur = ItpLoadPseudo(pcRepFicPseudoCode);
			if(!usErreur)
			{
				// on lance une fois l'interpréteur
				ItpProgram();
			}
			else
			{
				// indiquer l'erreur système : msgBox
				return usErreur;
			}
			
		}
		else
		{
			// indiquer l'erreur système msgBox
			return NOK;

		}
	}
	// on considère l'interpréteur comme actif.
	ItpOrdreInterprete = TRUE;
	return OK;
}

LANGAGE USHORT ItpEveil(VOID)
{
	USHORT usErreur = OK;

	if(ItpOrdreInterprete)
	{
		// il y trois candidats possible, à exclure mutuellement :
		// le thread E/S
		// un client OPC
		// le thread Chronomètre
		WaitForSingleObject(hMutexItp,INFINITE);
		// mémoriser le HANDLE et la valeur pour la fonction EVAL qui doit
		// travailler avec cette valeur et non celle mémorisée dans les tables
		// mémoire IMAGE Gcom
//		ItpEvent.Handle	 = Handle ;
//		ItpEvent.dValeur = dValeur ;

		// on empèche les accès mutuel 
		// on nous réveille : il faut interpréter. Les causes de  réveil
		// sont :
		//	un changement d'E/S
		//	un acces client OPC
		//	le thread d'incrémentation des chronomètres.
		usErreur = ItpProgram();
		
		ReleaseMutex(hMutexItp);

	}
	return usErreur;
}


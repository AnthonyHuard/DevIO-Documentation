/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : ARCH									*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : archmain.h								*
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 01/01/99                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *																			*
 * Ce fichier contient l'ensemble des définitions des structures			*
 * utilisées par le SE:CONF													*
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 01/01/99     |   V.00  |	 	 | Creation pour SE:ARCH              | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************/
#ifndef _ARCHDECL
	#define _ARCHDECL

#if !defined(_APIREQ_)
	#ifdef CMAGT_DLL
		#define APIREQ
	#else
		#define APIREQ __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	APIREQ __declspec(dllexport) /* Fonctions exportées */
#endif

/****************************************************************************
 *                  Liste des Includes                                      *
 ****************************************************************************/

#include <REQ_USR.H>
/****************************************************************************
*					liste des defines									*
*****************************************************************************/
// arrêt de ARCH
#define ARCH_ARRET  1

#define RESOLUTION_TIMER 100

// nombre d'arguments passés au main
#define NB_ARG   3

// taille du nom de la racine disque (C:\)
#define LG_NOM_RACINE_DISQUE     3

#define MAX_DATA_CLE		MAX_PATH

// Time Out de la BAL
#define TIMEOUT_BAL_ARCH	1000 

#define NB_SECONDE_PAR_HEURE 3600

//caractéristique au niveau du tampon
//marge reserve pour garantir toujours l'écriture d'un enregistrement
//entete: Mnémonique;Type;Valeur;Taille;Etat;Mn;Sec;Ms;MsDansHr => taille 53
//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx;1;200200.033030;13;00000;30;30;100;1830100 => mnémonique + 43
// 53 + 43 = 96
// plus une sécurité de 4 => 100

#define MAX_CAR_ENREG  (MAX_MSG + MAX_LIBELLE + 100)

#define BASE_DIX 10 //représente la base 10 pour la fonction ITOA

#define MAX_CHAMPS_ARCHIVE	50

//permet d'aller écrire dans le journal de configaration
#define NOM_JRNL_CONF		"JRNLCONF"


/****************************************************************************
*					liste des structures									*
*****************************************************************************/

//structure utilisé pour la liste chainé
typedef struct _Cache CACHE, *PCACHE ;

struct _Cache
{
	PCACHE pNextCache;
	ULONG ulHoro;
	HFILE hfFichier;
	USHORT usIndiceEcriture;
	CHAR achDATA[1];
};

// structure permettant de récuperrer les valeurs de la requètes
typedef struct arch
{
	CHAR achType[MAX_CHAMPS_ARCHIVE];
	CHAR achMnemonique[MAX_LIBELLE];
	CHAR achIndexConf[MAX_CHAMPS_ARCHIVE];	//ajout
	CHAR achTaille[MAX_CHAMPS_ARCHIVE];		// taille des messages.
	CHAR achValeur[MAX_MESSAGE];
	CHAR achEtat[MAX_CHAMPS_ARCHIVE];
	CHAR achHoro[MAX_CHAMPS_ARCHIVE];
	CHAR achMn[MAX_CHAMPS_ARCHIVE];
	CHAR achSc[MAX_CHAMPS_ARCHIVE];
	CHAR achMs[MAX_CHAMPS_ARCHIVE];
	CHAR achMsDansHr[MAX_CHAMPS_ARCHIVE];
}Enreg_Archiv; 

USHORT ArchLibereCache(VOID);
USHORT EcritureCache(Enreg_Archiv sArchive);
PCACHE ArchNewCache(CACHE **ppFirstCache,PCACHE pLastCache,ULONG ulHoro);
USHORT ArchEcrireFichier(PCACHE);
USHORT ArchTestVieFichiers(VOID);


#endif // _ARCH_DECL